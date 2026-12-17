# Voidfront progress

## 2026-12-16 21:00 America/Los_Angeles — opposing walker clearance

Clean dev 90d3f4c, remote 98abc20. Reproduce edge-50 at 32/50
and the eight versus nine coordinate boundary. Test swept lateral
clearance, the guest-late start and prior arrivals. Check replay
selection under small cursor drift and the moving bar at tick 517.
Verify both MSVC builds, packaged play, replays and lockstep.

The original Release crowd tests failed both new 50-unit cases.
Checking just one stride past the flank lost 16 more walkers.
Checking a full diameter and allowing offset opponents within one
stride of contact gets both groups through by ticks 1,593 and 1,660.
The detour preserves each order and rechecks the lane after turning.
MSVC headless Debug and Release passed 12/12, as did Windows Release
and the Windows Debug crowd test. See artifacts/edge-2026-12-16.

Across 209 starts 7,286 of 9,366 arrived, up 474. No arrivals lost.
116 earlier, 74 delayed up to 340 ticks in 30_0_8. All 49 slot
reissues kept their traces. Both ordinary dense streams still jam.
Two native UDP peers confirmed 1,800 ticks, all 50 arrived at
1,542 and the guest stalled 25 times during concurrent testing.

Paused replay Ctrl-click keeps the original aim through two
logical pixels of drift while the tick and projected hits match.
A shorter diagonal keeps the selected bar on the left at 517.
The exported PCK preserved 8,400 first picks and 159 steady retries.
One-pixel drift recovered 634/636, up from 536. The 720p camera
challenge still clips 114/720 placements. See visual/cross.mp4,
visual/final-sc2.png and the edge-visual review. Debug step, guard
and gather plus PCK step passed. Both offline outcomes restarted
and six packaged loopback cases passed on the named Windows export.
The six files in artifacts/edge-windows-2026-12-16 match the
default package. Prior export retained.

Group approach experiments isolate the remaining entry jam.
The ordinary 200 and 500 get zero across the far edge. A pair of
temporary Move targets offset by 20 tiles then restored at 420
gets 200/200 to their exact slots and 444/500 across with 423
at their slots. These are diagnostic commands only. Both readers
passed group-500-split at 4,000 ticks. Next derive temporary lanes
from passage geometry before contact and preserve canonical goals.
See the roadmap, edge review and tools/verify_wall_crossing.py.

Both builds in both trees passed 12/12. The 2,000-tick replay
and ten repeats matched. All 23 native transport cases passed.
The Windows pair won for player 0 at 7,207 with hash
ed8a604a442c9079. Both returned offline. Their VFRs match.
Both builds also reproduced all 7,208 states on Dec 15 inputs
after the identity change. The optional recruit audit found no
paid recovery witness in either ordinary offline match.

At 1080p the 200/500 profiles missed budget at 20.846/73.840 ms
p99. See profiles.json and the edge-frame PNGs. See TESTING for
the full verification paths. No human play or shipping claim.
Remote dev is 98abc20. Prior automatic approval review requires
explicit authorization to publish the outgoing verification ledger.

The contested audit passed 22 full playbacks and 123 prefix
checks. It rejected 39 corruptions. See contested-audit/summary.json.
Next tackle the ordinary dense crossing using the group experiments.

## 2026-12-15 21:04 America/Los_Angeles — clearing the last formation slots

Clean dev ebae62d. Reproduce the three friendly walkers blocking
each other in slots-40 (37 arrivals). Try a collision-checked yield
without replacing orders. Compare prior arrivals, sustained waits
and dense cases. Address ambiguous replay picks at 720p and check
the exported game, replays and peer agreement.

The old crowd suite failed the new slots-40 test. Reusing the
settled group search for allies within four tiles of their goals
gets all 40 there by 1,165. Walker 17 goes east to escape before
turning back west. Both builds reproduced the queued and interrupted
orders in the crowd suite. A new replay reissues walker 2's original
slot at 1,077 and finishes by 1,245. At 1,075 only 36 arrive.
See artifacts/slots-2026-12-15 and the two slots-retry recordings.

Walker 3 was circling every 24 ticks. On its final unqueued step
a waiting ally can now give it room before 3 has waited a full
second, only when the yield also advances that ally's own order.
At 1,059 walker 17 shifts north by one coordinate. All 49 reissue
timings 1,040–1,088 now finish, up from zero on ebae62d. The
ordinary 40 finish by 1,166. Both headless builds passed 12/12.
Across 209 starts the exact count rose from 6,804 to 6,812 with
ten earlier, none later or lost. Both dense armies still get zero.
The six-tick shifted UDP pair confirmed 1,600 ticks without stalls.

Replay Ctrl+click cycles friendly units in distance order and
the HUD identifies the selection by number. The final PCK kept
all 8,400 first picks. One steady Ctrl+click recovered 159/159
misses. With a one-pixel drift it missed 100/636 first retries.
Debug step, guard and gather checks and the PCK step test passed.
An unpaused capture shows a 49.82-pixel bar flip at tick 517.
See the independent visual review and visual/cross.mp4.

MSVC Debug and Release passed 12/12 in both trees, the 2,000-tick
replay and all ten repeats matched, and 23 native and six Windows
transport cases passed. The first Windows suite's reader changed
mid-run. Use client-repeat. Both offline results restarted.
The six packaged files match artifacts/slots-windows-2026-12-15.
On this host p99 at 1080p was 21.807/90.258 ms for 200/500 units.
With 500 poses held at tick 40, repeatedly seeking the same frame
cost 47.002 ms p99 versus 19.051 when left alone. See pose.json.

The contested Windows peers agreed on player 0 victory at 7,208
with hash 425326362735a00a and both returned offline. The two
recordings matched, with 22 full and 128 partial replays checked.
Both native builds reproduced all 7,212 hashes on Dec 14 inputs.

Next use edge-50 to find clearance past walker 31. Moving 23 south
eight coordinates still leaves 18 stuck. Nine lets all 50 finish.
Keep the two controls and check unpaused replay ownership at 517.
The current build remains a prototype. Remote dev was 98abc20.
Prior automatic approval review requires explicit authorization
before publishing the outgoing verification ledger.

## 2026-12-14 21:02 America/Los_Angeles — passing at exact contact

Clean dev 786a2cb. Reproduce the 2/38 host-late crossing and test
paired lateral movement without changing orders. Compare individual
arrivals across the prior 177 starts. Diagnose peer watchdog failures
and inspect selected replay bar stability during a crossing.

Two opposite Move orders at exact contact can now pass after the
ordinary group retry finds no route. Both walkers step one radius
sideways and travel in parallel. Each actual step still checks live
traffic. Both the one-tick and two-tick starts are covered, including
a queued leg and mid-pass Stop, Hold and replacement Move. The first
candidate lost 37 previous arrivals. Waiting for a retry and checking
it independently of the follower rotation recovered all 37.

Across 177 starts, exact arrivals rose from 4,654 to 5,403 with
none lost. Of prior arrivals 49 took longer, up to 174 ticks.
Host-late 38 improved from two arrivals to all by 1,069. Both dense
streams still have zero arrivals. See the independent passage review
and artifacts/passage-2026-12-14. Both MSVC trees passed 12/12 in
Debug and Release, plus 2,000 matching ticks and ten repeats.

Native peer reports now preserve polling gaps, last accepted frame
and checksum, and whether a turn was already buffered at timeout.
The watchdog threshold and network protocol are unchanged. All 23
native cases and six packaged cases passed. A three-tick shift of
host-late 38 delivered all walkers by 1,230 over two UDP processes.
The guest still spent 1,311 ms stalled during concurrent tests.

The inspected replay health bar uses a short horizontal leader when
vertical placement would jump across a crowded column. It also
rechecks the exact vertical limit after pixel rounding. Both fixes
failed their regressions before and passed on live Debug and the
exported Release. Roof overlaps fell from five to zero in 319 probes
per size. The tick 541 jump is gone. Independent review found a
39.75-pixel jump at 512 and the 720p click on 11 still selects 9.

Both offline outcomes and restarts passed. All six distribution
files match artifacts/passage-windows-2026-12-14/Voidfront.exe and
its companion files. No shipping or human-play claim.

The contested Windows peers agreed on player 0 at 7,212, hash
4f73642f857babef, and returned offline. All 22 full and 154 partial
replays matched. Both builds reproduced all 7,176 prior match hashes
on the old inputs. Isolated stagger-48 passed 1,600 ticks with no
stalls. The old timeout remains unexplained. 1080p wall p99 was
27.965/93.573 ms at 200/500, both over budget. See TESTING.

Next reproduce the three friendly walkers blocked near formation
slots in slots-40. Only restoring after four steps of a paired
retreat and sidestep clears the new three-versus-four controls.
See the roadmap. Remote dev verified at 98abc20. Publishing the
outgoing ledger still requires approval after prior automatic review.

## 2026-12-13 20:57 America/Los_Angeles — forward detours and replay inspection

Starting on clean dev at f9c218b. Reproduce the 17 stranded walkers
in the 50-unit crossing and the 26 stranded when orders start at
20 and 22. Test a shorter trailing search extent with live sweeps,
individual arrival comparisons and separate peers. Check whether a
leader can keep the inspected replay bar clear at tick 520.

Both new crowd tests failed on f9c218b. A one-tile rear limit after
four over-capacity square searches clears the simultaneous 50 by
1,517 and the +3 start of 48 by 1,395. The 20/22 start needed a
separate change. Walkers 17 and 37 repeated a 26-tick cycle because
two distant, stationary Move orders prevented a staggered retry.
Ignoring those neighbors outside contact range for that decision
clears all 40 by 1,322. Live sweeps and slot assignments still apply.

Independent comparison of 177 starts found 60 added arrivals, none
lost, 41 earlier and 52 later by up to 67 ticks. The 200/500 traces
still have no arrivals despite passing full motion audits. See
`artifacts/forward-2026-12-13` and the movement review.

The single inspected Scale128 replay bar can move sideways and
point back to the walker when vertical separation fails. The
tick 520 regression failed before and passed in source and the
exported PCK. Across 319 sampled roof points per resolution,
overlaps fell from 24 to five at 720p and 25 to five at 1080p.
One 720p click still picks 9 instead of 11. Inspect the jump at
541 in `visual/after-hud.mp4`. No click behavior changed.

Debug and Release passed all 12 CTest cases in both build trees.
All six files in `artifacts/package` match the named build
`artifacts/forward-windows-2026-12-13/Voidfront.exe`.

Both 4,000-tick packaged viewpoints matched native playback. Watch
`visual/after-crossing.mp4` for the old and new passage. Even with
all 50 arriving, walker 22 waits 31.2 seconds. The 23 native transport
cases passed. Four 1,600-tick UDP crossings agreed, including a +3
start that leaves 24 of 50 behind. The +3 start of 48 incurred 2.25 s
of guest stalls during concurrent work. Both offline outcomes and
restarts passed. The first Windows transport run captured an extra
Stop. Six fresh cases and the two-round disconnect test passed.

Six new recordings preserve the next jams and controls. Start with
the 38-unit host-late case. Moving 9 north by 63 coordinates at 800
leaves 36 stuck. Moving it 64 clears all by 1,515. The roadmap and
both independent reviews describe the paired experiment to try next.

The two packaged Windows clients agreed on player 0 winning at
7,176. All 22 full and 153 partial replay checks passed. Replaying
the Dec 12 commands on this build matched the prior 7,205 hashes.
At 1080p, wall interval p99 was 27.601/77.186 ms for 200/500 units.
The first isolated 48-walker exchange timed out on both peers at
1,173 despite matching hashes. The repeat confirmed all 1,600 ticks
without stalls. Keep the timeout and extra Stop open. See TESTING.md
for the commands and evidence. No human or shipping acceptance.
Remote dev checked at 98abc20. The earlier automatic approval rejection
still requires explicit authorization to push the verification ledger.

## 2026-12-12 21:01 America/Los_Angeles — staggered crossings

Starting on clean dev at 4d4e503. Reproduce the two-tick stagger
that strands three of 40 walkers, examine stale terrain turns and
check the effect of a tighter search on the 16/50 crossing. Compare
individual arrivals, swept motion, replay hashes and separate peers.

Waiting Move units now skip an obsolete tangent when they have a
direct terrain-clear route and nearby movers have waited a second.
After the two existing searches exceed the obstacle cap, shorter
windows can still find a path. Settled ranks now admit the central
blocker plus eight neighbors. All committed steps retain live checks.

The staggered 40 and 36 finish by 1,128 and 1,408. Simultaneous 50
improve from 16 to 33. Independent review of 176 cases found 462
additional arrivals, none lost, 186 later by up to 142 ticks. Both
dense crossings remain jammed. Debug and Release MSVC passed 12/12
in both build trees. Four two-process UDP sessions agreed for 1,600
ticks each, including the +20 start that strands 26 of 40. See
`artifacts/stagger-2026-12-12` and the movement review under
`.voidfront-agent`. Next test the forward search described there.

The single inspected walker in Scale128 replays now keeps its
outlined bar clear of nearby roof targets when vertical space permits.
The two-unit selection test failed at both roof heights before the
change and passed in source and the exported PCK afterward. The
pre-HUD package overlapped walker 22 in 51 of 75 samples and the
new one in zero. At 1080p, 25 of 319 wider samples still overlap.
The visual review documents the 720p click miss and remaining debt.

The six files under `artifacts/package` match the named export
`artifacts/ranks-windows-2026-12-12/Voidfront.exe`. Both exported
viewpoints matched native playback for 4,000 ticks. Inspect
`artifacts/stagger-2026-12-12/visual/stagger-comparison.mp4`.

The 50-walker control is preserved as four original VFRs. One
coordinate of southward movement from walker 23 at 1,500 frees
all 50 by 2,078. An unchanged Move leaves 17 behind. Both readers
agree through all 4,000 ticks. See `TESTING.md` for replay, match
and sweep receipts. The 200/500 runs passed collision checks at
2.200/3.055 ms step p95 on this host but neither made an arrival.

The Windows package passed both offline outcomes and restarts,
six transport cases and a two-client loopback victory at 7,205.
The isolated +20 crossing confirmed all 50 without the earlier
stalls. Frame p99 was 20.782/72.444 ms at 1080p for 200/500.
No shipping claim. Remote dev still points to 98abc20. Publication
remains blocked on explicit authorization for the earlier verification
ledger in the outgoing history.





## 2026-12-11 20:59 America/Los_Angeles — stalled opposing groups

Started on clean local `dev` at `8272494`, four commits ahead of the
last verified remote. The 26-walker crossing leaves seven behind after
4,000 ticks. Reproduce the clearance threshold, test a bounded route
through the jam with the original Move orders, and check for regressions
across roster sizes, separate peers and the Windows replay.

After both single-blocker maneuvers fail, stalled opposing Move units
can now search around the settled cluster. The planner reserves room
for terrain and halves the search window if needed. The original
26 walkers reach their exact slots by tick 1,066. The 30- and 48-unit
orders complete at 1,242 and 1,450. No extra orders are required.

MSVC standalone Debug and Release each passed 12/12. Both readers
agreed across 4,000 ticks, and the motion oracle checked 104,026
positions per read. Four separate-process UDP sessions using three-
and twenty-tick starts passed at 1,320 ticks. The independent 176-case
comparison gained 2,010 arrivals and lost none. Twenty-four individual
arrivals took up to 67 ticks longer. Both larger stress crossings still
have zero arrivals and shifting a single start can still jam a group.

The Blender walker has a wider dorsal panel and four team-colored
shoulders with inset ceramic detail. The bind pose, all 225 animation
channels and triangle count match the previous export. Single Strider
clicks use the midpoint between chassis and roof. Drag selection
retains its previous center. Across 223 matched
samples at each of 720p and 1080p, scripted roof clicks went from
31 wrong selections to zero. Clicks above the panel can still miss.

The pinned Godot package is `artifacts/crowd-windows-2026-12-11/Voidfront.exe`.
The replay comparison film is
`artifacts/crowd-2026-12-11/visual/crowd-comparison.mp4`.
Both exported viewpoints matched native replay through tick 4,000.
The scripted offline victory and defeat both passed restart checks.

Two packaged clients confirmed the win at 7,205 and returned to
offline play. The match audit passed 22 full playbacks and 119
prefixes. Both Windows builds passed 12/12. Development p99 wall
intervals at 1080p were 21.042 ms and 73.980 ms for 200 and 500
units. At 80 ms RTT one peer measured 175.311 ms p95 execution.
Two serial repeats were near 142 ms. Each peer had only three inputs.

Next open `.voidfront-agent/replays/2026-12-11-late-40-plain.vfr`.
Three allies stop at the wall with 37 already through. Reissuing
walker 23's unchanged destination at 800 clears the group by 1,198.
Check for a stale terrain turn, then compare the one-tick offset
at 36 and the search budget at 50. Keep the selection overlap and
9.9-second wait in the independent visual review open. Publication
still needs explicit approval for the earlier verification ledger.

## 2026-12-10 21:01 America/Los_Angeles — recurring motion at the Scale128 wall

Started on clean local `dev` at `0e0e24f`, with the prior verification
ledger pending publication at the recorded remote tip `98abc20`.
The three walkers in the wall-orbit replay repeat their positions
every 26 ticks. Reproduce the loop and the one-unit Move control.
Compare candidate detours against nearby departures and the six-walker
slowdown. Verify canonical commands, fixed destinations and swept
clearance in native and packaged playbacks.

The lead walker now waits one tick when an opponent has just chosen a
replacement detour and the only nearby third body is an allied
Move unit behind the lead's blocked leg. This lets the opponent take
its first step before the lead picks a route. The original walkers
reach their assigned slots at ticks 790, 811 and 800, with full health
and no extra commands. The six-walker timing control finishes at 881
instead of 945. In the 529-case review, both remaining looping groups
complete. Every previous arrival is retained. Fifteen individual
arrivals take up to 12 extra ticks, while no group settles later.

The Windows replay shows the selected walker's distance to its goal
and the net change over the previous two seconds. A new destination
starts a new measurement. In the exported payload, the recovered
walker closed by 5.00 units over the last two seconds at tick 501.
A stalled walker in the new 26-unit fixture closed by 0.00 at tick 800.
At the encounter, overlapping chassis still make team accents hard
to distinguish. See TESTING.md for the native and Windows evidence.

The pinned Windows package passed both scripted offline restarts.
Two rendered clients confirmed the contested match at 7,206 and
returned to offline play. The development package is
`artifacts/orbit-windows-2026-12-10/Voidfront.exe`.

Next is the 26-walker crossing in the roadmap. Seven walkers stay
at the wall while the other nineteen arrive. A 12-coordinate
side-step for walker 6 frees all seven and settles the group at
1,251. The retained 11-coordinate control still leaves seven behind.
Both 200- and 500-unit opposing streams retain zero exact arrivals.

## 2026-12-09 20:57 America/Los_Angeles — three walkers beside the Scale128 wall

Started on clean `dev` at `675d6e6`. The retained owner-split Move
orders leave three walkers idle from tick 389 through 4,000 on the
same Scale128 passage that the prior pair fix cleared. The one-tick
departure control lets all three arrive. Reproduce the original jam,
test exact clearance when the padded detour has no usable path, and
check the result in the separate-process peer and Windows replay.

The 16-unit margin around a blocking walker discarded routes through an
open strip between occupied footprints. When both opposing Move orders
have waited and the padded corners fail, the planner now tries the
same corners at exact clearance. It checks the onward leg against
terrain and current unit sweeps before installing the turn. Each
executed step still uses the normal collision checks. Walker 3 starts
moving again at 412, and units 2, 3 and 4 arrive at 807, 788 and 777.
The stationary fourth walker stays put. The earlier departure control
preserves every recorded state.

The regression failed at zero arrivals before the change. The
standalone MSVC Debug and Release suites each passed 12/12 afterward.
The independent 529-case sweep found four more completed three-walker
crossings and 13 more completed six-walker crossings, with no lost
arrivals. Eight previously completed six-walker cases took up to 94
ticks longer. All 571,781 historical guard hashes matched. Both dense
crossings retained zero exact arrivals through tick 4,000.

The owner-split UDP replay confirmed all 4,000 ticks at hash
`7f0439a55d1816d6`. Both exported Windows viewpoints play those same
canonical commands. The package is
`artifacts/wall-crossing-windows-2026-12-09/Voidfront.exe`, and the
matched Windows film is `artifacts/wall-client-2026-12-09/wall-comparison.mp4`.
The fixed view shows the walkers separate by tick 500. Small team
accents and similar chassis still make the cluster hard to read.

Both scripted offline outcomes restarted. Two Windows clients
confirmed the contested win at 7,205 and returned to offline play.
The 23 native and six packaged transport cases passed, and the
terminal-loss control completed its rematch. See TESTING.md and
`.voidfront-agent/last-run.json` for verification receipts.

Development-host 1080p frame p99 was 21.001 ms at 200 units and
69.709 ms at 500 units. Both exceeded the 16.67 ms budget. In the
next movement fixture, all three walkers remain active and repeat
the same 26-tick pattern. A one-fixed-unit Move at tick 600 clears
the passage in the retained control. The roadmap names the exact
commands and a six-walker control that took 94 more ticks this run.

## 2026-12-08 21:00 America/Los_Angeles — opposing Move orders and deposit visibility

Started on clean `dev` at `ad841f4`. Two opposing walkers oscillate for
4,000 ticks on the 128-square crossing. A one-tick guest delay lets both
arrive. Reproduce this with ordinary canonical orders, check the fix
against nearby departure times, combat and larger crowds, and verify it
through separate processes. The Windows replay also places a mineral label
over workers and the inspection panel at close zoom. Inspect both zoom
levels after correcting the label placement.

At tick 405 both enemies used to replace their blocked detours toward the
same side of the passage. The existing one-tick yielding rule now also
applies to opposing walkers on plain Move orders. In the original replay
they arrive at ticks 772 and 774. The prior build fails the new swept
clearance and exact-arrival test. All 437 tested pairs with nearby goals
and departure times now arrive, compared with 389 before. The independent
reviewer found two later AttackMove commands whose changed approach
positions turned a win into mutual elimination.

The native UDP peers can now exchange commands on Scale128. Each peer
received only its owner's input. They agreed on 1,020 ticks both before
and after the movement change. With a 20-tick startup the old walkers were
still moving in circles at the cutoff. The new walkers first reached their
goals at 792 and 794, then stayed there. The audit checked all 2,042 unit
samples for terrain and relative swept clearance. All 23 transport cases
passed, including rejection of a Foundry/Scale128 mismatch before tick one.

The reserve label now stays near an on-screen deposit and moves to a
clear position when the replay HUD or a visible worker covers it. At
tick 7,200 the old close-up put “SALVAGE 432” across two workers and
6,344 square logical pixels of the HUD. In the final package, the number
was readable throughout 120 consecutive ticks on each start. On player
1 the label changed position seven times, and the crowded pad can still
be difficult to identify. Both Windows viewers matched all 9,600 native
hashes in their respective recordings.

In 1,080 independently checked group crossings, the number unfinished at
2,000 ticks fell from 358 to 16. All 571,781 hashes in 18 historical guard
games matched. The 200- and 500-unit opposing streams still produced zero
exact arrivals by tick 4,000. Serial 1080p frame p99 on the development
host was 22.089 ms and 70.163 ms respectively against the 16.67 ms target.
An isolated 80 ms RTT test measured scripted event-to-execution p95 of
158.426 ms and 141.725 ms, with three inputs per player.

The Windows build is `artifacts/crossing-windows-2026-12-08/Voidfront.exe`.
All six default package files match it. Watch the encounter in
`artifacts/pair-integration-2026-12-08/film-after/crossing.mp4`.
The two-client contested match ended at 7,205. Both clients confirmed
hash `7dadc23af13151cb` and returned to offline play. Scripted offline
victory and defeat both restarted. The six-worker network control still
settled the whole field and banked 1,850 per side.

Next, three walkers jam at the wall beside the same passage by tick 389.
Moving one three fixed units west releases all three. Moving it two
does not. Both outcomes reproduced between live peers. See the roadmap
for the retained commands and the clear tangent that the ordinary
detour search missed.

## 2026-12-07 20:58 America/Los_Angeles — six workers sharing home salvage

Started on clean `dev` at `d75e5bd`. In the retained Glass Reach opening,
four of six workers stop on an ordinary Gather order. By tick 9,600 the
bank reaches 1,530. Moving one worker 42 fixed units clears the approach
and the crew banks 1,850. Trace that difference, exercise both starts and
nearby purchase timings, then check delivery conservation across two live
peers and inspect the economy feedback in the Windows replay client.

