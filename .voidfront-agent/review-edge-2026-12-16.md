# Independent movement and transport review, 2026-12-16

I tested MSVC Release snapshots in `artifacts/edge-2026-12-16/audit`.
Each label is an executable stem. Use the first eight SHA256 digits
below to distinguish the candidates. The live transport build is
`verified`, protocol 14, content `ae326c41acbf053d`.

## Crossing results

I regenerated 209 Scale128 starts for each build. Each uses seed 42
and 4,000 ticks. A case name gives walkers per side, host command tick
and guest command tick. My baseline recordings and traces match all 209
prior verified cases byte for byte. I compared all command bytes outside
content identity, final health, exact goals and exact arrivals across
versions. Each of the 9,366 walkers retained its assigned slot and full
health. See `run4.py`, `compare.py`, `wait.py` and `summary.log`.

| Build | Complete starts | Arrivals | Added | Lost | Delayed | Earlier |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| base ca942bfe | 159 | 6812 | | | | |
| slide eefc2617 | 162 | 6853 | 57 | 16 | 37 | 82 |
| diameter cd1147e4 | 163 | 6887 | 75 | 0 | 28 | 70 |
| column 35f86b2e | 163 | 6887 | 75 | 0 | 5 | 7 |
| near 3bcf4a52 | 178 | 7286 | 474 | 0 | 74 | 116 |
| verified a4658de3 | 178 | 7286 | 474 | 0 | 74 | 116 |

The 32-coordinate continuation lost 16 prior arrivals in 25_2_0.
Checking 128 ahead fixed this. Waiting for traffic within six tiles
instead of four reduced delays. Including opposing faces less than
one normal step away added another 399 arrivals, with a delay tradeoff.
The near version advances both axes toward the goal. A planned corner
can extend along another obstacle, up to three trials. Actual movement
still uses live sweeps. None of this guarantees future space.

Each side gained 237 and delayed 37 relative to base. All 34 changed
cases passed independent terrain, speed, order, slot and relative
sweep checks on repeat, with matching state traces. Every near trace
matched verified. See `near-swept/review.json`, `near-verified.json`.
All 49 prior slot reissues retained identical traces and all 1,960
arrivals. In an additional phase check I added 0 through 15 ticks to
both command times in 25_2_0 and 25_0_8. This includes those two
original starts. Completions rose from 15 to 30 of 32 and arrivals
from 1,248 to 1,532, none lost or delayed. Two starts still get 16/50,
25_7_5 and 25_8_6. See `base-phase-near-phase.json`.

In 25_2_0 the final solution starts earlier than the manual probe.
Walker 33 moves south at 773 past 8, separated by 135 horizontally
and 25 vertically. It reaches z=16023 at 776 and moves west. All
finish by 1,593. In 25_0_8 I tested the second boundary on base.
Moving 23 south 54 at 1,200 and restoring the goal at 1,202 left
32 arrivals. Moving 55 gave 50 by 2,014. On near, 23 moves south
32 then 23 at 913 and 914, clearing 48 at exactly z=15840. All
finish by 1,660. See `base-bound-swept` and `summary.log`.

I independently issued Stop, Hold, Move and QueueMove to 33 and 8
at 771–774 and 23 and 48 at 911–914. The 48 nonqueue cases passed
32 ticks of command and clearance checks. All 16 queued cases
completed both legs with valid sweeps. See `near-interruption`.

### Delays and cost

Of previously successful walkers, 62 increased and 80 reduced their
longest wait. The largest increase is 77 ticks for 13 in 20_3_3.
Walker 55 in 28_0_0 improves from 824 to 622 ticks (41.2 to 31.1
seconds). Walker 4 in 22_8_0 still arrives at 1,383 after a longest
wait of 360. The prior 174-tick delay there remains.

The largest new delay is 340 ticks or 17 seconds for 3 in 30_0_8.
Its longest wait stays 392 ticks. The regression comes from repeated
waits of 127, 27, 124 and 93 ticks between 875 and 1,252. The walker
arrives at 1,644 instead of 1,304. See `lag.log`. Track cumulative
delay alongside the longest wait.

