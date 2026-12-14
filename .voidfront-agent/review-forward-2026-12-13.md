# Movement and network review, 2026-12-13

## Crossings

I compared the starting MSVC Release at f9c218b (SHA256 ef89f300...),
forward-only and combined pair builds. The last executable matches
the rebuilt headless Release, SHA256 40bb557f..., content 1f9d798f42cc7798.
Evidence is under artifacts/forward-2026-12-13/audit, including
measure.py, fast.py, compare.py, fairness.py and the two diff logs.
All 176 baseline traces match the prior ranks audit byte for byte.

Each run covers 4,000 ticks of Scale128 with seed 42. File names
give the walkers per player, host tick and guest tick. Both orders
start on tick zero for 1 through 30, 100 and 250 per side. For 13
through 30 I also delayed both orders by 3 or 20 ticks, or just one
of them by 1, 2 or 8 ticks. The 177th crossing is 20_20_22. All
7,862 goals and all recording bytes outside the content identity
matched. Every walker retained 100 health. I counted exact endpoints
and compared last motion ticks for walkers reaching the same slot.

| Build | Arrivals | All arrived | Changed traces | Earlier | Later |
| --- | ---: | ---: | ---: | ---: | ---: |
| Before | 4,594 | 113 | 0 | 0 | 0 |
| Forward | 4,628 | 115 | 2 | 0 | 2 |
| Pair | 4,654 | 116 | 13 | 41 | 52 |

Neither change lost any arrivals. The forward window recovered
17 in 25_0_0 and another 17 in 24_3_3, completing by 1,517 and
1,395. Both 24_8_0 runs finished by 1,448. The combined version
gained 31 host and 29 guest arrivals. Of existing arrivals, 25 host
and 27 guest walkers took longer. The worst was 48 in 29_8_0, from
953 to 1,020. Its longest pending idle interval stayed at 106 ticks.
The 18_3_3 group now finishes 13 ticks later. Issuing both 25-walker
orders on tick 3 still strands 24. A shifted start can change the
outcome even though both orders are simultaneous.

In the baseline 20_20_22 replay only 14 arrive. Walkers 17 and 37
move in a 26-tick cycle. They take turns toward z=16710/16712,
then back to 16856/16854. Reissue just 17's unchanged Move at 800
and the loop persists. Reissue it at 1,500 and 17 heads north at
1,503, followed by 37 south at 1,504. All arrive by 2,202. See
cycle.py and before-swept. Waiting walkers 14 and 34 are inside the
320-coordinate neighborhood but beyond the 192-coordinate reach of
either walker this step at the southern reversal. The combined build
allows a retry delay in that situation. All arrive by 1,322.

The new search uses the same integer window for collection and
visibility, and retains the eight-grant budget. The clipping axis
follows the final goal. A terrain turn toward the clipped side can
still leave a prefix outside the window. Older requests are preferred
among eligible requests, but a fresh request can miss its phase or
repeatedly exceed capacity. These tests do not bound service time
or establish starvation freedom. The twelve checks in
pair-swept/review.json repeat full state traces and inspect commands,
swept relative clearance and terrain on selected rows and controls.

## Dense performance

Both dense traces were unchanged. No walker ended beyond the far
edge of the expanded wall or at its goal. 183 of 200 and 362 of 500
still had over 3,000 consecutive pending idle ticks. The last motion
was at 1,619 and 3,998 respectively. Counting late motion as progress
would misrepresent these endings.

The combined headless run measured all-step p95/p99 at 3.058/4.604 ms
and 3.732/4.478 ms. Four and one ticks exceeded 8 ms. Peak resident
bytes were 5,636,096 and 6,008,832. The forward-only 500 case had
p95 4.040 ms. The original runs measured 2.078/2.237 and 2.914/3.145
ms. Concurrent builds, audits and test load varied, so these differences
cannot establish a cost regression or clear the performance gate.

## Next failure

In pair/19_1_0.vfr only 2 of 38 arrive. Walker 9 at (16320,16128)
faces 28 at (16448,16128). Reissuing 9's goal at 800 does nothing.
Move 9 north 32 and restore its opening (27264,16512) at 801, or
north 63 and restore at 802. Both still deliver two. Move north 64
and restore at 802 and all arrive by 1,515. The successful ledger
shows 28 stepping south at 825 and 826, then both moving at 827.
At 828 they share x=16384 with exact clearance at z=16064/16192.
A 64-coordinate move south for 9 also works, finishing by 1,510.
See pair-long-19_1_0, pair-two-19_1_0 and analyze.py. Keep identical
restore ticks when comparing 63 and 64. Holding a completed 32 move
an extra tick lets Stop damage 28, invalidating that control.