Worker 7 was trying to reach the deposit while worker 3 was returning
to its anchor and worker 9 was waiting behind it. Their next legs crossed
each other's occupied space. When ordinary corner routing fails, an
inbound miner can now route around the head and follower of a loaded
queue on its final approach to the same anchor. The first waypoint is
(1703, 2984), the same clearance reached by the successful manual Move.
The ordinary crew pays its last load at 8,878 on both starts. The old
rules left 30 salvage in cargo even after the field was empty at 16,000.

Independent review rejected a broader variant that stranded new crews.
On the accepted rules, two of 916 six-worker openings gained 320 salvage
by 9,600. The other 914 balances tied. Eleven openings still had unpaid
cargo or remaining stock at 16,000. All 180 five-worker balances at 9,000
and all 571,781 hashes across 18 historical games matched the prior build.

Anchor nameplates now move clear of visible units. The counterattack and
anchor-damage captures also frame the actors involved. Their previous
camera positions showed fog while the units were fighting elsewhere.

Separated Debug and Release UDP peers each received seven owner-local
commands. With the twenty-tick offset, every miner paid eight or nine
times in its team's closing quarter. Both paid the final load at 8,898.
All 12,020 hashes matched. The verifier caught an intentionally rejected
middle Gather that a later valid Gather could conceal in the end balance.
The 22 native and six packaged transport cases passed. The offline
attacker won at 4,462 and the AI at 3,227, and both games restarted.
In the two-client contested match, both peers confirmed player 0's win
at 7,164 with hash `ccfd861c066d7ee9` and returned to offline play.

The playable executable is
`artifacts/six-workers-windows-2026-12-07/Voidfront.exe`. The actual
six-worker return is visible in
`artifacts/six-client-2026-12-07/six-worker-return.mp4`. Near the
deposit, worker hulls still merge and its label can cross the replay
panel. The independent visual and simulation findings are in
`.voidfront-agent/review-six-workers-2026-12-07.md`.

The next movement target is a two-unit reduction of the 128-square
opposing stream. When both owners Move at 0, their walkers repeat a
26-tick cycle from 410. Delaying just the guest by one tick lets both
arrive. The roadmap also retains a distinct five-salvage return loop.
Both high-density streams still had zero exact arrivals at 4,000.
On the development host the final 1080p frame p99 was 33.176 ms at
200 units and 98.682 ms at 500. A back-to-back comparison also put
both packages over budget, with unequal window focus in the repeats.
Shipping, human play and reference-hardware performance remain open.

## 2026-12-06 20:56 America/Los_Angeles — five workers sharing home salvage

Started on clean dev at `7a65393`. In the retained Glass Reach opening,
two recruits join the starting three workers. Three miners stop around
tick 4,512 while the other two keep delivering. Trace that split, check
whether each worker resumes under the original order on both starts,
and exercise the opening through the lockstep and Windows replay paths.
Review nearby recruit timings and the visibility of a partially stalled group.

The headless metrics now record each worker's delivery count, most recent
payment tick and total salvage and flux delivered. Both standalone MSVC
configurations passed 12/12 tests. The counters reproduced the per-tick
cargo ledger for all four 9,000-tick baseline replays. Both readers also
attributed the final nine-salvage load at tick 41,390 and retained gross
flux totals when a player spent 50 on research. Evidence is in
`artifacts/five-lockstep-2026-12-06/diagnostic-examples`.

On the original approach, a loaded miner faced two inbound workers close
enough to block its corner route. When the corners fail, the local path
search now considers the footprints of adjacent waiting miners on the
same deposit. The mover keeps its home destination, the search uses the
existing eight-request budget, and each actual step checks live geometry.
The first detour starts at 4,614. Workers 1, 8 and 2 pay at 4,703, 4,826
and 4,853. All five still deliver during the final 1,000 ticks. The
ordinary and manual-control openings now bank 1,720 on both starts.
Standalone Debug and Release passed all 12 CTests. Independent review
found a different recruit timing where two empty inbound workers stall.

A new two-owner UDP fixture uses five miners per side. It checks individual
receipts through a late window, reconstructs the ticks before and after the
last deposit by every worker and reconciles both purchases against deposit
stock, cargo and the bank. The first repair and the prior build received
the same ten buffered commands. At tick 6,020 each team held 1,070 salvage
with the repair, up from 880. Every miner paid four or five times during
the last 1,000 ticks. Run `python tools/verify_mining_crew.py --out
artifacts/my-five-worker-game` with both Windows configurations built.

The independent timing sweep exposed a second obstruction. With the
second purchase and assignment at 1,841/2,277, two empty workers stopped
on different inbound routes. Each worker's next segment crossed the
other's footprint. A stationary miner in this situation now rechecks
its preferred service slot. At 4,385 worker 8 keeps its current position
and changes destination from (2144,1696) to the free slot at (1696,1696).
Workers 2 and 8 pay at 4,539 and 4,572. The bank reaches 1,770 at
9,000, up from 1,370 on the intermediate build.

In a replay, Tab now selects and follows the next waiting worker owned by
the viewpoint player. The selection panel identifies it by number and shows
its cargo, destination and last payment. On the frozen failure at 5,199,
the key cycled through workers 1, 2, 8 and back to 1 without advancing
the simulation. The HUD now draws its panels over world health bars.
On the same paused frame at tick 5,199, all 324 bright bar pixels
inside the controls disappeared and every pixel outside the panel matched.
The final rules and client reproduced both original openings and their
two manual controls, 9,000 ticks each. The screenshot comparison is in
`artifacts/five-client-2026-12-06/replay-controls-comparison.png`.

The final Windows package is `artifacts/five-workers-windows-2026-12-06/Voidfront.exe`.
The default distribution contains the same six files. In the final executable,
F1 selects all six miners in the next regression, Space pauses the recording
at 7,270, and Tab visits workers 3, 7, 8 and 9. Their cargo reads 10, 0, 10,
10. The film preserves those actual inputs and the paused camera changes in
`artifacts/five-client-2026-12-06/six-waiting-workers.mp4`. The comparison
with the SC2 mineral line still shows merged hulls under the anchor label,
repeated terrain panels and far less surface detail at RTS distance.

All four MSVC suites passed 12/12 tests. The final scripted offline
victory and defeat ended at 4,469 and 3,227 and both restarted. The
two rendered peers agreed at 7,207, hash `5270c80733c0a323`, and
returned to offline play. The 1080p development-host frame p99 was
20.479 ms at 200 units and 72.900 ms at 500, above the 16.67 ms target.
The two 4,000-tick opposing streams still had zero exact arrivals.

Next reproduce the four-worker jam after the sixth miner joins at 4,411.
The ordinary and manual-control openings also ran concurrently on opposite
sides of one lockstep game. After 9,620 confirmed ticks, the side that
moved worker 7 east by 42 fixed units and issued Gather again banked 1,850.
The ordinary side banked 1,530, with 289 still in the field. The roadmap
has both spawns, the failing 41-unit control and the exact starting poses.
The playable package, film, tests and frame data are indexed in
`.voidfront-agent/last-run.json`. Human play, physical-network testing,
reference-hardware performance, finished content and shipping remain open.

## 2026-12-05 21:02 America/Los_Angeles — two workers sharing home salvage

Baseline `80cb789` on clean dev. The December 4 recordings show that
two miners on one Gather order make no deliveries in 4,000 ticks on either
start. A Stop and Gather on the loaded worker lets both resume. Trace the
first routing decision that frees the pair, preserve clearance and work
limits, and check each worker's payments in separate lockstep processes
and in the Windows replay viewer. Compare neighboring placements and full
match histories before accepting changes to authoritative behavior.

The second miner previously treated the first as traffic even while it
stood extracting salvage. The new rule lets the incoming miner route
around its teammate when another stopped or holding unit constrains the
same passage. The first four-point detour now starts at tick 159, before
the first worker fills its hold. Both starts delivered 360 salvage in
4,000 ticks without another order. Each miner accounted for 180.

An initial version also let miners plan around a lone extracting worker.
That changed two wins and invalidated a later order to a worker that had
never been trained in the changed match. The narrower rule reproduced
all 571,781 original hashes across 18 guard recordings. In the staged
two-miner sweep, both workers paid twice by tick 1,420 at all 1,737
placements, up from 1,697. Four placements had one fewer load at cutoff.

Selecting the pair in a replay now shows how many selected workers have
waited short of a service destination for at least a second and the
longest such wait. On the original deadlock the readout first showed one
worker at tick 177 and both at 274. At 4,000 the longest wait was 192.2
seconds. The earlier group display only showed cargo and return orders.

The common F1 opening exposed a second problem. Train a fourth worker
at 480, select all workers and send them to home salvage at 710. The
order reset the three established miners' extraction timers, even though
their deposit stayed the same. Three workers eventually stopped. Selecting
only the recruit yielded 1,040 salvage by 6,000, compared with 350 for
the full selection. When a worker joins a deposit, the others already
assigned there now keep their service slots, return trips and extraction
progress. Reissuing Gather to a group already on that deposit still
restarts its approach. The two commands now give identical state hashes
in the original opening. Further timing tests exposed a separate problem
when multiple traveling miners choose the same slot.

A miner waiting on a fallback slot now returns to its preferred slot
when it clears, if another stationary miner shares its goal or a loaded
teammate is blocked leaving the deposit beside it. The 480/700 opening
previously banked 350 by tick 6,000. With normal F1 and right-click
inputs, it now banks 1,000 after the 50-salvage hire. The recruit made
23 deliveries, up from one. All four miners paid twice in every case
of an independent 552-case timing and selection sweep.

The remaining five-worker defect is recorded on both starts. After a
second recruit joins, three workers can stop while the other two keep the
bank rising. The original game banked 1,150 by tick 9,000. Redirecting
one loaded worker before reissuing Gather restored all five and raised
the bank to 1,670. The roadmap and dated independent review identify the
original commands, the first stalled units and the positive control.

The Windows build is `artifacts/mineral-line-windows-2026-12-05/Voidfront.exe`.
The side-by-side film is `artifacts/mineral-client-2026-12-05/preferred/paired-miners.mp4`.
All four MSVC build configurations passed 12/12 CTests. The final
offline victory and defeat both restarted. Two packaged clients confirmed
a contested victory at 7,206, reproduced across 22 complete native playbacks,
and returned to offline play. In separate development-host
1080p captures, frame p99 was 21.240 ms at 200 units and 72.538 ms at 500.
Neither opposing crowd reached an assigned destination. The returning miner
is still obscured by the anchor label in part of the film. Human play,
reference-hardware performance and shipping remain open.

## 2026-12-04 20:57 America/Los_Angeles — loaded worker returning to its anchor

Started from clean `dev` at `6f13dc4`. A miner with ten salvage stalls two
coordinate units short of a clear turn around a friendly worker. Both
recorded starts go unpaid through tick 1,200. A manual alignment pays
once and the next load stalls. Repair repeated deliveries under the
original Gather order, check nearby placements and existing routes, and
verify the result through native peers and the packaged replay viewer.

The two original native recordings reproduced the failure. The normal
corner maneuver adds clearance around a parked unit. Near the anchor,
the extra margin entered terrain even though the unit could safely travel
at exact clearance. The simulation now uses its bounded search for that
case. Independent sweeps found that all 924 home placements paid five
times by tick 1,500. The earlier 876 kept their first-payment tick. All
858 field trips, 2,420 ridge trips and 571,781 hashes from 18 complete
guard games matched the previous build.

In a paused replay, one selected worker now shows its visible service
destination. If the worker stays short of the same destination for a
second, the HUD shows elapsed simulation time. Pause freezes the count
and playback restart clears it. The original recording showed 45.2 seconds
of waiting at tick 1,200. The packaged controls reproduced the wait, the
manual alignment and payment, and a second wait. The pin disappeared
when the destination was unseen or remembered through fog.

Review found a second approach where selecting two workers and issuing
one Gather left the second worker at spawn. Its blocked terrain turn was
outside the activation radius even though the obstacle was immediately
beside it. The local planner now applies its own bounded lookahead.
Both miners made five deposits over 1,200 ticks on both starts. A live
two-player group Gather paid each side 100 salvage. Before the second
change the first worker's deposits hid its teammate's zero earnings.
The UDP verifier now attributes every bank increase to the individual
full-to-empty cargo transitions. Both current standalone configurations
passed 12/12 CTests. See TESTING.md for the wider placement sweeps.

The Windows package is `artifacts/anchor-windows-2026-12-04/Voidfront.exe`.
The comparison film is `artifacts/home-client-2026-12-04/anchor-return.mp4`.
Both offline outcomes passed their ordinary restart and native replay
checks. Both packaged 1v1 clients confirmed player 0's victory at 7,205
and returned to offline play. The viewer's wait and per-worker delivery
readouts remain legible at the near zoom. At the closest pass the worker
models visually merge, and the opening's default framing contains mostly
fog. Human control, reference-hardware performance and shipping remain open.

The 200- and 500-unit development-host runs measured frame p99 of
20.617 and 71.732 ms. Neither opposing stream reached an assigned
destination by tick 4,000. All scale budgets and crowd goals in SPEC.md
stand. TESTING.md links the raw timings and independent replay checks.

**Next run.** Reproduce the two-miner stall beside the home deposit using
the four December 4 mineral-deadlock recordings. One Stop at 400 followed
by Gather at 401 gets both miners working from the same positions. Follow
the first different detour at 401. The roadmap and TESTING.md include the
coordinates, measured payments, control inputs and native evidence.

## 2026-12-03 21:05 America/Los_Angeles — Glass Reach salvage approach

Started from clean `dev` at `6640775`. On both recorded starts a parked
enemy worker blocks the approach to salvage. An ordinary Gather produces
no income through tick 1,800. An intermediate Move followed by Gather
pays ten at 1,234. Reproduce the failure, repair the approach, and verify
collection and deposit in replay and the Windows client. Check how the
change affects ridge travel and earlier paid-guard games.

The first fix routes around a parked unit whose footprint overlaps the
obstacle at the next terrain turn. Both original miners reached the slot
at 491, took their first salvage at 501, filled at 591 and paid at 1,086.
With separate Debug and Release UDP peers the opening Move orders were
buffered until tick 4. Both games paid at 1,087 with matching archives.
Standalone MSVC Debug and Release passed all 12 CTests. In a nearby
placement sweep, payments increased from 700 to 832 of 858. The 26
remaining cases approach another slot along a direct final leg.

The second fix recognizes a blocked final segment when the slot and the
parked unit have touching clearance boxes and terrain covers a corner of
the parked footprint. All 858 field trips paid on the combined rules,
including the 26 previously missed. The original 700 successful trips
kept their delivery tick. Both Debug and Release passed all 12 standalone
CTests. Both mirrored direct approaches also paid in separate processes
at 1,105 with the buffered opening. The 18 guard games and the previous
formation and ridge sweeps matched the first checkpoint. Independently
measured results and remaining route-length errors are in TESTING.md.

The live-replay verifier now gives each peer only its owner's commands.
For both routes and both spawns each peer reconstructed the complete
three-command game from UDP and matched both native readers for 1,300
ticks. A single player's recording diverged at tick 5 in each control.
The transport report now distinguishes requested limits and executed
ticks. Eight successful cases ran for 120 ticks and seven bounded fault
cases for 100. Seven cases ended with the expected error. The peer
receipts are in `artifacts/miner-runtime-2026-12-03` and the full fault
suite is in `artifacts/miner-transport-2026-12-03`.

In replay, select one worker and press F to follow it from the deposit
to the anchor. The HUD shows travel, mining, final pickup and the last
delivery credited to that worker. On the full pickup the first export
showed both “Returning” and “mining”. The corrected export shows
“load collected”. The two actual Windows replay views matched Debug and
Release through all 1,800 ticks. The finite-deposit replay checked a
last, nine-unit load through payment at 41,390. An independent reviewer
inspected the corrected frames and film. At the closest pass the pale
hulls still overlap. `artifacts/delivery-windows-2026-12-03/Voidfront.exe`
is the tested export. The film is
`artifacts/miner-client-2026-12-03/miner-delivery-final.mp4`.

Packaged capture receipts now record the selected executable, resolution
and hashes of EXE, PCK and bridge, with the hashes checked again after the
process exits. This identifies the exact build for offline outcome tests.

The named export reached a scripted offline victory at 4,469 and an AI
victory at 3,227. Both restarted to tick 80. Two rendered clients on the
same PC confirmed a contested victory at 7,205, hash `7dadc23af13151cb`.
The development PC still missed the 16.67 ms frame budget at both sizes,
with p99 at 21.291 ms for 200 units and 71.034 ms for 500. Opposing
streams had zero exact arrivals after 4,000 ticks. Physical networking,
human play, production assets and reference hardware remain open.

Next, replay the four `2026-12-03-anchor-return` files. A miner carrying
ten stalls two coordinate units short of a legal turn beside its home
anchor. The unchanged Gather order never pays. A three-unit Move and
Gather pay at 375, then the second full load stalls at 574. The existing
local search can find both legal segments when called. The roadmap records
the coordinates, controls and 876/924 home-return baseline.

## 2026-12-02 20:57 America/Los_Angeles — parked walker at the ridge

Started from clean `dev` at `f10288d`. In both recorded starts a parked
ally covers the first bend of the traveler's static route. The traveler
last advances at tick 177. An explicit intermediate Move lets it reach
the original destination at 381. This run will reproduce the obstruction,
test a bounded detour under the ordinary Move order, and check clearance,
formation regressions and the route as seen in the Windows client.

At tick 178 the ordinary corner maneuver had no usable candidate. The
traveler now requests the existing local search when one parked footprint
intersects the approach to an intermediate terrain turn and the turn is
inside its corner padding. The search still shares the eight-grant tick
budget. Both recorded starts reach their original goals at 247. The ally
stays parked. Nearby four-fixed-unit gaps also pass.

The independent sweep went from 1,574 to 2,420 arrivals in 2,420 ordinary
Move trips. All 18 previous guard games kept their tick hashes. A wider
condition also changed a miner's approach to an enemy worker on Glass
Reach. That behavior is recorded separately for investigation.

In replay playback, the selected unit now has an outlined health bar
and an order readout. A paused single Move shows the goal ring. Queued
orders keep their numbered markers. At 720p and 1080p the readout and
outline distinguished the traveler from the parked walker when their
hulls overlapped. Both exported viewpoints matched the native Debug
and Release readers for all 1,800 ticks.

The Windows export is `artifacts/ridge-windows-2026-12-02/Voidfront.exe`.
Named snapshots now publish only when all six distribution files are
present and the bridge matches the Release build. The packaged offline
victory occurred at 4,456 in a recording ending at 4,512. The AI won at
3,227. Both restart checks passed. The match verifier now reports the
first outcome tick separately so the recorded tail is visible.

The two-client contested match reached victory at 7,217 and hash
`88e2c0fca0dadddd`. Both players returned offline. The audit matched
22 full playbacks and 120 prefixes. The live ridge re-enactments,
22 native and six packaged transport cases, and terminal disconnect
and rematch checks passed. Commands, limits and receipts are in
`TESTING.md`.

At 1080p the development PC's frame p99 was 20.781 ms at 200 walkers
and 69.096 ms at 500. Opposing streams still delivered zero units by
tick 4,000 at both sizes. Human play, reference hardware, production
presentation, balance and physical network acceptance remain open.

Next, fix the Glass Reach miner that stops at 474 and collects nothing
through 1,800. Moving via an intermediate point delivers ten salvage at
1,234 on both starts. A second set of recordings isolates a 26-tick
orbit between two walkers. See the December 2 roadmap entry and the
eight current-content VFRs.

## 2026-12-01 21:00 America/Los_Angeles — current-position orders

Started from clean `dev` at `660f8e6`. On the recorded Foundry approach,
a walker ordered to its own position stays under Move and dies at 313
with its opponent still at full health. The Stop control trades both
walkers at 313. This run will reproduce the difference, check ordinary
and queued order completion, and verify the resulting duel in Windows
replay playback and between separate lockstep peers.

Reached Move orders now finish before target acquisition. Consecutive
zero-distance legs yield to the first unfinished order in the same tick.
An Attack Move at its destination still engages an available enemy before
continuing its queue. Both duel controls trade first hits at 193 and die
at 313. Two Windows peers reproduced the old one-sided fight when the
orders were shifted four ticks to clear the network input buffer.
Both MSVC configurations passed all 12 CTests. The independent order
corpus checked 26,380 native tick hashes and 148 queue/position prefixes.
Two older tests set Move on an already reached point to keep a combatant
passive. They now measure a traveling Move and a real target departure.

The native recorder now saves Foundry with its map and content ID in VFR3.
The same legacy VFR1 duel played to opposite outcomes across the two
rulesets. Original VFR1 files remain readable when paired with their
original binary. Debug and Release played equivalent VFR1, VFR2 and VFR3
inputs identically, rejected 19 malformed files each and agreed across
2,000 ticks and ten repeats. A repeated right-click at a settled walker's
screen position now returns it to Stop. At both 720p and 1080p it began
the queued trip on the next tick, arriving at 64 instead of 65.

Two friendly trios whose destination rows are 768 fixed units apart
now finish at 252, 273 and 294 on both spawns. Previously the middle
walker in each trio circled through 1,200. A walker can request a new
approach to a narrow slot when the two friendly unqueued final routes,
including their current detours, stay more than 256 fixed units apart
on one axis. The rule retains moving traffic priority around bends and
checks every physical step for collisions. The live two-player fixture
sent 12 orders per side. All 12 walkers settled by 294, up from eight
by 420. Both sides confirmed every tick of the 420-tick recording.

All 1,440 six-walker permutation results were preserved. In 334 translated
two-trio tests, 324 groups finished, up from 134. The ten remaining
tests assigned overlapping destinations. All 7,200 walkers in the crossing
controls arrived with legal sweeps. MSVC Debug and Release passed all
12 tests in both build layouts on content `7ff4fd1ffafd33c9`.

The Windows client now draws a walker's last shot when it fires and dies
on the same tick. Each beam starts at the animated tool tip and ends on
the visible target at the frame's interpolation fraction. The previous
client missed both fatal shots. Four impacts on a moving target fell
0.121 world units behind it. All 110 measured impacts on the revised
client ended within 0.00000025 world units of the displayed target.
The final Windows executable replayed the 800-tick duel in agreement
with both native readers. See the original and revised footage in
`artifacts/arrival-client-2026-12-01/current-position-final.mp4`.

Final export `artifacts/arrival-final-windows-2026-12-01/Voidfront.exe`
completed scripted offline victory at 4,512, defeat at 3,227, and both
restarts. Two rendered players reached the first contested victory at
7,218 with hash `80b9878b0e55195a` and returned to offline play. The
recordings passed 22 full replays and 123 shorter comparisons. The serial
development PC 1080p frame p99 was 20.143 ms at 200 and 67.664 ms at 500,
both over budget. The opposing-stream tests still had zero exact arrivals
at either size by 4,000. The duel audio track was silent. The two dark
offline attack captures do not establish attack visibility.

Next run starts with the December 1 corner-post recordings. A parked
walker covers a terrain waypoint, stopping another at tick 177. A player
waypoint and a queued Move reach the original goal at 381. Both spawns,
the no-post and departure controls, and all four native readers agree.
See the dated TESTING entry and `.voidfront-agent/roadmap.md` for the cases.

## 2026-11-30 21:05 America/Los_Angeles — narrow formation slots

Resumed `dev` at `76e6443` after the November 29 task ended at its usage
limit. Its two-walker routing change was already on the remote. The checkout
held four additional three-walker recordings and a paused-animation fix.
On both spawns two walkers settle 258 fixed units apart. The third circles
through tick 2,000. A manually ordered waypoint brings it into the same slot
at tick 391. This run will test a bounded routing change against ordinary
formations, finish the recorded-animation check, and exercise the movement
orders through the stock Windows UDP peer executables.

The stationary-neighbor search previously stopped at a center spacing of
256. Its padded corner route missed a reachable gap two fixed units wider.
When the assigned goal is inside such a gap, the simulation now includes
both holders in its bounded visibility search. The unassisted walkers
settled at ticks 212, 233 and 254 on each spawn and stayed there through
2,000. Frozen baseline and revised UDP sessions independently confirmed
512 ticks with six local orders per player. The baseline left two units
circling. All six reached their original slots on the revised build.
Content `8f67fc3a9eabbdfa` passed the full MSVC Debug and Release builds,
12 CTests per configuration and the 2,000-tick cross-build replay checks.

Paused replay stepping now starts a newly triggered animation on its first
pose. The earlier ordering had already advanced the new clip by 50 ms.
Godot showed idle at 0 ms on the Hold tick and at 50 ms one tick later.
All 620 combat snapshots matched native playback, including eight deaths.
The control and corrected rendered frames are in
`artifacts/trio-client-2026-11-30/stance-steps.png`.

