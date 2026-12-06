#pragma once
#include "navigation.hpp"
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace vf {
inline constexpr int kScale = 256, kTicksPerSecond = 20;
inline constexpr int kMapWidth = 32, kMapHeight = 24;
inline constexpr int kMaxMapSize = 128;
inline constexpr uint32_t kProtocolVersion = 14;
enum class Map : uint32_t { Foundry = 0, Scale128 = 1, Economy = 2 };
int map_width(Map map);
int map_height(Map map);
const std::vector<nav::Rect>& map_terrain(Map map);
enum class Order : uint8_t { Stop, Move, AttackMove, Hold, Gather, ReturnCargo, Build, TrainStrider, CancelProduction, Research, TrainLancer, QueueMove, QueueAttackMove, TrainWorker, SetRally };
constexpr bool is_structure_order(Order order) {
    return order==Order::TrainWorker || order==Order::TrainStrider || order==Order::TrainLancer ||
        order==Order::CancelProduction || order==Order::Research || order==Order::SetRally;
}
enum class UnitKind : uint8_t { Strider, Worker, Lancer };
enum class StructureKind : uint8_t { Anchor, Foundry };
enum class CommandResult : uint8_t { None, Accepted, InvalidTarget, InsufficientSalvage, InvalidPlacement, InvalidWorker,
    InvalidStructure, NotReady, QueueFull, PopulationFull, RosterFull, EmptyQueue, InsufficientFlux, AlreadyResearched, NotResearched };
inline constexpr int kFoundryCost=100, kBuildTicks=100, kCargoCapacity=10, kGatherTicks=10;
inline constexpr int kWorkerCost=50, kStriderCost=50, kResearchFluxCost=50, kHardenedBonusHp=50;
// Lancer: ranged tier-two unit, gated behind Hardened Plating. Fragile, longer reach.
inline constexpr int kLancerCost=75, kLancerFluxCost=25, kLancerHp=70, kLancerDamage=6, kLancerCooldown=10;
inline constexpr int kLancerRangeTiles=5, kLancerAcquireTiles=7;
inline constexpr uint32_t kResearchTicks=200;
// Shift-queued Move/AttackMove legs held per unit after its current order.
inline constexpr size_t kOrderQueueLimit=4;
inline constexpr uint32_t kProductionTicks=100, kProductionQueueLimit=5, kPopulationCap=12, kLifetimeUnitLimit=4096;
struct Structure {
    uint32_t id=0;
    uint8_t player=0;
    StructureKind kind=StructureKind::Anchor;
    int32_t x=0,z=0,hp=1000;
    uint32_t build_ticks=kBuildTicks;
    uint32_t production_queue=0,production_ticks=0;
    uint32_t queue_lancers=0; // bit i set: queue slot i (0 is the front) builds a Lancer

    bool spawn_blocked=false;
    nav::Point rally{-1,-1};
};
// kind 0 is common salvage, kind 1 is contested flux.
struct Deposit {
    uint32_t id=0; int32_t x=0,z=0,remaining=2000; uint8_t kind=0;
    uint8_t depletion_seen_by=0; // Bit p stays set after player p sees this finite deposit empty.
};
struct Command {
    uint32_t tick = 0, sequence = 0;
    uint8_t player = 0;
    Order order = Order::Stop;
    std::vector<uint32_t> units;
    int32_t x = 0, z = 0;
};
struct QueuedLeg { Order order=Order::Move; int32_t x=0, z=0; };
struct Unit {
    uint32_t id = 0;
    uint8_t player = 0;
    int32_t x = 0, z = 0, hp = 100;
    Order order = Order::Stop;
    uint32_t target_id = 0;
    uint32_t target_structure_id = 0;
    uint16_t cooldown = 0;
    bool moving = false;
    UnitKind kind=UnitKind::Strider;
    int32_t cargo=0;
    uint8_t cargo_kind=0;
    uint32_t resource_id=0,build_id=0,work_ticks=0;
    bool returning=false;
    // Goal, current waypoint and remaining route are authoritative, included in hashes.
    int32_t goal_x = 0, goal_z = 0, next_x = 0, next_z = 0;
    std::vector<nav::Point> path;
    nav::Point route_goal{};
    std::vector<nav::Point> detour;
    uint16_t blocked_ticks = 0;
    // Consecutive ticks an unfinished Move has made no physical progress.
    uint8_t move_wait = 0;
    std::vector<QueuedLeg> queue;
};
class Sim {
public:
    explicit Sim(uint32_t seed = 1, uint32_t units_per_team = 6, Map map = Map::Foundry);
    bool submit(Command command);
    void step();
    uint32_t tick() const { return tick_; }
    const std::vector<Unit>& units() const { return units_; }
    Map map() const { return map_; }
    const std::vector<Structure>& structures() const { return structures_; }
    const std::vector<Deposit>& deposits() const { return deposits_; }
    int32_t salvage(uint8_t player) const { return player<2?salvage_[player]:0; }
    int32_t flux(uint8_t player) const { return player<2?flux_[player]:0; }
    // 0 while idle; 1..kResearchTicks-1 while Hardened Plating is underway.
    uint32_t research_ticks(uint8_t player) const { return player<2?research_ticks_[player]:0; }
    bool researched(uint8_t player) const { return player<2 && researched_[player]; }
    uint32_t population_used(uint8_t player) const;
    uint32_t population_reserved(uint8_t player) const;
    uint32_t population_cap(uint8_t player) const { return player<2 && map_==Map::Economy?kPopulationCap:0; }
    CommandResult command_result(uint8_t player) const { return player<2?results_[player]:CommandResult::None; }
    uint32_t result_sequence(uint8_t player) const { return player<2?result_sequences_[player]:0; }
    bool can_build(uint8_t player,int32_t x,int32_t z) const;
    std::array<nav::Point,8> service_slots(const Unit& unit,nav::Point center,int32_t extent) const;
    int width() const { return map_width(map_); }
    int height() const { return map_height(map_); }
    bool blocked(int x, int z) const;
    // Cell visibility: 0 unexplored, 1 explored, 2 currently visible.
    uint8_t visibility(uint8_t player, int x, int z) const;
    bool knows_depleted(uint8_t player,const Deposit& deposit) const;
    nav::Point last_salvage_guard_cell(uint8_t player) const { return salvage_guard_cell_.at(player); }
    bool waiting_for_mining_slot(uint32_t worker) const;
    const std::vector<uint8_t>& vision(uint8_t player) const { return vision_[player]; }
    uint64_t hash() const;
    // Executed authoritative state only; independent of future input arrival order.
    uint64_t state_hash() const;
    // -1 ongoing, 0/1 winning player, 2 draw.
    int winner() const;
private:
    std::array<std::vector<uint8_t>,2> vision_;
    std::array<nav::Point,2> salvage_guard_cell_{{{-1,-1},{-1,-1}}};
    std::array<uint32_t,2> salvage_guard_seen_tick_{};
    void update_vision();
    void update_salvage_guard(uint8_t player);
    Map map_;
    uint32_t tick_ = 0, rng_ = 1;
    std::array<uint32_t, 2> last_sequence_{};
    std::vector<Unit> units_;
    std::vector<Command> pending_;
    std::vector<Structure> structures_;
    std::vector<Deposit> deposits_;
    std::array<int32_t,2> salvage_{}, flux_{};
    std::array<uint32_t,2> research_ticks_{};
    std::array<bool,2> researched_{};
    std::array<CommandResult,2> results_{};
    std::array<uint32_t,2> result_sequences_{};
    void apply(const Command& command);
    void apply_economy(const Command& command);
    void apply_queued(const Command& command);
    std::vector<nav::Point> formation_slots(int32_t x,int32_t z,size_t count,bool rotated=false) const;
    nav::Point rally_destination(nav::Point target,uint8_t player) const;
    nav::Point rally_arrival_slot(const Structure& producer) const;
    void advance_queue(Unit& unit);
    void finish_arrived_legs(Unit& unit, bool may_finish_attack_move);
    void economy_step();
    void apply_production(const Command& command);
    void production_step();
    void rebuild_navigation();
    void set_goal(Unit& unit,nav::Point goal);
    bool can_reach_service_slot(const Unit& unit,nav::Point slot,const nav::World& world) const;
    nav::Point service_point(const Unit& unit,int32_t x,int32_t z,int32_t extent,const nav::World* world=nullptr) const;
    nav::World navigation_;
    struct MiningRetreat {
        uint32_t worker,guard;
        nav::Point slot,post;
        int range;
        uint32_t last_seen;
    };
    std::vector<MiningRetreat> mining_retreats_;
    void remember_mining_retreat(const Unit& miner);
    void update_mining_retreats();
};
std::vector<uint8_t> serialize_command(const Command& command);
bool deserialize_command(std::span<const uint8_t> bytes, Command& command);
std::vector<Command> make_ai_commands(const Sim& sim, uint8_t player, uint32_t& sequence);
}
