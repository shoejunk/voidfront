# Continuing roadmap

## 2026-12-16 — separate the columns before they enter

Use the new group cases in tools/verify_wall_crossing.py and the
two edge reviews. The ordinary 200 and 500 crossings still have
zero beyond the far edge. In group-200-split the eastbound group
first aims 20 tiles south of its final destination, the westbound
group 20 north. Median entry z is 17087.5 versus 15639.5. Only 21
walkers have exited at 420 when both groups receive their final
orders. All arrive by 1,141. At 500 the same approach gives 444
crossings and 423 arrivals. Restoring at 400 or 440 produces 146
or 301 arrivals. Timing and command resets matter.

Test temporary, mirrored entry waypoints derived from a narrow
opening and direction of travel. Keep canonical orders and slots,
check every sweep, and release the approach as leaders enter.
Compare the normal openings with group-52-early, its late and
zero-offset controls, group-200-split and group-500-split.
Avoid special unit IDs, tick numbers and map-specific routing.
Track the 209 starts, 49 reissues, 25_7_5 and 25_8_6 failures,
and the new 340-tick delay for walker 3 in 30_0_8. See audit/lag.log.
Keep the 22_8_0 penalty and the previous 1,173 timeout open.

For the HUD try the 720p status panel at 512. The fallback at
(388,149) hides behind the panel. The edge visual review found
a clear left placement near (364,182). Preserve frame 62 and the
drift and camera sweeps. Recheck mesh coverage and two physical
pixels of drift at both resolutions. All SPEC gates remain.

## 2026-12-15 — clearance beside an opposing walker

Use the three `.voidfront-agent/replays/2026-12-15-edge-50-*.vfr`
recordings and both slots reviews. On Scale128 with the host two
ticks late, 32/50 arrive. Walker 23 at (16260,15739) cannot step
east past 31 at (16388,15620). A Move south eight coordinates
at 1,200 plus restoration at 1,201 still gives 32. Nine gives
exact clearance and all 50 by 1,833. The commands reset routes
and wait counters. Test an ordinary lateral step to the opposing
face's edge only when the next step is feasible. Verify both live
sweeps and fixed blockers. Also test 25 per side with guest eight
ticks late, where the one-step probe still leaves 18 waiting.

Keep the 209 starts, 49 slot reissues and interruption checks.
The two blocked dense streams need a group-level solution. Report
how many units cross the far edge, not just a drop in idle time.
Do not lose the old 41.2-second wait and the 22_8_0 delay evidence.

For the replay bar use the unpaused 60 fps frames 60–63 in
`artifacts/slots-2026-12-15/visual/cross.mp4`. At tick 517 the
leader switches sides between frames within one tick. Test the
22-pixel reach in the visual review and preserve safe gaps to
panels and shoulders. Compare against paused, reverse and skipped
poses. Recheck one-pixel drift when cycling targets. Keep the
1,173 timeout, extra guest Stop and all original budgets open.

## 2026-12-14 — three friendly walkers at their destination slots

Start with `.voidfront-agent/replays/2026-12-14-slots-40-*.vfr`
and the passage reviews. On the guest-late crossing 37 arrive.
Walkers 1, 18 and 17 are in contact on z=16384 near their assigned
slots. The first two are trying to travel east and 17 west.

At tick 1,400 moving 1 west by 128 and 18 south by 128, then
restoring both goals after three ticks leaves all three blocked.
After four ticks, 17 can take the center and all arrive by 1,460.
Test a bounded cooperative retreat and lateral clearance with the
same ordinary inputs as the plain case. Validate both exits and
the follow-through. Keep every assigned slot and queued order,
reject blocked exits, test interruptions and audit relative sweeps.
An explicit Move resets routes and wait history. Preserve the
three-tick control, both 24-per-side two-tick controls, all 177
starts and the 32 extra starts. Measure the 174-tick delay on
22_8_0 and the 41.2 s wait on 28_0_0. Dense streams are still stuck.

In replay inspection, walker 14's bar stays fixed through tick 541
but at 512 looks attached to enemy 30. Check gutters and ownership
through 510–517 and 543–546 in both seek directions. At 720p
(637,403) can mean 11's roof or 9's chassis. Before changing hit
priority, compare roof and body clicks at both resolutions. Consider
explicit cycling through overlapping units in the replay viewer.

Preserve the previous 1,173-tick timeout and extra guest Stop
evidence. The new native peer watchdog distinguishes long gaps
between polls from input starvation. It samples before socket drain,
and the latest frame number can decrease on a duplicate. Keep
the original timeout threshold and the three-event smoke assertion.

## 2026-12-13 — opposing pairs at exact contact

Start with `.voidfront-agent/replays/2026-12-13-host-late-38-*.vfr`
and the movement review. Player 0 moves one tick after player 1.
Walkers 9 and 28 meet at x=16320/16448, z=16128. Moving 9 north by
63 coordinates strands 36 walkers. Moving it 64 frees everyone.
The independent paired intervention improved all 37 trials. Moving
the eastbound unit south and the westbound unit north freed all 12
one-tick staggered groups with 19 through 24 per side.

Try a bounded, deterministic pair maneuver for opposing Move orders
in a settled queue at exact contact. Check both lateral sweeps and
the parallel continuation before proposing it. Preserve assigned
slots, firing rules and the queue. Check live sweeps, transaction
rollback, Stop, Hold and retargeting every step. Compare the 177
starts, individual waits and both dense armies. Keep the 50-walker
+3 start and `2026-12-13-ranks-52.vfr` as separate controls.

In the inspected replay, test retaining a valid side placement across
518–550 to remove the jump at 541. Recheck reverse stepping and seeks,
bar ownership and the independent 720p roof miss. See the visual review.

For transport, preserve the failed `isolated-48/exchange` under
`artifacts/forward-2026-12-13`. Both peers timed out at 1,173 after
matching every tick. Record loop gaps, elapsed time since last progress
and latest received frame/checksum when the watchdog trips. Compare
the isolated 48 +3 with intentional loss and disconnect cases before
changing timeout behavior. Keep the three-input Windows smoke assertion
and investigate the extra guest Stop in `client-transport/clean`.

## 2026-12-12 — open space ahead of the last 17 walkers

Start with `.voidfront-agent/replays/2026-12-12-ranks-50-*.vfr`,
protocol 14, content `80e1126df5cf93e8`. Simultaneous orders strand
17 at 4,000 ticks. Reissuing walker 23's original goal at 1,500
does nothing. Moving one coordinate south for a tick first frees
the group. See the independent movement review and `TESTING.md`.

Try limiting the trailing part of the search to 256 when all four
symmetric windows exceed capacity. For a 512 prefix and 64 margin,
walker 23 at (16342,15742) then sees 15 instead of 17 rectangles.
Use exactly matching collection, terrain and visibility bounds,
rotate with the intended travel direction and retain swept checks.
The known frozen route turns at (16342,15826) and (16737,15826)
before (16854,15800). Validate actual progress and the 176 starts
including 24 per side with player 0 eight ticks late. Add the
20 vs 22 start that still strands 26 of 40. Check the 200/500
chokes, per-unit delay, search fairness and cost under load.

At tick 520 in the staggered 40 replay, selecting 14 still masks 11.
Compare a short lateral leader when the 18-pixel vertical allowance
fails, without moving resting bars or obscuring the owner. Preserve
the independent 720p rounded-pixel miss as a separate input case.


## 2026-12-11 — a stale wall turn and the 50-walker search limit

Use the original 4,000-tick files under `.voidfront-agent/replays`
with protocol 14 and content `e71274d3b7879230`. The 26-unit case is
fixed. Simultaneous starts settle through 24 walkers per side. Start
with `2026-12-11-late-40-{plain,reissue}.vfr`. Player 1 starts two ticks
after player 0. Three allies stay at the wall while 37 arrive. Walker
23 sits at (16707,15483) and aims for (16704,15424) toward walker 22.
Repeat only its unchanged Move to (4992,16512) at 800 and it steps to
(16676,15486) at 801. Walker 22 moves at 805 and all 40 finish at 1,198.
Check which route and wait fields the reissue clears. Test refreshing
an obsolete terrain turn when a direct route to the same goal becomes
clear. Preserve queue, Stop, Hold, firing, slot and full sweep guarantees.
Use `2026-12-11-one-late-36.vfr` as a harder offset control. Only two
arrive after a one-tick delay there.

