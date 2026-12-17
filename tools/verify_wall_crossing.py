"""Audit the Scale128 wall passage through Windows UDP peers or native replay readers."""

import argparse
import csv
import json
from pathlib import Path
import struct
import subprocess
from verify_net_match import ROOT, digest, prefix, require
from verify_network import HIDDEN, allowed, compare, read_trace
from verify_peer_replay import run, split_recording
from verify_scale import assigned_slots, audit_ledger, read_commands


def crossing(fixture, count, guest_tick=0, *followups, host_tick=0):
    opening = [
        dict(tick=host_tick, sequence=1, player=0, order=1, x=27776, z=16512, units=list(range(1, count+1))),
        dict(tick=guest_tick, sequence=1, player=1, order=1, x=5248, z=16512,
             units=list(range(count+1, 2*count+1))),
    ]
    opening.sort(key=lambda command: command['tick'])
    # Even with a pulse or reissue, only the opening formation slots count.
    destinations = {uid: slot for move in opening
                    for uid, slot in zip(move['units'], assigned_slots(move), strict=True)}
    return dict(fixture=fixture, count=count, commands=[*opening, *followups],
                destinations=destinations, ticks=4000)


def split_approach(count, guest_tick, start, offset, restore):
    """Diagnostic group commands. Only the final unbiased slots count."""
    name = f'2026-12-16-group-{count}_0_{guest_tick}_{start}_{offset}_{restore}.vfr'
    case = crossing(name, count, guest_tick)
    orders = case['commands']
    # At zero the biased orders replace the opening pair. Otherwise both
    # armies change approach together after the staggered start.
    sequence = 2 if start else 1
    approach = [dict(c, tick=start, sequence=sequence, z=c['z'] + (1-2*c['player'])*offset)
                for c in orders]
    resume = [dict(c, tick=restore, sequence=sequence+1) for c in orders]
    case['commands'] = (orders if start else []) + approach + resume
    return case


