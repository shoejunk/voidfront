# Movement, simulation cost and transport review, 2026-12-15

I saved the baseline MSVC Release executable before development. Evidence
is under `artifacts/slots-2026-12-15/audit`. The labels below are executable
stems in that directory. The first eight hex digits identify each SHA256.
The case names give team size, host start tick and guest start tick.

## Exact arrivals and waits

I ran 4,000 ticks of Scale128 with seed 42 for each of 209 starts per
version. All original 177 command recordings and 32 additional starts
reproduced the previous day's complete inputs and traces byte for byte.
Across versions I checked each command block and setup byte outside
content identity, all 9,366 assigned goals and full health.

| Build | Arrivals | Complete starts | Added | Lost | Earlier | Later |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| base 684ff5d9 | 6,804 | 158 | 0 | 0 | 0 | 0 |
| allies 6a0da825 | 6,812 | 159 | 8 | 0 | 1 | 0 |
| final f9b560ca, allied search only | 6,812 | 159 | 8 | 0 | 1 | 0 |
| step 857849aa, both changes | 6,812 | 159 | 8 | 0 | 10 | 0 |
| verified ca942bfe, final headless | 6,812 | 159 | 8 | 0 | 10 | 0 |

The two allied-search builds had identical traces. See `run.py`,
`run4.py`, `check.py`, `compare.py`, `wait.py` and `summary.log`.
The original 177 rose from 5,403 to 5,411 arrivals. The extra 32 kept
1,401 of 1,504. All eight gains and all ten earlier arrivals were on
the host side. Only four starts changed hashes.

- In 20_0_1, walkers 1, 17 and 18 finish. The longest wait shrinks
  from 2,901 to 192 ticks. Walkers 2 and 3 arrive 19 ticks earlier.
- In 28_3_3, walkers 5, 7, 18, 19 and 23 finish. The remaining
  19 are stuck at the crossing, with a longest wait of 3,627 ticks.
- In both 28_1_0 and 28_5_4, four walkers arrive earlier, by up to
  280 ticks. Two per start also reduce their longest wait. All other
  previously successful walkers retain their previous longest wait.
- The 174-tick penalty from the previous run on walker 4 in 22_8_0
  remains. It arrives at 1,383 and waits up to 360 ticks. In 28_0_0
  walker 55 still waits 824 ticks or 41.2 seconds.

## What the two changes resolve

Plain 20_0_1 reproduced the retained slots-40 input exactly. The allied
search alone prevents a lock. Walker 2 peels north at 1,079 and all
40 finish at 1,165. To test recovery after a lock, I reissued 2's
original Move at 1,077. At 1,119 the same blocked 1/18/17 line forms.
In the allied-search build 1 steps north at 1,141 and all finish at
1,245. This route uses available space without replacing anyone's order.

Reissuing two ticks earlier revealed a distinct failure. Both the
baseline and allied-search builds get 36. In `final-jam/1075.vfr`
walker 3 circles with a 24-tick position period from 1,400 to 4,000.
Its exact goal is only 127 coordinates south of 17. In `loop`, moving
17 north one coordinate and restoring its original Move one tick later
recovers all 40 at every phase from 1,400 through 1,423. Staying put,
moving south one, moving 18 instead or holding 3 for up to 48 ticks
failed the sampled controls. The commands reset movement history.

With both changes, 3 enters (27520,16512) at 1,059 while 17 shifts
from z=16385 to z=16384, leaving exact clearance. This happens before
the 1,075 reissue. It prevents the orbit. The 1,075 and 1,077 commands
now finish by 1,166 and 1,246. Reissuing once at each tick 1,040–1,088
gives 49 complete starts against zero on the original build, 1,810
to 1,960 arrivals, 78 earlier and none later. Compared with the
intermediate allied search, 53 previously successful walkers take
longer by up to 81 ticks, 120 take less time and 12 more arrive.
See `base-span-step-span.json` and `final-span-step-span.json`.