Next compare `2026-12-11-crowd-50-{plain,short,pulse}.vfr`. Reissuing
the goal alone fails. At 800 send 11 to (16320,16576) and restore
(27520,16768) at 802. Two steps deliver 26 instead of 16. One step
delivers 16. The radius-640 search sees 17 rectangles. With the same
512 lookahead and 64 margin, 16 fit and both native probes find a
fully clear frozen path via (16320,16576), (16458,16670), (16714,16670)
and (16832,16462). Verify live execution and compare the 176-case
roster and departure sweep before changing the window. The largest
individual delay this run was 67 ticks. Check CPU cost without competing
builds. The 200/500 cases still have zero exact arrivals.
See `review-crowd-2026-12-11.md` and the audit directory under
`artifacts/crowd-2026-12-11`.

## 2026-12-10 — seven walkers jam after nineteen cross

Replay `2026-12-10-crowd-26-{plain,pulse}.vfr` in
`.voidfront-agent/replays` on content `83f9c6eeff016ee3`.
The stock Scale128 crossing is clear through 12 walkers per side at the
4,000-tick cutoff. At 13 per side, ordinary group Move delivers 19 of 26.
Units 3, 4, 6, 14, 15, 16 and 17 remain at the near wall with full health.
Walker 6 last moves at 417 and is at (16318,15622) at tick 800.

In the control, issue Move for 6 at tick 800 toward (16318,15634), then
restore its original slot (27776,16000) at 801. The eastward step to
(16349,15635) succeeds at 802. Walker 14 starts south at 807 and all
26 settle by 1,251. An 11-coordinate displacement leaves walker 6 at
(16318,15633) and only the same 19 arrive. The working displacement
puts walker 6 on the south boundary of walker 17's clearance box
at z=15634. Check the exact onward sweep against every nearby unit;
the boundary alone does not establish a safe complete detour.

The padded southwest corner of walker 17 enters walker 3's footprint.
The exact southwest corner passes the swept geometry but falls short
of the planner's far-half test. Its onward leg still meets walker 14.
The independent frozen route via (16318,15634) and (16470,15722) clears
all other units and the terrain. The multi-blocker search currently
does not admit the stalled opposing Move. Compare a budgeted search
after single-corner exhaustion and verify how it rejoins the route
beyond walker 14. Both native navigation probes returned the same
bounded route through (16318,15634), (16470,15722), (16726,15722) and
(17342,15655), and the independent oracle cleared its full path.
Test with original group orders, fixed slots,
immutable Stop/Hold/firing units and full motion sweeps. Preserve the
small crossings and expand timing and roster controls before measuring
the 200- and 500-unit streams. Their exact arrivals remain zero.
The audit is in `artifacts/orbit-2026-12-10/next-reviewed.json`, with
the 64 pulse recordings in `artifacts/orbit-2026-12-10/next-threshold`.
Keep the original tick-zero inputs as the primary repro. Delaying both
starts changes the jam. With a three-tick lead the native control
recovers 18 to 26 arrivals. With a 20-tick lead both variants
finish with 18 arrivals.

## 2026-12-09 — three walkers still circle beside the Scale128 wall

Start with `2026-12-09-wall-orbit-{plain,pulse}.vfr` under
`.voidfront-agent/replays`, on content `bc46bc6c366470c0`. At tick 2
the host orders walkers 1 and 2 to (27776,15104). At tick 3 the guest
orders walker 4 to (5248,15360). The three positions repeat every 26
ticks from 399 through 4,000. Each walker moves at least once every
nine ticks, so the 20-tick stationary fallback never becomes eligible.

In the pulse control, walker 1 is at (16414,15582) at tick 600. Move
it one fixed unit west and reissue its assigned goal (27776,15232) at
601. Units 1, 2 and 4 arrive at 974, 1,005 and 988, all at full health.
Simultaneous departures also clear the passage. The 27 tested
Hold/reissue controls arrive after taking an eight-point hit.

Inspect how the padded detour is chosen when the near side is open and
the onward leg crosses moving traffic. At 600 the frozen scene gives
unit 4 a tangent through (16552,15454). In the actual run it chooses
the north leg at 601. At 607 unit 1 crosses its planned horizontal leg,
and a south retry at 614 restarts the cycle. Test a bounded way to
choose a viable exit while traffic is still moving. Preserve original
slots, immobile orders and full swept clearance. The independent
ledger, exact position cycle and short controls are in
`artifacts/wall-review-2026-12-09/movement/remaining-probe`.

Preserve the six-walker timing control in
`artifacts/wall-2026-12-09/longer-crossing`. The guest orders (5248,14208)
at 2 and the host orders (27776,14720) at 9. Both builds settle all six,
at 851 and 945 respectively. At 436 the exact route takes guest walker
5 toward (16383,15711). Host walker 2 chooses (16248,15720) a tick later.
The approaches interfere and retry before clearing. Use this case to
measure whether accounting for approaching traffic improves the turn.

## 2026-12-08 — three walkers at the wall beside the Scale128 passage

On content `803da6fd2629578b`, replay
`.voidfront-agent/replays/2026-12-08-three-walkers-plain.vfr`. At tick 2,
player 1 sends walkers 3 and 4 across the passage toward (5248,15104).
At tick 3, player 0 sends walker 2 toward (27776,15104). All three
stop advancing by tick 389 and are still short at 4,000 with full health.
Giving the host order one tick earlier lets all three arrive.

At tick 600 the host is at (16190,15614). In the `back-2` and `back-3`
recordings the host moves west by two or three fixed units and resumes
the original Move at 601. Two leaves all three stuck. Three lets them
reach the same goals at ticks 995, 961 and 982. At 603 the nominal
corner for walker 3 is at (16332,15470) with the two-unit adjustment.
It lies one unit inside walker 4's exclusion zone. With the three-unit
adjustment, x=16331 is tangent, and walker 3 moves north at 604.

Try a bounded tangent candidate on the neighboring body's edge. First
verify the original commands can clear the wall using the existing full
sweeps, fixed goals and immobile Stop/Hold states. The independent frozen
geometry witness is in `artifacts/pair-sim-2026-12-08/reduced/verified/tangent.json`.
Also check the six active walkers in the retained
`2026-12-08-wall-cross-host-plus-{seven,eight}.vfr` replays, where a
host delay of seven ticks fails and eight succeeds. Both 200- and 500-unit crossings
still have zero exact arrivals at 4,000. The separate five-salvage
return loop in the December 7 entry remains open.

## 2026-12-07 — two opposing walkers stall in the 128-square crossing

Start with `2026-12-07-opposing-pair-{simultaneous,guest-late}.vfr`
in `.voidfront-agent/replays` on content `46c1222e1b97406b`. The ordinary
scale128 crossing with one walker per team gives each a Move at tick 0.
Their positions repeat every 26 ticks from 410 through 4,000. Delay
only player 1 by one tick and they arrive at 783 and 782. Delaying only
player 0 by one tick still fails. Two ticks on player 0 clears the pair.
The existing static and relative sweep checks pass in each case.

Evaluate the owner check in `wait_for_pair_detour`. In an isolated
experimental build, applying the existing wait to enemy Move/Move
pairs let the two arrive at 772 and 774. Across unshifted one-to-25
units per side, exact arrivals increased from 183 to 209 out of 650.
The 25-per-side case still had just two arrivals, and the regular 200-
and 500-unit crossings still had zero. Before considering integration,
check neighboring departure ticks, combat orders, third bodies,
historical matches and the runtime cost. The experimental source and traces are under
`artifacts/six-lockstep-2026-12-07/opposing-probe`. The official
two-configuration comparison is in the adjacent `cross-official`
and `artifacts/six-review-2026-12-07/official/cross`.

The remaining economy reproduction is
`2026-12-07-last-load-{plain,return}-p{0,1}.vfr`. Train at 480, 2,399
and 4,709, and Gather at 710, 2,883 and 5,129. The deposit empties at
8,973. Worker 9 has five salvage but cycles between three positions for
345 complete 20-tick periods starting at 9,090. ReturnCargo at 10,000
retains the same home slot, takes a fresh four-waypoint path and pays
at 10,048 with all eight other units still. It works in all 20 phases
on both starts. Compare the stale and refreshed detour legs. The replay
wait indicator misses this orbit because the worker keeps taking steps.