CASES = {
    'group-52': crossing('2026-12-16-group-26_0_1.vfr', 26, guest_tick=1),
    'group-52-control': split_approach(26, 1, 350, 0, 430),
    'group-52-early': split_approach(26, 1, 350, 256, 430),
    'group-52-late': split_approach(26, 1, 700, 256, 780),
    'group-200': crossing('2026-12-16-group-100_0_0.vfr', 100),
    'group-200-split': split_approach(100, 0, 0, 5120, 420),
    'group-500-split': split_approach(250, 0, 0, 5120, 420),
    'wall': {
        'count': 2,
        'fixture': '2026-12-08-three-walkers-plain.vfr',
        'commands': [dict(tick=2, sequence=1, player=1, order=1, x=5248, z=15104, units=[3, 4]),
                     dict(tick=3, sequence=1, player=0, order=1, x=27776, z=15104, units=[2])],
        'destinations': {2: (27776, 15104), 3: (5248, 15232), 4: (5248, 14976)},
    },
    'orbit': {
        'count': 2,
        'fixture': '2026-12-09-wall-orbit-plain.vfr',
        'commands': [dict(tick=2, sequence=1, player=0, order=1, x=27776, z=15104, units=[1, 2]),
                     dict(tick=3, sequence=1, player=1, order=1, x=5248, z=15360, units=[4])],
        'destinations': {1: (27776, 15232), 2: (27776, 14976), 4: (5248, 15360)},
    },
    'crowd': crossing('2026-12-10-crowd-26-plain.vfr', 13),
    'crowd-pulse': crossing(
        '2026-12-10-crowd-26-pulse.vfr', 13, 0,
        dict(tick=800, sequence=2, player=0, order=1, x=16318, z=15634, units=[6]),
        dict(tick=801, sequence=3, player=0, order=1, x=27776, z=16000, units=[6]),
    ),
    'late-40': crossing('2026-12-11-late-40-plain.vfr', 20, guest_tick=2),
    'late-40-reissue': crossing(
        '2026-12-11-late-40-reissue.vfr', 20, 2,
        dict(tick=800, sequence=2, player=1, order=1, x=4992, z=16512, units=[23]),
    ),
    'one-late-36': crossing('2026-12-11-one-late-36.vfr', 18, guest_tick=1),
    'crowd-50': crossing('2026-12-11-crowd-50-plain.vfr', 25),
    'crowd-50-short': crossing(
        '2026-12-11-crowd-50-short.vfr', 25, 0,
        dict(tick=800, sequence=2, player=0, order=1, x=16320, z=16576, units=[11]),
        dict(tick=801, sequence=3, player=0, order=1, x=27520, z=16768, units=[11]),
    ),
    'crowd-50-pulse': crossing(
        '2026-12-11-crowd-50-pulse.vfr', 25, 0,
        dict(tick=800, sequence=2, player=0, order=1, x=16320, z=16576, units=[11]),
        dict(tick=802, sequence=3, player=0, order=1, x=27520, z=16768, units=[11]),
    ),
    'ranks-50': crossing('2026-12-12-ranks-50-plain.vfr', 25),
    'ranks-50-same': crossing(
        '2026-12-12-ranks-50-same.vfr', 25, 0,
        dict(tick=1500, sequence=2, player=0, order=1, x=27520, z=17024, units=[23]),
    ),
    **{f'ranks-50-{label}': crossing(
        f'2026-12-12-ranks-50-{label}.vfr', 25, 0,
        dict(tick=1500, sequence=2, player=0, order=1, x=16342, z=z, units=[23]),
        dict(tick=1501, sequence=3, player=0, order=1, x=27520, z=17024, units=[23]),
    ) for label, z in [('one', 15743), ('step', 15870)]},
    'stagger-48': crossing('2026-12-13-stagger-48.vfr', 24),
    'host-late-38': crossing('2026-12-13-host-late-38-plain.vfr', 19, host_tick=1),
    **{f'host-late-38-{label}': crossing(
        f'2026-12-13-host-late-38-{label}.vfr', 19, 0,
        dict(tick=800, sequence=2, player=0, order=1, x=16320, z=z, units=[9]),
        dict(tick=restore, sequence=3, player=0, order=1, x=27264, z=16512, units=[9]),
        host_tick=1,
    ) for label, z, restore in [('short', 16096, 801), ('near', 16065, 802), ('pulse', 16064, 802)]},
    'ranks-52': crossing('2026-12-13-ranks-52.vfr', 26),
    'slots-40': crossing('2026-12-14-slots-40-plain.vfr', 20, guest_tick=1),
    'edge-50': crossing('2026-12-15-edge-50-plain.vfr', 25, host_tick=2),
    **{f'edge-50-{offset}': crossing(
        f'2026-12-15-edge-50-{offset}.vfr', 25, 0,
        dict(tick=1200, sequence=2, player=0, order=1, x=16260, z=15739+offset, units=[23]),
        dict(tick=1201, sequence=3, player=0, order=1, x=27520, z=17024, units=[23]),
        host_tick=2,
    ) for offset in (8, 9)},
    'offset-50': crossing('2026-12-16-offset-50-plain.vfr', 25, guest_tick=8),
    **{f'offset-50-{offset}': crossing(
        f'2026-12-16-offset-50-{offset}.vfr', 25, 8,
        dict(tick=1200, sequence=2, player=0, order=1, x=16446, z=15785+offset, units=[23]),
        dict(tick=1202, sequence=3, player=0, order=1, x=27520, z=17024, units=[23]),
    ) for offset in (54, 55)},
    **{f'slots-retry-{tick}': crossing(
        f'2026-12-15-slots-retry-{tick}.vfr', 20, 1,
        dict(tick=tick, sequence=2, player=0, order=1, x=27776, z=16256, units=[2]),
    ) for tick in (1075, 1077)},
    **{f'slots-40-{duration}': crossing(
        f'2026-12-14-slots-40-{duration}.vfr', 20, 1,
        dict(tick=1400, sequence=2, player=0, order=1, x=27136, z=16384, units=[1]),
        dict(tick=1400, sequence=3, player=0, order=1, x=27392, z=16512, units=[18]),
        dict(tick=1400+duration, sequence=4, player=0, order=1, x=27776, z=16512, units=[1]),
        dict(tick=1400+duration, sequence=5, player=0, order=1, x=28288, z=16256, units=[18]),
    ) for duration in (3, 4)},
}


def reader_run(build, config, log, *args, timeout=60):
    allowed()
    binary = build / 'sim' / config / 'voidfront_headless.exe'
    result = subprocess.run([binary, *map(str, args)], capture_output=True, text=True,
                            timeout=timeout, creationflags=HIDDEN)
    log.write_text(result.stdout + result.stderr)
    require(result.returncode == 0, f'{config} reader failed. See {log}')


