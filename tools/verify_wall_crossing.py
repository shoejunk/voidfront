"""Cross the Scale128 wall passage through independent Windows UDP peers."""

import argparse
import csv
import json
from pathlib import Path
import struct
import subprocess
from verify_net_match import ROOT, digest, prefix, require
from verify_network import HIDDEN, allowed
from verify_peer_replay import run, split_recording
from verify_scale import audit_ledger, read_commands


CASES = {
    'wall': {
        'fixture': '2026-12-08-three-walkers-plain.vfr',
        'commands': [dict(tick=2, sequence=1, player=1, order=1, x=5248, z=15104, units=[3, 4]),
                     dict(tick=3, sequence=1, player=0, order=1, x=27776, z=15104, units=[2])],
        'destinations': {2: (27776, 15104), 3: (5248, 15232), 4: (5248, 14976)},
    },
    'orbit': {
        'fixture': '2026-12-09-wall-orbit-plain.vfr',
        'commands': [dict(tick=2, sequence=1, player=0, order=1, x=27776, z=15104, units=[1, 2]),
                     dict(tick=3, sequence=1, player=1, order=1, x=5248, z=15360, units=[4])],
        'destinations': {1: (27776, 15232), 2: (27776, 14976), 4: (5248, 15360)},
    },
}


def reader_run(build, config, log, *args):
    allowed()
    binary = build / 'sim' / config / 'voidfront_headless.exe'
    result = subprocess.run([binary, *map(str, args)], capture_output=True, text=True,
                            timeout=60, creationflags=HIDDEN)
    log.write_text(result.stdout + result.stderr)
    require(result.returncode == 0, f'{config} reader failed. See {log}')


def prepare(build, out, ticks, tick_lead, case):
    original = (ROOT / '.voidfront-agent/replays' / case['fixture']).read_bytes()
    header, _ = split_recording(original)
    require(header[:4] == b'VFR\3', 'wall jam requires Scale128 setup')
    protocol, seed, count, cutoff, _, content, map_id = struct.unpack_from('<5IQI', header, 4)
    require((seed, count, cutoff, map_id) == (42, 2, 4000, 1), 'retained wall jam setup changed')
    fixture = dict(protocol=protocol, seed=seed, units_per_team=count, ticks=cutoff,
                   content_id=content, map=map_id)
    commands = read_commands(original, fixture)
    require(commands == case['commands'], 'retained Move orders changed')

    # Use the target build's content identity and retain the fixture's setup.
    setup = out / 'setup-identity.vfr'
    reader_run(build, 'Release', out / 'setup-identity.log', '--map', 'scale128',
               '--profile', 'crossing', '--units-per-team', count, '--seed', seed,
               '--ticks', 1, '--record', setup)
    current, _ = split_recording(setup.read_bytes())
    require(current[:4] == header[:4] and
            struct.unpack_from('<3I', current, 4) == (protocol, seed, count) and
            struct.unpack_from('<I', current, 32) == (map_id,), 'candidate setup changed')
    shifted = [dict(command, tick=command['tick'] + tick_lead) for command in commands]
    require(shifted[-1]['tick'] < ticks, 'tick cap excludes submitted Move')
    recording = out / 'source.vfr'
    recording.write_bytes(prefix(current, shifted, ticks))
    return recording