## 2026-12-06 — four of six miners block the approach to the anchor

Replay `2026-12-06-six-miners-{plain,via}-p{0,1}.vfr` in
`.voidfront-agent/replays` on content `9e4d1598e75d1105`. Gather with
all three initial workers, train at 480, 2,399 and 4,051, and reassign
the group at 710, 2,883 and 4,411. Four miners stop before tick 6,905.
At 9,600 the ordinary wallet holds 1,530, the deposit still holds 289,
and three workers are carrying ten salvage each. The other two workers
continued paying. This occurred in four of 336 six-worker openings.

On player 0, worker 3 stands at (1575,2856) and worker 7 at (1661,2984).
Move only worker 7 east at tick 7,200 and Gather again at 7,202. At
x=1702 both still block each other. At x=1703 the centers are now 128
apart on both axes. On sample 7,203 worker 3 has moved to (1569,2887)
and worker 7 to (1711,2954). Workers 8 and 9 resume the following tick.
All six complete the deposit and the bank reaches 1,850 at 9,336.
Shifting only the last group Gather to 4,412 also clears both starts.

Inspect the blocked return path and waiting worker's next step on either
side of that 41/42-unit boundary. Preserve stationary orders, exact
relative sweeps, both starts, and the productive five-worker openings.
The independent upper/lower controls, 136 native prefix checks and
per-worker cargo evidence are in `artifacts/five-review-2026-12-06/official`.

## 2026-12-05 — three of five miners stall after the second recruit joins

On Glass Reach, reproduce the issue with the final-content
`2026-12-05-five-miners-{plain,via}-p{0,1}.vfr` recordings under
`.voidfront-agent/replays`. Select all starting workers and Gather at 0.
Train at 480 and 2,399 and send all current workers to home salvage at
710 and 2,883. On player 0, workers 1, 2 and 8 last moved at 4,512,
4,526 and 4,512. Workers 3 and 7 keep paying. The team therefore banks
1,150 by tick 9,000 even though three miners have stopped.

In the positive control, move just the full worker 1 toward (1750, 1950)
at 5,200 and reissue Gather at 5,204. The click is on blocked terrain.
Move resolves it to (1664, 1920) and takes a two-leg detour. Worker 1
is at (1698, 1858) by 5,204. It pays at 5,280, worker 2 at 5,388 and
worker 8 at 5,407. All five resume, banking 1,670 by 9,000.
Compare their goals, cargo, first rejected step and route
assignments around 4,512 and the single-worker intervention. Preserve
the working two- and four-miner openings and both spawns. The critic's
additional timing control delays only the second group Gather by two
ticks. It banks 1,740. See `artifacts/mineral-review-2026-12-05/recovery/fifth`.

## 2026-12-04 — two miners stop each other at home salvage

On content `e31bfcd7526f3cae`, open the four retained
`2026-12-04-mineral-deadlock-{plain,stop}-p{0,1}.vfr` recordings in
`.voidfront-agent/replays`. On player 0, the third worker parks at
(1456, 1912) and the first two receive Gather together at tick 120.
Worker 1 last moves at 153 and fills its hold at 253. Worker 2 last
moves at 157 and never collects. The bank stays empty through 4,000.
Both workers can operate individually. The other spawn reproduces it.

In the control, Stop only the loaded worker at 400, then reissue its
original Gather at 401. All positions still match the ordinary case
at sample 401. The second worker acquires a four-point detour, moves
at 402 and the loaded worker follows at 403. The loaded worker first
pays at 456 and its teammate at 654. They earn 350 by 4,000. Compare how the two
orders classify the temporarily stationary blocker, record the first
different local route request and check whether both original orders
can keep working without a player intervention. The proof includes
both native configurations and 88 prefix lengths in
`artifacts/home-review-2026-12-04/second/next/proof.json`.

Retain the five payments on all 924 single-miner home placements,
858 field approaches, 2,420 ridge trips and the 18 guard games.
Use individual worker receipts for the two-miner cases. In the wide
one-spawn sweep, 40 of 1,737 staged placements failed to pay twice
per miner by tick 1,420. A separate four-case single-miner failure
has an exact 52/53-coordinate-unit alignment threshold in
`artifacts/home-sim-2026-12-04/handoff`.

## 2026-12-03 — a loaded worker stalls outside its home anchor

Use `2026-12-03-anchor-return-{plain,via}-p{0,1}.vfr` from
`.voidfront-agent/replays` on content `99fdf3674c079b79`. For player
0, a friendly worker parks at (699, 2816) and the miner receives Gather
on its home salvage at 120. It carries ten at 253, makes its last move
at 296 and holds (827, 2942) without paying through 1,200. Move three
coordinate units to (827, 2945) at 360 and reissue Gather at 365. The
same miner pays its ten at 375, then stalls on another full load at
574. Both starts reproduce this. A two-unit alignment reaches the
clearance boundary and also pays. A one-unit move falls short.

Trace the first rejected approach to the anchor slot and test whether
the worker can align with the edge of the parked footprint under its
original Gather order. The existing bounded search, called at (827, 2942),
already returns the clearance-safe path through (827, 2944) to (800, 3200).
The regular final-leg test skips it. The slot is 384 units from the post
and all four corners of the post's footprint are legal. See
`final/handoff/local-solver.txt` in the review. Keep the blocker immobile and require continued
service after the first payment. The independent home sweep completed
876 of 924 staged trips. Preserve those deliveries, all 858 field trips,
the 2,420 ridge trips, the recorded guard outcomes and full-tick collision
checks. `artifacts/miner-review-2026-12-03/final/handoff` includes the
ordinary, bypass, absent-post and departing-post controls. Eight official
native playbacks of the four retained files and 72 prefix checks are in
`final/official/next.json`.

## 2026-12-02 — a parked enemy worker prevents a salvage delivery

On current content `ef75e665c96d74fe`, play
`2026-12-02-parked-miner-{plain,via}-p{0,1}.vfr` from
`.voidfront-agent/replays`. In the three-command ordinary case on
Glass Reach, the enemy worker parks at (14247,10331), the miner stages at
(13696,10624) and Gather targets the enemy salvage at (14464,10368) on
tick 457. Coordinates here are for the first viewpoint. The service
position is (14464,10144). Last motion is at 474. The miner collects
and deposits zero salvage through 1,800 on both spawns. Repeating
Gather also fails. In the manual control, Move at 587 via (14119,10180)
and Gather at 627 yield a full 10-salvage deposit at 1,234 while the
enemy worker stays parked. With no post, first payment is at 1,068.

Inspect Gather routing from 474 and the first failed local detour.
The wider intermediate-leg experiment reached the service position at
491 and banked 10 at 1,086. It changed eight historical guard traces,
including an enemy-worker encounter in which service actually improved.
Trace the first behavioral difference in each affected game, preserve
ownership, combat, visibility, exact costs and clearance, and measure
actual delivery. Keep the bounded search and the 2,420 ridge arrivals.
The source recordings, payment checks and both native readers are in
`artifacts/ridge-review-2026-12-02/final/economic`.

The other isolated failure is a pair circling a third walker. Replay
`2026-12-02-orbit-{plain,pulse240}-p{0,1}.vfr`. After the orders at
160 the pair repeats a 26-tick cycle from 229 through tick 12,000 in
the extended recording. Moving the parked ally one coordinate unit at
240 and back at 241 permits arrivals at 261 and 265. On 241 its z=2952
falls exactly on the inclusive third-body test. Pulses one tick earlier
or later fail. Evaluate whether it can interfere with either walker's
swept approach before changing that test. The long recordings, nearby
timing controls and instrumented traces are in
`artifacts/ridge-sim-2026-12-02/next-pulse`.

## 2026-12-01 — a parked walker covers the first waypoint around a ridge

Replay `2026-12-01-corner-post-{plain,via}-p{0,1}.vfr` from
`.voidfront-agent/replays` on content `7ff4fd1ffafd33c9`. Three Move
commands reproduce the stall with a parked ally, a traveler and no
hostile movement. The traveler makes its last step at 177 and waits at
(3686,2302) through 1,800. Its goal is (5200,1792). The first static
waypoint at (3776,2368) lies inside the clearance rectangle around the
ally at (3776,2433). Reissuing the destination at 300 leaves it stuck.
Moving the ally clears the trip at 355. A waypoint at (3520,2704)
followed by the original queued goal reaches it at 381 with the ally
still in place. Both spawns reproduce the result.