Two groups approaching in parallel exposed a second failure. Each middle
walker repeatedly vetoed the other's route from 1,344 fixed units away
because its grid bucket touched the five-tile search window. With the
window checked against the moving centers, both groups finished by tick
294. In 200- and 500-unit rosters, all 198 and 498 ordered walkers reached
their slots by tick 135 in separate three-walker groups. The original rules
got 132 and 332 home by 750. Final content `6549a351be70d0ec` passed the
Debug and Release CTests. Across twenty independently checked recordings,
both native readers agreed on every one of 24,034 tick hashes and on
592 full or prefix endpoints.

The native UDP peer can take each player's local orders from a recording.
Two stock Windows processes confirmed the six-walker and twelve-walker
scenarios through 512 ticks. Each guest read only its own side of the
recording. The full traces and both resulting archives matched independent
native playback. Under recording pressure, the former writer could save
part of a turn and leave a valid-looking replay with the wrong final state.
The writer now keeps the last whole turn at both VFR limits. Independent
two-process trials matched the exact 99,999-command prefix at tick 3,127
and the 67,106,592-byte prefix at tick 2,038.

A second hit during a walker's ongoing hit animation now restarts that
clip. An undamaged tick continues the existing clip. A shot on a damage
tick retains attack priority. The frozen Windows package passed the new
620-tick step test, including 21 repeated hits that previously kept the
old pose. A separate combat recording reproduced the correction on 23 hits.

The full contested fixture exposed an older placement failure. It tested
a site on a tile boundary, then clicked one fixed unit into the neighboring
tile. The host's authoritative Build at tick 3,290 returned InvalidPlacement.
The fixture now aims at the center of the cell it validates. In a funded
801-tick two-client trial both players built their Foundries and paid
100 salvage using ordinary B and mouse inputs. Both native readers
reproduced the positions. In the full rerun of the failed scenario,
the host created its Foundry at 3,293. Both sides built, researched,
produced units and fought to the host's victory at 7,224. Both then
returned to offline play. All 22 full native playbacks reproduced the
match hash `01da1dff867b2371`. The replay audit also matched 159
prefixes and checked the visible worker cargo in 32 captures.

The Windows executable and play instructions are in
`artifacts/trio-verified-windows-2026-11-30`. The nine-second
before/after film is `artifacts/trio-runtime-2026-11-30/narrow-formation.mp4`.
At normal zoom, the three walkers' hulls still overlap. The separate
opposing-stream trials had zero arrivals at both 200 and 500 units by
tick 4,000. Next, use the two current-position recordings in
`.voidfront-agent/replays` to fix the walker that cannot return fire after
a Move order to its own position. Then revisit the two neighboring groups
that stall at a spacing of 768 fixed units.

In the final packaged 1080p capture on the RTX 2070 SUPER development
PC, frame times reached 32.230 ms p99 at 200 units and 141.202 ms p99 at
500 units. All 300 measured frames at each size exceeded 16.67 ms.
The standalone simulation stayed below 4 ms p99 in its separate test of
opposing streams. In a 240-tick native loopback trial at 80 ms RTT,
20 ms jitter and 1% simulated packet loss, time from local command
creation to execution was 101.116 and 101.700 ms p95 on the two peers.
Frame time, dense crossing, human controls and physical-network play
remain open.

## 2026-11-29 21:03 America/Los_Angeles — two-walker detour cycle

Clean `dev` at `9341127` includes rally orders and the camera clearance changes.
The prior recordings use the previous content ID. Regenerate the same pair of
Move orders on the current rules, reproduce the repeating detour on each spawn,
and compare with the recorded one-tick Hold control. Check any remedy against
individual arrivals and late movement in the formation matrix, then exercise
the commands in the Windows replay viewer.

Pausing the baseline viewer at tick 1 left the displayed walker 31.62
fixed units from its recorded position. Pausing now snaps to the current
snapshot. N advances one 50 ms tick and leaves the view paused. Selecting one
walker shows its outstanding Move or Attack Move destination. In the project
client, manual stepping matched both native readers through a 1,200-tick
economy opening and a 480-tick combat replay. The two-walker baseline now
also reproduces through independent Debug and Release UDP processes. Both
players gave four Move orders each. All four walkers repeated a 26-tick
cycle and none arrived by tick 650.

At an isolated encounter, a walker now gives its neighbor one tick to try
a replacement detour before replacing its own. The check uses the existing
retry count and first detour leg. A third nearby body keeps the ordinary
crowd rules in control. Both walkers reached their original slots at ticks
276 and 282 on both spawns. In a live two-player lockstep match the four
walkers arrived at 276, 282, 276 and 282. Both peers confirmed tick 650.
Protocol 14 now has simulation content ID `7f55682c960edaa4`.

All 11,466 varied two-walker orders finished by tick 900 (previously 10,920).
At tick 760, 1,402 of 1,440 six-walker formations finished, up from 1,390.
Extending the comparison to 4,000 raised the total from 1,394 to 1,406.
Every previously arrived unit in those comparisons retained its slot.
The 200- and 500-unit opposing-stream crossings retained zero arrivals.

## 2026-11-29 — camera clearance at map edges

Middle-button dragging, minimap navigation and arrow-key panning can bring
the raised north border below the status panel and the south border above
the command card and minimap. The camera keeps the HUD clearance in screen
pixels as the player zooms. A small side margin exposes the west and east
borders as well.

## 2026-11-29 — production rally points

Command Anchors and Foundries accept a shared ground or minimap rally
order. Shift-click or box-select producers to set their destinations
together. Selected producers display their flags on the field and their
destinations on the minimap. Each recruit moves toward its producer's
current rally when it spawns. The Windows build is
`artifacts/rally-windows-2026-11-29/Voidfront.exe`. Protocol 14 uses
content `8650854be8672450`. Use the November 28 build for its recordings.

## 2026-11-28 America/Los_Angeles — recovering a stalled formation

This run began on clean local `dev` at `06f8d3d`, with two earlier
handoff commits awaiting publication approval. On both spawns, the
recorded six-walker orders originally left three walkers short at tick
780. The two-tick Hold controls finished at 408 and 418.

The initial pair maneuver recovered both recorded knots but dropped
permutation 314520 from six arrivals to four. Keeping the ordinary
move settings while another nearby walker was passing restored those
two arrivals. Longer runs then caught eight newly repeating formations.
Two units could move the same distance in the same direction and keep
blocking one another. Requiring the maneuver to change their relative
positions lets all eight finish by tick 2,642. The final simulation
lets two friendly walkers on Move step clear of one another after
20 ticks without movement. The first changed
step is at 277. All six reach their assigned slots by 318 on both
spawns. The independent sweep retained each previously arrived walker
and raised complete formations from 1,221 to 1,390 of 1,440 at tick
760. At tick 4,000 the count is 1,394.

The playback entry point reads the original two-player command stream
through the shared native reader. The client HUD shows the viewpoint,
tick, duration and playback state. Inspecting a unit leaves its orders
unchanged. A 64-tick player-two Foundry recording matched the native
hashes on initial playback and after a restart, with camera, selection,
pause and resume exercised through Godot input events.

`3174e90` contains the solver and native regressions. `4568cda`
adds playback to the Windows client. Press P at skirmish setup, choose
a viewpoint and a VFR, then use Space to pause and Esc to return.
The Windows package is `artifacts/yield-windows-2026-11-28`, including
a one-minute Glass Reach opening. The final build played both 780-tick
formation recordings and all 1,200 ticks of the bundled example in
agreement with the Debug and Release native readers. The offline player
won at 4,512 and the economic AI won at 3,227. Both games restarted.
Two Windows clients also finished a contested match at 7,227. A second
pair completed two full economic matches at 7,141 and 7,089 using the
same connection through the lobby rematch. All final hashes matched
the native readers. At 1080p on the development PC, p99 frame times
reached 21.481 ms at 200 units and 69.229 ms at 500. See the November
28 entry in TESTING for measurements, rejected candidates and artifacts.

The next isolated failure is a two-walker slot swap with a 26-tick
cycle on both spawns. A one-tick Hold followed by the original Move
gets both walkers home at 400. The four `2026-11-28-pair-*` recordings
and detailed roadmap entry preserve this case. The 200/500-unit
crossings still have zero exact arrivals through 4,000. Reference
hardware, human play, physical-network soak and production content
remain open.

The remote `dev` was checked at `232945a`. Publication of the local
commits, including the verification ledgers and replay fixtures, awaits
explicit approval after the previous automatic review rejected the push.

## 2026-11-27 America/Los_Angeles — servicing blocked movement requests

Clean `dev` started at `9243fce`. In the recorded 500-unit match,
walker 258 takes 3,820 ticks to complete a Move that a queued alignment
finishes in six. Reproduce both routes, schedule bounded searches for
the units that request them, and measure service under contention.
Check the stationary-worker and formation controls, crowded crossings
and packaged gameplay. Also inspect the overlapping health bars on the
two workers holding near the flux field.

The first scheduling change finished the original recorded trip in seven
ticks. Independent testing caught four newly stalled six-walker
formations. All four first diverged near another moving unit. The
integration gate is to keep every previously completed formation as
well as the measured improvement for the lone walker.

A second reproduction uses the local player's mouse and Hold hotkey in
the 500-unit Godot scene. The baseline Move at 1,031 reached its slot at
4,882. The bridge returned an empty recording on this map, so the
baseline needed reconstruction from the input events and tick hashes.
This run also extends offline replay recording to Scale128 and compares
its actual bytes with the independently reconstructed inputs.

The integrated movement change grants up to eight searches per tick to
blocked movers. Oldest blocked step goes first, with unit ID breaking
ties. A short wait near passing units preserved every previous six-unit
formation completion. The original Move finishes at 1,007 and the local
player's at 1,038, seven ticks after each command. Both controls keep
their holders in place. Across 250 start phases, all 25,000 tested
mixed-traffic trips reached their exact slots. Maximum observed wait
from the first qualifying opportunity to search was 14 ticks.
The 200- and 500-unit opposing crossings still have zero exact arrivals
at tick 4,000. Both native configurations passed the corrected rank
tests and the rest of the 12-entry CTest suite.

The Windows client now keeps the bars of resting workers in place as a
moving worker passes. At contact all three fills are visible. The
packaged passage still ends at tick 932. Its 386-frame movie and four
phase images are in `artifacts/request-runtime-2026-11-27`.

Scale128 now records actual human and AI frames through the bridge. A
failed network start preserves the offline game and its recording, and
a pending over-limit order leaves the last applied prefix available
until the next tick. The final bridge passed both the 100,000-command
and exact 64 MiB boundaries. Its army capture now projects clicks
through the window transform. The shipped game accepted both Moves at
(27776,16512) for 500 units at 720p and 200 units at 1080p. Each
recording matched all 220 ticks in eleven native replays and rejected
twelve evidence mutations.

Frozen build `artifacts/request-windows-2026-11-27/Voidfront.exe`
finished the offline player victory at 4,512 and the ordinary-clock AI
victory at 3,227. Both restarted. Two rendered clients confirmed a
contested victory at 7,183, then both returned to offline play.
Compatibility, terminal disconnect and rematch checks passed.
Development-host 1080p p99 frame intervals were 20.656 ms for 200
units and 75.694 ms for 500 in the first captures. Both exceed 16.67 ms.
A same-session 500-unit comparison measured 67.106 ms for the prior
package and 69.231 ms for a second run of the current package.

Next, reproduce the three-walker knot at tick 380 using the dated
plain and two-tick Hold recordings. Only waiting is collision-free
among the 441 combinations of the current forward candidates and
waiting. Temporarily holding one walker lets all six complete on both
spawns. Test an automatic yield that preserves the player's original
destinations and the stationary posts. See the November 27 roadmap
and verification ledger. Dense crowds, reference-hardware performance,
human play, physical-network testing and production content remain open.

GitHub `dev` was verified at `232945a`, including both source
checkpoints. Local `804a0ee` contains the verification ledger and six
small binary replay fixtures. Automatic approval review rejected the
push of those files because permission for that disclosure to the
configured GitHub repository had not been established. They remain
committed locally pending explicit publication approval.

## 2026-11-26 America/Los_Angeles — worker movement between held units

Clean `dev` started at `82fa9e9`. On Glass Reach an ordinary Move
between two friendly workers holding by the central flux deposit stops
at tick 662. The recorded bypass reaches the same goal. Reproduce the
blocked step, recover automatically while preserving Hold and swept
clearance, and compare the 1,214 placements and existing controls. At
the anchor, inspect and address the selected miner disappearing behind
the building on return. Verify the changes in native builds and the
Windows client.

The old Move reached (7359,5868) at tick 662. All seven forward steps
hit the same held worker, and the one-blocker detour could not see the
distant goal past the flux terrain. If that detour fails, the simulation
now searches a short prefix of the terrain route with nearby stationary
footprints included. The existing collision checks still govern every step.
On either spawn the middle worker arrives at 932 with the original Move.
All 1,214 two-holder placements arrive, up from 1,036. The 2,888 solo
and 1,152 one-neighbor trips retain their results. Reversing the six
assigned slots now finishes at 339/341. Both MSVC builds passed all 12
CTest entries, and the expanded 18-fixture crowd ledger passed ten times
per build. Fourteen paid mining openings and four longer matches were
regenerated. Four larger garrisons changed timing, with all 14 winners
preserved. See the November 26 verification entry for the full evidence.

The editable command anchor now leaves the rear service position visible.
At the actual ten-salvage payment, the worker retained 232 of 241 visible
pixels in the independent rendering comparison, up from roughly one.
Nearby deposit labels move clear of the selected worker and the HUD.
The frozen client repeated the seven-command route to tick 932 and paid
ten at 1,563 in the separate one-Gather trip. Debug and Release reproduced
every client tick. The held-route verifier also checks the friendly health
bars against their projected positions in each 720p frame. The four true
phases passed and all twelve exchanged frame pairs failed independent review.

Independent review found a second two-post defect on open ground. A
walker kept circling because the final leg of its chosen detour crossed
the same stationary post. The old route repeated every 62 ticks. When the
nearby units are stationary, the simulation now replaces that detour if it
finds a clear route. The single Move at 167 completes at 174 on both sides.
Two broader experiments sacrificed formations that had previously finished
and were dropped. The integrated change preserved every arrival count in
the 1,440 formations and improved completion time in 38.

The large-roster control exposed a scheduling delay. With 499 units
stationary and one walker moving, its first 123 requests miss the rotating
search window. The ordinary Move takes 3,820 ticks, while a manually
queued alignment takes six. Both recordings are checked in, and the
November 26 roadmap gives the precise next experiment.

The final Windows build played through an offline win and an offline loss.
Two packaged clients agreed on victory at tick 7,228 and both returned to
offline play. The 200- and 500-unit opposing crossings still had zero
arrivals after 4,000 ticks. On the development PC, 1080p frame intervals
at the 99th percentile were 21.54 and 67.43 ms against the 16.67 ms target.
The runnable build is in `artifacts/voidfront-windows-2026-11-26`. The
passage and delivery films are in `artifacts/orbit-runtime-2026-11-26`.

## 2026-11-25 America/Los_Angeles — worker route past the central flux deposit

Clean `dev` began at `3606799`. A single worker with a Gather order stops
at the central flux obstacle on either side of Glass Reach. Reproduce the
first failed step, restore progress without reissuing the command, and
verify clearance, salvage delivery and replay in the isolated route and
the ordinary departed-guard match. Check route quality and existing crowd
fixtures separately, then exercise the Windows export and two peers.

The stock worker could take a legal rounded step that put the remainder
of its cached leg behind an obstacle. All seven subsequent step candidates
eventually hit terrain, and the unit had no moving blocker to trigger
recovery. At the northwest flux corner it stayed at (7710,6079). The
simulation now invalidates that leg after a failed terrain-only step.
On the next tick it plans from its current position to the same goal.
Source checkpoint `7a50362` reached GitHub.

In an untouched six-worker game on either spawn, one scout Move, one
ReturnCargo and one Gather now produce ten salvage at 2,014 and another
ten at 3,100. Both old builds earned zero. In the full paid-guard
departure match, the original survivor now delivers 1,070 ticks after
Gather, down from 13,134. The recruit takes 633 ticks in both versions.
The mining player wins at 84,412 from either spawn. In the first 8,000 ticks after that Gather the
team brings home 180 salvage, up from 90. The 14 shorter paid openings
retain their command streams, state traces and outcomes.

Independent review found 406 stalls in 2,888 reachable single-worker
trips. Every trip now arrives with clear sweeps. Adding one stationary
or moving worker also passed all 1,152 cases. Two workers holding near
the flux corner still stop some trips. The dated roadmap and the small
versioned recordings preserve the ordinary-command failure and bypass.

Source checkpoint `c238c66` adds editable Blender deposits and a selected
worker's observed destination to the command card. The low brass flywheel
and cyan plates fit the same terrain footprint. Smaller cargo and a
nearby label that moves clear of the worker raised measured visibility
at the mining position from 27 to 201 equivalent pixels. The northwest
HUD initially covered the adjusted home label. Independent renders of
three affected mining positions confirmed the correction. The anchor
still obscures the worker at its rear payment position.

The frozen Windows export is `artifacts/tangent-windows-2026-11-25`.
The normal game scene accepts the scout, empty recall and single context
Gather through its controls. The selected worker clears the flux corner
at 729, fills its load by 1,068 and banks ten at 1,563. The movie and
the six event stills are in `artifacts/tangent-runtime-2026-11-25`.
Each event records its screenshot digest. Eleven native prefixes per
build tie the UI observations to that worker's route. Fourteen damaged copies
were rejected in independent verification. A separate normal-clock
offline defeat reaches tick 3,227. A scripted offline win reaches 4,512.
Two separate exported clients completed the contested game at 7,227.
They agreed on the player-0 win, archived it and returned to offline
play. Twenty-two full native replays reproduced the match.

Three pairs of separate native peers played the same seed-9 match
through clean, 80 ms and 160 ms loopback relays. All six peers confirmed
all 22,893 states. Both anchors went from eight HP to zero on the last
tick, yielding a draw after 19.08–19.33 minutes of play. The requested
36,000 ticks were a cap. The original network verifier incorrectly
flagged the earlier draw. The native replay audit checks both sides of
the drawing tick and all 180 commands in the retained sessions.
The verifier now accepts early economy outcomes only when every applied
tick was confirmed and replay first reaches the same result at that
endpoint. An unfinished short session, an unconfirmed tail and a replay
padded after the draw all failed the corrected checks. Verifier checkpoint
`2426aab` passed the original 22-case protocol suite.

At 200 and 500 units, native swept movement stayed clear but zero units
reached their destinations in the opposing-crowd benchmark. The next
movement change starts with the reachable, two-held-worker failure at
tick 662 before tackling dense formations. Human input latency, a
30-minute complete network match and reference-hardware performance
remain open.

On the development machine, the final Windows build's 1080p p99 frame
intervals were 20.740 ms with 200 units and 69.799 ms with 500. Both
miss the 16.67 ms target. The measured windows show opening formations.
The full timing rows, screenshots and hardware context are in TESTING.md.

## 2026-11-24 America/Los_Angeles — withdrawal from an exposed mining position

Start from clean `dev` at `6bf8c72`. The middle worker on either side of
Glass Reach dies at its open mining position beside the offset defender.
Reproduce the loss and the supervised withdrawal, then verify autonomous
withdrawal, safe waiting and renewed income after observed clearance.
Check workers with safe positions, ordinary paid openings and native replay.

Independent runs reproduced both deaths. A supervised ReturnCargo at first
sight (384) brought the miner home at full health at 788. After a hidden
guard departure and a supervised restart, both sides delivered ten at 2,370.
The baseline Godot bridge also lost player 1's middle worker at 1,031.

The worker card had disabled Return cargo whenever the hold was empty.
A 720p project run reproduced the disabled button and the failed click.
The card now offers Return to anchor for empty and loaded workers. On the
first corrected run a click at 5 sent worker 1 home, it reached the
service position at 43 and stopped at 44. The bank stayed at zero.
The other five units held their original state. Native replay prefixes
confirmed the movement and arrival. Independent review caught an audit
which accepted a forged stop tick. The revised verifier rejects that
case and three mutations of moving-worker health or bystander state.

The first AI change saved the lone miner but interrupted workers that
were already earning income. In a funded group opening four workers died,
including a recruit, and only 40 salvage came home. The previous build
lost one and delivered 80. The independent critic traced a premature
Gather order to teammates having sight of the field before the returning
scout could inspect its own mining position. That case and the decision
to spend the last 50 salvage now have separate controlled trials.

The user approved publication of the accumulated source and evidence.
The previous 17 commits reached GitHub `dev` at `6bf8c72`.

The final policy remembers the worker's exposed position and its observed
defenders. An empty worker withdraws while other workers with safer
positions keep mining. The team can reopen the trip after seeing the
defender leave, seeing a safe alternative slot, or scouting again after
the last observation expires. When a hire could pay for itself the
worker can inspect the reserve from outside the defender's reach.

Both spawns now recover in an ordinary-command match with a purchased
Strider still guarding the field. The survivor comes home with full HP.
The recruit banks ten at 93,100. Total alternate deliveries reach 240
and the mining player wins at 116,438. Previously, both miners died
and the side had earned ten by the 120,000-tick cap. The two hidden
departure games also won. Debug and Release reproduced 449,092 state
hashes across the four games. The 14 shorter opening controls and both
12/12 native test suites passed. Two of the long recordings are now
versioned in `.voidfront-agent/replays` for use with this revision.

In the three-worker opening that failed during review, giving the team a
group Gather with an empty bank now delivers 100 through 6,500 ticks
with all three at full health, up from 30 and three deaths before this
run. Some other guard positions still lose workers or income. The
controlled matrix, timings and isolated Godot bridge traces are in the
November 24 TESTING entry. Source checkpoints are `b89eb64` for the
simulation and `92bd341` for the worker card and recall audit.

The next movement fix has a one-worker reproduction. In the long
departure match the original survivor gets a valid Gather, then spends
10,646 ticks stuck at the edge of a flux obstacle. A single repeat of
the same order restores movement and payment. The short fixture
reaches the same stall at 703 without other moving units. Route
geometry first fails at 634. The dated roadmap records the coordinates
and the controls for both spawns.

The frozen Windows build is `artifacts/unsafe-package-2026-11-24/Voidfront.exe`.
The empty worker reached home at 44 and stopped at 45 after a packaged
card click at 6. A scripted player victory at 4,512 and ordinary-clock
AI victory at 3,228 both restarted. Two packaged clients completed a
contested match at 7,180 with hash `ab3c9c9c400bcbda` and returned
offline. Short rematch and disconnect checks also passed. At 80 ms
simulated RTT the native clients measured 102.25/101.61 ms generated
command p95. Human play, physical networks, representative hardware,
crowd movement and production art remain open.

The contested replay audit matched 22 native runs, 148 prefixes and ten
offline returns. It checked 82 phases, 32 cargo views and rejected 39
deliberate corruptions. Reproduction commands, the frozen package
fingerprints and independent critic findings are in TESTING.md.

## 2026-11-23 America/Los_Angeles — mining around an offset defender

Starting from clean `dev` at `e2be10e`, reproduce the worker loss at the
alternate deposit with the mobile defender at offset (-1,-6). Check both
spawn orientations, repeated trips and a partially depleted field. Compare
the other guard positions and the ordinary paid-defender openings, then
verify the changed command streams against both native builds and Godot.

Against the offset AttackMove guard, both paid scouts now brought ten
salvage home at 14,603 and kept full health. Previously each ended the
match at 12 HP with its load still on board. The AI considers the worker's
mining or drop-off position, the defender's observed acquisition radius
and routes around known obstacles. An unseen preferred slot that appears
unsafe now prompts a look from a safe side. Independent review caught
the lost first payment that led to that correction and an eight-tick
discrepancy between mirrored routes. The paid centerline control still
delivered, 23 ticks later than the previous revision.

Fourteen paid openings generated and replayed identically in MSVC Debug
and Release through 208,712 tick positions. Sixty-four native prefixes
verified the miner's extraction at the remote patch, its service position
at the home anchor and the corresponding bank change. All six fixed
garrisons retained their previous endpoint hashes. Both configurations
passed 12/12 native tests. The independent tests and controlled Godot
bridge comparison are indexed in the dated TESTING entry.

The worker command card now shows individual HP and names the carried
resource. A group selection sums salvage and flux separately and reports
its lowest worker HP if someone is hurt. At the same previous replay
tick the selected scout showed 12/100 HP and one salvage. F1 showed a
three-worker group carrying one salvage and seven flux. The packaged
production fixture also checked the fresh worker card through ordinary
mouse selection, completed production and restarted. Its 1,992 ticks
matched eleven native replays. The minimap still overlapped part of the
scout's selection ring at the south-east deposit.

Source checkpoints are `fb1d1e1` (simulation, match tests and opening
runner) and `f0e4405` (worker card and packaged input fixture).
The build is `artifacts/offset-package-2026-11-23/Voidfront.exe`.
Packaged player and AI victories both restarted. The 32/64-tick paired
rounds confirmed their archives despite a final lobby disconnect.
Six native delay profiles passed. At 80 ms simulated RTT, generated-command
p95 was 109.55/108.64 ms on loopback. Reference hardware, physical-network
soak, human play, crowded movement and production content remain open.