Neither dense unmodified stream ever reaches the opposite expanded
wall edge. Pending idle tails over 3,000 ticks change from 183 to
188 at 200 and 362 to 357 at 500. Sim step p95/p99 in milliseconds
was 2.058/2.241 and 3.105/3.511 for near. The verified repeat under
concurrent load gave 2.267/2.571 and 3.561/4.035, with peak resident
bytes 5,652,480 and 5,955,584. These are stalled headless samples
on development hardware. The representative battle gate stays open.

## Group approach experiment

In 26_0_1 no walker crosses. At 350 I issued both groups a Move to
their original x and opposite z offsets from their original target.
Restoring their original formation commands at 430 produced 52
arrivals by 1,558 for host +256, guest −256. The zero-offset control
still gets zero. Both directions at 256, 512, 1024 and 2048 succeeded.
The same offsets at 700 restored at 780 all failed. See `groups.log`.

At 200 and 500, I instead offset the original command at zero and
restored it at tick 420. Only the z target changed on each side.
All trials below use opposite guest offsets and full original goals
at the end. See `near-groups`, `dense.log`, `large.log`, `mass.log`.

| Walkers | Host z offset | Beyond far edge at 4000 | At exact goal |
| ---: | ---: | ---: | ---: |
| 200 | 0 | 0 | 0 |
| 200 | 2048 | 11 | 11 |
| 200 | 3072 | 200 | 200 |
| 200 | 4096 | 200 | 187 |
| 200 | 5120 | 200 | 200 |
| 200 | −5120 | 200 | 193 |
| 500 | 5120 | 444 | 423 |
| 500 | −5120 | 417 | 407 |
| 500 | 6144 | 387 | 366 |

I replayed both +5120 cases with the final executable and independently
checked every sweep and assigned slot. At 200 the first passage entries
are at 340/339. Median entry z is 17087.5/15639.5. Only 21 have crossed
the far edge by tick 420. The rest keep moving after restoration, all
arriving by 1,141 with longest wait 177. At 500, 216 hosts and 228
guests cross. Changing restoration from 420 to 400 or 440 cut arrivals
to 146 or 301. See `near-groups-swept/review.json`, `entry.log` and
`timed.log`. These are different commands that reset movement history.
They demonstrate a feasible approach, with strong timing sensitivity.
Try opposing entry bands before contact while preserving actual goals
and queues. Use passage occupancy and progress to release the approach.
Check both orientations, interruptions and all original starts.

## Transport

I checked four native executable digests, process pairs, all 46 peer
reports, available replay traces, watchdog values and complete pairs'
identical inputs and confirmed hashes. See `check_net.py`, `polls.py`
and `network.log`. Incompatible sessions stopped at zero. Injected
desync was detected at 25 and 100. Disconnect at 25 timed out at
27 or 29 without the next remote frame buffered. The largest poll
gap was 58.403 ms across the 23 cases.

The 80 ms RTT, 20 ms jitter and 1% loss case had command p95
101.965/101.463 ms with no stalls. At 160 ms RTT the pair stalled
7/8 times. Four ticks of delay eliminated those stalls but raised
p95 to 205.350/209.793 ms. The withheld-frame host showed a 487.047
ms tick interval despite 101.902 ms command p95.

In udp50 each process supplied its own single command. The recordings
matched the combined input and all six traces matched through 1,800
confirmed ticks at c7e9ee7fe27ccbe2. The host stalled once for 34 ms.
The guest stalled 25 times for 889 ms and reported 1,933 retransmits.
Max poll gaps were 78.590/63.716 ms. Concurrent testing was active.
The earlier timeout at 1,173 remains unresolved.

I also checked the five Windows suite fingerprints, six process pairs,
available replay traces and complete recordings in `client.py`.
The 80 ms case had three inputs per peer, execution p95 141.851/142.012,
display 154.145/153.374 and feedback 4.186/3.640 ms. The held-frame
pair stalled 533/441 ms. Disconnect stopped both at 52 with only 49
confirmed. These short scripted loopback samples leave physical links,
long matches, human responsiveness and shipping quality unverified.
