#pragma once

#include "voidfront_sim.hpp"
#include "lockstep.hpp"
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <tuple>

namespace vf::replay {
constexpr uint32_t max_ticks = 10000000, max_frames = 100000;
constexpr size_t max_replay_bytes = 64 * 1024 * 1024;
struct Replay {
    uint32_t seed = 42, count = 6, ticks = 2000;
    vf::Map map = vf::Map::Foundry;
    std::vector<vf::Command> commands;
};

inline Replay load_replay(const std::filesystem::path& path) {
    std::ifstream stream(path, std::ios::binary | std::ios::ate);
    if (!stream) throw std::runtime_error("replay open failed");
    const auto length = stream.tellg();
    if (length < 24 || length > static_cast<std::streamoff>(max_replay_bytes)) throw std::runtime_error("replay length outside limits");
    std::vector<uint8_t> bytes(static_cast<size_t>(length));
    stream.seekg(0); stream.read(reinterpret_cast<char*>(bytes.data()), length);
    if (!stream) throw std::runtime_error("replay read failed");
    if (bytes[0]!='V' || bytes[1]!='F' || bytes[2]!='R' || bytes[3]<1 || bytes[3]>3) throw std::runtime_error("incompatible replay container");
    size_t pos=4;
    const auto read = [&]() {
        if (bytes.size()-pos < 4) throw std::runtime_error("truncated replay integer");
        uint32_t value=0;
        for(int i=0;i<4;++i) value |= uint32_t(bytes[pos++]) << (8*i);
        return value;
    };
    if (read()!=vf::kProtocolVersion) throw std::runtime_error("incompatible replay protocol");
    Replay replay;
    replay.seed=read(); replay.count=read(); replay.ticks=read();
    const auto frame_count=read();
    if (bytes[3]>=2) {
        const uint64_t low=read(), high=read();
        if ((low | (high << 32))!=vf::kLockstepContentId) throw std::runtime_error("incompatible replay content");
    }
    if (bytes[3]==3) {
        replay.map=static_cast<vf::Map>(read());
        vf::map_width(replay.map); // Reject an unknown setup before opening outputs.
    }
    if (replay.count<1 || replay.count>250 || replay.ticks<1 || replay.ticks>max_ticks || frame_count>max_frames)
        throw std::runtime_error("replay header outside limits");
    replay.commands.reserve(frame_count);
    for(uint32_t i=0;i<frame_count;++i) {
        const auto size=read();
        if(size<30 || size>26+256*4 || size>bytes.size()-pos) throw std::runtime_error("invalid or truncated replay frame");
        vf::Command c;
        if(!vf::deserialize_command(std::span(bytes).subspan(pos,size),c) || c.tick>=replay.ticks ||
            c.x>=vf::map_width(replay.map)*vf::kScale || c.z>=vf::map_height(replay.map)*vf::kScale)
            throw std::runtime_error("invalid canonical replay command");
        pos+=size;
        if(!replay.commands.empty()) {
            const auto& previous=replay.commands.back();
            if(std::tie(c.tick,c.player,c.sequence)<=std::tie(previous.tick,previous.player,previous.sequence))
                throw std::runtime_error("replay commands out of canonical order");
        }
        replay.commands.push_back(std::move(c));
    }
    if(pos!=bytes.size()) throw std::runtime_error("trailing replay data");
    return replay;
}

inline void submit_turn(const Replay& replay, size_t& index, vf::Sim& sim) {
    while (index < replay.commands.size() && replay.commands[index].tick == sim.tick()) {
        if (!sim.submit(replay.commands[index]))
            throw std::runtime_error("replay command rejected at tick " + std::to_string(sim.tick()));
        ++index;
    }
}
}
