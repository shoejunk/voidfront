# Independent review of the wall orbit

The movement reviewer traced the repeated replacement to the third-body
veto. At snapshot 601, guest walker 4 has just picked a north detour.
Host walker 1 can still pick a cheaper north leg until walker 4 takes
the first step. With walker 4 at (16553,15553), an independent segment
test rejects the north leg and accepts the south route via (16409,15697)
and (16697,15697). This witness uses the original frozen positions.
The candidate diverges from the original trace at tick 407, before
the manual pulse at 600 in the comparison recording.

The reviewer recomputed the comparison of
`artifacts/orbit-2026-12-10/{before,candidate}-sweep.csv`.
Of the 350 three-walker plain Move combinations, 348 completed before
and all 350 complete now. Both departure offsets with the orbit clear.
All 125 six-walker combinations complete. The timing control finishes
at 881 versus 945 in the previous build and 851 before exact corners
were introduced. All 54 late Hold, Stop and AttackMove rows retain
their hashes. The candidate checked 3,444,505 relative-motion and
3,850,942 terrain sweeps. There are six added arrivals, 30 earlier
arrivals and 15 later individual arrivals among all tested slots.
The maximum individual delay is 12 ticks. The review found no lost
arrivals, survivors, or groups completing later.

The runtime reviewer inspected all five exported-payload captures at
1280×720 in `artifacts/orbit-2026-12-10/inspect-{orbit,stall}`.
The distance and progress line fits on the replay panel. A selected
walker shows +5.00 units at tick 501 and removes the line on arrival
at 790. In the 26-walker fixture, a stationary Move shows +0.00
at tick 800. The walkers separate visibly after the three-walker turn.
Chassis overlap and bright shared materials still obscure ownership
near contact. The automated scene inspection covers one viewpoint,
one zoom, software tick inputs and programmatic selection. It leaves
physical input, larger crowd readability and human play open.

The reviewer also checked the prior run's 1080p scale screenshots.
The text obscured by the stationary formations is the static spawn-pad
title. The earlier description of it as waypoint text was incorrect.

The current 1080p captures also show stationary formations obscuring
the spawn-pad title. The reviewer recomputed intervals from the
retained focused frames. The 200- and 500-unit p99 intervals were
19.408 and 70.531 ms. Median draw calls were 1,730 and 4,170.
The opponents appear only on the minimap in these captures.

For the next 26-walker fixture, both native navigation probes
returned the same route after expanding six nearby unit footprints
and feeding the existing local search a 1,280-coordinate window and
its projected goal. The first leg follows the exact western boundary
of walker 17's exclusion box to (16318,15634). The next three legs
pass walker 14's southern edge and reconnect at (17342,15655).
An independent segment oracle checked all four. The current
simulation skips this multi-blocker planner for the contested Move
pair. The frozen route establishes geometric feasibility. The next
step is to test request eligibility and progress with moving traffic.
