# Movement, performance and peer review, 2026-12-14

## Exact arrivals

I saved the MSVC Release executables and ran 177 crossings per version
with seed 42 for 4,000 ticks on Scale128. Evidence under
`artifacts/passage-2026-12-14/audit` includes measure.py, compare.py,
wait.py and the corresponding diff and wait logs. Each case name gives
walkers per side, host start tick and guest start tick. All baseline
state traces match the previous pair build byte for byte. Across the
comparisons I checked both command blocks and the setup bytes outside
the content identity, all 7,862 assigned goals and full health.

| Version | Arrivals | Complete | Added | Lost | Earlier | Later |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 786a2cb, 40bb557f | 4,654 | 116 | 0 | 0 | 0 | 0 |
| lanes, 0938e73e | 5,390 | 128 | 773 | 37 | 46 | 18 |
| retry, 1778329b | 5,228 | 127 | 574 | 0 | 0 | 0 |
| phase, 45c10e4b | 5,403 | 130 | 749 | 0 | 69 | 49 |

The first attempt lost 17 arrivals in 24_0_2 and 20 in 24_2_0.
At tick 632 in the former, walkers 11 and 35 moved only 352 coordinates
from the pair. The previous tick's wait counters still recorded a
stationary group. At 582 in the latter, the nearest moving walker was
over 1,400 away but 11 and 35 began to move two ticks later. In each
case 9 and 33 had direct goal paths and no detour. Checking the pair
alone cannot detect the nearby opening. See lanes-inspect and next.py.

Deferring the change to ordinary retry phases fixed these losses.
Requiring the same walker to also be a follower transaction root left
both one-tick starts at 24 per side unchanged. The independent phase
loop recovers both, finishing by 1,204 and 1,383 respectively. In
19_1_0, the first trace difference is at 451. Walkers 9 and 28
step sideways at 452 and 453. They share x=16384 at 455 with exactly
128 separation. All 38 finish by 1,069. The longest pending wait
for any walker in this crossing fell from 3,618 to 161 ticks.

The phase build adds 371 host and 378 guest arrivals. Individual
cost still matters. Walker 4 in 22_8_0 takes 174 ticks longer and
its longest wait rises from 274 to 360 even though the group finishes
eight ticks sooner. Of the same 4,654 arrivals, 37 have longer waits
and 69 have shorter waits. In 28_0_0 all 56 arrive, but the longest
wait is 41.2 seconds. At 28_3_3 only 32 arrive.

A second sample under control and variant covers 19, 23, 24 and 28
per side. For each I added starts 4/5, 5/4, 3/0, 0/3, 4/0, 0/4,
20/22 and 22/20. Removing the four repeated 0/0 controls from
variant-diff.json leaves 32 additional starts with 606 to 1,401
arrivals out of 1,504, none lost. These samples cannot establish
an upper bound on service time.

## Safety and performance

I checked the eleven repeated traces in phase-swept, including both
dense cases, the two failing 48-unit controls from the first build,
and the slower 22_8_0. Full ledgers pass the independent command,
goal, speed, swept terrain and relative collision checks. In
phase-interrupt, for each of 9 and 28 I separately issued Stop, Hold,
Move or QueueMove at tick 451 plus 0, 1, 2, 5 or 9. All 40 trials
pass through 16 more ticks. The ten queue checks verify the current
goal and a pending Move plus every swept step. They do not test
eventual execution of that queued leg.

The combined maneuver is safe to propose because perpendicular
separation retains the original axis clearance. Subsequent movement
is checked against live sweeps each tick. The two detours can be
interrupted independently. The grant uses at most eight eligible
retry roots and takes at most one pair per tick. An empty detour and
a reset blocked counter at the scheduled phase do not prove that
a visibility search ran. The local search can reject a window early.
The previous-tick wait check can still miss fresh movement. Grant
fairness amid repeated retries and changing blockers remains open.

The dense state traces are unchanged. No walker crossed beyond
the far expanded wall edge or reached its slot. 183 of 200 and
362 of 500 had pending idle tails above 3,000 ticks. The last movement
was at 1,619 and 3,998 respectively. Under concurrent work the phase
build measured p95/p99 step times of 2.663/3.117 and 8.493/14.853 ms.
After motion audits I replayed both cases sequentially using the final
Release 684ff5d9. Both complete traces matched. The new runs measured
2.567/2.966 ms and 3.887/4.633 ms, with peak resident bytes 5,652,480
and 5,959,680. One 500-unit step took 12.941 ms. See dense/summary.json.
These are development host diagnostics. The stalled groups, variation
under load and lack of a reference machine preclude acceptance.

## A smaller failure after passage

In phase/20_0_1.vfr the two sides now pass, but three friendly walkers
stop at z=16384. Walker 1 at x=27264 and 18 at 27392 want to travel
east while 17 at 27520 wants to go west. At tick 1400 I issued
Move to (27136,16384) for 1 and (27392,16512) for 18, then restored
their original goals at tick 1404. Both reach the intermediate
points after four steps. Walker 17 moves at 1406 and enters the
vacated middle position at 1409. The path then pauses again briefly,
yet all 40 finish by 1460. Restoring after only one, two or three
ticks delivers the original 37. See phase-brief and phase-shortest
for the full 4,000-tick sweeps. In a separate 50-tick experiment,
either displacement alone leaves 37 at 1,800 while both recover 40.

Try a bounded three-walker yield near assigned slots. Validate the
perpendicular exit and the backward clearance together, then recheck
every step. A temporary Move command resets order state and may
produce a different result from a detour. Retain exact goals,
Stop/Hold immunity, independent interrupts and a no-space control.

## Native peer watchdog

I read the raw peer results for 23 cases in network, checked the
four binary digests against build/headless and compared the replay
traces to their respective peer traces. Each pair has separate PIDs.
For completed cases the peers confirmed all ticks with identical
recordings and state traces. See check_net.py, polls.py,
udp-review.json and polls.json under audit.

Disconnecting one peer at 25 led to timeout at 27 or 29 with two
or four ticks of buffering. The surviving peer reported progress
ages of 2000.975 and 2002.296 ms, last frames 26 and 28, last
checksum 24 and no next frame buffered. Its longest poll gaps
were only 11.783 and 15.535 ms. Incompatible sessions stopped
before any tick. Altered checksums were detected at 25 and 100.

At 80 ms RTT with 20 ms jitter and 1% synthetic loss, each peer
timed six commands. Their p95 values were 101.921 and 104.897 ms.
At 160 ms the peers recorded six and eight stalls. Increasing
the delay to four ticks removed stalls in this sample but raised
command p95 above 202 ms. During withheld-frame the host reported
command p95 102.011 ms yet one tick interval of 465.618 ms. Its
longest poll gap was only 12.620 ms. Those measurements identify
different kinds of delay.

The watchdog samples before receiving pending datagrams and reports
the latest received frame or checksum, including a valid duplicate.
Reordering can move that number backwards. A false buffered flag
cannot rule out an undrained packet. These short loopback trials
do not diagnose the previous 1,173-tick failure retrospectively.
The separate isolated crossing, physical networks and sustained
matches are outside this review.