Instrument the local route candidate at 178 and 180. Test a bounded
search that routes around the parked ally and ridge toward the actual
destination. Check the ordinary orders, full swept clearance, parked ally
position, post departure and obstructed goals. Retain the 768 and 1,344
formation passes, narrow-slot traffic cases, exact Move/Attack Move
semantics and eight-search budget. The 200/500 opposing-stream crossings
remain open. The fixture, oracle, and four-reader checks are in
`artifacts/arrival-sim-2026-12-01/corner`.

## 2026-11-30 — a stationary Move can prevent return fire

First replay `2026-11-30-current-position-{move,stop}.vfr` from
`.voidfront-agent/replays` with the current content. Each contains just
two ordinary commands. On Foundry, order the local walker to its exact
current position and the opponent to approach. The local walker takes
damage at 193 and dies at 313 without firing. Its opponent retains
100 HP. With Stop at the same tick instead, both trade fire and die at
313. Check Move completion and promotion of any queued leg when the
first waypoint already equals the walker's position. Exercise exact
clicks on an existing slot, queued orders, Attack Move, and live lockstep
before returning to the neighboring formations below.

## 2026-11-30 — simultaneous arrivals inside one planning window

Start with content `6549a351be70d0ec` and the four
`2026-11-30-neighboring-slots-{plain,hold}-p{0,1}.vfr` files in
`.voidfront-agent/replays`. Two three-walker groups approach slots on the
same column, 768 fixed units apart along Z. Four settle. The last walker in
each group circles through tick 1,200. In the controls, Hold at 380 on
the distant walker lets the untouched local walker settle at 388. Sending
the distant walker back to its original slot at 430 settles it at 438.

At tick 381 each mover treats the other as traffic inside its five-tile
planning window. The smallest observed separation between the groups after
launch was 366 fixed units, against a collision clearance of 128. Investigate
whether the other mover can actually interfere with the proposed approach.
An experimental smaller region cleared this example. Test any general rule
against crossing traffic that enters or passes through the route, delayed
or moving blockers, translations near 1,280, and all previous individual
arrivals. Preserve the eight-search limit and full relative-motion checks.
The broader experimental rule stranded two walkers through tick 4,000
on both spawns in previously successful six-walker permutation 251430.

Keep the 200/500-unit opposing-stream crossing as a separate open gate.
Those streams still have zero arrivals at tick 4,000. The case with two
active walkers circling a third settled walker at pitch 256 is stored under
`artifacts/trio-review-2026-11-30/current/next-192-256-102-*`.

## 2026-11-28 — two walkers repeatedly exchange detours

Use the `2026-11-28-pair-orbit-p0.vfr` and `p1` recordings in
`.voidfront-agent/replays`, on content `a7bbbc8c11f6ed71`. Two friendly
walkers start 128 fixed units apart and are ordered into swapped slots
192 apart. Neither arrives in 2,000 ticks. Their positions repeat every
26 ticks through the last 1,000. In the paired `pair-hold1` controls,
holding the first walker at 380 and reissuing its Move at 381 gets both
to their original slots at 400. The orbit also occurs on the previous
simulation.

Trace the detour choice at 1,005–1,013 on player zero. After waiting
at (2229,2438), walker 1 replaces a blocked vertical leg with one back
toward (2366,2443). The reverse happens at the other corner. Each short
trip resets the consecutive-wait counter. Try a bounded recovery for
this repeated pair interaction. Exercise the unmodified orders, swept
clearance, real progress after a blocker departs and all prior arrivals.
Observe late travel on unfinished cases as well as arrival counts.
The November 28 matrix has 1,390 complete formations at 760 and 1,394
at 4,000. Supporting samples are in
`artifacts/yield-review-2026-11-28/clearance`.

## 2026-11-27 — three walkers need a way to yield

Start from `12dd38e` or later with content `6125bbe737311d56`.
The two `2026-11-27-three-walker-plain-p*.vfr` recordings in
`.voidfront-agent/replays` permute six friendly slots in order
1,2,0,4,3,5. Three walkers remain on Move through tick 780. Replaying
the corresponding `hold2` input shows that a two-tick Hold at 380 and
the original Move at 382 let all six finish at 408 and 418 on the two
spawns. The finished walkers stay in their slots.

Examine the relative sweeps at 380–385. In the unassisted knot, the
current direction candidates plus waiting have 441 simultaneous
combinations. Only all-wait is legal. A tested small off-axis waypoint
for the third walker followed by its original destination frees the
group. A different one-unit reassignment makes the fifth walker travel
over 900 fixed-point units around its neighbor. Use the executed routes
in `artifacts/request-review-2026-11-27/next.json` and
`artifacts/request-sim-2026-11-27/final-trio-waypoints.csv` to design
a bounded, automatic yield. Prove it on both original recordings without
extra player input. Preserve exact goals, speed, relative sweeps, settled
holders, firing eligibility, all prior formation arrivals and timely
service for genuine search requests.

The 200/500 opposing crossings still have zero exact arrivals after
4,000 ticks. Enclosed destinations spent 3,958 searches over 500 ticks.
Any reuse of failed searches needs to wake promptly when a gate moves.
In the current control all 100 movers arrive by tick 279 after gates
start moving at 250. Keep these two failure modes distinct when testing.

## 2026-11-26 — a seven-tick move waits for a search slot

Use the ordinary seed-42 Scale128 recordings
`.voidfront-agent/replays/2026-11-26-scale500-gap-{move,bypass}.vfr`
with simulation content `936b292c1236b4ff`. The starting roster contains
250 units per side. Three units use canonical orders to stage two held
posts and walker 258. At 1,000 it receives one Move from (29584,10224)
to (29440,10240). All 499 other units stay still after launch. The walker
reaches its slot at 4,820, taking 191 seconds of game time. The same setup
with a short alignment and queued original goal arrives at 1,006.

Instrumented copies isolate the scheduling cause. With a single mover,
the local search is needed at relative ticks 1, 32, 63, 94 and so on.
The eight-ID budget first admits 258 at 64–65, then 188–189. The first
123 requests miss their slot. The 124th request qualifies at 3,814 and
the walker arrives at 3,820. Granting just its first request recovers the
isolated seven-tick trip. The recorded 500-unit game had exactly two
nearby stationary units at all 124 requests. The synthetic placements
had two or three. The recorded game and diagnostic fixtures are in
`artifacts/holders-review-2026-11-26/final`.

Next, spend deterministic search work on units that actually need it.
Measure time from request to service for one and many requesters. Verify
progress under sustained contention while bounding expensive queries per
tick. Preserve Hold, relative swept clearance, exact destinations, the
two-spawn seven-tick approach, the 1,214 flux trips and 1,440 formations.
Rerun the 200/500 crossings under load. The three-moving-walker deadlock in
the 1,2,0,4,3,5 formation remains a separate case once a search can run.

The selected worker now reads at both rear anchor positions. The next
visual checks are the intersecting bars on the two held workers and the
enemy anchor nameplate at zoomed viewport edges. Human play, physical
network soak, reference-hardware performance and production content remain open.

## 2026-11-25 — passing between two held workers and the flux field

Use the two November 25 `two-holders` recordings in
`.voidfront-agent/replays` with simulation content `a2147866b44eca01`.
Both begin from ordinary seed-42 Glass Reach. Two friendly workers hold
(7488,5888) and (7616,5760). At 442 the middle worker receives Move
from its anchor to (14464,10144). At 662 it stops at (7359,5868) and
it is still there at 2,942. Its assigned destination remains valid.
The normal-start failure also rotates to the other spawn.

First instrument the terrain and unit rejections at the first failed
step and the chosen local detour. With both blockers immobile, a Move
via (7168,5120) and a queued final leg arrives at 928. From the already
stuck state a single repeat of the original Move at 912 arrives at
1,182. Require automatic exact arrival, preserved swept clearance and
unchanged Hold orders. Recheck the 1,214 two-holder placements. Currently
1,036 arrive and 178 stall. Unconditionally replanning a failed terrain
leg even with a unit blocker rescued only four more cases in a private
experiment. The ordinary reproduction and controls are in
`artifacts/tangent-review-2026-11-25`.