Two packaged clients also completed a contested match at 7,181 with hash
`9bc41ccdeb5367c7` and returned to offline play. The independent native
audit covered 22 full replays, 153 prefixes, 82 gameplay phases, all 32
cargo views and 39 rejected corruptions. Ten offline-return runs matched.
Live GitHub `dev` was `8dffef2`. Publishing the accumulated local source
and evidence still awaits the explicit approval requested after the
earlier automatic review rejection.

Next, protect the middle worker when its actual unoccupied service
position is inside the Strider's acquisition radius. A supervised
retreat kept it at full HP and a later trip after clearance delivered ten.
The current AI still loses it. The independent 18-position pursuit sweep
found six lethal posts per spawn. The dated roadmap specifies the controls.

## 2026-11-22 America/Los_Angeles — moving interceptors and worker cargo

Started from clean `dev` at `d60b32a`. Reproduce the mirrored worker
interceptions on Glass Reach, identify what the mining player can observe
in time to retreat, and preserve the stationary guard and delivery controls.
Also reproduce the bright cargo remaining on dead workers in explored fog
and check the correction at RTS camera distance.

Source `c8a9b1f` routes the miner around a visible armed defender on
the way to the deposit and back to the anchor. In both full Glass Reach
openings the moving Strider previously killed the scout at 14,058 and
its team banked no alternate salvage. Now all three workers stay at full
health and the scout banks ten at 14,602. The same-position Hold control
still delivers, three simulated seconds later than before. The six fixed
garrisons retained their prior outcomes and state hashes. Ten complete
command streams reproduced across MSVC Debug and Release through 149,278
tick positions.

Review found a worker dying on its second trip, losses on partial final
loads and a waypoint loop in one full Hold opening. The corrected AI
banked 40 and retained full HP over 5,000 ticks in the controlled pursuit,
and delivered all remaining ore in 22 finite-reserve cases. The offline
bridge now lets the AI observe each simulation tick. In isolated Godot
tests using the same final simulation, the old caller lost the worker
after one payment and the new caller banked three full loads.

The frozen Windows build is `artifacts/interceptor-package-2026-11-22/Voidfront.exe`.
Its scripted player victory and ordinary-clock AI victory both restarted
and replayed across both configurations. The paired loopback games confirmed
and archived both capped rounds, including a lobby disconnect at the final
tick. The dated TESTING entry identifies all captures and independent reviews.

Presentation checkpoint `ac6a696` hides cargo on dead or empty workers
from the first frame after spawn or restart. Both clients now record
which workers display cargo. In the new 7,227-tick contested match,
the guest's dead workers retained ten and four flux in the simulation,
and neither displayed a cargo cube. Replay samples now identify the
recorded player and tick.

Next, investigate the guard one tile west of the tested approach in
the miner's orientation. The worker dies at 935 with zero income, but
an independently executed route banked ten at 1,115 with full HP from
both spawns. Eight of 18 AttackMove positions remain lethal. Human
matches, competitive balance, physical networks, crowded movement,
reference performance and production art remain open.

Live GitHub `dev` was `8dffef2`. The pending local commits include the
source and evidence covered by an earlier automatic approval rejection.
Explicit authorization to publish the accumulated commits is still pending.

## 2026-11-21 21:05 America/Los_Angeles — defended alternate salvage

Started from clean `dev` at `3173021`. This run will follow the economic
AI after its workers mine out their home deposit, measure trips to a
guarded alternate on both sides of Glass Reach, and use the observed
losses, spending and deliveries to choose and verify a response.

Source `b645fff` uses the last observed guard cell after the AI sees its
home salvage run out. Scouts and miners recall when visible enemy weapon
reach covers the alternate field's approach. The AI holds off replacement
purchases, resumes after visible clearance, and rechecks a dark contact
after 30 simulated seconds. Empty returning workers can turn around
immediately. Loaded workers bank their cargo first. The HUD identifies
workers returning to the anchor and shows final reserves on the result screen.

All six ordinary openings (one, four or eight purchased Hold guards and
both spawn orientations) preserved all three workers with zero replacement
spending. The previous AI lost one or two workers and spent 50 or 100.
Neither revision delivered alternate salvage before military victory in
these matches. In the smaller withdrawal fixture the scout returned ten
after the defender left through fog. Independent review caught a 446-tick
empty return and a far-side Strider that incorrectly denied a safe delivery.
Both have regression coverage.

Both MSVC builds passed 12/12 tests and reproduced all six recorded
openings across 90,018 tick positions. The frozen Windows export is
`artifacts/defended-package-2026-11-21/Voidfront.exe`. Its offline victory
and defeat both restarted and matched eleven native playbacks each.
Two actual clients also confirmed and archived a capped rematch through
loss of the lobby connection. In a separate full 1v1 both clients reached
player 0's victory at 7,228 and returned to offline play. Their recordings
matched 22 full native replays and 120 prefixes. See the dated TESTING entry for the movie,
guarded project renders, field measurements and independent reviews.

Next, reproduce the moving Strider interception six tiles along the
approach. The scout sees it at 394 and takes damage at 417, before recall
at 460. Preserve both the harmless Hold control and partial cargo return
while testing earlier recognition of a pursuit. Human play, network soak,
reference battle performance and finished factions remain open.

The live GitHub `dev` tip was `8dffef2`. Local checkpoints are awaiting
explicit approval to publish the accumulated source and evidence after
an earlier automatic approval review rejected that push.

## 2026-11-20 21:01 America/Los_Angeles — map-edge camera and input

Started from clean `dev` at `bf4b28c`. The previous mining capture showed
ground outside Glass Reach and a health bar across the opposing deposit's
reserve count. This run will measure the camera footprint, fix edge
framing and label visibility, and exercise ordinary selection and orders
at the four map edges in the Windows export.

Source `c3dc4be` bounds the projected floor at every zoom and preserves the
requested Home or minimap focus. Independent input testing caught an
intermediate regression that blocked both southern corners. Holding Space
now lets the player select and order units underneath the HUD, then restores
the command card on release. Worker bars clear the reserve count, and a
visible anchor's HP text stays readable where its label crosses fog.

At 720p, 1080p and in a letterboxed 4:3 window the exported game passed
23 camera samples and 14 canonical commands per run. A worker reached four
open edges, both previously blocked corners and the opposing salvage field.
Debug and Release replayed all three recordings, with twelve native arrival
checks per recording. The 15,000-tick project replay also reproduced the
original mining moment, now with readable labels. Both MSVC builds passed
12/12 tests. In a fixed opening scene the HUD's measured draw-submission
p95 rose from 151 to 166 µs.

The packaged offline player won at tick 4,512, and the economic AI won a
separate ordinary-clock game at 3,227. Both restarted and each matched 11
native replays. Two real peers returned to their respective spawns with
Home and confirmed and archived both capped rounds. In a separate contested
match both clients reached player 0's first victory at tick 7,227, returned
offline and moved their workers. The recordings matched 22 native replays
and 119 prefixes. See the dated TESTING
entry for native parity, image comparisons, hardware and window coverage.

The frozen Windows build is `artifacts/edge-package-2026-11-20/Voidfront.exe`.
All five playable files in `artifacts/package` match that export and the
November 19 package is retained. Next, measure worker losses, escort
availability and delivered salvage when the economic AI finds its alternate
deposit defended. Human handling of the camera and clear-view control,
full battle performance, physical-network soak and production content
remain open.

The verified GitHub dev tip was 8dffef2. Publication of the accumulated
source and evidence is pending explicit approval after an earlier automatic
review could not confirm authorization for that destination.

## 2026-11-19 20:57 America/Los_Angeles — home salvage exhaustion

Started from clean `dev` at `0f70ca2`, five commits ahead of its tracking
branch. This run will measure spending and scouting after the home deposit
runs dry, exercise both spawn positions and replay an ordinary packaged
match. The previous packaged match verified a replacement worker delivering
home salvage before the final assault.

Source `d1034bd` fixes the observed stall. On both sides, the previous AI
spent its last 50 and issued zero scout or Gather orders in 2,000 ticks.
The new AI uses one scout, assigns Gather after sight is established and
remembers an empty deposit. An idle Foundry can spend the last 50 on a
Strider when a replacement worker could never earn that cost back.

All 12 native tests passed in Debug and Release. Worker 3 returned ten
salvage from the opposing deposit at tick 14,541 after the opening workers
mined all 2,000 at home. The 15,000-tick Debug and Release traces matched
the project renderer. An independent reviewer verified six adjacent replay
prefixes and reproduced the fog and last-purchase decisions on both sides.
The exported game opened its normal setup when given the external playback
script. The scouting images are from the project renderer.

The separate packaged victory ended at 4,512 and restarted. Its 43 commands
replayed in one Debug and ten Release runs. A replacement AI miner died
carrying ten during this raid, so the optional recruit-delivery audit failed.
On the normal 20 Hz clock, the AI won at 3,227, restarted and matched
all 11 native replays. The two-client 32/64-tick rematch fixture and all
eight archive replays passed. The prior package remains available. See the dated TESTING entry
for the frozen Windows build, footage, timings and retained failed checks.

Next run, fix camera framing when the player centers on either spawn.
At the opposing deposit, the final 720p capture also shows the miner's
health bar covering the reserve count. Defended mining, direct human
matches, network soak, reference performance and production quality remain
open. The verified remote tip is `8dffef2`; publication of the local
history to the external repository awaits explicit approval.

## 2026-11-18 21:00 America/Los_Angeles — AI worker replacement

Started from clean `dev` at `1e3e631`, three local commits ahead of `origin/dev`.
The economic AI can assign a surviving worker back to salvage, but has no order
to recruit one after casualties. This run will exercise funded and unfunded
losses on both sides, check anchor reservations and new income, and replay a
complete packaged match against the revised opponent.

Source checkpoint `49d6974` puts worker replacement ahead of discretionary
spending. The AI counts living workers and paid anchor jobs toward its
opening workforce of three. It uses the remaining salvage and capacity when
issuing same-turn construction and military orders.

The old simulation failed the new regression. Both current builds passed
12/12 tests. All four mirrored recovery fixtures produced identical Debug
and Release hashes. With zero survivors and exactly 50 salvage, a recruit
earned enough to rebuild the workforce. With 40 and no survivor, the bank
stayed at 40. The paid-queue and underfunded-survivor cases also passed.

In the packaged counterattack, player 1 paid 50 salvage for worker 21.
The recruit delivered ten salvage to its own anchor at tick 4,233 before
dying at 4,278. Player 0 won at tick 4,512 and restarted. Eleven native
replays matched the full recording. Independent review caught missing
bank-ownership and service-position checks in the first verifier. The
corrected verifier rejected all nine targeted alterations. In a second
packaged match on the normal 20 Hz clock, the AI won at tick 3,228,
restarted and resumed gathering. Its eleven native replays also matched.

Play `artifacts/package/Voidfront.exe`. The tested export is frozen in
`artifacts/worker-recovery-package-2026-11-18`. The dated TESTING entry
lists the replay audit, movie and 32/64-tick two-client compatibility
check. Next, measure the AI's spending and scouting decisions when home
salvage runs out. Direct human matches, reference-hardware budgets and
the remaining production gates are open.

The remote branch still pointed to `8dffef2` when checked this run.
The local branch includes the three earlier commits that were awaiting
publication approval.

## 2026-11-17 21:05 America/Los_Angeles - lobby and match outcome

Baseline `dev` at `6a0148c` includes the new command card and anchor worker
production. The checkout was clean, two commits ahead of its tracking branch.
The stop switch, completion file and prior marker were absent. This run will
exercise TCP lobby loss while two real clients finish a UDP match, improve
setup and outcome readability, and check the current card in a packaged
two-player match. Human play and the remaining SPEC gates stay open.

The guest now sees the map, seed, input delay, tick cap and acceptance key
together on the rematch panel. Setup hides in-game hints. An opaque panel
keeps health bars and paths outside the result text. When a detached lobby
match confirms, both roles see that the replay was saved and how to reopen
setup. The first review caught the previous connection error still showing
after the successful archive. Both final terminal PNGs show the corrected text.

In two rendered processes, the guest saw TCP close at tick 64 with just 63
confirmed. UDP subsequently confirmed 64 on both peers. Both archives
matched every live tick in Debug and Release. The complete contested match
used the new Foundry buttons, ended at tick 7,152 with player 0 victorious,
and returned both clients to offline worker control. The final package also
won and restarted a separate economic-AI match at tick 4,656. Both builds
passed 12/12 native tests. TESTING.md lists commands, package identities,
replay and image audits, and the independent review findings.
Source checkpoints are `8dffef2` and `5cbd1c4`.
The first reached origin/dev. Automatic approval review rejected the final
push because authorization to publish the remaining source and evidence to
the external GitHub repository was unconfirmed. The final source and
evidence handoff are committed locally, pending explicit publication approval.

Play `artifacts/package/Voidfront.exe`. The frozen final export is
`artifacts/outcome-final-package-2026-11-17`; its offline victory and restart
are visible in `artifacts/outcome-offline-movie-2026-11-17.mp4`. The earlier
contested run used the same native library and the preceding HUD wording.
Group waypoints and the resource strip still overlap in crowds. Human play,
balance, production art, reference performance and shipping remain open.
Next automated increment: have the economic AI replace lost workers through
the funded anchor command and verify their return to mining. The two-person
match/rematch playtest remains pending.

## 2026-11-17 - worker production at the command anchor

The anchor trains a worker for 50 salvage in 100 ticks. It shares the team's
population budget with Foundries. Its queue supports cancellation, refunds
and blocked exits. Click Train Worker or press W with the anchor selected.
Simulation protocol 13 and the new content fingerprint distinguish this build.

In the rendered package, the fourth worker mined salvage and the Foundry
subsequently produced two Striders. All 1,934 ticks matched one Debug replay
and ten Release replays. Both builds passed 12/12 native tests. The two-peer
adapter test also checked guest anchor ownership and insufficient funds.
See `artifacts/train-worker-final-training-worker.png` and
`artifacts/train-worker-replay-audit/summary.json`.

## 2026-11-17 - clickable command cards

Selecting a friendly unit, command anchor or Foundry opens its action buttons.
The card supports worker targeting, unit orders, production, refunds and plating
research through the existing offline and network command paths.

The rendered offline production and flux fixtures exercised the buttons at
1280×720. The production replay reached tick 1,813 with two Strider spawns
and one refund. The flux replay reached tick 3,891 with a researched Lancer.
Both matched their captured hash traces in Debug and Release. Each native build
passed 12/12 tests. Screenshots and replay audits are under `artifacts` with
the `command-card-` prefix. Human play and network button verification remain open.

## 2026-11-15 America/Los_Angeles - loopback lobby and rematch

Baseline: clean `dev` at `705a373`, STOP/COMPLETE/previous run marker absent.
The previous verified pair needed externally supplied common settings and a
new launch for each game. This run adds a consent-based lobby on loopback,
keeps each confirmed replay across rematches, and unifies the outcome text
and panel layout. Verification target: both roles complete two economy games
in the same rendered processes with fresh settings and a native replay audit.

The host offers seed, delay and tick limit for the fixed Glass Reach economy
map; the guest accepts the exact offer before the native compatibility and
readiness checks. Both roles reuse the same windows and adjacent UDP ports.
Every agreed round starts with a fresh positive 63-bit identity. The TCP
lobby is loopback only and carries no authoritative commands. The only native
change exposes the existing session identity as a string in diagnostics.

The client archives the confirmed VFR before allowing either role to start
another round. TCP disconnect while UDP is finishing allows native terminal
confirmation to run to completion or timeout. Independent review caught
the cancellation race corrected here; a targeted integrated terminal TCP
loss test is still needed. Open/setup cancellation, fragmented frames and
disconnect are covered by the 77-check TCP contract.

Frozen package: `artifacts/rematch-final-package-2026-11-15/Voidfront.exe`.
The same two rendered processes confirmed first outcomes at 7,145 and 7,088.
Both roles matched each other's recordings and preserved both rounds' archives.
The guest adopted the host's settings twice, with seed/delay changing 7/2 to 8/3.
Independent replays and inspection: `.voidfront-agent/review-rematch-2026-11-15.md`.
The source checkpoint is `1131af8`; build and runtime details are in TESTING.md.
The packaged offline control path still reaches victory and restarts the AI.

Next: human match/rematch/return verification, then targeted final-confirmation
disconnect coverage and HUD cleanup. Outcome actions fit at 1280×720; health
bars still overlap the winner banner. Blockout terrain, reused unit rigs,
competitive balance, large battle budgets, networking beyond loopback and every
remaining SPEC gate stay open.

## 2026-11-01 America/Los_Angeles - contested queue and successful return verified

Continued clean dev `5323931`; STOP/COMPLETE/prior marker absent. Exclusive task
`01a198af-e182-7d21-b1e6-a12b0eaef63d`. This increment adds packaged verification
and report lifecycle hooks; authoritative combat, economy, AI and transport rules
are unchanged. Protocol12/content `04b460ca2d26a0ef` and tool pins remain fixed.

Changed files are scoped: `client/net_economy_smoke.gd` adds an opt-in staged
six-versus-two fight and consecutive queued-shot witnesses; `client/main.gd`
parses modes and freezes shared evidence before R changes ownership.
`client/network_success_return_smoke.gd` (and its Godot UID) sends ordinary
R/F1/RMB events and saves an independent offline recording. The paired launcher
exposes Contested/SuccessReturn and binds those modes in host evidence. The
match auditor verifies native state prefixes, combat targets/queues/resumption,
offline replay identity and deliberate corruption rejection. Existing passive
route remains available; current structural audit accepts its retained Oct25
40-command evidence. No new default-route runtime claim.

Pinned MSVC Debug/Release12/12 CTest each pass, plus15 malformed replays and7
output aliases per configuration,2000 cross-build hashes and ten repeats.
Logs: `artifacts/contested-verify-approved-2026-11-01.log`. Initial sandbox compiler
stall is retained; only verified owned helpers were stopped before the unchanged
approved retry. Final pinned Godot4.7.2 import/export pass; frozen candidate
`artifacts/contested-final-package-2026-11-01/Voidfront.exe` is copied to the normal
`artifacts/package/Voidfront.exe` after audit; previous package is preserved.

Actual rendered PIDs21612/37192, UDP64091/64092, seed7/delay2 confirm first outcome
at7277 below cap12000, winner0/hash `8dc6aebe3034b10b`. Both canonical VFR3 files
are byte-identical. Native audit passes22 full Debug/Release replays,119 Debug
prefixes,44 canonical inputs,82 complete phases and35 corrupted-evidence cases.
Evidence: `artifacts/contested-final-{match,audit}-2026-11-01`.

P0 Lancer10 fires on P1 Lancer9 at6584 (38->32HP); P1 Lancer9 fires on P0
Strider13 at6552 (150->144HP). Each shot resets cooldown0->10 while stationary
and retaining its own pending order. Opposing combat armies lose70/220HP from
P0's pre-fight phase to resolution; defender army dies6651. Same surviving P0
Lancer resumes its original queued anchor assault6694, with no later own command.
Both clients then send R, detach native networking, restore offline player0 and
AI settings, select three workers and move them with accepted RMB at tick5->6.
Four Debug/Release offline replays and six native prefixes pass; both six-tick
recordings are byte-identical. These are ten separate offline audit runs.

Independent critic caught the initial P0 firing witness targeting a worker.
Retained first candidate completes7277 and offline return, but the strengthened
auditor explicitly rejects that worker witness. Both fixture and audit now
require an opposing combat-unit target; a fresh package/pair passes. See
`artifacts/contested-first-audit-rejection-2026-11-01.log` and first offline audit.
Independent review: `.voidfront-agent/review-contested-2026-11-01.md`. Primary and
reviewer inspected actual final combat/resume/outcome/offline PNGs. Clustered rigs,
overlapping labels/rings, dense waypoint lines, cramped1280 HUD, flat terrain and
cube structures remain. No fresh movie, listening/audio, SC2 comparison or human
playtest. Two-process wall371.224s and resident232873984/230592512B are diagnostics,
not frame/response, representative battle/hardware or network-latency acceptance.

This is scripted unequal-army loopback proof, not competitive1v1, balance,
coordinated rematch or complete small-match acceptance. Physical networking,
impairment/30-minute soak, crowd/frame/response budgets, finished factions/maps,
art/animation/audio/VFX, human play and every remaining SPEC gate stay open.
Exact next: coordinated setup/rematch with agreed fresh session identity and
settings, then direct complete-match play with recorded findings; address the
observed HUD/waypoint readability debt. No COMPLETE.md; automation stays active.

## 2026-10-25 America/Los_Angeles - last-worker recovery and current match audits

Continuing clean `dev d785bd1`, exclusively owned task
`01a1746d-fd48-7742-81fe-5fc18b2f9d03`; STOP/COMPLETE absent. Source checkpoint
`e721d48` built/tested and pushed to origin/dev. Existing implementation retained.

Changed behavior: with only one living worker, economic AI keeps salvage income
rather than dedicating its last worker to flux. An existing flux miner receives
canonical Gather on explored salvage; mixed cargo delivers carried flux first.
Two-or-more-worker flux policy and existing salvage trips retain their behavior.
Mirrored casualty fixture first failed exactly `sole flux workers never resumed
salvage income`, then passed with new salvage, retained partial flux cargo,
production beyond pre-existing paid queues, wire roundtrip/hash equality and
per-tick worker/bank rotation checks. This is a controlled native casualty test,
not a packaged human casualty playtest. Test command counter now fits all13 orders.

Corrected Oct20 diagnosis: 22 salvage at tick16000 was not proof of a permanent
stalemate. Fresh source-current Release metrics at16000/16020 show22->32 salvage,
roster68, and carried salvage10->0. Revised natural-duel test requires actual
replacement production after a prior full army wipe. Symmetric duels still have
no winner at16000; this is not balance or complete-match acceptance. Headless
stdout uses full hash while match tests print state hash; those values differ
by design. Old source-content replay rejects before simulation. Current automatic
content ID `04b460ca2d26a0ef`; protocol12, pins unchanged.

Match auditor now parses canonical Research/Lancer/queued commands, includes
Lancers in army selection, audits separate salvage/flux investment, mixed paid
queues/forfeitures, Lancer structure damage and legitimate live-Strider plating.
Four positive helper boundaries/five corrupted helper cases pass; these are
synthetic validator checks, not live tier-two gameplay. The fresh offline victory
has no research/Lancer commands; paired tier-two route is checked separately.

Verification: `artifacts/recovery-verify-approved-2026-10-25.log`, MSVC Debug and
Release12/12 CTest each,15 malformed replays and7 output aliases/config,
2000 cross-build hashes and ten repeats. Initial sandbox compiler-helper stall
retained in `recovery-verify-2026-10-25.log`; verified owned tree stopped and same
checks passed with approved access. Debug/Release CTest logs separately retained.
Pinned Godot4.7.2 import/export passed; frozen package
`artifacts/recovery-package-2026-10-25/Voidfront.exe`, identical candidate copied
to `artifacts/package/Voidfront.exe`; prior package preserved in
`artifacts/recovery-prior-package-2026-10-25`.

Fresh packaged exploration:2864ticks/37checks/5human+14AI commands,11native replays,
5corruptions; fresh victory/restart:4512ticks/winner0/hash`fa4c07b256e51eaf`,
38934unitrows,166structure-damage ticks,7role events,11native replays and13report
corruptions. Reports/audits under `artifacts/recovery-{exploration,victory}-*`.
Both are accelerated8ticks/frame. Independent review:
`.voidfront-agent/review-recovery-2026-10-25.md`. Root/reviewer inspected actual
scout/defeat/victory/restart PNGs. Counterattack PNG is empty dark ground: it does
not show army combat. Label/bar overlap, bright reused walkers, blockout terrain
and cubes remain. No movie, direct audio, manual play, SC2 comparison, reference
performance, balance or AAA/shipping acceptance; prior failed SPEC gates stand.

Paired package verification is complete: `run_net_match.ps1 -Out
artifacts/recovery-net-match-2026-10-25 -PackagePath
artifacts/recovery-package-2026-10-25/Voidfront.exe`, then
`verify_net_match.py artifacts/recovery-net-match-2026-10-25 --out
artifacts/recovery-net-audit-2026-10-25`. Two rendered processes38140/35512,
UDP54774/54775, seed7/delay2 both confirm first winner0 at7147 belowcap12000,
hash`34f802c27f1e60b2`. Native audit22fullreplays/106prefixes/70phases/28captures/
24corruptions passes;7146 has no winner. Both canonical VFR3 streams identical.
Build/refund/flux/research/Lancer/group-queue/anchor route is retained. All8combat
units finish fullHP and defender army remains Hold: scripted anchor reachability,
not contested1v1. Terminal PNGs visibly show COMPLETE/confirmed7147 and offline
return text; actual successful-pair R input/rematch remains untested. Root/critic
inspected actual terminal,anchor-damage and group PNGs. Network host364.391s,
peak220262400/224186368B are process diagnostics only, not performance gates.

