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


SALVAGE = ([1920, 1920], [14464, 10368])
ANCHORS = ([1152, 3200], [15232, 9088])


def verify(build, out, miner_count, mineral_queue=False):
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
    if mineral_queue:
        # The parked worker and two miners leave a loaded worker facing an
        # empty inbound teammate. Both Gather orders must remain in force.
        miner_count = 2
        parked = ([1456, 1912], [14928, 10376])
    else:
        parked = ([699, 2816], [15685, 9472]) if miner_count == 1 else ([1600, 3072], [14784, 9216])
    commands = []
    for tick, sequence, order, targets, ids in ((4, 1, 1, parked, [3]),
                                                (120, 2, 4, SALVAGE, range(1, miner_count + 1))):
        for side, (x, z) in enumerate(targets):
            commands.append(dict(tick=tick, sequence=sequence, player=side, order=order,
                                 x=x, z=z, units=[uid + side * 3 for uid in ids]))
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
        sides = []
        for side in (0, 1):
            roster = [u for u in state["units"] if u["player"] == side]
            miners = roster[:miner_count]
            post = roster[2]
            bank = state["salvage"][side]
            remaining = state["deposits"][side]["remaining"]
            require(post["end"] == parked[side] and post["order"] == 0 and
                    all(u["start"] == u["end"] and u["order"] == 0 for u in roster[miner_count:2]) and
                    all(u["hp"] == 100 for u in roster), f"parked workers at {tick}")
            require(all(u["order"] == 4 and u["resource_id"] == side + 1 for u in miners) and
                    2000 - remaining == bank + sum(u["cargo"] for u in miners),
                    f"Gather or salvage balance at {tick}")
            sides.append(dict(bank=bank, miners=[{k: u[k] for k in ("id", "end", "goal", "cargo", "returning")}
                                                  for u in miners]))
        return sides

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
                    require(order == 0 and [x, z] == parked[actor // 3 - 1],
                            f"stationary worker moved after Gather at {tick}")
        require(next(samples, None) is None, "unexpected extra position sample")
    payments = {u["id"]: [] for state in endpoint for u in state["miners"]}
    for side in (0, 1):
        bank = endpoint[side]["bank"]
        last_tick, last_bank = 121, 0
        require(snapshot(last_tick)[side]["bank"] == 0, "bank already funded on Gather")
        while last_bank < bank:
            low, high = last_tick, ticks
            while high - low > 1:
                mid = (high + low) // 2
                if snapshot(mid)[side]["bank"] > last_bank:
                    high = mid
                else:
                    low = mid
            for tick in (low, high):
                require(snapshot(tick) == snapshot(tick, "Debug"), f"native payment state differs at {tick}")
            before, after = snapshot(low)[side], snapshot(high)[side]
            paid = 0
            for a, b in zip(before["miners"], after["miners"], strict=True):
                if b["cargo"] >= a["cargo"]:
                    continue
                require(a["returning"] and a["cargo"] == 10 and not b["returning"] and b["cargo"] == 0,
                        f"invalid delivery by worker {b['id']} at {high}")
                dx, dz = (abs(p - q) for p, q in zip(b["end"], ANCHORS[side]))
                require(a["goal"] == b["end"] and {dx, dz} <= {0, 352} and max(dx, dz) == 352,
                        f"worker {b['id']} paid away from its anchor slot at {high}")
                payments[b["id"]].append(high)
                paid += a["cargo"]
            require(paid > 0 and before["bank"] == last_bank and before["bank"] + paid == after["bank"],
                    f"bank change lacks matching cargo at {high}")
            last_tick, last_bank = high, after["bank"]
    for uid, receipts in payments.items():
        require(len(receipts) >= 2, f"worker {uid} made only {len(receipts)} deliveries through {ticks}")
    summary = dict(ticks=ticks, miners_per_side=miner_count, parked=parked, payments=payments, endpoint=endpoint,
                   exchange=json.loads((exchange / "summary.json").read_text()))
    (out / "deliveries.json").write_text(json.dumps(summary, indent=2))
    print(f"Confirmed deliveries at both anchors: {payments}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build", type=Path, default=ROOT / "build/windows")
    parser.add_argument("--out", type=Path, required=True)
    layout = parser.add_mutually_exclusive_group()
    layout.add_argument("--miners", type=int, choices=(1, 2), default=1)
    layout.add_argument("--mineral-queue", action="store_true",
                        help="park a worker beside home salvage and send two miners together")
    args = parser.parse_args()
    verify(args.build.resolve(), args.out.resolve(), args.miners, args.mineral_queue)
