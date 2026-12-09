"""Exchange two opposing Move orders on Scale128 and audit the resulting paths."""
import argparse
import csv
import json
from pathlib import Path
import subprocess

from verify_net_match import ROOT, prefix, require
from verify_network import allowed
from verify_peer_replay import run
from verify_scale import audit_ledger, read_commands


def verify(build, out):
    allowed()
    out.mkdir(parents=True, exist_ok=False)
    reader = build / 'sim/Release/voidfront_headless.exe'
    setup = out / 'opening.vfr'
    setup_metrics = out / 'opening.json'
    subprocess.run([reader, '--map', 'scale128', '--profile', 'crossing', '--units-per-team', '1',
                    '--seed', '42', '--ticks', '1', '--record', setup, '--metrics', setup_metrics],
                   capture_output=True, check=True)
    raw = setup.read_bytes()
    moves = read_commands(raw, json.loads(setup_metrics.read_text()))
    expected = [(0, 1, [1], 27776, 16512), (1, 1, [2], 5248, 16512)]
    require([(c['player'], c['order'], c['units'], c['x'], c['z']) for c in moves] == expected,
            'expected one opposing Move per player')

    # Both peers need empty startup frames. Keep the simultaneous departure.
    moves = [dict(c, tick=20) for c in moves]
    source = out / 'crossing.vfr'
    source.write_bytes(prefix(raw, moves, 1020))
    exchange = out / 'exchange'
    run(source, build, exchange, delay=2)

    archive = exchange / 'peer0.vfr'
    require(archive.read_bytes() == source.read_bytes(), 'applied inputs differ from the crossing')
    metrics_path = out / 'crossing.json'
    samples = out / 'crossing.csv'
    trace = out / 'audited.trace'
    subprocess.run([reader, '--replay', archive, '--metrics', metrics_path, '--samples', samples,
                    '--trace', trace, '--hash-mode', 'state'], capture_output=True, check=True)
    require(trace.read_bytes() == (exchange / 'peer0.trace').read_bytes(),
            'motion ledger run differs from live peer')
    metrics = json.loads(metrics_path.read_text())
    proof = audit_ledger(samples, metrics, read_commands(archive.read_bytes(), metrics))
    units = metrics['units']
    require(len(units) == 2 and all(u['hp'] == 100 and u['order'] == 0 and
            u['end'] == u['goal'] and u['first_motion_tick'] == 21 for u in units),
            'opposing walkers did not both reach their exact destinations')
    arrivals = {}
    with samples.open(newline='') as stream:
        for row in csv.reader(stream):
            tick, uid, x, z, _, _, goal_x, goal_z = map(int, row)
            if tick <= 20:
                continue
            if (x, z) == (goal_x, goal_z):
                arrivals.setdefault(uid, tick)
            else:
                require(uid not in arrivals, f'walker {uid} left its destination at {tick}')
    require(set(arrivals) == {1, 2}, 'missing first arrival in the motion ledger')
    (out / 'arrivals.json').write_text(json.dumps(dict(arrival_ticks=arrivals, **proof), indent=2))
    print(f'Both walkers reached their goals at {arrivals}. Audited {proof["rows"]} unit samples.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path, default=ROOT / 'build/windows')
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    verify(args.build.resolve(), args.out.resolve())