Keep the 2,888 solo routes, 1,152 one-neighbor trips, mirrored paid
mining matches and queued/Stop/Hold behavior as controls. The six-unit
reversed destinations still finish five of six, and the 200/500-unit
crossings still need their own crowd solution. The small-map result
does not close the representative battle or input-response gates.

For the next presentation pass, use the November 25 paid image where
the selected miner returns behind the northwest anchor. Compare each
anchor service position from both spawns. Preserve the corrected resource
labels and cargo visibility at mining positions. The 500-unit 1080p
opening also needs a separate performance investigation before large
battles can be assessed.

## 2026-11-24 — a miner stops beside the central flux field

Start with the hidden-departure recording in `.voidfront-agent/replays`.
After the survivor withdraws safely, the opponent moves its guard in
fog. The mining team later sees the post empty. Gather at 92,460 sends
the survivor back out, but it stalls one fixed-point unit from the central
flux obstacle. On the northwest side it sits at (7710,6079) with goal
(14464,10144). Its blocked-tick counter stays at zero. By 103,339 it
has spent 10,646 ticks idle. The southeast case rotates the position
to (8674,6209). The recruit continues earning income in both games.

Reproduce the stall in both stock builds. Inspect the route, current
waypoint, movement proposal, collision rejection and replan trigger
at the first missed step. In the recorded control, repeating the same
canonical Gather just once at 92,800 made the original survivor mine at
93,061 and deliver at 93,636 on both sides. A short intermediate Move
also restored income. Fix the movement or route lifecycle indicated by
that evidence. Preserve the cargo, destination, collision clearance,
guarded withdrawal and mirrored paid openings. The six-unit reversed
goals and the 500-unit stress case remain separate acceptance tests.

A second field trial isolates a moving defender at offset (-3,+6). An
unnecessary retreat delays payment from 1,061 to 2,188 when the defender
leaves. Continuing to mine becomes lethal if it turns back. An ordinary
sidestep at 471 let both miners bank ten at 1,080 on departure and survive
reversals at 472, 473 and 477. See `artifacts/unsafe-review-2026-11-24`.

The short movement reproduction is
`artifacts/unsafe-tests-2026-11-24/final/isolated_stall.cpp`. With one
living worker, no opponent units and no AI, recall reaches home at 470.
Immediate Gather stalls at the same tangent at 703, earning nothing by
5,001. Repeat Gather at 803 and the worker mines at 1,064 and delivers
at 1,639 in both orientations. Use this case to instrument the earliest
failed step before modifying movement.

The straight segment to the cached waypoint is clear at 633 at
(5820,4916). After a fixed-point step of (27,17) it is obstructed at
634. From the eventual stopped position the navigation query returns
corner (7744,6080), then the original goal. The rotated corner is
(8640,6208). See `route_geometry.log` beside the short reproduction.

## 2026-11-23 — an exposed mining position

The first and third starting workers can repeatedly bank salvage past
the offset (-1,-6) Strider on both sides of Glass Reach. Their assigned
mining positions lie on opposite sides of the deposit. The middle worker
uses the south slot in its own orientation, inside the guard's acquisition
radius. With that slot open, the final policy still loses it at 1,032
or 1,031. If another worker occupies that slot, the miner can instead
use a safer side and repeatedly deliver. Across 18 nearby
pursuit positions, six remain lethal per spawn.

Next, use the middle worker as the sole survivor. Reproduce an ordinary
ReturnCargo on first sight at 384, with safe arrival at its anchor at 788.
Handle an unsafe destination without diverting the other two workers
from their safe slots. Verify a stationary guard, departure out of sight,
and newly visible clearance. Measure first confirmed safe re-entry and
banking, as well as losses, repeated empty orders, and worker purchases.
The independent supervised run banked ten at 2,370 after the guard left.
Preserve the paid openings, partial final loads and the 18-position matrix.

The command card identifies the weakest worker in a damaged group. At
the south-east patch the minimap can still cover part of its selection
ring. Human selection/response testing, dense movement, physical-network
soak, reference performance and production content remain open.

## 2026-11-22 — remaining approach to the alternate salvage field

On the six-tile approach, both miners now see the guard soon enough to
go around it, return loaded and repeat the trip. The Windows bridge gives
the simulation an opportunity to issue the order on that exact tick.
The dated TESTING entry covers the paid openings, finite ore and cargo display.

Next, reproduce the independently measured guard one tile to the side,
at offset (-1,-6) from the alternate deposit in the mining player's
orientation. The current AI loses its worker at 935 with no delivery.
The reviewer used ordinary commands through offset (-5,+2) to bank ten
at 1,115 with full HP from both spawns. Use the observed guard and the
worker's actual service position to find a legal path. Verify repeated
loaded returns, partial loads and both orientations. Re-run the 18 guard
positions and the ordinary purchased-defender games. The review and
recorded commands are in `artifacts/interceptor-review-2026-11-22`.

The human 1vAI/1v1 playtest, crowded movement, physical-network soak,
reference-hardware budgets and production content remain open.

## 2026-11-21 — defended mining and moving interceptors

The economic AI preserves its workers against one, four and eight Hold
guards at the alternate deposit. The controlled withdrawal and escort
cases cover unseen departure, visible clearance, full and partial
deliveries. Read the dated TESTING entry before extending the policy.

Next, reproduce the two mirrored moving interceptions from
`artifacts/defended-native-2026-11-21/approaching-mirrored.log`. A lone
Strider six tiles toward the approach is harmless on Hold and lethal
when its AttackMove intercepts the scout. Measure changes in visible
relative position, when the worker can first retreat, route clearance,
damage and eventual delivery. Use observations the mining team can
make. Preserve the six-tile far-side Strider/Lancer distinction, the
six fixed-garrison openings, and the worker's loaded return. A
larger fixed exclusion radius previously suppressed a safe delivery.

The six-unit reversed-goal stall and 500-unit crowd-progress gate,
human 1v1 and 1vAI play, physical-network soak, reference performance
and production art/content remain on the roadmap.

## 2026-11-20 — bounded camera and access to covered ground

Home, minimap navigation and zoom now keep the ground viewport within the
map. Holding Space makes unit selection and orders available beneath the
command card and minimap. The Windows export retains both players' Home
views and the four-edge and two-corner input recordings in the dated
TESTING entry.

Next, measure the economic AI's trip to the alternate salvage field with
an enemy defender present. Start with ordinary home depletion and compare
the two spawn orientations. Record sight of the defender, worker losses,
repeat purchases, military availability and salvage actually delivered.
Use those observations to choose between waiting, sending an available
escort and abandoning the trip. Verify the chosen policy through canonical
commands and native replay before changing its spending rules.

For the next presentation pass, observe human Home, zoom and corner
orders at 720p. Check whether players discover Space, how much playable
ground the upper status strip obscures, and whether they can identify
which unit owns each health bar when workers cluster near an anchor.
Camera geometry and scripted clicks cover only part of that evaluation.

## 2026-11-19 — scouting after home salvage runs out

The economic AI now checks the opposing start, remembers exhaustion that
its team has actually seen, and budgets its last 50 for a worker or a
Strider. The dated TESTING entry covers both orientations, changes in sight
during a trip and a reproducible opening with all 2,000 home salvage mined.

Next, fix camera framing at the map edges. Reproduce the empty space at
both spawns using the ordinary home, minimap and zoom controls. Constrain
the ground footprint of the visible viewport at each supported zoom, then
verify selection and orders near all four edges in a fresh package. Inspect
the overlap between health bars and resource labels at the opposing deposit.

For the next AI increment, test the alternate site against a defending army.
Measure worker losses, escort timing and how often the AI repurchases a lone
scout before changing that policy. Human matches, physical-network soak,
reference-hardware budgets and the production content gates remain open.

## 2026-11-18 — income after a raid

The economic AI now restores its opening workforce with paid anchor orders.
The packaged counterattack killed a worker, and the AI's replacement mined
and delivered salvage before the next assault. See the dated TESTING entry.

