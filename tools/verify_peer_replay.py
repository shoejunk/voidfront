"""Re-enact a complete network recording using separate Debug and Release UDP peers."""
import argparse
from contextlib import ExitStack
import json
from pathlib import Path
import secrets
import socket
import struct
import subprocess

from verify_net_match import digest, require
from verify_network import (HIDDEN, ROOT, allowed, compare, read_trace, replay,
                            verify_command_coverage, verify_timing)


def split_recording(raw):
    require(raw[:3] == b"VFR" and len(raw) >= 24 and raw[3] in (1, 2, 3), "recording header")
    header_size = {1: 24, 2: 32, 3: 36}[raw[3]]
    require(len(raw) >= header_size, "truncated recording header")
    blocks = []
    offset = header_size
    while offset < len(raw):
        require(offset + 4 <= len(raw), "truncated command length")
        size, = struct.unpack_from("<I", raw, offset)
        end = offset + 4 + size
        require(size >= 30 and end <= len(raw) and raw[offset+4:offset+8] == b"VFC\x01", "command block")
        blocks.append((raw[offset + 4 + 12], raw[offset:end]))
        offset = end
    require(len(blocks) == struct.unpack_from("<I", raw, 20)[0], "command count")
    return raw[:header_size], blocks


def exchange_inputs(build, inputs, out, delay, ticks):
    """Run two loopback peers and retain each exit status and evidence files."""
    with ExitStack() as reservations:
        sockets = [reservations.enter_context(socket.socket(socket.AF_INET, socket.SOCK_DGRAM)) for _ in inputs]
        for sock in sockets:
            sock.bind(("127.0.0.1", 0))
        ports = [sock.getsockname()[1] for sock in sockets]
    session = str(secrets.randbits(63) + 1)
    peers = []
    with ExitStack() as logs:
        try:
            for side, cfg in enumerate(("Debug", "Release")):
                allowed()
                prefix = out / f"peer{side}"
                args = [build / cfg / "voidfront_peer.exe", "--player", str(side),
                        "--input-replay", inputs[side], "--input-delay-ticks", str(delay),
                        "--port", str(ports[side]), "--remote-port", str(ports[1-side]),
                        "--session", session, "--timeout-ms", "2000", "--report", prefix.with_suffix(".json"),
                        "--trace", prefix.with_suffix(".trace"), "--record", prefix.with_suffix(".vfr")]
                log = logs.enter_context(prefix.with_suffix(".log").open("w"))
                peers.append(subprocess.Popen(args, stdout=log, stderr=subprocess.STDOUT, creationflags=HIDDEN))
            for proc in peers:
                proc.wait(timeout=ticks / 10 + 30)
        finally:
            for proc in peers:
                if proc.poll() is None:
                    proc.kill()
                proc.wait()

    require(peers[0].pid != peers[1].pid, "peers must be separate processes")
    return peers, ports