Final package EXE SHA256`d34d36f3be1a6c49c56525ae86469b92e4f417ddf0b43cf00dd80c385c4b0562`,
PCK`ce656b5951859d7031b95a5177f7c340091e3f8608d22bdf3a4bb0c55b6d4cf6`,
DLL`217687b5ae1881732045cfb6dfe2df28cdf54ca5b5c4b04bcdf026d5ef4c14ea`.
Machine-readable run results `.voidfront-agent/recovery-results-2026-10-25.json`.
Next: coordinated match setup/rematch, successful-pair offline return/input,
contested opposing-army/pending-combat queues and direct full-match play. Preserve
all unresolved crowd/frame/response/content/art/audio/human/balance/SPEC gates;
no COMPLETE.md and no pause.
## 2026-10-18 America/Los_Angeles - symmetric-map package integration verified

Baseline dev `a313f4f`; STOP/COMPLETE/prior marker absent. Exclusive task
`01a15060-4c1e-78c1-abf5-4b9ea07b7c33`; existing roadmap/last-run edits preserved.
Closes the latest package-validation handoff after the map symmetry fix. No rules,
AI policy, content identity or protocol changed this run.

Repairs: exploration reports retain initial setup; auditor binds replay protocol,
content and map instead of stale protocol9, with five setup/trace corruptions.
Scale adapter test compares metadata across ordinary/scale resets instead of
stale protocol4 (3591checks pass). Paired audit requires terminal==first outcome,
replays the preceding no-winner tick, binds/bounds both caps and rejects five new
endpoint/cap corruptions at the exact intended assertions. Independent source
review reproduces old Oct11 padded-terminal rejection and Oct17 early-end success.
Specialists authored their auditor fixes; root reviewed exploration/scale changes,
and integration critic independently reviewed the paired-auditor changes.

Pinned Godot4.7.2/godot-cpp, MSVC Debug/Release12/12 CTest each,15 malformed
replays/7output aliases per configuration,2000cross-build hashes and ten repeats
pass. Logs `artifacts/weekly-verify-approved-2026-10-18.log` and
`weekly-package-2026-10-18.log`. Initial sandbox MSVC helper stall retained;
only the owned build tree was stopped and unchanged approved verification passed.
Same-process bridge contract passes. Initial scale-test failure/repaired source
rerun retained in `weekly-bridge-scale*-2026-10-18.log`. Source-only scale test
repair postdates export; packaged gameplay sources/binaries were unchanged.

Package `artifacts/package/Voidfront.exe` and frozen identical
`artifacts/symmetry-package-2026-10-18`: PCK
`9e4fba81f6b4e5031c6ef82aefcdec017b5f2385fcfb3e8ddad482632d44942e`,DLL
`eb274014308b344bf3997f80ac3627579f92d4c00bbfa8f557c92a98d957eabd`.
Exploration3032ticks/36checks,5human+14AI inputs,11matching replays/5corruptions;
player victory4432ticks/winner0/hash`6fb7a43ab1ef02f3`,38736unitrows,
11replays/11corruptions and input restart pass. Both use8ticks/rendered frame.

Real rendered clients22732/15052,UDP60333/60334,seed7,delay2 complete/confirm
7088,winner0/hash`c68e8d4f139b2618`,below cap12000.75/63checks,22/18inputs,
39/31phases,14captures each: exact build/production/refund,flux/research/Lancer,
four queued formation legs and anchor victory. Independent audit passes22full
replays,105native prefixes,70phases/28capture snapshots and24corruptions. Native
7087 has no winner;7088 first winner. Both VFR3 streams byte-identical. Evidence
`artifacts/critic-symmetry-net-audit-2026-10-18/summary.json`. Host361.727s,
resident224219136/222138368B are overlapping process observations,not performance.

Root/independent critic opened actual PNGs: fog/scouting/defeat,victory/restart,
formation queues,992HP anchor damage and terminal COMPLETE/offline-return text.
P0 combat/counterattack PNGs miss the army; all opposing combat armies remain
fullHP in network fixture. Scripted anchor attack is not contested1v1. Six-unit
overlay clutter/HUD occlusion,blockout art/reused rigs remain. No movie,motion,
audio,newSC2,human,impairment/physical-network/soak,performance or shipping proof.
Independent reviews `.voidfront-agent/review-symmetry-{integration,network}-2026-10-18.md`.

Balance correction: prior30/30P0 does not isolate ID first-mover bias. AI Foundry
fallback mirrors x but not z; service positions depend on global worker IDs.
Critic300tick Debug/Release traces match but paired goals/cargo already differ
before combat. Exact cause of eventual winner remains unisolated.

Exact next: make AI Foundry and worker service policies rotation partners; test
mirrored commands and vary AI/build parameters before changing iteration priority.
Then coordinated setup/rematch,successful-pair R/offline input,contested armies
and pending-combat queues,direct full games. Add early-outcome Finish/FinishAck
loss,wrong terminal tick/hash,disconnect,cap-without-winner and accepted-tail
prefix tests; establish explicit transport compatibility (session files are not
in current content digest). Every crowd/frame/response/content/art/audio/human/
balance/SPEC gate stays open. No COMPLETE.md; automation continues.


## 2026-10-18 America/Los_Angeles - economy map symmetry (balance fix)

Baseline dev `9619485`; STOP/COMPLETE absent; run marker acquired exclusively and released at the end.
Pre-existing `last-run.json`/`roadmap.md` edits left unstaged. Goal: first balance evidence for the AI duel.

Finding: a 20-seed AI-vs-AI sweep on the economy map (`voidfront_headless --map economy --profile ai`)
had player 1 win 20/20. Open-field mirrored Strider fights were not biased (P0 narrowly wins 5v5), and
early salvage/Foundry timing was near-equal, so the cause was the map: terrain walls are a 180-degree
rotation about (32,24) but player 1's anchor (z 36 vs 35), mineral deposit (z 31 vs 40), worker rows and
nearest flux deposit (36,24 vs 34,23) were translated rather than rotated, leaving P1's flux about 1.8
tiles closer than P0's.

Change (`sim/voidfront_sim.cpp`): bases, workers, minerals and flux deposits are now exact rotation
partners; the AI attack-move target follows the anchor. New `economy_symmetry` test in `map_tests.cpp`
checks terrain cells, anchors, worker spawns, deposits and flux distances. `client/exploration_smoke.gd`
now uses the P1 anchor at (59.5,35.5) (not run). Content/hash change: older economy-map recordings and
artifacts are not replay-compatible.

Verification: Debug and Release CTest 12/12 each; Debug/Release duel hashes equal (seed 7, winner 0,
hash 14284596852550152657). 30-seed duel sweep after the fix: **P0 wins 30/30**. The seed does not vary
the economy match, so this is one deterministic scenario; the residual first-mover (lower-ID priority in
ties/collision) bias decides a perfect mirror. Not fixed, not claimed balanced.

Gaps: packaged client and paired network fixtures were NOT rerun on the new layout (Oct 11/17 evidence is
for the old map); no independent critic this run; no human play.

**Exact next step:** rebuild the package, run the Godot smoke tests and rerun the paired net-match audit and
capture fixtures on the new layout; then address the mirror first-mover bias (e.g. alternate per-tick
iteration priority) with a sweep that varies AI/build parameters; then coordinated setup/rematch and
contested pending-combat fixtures. All SPEC gates remain open. No COMPLETE.md.

## 2026-10-17 America/Los_Angeles - packaged early-end verification

Baseline dev `d4f435a`; STOP/COMPLETE/run marker absent; marker acquired exclusively and
released at the end. Pre-existing `last-run.json`/`roadmap.md` edits left unstaged.
Goal: close the Oct 16 exact next step (packaged confirmation of the early session end).

Result: rebuilt the Release package and reran the paired rendered economy fixture
(`tools/run_net_match.ps1 -Out artifacts/net-match-2026-10-17`, cap 12000, seed 7, delay 2).
Both clients completed at the authoritative winner tick **6988** (previously waited to
12000), winner 0, matching hash `4938008c163e2fa7`, byte-identical VFR recordings, 0 stalls.
`tools/verify_net_match.py` required terminal tick == requested cap; relaxed to
final == confirmed <= requested. The audit then passes (70 phases, Debug+Release replays,
19 corruption rejections; `artifacts/net-match-2026-10-17/audit.json`).
Debug bridge: the earlier link failure did not reproduce; full `build/windows` Debug builds
and Debug/Release CTest are 12/12 each. Cause of the earlier failure not identified
(probably a stale partial configuration).

Gaps: no independent critic this run; input/restart unlock after the early end was inferred
from clean exit and state `complete` at 6988, not exercised by a rematch; scripted attacker
vs holding opponent only; no human play, contested combat, performance or shipping gates.

**Exact next step:** coordinated setup/rematch over the shared session, then contested
opposing-army and pending-combat queue fixtures, then direct full-match play. All SPEC gates
remain open. No COMPLETE.md.

## 2026-10-16 America/Los_Angeles - network session ends at authoritative outcome

Baseline dev `1faaf72`; STOP/COMPLETE/run marker absent. Pre-existing uncommitted
`.voidfront-agent/last-run.json` and `roadmap.md` edits left untouched.
Goal: the Oct 11 exact next step - end the shared session when both peers confirm the
winner instead of waiting for the tick cap (previously winner tick 6988 waited to 12000).

Change (`net/session.cpp`, `net/session.hpp`): economy-map sessions (map 2) now set a
mutable `end_tick` at the first tick the simulation reports a winner; `ticks` is only a
safety cap. Finish/FinishAck/checksum confirmation, the timeout linger and Finishing/
Complete state use `end_tick`. A peer's terminal tick that disagrees with the local
outcome (or arrives for a tick we passed without a winner) is a session error. Added
test-only `SessionOptions::tick_ms` (default 50 = 20 Hz, validated 1..50). Protocol and
content ids unchanged; non-economy maps still run to the exact tick count.

Verification: new `early_outcome_completion` session test (AI vs passive, cap 16000,
1 ms pacing) completes with matching winner/hash and tick < cap. Debug and Release
12/12 CTest. Separate-process peers (`artifacts/early-end-2026-10-16`, AI vs AI, seed 7,
cap 16000, 50 ms pacing) both completed at tick 4662 with equal hash
`1850656996833692764`, identical recordings and traces, and a Release headless replay
(`--hash-mode state`) trace byte-identical to the network trace.

Not done / gaps: the full `build/windows` Debug build of `voidfront_bridge` fails to link
(godot-cpp template_debug /MTd vs bridge /MT, `_ITERATOR_DEBUG_LEVEL`); not investigated,
appears independent of this change; the packaged Godot client and Oct 11 paired-client
fixture were NOT rerun, so packaged early-exit/HUD behavior is unverified. No independent
critic was run this session (recorded gap). Desync/disconnect-at-terminal cases for the
new path rely on the existing suite; no new fault injection near the winner tick.

**Exact next step:** rebuild the package and rerun the paired rendered economy fixture
(`tools/run_net_match.ps1`) to confirm the clients leave the Finishing state at the winner
tick and unlock input/restart; fix the Debug bridge link config; then coordinated
setup/rematch and contested opposing-army queue fixtures, then direct full-match play.
All SPEC gates remain open. No COMPLETE.md.

## 2026-10-11 12:06 America/Los_Angeles - network economy match verification

Baseline dev `6c635f5`, ahead/behind 0/0; STOP/COMPLETE/prior marker absent.
Exclusively acquired task `01a12c56-c6f2-7f00-89a6-e71584ce21e9`.
Existing roadmap and last-run edits preserved in `artifacts/weekly-baseline-2026-10-11`.
Goals: extend actual paired packaged economy inputs through cancellation/refund,
flux/research/Lancer production, group queued combat and anchor victory. Retain
cross-build replay evidence and independent deterministic/playability criticism;
repair demonstrated player-facing feedback defects. Preserve all failed SPEC
gates, existing gameplay and the newer queued-combat simulation regression.

Player feedback repaired: selection counts distinguish Striders/Lancers, the
Foundry names the actual front queue kind, cancellation names a queued unit,
Lancer purchases mark the Foundry instead of world origin, network economy keeps
player/delay identity, and health bars use snapshot maxima (100 worker/base
Strider, 150 plated Strider, 70 Lancer). Rules/content/protocol12 are unchanged.

Final paired rendered package: 12000 confirmed ticks, matching winner0/hash
`e359f92446957c54`, 75/63 fixture checks, 22/18 canonical inputs, 39/31 phases,
14 screenshots/player. Both gather/build, refund a tail Strider, scout/mine flux,
research, produce Lancers and fill/drain four queued formation legs. Anchor damage
starts6772; outcome6988. Existing network commands gained retained integration
evidence; this is a scripted attacker versus holding opponent. Defender combat
units survive undamaged, so opposing-army combat/competitive1v1 is not proved.

First failed route is retained: attacker required475 salvage by2000 ticks, had
insufficient income, and aborted; defender consequently never saw an attacker.
Its10000-tick paired recordings match Debug/Release. Final fixture allows4000
harvesting ticks and12000 shared ticks; costs, army,20Hz and SPEC budgets stay
unchanged. Integrated Debug/Release12/12, malformed/alias and baseline repeat
checks pass; final Debug diagnostics rebuilt and Release package12/12 rerun.
Offline queue168ticks/17inputs/1014rows passes audit+16 corruption checks+11replays.
Full paired replay/prefix audit and independent reviews are recorded in TESTING.
Final independent audit passes22 complete replays,106 unique Debug prefixes,
70 phases+28 capture snapshots and19 adversarial corruptions rejected. Both
VFR3 recordings are byte-identical; all12000 state hashes agree across builds.

Root and independent playability critic inspected actual final group, Lancer,
anchor-damage and outcome captures. Six-unit waypoint labels overlap and some
origins sit behind HUD; blockout buildings/terrain, reused bright rigs and label
overlap remain. The player0 `combat` PNG is an empty dark field, so it does not
prove visible fighting. No movie, human play, SC2 comparison, LAN/Internet,
impaired-economy rerun, balance or performance acceptance. Concurrent captures
and paired runs make host608.144s/272330752+267759616B process observations only.

Exact next: fix outcome-driven shared terminal confirmation. At6988 both peers
already confirm6988, but restart stays blocked until12000:5012ticks/250.6s waiting.
The documented36000 cap can leave24m10.6s after that outcome. Preserve checksum,
disconnect/desync and replay-prefix protection; then coordinated setup/rematch,
contested opposing-army and pending-combat queue fixtures, direct playtests.
All dense-crowd/frame/response, production content and SPEC shipping gates stay
open. No COMPLETE.md; automation continues. Existing roadmap/last-run edits stay
unstaged and byte-preserved; current results supersede stale last-run metadata.

## 2026-10-05 - queued orders yield to combat (sim test)

Added `queued_orders_yield_to_combat` in sim/tech_tests.cpp: a Strider on an AttackMove leg with one pending Move leg stays suspended (queue size 1) for as long as an acquired hostile lives, then completes the pending leg after the kill. Debug and Release sim builds pass 12/12 CTest (SimOnly; no packaged client, cross-build replay or network rerun this run). Closes the "suspends pending legs during acquisition/firing" sim gap from review-queues-2026-10-04; multi-unit formation/overlay evidence, the packaged two-client economy extension (cancel/refund, research/Lancer, queued combat, victory), setup/rematch and human playtest remain open. No gate weakened; no COMPLETE.md.

## 2026-10-04 12:01 America/Los_Angeles - queued waypoint feedback and network return verification

Baseline dev `96eb195`; STOP/COMPLETE/previous marker absent; exclusively acquired task `01a1084a-c24b-7820-b8ee-cc5ae21e49f2`. Preserved existing user edits in PROGRESS, roadmap and last-run; preimages and patch in `artifacts/queue-baseline-2026-10-04`. Current source supersedes older automation memory.

Goals: expose authoritative queued destinations in presentation snapshots, display selected-unit numbered waypoint chains, and verify Shift+RMB/Shift+A via packaged InputEvents with every-tick canonical replay evidence. Verify real missing-peer timeout/R return to offline and correct economy network outcome/help text. Do not change simulation rules or weaken final gates.

Implementation: snapshots now expose active goals and bounded queued legs. Selected live-owned units display numbered destinations (0 active, 1-4 pending), cyan Move / amber AttackMove, with a full-capacity label; these lines join destinations, not navigation routes. Added ordinary InputEvent FIFO/cap/Stop/Hold/replacement/reselection/restart evidence and a real absent-peer timeout/R/offline movement fixture. Corrected economy HUD overwrites of network outcome/action/help, and cleared stale active-session notices at terminal status. Baseline R already returned offline; this run verifies it rather than claiming a runtime repair.

Verified final package: queue169 ticks/17 InputEvents/170 snapshots/1020 unit rows, five FIFO arrivals plus retarget/four promotions, overflow and clears,15 presentation phases,16 corruptions rejected, all hashes match Debug+ten Release. Real missing-peer return16 checks passes; clean paired rendered combat240ticks/3 commands each plus replays/repeats passes. Production1794ticks/27 checks,6000 audited resource units conserved (4000 salvage plus 2000 untouched flux deposits),3 purchases/1 refund/2 spawns and7 corruption checks passes Debug+ten Release. Found and fixed existing headless diagnostic omission of queue_lancers after preserving failed structures-parity audit; full exact equality retained. Final integrated Debug/Release12/12 each, malformed/aliases,2000 cross-build hashes and ten repeats pass. Package fingerprints, exact commands, prior failed logs and limitations are in TESTING/queue-results.

Root and critic inspected final queue filled/drained/stopped and timeout/offline PNGs; independent bounded review accepts only this increment (critic authored missing-peer fixture, disclosed). No movie/human play/new SC2 comparison, isolated latency/performance, economic network victory, combat queue suspension or group formation/clutter proof. All previously failed crowd/frame/response and production-content/shipping gates remain open. Snapshot/diagnostic changes do not alter protocol12/content/rules. Prior unrelated user edits remain unstaged; last-run intentionally untouched.

Exact next: packaged two-client economy cancel/refund -> research/Lancer -> queued combat -> victory with full canonical/replay evidence, then coordinated setup/rematch; add combat suspension and multi-unit queue/overlay cases. No COMPLETE.md; automation remains active.

## 2026-10-04 - networked economy matches (lockstep) + Shift-queue bridge fix

Baseline dev `9c21a80`; STOP/COMPLETE absent; acquired `.voidfront-agent/run.json`. Pre-existing uncommitted user edits (roadmap, last-run.json, 2026-09-26 PROGRESS note) preserved and left out of this commit.

Landed: the lockstep Session now carries the 64x48 economy map, so two clients can gather, build, train (and research/Lancer/queue) against each other (`--network-economy`, PLAY.md). Handshake carries the map (high bits of the count field, lockstep protocol 3); economy receive-time validation checks ownership of IDs already known to the receiver and defers unknown IDs to `Sim::submit` at execution; peer CLI `--map 2`, VFR3 recordings; bridge `network_start(..., economy, seed)`, structure-ID orders, HUD keeps session state visible. Bug fixed: the bridge rejected orders 11/12, so last run's Shift-queued orders never worked from the client (offline or networked).

Verification (TESTING.md has commands/limits): `tools/verify.ps1 -Network` passes (Debug+Release 12/12 CTest with new economy lockstep case, 22-case network suite); new `verify_network.py --suite economy` (separate Debug/Release processes, clean/80ms/160ms with jitter+loss: all traces equal, ten replays agree); two packaged rendered clients drive gather -> build Foundry -> train Strider via InputEvents for 3,000 ticks, hashes equal, both recordings replay in Debug and Release (`tools/run_net_economy.sh`, `tools/verify_net_economy.py`, `artifacts/netecon-final-2026-10-04`); offline economy/production package regressions pass. Independent critic findings acted on: removed unilateral restart-after-winner, tightened receive ownership check, reject nonzero x/z structure orders locally, VFR3 header size, map validation. Open from critic: Cancel/Research/Lancer/Shift-queue/combat/victory not exercised over the network; after a session error R re-enters network instead of offline (HUD text wrong); no network seed UI; forged same-session frames can still end a match on unknown IDs (no authentication).

Not done: human playtest, networked match to victory, economy-path latency measurement, LAN/Internet, balance, art/audio, scale gates. Next: networked fixture covering research/Lancer/Shift-queue/combat to victory, consensual rematch, fix R-after-error behavior, networked setup screen, terrain-aware fog. No COMPLETE.md; automation stays active.

## 2026-10-03 - queued (Shift) move and attack-move orders

Baseline dev `babd28b`; STOP/COMPLETE absent; exclusively acquired `.voidfront-agent/run.json`. Pre-existing uncommitted user edits (roadmap, last-run.json, 2026-09-26 PROGRESS note) preserved and left out of this commit.

Landed: the roadmap's missing "queued unit orders". New canonical orders `QueueMove` (11) and `QueueAttackMove` (12), protocol 12. A unit already on a Move/AttackMove appends a leg (bounded at 4, extras silently dropped); any other unit starts the leg immediately. Legs advance when the unit reaches its goal with no target (an AttackMove leg does not advance while fighting). Any plain order, Stop/Hold, Gather or Build clears the queue. Queue contents are hashed only when non-empty, so non-queue traces are unchanged apart from the protocol field. Group slot search was extracted into `formation_slots` with identical behavior. Client: Shift+RMB queues a move, Shift+A-click queues an attack-move; HUD help updated. Works over lockstep since it uses the ordinary command path.

Verification: `tools/verify.ps1 -Network` passes (Debug and Release 12/12 CTest including the new `queued_orders` case in voidfront_tech_tests: immediate first leg, ordering through waypoints, Stop clears, bound of 4, serialization; malformed replays, 2,000 cross-build hashes, ten repeats; 22-case separate-process network suite at protocol 12). GDScript parses under Godot 4.7.2 (--check-only).

Not done: no packaged-client run or screenshot this run (client change is two lines and not covered by an InputEvent fixture), no waypoint display for queued legs, AI does not use queues, no independent critic, no human playtest. Next: packaged fixture driving Shift+RMB, queued-leg path feedback, economy networking, terrain-aware fog, tier-two content, balance evidence. No COMPLETE.md; automation stays active.

## 2026-10-02 - Lancer ranged unit (second tier)

Baseline dev `6d52cac`; STOP/COMPLETE absent; acquired `.voidfront-agent/run.json` exclusively. Pre-existing uncommitted user edits (roadmap, last-run.json, 2026-09-26 PROGRESS note) preserved and left out of this commit.

Landed: a second combat unit, the **Lancer** (fragile ranged striker: 70 hp, 6 damage per 10 ticks, 5-tile range, 7-tile acquisition vs Strider 3/6). It is gated behind Hardened Plating research and costs 75 salvage + 25 flux, trained from the Foundry with canonical `TrainLancer` (order 10, protocol 11, new result code NotResearched). Queue slots carry their kind (`queue_lancers` bitmask, hashed); cancelling a queued Lancer refunds both resources; destroyed Foundries clear the mask. Economic AI trains roughly one Lancer per two Striders once researched and sends them with the army. Client: `L` trains, F2 selects all army kinds, tall narrow placeholder rig, HUD costs/help/rejection notice.

Verification: `tools/verify.ps1` passes (Debug and Release 12/12 CTest, new `lancer_rules` in voidfront_tech_tests: research gate, charges, cancel refund, queue kind, unaffordable follow-up, outranging fire; malformed replays, 2,000 cross-build hashes, ten repeats). `tools/verify_network.py` 22-case suite passes with protocol 11. Packaged flux fixture extended and passes (3,868 ticks, via InputEvents: L before research rejects with visible notice; after research, Lancer queued, charged and spawned with 70 hp); `tools/verify_flux_capture.py` now accounts Lancer flux, requires an order-10 input and a live Lancer, rejects 4 corruptions and matches Debug + ten Release replays (`artifacts/lancer-final-*`). Packaged production (1,792 ticks) and victory (4,488 ticks, accelerated) regressions pass. Screenshot inspected by the primary agent only. Tooling: flux/production smoke tick ceiling raised 3,600 to 6,000 (needed for the longer fixture; no gate weakened).

Not done: no independent critic, no human playtest, no balance evidence for Lancer vs Strider, not networked (economy still offline), placeholder art only, Lancer art/audio/VFX absent. Next: networked economy match, terrain-aware fog, structure/unit tier two content (defense, Vesper faction), balance evidence. No COMPLETE.md; automation stays active.

## 2026-10-01 15:40 - skirmish setup screen