Next, play out the same decision when the home deposit is exhausted.
Measure what the AI actually knows about alternate salvage through fog,
how it uses its last 50 salvage, and whether the surviving or recruited
worker can reach a fresh deposit. Exercise mirrored positions, depleted
and reachable sites, and a map with no salvage left before choosing the
spending or scouting change. Recheck the ordinary offline match and replay.

Two-human lobby, rematch and return-to-offline play still need direct
observation. At the map edge, the current counterattack capture also shows
substantial space outside the battlefield. Check camera framing at both
spawns and zoom limits when returning to presentation work.

## 2026-11-17 evening — packaged match and lobby checkpoint

Two clients now exercise the exact TCP disconnect while UDP still has a
checksum outstanding, save both confirmed archives and display the next
setup action. The full contested input fixture now buys, refunds and
researches through the visible Foundry card. See the dated TESTING entry.

Next automated gameplay increment: use the newly available TrainWorker
anchor command for funded AI worker replacement after a raid. The current
economic policy counts surviving workers but issues no TrainWorker order.
Exercise both players with zero or one surviving worker, a paid queue and
insufficient funds. Check that reservations prevent repeated purchases,
that the recruit resumes gathering, and that native replays agree. Recheck
the complete packaged economic-AI match after any policy change.

The human gate still needs two players to run the lobby, contest a match,
rematch with changed settings and return offline. Record input and camera
feedback, mouse/keyboard accessibility of terminal actions, and visibility
of the resource strip and waypoints over crowded units. Reference-hardware
performance, physical-network play/soak and all production gates remain open.

## 2026-11-15 current checkpoint - negotiated loopback rematch

The setup screen now supports a persistent two-window loopback lobby. Host
offers settings, guest explicitly accepts, and a fresh native session starts
after each agreement. Both clients archive confirmed replays before allowing
another match. Outcome text wraps within a centered panel. The native sim and
UDP protocol/content remain unchanged.

Next exercise full matches with human input and retain recordings, including
a player-driven rematch and return to offline play. During that pass, add a
targeted integrated TCP disconnect while a peer is still confirming its native
terminal tick. Move result graphics above unit overlays, hide action hints
during setup, and give the guest's rematch settings more space. Keep previous
AI recovery, finite resource strategy, pathfinding, large battle performance,
finished content/art/audio, LAN/Internet impairment and shipping gates open.

## 2026-11-08 current checkpoint - fresh-session transport isolation

Foreign-identity full transport envelopes are now ignored without readiness,
ACK, simulation or progress-timeout effects. Current-identity compatibility
errors remain terminal. Native Debug/Release, actual same-port successive peer
pairs with all7 authentic old wire kinds,22case short impairment/fault suite and
two-session Godot bridge contract pass; see TESTING and independent session review.

Next implement coordinated setup/rematch negotiation and player flow: agree a
fresh identity and all settings before readiness, allow cancel/disconnect, retain
the first terminal recording, then complete another shared packaged game. Current
tests externally supply identity/settings; they do not implement that negotiation.
Fresh terminal capture review also found player1's defeat banner shifted right,
clipping its offline-return text. Fix and recapture this alongside the existing
dense queue/label/HUD readability debt when implementing the rematch player flow.
Keep every prior human/content/art/audio/performance/pathfinding/SPEC gate open.

## 2026-11-01 current checkpoint - contested queues and offline return

Fresh packaged pair confirms first winner7277; native22 full replays/119 prefixes,
44 commands/82 phases/35 corruptions pass. Both armies fight, both queued-shot
witnesses target opposing combat units, and the same surviving P0 Lancer resumes
its original pending anchor assault. Both former player roles return via R to
offline player0, F1 selects workers and RMB moves them; ten separate native offline
audit runs pass. See current PROGRESS/TESTING and independent contested review.
This adds verification/lifecycle hooks; existing authoritative rules are unchanged.
Initial worker-target witness was rejected and tightened before a fresh passing run.

Next implement coordinated network setup/rematch: peers agree fresh session
identity/settings before readiness, preserve terminal evidence, reject stale traffic
and verify another shared game plus disconnect/cancel behavior. Then direct full
1vAI/1v1 match play with recordings and concrete usability findings. Current6vs2
script is contested combat proof, not competitive balance or human acceptance.
Improve cramped role/waypoint HUD, labels/rings and dense queued formation overlays.
Keep terminal-fault/tail-prefix/transport-identity, AI recovery/finite-resource and
stationary-blocker/chase/service work on the roadmap. All dense-crowd/frame/response,
finished faction/map/content/art/animation/audio/VFX, physical-network/soak, human,
balance and SPEC shipping gates remain open. No COMPLETE.md.

## 2026-10-25 current checkpoint - last-worker recovery

Source `e721d48` fixes the demonstrated sole-surviving-flux-worker income failure:
retain one salvage worker and deliver mixed cargo through canonical Gather.
Native mirrored casualty test fails before/passes after, preserving paid queues,
banks, rotation and replay parity. Fixed test counter overflow and modernized
match verifier for Research/Lancer/queues/plating/typed resources. Fresh pinned
Debug/Release12/12 and packaged exploration/victory/restart audits pass; see
current PROGRESS/TESTING and independent recovery review for exact evidence.

Fresh real paired clients confirm first winner7147; native audit22replays/106prefixes/70phases/28captures/24corruptions passes. Defender army holds fullHP; contested combat and rematch remain open.

The Oct20 statement that AI cannot rebuild at22salvage is superseded: rebuilt
source metrics show22->32 at16000->16020 and natural duel tests require actual
production after prior full army wipe. Symmetric unresolved cap is not a
permanent recovery failure, balance result or full-match acceptance. General
chase/service-point iteration dependence and stationary-blocker routing remain.

Next implement coordinated match setup/rematch and verify successful-pair return
to offline with accepted movement; add contested opposing-army/pending-combat-queue
package evidence and direct complete-match play. Exercise terminal endpoint loss,
wrong-tick/hash/disconnect/no-winner-cap/accepted-tail-prefix and transport identity
regressions. Later AI/content work must support worker replacement/all-workers-dead
recovery, finite-resource strategy and varied army policies; one-worker salvage
reservation does not fulfill those requirements. Improve capture framing (current
counterattack PNG misses army), label/bar overlap and selection/waypoint clutter.
All dense-crowd, frame/response, production content/art/audio/animation, physical
network/soak, human/balance and final SPEC gates stand. No COMPLETE.md.

## 2026-10-18 current checkpoint - symmetric-map package verified

Latest PROGRESS/TESTING supersede older terminal-next notes: actual packaged
peers complete/confirm first winner7088 below cap12000;22full native replays,
105prefixes and24corruptions pass. New-map exploration/AI defeat,player victory/
restart and queued economy-network route retain package proof. Stale exploration/
scale checks repaired; no rules changed. Independent critics inspected actual
source/captures. Held armies remain undamaged; human acceptance is absent.

Exact next: correct/test rotational AI Foundry and worker service policies,
then vary AI/build parameters before attributing/changing lower-ID iteration.
Map symmetry does not make these policies symmetric; prior30/30P0 did not isolate
first-mover bias. Then coordinated setup/rematch,successful-pair offline return/
input,contested armies/pending-combat queues,direct complete games. Early-outcome
fault/tail-prefix and transport compatibility tests remain. Preserve every crowd/
frame/response,production content,art/audio,physical-network/soak,human/balance and
SPEC shipping gate. No COMPLETE.md.


## 2026-10-11 checkpoint - network route and unit feedback

Paired rendered economy clients now retain canonical evidence through exact
production/refund, flux/research/Lancer, four queued formation legs and anchor
victory. Both confirm 12000 hashes; 22 complete replays, 106 prefix checks and 19
corrupted cases pass rejection. Unit roles/front production, Lancer feedback,
per-kind health bars and network player/delay text are corrected. This is a
scripted attacker versus a holding opponent whose combat units survive undamaged;
it does not establish contested 1v1, human play, balance or the small-match gate.
See current PROGRESS/TESTING and independent reviews dated 2026-10-11.

Exact next: end the shared session when both peers confirm the authoritative
outcome, preserving terminal checksum, disconnect/desync and replay-prefix
protection. Winner tick 6988 currently waits until cap 12000 (250.6 seconds),
while input/restart are blocked. Then coordinated setup/rematch and contested
opposing-army/pending-combat queue fixtures, followed by direct full-match play.
The Oct5 simulation firing-suspension test remains separate from package evidence;
this run's group queues drain before combat. Six-unit overlay clutter/HUD occlusion
and blockout art remain. Preserve every failed crowd/frame/response, production
content, human-play and SPEC shipping gate. No COMPLETE.md.

