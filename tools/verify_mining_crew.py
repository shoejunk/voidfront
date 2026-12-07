"""Check sustained deliveries by five miners per owner in a live Glass Reach opening."""
import argparse
import json
from pathlib import Path
import subprocess

from verify_home_deliveries import ANCHORS, SALVAGE
from verify_net_match import ROOT, prefix, require
from verify_network import allowed
from verify_peer_replay import run, split_recording


def opening():
    # Shift the solo regression by 20 ticks so the first input can be buffered.
    # Simultaneous recruits append IDs in anchor order on each production tick.
    commands = []
    for sequence, (tick, order) in enumerate(((20, 4), (500, 13), (730, 4),
                                              (2419, 13), (2903, 4)), 1):
        for side, (x, z) in enumerate(SALVAGE):
            if order == 13:
                ids, x, z = [side + 1], 0, 0
            else:
                ids = [n + 3 * side for n in (1, 2, 3)]
                if sequence >= 3:
                    ids.append(7 + side)
                if sequence == 5:
                    ids.append(9 + side)
            commands.append(dict(tick=tick, sequence=sequence, player=side, order=order,
                                 x=x, z=z, units=ids))
    return commands


def verify(build, out):
    allowed()
    out.mkdir(parents=True, exist_ok=False)
    reader = build / 'sim/Release/voidfront_headless.exe'
    setup = out / 'setup.vfr'
    subprocess.run([reader, '--map', 'economy', '--seed', '42', '--ticks', '1',
                    '--record', setup], check=True, capture_output=True)
    header, _ = split_recording(setup.read_bytes())
    commands = opening()
    ticks = 6020
    source = out / 'five-workers.vfr'
    source.write_bytes(prefix(header, commands, ticks))
    exchange = out / 'exchange'
    run(source, build, exchange, delay=2)
    archive = (exchange / 'peer0.vfr').read_bytes()
    require(archive == source.read_bytes(), 'live peers changed the opening')
    trace = (exchange / 'peer0.trace').read_text().splitlines()

    def snapshot(tick, config):
        path = out / f'{config}-{tick}.vfr'
        path.write_bytes(prefix(archive, commands, tick))
        metrics = path.with_suffix('.json')
        hashed = path.with_suffix('.trace')
        subprocess.run([build / 'sim' / config / reader.name, '--replay', path, '--metrics', metrics,
                        '--hash-mode', 'state', '--trace', hashed], check=True, capture_output=True)
        require(hashed.read_text().splitlines() == trace[:tick], f'{config} state trace at {tick}')
        state = json.loads(metrics.read_text())
        require(state['ticks'] == tick and state['winner'] == -1 and
                state['result_sequences'] == [5, 5] and state['command_results'] == [1, 1],
                f'incomplete opening at {tick}')
        units = {u['id']: u for u in state['units']}
        for side in (0, 1):
            roster = [u for u in units.values() if u['player'] == side]
            require(len(roster) == 5 and all(u['kind'] == 1 and u['hp'] == 100 and
                    u['order'] == 4 and u['resource_id'] == side + 1 for u in roster),
                    f'five healthy home miners required on side {side} at {tick}')
            funded = state['salvage'][side] + 2 * 50  # Two completed worker purchases.
            require(sum(u['delivered_salvage'] for u in roster) == funded and
                    all(u['delivery_count'] * 10 == u['delivered_salvage'] and
                        u['delivered_flux'] == 0 for u in roster), f'payment accounting at {tick}')
            require(funded + sum(u['cargo'] for u in roster) ==
                    2000 - state['deposits'][side]['remaining'], f'deposit accounting at {tick}')
        return units

    # Team income continued throughout the old jam. Require repeat deposits
    # from every worker in a window entirely after the old last-motion ticks.
    window = 5020
    start, end = (snapshot(t, 'Release') for t in (window, ticks))
    require(start == snapshot(window, 'Debug') and end == snapshot(ticks, 'Debug'),
            'native readers disagree on per-worker diagnostics')
    later = {uid: u['delivery_count'] - start[uid]['delivery_count'] for uid, u in end.items()}
    require(all(count >= 2 for count in later.values()), f'workers missing repeat deposits: {later}')

    # Reconstruct the last individual payment even when two workers deposit
    # together. Check cargo, service coordinates and the one-tick count change.
    for tick in sorted({u['last_delivery_tick'] for u in end.values()}):
        before, after = (snapshot(t, 'Release') for t in (tick - 1, tick))
        for uid, final in end.items():
            if final['last_delivery_tick'] != tick:
                continue
            a, b = before[uid], after[uid]
            dx, dz = (abs(p - q) for p, q in zip(b['end'], ANCHORS[b['player']], strict=True))
            require(a['returning'] and a['cargo'] == 10 and not b['returning'] and b['cargo'] == 0
                    and a['goal'] == b['end'] and max(dx, dz) == 352 and {dx, dz} <= {0, 352}
                    and b['last_delivery_tick'] == tick and a['delivery_count'] + 1 == b['delivery_count']
                    and a['delivered_salvage'] + 10 == b['delivered_salvage'],
                    f'worker {uid} last payment at {tick}')
    summary = dict(exchange=json.loads((exchange / 'summary.json').read_text()), window=[window, ticks],
                   deliveries_in_window=later, last_payments={i: u['last_delivery_tick'] for i, u in end.items()},
                   banks=[sum(u['delivered_salvage'] for u in end.values() if u['player'] == s) - 100
                          for s in (0, 1)])
    (out / 'deliveries.json').write_text(json.dumps(summary, indent=2))
    print(f"Confirmed {later} deliveries after tick {window}, banks {summary['banks']}")


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path, default=ROOT / 'build/windows')
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    verify(args.build.resolve(), args.out.resolve())