Baseline dev `837c135`; STOP/COMPLETE absent; exclusively acquired `.voidfront-agent/run.json`. Pre-existing uncommitted user edits (roadmap, last-run.json, 2026-09-26 PROGRESS note) preserved and left out of this commit.

Landed: minimal skirmish setup overlay in the client (roadmap step 4). Bare interactive launches now open it first: Tab toggles Economic AI / passive opponent, Left/Right change the match seed (1..999999), Enter starts; R restarts with the chosen settings and M returns to setup (offline only). All fixtures/smokes, network and profile modes bypass it. No simulation, protocol or bridge change; the existing `reset_economy(seed, ai)` is used.

Verification: screenshot of the setup screen inspected (`artifacts/setup-2026-10-01/setup00000039.png`). Packaged build rebuilt (Release); packaged `-Production -Ticks 2400` passes (1,796 ticks) and packaged `-Economy -Ticks 1600` completes ok. Note `-Ticks 1796` fails by design (fixture needs headroom); the unpackaged -Production run fails identically with and without this change, so it is not a regression of it. Not run: Debug/Release CTest (no C++ changes), victory/flux packaged regressions, interactive keypress test of the setup keys (only rendered, not driven), independent critic, human playtest.

Gaps/next: economy networking and a networked setup, fog occlusion, second unit/building tier, final scale/art/audio/balance/shipping gates. No COMPLETE.md; automation stays active.


## 2026-10-01 - contested flux and Hardened Plating research

Baseline dev `8dcc35d`; STOP/COMPLETE absent; exclusively acquired `.voidfront-agent/run.json`.
Pre-existing uncommitted user edits (roadmap, last-run.json and the 2026-09-26 PROGRESS
note) are preserved and deliberately left out of this commit. Goal: roadmap step 4,
a second contested resource and a first technology choice, through canonical commands.

Landed: two flux deposits (1,000 each) on the central crossing of the 64x48 map, in
fog until scouted. Workers mine them with the ordinary Gather order; cargo carries
its kind, mixed cargo is delivered to its own bank first, and the flux bank is
separate from salvage. New canonical `Research` order (9, one Foundry ID, zero x/z)
spends 50 flux for 200 ticks of player-wide Hardened Plating: Striders gain +50 hp
(living ones on completion, later spawns at spawn). Duplicate or unfunded purchases
reject with new result codes. Protocol 10; Research is rejected on combat-map
lockstep. The economic AI dedicates one worker to an explored flux deposit and buys
research (AI duel now finishes at tick 5,374 instead of ~11,958; AI vs passive 2,667).
HUD shows flux, plating status and the G hotkey; flux deposits and cargo are cyan.

Verification: Debug and Release 12/12 CTest suites (new `voidfront_tech_tests`:
layout, flux conservation, mixed cargo, research rules/charges/hardening, hash
coverage, late-arrival equivalence, AI research). `tools/verify.ps1` passes malformed
replays, 2,000 cross-build hashes and ten repeats; AI duel 6,000-tick Debug/Release
traces identical. 22-case headless network suite passes. Packaged flux fixture
(`capture.ps1 -Packaged -Flux`) passes 27 checks / 2,602 ticks via InputEvents:
salvage, Foundry, scouting through fog, flux mining, research, duplicate rejection,
restart; `tools/verify_flux_capture.py` conserves flux, rejects 4 corruptions and
matches Debug + ten Release replays. Packaged production (1,796 ticks) and victory
(4,488 ticks) regressions pass their audits after widening them for the 4-deposit
roster and flux. Evidence: `artifacts/flux-*-2026-10-01*`, `production-regression-*`,
`victory-regression-*`. Screenshots inspected by the primary agent only.

Tooling fixes: verify_replay.ps1 and capture.ps1 failed under Windows PowerShell 5.1
(expected stderr treated as terminating; ExitCode null) and were repaired without
changing any gate. Line endings of unrelated files were briefly converted by mistake
and restored to CRLF before commit.

Gaps: no independent critic this run (not spawned); no human playtest; flux/research
not networked (economy still offline-only); Strider hp bars assume the largest seen
hp; blockout art and label overlap remain. Next: minimal skirmish setup screen and
economy networking, then Fog/occlusion, a second unit/building tier, and the final
scale, art/audio, balance and shipping gates. No COMPLETE.md; automation stays active.

## 2026-09-30 - larger 1vAI map, exploration and fog

User requested implementation on DESKTOP-JOE. Economy now uses a 64x48 map,
four times the former area, with the existing player mining layout preserved
and the opponent moved to the southeast. Added central/remote terrain routes.
The deterministic integer simulation maintains hashed, per-team unexplored /
explored / visible cells. Living workers/Striders/anchors/Foundries supply
7/9/10/7-unit circular vision. Camera movement does not reveal terrain.
Enemy models, entity picking, labels, health bars and minimap markers require
current vision. Explored terrain remains dim after a scout leaves. Restart
resets exploration. Protocol is now 9; old replay/content identities are rejected.

Camera: arrows, Shift for faster pan, middle-mouse drag, minimap click/drag,
Home for base and wheel zoom. A minimap outline shows the current view. Camera
starts at the player economy. Existing gather/build/train and F1/F2 roles remain.
The help panel uses a dedicated multiline control after screenshot review found
intermittent missing glyph spans in the old Label refresh path.

MSVC Debug and Release each pass 11/11 CTest suites. tools/verify.ps1 also passes
malformed/alias cases, 2,000 cross-build hashes and ten repeats. The larger AI
duel finishes at tick 11,958; its former 10,000-tick regression bound was extended
to 16,000 after preserving diagnostics that showed active combat, not deadlock.
AI versus passive still finishes (tick 2,620 in the simulation fixture).

Final package exploration: 36 checks, 2,896 ticks, gathering/construction/training,
arrows/middle drag/minimap/Home/zoom, hidden enemy picking, surviving scout
out-and-back, exploration memory, enemy discovery, defeat and restart. Every
recorded tick matches Debug plus ten Release replays. Packaged player-victory
route passes at 4,856 ticks; independent audit conserves 4,000 salvage, checks
43,323 unit rows and rejects 11 corruptions. Ordinary 20Hz packaged production
passes at 1,795 ticks: queue, refund, rejected purchase, two spawned units and
selection/movement. Its audit rejects seven corruptions and conserves resources.
Both also match Debug plus ten Release replays. Victory/production used the
package before the final HUD-only / minimap-release polish; final exploration
was rerun on the exported final package. Actual final PNGs were inspected.

Package: artifacts/package/Voidfront.exe. Prior package is preserved under
artifacts/fog-prior-package-2026-09-30. Existing user changes in PROGRESS,
roadmap and last-run were preserved (preimages and patch in
artifacts/fog-baseline-2026-09-30); last-run.json remains intentionally untouched.
The initial handoff was local; the user subsequently authorized committing and
pushing this implementation. No separate deployment or release is requested.

Limits: sight is circular and does not respect terrain height/occlusion; there
are no remembered building silhouettes. AI can raid the known opposite starting
location and only chooses explored resource deposits; full strategic scouting
is unfinished. This is software-input/replay evidence, not human balance,
performance, full RTS content or shipping acceptance. Flux, technology, setup,
economy networking and existing art/crowd/performance gates remain open.

## 2026-09-29 12:39 America/Los_Angeles - player victory and separate army controls

Baseline dev `2954573`; STOP/COMPLETE and prior marker absent. Exclusively held
current task marker. User PROGRESS/roadmap/last-run edits preserved in
`artifacts/victory-baseline-2026-09-29`. Specialist owned victory fixture/main
mode wiring; primary integrated controls/help/audit/builds/Git; independent
critic examined code, actual PNGs, audit reports and additional corruptions.

F1 now selects live own workers; F2 selects live own Striders, so army commands
leave miners gathering. Role selection also cancels pending build/attack modes.
HUD and PLAY expose these roles plus group/camera controls. Critic caught the
fourth help row clipping; the final package expands the panel and keeps the
notice inside it. No simulation rules, costs, protocol or content changed.

New ordinary-InputEvent victory route keeps miners working, builds with one
worker, funds reinforcements, defends and counterattacks with five Striders.
The initial package passes 29 checks / 6,408 ticks, winner 0; final package
normal 20 Hz route passes 29 checks / 6,556 ticks, winner 0.
Both retain seven role events, both-player commands, all tick snapshots and
replays; Debug plus ten Release runs match every observed hash. Audits conserve
4,000 salvage, check swept motion/structure damage and reject 11 corruptions.
Victory, destroyed opposing anchor and input restart are visible in PNGs.
These are scripted routes, not human play or balance/complete-RTS acceptance.

MSVC Debug/Release 10/10 CTest each, malformed/alias checks, 2,000 cross-build hashes
and ten baseline repeats pass. Packaged defeat 2,856, production 1,798, economy 1,055
plus their audits/replays and combat 400 pass. Final-package clean two-rendered-
peer 240 tick combat check and ten repeats pass; impaired/negative transport
suite not rerun because simulation/network code is unchanged. Build/package
logs and exact evidence paths are in TESTING.md. Current package remains
`artifacts/package/Voidfront.exe`; previous package retained.

Critic accepts bounded controls/victory/HUD repair only. New ordinary capture
wall 335.908 s / peak RSS 1,079,848,960 B are process
observations from a fixture retaining every snapshot, not normal gameplay
memory or performance acceptance; network work overlapped its opening.
Combat capture frame p99 = 17.212 ms still fails 16.67 ms. Dense-crowd, response/frame
budgets, blockout art, reused workers, label overlaps, audio/VFX, full content,
human play/balance and all shipping gates remain. No COMPLETE.md.

Next: contested flux with useful technology and AI participation through canonical
commands, followed by fog/scouting and setup. Queued unit orders, exclusive
focus targeting and economy networking remain required. Current victory-results,
this entry and roadmap supersede the intentionally untouched older last-run.json.

## 2026-09-29 10:58 America/Los_Angeles - economic opponent and anchor outcomes

Baseline dev `8fa6528`; STOP/COMPLETE and previous marker absent. Acquired this
task's marker exclusively. Preserved existing user changes in PROGRESS, roadmap
and last-run.json; preimages in `artifacts/match-baseline-2026-09-29`. Separate
simulation/client specialists implemented; primary integrated bridge/tools/Git;
independent critic inspected code, reports, replays and actual package PNGs.

Default offline play now has an opponent that gathers, builds a Foundry, pays
for Striders and attacks through canonical commands. Striders attack structures;
anchor destruction decides victory/defeat/draw and freezes further gameplay.
Destroyed buildings release navigation blockers; paid queues are forfeited,
without refund. Production resolves before combat in a tick. Enemy-building RMB
is proximity AttackMove, not exclusive focus targeting. Structure-target facing,
beams and attack clip requests now work; dead buildings/selections disappear.
Restart restores workers, anchors and active AI. Both players' accepted commands
are recorded in canonical order; evidence capacity cannot disable live AI.

MSVC Debug/Release passed 10/10 suites each, malformed/alias checks, 2,000
cross-build hashes and ten repeats. Final strengthened Debug match test rebuilt
and passed separately. Uninjected AI duel records all 7,000 ticks identically
across builds. Packaged accelerated and ordinary-speed routes pass 27 checks
at ticks 2,856/2,849; each matches Debug plus ten Release replays. Independent
audits retain 18,573/18,393 swept unit rows, 4,000 salvage, building damage,
anchor defeat, input restart and eight corrupt-report rejections. Production
regression passes 27 checks/1,799 ticks and its full audit/replays; combat400,
22 headless network cases and six rendered network cases pass. See TESTING.md.

Primary/critic inspected production, attack, defeat and restart images. Ordinary
capture uses the normal 20Hz accumulator, but is software input, not human play
or frame-pacing acceptance. Sparse concurrent rendered80ms execution p95 is
150.335/134.243ms: first peer FAILS150ms. Combat framep99=17.473ms FAILS16.67ms.
Paid queue destruction and simultaneous anchor draw are bounded C++ tests, not
packaged routes. The package proves defeat/restart, not a player-victory route.
A separately audited 6.183second time-compressed movie and sampled contact
sheet are retained; no ordinary-motion/animation-quality claim.
Blockout buildings, reused workers, overlapping labels, absent production art/
audio/VFX, dense-crowd and reference-performance failures remain unresolved.

Next: first retain a packaged player-victory route against economic AI, then add
contested flux and useful technology through canonical commands with AI support;
complete fog/scouting and setup next. Queued unit orders/exclusive focus targeting,
economy networking, complete small-match acceptance, full content, balance,
human play and shipping review remain required. No COMPLETE.md; keep automation
active. Current match-results and this entry supersede stale last-run metadata,
which retains the user's original edit.

## 2026-09-27 12:03 America/Los_Angeles - playable production run

Baseline dev `1862abc`; STOP, COMPLETE and prior marker absent. Exclusively
acquired task marker `01a0e43d-f6e6-7d31-9ff6-6f6347cb0e5b`. Existing user edits
in this file, roadmap and last-run.json are preserved, with preimages in
`artifacts/production-baseline-2026-09-27`. Goal: spend harvested salvage on
Foundry production, expose queues/population and verify commandable spawned
units. Separate simulation/client specialists implemented; primary integrated
bridge/builds/Git; an independent critic reviewed source and actual evidence.

Implemented and pushed `19847cc`. Select a completed Foundry, press T to spend
50 salvage and reserve population, or X to refund the last queued Strider.
Training takes 100 ticks, queues hold five, and each player has 12 live-plus-
reserved population. Completed units wait at blocked exits, then spawn with
stable IDs and ordinary combat/movement controls. Canonical structure commands
and protocol 7 preserve the integer simulation/snapshot architecture. The
opposing economy is still passive and anchor victory is not implemented.

MSVC Debug/Release passed 9/9 suites each, malformed/alias checks, 2,000 matching
cross-build hashes and ten repeats. The package passed 27 checks over 1,795
ticks: purchases, refund, rejection, two spawns, selection/movement and restart.
The independent audit conserves 4,000 salvage across 10,912 swept unit rows and
100 construction/200 production increments; Debug plus ten Release replays
match all client hashes. Saturated queues/population and eight blocked exits
have bounded C++ fixture evidence, not packaged coverage. Existing crowd,
replay-negative, 22 headless/six rendered network, and packaged combat/economy
regressions pass. Concurrent timing is diagnostic only. TESTING.md records
commands, artifact paths and measured limitations.

Primary and critic inspected package PNGs. The critic accepts this bounded
capability, rejects full-match/AAA/shipping claims, and retains blockout cubes,
worker reuse and overlapping labels as visual debt. An isolated 89.6-second
movie passes its own 1,791-tick audit and Debug plus ten Release replays; sampled
frame review is retained, with no continuous-playback or animation-quality claim.
The first encoding run exceeded its helper watchdog and remains as failed
evidence; only the movie encoding watchdog changed, not gameplay budgets.
Next: economic AI using Gather/Build/Train/AttackMove plus anchor combat,
victory/defeat and restart; then flux/technology/fog/setup and complete matches.
Queued movement/targeting, economy networking, dense-crowd progress, reference
frame/response budgets, content/art/audio and shipping gates remain. No COMPLETE.md.

## 2026-09-26 09:49 America/Los_Angeles - playable economy increment

Baseline dev ad59512 with existing user-owned roadmap, progress and last-run
priority edits preserved. STOP/COMPLETE and prior marker absent; exclusively
acquired marker for task 01a0de9e-d52e-7432-9cf2-6a6c2b11936d. Current gameplay-first
roadmap supersedes older crowd-research next steps. Goals: canonical workers,
salvage gather/return and paid construction; playable default offline controls,
costs and progress; packaged InputEvent/replay evidence and independent review.
Simulation and client specialists own separate files; primary owns bridge,
tools, builds, integration and Git. Production/economic AI/full matches and
existing scale/performance/shipping gates remain open.

The first playable economy is now implemented: default offline play begins
with anchors, three workers each side and finite salvage deposits. Workers
mine/carry/return through canonical commands; players can spend100 salvage on a
blocking Foundry, stop/resume construction without repayment and restart.
HUD shows costs, cargo, bank, placement/result feedback and construction.
--skirmish retains the old combat trial. Economic state remains standalone
integer C++/protocol6; network sessions still run the existing combat scenario.
Foundries do not yet produce units and the opposite outpost is passive.

Independent review found/fixed occupied service-slot recovery, stale selection
readouts and unaffordable green placement previews. First runtime funding
window was too short (91salvage at779); retained failure and extended fixture,
without changing game speed/costs. Final Debug/Release8/8 suites, replay/alias
checks and2000cross-build hashes+10repeats pass. Packaged25checks/1045ticks pass;
all client hashes replay Debug+10Release, with6276independently swept worker rows,
4000salvage conserved and100construction increments.17crowd fixtures/20runs pass.
Headless22 and rendered6 actual-process network regressions pass; rendered80ms
executionp95=141.754/150.161ms still fails150ms on one peer. Timings are sparse
and concurrent, no new performance acceptance. Detailed commands and paths in
TESTING.md and .voidfront-agent/review-economy-2026-09-26.md.

Package: artifacts/package/Voidfront.exe. Primary/critic inspected fresh PNGs:
resources/progress are legible but label/healthbar overlap and blockout art persist.
A52.3second1600x90060fps packaged movie and sampled contact sheet are retained;
its separate input stream also matches Debug and ten Release replays. This is
sampled-state review, not continuous playback or human/animation acceptance.
Next implement resource-funded unit production, queues and population limits,
then economic AI/anchor victory. Full small matches, flux/tech/fog, production
art/audio, dense crowd progress, reference budgets and shipping remain open.
No COMPLETE.md. Preserve the earlier user-owned roadmap/last-run/progress edits.

## 2026-09-26 - user-directed gameplay priority change

The active roadmap now prioritizes a complete small RTS match. Its current
priority section supersedes the movement-first next steps in older checkpoints,
reviews and handoffs. Next deliver packaged worker harvesting, resource
accounting and construction of a production structure, then production,
economic AI, anchor victory/restart, flux, technology, fog and match setup.
Every implementation checkpoint should add a playable capability and record
actual package evidence. Fix movement defects that block that small match;
defer unrelated dense-stream solver work and large-scale optimization until
the gameplay loop works. Preserve all final SPEC scope, budgets and gates.

Documentation change only: no simulation, assets or package changed, and no
new build, gameplay or test acceptance is claimed. Previous failed crowd and
performance evidence remains valid. The weekly development chat was idle and
no run marker or STOP existed before this edit on dev. The roadmap and this
handoff are the current sequencing authority for the next development run.

## 2026-09-26 08:42 America/Los_Angeles - cooperative movement pass

Baseline clean dev ff96df8; STOP, COMPLETE and prior marker absent. Acquired
run marker exclusively for task 01a0de62-2496-7fa3-8121-488995b713df. Resume the
existing game and failed 500-unit crossing. This run targets explicit follower
dependencies and cooperative ordering rather than another portal-offset variant.
Separate simulation, regression and independent-review agents have disjoint
file ownership; the primary retains builds, integration and all Git operations.
Keep exact goals, full swept clearance, Stop/Hold/firing semantics and unchanged
4,000-tick/all-arrivals acceptance. No quality or performance gate is relaxed.

Implemented bounded atomic following for unfinished Move units after ordinary
movement/combat. Exact relative sweeps allow tangent followers to advance with
their leaders; Stop/Hold, firing and previously moved units remain immutable.
The search has fixed 32-member, 16-root and 2,048-candidate limits, rollback and
full transaction revalidation. Successful retries preserve their pre-search
maneuver instead of a speculative newly installed detour. Compatibility version
5 rejects older VFR1 recordings that have no content fingerprint; command and
transport wire layouts are unchanged.

Fresh frozen-baseline binaries fail both six-unit tangent convoy fixtures. The
candidate passes them with exact 32-coordinate-unit movement on every one of
16 ticks. Seventeen default fixtures now cover both directions, blocked leaders,
Stop/Hold and mid-convoy retargeting. Integrated Debug/Release pass 7/7 CTest,
replay/output-alias rejection, 2,000 cross-build hashes and ten repeated replays.
Independent 30,254-row small-crowd audit passes 20 runs and rejects 22 mutations;
51 static-route fixtures pass ten repeats per configuration with zero observed
reference excess. Full scale, network and packaged runtime verification is complete (see TESTING).

The optional reversed-goal fixture remains failed: final source reaches 5/6
goals, leaving unit 2 at (2448,2928), goal (2304,2944). Independent static geometry
confirms a clear vertical alignment then horizontal approach with all neighbors
stationary. This is a next-policy reproducer, not executed alternate-path proof.
No dense-stream, full-match, production, responsiveness or shipping gate passes
from the convoy repair. The previous package is preserved separately.

Final broad verification passes all eight scale cases for safety/replay equality
(11,202,800 swept rows, 96 executions), all 22 headless transport cases and all
six rendered-client functional cases. All 88 Release scale observations meet
numeric percentile/memory limits, retaining a 21.2734 ms maximum spike. All six
noncombat scale cases remain at zero arrivals. Final 500-unit crossing p95/p99
is 2.7471/3.0667 ms versus fresh baseline 1.6006/1.9193 ms; following adds cost.

Packaged controls, single-unit paths, crowd Stop/resume and 700-tick 500-unit
inputs pass independent replay/sweep checks. Fresh video is 20.016667 seconds,
1600x900 at 60 fps; primary and critic inspect actual screenshots and ten sampled
contact frames. Visual debt and human-play limits remain explicit. Scripted
frame p99 is 17.002/118.716 ms for 12/500 units; at 80 ms RTT client execution p95
is 200.337/133.904 ms, so one peer misses 150 ms. These are retained failures,
not shipping acceptance. No new ordinary-profile/reference-hardware or physical
network/full-match proof. Previous presentation profiles remain separately dated.

Source `704e293` is committed and pushed to origin/dev. Final review/evidence
metadata and precise next goal-alignment reproducer are in the current handoff.
No COMPLETE.md; continue the existing game on the next scheduled run.

## 2026-09-26 01:10 America/Los_Angeles - opposing-stream movement pass

User requested another development pass. Baseline clean dev76507b7; STOP,
COMPLETE and prior marker absent. Exclusively acquired this task's run marker.
Unchanged 500-unit/4,000-tick crossing reproduces zero exact-goal arrivals.
Target: prevent the terrain-gap front from compressing into a permanent pocket,
using geometry-derived retained passing lanes or purposeful decompression;
retain exact canonical goals, Stop/Hold/firing and swept clearance. Independent
implementation, regression and critic agents own separate files. Full scale,
Debug/Release replay, actual package and network preservation remain required
before accepting a simulation change. No gates or budgets are weakened.

Six implemented portal-routing candidates were compiled and exercised on the
unchanged 500-unit/4,000-tick crossing. Exact arrivals were 25, 0, 12, 49, 84,
and 72; all were rejected. Distributed approaches and retained passing halves
moved many units through the ridge, but shared exit points, waypoint reversals,
and final formation conflicts produced permanent queues. The independent critic
rejected the movement change. Authoritative source is restored byte-for-byte;
protocol, content identity, gameplay and the prior packaged build stay unchanged.

The retained increment adds five bounded regression fixtures (short disjoint
orders, firing before a target leaves range, opposed Stop/Hold with retarget,
and outer-channel eligibility), an exact relative-sweep C++ oracle, and matching
Python evidence-corruption checks. Headless metrics expose final route/cache,
next waypoint and detour state to diagnose pending goals. The rejected probe-6
patch, source snapshots, raw replay/timing outputs and independent review are
preserved; this is useful diagnostic/test work, not a crowd fix.

Verification: integrated Debug/Release 7/7 CTest each; malformed replay and
output-alias preservation, 2,000 cross-build hashes and ten repeated playback
runs pass. Twelve small fixtures pass 20 runs with 17,630 independently audited
rows and 17 rejected evidence mutations. The restored 500-unit crossing passes
2,000,500 swept-ledger rows, Debug plus ten Release playbacks and an exact
4,000-hash comparison to baseline, while still recording 0/500 arrivals. Step
p95/p99/max is 1.7505/1.9971/2.4291 ms in the Release record; stationary queues
are not performance acceptance. See TESTING for artifact paths and limits.
No new package, visual inspection, human play or separate-process network suite
was performed this pass; prior package PCK and DLL hashes are unchanged.

Checkpoint `8b4b463` is committed and pushed to origin/dev. The independent
review accepts the tests/diagnostics increment and rejects every movement
candidate. `.voidfront-agent/last-run.json` distinguishes current headless
evidence from the retained September 25 package and presentation captures.

Exact next movement step: bounded cooperative entry and exit ordering with
follower dependencies and valid longitudinal slots, including final formation
redistribution. Do not repeat fixed merge/exit offsets or arbitrary delay tweaks.
Keep the original 500 arrivals, full swept safety and deterministic work budgets.

## 2026-09-25 17:19 America/Los_Angeles - controlled presentation cost