## 2026-10-04 current checkpoint - queued feedback and verified error return

Latest PROGRESS/TESTING supersede older flux/setup/economy-network-next notes: those systems now exist. Selected units display authoritative queued destinations and full capacity. Ordinary packaged inputs verify one worker's FIFO/overflow/clearing/reselection/restart, with Debug+ten Release replays. Terminal network HUD instructions survive economy refresh; real missing-peer R returns to ticking offline play. No completion or human-play claim.

Exact next: extend the packaged two-client economy fixture through cancel/refund, research/Lancer, queued combat orders and victory; retain canonical recordings and cross-build traces. Add a combat-unit queue test that suspends pending legs during acquisition/firing plus multi-unit formation/overlay evidence. Then coordinated setup/rematch and direct full-match playtesting. Preserve all previously failed crowd/response/frame and production-content/AAA/shipping gates. See review-queues-2026-10-04.md for concrete limitations.

## 2026-09-30 user-requested larger map and fog checkpoint

64x48 economy map, camera/minimap navigation and deterministic shared team fog
are implemented and packaged. Gathering, construction, production, AI attacks,
victory/defeat and restart have retained replay evidence. See current PROGRESS,
TESTING and PLAY. Terrain occlusion and strategic AI scouting remain limited.
The next content priorities remain contested flux and meaningful technology,
then minimal setup and remaining small-match integration. Earlier fog-next
instructions are superseded by this bounded fog implementation; all final
content, performance, multiplayer and shipping gates remain required.

## 2026-09-29 player-victory and role-control checkpoint

Packaged player victory against active economic AI is now retained at accelerated
and ordinary 20 Hz pace, with input restart and every tick matching Debug plus ten
Release replays. F1 selects workers, F2 army; the counterattack leaves miners
working. HUD includes role/group/camera help. See current TESTING/PROGRESS and
review-victory-2026-09-29.md for evidence and limits. Scripted success does not
establish human play, balance or the complete small-match gate.

Next implement contested flux and meaningful technology through canonical commands
with economic-AI participation; fog/scouting and minimal setup follow. Preserve
queued-orders/focus-targeting/economy-network requirements and every failed dense-
crowd, response/frame, production-content and shipping gate. This supersedes the
player-victory-next line in the historical checkpoint below. No COMPLETE.md.

## 2026-09-29 economic AI and anchor outcome checkpoint

The default offline economy now has canonical-command Gather/Build/Train/
AttackMove AI, attackable structures, anchor victory/defeat/draw and restart.
Destroyed Foundries forfeit paid queues and reopen their navigation footprints.
The package has audited player production, opposing economy, attacks, defeat
and restart at accelerated and ordinary speed; player-victory remains unverified
in the package. Enemy-building context is proximity AttackMove, not exclusive
focus targeting. Queued unit orders remain missing.

Next retain a packaged player-victory route against economic AI, then implement
contested flux plus meaningful technology and AI use through canonical commands.
Fog/scouting and a minimal setup screen follow. Do not claim the full small-match
milestone before that complete route, full required systems and direct playtest.
Preserve all dense-crowd, latency/frame-budget and production-quality failures.
See current PROGRESS/TESTING and review-match-2026-09-29.md for evidence limits.
This checkpoint supersedes the older economic-AI-next instruction below.

## 2026-09-27 production checkpoint: economic AI and victory next

Paid Foundry queues/population now work in the package: T trains a 50-salvage
Strider, X refunds the last queued unit, five queue slots, 100 training ticks and
12 live-plus-reserved population. New units can be selected and commanded.
See current PROGRESS/TESTING and independent production review for exact scope.
Continue the small-match sequence at economic AI and anchor combat/victory,
using the same canonical commands. Define destruction treatment for paid queues
when adding building combat. Finish queued unit orders/enemy context targeting
alongside that match integration. Flux/technology/fog/setup follow. This current
checkpoint supersedes older production-next instructions below while preserving
all gameplay-first priorities and final scale/quality/shipping gates.

## 2026-09-26 economy checkpoint: production is next

The first packaged worker/salvage/construction increment is verified; see the
latest PROGRESS.md, TESTING.md and economy review. Continue the small-match
sequence below at step2: resource-funded unit production, queues and population
limits, with visible purchase/queue/spawn feedback and canonical replay tests.
Then deliver economic AI and anchor victory. The earlier instruction to deliver
the first economy increment has been fulfilled for its bounded scope. Existing
large-crowd/performance/production-quality failures remain required final gates.
This checkpoint preserves the user's gameplay-first sequencing change below.

## Current priority: complete a playable small match (2026-09-26)

User-directed sequencing change: build the complete small RTS gameplay loop now.
This section supersedes older movement-first next steps in dated checkpoints,
reviews and handoffs. Preserve the existing game, deterministic architecture,
tool pins, regression coverage and every final SPEC acceptance requirement.
Large-scale crowd recovery and performance acceptance remain required, but are
no longer prerequisites for implementing economy, construction or match content.

The next development run must deliver the first playable economy increment:
command anchors, workers, salvage deposits, gather/return orders, resource
accounting and construction of a production structure through canonical commands.
Expose selection, resource totals, build costs and construction progress in the
actual packaged client. Reuse existing combat and presentation where suitable.
Start with this bounded feature increment and carry it through to playable
interaction; do not spend the run exclusively on a new movement experiment.

Implement the remaining small-match scope in this order, with each checkpoint
adding a usable part of the same match:

1. Worker harvesting and construction, as specified above, including valid
   placement and movement around the structures actually used in the match.
2. Resource-funded unit production, production queues and population limits;
   clear command feedback, queued unit orders and enemy context targeting.
3. A canonical-command economic AI that gathers, builds, produces and attacks;
   destroy the command anchor to win, with defeat and reliable restart.
4. Contested flux, a meaningful technology progression and fog/scouting, with
   the AI participating in those systems and a minimal skirmish setup screen.
5. Integrate and play complete matches, address demonstrated blockers, and
   provide readable unit/building roles, essential action feedback and sound.

Use one small map and a modest starting population to develop this milestone.
That working scope does not replace the final two factions, three maps, unit
rosters or 200/500-unit budgets. Fix movement/collision, dynamic construction,
determinism or performance defects immediately when they block the small match;
retain failed large-scale fixtures and defer unrelated solver research until
the gameplay loop works. Do not hide failed scale gates or mark them passed.

Small-match acceptance requires an actual packaged game in which a player can
start from workers and an anchor, gather both resources, construct, produce,
tech, scout, fight an economic AI and reach victory or defeat, then restart.
Retain complete-match command recordings with matching Debug/Release replays,
inspect gameplay captures and record direct playtest findings and remaining
limitations. A headless AI battle, a build, or passing infrastructure tests alone
does not establish this milestone or human-play quality.

Each development handoff must state what the player can newly do, how that was
verified in the package, and the next missing gameplay capability. If a blocker
prevents that increment, retain a concrete reproducer and a bounded repair plan;
do not repeatedly substitute diagnostics-only passes for gameplay delivery.
Build Debug and Release and run the relevant existing and new checks before
committing implementation. Broaden verification for affected simulation,
replay, network and presentation behavior; avoid repeating unchanged suites
without a new change, failure or unresolved concern. Shipping still requires
the full regression and independent review in SPEC.md.

## Milestone order

