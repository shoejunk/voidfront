# Movement and performance review, 2026-12-12

## Test population

I ran the Release executable at 4d4e503 and the experimental builds
against the same 176 Scale128 command streams. The starting executable
matched the previous final executable byte for byte. Seed 42, 4,000
ticks, 1 through 30 walkers per player plus 100 and 250, simultaneous.
For 13 through 30 I also delayed both players by 3 or 20 ticks or
just one by 1, 2 or 8 ticks. All 7,822 goals and all command bytes
outside the content identifier must match. The comparison counts
living units exactly at the assigned slot and checks full health.
It reads every state hash and uses last motion for arrival timing.
A separate motion audit examines selected cases for swept conflicts.

Evidence lives in artifacts/stagger-2026-12-12/audit. Folder names
denote the build, file stems give roster size per side and both start
ticks. See measure.py, compare.py and each build's -diff.json and
-diff.log. Prior small baseline is in the 2026-12-11 crowd audit.

## Experiments

The baseline settled 4,118 slots and 101 complete groups. Skipping
visible obsolete turns (turn) recovered only the three walkers in
20_0_2. It changed 47 previously complete traces. Adding a 576 window
(tight) recovered 442 arrivals and lost two, both in 24_0_2. Additional
384 and 320 windows (small) recovered 476 and lost two others. These
two were in a previously complete simultaneous crossing at 24 per side.
Walker 1 in the 16-per-side simultaneous case arrived 176 ticks later
in each of these trials. In tight it spent 416 ticks still versus
242 before, even though its whole group finished 97 ticks sooner.

The small build strands 22 and 45 among stationary allies at their own
destination. Each can travel along z=16640 between two rows exactly
256 apart before turning to z=16768. I sent each separately toward
its assigned x along that tangent at tick 1,500 and restored its goal
at 1,520. Each reached its slot at 1,524. Restoring after only one tick
left each stranded. See tangent.py and small-24. The column trial
recovers the simultaneous case but repeats this failure for 24_8_0.
A full three-by-three patch can exceed the stationary planner's eight
obstacle cutoff despite room for a tangent move.

## Final candidate and limitations

The ranks executable (SHA256 starting 409cdd79) uses prior wait
history and tick-start positions to test nearby Move orders before
the extra windows or a stale turn refresh. This says little about
whether a unit will move during the current tick. Every committed
step still needs the live sweep checks. The ninth stationary blocker
allows 22 and 45 in 24_8_0 to arrive at 1,448 and 1,433 respectively.
The ordinary 24 per side stays complete. The two-tick delayed 20 per
side reaches all 40 by 1,128. At 18 per side with player 1 one tick
late, all 36 settle by 1,408.

Across 176 comparisons, 4,580 arrive, up 462, with no previous
arrivals lost. 113 groups complete. Of 92 changed traces, 33 were
already complete before. 323 arrivals are earlier, 186 later. At
23 per side starting on tick 20, walker 27 runs 142 ticks later
than before, the largest delay. The simultaneous 22-per-side group
finishes at tick 1,453 instead of 1,325. Faster progress in some
jams does not establish responsiveness.

The separate 529-row comparison (ranks-sweep.csv) is byte-identical
to the previous final sweep including 54 late Stop, Hold and
AttackMove controls. ranks-swept/review.json records full command,
terrain and relative clearance checks and matching replay traces for
24_8_0, 24_0_2, 25_0_0, 22_0_0, 18_0_1 and the three controls below.
All are local Release runs. Cross-build and network agreement require
separate tests.

Both dense crossings still have zero exact arrivals. Their traces
first change at 438 (200 units) and 496 (500). Nearest-rank step p95
and p99 over all 4,000 ticks were 2.426 and 2.862 ms for 200, 3.239
and 3.612 ms for 500. One tick exceeded 8 ms at 200. Peak headless
working sets were 5,627,904 and 5,980,160 bytes. Concurrent workloads
and development hardware limit interpretation. No rendered frame,
live battle or reference-machine gate follows from these observations.

## Next reproducible jam

In ranks/25_0_0.vfr, 33 of 50 arrive. Walker 23 is at (16342,15742).
At tick 1,500 reissuing its original (27520,17024) leaves only 33
(ranks-same/shift-23-0.vfr). Move one coordinate to (16342,15743),
restore the goal at 1,501 and all 50 arrive by 2,078
(ranks-shift/shift-23-1.vfr). A one-tick order toward (16342,15870)
moves it 32 coordinates and all settle by 2,044
(ranks-25/pulse-23-1.vfr).

window.py uses rational segment checks on the frozen plain finish.
Radii 640, 576 and 384 each contain 17 rectangles including terrain.
A 320-coordinate prefix lands inside 30. A 512 prefix with radius
576 and a trailing extent of 256 yields 15 rectangles by excluding
1 and 3. The path via (16342,15826), (16737,15826), (16854,15800)
clears all units and terrain. Test forward-biased bounds with matching
collection and routing windows, then validate actual execution and
regression timing. This is static feasibility only. The wider crowd,
performance and shipping gates remain open.

## Independent UDP and replay review

Under artifacts/stagger-2026-12-12 I checked the completed exchange
folders for late-40-3, one-late-36-20 and crowd-50-20. I checked
distinct process IDs and ports, split input SHA256s, command lengths,
owners, tick offsets and reconstruction from the two individual
commands. Each peer archive is byte-identical to the combined source.
In each exchange all six raw traces (two peers, Debug, Release, two
replays) agree byte for byte, numbered from 1 through 1,600, and both
peers confirmed all 1,600 hashes. Orders at ticks 3 and 5 led to
ae140e43f011fb78. At 20 and 21 the result was bd3ca94750937b40.
At 20 and 20 it was 4213d5a095059c8d. This check covers the exchange
artifacts, excluding any subsequent motion audits and late-40-20.

The 50-walker peer 1 logged 1,410 retransmissions, four stalls totaling
126 ms and a maximum tick interval of 119.35 ms. Peer 0 reported 87
retransmissions and no stalls. These counts warrant an isolated repeat
before attributing delays to the transport. The crossing exchanges
supply only one latency observation per player.

In network/mixed-80ms and mixed-160ms the respective 120-tick peer
traces matched under 20 ms one-way jitter and 1% simulated loss.
The former reports 102.18 and 101.25 ms execution p95 from just six
samples per player. The latter stalled 9 and 10 times. In withheld-frame
peer 0 stalled 438 ms despite a 102 ms command p95, then both traces
matched. Scripted sparse latency samples can miss substantial pauses.
The desync injection reported unequal hashes at 25, the terminal
variant at 100. The disconnect at 25 produced a timeout at 27. Wrong
content, protocol, map setup and delay all failed at tick zero. This
is evidence for selected synthetic loopback scenarios only. It cannot
clear physical-link, rendered feedback or 30-minute match gates.
