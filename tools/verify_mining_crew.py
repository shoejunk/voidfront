"""Check per-worker deliveries in a live, two-owner Glass Reach opening."""
import argparse
from functools import cache
import json
from pathlib import Path
import subprocess

from verify_home_deliveries import ANCHORS, SALVAGE
from verify_net_match import ROOT, prefix, require
from verify_network import allowed
from verify_peer_replay import run, split_recording


def opening(miners=5):
    # Shift the solo regression by 20 ticks so the first input can be buffered.
    # Simultaneous recruits append IDs in anchor order on each production tick.
    commands = []
    orders = [(20, 4), (500, 13), (730, 4), (2419, 13), (2903, 4)]
    if miners == 6:
        orders.extend([(4071, 13), (4431, 4)])
    for sequence, (tick, order) in enumerate(orders, 1):
        for side, (x, z) in enumerate(SALVAGE):
            if order == 13:
                ids, x, z = [side + 1], 0, 0
            else:
                ids = [n + 3 * side for n in (1, 2, 3)]
                ids.extend(7 + side + 2 * recruit for recruit in range(sequence // 2))
            commands.append(dict(tick=tick, sequence=sequence, player=side, order=order,
                                 x=x, z=z, units=ids))
    return commands


def verify(build, out, miners=5):
    allowed()
    out.mkdir(parents=True, exist_ok=False)
    reader = build / 'sim/Release/voidfront_headless.exe'
    setup = out / 'setup.vfr'
    subprocess.run([reader, '--map', 'economy', '--seed', '42', '--ticks', '1',
                    '--record', setup], check=True, capture_output=True)
    header, _ = split_recording(setup.read_bytes())
    commands = opening(miners)
    ticks = 6020 if miners == 5 else 12020
    source = out / ('five-workers.vfr' if miners == 5 else 'six-workers.vfr')
    source.write_bytes(prefix(header, commands, ticks))
    exchange = out / 'exchange'
    run(source, build, exchange, delay=2)
    audit_deliveries(build, out, miners, commands, ticks, source)


def audit_deliveries(build, out, miners, commands, ticks, source):
    exchange = out / 'exchange'
    archive = (exchange / 'peer0.vfr').read_bytes()
    require(archive == source.read_bytes(), 'live peers changed the opening')
    trace = (exchange / 'peer0.trace').read_text().splitlines()

    def read_state(tick, config):
        path = out / f'{config}-{tick}.vfr'
        path.write_bytes(prefix(archive, commands, tick))
        metrics = path.with_suffix('.json')
        hashed = path.with_suffix('.trace')
        subprocess.run([build / 'sim' / config / 'voidfront_headless.exe', '--replay', path, '--metrics', metrics,
                        '--hash-mode', 'state', '--trace', hashed], check=True, capture_output=True)
        require(hashed.read_text().splitlines() == trace[:tick], f'{config} state trace at {tick}')
        state = json.loads(metrics.read_text())
        require(state['ticks'] == tick and state['winner'] == -1, f'incomplete opening at {tick}')
        return state

    # A later accepted Gather overwrites an earlier purchase or Gather result.
    # Check each owner's result immediately after each canonical input.
    for tick in sorted({c['tick'] for c in commands}):
        at_tick = [c for c in commands if c['tick'] == tick]
        for config in ('Debug', 'Release'):
            state = read_state(tick + 1, config)
            for command in at_tick:
                side = command['player']
                require(state['result_sequences'][side] == command['sequence'] and
                        state['command_results'][side] == 1, f'owner {side} input rejected at {tick}')

    @cache
    def snapshot(tick, config):
        state = read_state(tick, config)
        units = {u['id']: u for u in state['units']}
        for side in (0, 1):
            roster = [u for u in units.values() if u['player'] == side]
            remaining = state['deposits'][side]['remaining']
            require(len(roster) == miners and all(u['kind'] == 1 and u['hp'] == 100 and
                    ((u['order'] == 4 and u['resource_id'] == side + 1) or
                    (remaining == 0 and u['order'] == 0 and u['cargo'] == 0)) for u in roster),
                    f'expected healthy home miners on side {side} at {tick}')
            funded = state['salvage'][side] + (miners - 3) * 50
            # Only the final return after depletion can contain less than ten.
            max_shortfall = 0 if remaining else 9
            require(sum(u['delivered_salvage'] for u in roster) == funded and
                    all(0 <= u['delivery_count'] * 10 - u['delivered_salvage'] <= max_shortfall and
                        u['delivered_flux'] == 0 for u in roster), f'payment accounting at {tick}')
            require(funded + sum(u['cargo'] for u in roster) ==
                    2000 - remaining, f'deposit accounting at {tick}')
        return units

    # Team income continued throughout the old jam. Check each miner individually.
    def window_start(side):
        if miners == 5:
            return 5020
        # Follow the economy if future routes get faster. Check every miner in
        # the closing quarter of the deposit, including partial final loads.
        lo, hi = commands[-1]['tick'] + 1, ticks
        while hi - lo > 1:
            mid = (lo + hi) // 2
            delivered = sum(u['delivered_salvage'] for u in snapshot(mid, 'Release').values()
                            if u['player'] == side)
            if delivered >= 1500:
                hi = mid
            else:
                lo = mid
        return hi

    windows = [window_start(side) for side in (0, 1)]
    end = snapshot(ticks, 'Release')
    for tick in {*windows, ticks}:
        require(snapshot(tick, 'Release') == snapshot(tick, 'Debug'),
                f'native readers disagree on per-worker diagnostics at {tick}')
    later = {}
    for uid, unit in end.items():
        start = snapshot(windows[unit['player']], 'Release')[uid]
        later[uid] = unit['delivery_count'] - start['delivery_count']
    require(all(count >= 2 for count in later.values()), f'workers missing repeat deposits: {later}')
    if miners == 6:
        require(all(u['order'] == 0 and u['cargo'] == 0 for u in end.values()),
                'six-worker opening still has outstanding work at the cutoff')
        for side in (0, 1):
            require(sum(u['delivered_salvage'] for u in end.values() if u['player'] == side) == 2000,
                    f'side {side} did not finish all 2000 salvage')

    # Reconstruct the last individual payment even when two workers deposit
    # together. Check cargo, service coordinates and the one-tick count change.
    for tick in sorted({u['last_delivery_tick'] for u in end.values()}):
        before, after = (snapshot(t, 'Release') for t in (tick - 1, tick))
        for uid, final in end.items():
            if final['last_delivery_tick'] != tick:
                continue
            a, b = before[uid], after[uid]
            dx, dz = (abs(p - q) for p, q in zip(b['end'], ANCHORS[b['player']], strict=True))
            require(a['returning'] and 0 < a['cargo'] <= 10 and not b['returning'] and b['cargo'] == 0
                    and a['goal'] == b['end'] and max(dx, dz) == 352 and {dx, dz} <= {0, 352}
                    and b['last_delivery_tick'] == tick and a['delivery_count'] + 1 == b['delivery_count']
                    and a['delivered_salvage'] + a['cargo'] == b['delivered_salvage'],
                    f'worker {uid} last payment at {tick}')
    summary = dict(exchange=json.loads((exchange / 'summary.json').read_text()),
                   verified_commands=len(commands),
                   windows_by_side=[[start, ticks] for start in windows],
                   deliveries_in_window=later, last_payments={i: u['last_delivery_tick'] for i, u in end.items()},
                   banks=[sum(u['delivered_salvage'] for u in end.values() if u['player'] == s) - (miners - 3) * 50
                          for s in (0, 1)])
    if windows[0] == windows[1]:
        summary['window'] = [windows[0], ticks]
    (out / 'deliveries.json').write_text(json.dumps(summary, indent=2))
    print(f"Confirmed deliveries {later} from ticks {windows}, banks {summary['banks']}")


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path, default=ROOT / 'build/windows')
    parser.add_argument('--miners', type=int, choices=(5, 6), default=5)
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    verify(args.build.resolve(), args.out.resolve(), args.miners)