1. **Foundation / playable skirmish (first increment verified):** independent deterministic sim, canonical commands/persistent replays/tests, pinned extension, camera/selection/move/combat, original animated Blender unit and packaged runtime evidence exist. Production art, crowd routing and manual responsiveness remain open.
2. **Real network lockstep (packaged loopback client path verified):** protocol 2 scheduled frames and independent executed checksums now drive two rendered Godot packages through the reusable Session. Players select their own army; readiness/stalls/errors/final confirmation and explicit input delay are visible. The six-case client suite covers clean/80/160 ms RTT, withheld input, mismatched delay and disconnect, with exact applied-prefix replay and original event-to-execution/render timing. Offline mode remains intact. This is loopback combat-skirmish evidence, not LAN/Internet or full RTS multiplayer acceptance. Only three synthetic commands per peer/profile were measured; strict pacing and frame targets remain unmet. Follow-up network gates: broad input phase/cadence and queued-during-stall/tail tests, packaged post-advance desync recording, physical endpoints, coordinated match setup/restart and complete-match/30-minute soak. Preserve all CLI/API/client regressions and tool pins.
3. **Complete small match (active milestone):** implement the playable economy increment and ordered gameplay scope above. Existing any-angle routes, bounded crowd fixes, control groups and replay/network infrastructure support this work. Repair movement defects that block the match; the failed dense-stream and scale-performance gates do not block gameplay feature development.
4. **Scale, content and production systems:** after the small match works, complete general crowd recovery, dynamic routing and representative 200/500-unit performance, expand to two asymmetric factions and three maps, and finish the art/animation pipeline, UI/audio/VFX, tutorials, accessibility and match UX. Preserve the existing scale contract, failed reproducers and quantitative budgets.
5. **Quality iterations:** independent visual/RTS/determinism/performance critics, reference comparisons, large battles, balance, responsiveness and network soak on documented hardware.
6. **Shipping gate:** full regression, actual complete games, reproducible package, adversarial independent review against every SPEC requirement. COMPLETE.md only with passing evidence, then pause automation.

Reorder work when measured defects justify it, preserving architecture and all quality gates. No deadline-based relaxation.

## 2026-09-13 checkpoint refinement

Historical evidence and deferred investigation notes follow. Their sequencing
instructions are superseded by the current priority above.

The existing Scale128 scenario is now available in the actual offline package
with configurable 1..250 walkers per side, map-aware camera/orders/minimap and
restart preservation. Packaged 200/500-unit InputEvents and full recorded tick
hashes replay across builds/repeats; see TESTING.md. Large-map networking remains
separate. This is diagnostic access to the same simulation, not complete matches.

Early opposing-stream bias and bounded common lateral translations both failed
the unchanged 500-unit crossing case and were removed. The critic proved legal
lateral moves can merely oscillate and press neighbors against the ridge ends.
Next movement work: purposeful backward decompression and a retained passing side,
with explicit Stop/Hold/firing eligibility and the same full safety/progress gate.
Do not repeat undirected lateral fallback or merely increase component limits.

Large-map captures expose poor crowded readability and failed frame intervals.
The same-run twelve-unit capture also slows under hidden-window conditions, so
first profile ordinary foreground play with controlled presentation conditions;
separate capture/fixture overhead, snapshot conversion, skeletons, draw calls and
HUD cost before choosing an optimization. Preserve the original budgets and
report actual product responsiveness separately. The former movement-first
content prerequisite is superseded by the current small-match priority.

## Required movement and pathfinding acceptance (retained final gates)

These requirements remain mandatory for final acceptance. During the active
small-match milestone, prioritize the subset needed for the actual match;
complete the general scale requirements in milestone 4.

2026-09-20 evidence refinement: ordinary-play stage profiling is now available
in `tools/profile.ps1`, with raw focus/window/stage samples, payload fingerprints
and an independent verifier. A measured HUD optimization batches static minimap
cells and avoids hidden-bar projections; final 500-unit HUD p95 is 4.501 ms.
Whole-frame p99 remains 20.400/63.897 ms for 200/500 units on the development
host. Focus flags pass in hidden launches, but unoccluded human foreground play,
same-state engine animation/skeleton/render attribution and representative frame
acceptance remain open. Preserve the independent evidence in TESTING.md. This
does not change the failed crowd-progress gate. It does not block the current
small-match gameplay implementation.

The bounded current-map implementation now has arbitrary authoritative headings and static clearance routes. Finished movement must additionally satisfy the dynamic crowd, route quality and performance gates below, with direct travel toward unobstructed destinations and efficient routes around obstacles. Neither four/eight-direction movement nor presentation-only smoothing satisfies this requirement.

The algorithm and navigation representation remain open: constrained Delaunay triangulation is not required. Choose the strategy using measured route quality, runtime cost, memory use and deterministic behavior. All authoritative routing, collision and avoidance remain in the standalone integer/fixed-point simulation, with stable ordering and identical Debug/Release replay results.

Acceptance requires:

- **Optimal or near-optimal paths:** measure route length/cost against an independently validated shortest feasible reference using the same unit clearance and terrain costs. Include open ground, angled walls, concave obstacles, narrow passages and long detours. Define and record a quantitative near-optimality tolerance before accepting the implementation; report worst-case as well as aggregate error. Visual smoothness alone is insufficient.
- **Fast, efficient execution:** profile initial group orders, shared destinations, repeated orders and replanning after blocker changes on the existing representative 200-unit and 500-unit scenarios. Record pathfinding time, simulation p95/p99, memory and command-response latency; meet the existing SPEC budgets without weakening them. Bound and deterministically schedule work to avoid frame/tick spikes.
- **Robust movement in actual play:** validate unit clearance, consistent speed across headings, responsive stop/retargeting, crowded chokes, opposing streams, moving blockers, unreachable goals and dynamic construction without clipping, permanent crowd locks or needless zigzags. Measure dynamic crowd behavior separately from static shortest-path quality so necessary collision avoidance is distinguished from poor global routing.
- **Evidence before acceptance:** retain deterministic regression fixtures, route-quality comparisons and performance captures; inspect packaged gameplay recordings and obtain independent pathfinding/playability review. Any-angle movement and efficient near-optimal routing are required functionality, not optional late polish.

Controlled diagnostic contract (2026-09-25): fixed seed/map/tick 40, fixed
camera and clip phase 0.25 seconds. Pose refresh repeatedly submits that pose;
pose frozen initializes the identical pose and disables automatic updates.
This measures manual resubmission plus downstream effects, not ordinary
animation, isolated skeleton/GPU time, or gameplay. Expanded static geometry
and exact bone-pose hashes must match for comparisons. A rebuilt native DLL
caused the first implementation comparison to reject; fresh matched-native
captures use a separately retained baseline PCK with the final EXE/DLL.

## 2026-09-26 movement experiment rejection

Six portal-lane variants failed the unchanged 500-unit crossing (25/0/12/49/84/72
exact arrivals). All authoritative changes were removed. The reviewed checkpoint
retains twelve small regression trajectories, exact relative-sweep checks and
final routing diagnostics. Read `review-crowd-recovery-2026-09-26.md` and the
rejected experiment archive before resuming. Fixed gate offsets and passing-half
restrictions did not coordinate same-stream merging, egress or goal fan-out.
The deferred movement investigation calls for bounded follower dependencies and cooperative entry/exit ordering,
with a geometrically valid progression objective and full collision checks;
retain exact goals and immutable Stop/Hold/firing eligibility. Passing the small
tests is preservation evidence only. Dense arrival, full matches, production
content, responsiveness, reference performance and shipping remain open.

## 2026-09-26 cooperative follower checkpoint

Bounded transactional following fixes the demonstrated tangent-convoy defect:
six units now advance together without artificial stops or lateral diversions.
Canonical goals, exact full-tick relative sweeps, immutable Stop/Hold/firing
participants, rollback and deterministic work caps are preserved. This does not
solve opposing-stream progression, and the full arrival contract remains intact.

The optional six-unit reversed-goal probe isolates the next smaller defect.
Five units arrive; unit 2 stops at (2448,2928), targeting (2304,2944), between
already-arrived neighbors at z=2816 and z=3072. Independent frozen-scene geometry
permits vertical alignment to z=2944 at x=2448, then horizontal travel into the
exact slot. When this deferred investigation resumes, implement bounded, collision-checked goal-axis or multi-blocker
clearance-boundary candidates. Prove this canonical fixture before combining it
with cooperative entry/exit ordering on the unchanged 500-unit opposing stream.
Do not displace stopped arrivals, change goals, substitute static feasibility for
executed progress, or claim transaction-cap/cycle exhaustion coverage that has
not been exercised. Preserve replay/network/package gates and original budgets.

## 2026-10-19 checkpoint - rotational policies done

AI/service/exit/formation/tie policies are now exact rotations (mirror test). Residual duel
bias is combat tie order. Exact next: quantify/neutralize combat-order bias, vary AI build
parameters, general stationary-blocker deadlock handling, then setup/rematch and contested
network fixtures. All prior gates stand. No COMPLETE.md.
