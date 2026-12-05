"""Run mirrored Glass Reach home deliveries through two native lockstep peers."""
import argparse
import csv
from functools import cache
import json
from pathlib import Path
import subprocess

from verify_net_match import ROOT, prefix, require
from verify_peer_replay import run, split_recording
from verify_network import allowed


PARKED = ([699, 2816], [15685, 9472])
SALVAGE = ([1920, 1920], [14464, 10368])
HOME = ([800, 3200], [15584, 9088])


def verify(build, out):
    allowed()
    out.mkdir(parents=True, exist_ok=False)

    def reader(config):
        return build / "sim" / config / "voidfront_headless.exe"

    # Take the setup from the current native recorder. Both players issue the
    # same two mirrored orders and can see only their own input file at launch.
    setup = out / "setup.vfr"
    subprocess.run([reader("Release"), "--map", "economy", "--seed", "42", "--ticks", "1",
                    "--record", setup], check=True, capture_output=True)
    header, _ = split_recording(setup.read_bytes())
    commands = []
    for tick, sequence, order, targets, first_id in ((4, 1, 1, PARKED, 3), (120, 2, 4, SALVAGE, 1)):
        for side, (x, z) in enumerate(targets):
            commands.append(dict(tick=tick, sequence=sequence, player=side, order=order,
                                 x=x, z=z, units=[first_id + side * 3]))
    source = out / "both-anchors.vfr"
    ticks = 1200
    source.write_bytes(prefix(header, commands, ticks))
    exchange = out / "exchange"
    run(source, build, exchange, delay=2)
    archive = (exchange / "peer0.vfr").read_bytes()
    require(archive == source.read_bytes(), "confirmed archive changed one of the four orders")
    peer_trace = (exchange / "peer0.trace").read_text().splitlines()

    @cache
    def snapshot(tick, config="Release"):
        path = out / f"{config}-{tick}.vfr"
        path.write_bytes(prefix(archive, commands, tick))
        trace = path.with_suffix(".trace")
        metrics = path.with_suffix(".json")
        samples = out / "positions.csv"
        extra = ["--samples", samples] if config == "Release" and tick == ticks else []
        subprocess.run([reader(config), "--replay", path, "--hash-mode", "state",
                        "--metrics", metrics, "--trace", trace, *extra],
                       check=True, capture_output=True)
        require(trace.read_text().splitlines() == peer_trace[:tick], f"{config} prefix at {tick}")
        state = json.loads(metrics.read_text())
        require(state["ticks"] == tick and state["result_sequences"] == [2, 2]
                and state["winner"] == -1 and state["command_results"] == [1, 1],
                f"rejected command or unexpected outcome at {tick}")
        workers = []
        for side in (0, 1):
            miner, idle, post = [u for u in state["units"] if u["player"] == side]
            bank = state["salvage"][side]
            remaining = state["deposits"][side]["remaining"]
            require(post["end"] == PARKED[side] and post["order"] == 0 and
                    idle["start"] == idle["end"] and idle["order"] == 0 and
                    all(u["hp"] == 100 for u in (miner, idle, post)), f"parked workers at {tick}")
            require(miner["order"] == 4 and miner["resource_id"] == side + 1 and
                    2000 - remaining == bank + miner["cargo"], f"Gather or salvage balance at {tick}")
            workers.append(dict(bank=bank, cargo=miner["cargo"], returning=miner["returning"],
                                position=miner["end"]))
        return workers

    endpoint = snapshot(ticks)
    require(endpoint == snapshot(ticks, "Debug"), "native endpoints disagree")
    with (out / "positions.csv").open(newline="") as stream:
        samples = csv.reader(stream)
        for tick in range(ticks + 1):
            for actor in range(1, 7):
                row = next(samples, ())
                require(len(row) == 8, f"missing position at {tick} for {actor}")
                t, uid, x, z, hp, order, _, _ = map(int, row)
                require((t, uid, hp) == (tick, actor, 100), f"invalid position sample at {tick}")
                if actor in (3, 6) and tick >= 120:
                    require(order == 0 and [x, z] == PARKED[actor // 3 - 1],
                            f"stationary worker moved after Gather at {tick}")
        require(next(samples, None) is None, "unexpected extra position sample")
    payments = [[], []]
    for side in (0, 1):
        bank = endpoint[side]["bank"]
        require(bank >= 20 and bank % 10 == 0, f"player {side} banked only {bank} through {ticks}")
        previous = 121
        for target in range(10, bank + 1, 10):
            low, high = previous, ticks
            while high - low > 1:
                mid = (high + low) // 2
                if snapshot(mid)[side]["bank"] >= target:
                    high = mid
                else:
                    low = mid
            for tick, amount, cargo, returning in ((low, target - 10, 10, True), (high, target, 0, False)):
                rows = snapshot(tick)
                require(rows == snapshot(tick, "Debug"), f"native payment state differs at {tick}")
                row = rows[side]
                require((row["bank"], row["cargo"], row["returning"]) == (amount, cargo, returning),
                        f"invalid player {side} payment at {tick}")
            require(snapshot(high)[side]["position"] == HOME[side], f"paid away from anchor at {high}")
            previous = high
            payments[side].append(high)
    summary = dict(ticks=ticks, payments=payments, endpoint=endpoint,
                   exchange=json.loads((exchange / "summary.json").read_text()))
    (out / "deliveries.json").write_text(json.dumps(summary, indent=2))
    print(f"Confirmed deliveries at both anchors: {payments}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build", type=Path, default=ROOT / "build/windows")
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()
    verify(args.build.resolve(), args.out.resolve())