def run(source, build, out, delay):
    allowed()
    out.mkdir(parents=True, exist_ok=False)
    configs = ("Debug", "Release")
    binaries = [p for cfg in configs for p in
                (build / "sim" / cfg / "voidfront_headless.exe", build / cfg / "voidfront_peer.exe")]
    fingerprints = {str(p.relative_to(build)): digest(p) for p in binaries}
    source_hash = digest(source)
    endpoints = []
    for cfg in configs:
        reader = build / "sim" / cfg / "voidfront_headless.exe"
        result = replay(reader, source, out / f"{cfg}.trace")
        fields = dict(word.split("=", 1) for word in result.split() if "=" in word)
        endpoints.append((int(fields["winner"]), int(fields["active_ticks"])))

    header, blocks = split_recording(source.read_bytes())
    protocol, seed, count, cap, _ = struct.unpack_from("<5I", header, 4)
    map_id = struct.unpack_from("<I", header, 32)[0] if header[3] == 3 else 0
    expected = read_trace(out / "Release.trace", cap)
    compare(expected, read_trace(out / "Debug.trace", cap), "source native readers")
    require(endpoints[0] == endpoints[1], "source native outcome")
    winner, active_ticks = endpoints[0]
    ticks = active_ticks if map_id == 2 and winner != -1 else cap
    expected = expected[:ticks]
    applied_blocks = [(owner, block) for owner, block in blocks if struct.unpack_from("<I", block, 8)[0] < ticks]
    # Each peer must reconstruct the other player's orders from UDP frames.
    inputs = (out / "host-input.vfr", out / "guest-input.vfr")
    for side, path in enumerate(inputs):
        local = [block for owner, block in blocks if owner == side]
        path.write_bytes(header[:20] + struct.pack("<I", len(local)) + header[24:] + b"".join(local))
    local_hashes = [digest(path) for path in inputs]
    peers, ports = exchange_inputs(build, inputs, out, delay, ticks)
    require(all(proc.returncode == 0 for proc in peers), "peer failed; see peer logs")
    for side in range(2):
        prefix = out / f"peer{side}"
        record = prefix.with_suffix(".vfr")
        report = json.loads(prefix.with_suffix(".json").read_text())
        require(report["player"] == side and report["status"] == "complete" and not report["error"], "peer status")
        require(report["confirmed_ticks"] == ticks and report["first_divergent_tick"] is None, "confirmed length")
        require(report["input_delay_ticks"] == delay and report["final_hash"] == expected[-1].split()[1], "endpoint")
        verify_timing(report)
        verify_command_coverage(report, record, side)
        compare(expected, read_trace(prefix.with_suffix(".trace"), ticks), f"peer {side} vs native")
        applied_header, applied = split_recording(record.read_bytes())
        require(applied_header[3] == (3 if map_id else 2), "wrong archive version")
        require(int(report["content_id"]) == struct.unpack_from("<Q", applied_header, 24)[0],
                "peer report content differs from its archive")
        setup = (protocol, seed, 3 if map_id == 2 else count, ticks, len(applied_blocks))
        require(struct.unpack_from("<5I", applied_header, 4) == setup and applied_blocks == applied,
                "changed setup or applied commands")
        if map_id:
            require(struct.unpack_from("<I", applied_header, 32)[0] == map_id, "changed map")
        if header[3] >= 2:
            require(header[24:32] == applied_header[24:32], "changed content")
        opposite_trace = out / f"replayed{side}.trace"
        replay(build / "sim" / configs[1-side] / "voidfront_headless.exe", record, opposite_trace)
        compare(expected, read_trace(opposite_trace, ticks), f"replayed peer {side} archive")
    require(digest(out / "peer0.vfr") == digest(out / "peer1.vfr"), "differing peer archives")
    require(source_hash == digest(source), "source changed during verification")
    require(local_hashes == [digest(path) for path in inputs], "local inputs changed during verification")
    require(fingerprints == {str(p.relative_to(build)): digest(p) for p in binaries}, "binaries changed during verification")
    summary = {"ticks": ticks, "requested_ticks": cap,
               "commands": [sum(owner == side for owner, _ in applied_blocks) for side in range(2)],
               "processes": [p.pid for p in peers], "input_delay": delay, "ports": ports,
               "hash": expected[-1].split()[1], "source_sha256": source_hash,
               "local_input_sha256": local_hashes, "applied_sha256": digest(out / "peer0.vfr"),
               "binary_sha256": fingerprints}
    (out / "summary.json").write_text(json.dumps(summary, indent=2))
    print(f"PASS {ticks} confirmed ticks with {summary['commands']} local commands")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("recording", type=Path)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--build", type=Path, default=ROOT / "build/windows")
    parser.add_argument("--input-delay-ticks", type=int, choices=range(1, 17), default=2)
    args = parser.parse_args()
    run(args.recording.resolve(), args.build.resolve(), args.out.resolve(), args.input_delay_ticks)