Baseline: clean dev 99d7aa9, STOP/COMPLETE/prior marker absent. Exclusively
acquired run marker for task 01a0db15-05aa-70c0-a197-a20eb5d3aa51.
Target: isolate animation/skeleton/render work using controlled identical-state
measurements, then integrate a justified presentation optimization and verify
packaged controls and deterministic regressions. Separate implementation,
profiling and independent evidence-review agents own non-overlapping files.
Dense crossing, full economy/AI matches, production content and shipping remain
open. Existing frame and simulation budgets remain unchanged.

Added controlled fixed-state pose-refresh/frozen profiling, retained-package
selection, exact pose/static geometry checks and independent paired verification.
The first native-DLL-mismatched implementation comparison was correctly rejected;
fresh A/B/B/A captures use identical final native binaries and retained baseline
PCK. The manual pose-resubmission diagnostic exposes substantial downstream cost,
but does not isolate ordinary animation, skeleton CPU or GPU work.

Static terrain/grid boxes now batch by exact dimensions/material/center chunk,
preserving all 1,090 expanded boxes and their transforms/materials. Scene nodes
fall 4,608 -> 3,781; standard controlled draw calls fall 4,393 -> 4,164. Both
strict paired runs have lower batched tails, but baseline drift prevents a
general speedup claim. Overview screenshots are identical; strict standard
before/after screenshots differ by only 20 walker-region pixels. Independent
review accepts this bounded scene/submission improvement, not quality or shipping.

Debug/Release 7/7 CTest, malformed replay/alias checks, 2,000 cross-build hashes
and ten repeats pass. Final packaged 500-unit controls pass 23 checks; all 700
tick hashes match Debug and ten Release replays, and 350,500 swept rows pass the
independent oracle. Default controls/combat/restart retains hash 1b35fbb0222cbc7b.
All six rendered separate-process network cases, opposite-build recordings and
ten clean replays pass with final package fingerprints unchanged.
All 16 retained profiles and comparison corruption checks pass; eight malformed
profile option combinations reject before match setup. See TESTING.md and the
dated review for exact commands, artifacts and limits.

Ordinary final frame p99 is 17.336/27.531/137.834 ms for 12/200/500 units; the
16.67 ms gate remains unmet. Differing simulation windows and uncontrolled host
scheduling prevent causal ordinary-play before/after attribution. No new movie,
human responsiveness, production art, physical network or full-match acceptance.

Next: purposeful backward crowd decompression with a retained passing side on
the unchanged dense opposing-stream fixture, preserving Stop/Hold/firing and
swept safety. Use engine-side profiling for actual advancing animation/render
cost before another performance optimization. Full economy/AI and content scope
remain prerequisites to shipping; no COMPLETE.md.

Published source checkpoint: c2b93d1 is pushed to origin/dev. The verified
package remains artifacts/package/Voidfront.exe. Weekly development stays active;
all remaining scope and failed gates are retained in this handoff.

## 2026-09-20 America/Los_Angeles - ordinary-play presentation profiling

Baseline: clean dev 900be2e; STOP, COMPLETE and prior run marker absent.
Exclusively acquired marker for task 01a0c032-253b-7af1-adc2-79f6c4cb00fd.
This run targets the demonstrated frame-interval failure: establish bounded,
opt-in ordinary-play stage measurements without smoke fixture/capture work in
the measured interval, then address measured presentation overhead and preserve
packaged controls/replay/network behavior. Independent tooling and evidence
review agents own separate files. Dense opposing-stream progress and all full
match, production and shipping requirements remain open. Budgets are unchanged.

Added opt-in ordinary offline profiling with separate bridge, inclusive snapshot,
actor-presentation, HUD process/draw and main callback timings. Raw warmup and
measurement rows retain focus, camera, catch-up ticks, state hashes and engine
counters; screenshots occur after measurement. The helper fingerprints the
payload before launch and rejects stale artifact paths. Independent review caught
console-wrapper CPU/RSS attribution; host metrics now require runtime PID equality,
and the watchdog kills the owned process tree. An independent verifier recomputes
statistics/accounting and rejects ten evidence corruptions per report.

Measured HUD work justified batching static minimap cells and checking health-bar
eligibility before projection. The sampled 500-unit HUD p95 fell from 6.097 ms to
4.573 ms (final package repeat 4.501 ms); 24,206 compared static minimap pixels
are unchanged. This reduces CPU submission work, not measured GPU draw calls.
Final ordinary 200/500 frame p95/p99 are 19.787/20.400 and 61.222/63.897 ms on
this development host. The frame gate still fails. Fixed-frame runs cover
different simulation intervals; neither causally matched full-frame speedup nor
GPU/animation attribution is claimed. All measured frames reported focus, but
the hidden-launch flag plus engine focus is not proof of foreground human play.

Integrated Debug/Release 7/7 CTest, malformed replay/output-alias checks,
2,000 cross-build hashes and ten repeats pass. Final packaged 500-unit controls
pass 23 checks; all 700 input-derived hashes match Debug plus ten Release replays,
and the independent oracle audits 350,500 swept unit rows. Default offline
400-tick controls/combat/restart passes with unchanged hash 1b35fbb0222cbc7b.
All six final rendered two-process network cases, opposite-build recordings and
ten clean repeats pass with matching package fingerprints.
Primary and critic inspect final ordinary and selected-army screenshots. Full
commands, raw results and limitations are in TESTING.md and the dated review.

Next: isolate animation/skeleton/render work with controlled, identical-state
measurements; retain the failed dense crossing fixture for purposeful backward
decompression with a retained passing side. Crowd progress, complete economy/AI,
production content, physical networking and shipping gates remain open.

Published source checkpoint: e404e21 is pushed to origin/dev. The verified
package remains artifacts/package/Voidfront.exe. Weekly development stays active;
no COMPLETE.md and no shipping claim. Final metadata preserves prior separately
dated movement evidence.

## 2026-09-13 12:02 America/Los_Angeles - weekly crowd recovery

Baseline: dev 8e557d6 with interrupted staged scale/control-group changes. Codex
verified the prior marker owner inactive with an interrupted turn; reclaimed the
marker exclusively. STOP and COMPLETE are absent. Preserve the pending work.

Revalidated and published the interrupted scale/control-group increment as
de74df7. Fresh integrated Debug/Release builds pass 7/7 CTest each, malformed
replay/alias checks, 2,000 cross-build hashes and ten repeats; both configurations
also pass the scale-input adversarial suite. Pins remain unchanged.

Two new recovery experiments were rejected and removed. Early right-hand bias
and bounded co-translation both produced zero arrivals in the unchanged
500-unit/4,000-tick crossing case. The latter passed all 2,000,500 swept ledger
rows but merely created lateral oscillation. Independent final-snapshot analysis
found many legal small lateral actions; increasing the component cap alone is
not justified. The next movement attempt needs purposeful backward decompression
and a retained passing side. Exact evidence and the firing-eligibility finding
are in .voidfront-agent/review-crowd-recovery-2026-09-13.md. Neither experiment
remains in the simulation or changes its compatibility identity.

The existing 128x128 Sim scenario is now accessible in the offline client using
--scale128 and --units-per-team. Snapshot dimensions drive terrain, camera/order
bounds and the minimap; restart preserves map and population. Canonical bridge
validation is map-aware and a validated scale reset cannot replace an active
network session. Existing Foundry/network setup remains the default. Scale
health bars shrink with overview zoom and show selected or damaged units.

New real InputEvent captures exercise 200/500 rendered actors, F2/control groups,
far-map orders, first-tick Stop, resume and reset. Recorded commands reconstruct
VFR3 replays and every tick hash is checked in Debug plus ten Release repeats;
the independent geometry oracle audits replayed full ledgers. Initial captures
exposed severe frame-interval and readability failures; final package verification
is recorded in TESTING.md. These are one-sided diagnostic movement fixtures,
not the opposing-stream gate, complete matches or reference performance proof.

Next: profile ordinary large-map presentation separately from capture/fixture
overhead (snapshot conversion, skeletons, draw calls and HUD), and implement
purposeful crowd decompression against the unchanged crossing fixture. Economy,
AI progression, content, physical networking and shipping gates remain open.

Published source checkpoint: 9a284e0 is pushed to origin/dev. Final package
preserves all six rendered-client network cases, default offline combat/restart,
single-unit route and small-crowd regression. The initial publication review
rejected the unverified destination; repository visibility/admin access was
verified and the explicitly authorized push then succeeded. No COMPLETE.md;
weekly development remains active.


## 2026-09-11 - actual scale scenarios and control groups

Added an authoritative 128x128 terrain map, map-aware canonical admission and
VFR3 replay setup, preserving the default Foundry map. Simulation compatibility
is now 4; command wire layout 1 and transport protocol 2 are unchanged. Group
destination assignment enumerates distance rings with the original row-major
ties, verified against an independent exhaustive reference. No engine callbacks,
floating point or clocks enter authoritative state.

Eight 4,000-tick scenarios cover 200/500 units, crossing groups, repeated orders,
Stop/resume blockers and combat AI. Across 96 executions, all 384,000 tick hashes
match their corresponding recorded inputs across Debug/Release and ten Release
repeats. The independent sweep/command oracle checks 11,202,800 unit rows. All
Release record/replay p95/p99 and process-memory observations meet the numeric
budgets on this development host; maxima and raw samples remain recorded.
**Crowd progress fails:** all six traffic scenarios finish with zero arrivals
and every unit alive. Long stationary tails make timing insufficient evidence
of useful movement. The 200-unit combat ends with ten survivors; 500-unit combat
remains ongoing with 48 survivors at tick 4,000. This is not full RTS acceptance.

Three approaches to dense crowd recovery were investigated and rejected after
failing the retained crossing fixture. None remains in the shipped simulation.
The exact mutual-blocking evidence and continuation are in
`.voidfront-agent/crowd-failure-2026-09-12.md`; compact verified case results are
in `.voidfront-agent/scale-results-2026-09-12.json`. The first scale batch was
interrupted after five complete cases; a separate three-case retry completes
coverage. Its partial original sixth case is excluded.

Control groups 0-9 now support save, recall and additive membership/selection.
Groups filter dead, foreign, missing and duplicate IDs and clear on restart.
Stop/Hold feedback appears at the selected actors' center. Source and actual
exported-package InputEvent tests pass 16/17 checks, including an independently
identified combat casualty and reset. Primary and independent critic inspected
the final 1920x1080 screenshot; all shortcut rows fit. These are automated
presentation checks, not human responsiveness or production visual acceptance.

Integrated Debug/Release builds pass 7/7 CTest each, legacy replay checks and
cross-build/repeated hashes. New replay/alias and adversarial ledger tests pass
in both configurations. Packaged crowd, single-unit routes and offline
combat/restart regressions pass. Final transport passes all 22 headless and six
rendered-client cases; the full static-route suite passes 51 fixtures x10/build
with zero observed route excess. Current fingerprints match the evidence.
Exact results and limitations are recorded in TESTING.md.

Next: coordinated yielding or preventative avoidance for the unchanged dense
crossing fixture, preserving swept clearance, Stop/Hold and bounded work. Then
continue queued/context orders and the gather/build/produce/tech/fog complete
match milestone. Dynamic construction, per-command response, physical networks,
reference hardware, full content and shipping gates remain open. No COMPLETE.md.

## 2026-09-11 - bounded local detours and packaged crowd evidence

Final transport preservation passes and was independently audited: all22
headless1000-tick cases and all6 rendered-client cases, with complete applied
recordings, cross-build replay, repeated hashes and matching binary fingerprints.
Client evidence is the fresh detour-client-network-retry-2026-09-12 folder; the
first client attempt was interrupted and remains inconclusive. Strict20 Hz,
physical networks and full matches are still unaccepted. See TESTING.md for
measured latency, exact paths and the review's limits.

Continued after the verified broadphase checkpoint d962f6b. Canonical fixtures
reproduced stationary-blocker/chain and opposing-swap locks. Units now retain
bounded local detours with integer costs, a right-hand tie preference, current
swept clearance and immediate Stop/retarget. Independent review found and fixed
pursuit resetting avoidance and stale global routes after maneuver abandonment.
Compatibility version3 rejects older movement recordings; network wire layouts
and pinned engine/art sources remain unchanged.

Final Debug/Release 6/6 CTest, replay/alias checks, cross-build traces and ten
repeats pass. Seven crowd fixtures x10/configuration have identical complete
ledgers; the independent verifier rejects12 corruptions. The unchanged static
navigator passed51 fixtures x10/config before the allocation-only refinement.
Its source remains unchanged; that suite's binary fingerprints are explicitly
dated to the earlier build. All sources/evidence limits are recorded in TESTING.md.

Detour cost initially left500-unit p95 at4.303 ms. Contiguous spatial entries and
shared scratch buffers preserve both2,000-tick traces and reduce the final
current-map active p95/p99 to0.924/1.097 ms (200) and3.548/3.858 ms (500). The200-unit
skirmish reaches winner0 at1363 ticks;500 remains ongoing at2000. This does not
pass the required128x128 or general crowd-progress gate.

Actual packaged InputEvents complete a two-unit swap, stationary chain, immediate
Stop and resume. Independent normal/movie ledgers each verify all4800 unit rows,
five orders, nine stationary Stop ticks and eight adversarial corruptions. Normal
swap/chain arrival ticks32/113; movie31/112 because input dispatch is independently
generated. Existing packaged single-unit movement and controls/combat/restart
regressions pass. Movie: artifacts/packaged-crowd-2026-09-12.mp4. Root and critic
inspected actual screenshots and contact frames; no animation smoothness or
human-play acceptance. Review: .voidfront-agent/review-crowds-2026-09-12.md.

Next movement work is explicit choke/opposing-stream progress and actual128x128
Sim scenarios with group/repeated orders and replanning. The predeclared scale
contract is .voidfront-agent/scale-contract.md. Full economy/AI, controls, complete
matches, production content and shipping remain open; no COMPLETE.md.

## 2026-09-11 - continued roadmap: spatial broadphase

Baseline: clean dev ed38877, STOP and run marker absent. Exclusively acquired
this task's run marker. Preserved the existing game, pinned tools and all gates.
Reproduced the 500-unit performance defect before editing: current small-map
2,000-tick p95/p99 15.259/16.373 ms (200 units 2.440/2.933 ms).

Replaced full collision/target scans with a tick-start spatial index, conservative
sweep/query expansion and sorted stable IDs. Integrated Debug/Release 5/5 CTest,
malformed replay/output-alias regressions, cross-build traces and ten repeats
pass. The amended boundary test was additionally rebuilt and passed in Debug.
Both 200/500-unit 2,000-tick traces match the unmodified baseline byte for byte.
Isolated post-change p95/p99: 0.965/1.532 ms and 3.898/5.240 ms respectively.
This is a measured optimization on the existing 32x24 map, not representative
128x128, dynamic progress, packaged gameplay or shipping acceptance. Both large
battles remain ongoing at tick 2,000. Next: blocker and opposing-swap progress.

## 2026-09-03 19:39 America/Los_Angeles â€” first development run

Baseline: empty checkout, no existing implementation, STOP or completion marker. Initialized local Git on dev. No development remote is configured. Verified Godot 4.7.2.stable.official.ed1daf0bf, matching template directory, MSVC VS2022 Professional and Blender 5.1.2. Hardware queries via CIM were denied; CPU registry reports Ryzen 7 3700X, GPU/RAM remain unverified.

Concrete goals: (1) independent fixed-tick C++ simulation with canonical command/replay tests; (2) Godot C++ bridge and controllable 3D skirmish; (3) original Blender walker with baked animations, import/export and actual packaged runtime evidence. Full lockstep transport, complete economy, advanced pathing and production content are later milestones, not claims for this run.

First increment: independent C++ simulation now supports canonical bounded commands, integer grid movement/reservations, group destination assignment, immediate Stop/Hold, attack-move/combat, deterministic skirmish AI and explicit state hashes. Standalone MSVC Debug/Release tests pass. 2,000-tick traces match across configurations and ten Release repeats (SHA256 B5FBB540C91632A5FDF71952A3E8C6B315526AC3C500FE5F7E171C2ACECFD1B1). Independent critic found receipt-time dead-unit rejection; fixed with early/late future-command regression. See sim/README.md for exact limitations and preliminary timings. No network transport or full economy exists.

Original Blender walker created and structurally validated: editable source, reproducible generator/export, 15 bones, five baked clips, five material surfaces, 8,888 triangles. Runtime inspection is pending client integration.

Integrated Debug C++ bridge now compiles and its sim tests pass. godot-cpp API profile requires OS in addition to RefCounted for upstream print_string.cpp. This host needs PATH/Path normalization and single MSBuild node; scripts encode both. Client runtime/export work is in progress. Detailed results and exact continuation will be recorded before the run marker is released.

## 2026-09-03 20:10 America/Los_Angeles â€” packaged foundation checkpoint

Landed a controllable 3D six-versus-six skirmish: click/drag/Shift selection, F2 army select, right-click Move, A+click AttackMove, immediate S/H Stop/Hold, camera pan/zoom, team health bars, minimap, projectile feedback, unit deaths, outcome display and restart. Godot interpolates integer simulation snapshots; no Godot navigation or physics determines movement/combat. Enemy uses the same canonical simulation command interface. This combat bot is not a complete RTS AI.

Pinned Godot 4.7.2/template binary hashes and godot-cpp SHA/API now verified in a running Release package. Editable Blender source and GLB integrate with five clips. All source build/import/export/capture steps are scripted. The package and play instructions are at `C:\dev\voidfront\artifacts\package\Voidfront.exe` and `PLAY.md`. Engine console/editor paths and tool pins remain in tools/toolchain.json. No development remote exists; checkpoints have local Git protection only.

Added persistent VFR1 canonical-input recording/playback, bounds/compatibility checks and a first-divergence trace comparison tool. `tools/verify.ps1` passes integrated MSVC Debug/Release CTest, distinct record/playback invocations, fifteen malformed replay fixtures per configuration, cross-configuration 2,000-tick equality and ten repeat traces. Saved inputs/hash traces are in artifacts/determinism. These are file replays; no network transport exists yet.

Final `tools/capture.ps1 -Packaged -Name packaged-smoke -Ticks 400` passes click, drag, movement, stop without drift, attack-move, combat, imported/requested animation clips and restart. End hash b559cd93ea152fc0. Normal capture wall-clock frame interval p95/p99 17.075/17.503 ms; bridge step p95/p99 0.046/0.084 ms; resident peak 231,268,352 bytes. Twelve-unit test only; frame p99 misses the 16.67 ms target. Test machine is Ryzen7 3700X/RTX2070 SUPER/~64GB, not the reference target. Headless 200/500-unit results and measurement caveats are in TESTING.md. No budget was weakened.

Recorded a 20.033-second, 1202-frame animation movie, converted to artifacts/packaged-animation.mp4 and inspected extracted walk/combat/overview sequences. Movie writer resolution is 1600x900; screenshots are 1920x1080. Basic limb motion, orientation and subdued wrecks are visible without obvious detached limbs; attack recoil, hit response, complete death collapse and animation transitions need closer inspection. Encoding-distorted movie timings are excluded from performance evidence.

Critics: independent simulation reviewer found receipt-time dead-unit admission and weak smoke assertions; both fixed and re-reviewed. Independent visual reviewer found washed-out terrain, confusing corpses, poor outcome contrast and unbounded telemetry; fixed and screenshots re-reviewed. Runtime testing additionally found synthetic input stretch/dispatch mistakes and GLES3 material lifetime errors on restart; coordinate/event assertions and cached materials fixed them. Final logs contain only the known sandbox root-certificate-store diagnostic. Reports live in .voidfront-agent/review-{simulation,visual}-2026-09-03.md. Official SC2 comparison media was inaccessible; no direct side-by-side approval is claimed.

Remaining gaps: actual lockstep/network impairment tests, executed-state/content checksums, full economy/building/tech/fog, complete AI/1v1 matches, queued commands/control groups/enemy context targeting, scalable crowd/dynamic blocker pathing, manual input-latency evidence, production terrain/art/animation/audio/VFX/UI, reference hardware profiling and balance. Unit surfaces/selection rings still overbright. This is an early playable foundation, not AAA or completion evidence; no COMPLETE.md created.

**Exact next step:** introduce deterministic per-player tick frames and an executed-state checksum distinct from receive buffers. Run two separate Windows processes through actual transport, stall on missing frames, reject incompatible content/protocol, report timeout/desync and replay the resulting match trace. Add controlled latency/jitter/loss validation before attaching network play to the Godot client. Then extend the same command stream to economy and construction. Keep the existing skirmish working and preserve all source/art/evidence.

## 2026-09-03 21:37 America/Los_Angeles - network foundation run

Baseline: clean dev at a64808d, previous run marker released, STOP/COMPLETE absent. Origin is now configured at https://github.com/shoejunk/voidfront.git and dev tracks origin/dev; verify remote before pushing. Existing skirmish and all evidence are preserved.

Concrete goals: closed per-player tick frames with receive-independent executed-state hashes; actual separate Windows peer processes using bounded transport and compatibility/desync/disconnect diagnostics; deterministic latency/jitter/loss harness, cross-configuration replay evidence and independent code/evidence review. Client network UI and 30-minute complete matches remain subsequent gates.


## 2026-09-06 10:22 America/Los_Angeles - recover network validation

Baseline: clean dev at 96e56a9. Prior task 01a06ab2-5cf4-7653-b5be-d30a8a59d8db is verified idle with a usage-limit failure; reclaimed its run marker exclusively. STOP/COMPLETE absent. Network implementation was saved but the verification handoff is unfinished.

Goals: build the preserved closed-frame/UDP implementation in Debug and Release, run actual separate-process impairment and replay tests, fix demonstrated failures, independently review source and executed evidence, and publish a clean recoverable checkpoint. No client networking or full-match claim is implied.

First saved increment, 24b4842: independent reviewer found that the headless trace path could alias a replay/record through a hard link or Windows case variant. Disposable pre-fix regression reproduced accepted replay/hardlink output; source now checks filesystem identity and Windows case before opening files. Seven preservation cases pass in each configuration (exact/hardlink/case for replay and record, plus nonexistent case-aliased record outputs). Full integrated MSVC Debug/Release builds, 2/2 CTest each, fifteen malformed replays per configuration, 2,000-tick cross-configuration comparison and ten repeated replays pass. Evidence: artifacts/output-aliases-before.log and artifacts/replay-alias-verification-2026-09-06.log.

Network foundation now has executed evidence: eleven separate-process UDP cases pass after fixing the Python relay's fatal handling of Windows connection-reset notifications. Clean Debug/Release, mixed 80/160 ms RTT with 20 ms jitter and 1% loss run 1,000 ticks each; all traces and opposite-configuration replays agree, as do ten repeated playbacks. Forced terminal loss, missing frame/ACK, incompatible setup, desync and disconnect pass; failed 25-tick prefixes replay. Final evidence is isolated at artifacts/network-verified-2026-09-06/summary.json with per-case PIDs, reports, actual impairments, recordings/traces and executable fingerprints. Random drops: 155 at 80 ms, 207 at 160 ms. Detailed commands/results and trace SHA256 are in TESTING.md. Default future runs now create unique evidence directories, explicit reused paths reject, and case failures print immediately instead of waiting silently behind other workers.

Packaged local smoke also passes (artifacts/packaged-network-regression.json): existing selection/move/stop/combat/restart and hash b559cd93ea152fc0 preserved. Both screenshots actually inspected by primary and independent runtime critic. Current twelve-unit observations: frame interval p95/p99 3.036/3.611 ms, bridge-only advance 0.036/0.056 ms, resident peak 235,040,768 bytes. Different presentation/scheduling conditions prevent an optimization claim; representative battle and input-latency evidence remain missing. Independent network/runtime reports are .voidfront-agent/review-{network,runtime}-2026-09-06.md. Visual debt includes overbright walkers, crowded selection cues, blockout terrain and ambiguous defeat text; no new visual or shipping approval.

**Exact next step:** replace the network harness's stop-and-wait turn exchange with scheduled input delay and a bounded pipeline, decoupling future commands from tick-tagged lagged executed-state checksums. Preserve this suite and demonstrate sustained 20 Hz plus actual response timing at 80/160 ms RTT before attaching a nonblocking session to two packaged Godot clients. Current 1,000-tick cases take 143.52/220.83 seconds at 80/160 ms, so playable network timing remains unmet. Complete economy/AI, 30-minute matches, scalable pathing, production content/performance and shipping gates are still open. No COMPLETE.md; automation remains active.

Published checkpoints: 24b4842 (replay alias protection) and 6e6a201 (reviewed network verification/handoff) are pushed to origin/dev. Final metadata records that source checkpoint; run marker is released after a clean handoff commit. Automation remains active.

## 2026-09-06 - user playtest requirement: any-angle pathfinding