def prepare(build, out, ticks, tick_lead, case):
    original = (ROOT / '.voidfront-agent/replays' / case['fixture']).read_bytes()
    header, _ = split_recording(original)
    require(header[:4] == b'VFR\3', 'wall jam requires Scale128 setup')
    protocol, seed, count, cutoff, _, content, map_id = struct.unpack_from('<5IQI', header, 4)
    require((seed, count, cutoff, map_id) == (42, case['count'], 4000, 1), 'retained wall jam setup changed')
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


def audit_exchange(build, source, exchange):
    header, blocks = split_recording(source.read_bytes())
    tick_limit, = struct.unpack_from('<I', header, 16)
    exchange_summary = json.loads((exchange / 'summary.json').read_text())
    counts = [sum(owner == side for owner, _ in blocks) for side in range(2)]
    require(exchange_summary['ticks'] == tick_limit and exchange_summary['commands'] == counts,
            'wall exchange did not confirm all inputs and ticks')
    require(exchange_summary['source_sha256'] == exchange_summary['applied_sha256'] == digest(source),
            'exchange setup or applied orders differ')
    require(len(set(exchange_summary['processes'])) == 2, 'non-independent peer execution')
    binaries = [path for config in ('Debug', 'Release') for path in (
        build / 'sim' / config / 'voidfront_headless.exe', build / config / 'voidfront_peer.exe')]
    require(exchange_summary['binary_sha256'] == {str(path.relative_to(build)): digest(path) for path in binaries},
            'exchange used different reader or peer binaries')
    for side, local in enumerate(('host-input.vfr', 'guest-input.vfr')):
        local_header, local_blocks = split_recording((exchange / local).read_bytes())
        require(local_header[:20] == header[:20] and local_header[24:] == header[24:] and
                local_blocks == [(owner, block) for owner, block in blocks if owner == side],
                f'peer {side} received a changed or remote-owned local input')
        require(digest(exchange / f'peer{side}.vfr') == digest(source),
                f'peer {side} reconstructed a different replay')
    return exchange_summary


