"""Check that a native UDP recording retains whole turns at both production VFR limits."""
import argparse
from itertools import groupby
import json
from pathlib import Path
import struct
import subprocess

from verify_net_match import digest, require
from verify_network import HIDDEN, ROOT, allowed, compare, read_trace, replay
from verify_peer_replay import exchange_inputs, split_recording


MAX_COMMANDS = 100_000
MAX_BYTES = 64 * 1024 * 1024
INPUT_DELAY = 2


def write_orders(path, setup, case, side, cap):
    # Both peers fill their own 16-command frames. Under the command limit,
    # omitting one initial order leaves room for only part of the last turn.
    team_size = 250 if case == "bytes" else 3
    ids = list(range(1 + side * team_size, 1 + (side + 1) * team_size))
    if case == "commands":
        ids = ids[:1]
    hold = struct.pack("<BBIII", side, 3, 0, 0, len(ids)) + struct.pack(f"<{len(ids)}I", *ids)
    command_prefix = struct.pack("<I", 12 + len(hold)) + b"VFC\x01"
    sequence = 0
    with path.open("xb") as stream:
        stream.write(b"VFR\x02" + struct.pack("<5IQ", setup["protocol"], 42, team_size, cap, 0,
                                               int(setup["content_id"])))
        for tick in range(INPUT_DELAY, cap):
            orders = 15 if case == "commands" and tick == INPUT_DELAY and side == 0 else 16
            for _ in range(orders):
                sequence += 1
                stream.write(command_prefix + struct.pack("<II", tick, sequence) + hold)
        stream.seek(20)
        stream.write(struct.pack("<I", sequence))
    require(sequence <= MAX_COMMANDS and path.stat().st_size <= MAX_BYTES, "invalid local source")


def reference_prefix(sources, out, case):
    # Merge the original local streams. No received VFR, trace or report
    # participates in calculating the expected last complete tick.
    header, host = split_recording(sources[0].read_bytes())
    _, guest = split_recording(sources[1].read_bytes())
    records = [(struct.unpack_from("<I", block, 8)[0], owner, block) for owner, block in host + guest]
    records.sort(key=lambda row: (row[0], row[1]))  # Preserve each sender's sequence order.
    count = 0
    with out.open("xb") as reference:
        reference.write(header)
        for tick, group in groupby(records, key=lambda row: row[0]):
            turn = [block for _, _, block in group]
            too_many = count + len(turn) > MAX_COMMANDS
            too_large = reference.tell() + sum(map(len, turn)) > MAX_BYTES
            if too_many or too_large:
                require(too_many == (case == "commands") and too_large == (case == "bytes"),
                        "fixture reached the wrong limit")
                require(count < MAX_COMMANDS and reference.tell() + len(turn[0]) <= MAX_BYTES,
                        "fixture must leave room for a partial turn")
                reference.seek(16)
                reference.write(struct.pack("<II", tick, count))
                return tick, count
            reference.writelines(turn)
            count += len(turn)
    raise AssertionError("fixture did not reach the recording limit")


def run(build, out, case):
    allowed()
    out.mkdir(parents=True, exist_ok=False)
    binaries = [exe for cfg in ("Debug", "Release") for exe in
                (build / cfg / "voidfront_peer.exe", build / "sim" / cfg / "voidfront_headless.exe")]
    fingerprints = {str(exe.relative_to(build)): digest(exe) for exe in binaries}
    reader = build / "sim/Release/voidfront_headless.exe"
    identity = out / "setup.json"
    subprocess.run([reader, "--ticks", "1", "--metrics", identity], check=True, timeout=30,
                   capture_output=True, creationflags=HIDDEN)
    setup = json.loads(identity.read_text())
    # With 32 orders per tick these streams first exceed capacity on input
    # tick 3127 (one-unit orders) or 2038 (250-unit orders), before the cap.
    cap = 3130 if case == "commands" else 2042
    inputs = [out / f"input{side}.vfr" for side in range(2)]
    for side, source in enumerate(inputs):
        write_orders(source, setup, case, side, cap)
    input_hashes = [digest(source) for source in inputs]
    reference = out / "reference.vfr"
    ticks, commands = reference_prefix(inputs, reference, case)
    expected_hash = digest(reference)
    replay(reader, reference, out / "reference.trace")
    expected = read_trace(out / "reference.trace", ticks)

    peers, ports = exchange_inputs(build, inputs, out, INPUT_DELAY, cap)
    for side, peer in enumerate(peers):
        require(peer.returncode == 1, "peer must report the recording limit")
        report = json.loads((out / f"peer{side}.json").read_text())
        require(report["player"] == side and report["status"] == "error" and
                "record exceeds VFR bounds" in report["error"], "unexpected peer failure")
        require(report["ticks"] == ticks + 1 and report["first_divergent_tick"] is None,
                "wrong executed tick or divergent session")
        archive = out / f"peer{side}.vfr"
        require(digest(archive) == expected_hash, f"peer {side} archive differs from complete source turns")
        compare(expected, read_trace(out / f"peer{side}.trace", ticks), f"peer {side} live prefix")
        opposite = build / "sim" / ("Release", "Debug")[side] / "voidfront_headless.exe"
        trace = out / f"replayed{side}.trace"
        replay(opposite, archive, trace)
        compare(expected, read_trace(trace, ticks), f"opposite reader of peer {side} archive")
    require(input_hashes == [digest(source) for source in inputs], "source inputs changed")
    require(all(digest(build / name) == h for name, h in fingerprints.items()), "binaries changed")
    summary = dict(case=case, archive_ticks=ticks, executed_ticks=ticks + 1, commands=commands,
                   archive_bytes=reference.stat().st_size, archive_sha256=expected_hash,
                   input_sha256=input_hashes, processes=[peer.pid for peer in peers],
                   ports=ports, binary_sha256=fingerprints)
    (out / "summary.json").write_text(json.dumps(summary, indent=2))
    print(f"PASS {case} limit: {commands} orders through tick {ticks} on both peers")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build", type=Path, default=ROOT / "build/windows")
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--case", choices=("commands", "bytes", "both"), default="both")
    args = parser.parse_args()
    for case in (("commands", "bytes") if args.case == "both" else (args.case,)):
        run(args.build.resolve(), args.out.resolve() / case, case)