Test whether settled opposing Move pairs can yield one radius each
when both parallel lanes and both lateral sweeps are clear. Continue
validating live steps and preserve the queued destination. In the
other failure pair/26_0_0.vfr, 26 of 52 arrive. A static route for
8 via (16335,16047) and (16591,16047) clears every footprint, using
512 lookahead, 64 margin, 128 behind and 320 to each side. See
forward.py. Shifting 8 south one step at 800 and restoring at 801
only recovers three. Frozen geometry alone cannot predict arrivals.

### Paired Move experiment

I screened all 177 final states for stalled opposing Move pairs in
contact on the x axis with the same z. For each side I checked a
64-coordinate lateral segment followed by a 256-coordinate forward
segment against the other frozen expanded footprints and terrain.
Each pair retains 128 clearance while separating, then passes in
parallel at that clearance. Twenty incomplete cases admit at least
one orientation, 37 alternatives total (lateral.py, lateral.json).

In paired.py, issue two single-unit Moves at tick 800 and restore
the two original goals at 802. All 37 experiments added at least
eight arrivals and lost none, with full health and unchanged goals
at 4,000. Twenty-eight delivered all walkers. When the eastbound
walker moves south and westbound moves north, all twelve one-tick
staggers at 19 through 24 per player finish. On the opposite hand,
21_1_0 leaves walkers 22 and 40 near their destination and 24_0_1
leaves eight. At 28 per player, both alternatives clear the original
simultaneous crossing but neither completes 28_0_8.

See paired/summary.json and pair-lateral-swept/review.json. I also
checked every ledger position and replayed all hashes for five
selected rows, including both orientations of 21_1_0. Explicit orders
clear pending routes. Their effect on the waiting counters and
detours may differ from an automatic yield. The screening uses final
positions, while the intervention is earlier. Revalidate eligibility
at the actual grant tick before generalizing this result.

## Separate UDP peers

Ignore the initial network folder. Its mixed-80ms used an older
Debug content identity, and the debug-clean archive was rejected.
The net-final manifest has new Debug hashes and matches the combined
Release. I checked the raw results and complete traces of the
23 scenarios with audit/udp.py. Fault cases rejected incompatible
settings before tick one. Injected divergent hashes surfaced at 25
and 100. Disconnect at 25 led to timeout at 27 or 29 according to
the input delay.

With 20 ms jitter and 1% injected loss, the 120-tick mixed-80ms
run reported 102.433/101.295 ms command p95 on just six commands
per player. The guest still stalled three times for 35 ms. At
160 ms the peers stalled eight and six times. A four-tick delay
avoided stalls in that sample but raised p95 to 205.993/202.318 ms.
In withheld-frame the host stalled 435 ms while its command p95
remained under 103 ms. Sparse command measurements miss pauses.

Each crossing below has two distinct PIDs and ports, separate
single-owner inputs and identical applied recordings. I parsed
both command blocks and compared their bytes to each local input.
All six state traces per exchange are identical to the first 1,600
ticks of my independent 4,000-tick recording, including the case
where only 26 arrive. Both peers confirmed every tick. See
udp-review.json and intervals.json under audit.

| Case | Final hash | Guest stalls | Guest stalled ms | Host max interval ms | Guest max interval ms |
| --- | --- | ---: | ---: | ---: | ---: |
| late-40-20 | 2b7e5daf09af5a35 | 18 | 719 | 144.332 | 167.397 |
| stagger-48-3 | b18d7473f858d724 | 37 | 2250 | 194.127 | 180.109 |
| ranks-50-20 | 4213d5a095059c8d | 35 | 1928 | 200.989 | 205.339 |
| ranks-50-3 | 77ad17e2c8e38ab9 | 6 | 289 | 139.137 | 120.298 |

Debug hosts reported zero stalls, but the first three hosts had 8,
28 and 22 tick intervals over 100 ms, all between ticks 465 and 592.
The corresponding six Debug reader runs had no step over 17.591 ms.
The fourth exchange had two such intervals at 1,303 and 1,375.
Its first Debug reader exceeded 100 ms at 808. The timing reports
cover different work. net/session.cpp counts waits for unavailable
frames or verification lag, while intervals also include local work
and scheduling. Only one input per player was timed. Repeat in
isolation before attributing these pauses. Synthetic traffic,
development hardware and concurrent workloads leave physical-link,
sustained match and frame pacing claims open.
