# Independent simulation and performance review, 2026-12-11

## Verdict

The two search windows recover the original crossing and many nearby
rosters. The dynamic pathfinding gate stays open. A one-tick difference
in departures can still strand almost the entire formation. Neither
dense crossing delivers any exact arrivals in 4,000 ticks.

## Evidence

Release build 8272494 and the candidate with content e71274d3b7879230
ran the same 176 Scale128 crossings, seed 42, for 4,000 ticks each.
The ordinary case covers 1 through 30 walkers per player plus 100 and
250. At 13 through 30 each, eight additional cases delay both players
by 3 or 20 ticks, or delay just one player by 1, 2 or 8 ticks.
The review compared command bytes excluding the content identifier,
all assigned goals, final health, exact positions and motion times.
Every unit retained full health. Of 7,822 slots, exact arrivals grew
from 2,108 to 4,118. Complete groups grew from 18 to 101.
All 18 previously complete cases retained all hashes. Of the 90 traces
that changed, no previously arrived unit lost its slot. Another 117
arrived earlier and 24 arrived later.

The longest delay was 67 ticks for walker 18 at 20 per side when
player 1 departed two ticks later. At 524 it was at (16324,16889)
in both builds. At 525 the old walker turned north and the new one
turned south beside 40. By 545 the new walker was back at its tick
524 position. It spent 174 ticks stationary through arrival versus
124 before. Arrival moved from tick 922 to 989, while the group's
total grew from 16 to 37. The 21-per-side simultaneous case delayed
walker 39 by 49 ticks but recovered all 42. Delaying either player
one tick at 18 per side delivered only two of 36 in both builds.

All 529 rows of the separate three- and six-walker sweep were
byte-identical, including their state sequence digests, terrain
and relative sweep checks, and 54 late Stop, Hold and AttackMove
controls. The 176-case comparison used full state traces and final
metrics. Separate reruns checked every terrain and relative sweep
and canonical order for the ordinary 15, 24 and 25 per side, two
25-per-side controls, and three 20-per-side recordings described
below. Their Release state traces matched the first readings.

The trial with a single window could not fit the 23 other stalled
units at 15 per side. An independent probe showed that walker 11
could reach a shorter prefix with just 12 obstacles. The intermediate
two-window trial let the ordering of moving outer neighbors decide
whether to test the smaller window. The final code counts intersecting
rectangles through overflow before using the passing-traffic flag.
The final build delivers all 30 by 1,242 and all simultaneous rosters
through 24 per side. The intermediate 23-per-side stall of walker
44 in its own formation no longer occurs in the ordinary final case.

## Remaining reproductions

At 25 per side, 16 arrive. Walker 11 stops at (16320,16448).
At tick 800 order Move toward (16320,16576), then restore
(27520,16768) at 802. It takes two 32-coordinate steps and 26 arrive
by 1,280. A single step, or reissuing its unchanged goal alone,
leaves only 16 arrivals. At tick 4,000 of the plain case the smaller
640-coordinate window includes 17 obstacles for walker 11. A radius
of 576 with the same 512 lookahead includes 16 and gives the same
frozen path via (16320,16576), (16458,16670), (16714,16670) and
(16832,16462). Both native navigation probes agreed and an independent
rational segment test checked all legs against all footprints and
terrain. The mirror path also exists for 36. Test a narrower bounded
window, retaining full execution sweeps. Recovering 10 units still
leaves 24 short.

The 20-per-side case above strands three allies near the wall.
Walker 23 is already at (16707,15483) and still aims for the terrain
turn at (16704,15424), toward walker 22. A single reissue of 23's
unchanged Move (4992,16512) at 800 moves it to (16676,15486) at 801.
Walker 22 moves again at 805. All 40 settle at 1,198. Test refreshing
an obsolete turn after sustained blocking when the direct terrain
route opens. Preserve targets, immobile units and swept clearance.
A second control nudged 23 south by one coordinate and restored its
goal the next tick. All 40 settled at 1,197.

## Development-host measurements and files

Nearest-rank Sim.step p95/p99 in milliseconds over the 4,000-tick
ordinary crossings were 2.065/2.155 before and 2.574/2.803 after for
200 units, and 2.872/3.095 before and 3.558/4.057 after for 500.
The candidate's peak working sets were 5,623,808 and 5,984,256 bytes.
Two and 45 ticks respectively exceeded 4 ms. None exceeded 8 ms.
These are single headless process observations under concurrent
development workloads. The increases warrant an isolated repeat.
The traces of both blocked crowds are unchanged. This cannot clear
the representative battle, reference hardware or rendered frame gates.

Local evidence under artifacts/crowd-2026-12-11/audit includes
before-sweep.csv, final-sweep.csv, final-diff.json, final-diff.log,
the before/ and final/ archives, final-swept/review.json and
final-20-swept/review.json. Archive stems encode units per player,
player 0 start tick and player 1 start tick. The next controls are
final-25/pulse-11-{1,2}.vfr and final-20/pulse-23-{0,1}.vfr.
The latter zero suffix means a single unchanged Move. Geometry
and delay details are in final-25_0_0-probe.json, probe3.py,
delay.py and the retained motion CSVs. This review covers native
simulation and local replay. It cannot establish transport quality,
physical responsiveness or human play.