User reported rigid orthogonal movement and explicitly required any-angle movement with fast, efficient, optimal or near-optimal paths while leaving the strategy open. Roadmap now makes this a required part of the complete-small-match milestone before production content expansion. SPEC distinguishes the temporary grid prototype from the required final behavior. Acceptance includes independent shortest-path comparisons with a declared quality tolerance, existing performance/response budgets, deterministic group replanning, robust crowd movement and packaged playtest evidence. Documentation change only; current game movement is unchanged and no algorithm has been selected.

## 2026-09-06 11:47 America/Los_Angeles - pipelined lockstep run

Baseline: clean dev at c40d9cd, STOP/COMPLETE and prior run marker absent. Prior automation task is idle; exclusively acquired this task's marker. Preserve the user's any-angle pathfinding requirements and the existing local skirmish.

Goals: replace stop-and-wait input exchange with a bounded scheduled pipeline and independently tagged executed-state checksums; measure 20 Hz pacing and generated-command-to-execution delay under 80/160 ms RTT with jitter/loss; preserve negative protocol, missing-data, disconnect, terminal-confirmation and replay evidence. Independent source/evidence review is required before checkpoint. Client networking, manual input latency, complete matches and pathfinding remain open.

First pipeline increment verified: protocol 2 future input frames, independent executed-state checksum exchange, bounded 16-state verification lag, ACK-independent advancement, applied-prefix replay preservation and detailed timing evidence. Integrated Debug/Release builds, CTest 2/2 each, legacy replay/alias regressions and packaged offline smoke pass. Initial process probe exposed a 16 Hz Windows timer problem; scoped timer resolution and absolute deadlines corrected clean pacing to approximately 20 Hz. The complete 15-case, 1,000-tick isolated suite passes protocol/replay checks at artifacts/pipeline-verified-2026-09-06/summary.json. The 80 ms RTT case still misses generated-command p95 (163.7463/131.9515 ms): source tick 0 includes initial buffer warmup. This is a saved functional checkpoint with an explicit timing gap, not client multiplayer acceptance. Next bounded correction in this run: establish initial-buffer readiness before accepting any canonical input, expose setup duration, and repeat the full suite without filtering or retiming samples.

Readiness correction verified: first input is now accepted only after both initial empty buffers have been received and local frames acknowledged. Setup remains visible; source-zero command samples are retained. Final 16-case isolated UDP suite passes at artifacts/pipeline-ready-verified-2026-09-06/summary.json, including held startup ACK, held frame/checksum, lost ACKs, terminal loss/desync, incompatible setup and disconnect. Four 1,000-tick profiles and ten repeat replays agree (trace SHA256 b4aac2b20ec6ec7ae028341a6488abbd00938e62a3e00b3d6f0c19561a8d0776). At 80 ms RTT with 20 ms jitter/1% loss, generated-command p95 is 102.558/101.880 ms and pace 19.99472/19.99979 Hz; 222 actual packets dropped. At 160 ms, pace remains 19.75528/19.76406 Hz, with 503/487 ms aggregate stalls and 399 actual drops. Targets are unchanged; human/client latency is still unmeasured.

Integrated Debug/Release builds and 2/2 CTest, legacy malformed replay/alias checks, 2,000-tick cross-configuration traces and ten repeats pass. Final net-only readiness changes were rebuilt/tested in both configurations. Packaged offline 400-tick smoke and unchanged b559cd93ea152fc0 hash pass; both current screenshots independently inspected. Frame interval p99 17.412 ms still misses 16.67 ms; bridge p95/p99 0.048/0.070 ms and resident peak 242,659,328 bytes are twelve-unit observations. Overbright walkers, blockout terrain, crowded selection and ambiguous defeat text remain. No new motion/manual/networked-client proof. Independent reports are .voidfront-agent/review-pipeline-2026-09-06.md and review-runtime-pipeline-2026-09-06.md; bounded evidence acceptance only.

**Exact next step:** test a larger agreed input delay for the 160 ms RTT profile against its own same-delay clean baseline, preserving 80 ms responsiveness and visible setup timing. Then extract the headless loop into a reusable nonblocking session adapter for two packaged Godot clients, with explicit readiness/stall/disconnect/outcome UI and true input-to-execution/display measurements. Preserve the required any-angle pathfinding milestone, all existing art/source, and all full-match/performance/shipping gates. No COMPLETE.md; the weekly automation remains active.

Published source checkpoints: 8e17ab9 (bounded pipeline and timer correction) and e86b375 (reviewed startup readiness and final evidence) are pushed to origin/dev. Final metadata records e86b375; the run marker is released after the clean handoff checkpoint.

## 2026-09-07 07:53 America/Los_Angeles - delay profiles and session extraction

Baseline: clean dev at 9f9bf17; STOP/COMPLETE and previous run marker absent. Exclusively acquired this task's marker. Preserve all prior simulation, any-angle requirements, client/art and evidence.

Goals: compare two- and four-tick input delays at 160 ms RTT against clean same-delay/configuration baselines while retaining the 80 ms response check; extract the proven transport into a bounded nonblocking session for subsequent client integration; build/test both configurations, rerun isolated UDP/replay fault checks and obtain independent source/evidence criticism. This run does not claim playable client multiplayer or human input latency.

Implementation: extracted `vf::net::Session` with nonblocking bounded polling, explicit lifecycle/status, canonical command provider, const simulation/statistics, cancellation and applied-frame access for replay prefixes. The CLI retains AI, timer resolution and evidence I/O. Direct API tests exercise independent command schedules/replays, one-step overdue polling, invalid providers, resource release and post-advance checksum-error prefixes. Integrated Debug/Release builds and 3/3 CTest per configuration pass, along with legacy replay/alias checks and cross-build/ten-repeat traces (artifacts/session-build-2026-09-07.log).

The independent critic identified incomplete proof of command timing coverage; the verifier now checks every applied local command against its timing event. All 32 prior and 12 frozen-baseline recordings pass, and deliberately missing/duplicate/reordered/wrong-sequence samples reject. The six-case pre-extraction study (artifacts/delay-baseline-2026-09-07/summary.json) retains matching clean controls and ten repeat traces per delay. At 160 ms RTT with jitter/loss, four ticks produce zero observed missing-data stalls and approximately 20 Hz versus two ticks' 18.81 Hz and 2.2 seconds of stalls, at the cost of approximately 201 ms generated-command p95. Strict 20 Hz, human response and all full-match/shipping gates remain unaccepted.

Final isolated extracted-session suite passes 22/22 cases (artifacts/session-verified-2026-09-07/summary.json): eight 1,000-tick clean/impaired profiles plus readiness, frame/checksum/ACK/terminal loss, mismatch/desync and disconnect regressions, including four-tick verification backpressure and disconnect. All same-delay traces match the frozen pre-extraction binaries, all positive recordings replay across configurations, ten repeats per delay agree, all 44 recordings have complete timing coverage, and failed nonzero prefixes replay. Both configurations pass 3/3 CTest. Independent source/evidence criticism is in .voidfront-agent/review-session-2026-09-07.md.

Final 80 ms RTT generated-command p95 is 101.490/101.364 ms; rates are 19.99569/19.99488 Hz with 7/8 ms stalls. At 160 ms, two ticks yield 19.73730/19.73503 Hz and 547/553 ms stalls; four ticks yield 19.99954/19.99935 Hz and zero stalls, with 201.292/201.416 ms command p95. The latter agrees closely with its four-tick clean control. Defaults remain two ticks; peers explicitly agree on the configured delay, and no automatic policy or strict target acceptance was added. Sparse AI measurements omit input queue residence/provider cost/human polling/display; no gameplay or source-optimization claim follows from between-run timing differences.

**Exact next step:** integrate `vf::net::Session` into two packaged Godot clients, preserving offline mode and showing connection/readiness/stall/disconnect/outcome state. Queue canonical inputs with their original timestamps, expose matching delay setup, and measure actual input-to-execution and visible feedback through that path. Keep the required any-angle movement milestone, complete economy/AI/matches, LAN/Internet/30-minute networking, production content and representative performance/shipping gates. No new packaged capture or manual/visual playtest was run; prior package remains an offline skirmish. No COMPLETE.md; automation remains active.

Published source checkpoint: `6b71a69` is pushed to origin/dev. Final metadata identifies that reviewed source commit, retains the explicitly dated offline package evidence, and records the next client integration step. The owned run marker is released after the clean handoff checkpoint.

## 2026-09-07 12:35 America/Los_Angeles - packaged network client run

Baseline: clean dev 49c220b, STOP/COMPLETE and prior marker absent; exclusively acquired this task's marker. Preserve offline skirmish, pinned tools, session/protocol and any-angle movement requirements.

Goals: attach the reusable session to two packaged loopback clients with role/delay/lifecycle feedback and bounded human-command queuing; verify actual event-to-execution/display timing, paired hash/replay agreement and client fault behavior; retain offline regression and independent source/runtime criticism. LAN/Internet, complete economic matches and production quality remain open.

Integrated the Session into the C++ bridge and rendered client: explicit player/port/session/delay options, own-army selection and orders, visible readiness/stall/error/final confirmation, safe active-match restart rejection and terminal return to offline. The bounded 64-command queue preserves original input timestamps through canonical scheduling, observed execution and first rendered interpolation. Applied-prefix recordings survive ordinary session errors; replay storage limits fail visibly. Normal-play telemetry is bounded. PLAY.md contains two-window launch instructions.

Integrated MSVC Debug/Release and 3/3 CTest each, legacy malformed replay/alias checks, 2,000-tick cross-configuration equality and ten repeats pass. Direct Godot bridge checks cover invalid ownership/options, pre-ready/terminal/tail rejection, 64 accepted queue slots plus overflow rejection, execution identities, socket reuse and offline reset. Package built with pinned Godot/templates/godot-cpp; Time added to the narrow API profile. Logs and reproduction commands are in TESTING.md.

Final six-case rendered-package suite passes at `artifacts/client-network-final-2026-09-07/summary.json`: clean/80/160 ms RTT, withheld frame, mismatched delay and disconnect. All positive pairs confirm 240 hashes; all nonzero recordings replay in both configurations; ten clean repeats match. Mismatch rejects at zero, disconnect retains matching 52/51-tick prefixes. The earlier failed harness assertion is retained and explained: one rejecting peer can leave the other reporting handshake timeout, with both at zero. No game/transport acceptance rule changed.

At 80 ms RTT/20 ms jitter/1% loss, the three synthetic commands per peer have event-to-observed-execution p95 133.749/133.874 ms and first-render p95 166.673/166.654 ms; marker feedback 16.604/16.599 ms. Actual drops 54. These are sparse software event samples, not human acceptance; strict pacing remains below 20 Hz. Four-tick160ms observations and all raw samples are retained without filtering or comparative optimization claims.

An additional 1,000-tick paired package run passes with matching winner1, all confirmed hashes, cross-configuration replay and ten repeats: `artifacts/client-network-combat-2026-09-07/summary.json`. Actual screenshots show player0 defeat/player1 victory. Offline400tick regression preserves hash `b559cd93ea152fc0` and restart. Frame p99 17.243 ms remains above16.67; bridge p95/p99 .044/.065 ms and resident242,016,256B are twelve-unit observations. Root and independent critic inspected current screenshots. No manual playtest, new movie, LAN/Internet, complete economy or shipping proof.

Independent source/evidence report: `.voidfront-agent/review-client-network-2026-09-07.md`. Existing overbright unit/ring surfaces, blockout terrain and crowded grid routing remain; Stop marker is still at map origin. Broad input phase/cadence, queued-during-stall and packaged post-advance desync faults, physical network endpoints, coordinated setup/restart and 30-minute/full-match evidence remain open.

**Exact next step:** begin the required any-angle movement milestone: define fixed-point unit-clearance fixtures, independent shortest-route reference and quantitative tolerance, then implement the first bounded arbitrary-heading movement increment with deterministic replay and packaged pathing evidence. Preserve this network/offline suite and all full economy/AI, production content and performance gates. No COMPLETE.md; continue the same game next scheduled run.

Published source checkpoint: d7bdd72 is pushed to origin/dev. Final metadata records that reviewed source and the current packaged evidence. The owned run marker is released after a clean handoff checkpoint; automation stays active.

## 2026-09-07 13:03 America/Los_Angeles - bounded any-angle movement

Baseline: clean dev b192afe, STOP/COMPLETE and prior marker absent; exclusively acquired this task marker. Existing packaged loopback and offline evidence is preserved. Goals: replace orthogonal stepping with authoritative arbitrary headings and exact off-center destinations, implement square unit clearance with static visibility routes, independently measure shortest-route error against a declared 1% plus two fixed-point-unit tolerance, and verify packaged movement plus network/replay regressions. This bounded two-ridge map increment does not claim scalable crowd routing, dynamic construction, reference performance or full RTS completion.

Landed fixed-point arbitrary headings, exact single-unit destinations, cached
square-clearance visibility routes, immediate Stop/retarget and conservative
swept unit separation. Navigation and route state participate in content and
executed-state hashes; simulation compatibility2 rejects older movement recordings.
Independent review found/fixed tangent-corner rounding stalls and lost attack-move
routes after combat. Debug/Release4/4CTest, legacy malformed/alias checks,
2,000 tick cross-build traces and ten repeats pass. Source checkpoint **eb2fe03**
is pushed to origin/dev. Static oracle:51 fixtures x10/config,zero observed
route error within predeclared1%+2 coordinate-unit tolerance; no crowd acceptance.

Packaged movement now has an actual InputEvent fixture and independent full-ledger
validator:400 ticks,184 arbitrary-heading steps,three exact arrivals,clearance at
the ridge,nine drift-free Stop ticks and live retarget; integrated route excess
max0.018590%. All25 adversarial evidence mutations reject. Normal and movie
captures pass;1201-frame20.016667s1600x900 recording at
`artifacts/packaged-movement-2026-09-07.mp4`. Root and critic inspected actual
screenshots/contact sequence. Detailed temporal animation/manual response still
unverified; overbright units/rings,blockout terrain and presentation debt remain.
Offline400 tick input/combat/restart regression passes (winner-1 at 400).

Transport preserved:22case1,000 tick CLI suite and6case240 tick rendered-client
suite pass with cross-build recordings/repeats. Additional1,000 tick two-package
combat confirms winner1 on both clients and visible outcome. Evidence folders:
`artifacts/any-angle-network-2026-09-07`, `any-angle-client-network-2026-09-07`,
and `any-angle-client-combat-2026-09-07`. Full commands,hashes,timing limitations
and independent review are in TESTING.md. Strict20 Hz remains unmet; normal offline
framep99 17.443 ms misses16.67 ms. No budget or evidence gate was weakened.

**Decisive next gap:** current32x24-map200/500unit2,000 tick diagnostics measure
p95/p99 2.465/2.704 ms and15.740/16.815 ms,respectively;500 units exceeds4/8 ms even on
the small map,and neither battle completes in2,000 ticks. Static route quality does
not resolve collision-only waiting or quadratic crowd cost. Next run should add
stationary-blocker/opposing-swap progress fixtures,spatial broadphase and bounded
deterministic collision/replanning work,then a genuine128x128 benchmark for group
orders/repeated orders/replans before accepting crowd routing. Full game/economy,
network scale,production content and shipping remain mandatory. No COMPLETE.md;
automation stays active and this game continues.

## 2026-10-18 11:58 America/Los_Angeles - symmetric-map package integration goals

Baseline dev `a313f4f`; STOP/COMPLETE/prior marker absent. Exclusive task
`01a15060-4c1e-78c1-abf5-4b9ea07b7c33`. Preserve existing roadmap/last-run edits.
Goal: rebuild pinned Debug/Release and package, exercise client smoke/capture paths
on the rotation-symmetric economy layout, then audit real paired clients through
terminal confirmation. Repair demonstrated integration defects without changing
balance/rules speculatively. Independent critics will inspect source and actual
retained evidence. Mirror first-mover bias and all SPEC gates remain open.

## 2026-10-19 08:00 America/Los_Angeles - rotational policies, structure lane

Baseline dev `8d89ace`; STOP/COMPLETE/marker absent. Goal: act on the critic's finding that
AI/service policies were not rotationally symmetric, then re-verify package fixtures.

Found and fixed (sim, commits b5a0c89, next): AI Foundry z-offset not mirrored; service-point
perimeter order keyed on global unit ID; goal-check stagger keyed on ID%20; factory exit order
fixed west-first; formation-slot ring ties and movement-step ties not rotation-covariant.
All now rotate with the player (team rank / negated offsets). Added `mirrored_economy`: both
AI economies are exact rotations tick-by-tick until contact (~tick 1250-1600). Debug+Release
12/12 CTest, cross-build/repeat/malformed checks pass.

Consequences: the mirrored AI is much faster than before (Foundry/Strider earlier), so the
scripted exploration player now loses at tick 2864 (was 6032). AI duel now won by player 1 at
4712 (was P0 at 5264): the residual bias flips with the policy, so it comes from combat tie
resolution by lower ID/iteration order and cannot be removed by symmetry alone; not yet
quantified or fixed. A paired network fixture then exposed a real defect: a one-cell gap between
a Foundry and the anchor let a parked worker seal the only lane; the builder waited forever
(route planning ignores units). Structures now require a two-cell lane (`can_build`).
Exploration fixture retimed (Foundry at 100 salvage, wait for 50 before Strider); assertions
unchanged. Package evidence passes (see TESTING 2026-10-19). Content id changed
(49a23b59... -> 935f6db8...), so older replays are rejected by content check; protocol number
stays 12 per the previous symmetric-map precedent.

Not done: no independent critic this run (gap recorded); screenshots not inspected;
`verify_match_capture.py` still lacks Research/TrainLancer parsing; combat tie bias, human play,
balance, crowd/frame budgets, art/audio, physical-network/soak and all SPEC shipping gates open.

**Exact next step:** measure combat-order bias (swap which player's units are processed first /
randomize ties by a seeded stream) and vary AI build parameters before changing tie priority;
fix stationary-blocker deadlock generally (service points/route replanning ignoring parked units
remain a hazard beyond the lane rule). Then coordinated setup/rematch, contested armies in the
network fixture, direct full games. No COMPLETE.md.

## 2026-10-20 America/Los_Angeles - combat-order bias removed

Baseline dev `73e854c`; STOP/COMPLETE absent. Goal: find and remove the residual first-mover bias the previous run
attributed to combat tie/iteration order (mirrored AI duel was always won by player 1 at tick 4712, for every seed 1-8).

Cause (measured by per-tick hp traces): unit target acquisition measured distance to enemies' *live* positions, so
units processed earlier in the ID-ordered loop had already moved and later units saw the updated positions. P0 was
hit first (hp differed by one 8-damage shot from the first exchange). Fix (`sim/voidfront_sim.cpp`): acquisition and
range checks use start-of-tick positions; exact distance ties resolve by offset in the attacker's own frame (player 1
negated), then ID. Structure targeting was untouched.

Result: the mirrored duel is now exactly symmetric end to end (hp totals equal every sampled tick); both armies
annihilate, 2 workers/2 structures/22 salvage remain per side, and the AI cannot rebuild, so the match is an unresolved
symmetric stalemate at the 16000 cap (hash 7942617639625604552). `economic_match(true)` now asserts that symmetry
instead of a winner; `duel_seed_survey` (seeds 1-8) reports outcomes. AI-vs-passive still wins at tick 2588.
Debug+Release 12/12 CTest. Gameplay consequence found: the economic AI has no recovery after losing its army (no
income/rebuild at 22 salvage) - a real AI/economy defect.

Not done: packaged Godot/network fixtures NOT re-run after this sim change (replays and the scripted exploration
fixture timing may shift; content id/protocol unchanged by me); no independent critic this run (gap); no screenshots;
human play, balance, crowd/frame budgets, art/audio, soak and all SPEC gates remain open.

**Exact next step:** re-run packaged exploration/paired-network fixtures against the new combat timing and retime if
needed; then fix AI recovery (workers should keep gathering/re-train when army dies; find why salvage stalls at 22);
vary AI build parameters; coordinated setup/rematch; contested armies in network fixture. No COMPLETE.md.

## 2026-10-25 11:59 America/Los_Angeles - AI recovery and package regression goals

Baseline clean dev `d785bd1`; STOP/COMPLETE/prior marker absent. Exclusive task
`01a1746d-fd48-7742-81fe-5fc18b2f9d03`. The Oct20 combat acquisition repair is newer
than automation memory; preserve it. This run will diagnose and repair the observed
22-salvage AI recovery stall, add focused deterministic regressions, then rebuild
Debug/Release and exercise affected packaged offline/paired routes. Audit replay
compatibility and match parser gaps. Independent specialists/critics inspect actual
source and retained evidence; all SPEC budgets and production/human gates stand.

The prior Oct20 handoff's permanent 22-salvage-stall diagnosis was disproved:
retained `artifacts/recovery-baseline-2026-10-25.*` shows a returning salvage load
at tick16000; extended agent/reviewer probes show bank32 at16020 and continuing
production at later cutoffs. A cap snapshot is not a liveness proof. The actual
regression is a sole surviving flux worker, with explored salvage and insufficient
bank for replacement units. Tests-only Debug build reproduced the exact failure
`sole flux workers never resumed salvage income` before any AI source edit;
logs `artifacts/recovery-before-{build,tests}-2026-10-25.log`. New casualty fixture
keeps paid queues/banks, requires fresh salvage, delivery of partial flux cargo,
production beyond initial reservations, per-tick rotation and wire-replay equality.

## 2026-11-01 11:58 America/Los_Angeles - contested match and terminal return goals

Baseline clean dev `5323931`; STOP/COMPLETE/prior marker absent; exclusive task `01a198af-e182-7d21-b1e6-a12b0eaef63d`. Preserve all source and pins. Add an opt-in real two-client contested army and pending-combat queue fixture, with independently audited canonical replays. Retain the existing passive route. Freeze confirmed terminal evidence before ordinary R/F1/RMB return to offline gameplay; audit both clients' new offline recordings. Independent source/evidence critic will examine actual artifacts. Coordinated network rematch, human play and all production/SPEC gates remain open.

## 2026-11-08 America/Los_Angeles - fresh-session isolation goals

Baseline clean dev9697dae; STOP/COMPLETE/marker absent. Exclusively acquired current task marker. Implement bounded transport prerequisite for coordinated rematch: foreign session datagrams must not terminate a fresh same-port session or refresh progress. Preserve current-session compatibility rejection. Add actual separate-process endpoint-reuse/stale-wire evidence and independent source/evidence review. Coordinated negotiation/UI and full second packaged game remain open; all SPEC gates stand.

Source checkpoint `2be73fc` pushed to origin/dev. Reproduced the real defect with
fingerprinted original binaries: both old peers finish, then both fresh peers
fail at0 on authentic stale traffic. Foreign-identity full envelopes now bypass
settings/payload handling and cannot join, acknowledge, advance or reset progress.
Current-identity mismatches still fail. No sim/content/protocol change.

Pinned MSVC Debug/Release12/12 each, malformed/alias/cross-build2000tick/ten-repeat
regressions pass. Native tests exercise endpoint reuse, reordered stale traffic,
timeout and current compatibility errors. Actual successive mixed-build pairs
reuse56569/56571; each new peer withstands3507 old datagrams covering7 kinds and
confirms100 ticks, with four opposite-build replays equal. Godot bridge objects
complete two sessions with changed identity/seed/map/delay, fresh sequences/timing,
frozen prior evidence and offline reset. The22case short concurrent fault suite
passes; timing is diagnostic. Logs and scope are in TESTING and independent review.

Fresh frozen package `artifacts/session-package-2026-11-08/Voidfront.exe` matches
normal `artifacts/package`; previous package preserved. Offline400tick smoke
passes input/combat/restart, hash`af2f6380026525c2`. Actual paired rendered
processes40260/32576, UDP64291/64292, finish first winner0 at7207 below12000 and
return offline. Primary inspected offline battle, queued formation and terminal
PNGs. Dense overlay/HUD clutter, reused bright rigs and flat blockout terrain/
buildings remain. No new motion/audio/human/SC2/reference-performance/balance/
physical-network/soak/shipping claim. Coordinated negotiation and second shared
packaged match remain next; every prior SPEC gate stands. Final audit details below.

Final paired audit passes22 full Debug/Release replays,121 native prefixes,
44 commands,82 phases,35 deliberate corruptions and10 separate offline full/prefix
runs. First outcome7207/hash`311581103f35b35a`; preceding native tick has no winner.
Reports: `artifacts/session-net-audit-2026-11-08/summary.json` and
`.voidfront-agent/session-results-2026-11-08.json`. Both shared recordings are
byte-identical; both offline recordings preserve the expected canonical movement.
Independent image review additionally found player1 defeat/return text clipped
at the right edge; retain this concrete fix in next run's player-flow work.
Host367.714s,225394688/222416896B are concurrent process diagnostics only.