The new yield checks an unqueued finishing step. The yielding walker
must already be waiting and an extra axis displacement must reduce
its Manhattan distance to goal. Removing the root from the local
wait check leaves the other nearby traffic checks in place.
The relative sweep and complete transaction revalidation still apply.
Other group members may retain queued orders. The bounded search
cannot guarantee fairness, especially during sustained movement.

I checked the repeated full traces and independently audited goals,
speed, terrain and relative swept movement in `step-swept` and
`step-control-swept` for the four changed cases, two reissues and
both dense streams. The first batch tried 28_3_3 before generation
finished. The second batch completed that case. In `step-edge`, I
issued Stop, Hold, Move or QueueMove separately to 3 and 17 at
1,057, 1,058 and 1,059. The 18 nonqueue tests pass 32 ticks beyond
interruption. All six queues reach the old goal and then the new
one with valid sweeps. Queuing 3 before the early step defers its
first arrival until 1,078. The prior `interrupt` sample of 32 tests
on 1 and 2 used the intermediate build.

## Scale and next crossing

The 200 and 500 traces stayed identical to baseline. No unit reached
the opposite expanded wall edge or an assigned slot. Pending idle
tails over 3,000 ticks affect 183 and 362 units. Last movement occurs
at 1,619 and 3,998. In `step-diff.log` simulation p95/p99 step times
were 2.127/2.280 and 3.088/3.428 ms. Peak resident bytes were
5,623,808 and 5,988,352. I repeated all 209 starts on the final
headless executable used in the network tests. Every trace matched
the earlier step build. Under concurrent testing this repeat measured
2.514/2.864 and 3.582/4.018 ms. See `step-verified.log` and
`verified-diff.log`. These stalled streams on development hardware
cannot validate representative battle or rendering budgets.

The smallest remaining loss of service in the 209 starts is 18
walkers. In `step/25_2_0.vfr` only 32 of 50 arrive. Walker 23 at
(16260,15739) is exactly 128 west of enemy 31 at (16388,15620).
Moving 23 south by eight at 1,200 and restoring its original goal
at 1,201 leaves 32 arrivals. Nine permits exact clearance at z=15748.
Walkers 7 and 23 head south at 1,204 and 48 follows at 1,209.
All arrive by 1,833. Every displacement from one through eight
failed and nine through 32 succeeded. See `step-bound-swept` for
plain and both boundary controls. A zero-distance Move in the first
exploratory run permitted combat and was excluded.

Try a bounded lateral step along the face of the opposing blocker
when direct progress fails. Require an actual swept opening into a
continuation, avoid displacing stopped orders and test the similar
25_0_8 case. There only 32 walkers arrive after 23's 32-coordinate
probe. A 128-coordinate move over four ticks clears all by 1,950.

## Transport

I checked 46 native reports across 23 cases, their pair PIDs, all
four executable digests, replay traces and complete peers' identical
recordings and tick confirmations. See `check_net.py` and `polls.py`.
Incompatible setup stopped at zero. Injected desync was detected
at 25 and 100. After a disconnect at 25 the host timed out at 27
or 29 without a buffered next turn. The maximum polling gap across
these 46 reports was 7.710 ms.

At 80 ms RTT with synthetic 20 ms jitter and 1% loss, command p95
was 101.800/107.001 ms with one 5 ms guest stall. At 160 ms RTT
the peers recorded 10 and 8 stalls. Four ticks of input delay
eliminated those stalls in the sample but raised command p95 above
200 ms. The withheld-frame host recorded 101.933 ms command p95
despite a 488.063 ms tick interval. These short loopback samples
leave physical networks, long matches and the earlier 1,173 timeout
open.

In `udp40` two distinct processes each consumed one local command.
Both recordings equal the combined source. All six state traces
agree through tick 1,600 at 7fd9ac5c336f9bee. The CLI summary uses
the separate Sim::hash value. The six-tick shift finishes all 40
at 1,206 against 1,287 in the baseline shift probe. No peer stalled,
but maximum poll gaps reached 45.240/17.321 ms. Concurrent work
included the 209-start repeat. No isolated latency claim follows.