def audit(build, out, source, exchange, tick_lead, expect_arrivals, case_name):
    case = CASES[case_name]
    destinations = case['destinations']
    first_motion = {uid: command['tick'] + tick_lead + 1
                    for command in case['commands'] for uid in command['units']}
    raw = source.read_bytes()
    header, blocks = split_recording(raw)
    tick_limit, = struct.unpack_from('<I', header, 16)
    exchange_summary = json.loads((exchange / 'summary.json').read_text())
    require(exchange_summary['ticks'] == tick_limit and exchange_summary['commands'] == [1, 1],
            'wall exchange did not confirm both inputs and all ticks')
    require(len(set(exchange_summary['processes'])) == 2, 'non-independent peer execution')
    binaries = [path for config in ('Debug', 'Release') for path in (
        build / 'sim' / config / 'voidfront_headless.exe', build / config / 'voidfront_peer.exe')]
    require(exchange_summary['binary_sha256'] == {str(path.relative_to(build)): digest(path) for path in binaries},
            'exchange used different reader or peer binaries')
    receipt = dict(exchange=exchange_summary, case=case_name, tick_lead=tick_lead, archive_reads=[],
                   scope='Paced loopback UDP through two native processes')
    for side, local in enumerate(('host-input.vfr', 'guest-input.vfr')):
        local_header, local_blocks = split_recording((exchange / local).read_bytes())
        require(local_header[:20] == header[:20] and local_header[24:] == header[24:] and
                local_blocks == [(owner, block) for owner, block in blocks if owner == side],
                f'peer {side} received a changed or remote-owned local input')
        archive = exchange / f'peer{side}.vfr'
        require(archive.read_bytes() == raw, f'peer {side} reconstructed a different replay')
        live_trace = (exchange / f'peer{side}.trace').read_bytes()
        for config in ('Debug', 'Release'):
            stem = out / f'peer{side}-{config}'
            trace = stem.with_suffix('.trace')
            samples = stem.with_suffix('.csv')
            metrics_file = stem.with_suffix('.json')
            reader_run(build, config, stem.with_suffix('.log'), '--replay', archive,
                       '--hash-mode', 'state', '--trace', trace, '--samples', samples,
                       '--metrics', metrics_file)
            require(trace.read_bytes() == live_trace, f'{stem.name}: live trace divergence')
            metrics = json.loads(metrics_file.read_text())
            inputs = read_commands(raw, metrics)
            proof = audit_ledger(samples, metrics, inputs)
            arrivals = {}
            with samples.open(newline='') as stream:
                for row in csv.reader(stream):
                    tick, uid, x, z, hp, order, goal_x, goal_z = map(int, row)
                    require(hp == 100, f'{stem.name}: walker {uid} lost health at {tick}')
                    if tick < first_motion.get(uid, tick + 1):
                        continue
                    require((goal_x, goal_z) == destinations[uid],
                            f'{stem.name}: walker {uid} changed assigned slot at {tick}')
                    if (x, z) == destinations[uid]:
                        arrivals.setdefault(uid, tick)
                        require(order == 0, f'{stem.name}: walker {uid} did not Stop on arrival')
                    else:
                        require(uid not in arrivals, f'{stem.name}: walker {uid} left its assigned goal')
            require(len(arrivals) == expect_arrivals,
                    f'{stem.name}: expected {expect_arrivals} of three arrivals, observed {arrivals}')
            require(all(unit['first_motion_tick'] == first_motion.get(unit['id'], -1)
                        for unit in metrics['units']), f'{stem.name}: unexpected motion start')
            receipt['archive_reads'].append(dict(peer=side, build=config, arrivals=arrivals,
                                                content_id=f'{int(metrics["content_id"]):016x}',
                                                trace_sha256=digest(trace), samples_sha256=digest(samples),
                                                **proof))
    require(len({entry['samples_sha256'] for entry in receipt['archive_reads']}) == 1,
            'archive motion ledgers differ')
    (out / 'audit.json').write_text(json.dumps(receipt, indent=2) + '\n')
    print(f'PASS {tick_limit} live ticks and four archive reads. Exact arrivals {arrivals}.')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path, default=ROOT / 'build/windows')
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--case', choices=CASES, default='wall',
                        help='stationary wall jam or three-walker orbit')
    parser.add_argument('--ticks', type=int, default=1200)
    parser.add_argument('--tick-lead', type=int, choices=(0, 20), default=20,
                        help='preserve original ticks or allow empty startup turns')
    parser.add_argument('--expect-arrivals', type=int, choices=(0, 3), default=3,
                        help='use zero to audit the historical stall')
    parser.add_argument('--existing-exchange', type=Path,
                        help='audit a saved exchange from the same setup and binaries')
    args = parser.parse_args()
    allowed()
    build = args.build.resolve()
    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=False)
    source = prepare(build, out, args.ticks, args.tick_lead, CASES[args.case])
    if args.existing_exchange:
        exchange = args.existing_exchange.resolve()
    else:
        exchange = out / 'exchange'
        run(source, build, exchange, delay=2)
    audit(build, out, source, exchange, args.tick_lead, args.expect_arrivals, args.case)


if __name__ == '__main__':
    main()