def audit(build, out, source, exchange, tick_lead, expect_arrivals, case_name):
    case = CASES[case_name]
    destinations = case['destinations']
    first_motion = {}
    for command in case['commands']:
        for uid in command['units']:
            first_motion.setdefault(uid, command['tick'] + tick_lead + 1)
    raw = source.read_bytes()
    tick_limit, = struct.unpack_from('<I', raw, 16)
    receipt = dict(case=case_name, tick_lead=tick_lead, source_sha256=digest(source),
                   archive_reads=[], scope='Native replay only')
    archives = [(None, source)]
    if exchange:
        receipt['scope'] = 'Paced loopback UDP through two native processes'
        receipt['exchange'] = audit_exchange(build, source, exchange)
        archives = [(side, exchange / f'peer{side}.vfr') for side in range(2)]
    reference = None
    for side, archive in archives:
        if exchange:
            live_trace = read_trace(exchange / f'peer{side}.trace', tick_limit)
            require(live_trace[-1].split()[1] == receipt['exchange']['hash'], 'unexpected live hash')
            if reference is None:
                reference = live_trace
            compare(reference, live_trace, f'peer{side} live trace')
        for config in ('Debug', 'Release'):
            stem = out / f'{archive.stem}-{config}'
            trace = stem.with_suffix('.trace')
            samples = stem.with_suffix('.csv')
            metrics_file = stem.with_suffix('.json')
            binary = build / 'sim' / config / 'voidfront_headless.exe'
            reader_hash = digest(binary)
            reader_run(build, config, stem.with_suffix('.log'), '--replay', archive,
                       '--hash-mode', 'state', '--trace', trace, '--samples', samples,
                       '--metrics', metrics_file,
                       timeout=240 if config == 'Debug' and case['count'] >= 100 else 60)
            require(reader_hash == digest(binary), f'{stem.name}: reader changed during verification')
            states = read_trace(trace, tick_limit)
            if reference is None:
                reference = states
            compare(reference, states, stem.name)
            metrics = json.loads(metrics_file.read_text())
            inputs = read_commands(raw, metrics)
            proof = audit_ledger(samples, metrics, inputs)
            arrivals = {}
            departures = []
            with samples.open(newline='') as stream:
                for row in csv.reader(stream):
                    tick, uid, x, z, hp, order, goal_x, goal_z = map(int, row)
                    require(hp == 100, f'{stem.name}: walker {uid} lost health at {tick}')
                    if tick < first_motion.get(uid, tick + 1):
                        continue
                    # audit_ledger checks the active goal against every command,
                    # including pulses and reissues. Count only unbiased slots.
                    if (goal_x, goal_z) != destinations[uid]:
                        # A retained pulse may now arrive after the original
                        # Move finished. audit_ledger already verified this
                        # replacement against the actual command and tick.
                        if uid in arrivals:
                            departures.append(dict(unit=uid, arrived=arrivals.pop(uid), retargeted=tick))
                    elif (x, z) == destinations[uid]:
                        arrivals.setdefault(uid, tick)
                        require(order == 0,
                                f'{stem.name}: walker {uid} did not Stop on arrival')
                    else:
                        require(uid not in arrivals, f'{stem.name}: walker {uid} left its assigned goal')
            require(all(tuple(metrics['units'][uid-1]['goal']) == slot for uid, slot in destinations.items()),
                    f'{stem.name}: final slots differ from intended formation')
            require(len(arrivals) == expect_arrivals,
                    f'{stem.name}: expected {expect_arrivals} of {len(destinations)} arrivals, observed {arrivals}')
            require(all(unit['first_motion_tick'] == first_motion.get(unit['id'], -1)
                        for unit in metrics['units']), f'{stem.name}: unexpected motion start')
            receipt['archive_reads'].append(dict(peer=side, build=config, reader_sha256=reader_hash,
                                                arrivals=arrivals, retargeted_arrivals=departures,
                                                content_id=f'{int(metrics["content_id"]):016x}',
                                                trace_sha256=digest(trace), samples_sha256=digest(samples),
                                                **proof))
    require(len({entry['samples_sha256'] for entry in receipt['archive_reads']}) == 1,
            'archive motion ledgers differ')
    receipt['ticks'] = tick_limit
    receipt['final_hash'] = f'{int(reference[-1].split()[1]):016x}'
    (out / 'audit.json').write_text(json.dumps(receipt, indent=2) + '\n')
    print(f"PASS {receipt['scope']}, {tick_limit} ticks, {len(receipt['archive_reads'])} reads. "
          f"Exact arrivals {arrivals}.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path, default=ROOT / 'build/windows')
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--case', choices=CASES, default='wall',
                        help='wall jam, orbit, simultaneous or staggered group crossings')
    parser.add_argument('--ticks', type=int, help='default 4000 for crowd cases, 1200 otherwise')
    parser.add_argument('--tick-lead', type=int, choices=range(21), metavar='0..20',
                        help='shift all orders equally (native default 0, UDP default 20)')
    parser.add_argument('--expect-arrivals', type=int, help='default all ordered walkers')
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--native-only', action='store_true', help='use both readers without UDP')
    mode.add_argument('--existing-exchange', type=Path,
                      help='audit a saved exchange from the same setup and binaries')
    args = parser.parse_args()
    allowed()
    case = CASES[args.case]
    if args.tick_lead is None:
        args.tick_lead = 0 if args.native_only else 20
    if args.ticks is None:
        args.ticks = case.get('ticks', 1200)
    if args.expect_arrivals is None:
        args.expect_arrivals = len(case['destinations'])
    if not 0 <= args.expect_arrivals <= len(case['destinations']):
        parser.error('expected arrivals outside assigned roster')
    if not args.native_only and case['commands'][0]['tick'] + args.tick_lead < 2:
        parser.error('crowd orders in the first two ticks need --native-only. Use --tick-lead 2..20 for UDP.')
    build = args.build.resolve()
    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=False)
    source = prepare(build, out, args.ticks, args.tick_lead, case)
    if args.native_only:
        exchange = None
    elif args.existing_exchange:
        exchange = args.existing_exchange.resolve()
    else:
        exchange = out / 'exchange'
        run(source, build, exchange, delay=2)
    audit(build, out, source, exchange, args.tick_lead, args.expect_arrivals, args.case)


if __name__ == '__main__':
    main()
