# Verification ledger

## 2026-12-16 — clearance along an opposing column

Protocol 14, content `ae326c41acbf053d`. See
`artifacts/edge-2026-12-16` and both edge reviews. The original
crowd runner failed the two new 50-walker cases in red.log.
The first slide variant checked a single stride and let 23
enter a pocket at tick 529, leaving only 16 successful walkers.
Requiring a full diameter avoids the pocket. Checking six tiles
for moving columns reduced the exact-contact variant's delayed
arrivals from 28 to five. Including offset gaps smaller than a
stride adds another 399 arrivals over that version but also delays
more walkers. Keep tracking both measures.

For the final 209 starts, audit/near-diff.json compares against
90d3f4c. Inputs except for identity, slots and whole health agree.
159 to 178 complete starts, 6,812 to 7,286 arrivals, zero lost,
116 earlier and 74 later. In 30_0_8 walker 3 arrives 340 ticks
later. In 28_0_0 the longest wait drops from 824 to 626 ticks.
The old 22_8_0 delay remains. Neither dense stream crosses.
49 reissues retain all 1,960 arrivals. The 64 interruption cases
include 16 queues. In offset_face_orders, holding 48 lets 23 cross
at the planned tangent. If 48 moves, 23 waits and keeps its queue.

Run `python tools/verify_wall_crossing.py --build build/headless
--native-only --case edge-50 --out artifacts/recheck-edge` with
a fresh directory per case. Both builds compare every tick, goal,
speed, terrain sweep and relative sweep. The extra orders at 1,200
now interrupt different routes. Their matching final hashes do
not mean they have identical histories.

| Case | Ticks | Exact arrivals | Last | Final state hash |
| --- | ---: | ---: | ---: | --- |
| edge-50 | 4000 | 50 | 1593 | df0944ff6782fcf0 |
| edge-50-8 and edge-50-9 | 4000 | 50 | 1593 | e1032203b0613bae |
| offset-50 | 4000 | 50 | 1660 | e0ace596872a5ff2 |
| offset-50-54 and offset-50-55 | 4000 | 50 | 1660 | bc3043845fa2a190 |
| edge-50 UDP with tick lead 2 | 1800 | 50 | 1542 | c7e9ee7fe27ccbe2 |

For UDP replace `--native-only` with `--tick-lead 2 --ticks 1800`.
Two processes applied one local input each and both traces matched
four archive reads. Under load the guest stalled 25 times for 889
ms in total. The prior 1,173 timeout remains open. Separately,
`python tools/verify_network.py --build build/headless --ticks 120
--jobs 2` passed 23 cases. Mixed 80 ms RTT, 20 ms jitter and 1%
loss gave command p95 of 101.965/101.463 ms.

### Approach experiments

These change the command stream and reset movement history.
In group-52-early, shifting formations one tile apart per side at
350 then restoring at 430 gets 52 through by 1,558. Use
`--ticks 1900`. Add `--expect-arrivals 0` on group-52,
group-52-control (reissue) and group-52-late (shift at 700).
Use `--ticks 1300` for group-200 with zero expected and
group-200-split with all expected. Only 21 walkers have passed the
far edge when the bias ends at 420. All finish by 1,141. These
are deterministic reproduction cases for future automatic routing.
Large Debug motion ledgers get 240 seconds of process time. Small
ledgers and setup still have 60. Simulation budgets are unchanged.

For group-500-split use `--expect-arrivals 423` and 4,000 ticks.
Both readers agree at 559971c7c4fb98d9. The last arrival is tick
3,170. From audit/entry.log, 216 host and 228 guest walkers pass
the far edge at least once. Only 423 reach their exact slots.
At 200 and 500 the ordinary commands produce zero far crossings.
In a concurrent Release repeat of those stalls, p95/p99 step time
was 2.267/2.571 and 3.561/4.035 ms respectively. This is a
choke diagnostic on the development PC.

### Replay and client

See visual/cross.mp4, visual/final-compare.mp4, final-check.log
and final-gaps.log under visual. At frame 62 the side swap of
49.82 pixels is gone. Jumps of 29.21 remain. The 720p pan sweep
still clips 114/720. The 1080p one-pixel misses at 544 and 546
lose one candidate. The original Ctrl-click order is intentionally
discarded when the eligible set changes. Paused press to draw p95
15.808/9.945 ms at 720p/1080p excludes hardware and scanout.
Bright shared shells, hard-to-follow rings and flat terrain still
read poorly next to the retained SC2 mining image. Scene, activity
and scale differ.

The pinned Windows export is artifacts/edge-windows-2026-12-16.
The live Debug step, guards and gather scripts and the exported
PCK step check passed. Victory at 4,462 and defeat at 3,226 both
restarted and passed eleven native replays apiece. The optional
AI worker recovery check failed on both ordinary matches, which
provided no paid recruit and delivery witness. See Victory-restart
and Defeat-restart for the ordinary audits. All six cases passed in
`tools/verify_client_network.py --ticks 120`. At simulated 80 ms
RTT execution p95 was 141.85/142.01 ms, display 154.15/153.37 ms
and feedback 4.19/3.64 ms. Synthetic input and concurrent work
limit interpretation.

### Package and match evidence

All four MSVC configurations passed 12/12. See head-Release.log,
head-Debug.log, edge-windows-2026-12-16.log and win-Debug.log.
The headless scripts verified 2,000 tick traces across configs,
ten Release repeats and malformed recording and alias checks.
The pinned engine, template and godot-cpp checks passed.

The two Windows clients on loopback ran the contested scenario
with seed 7, delay two, tick cap 8,500 and successful offline
return. Both recorded player 0 victory at 7,207 with state hash
ed8a604a442c9079. Peak resident bytes 243,748,864 and 247,570,432
over 369.58 seconds under concurrent work. See contested/host.json
and p0-queued-combat.png. The two VFRs are byte-identical.
Compared with Dec 15, 22 of 44 commands changed execution tick.
All other payload bytes match. After changing only the content ID,
both native readers reproduced the 7,208 old states on the old
inputs. See prior-match.json.

After both clients exited, tools/profile.ps1 ran 60 warmup and
300 focused frames at 1080p per case. Wall p95/p99 was
19.978/20.846 ms for 200 and 68.502/73.840 ms for 500.
Both miss 16.67 ms p99. See profiles.json and the two
artifacts/edge-frame*-2026-12-16.png captures. The visible
friendly ranks reuse one rig over flat terrain. These are scale
diagnostics on development hardware with CPU audits running.
No human play, reference hardware, physical-network or soak claim.

## 2026-12-15 — allied slot clearance and replay selection

Protocol 14, content `e0fe1d1a6b4c633d`. Artifacts are under
`artifacts/slots-2026-12-15`. See the independent slots and
slots-visual reviews under `.voidfront-agent`.

The original Release build failed friendly_slot_standoff in
`red.log`. Nearby settled group search alone passed that test but
left 36/40 in slots-retry-1075. Compare `slots-retry-1075` with
`confirmed/slots-retry-1075`. The old positions of walker 3
repeat every 24 ticks. At 1,059 the new final-step retry admits
3 and 17 together at exactly 128 separation. This prevents the
orbit before the reissue. A queued leg on 3 excludes that early
retry. A queued leg on 17 survives. See slot_clearance_step in
`sim/crowd_tests.cpp` and 24 independent interrupt trials in
`audit/step-edge`. All six queue trials finished both legs.

Run `python tools/verify_wall_crossing.py --build build/headless
--native-only --case slots-40 --out artifacts/my-slots` in a
fresh directory. Use `--expect-arrivals 32` on the two partial
edge rows. Each 4,000-tick row compares full state traces, exact
orders and slots, speeds and interpolated sweeps from both builds.
The pulse commands at 1,400 now occur after original arrivals.
The ledger independently verifies each goal against the command
stream. A changed goal retires the previous arrival and the unit
must settle again. Uncommanded departures still fail.

| Case | Arrivals | Last arrival | Final state hash |
| --- | ---: | ---: | --- |
| slots-40 | 40/40 | 1166 | 0cfcf91868fcd03a |
| slots-40-3 | 40/40 | 1406 | e040375181128aa9 |
| slots-40-4 | 40/40 | 1408 | e040375181128aa9 |
| slots-retry-1075 | 40/40 | 1166 | 52bb0e6742bc67ed |
| slots-retry-1077 | 40/40 | 1246 | 52bb0e6742bc67ed |
| edge-50 | 32/50 | 1268 | c8bee643b9c48524 |
| edge-50-8 | 32/50 | 1268 | f7bbc00919eb7553 |
| edge-50-9 | 50/50 | 1833 | bc3043845fa2a190 |

The 209-start comparison in `audit/step-diff.json` has eight
new arrivals and ten earlier, all on the host side. No previous
arrival lost or delayed. Only four starts changed hashes. All
209 Windows and standalone Release traces matched. Against the
intermediate search alone the finishing change also delayed 53
walkers by up to 81 ticks in the separate 49 reissues. Against
ebae62d those reissues went from 1,810 to 1,960 arrivals, none
lost or delayed. Neither dense stream passed the far wall edge.
Sim p95/p99 under concurrent work was 2.514/2.864 and
3.582/4.018 ms in the 200/500 headless repeat. Stalled traffic
cannot establish the battle budget.

For `udp40` replace `--native-only` with `--tick-lead 6 --ticks
1600`. Of shifts 2–20 only six changed the last arrival time
in this probe (1,287 to 1,206). Two separate processes received
one owner command each. Both confirmed 1,600 with no stalls.
Four native reads agreed with both live traces, hash
`7fd9ac5c336f9bee`. The wider `tools/verify_network.py --build
build/headless --ticks 120 --jobs 2` suite passed 23 cases.
At synthetic 80 ms RTT, 20 ms jitter and 1% loss, command p95
was 101.800/107.001 ms. Prior timeout at 1,173 remains open.

Live Debug step, guard and gather scripts passed (`godot-final.log`).
The PCK passed step and all 16 body/roof controls (`picks.log`).
Both readers of the visual sample gave the same 4,000 hashes
as the previous export. See `visual/final-compare.mp4` and
`visual/cross.mp4`. At 720p walker 9 and 11 share (637,403).
The first click selects 9 and Ctrl cycles to 11, 14 then 9.
At 1080p the intended points differ by a pixel. All 8,400 initial
picks were preserved. The reviewer recovered 159 misses with one
steady Ctrl click. With a one-pixel shift 100/636 still missed.
In paused playback the synthetic press to frame_post_draw p95
was 16.085/15.653 ms, excluding input hardware and scanout.
The unpaused bar flips sides at 517. Bright chassis and overlapping
rings remain difficult to read against flat terrain. Compare the
retained SC2 mining scene in `visual/final-sc2.png`. Zoom, activity
and density differ. These are scripted tests on the development host.

### Windows and replay evidence

Pinned Godot 4.7.2, templates and godot-cpp passed. The first import
failed on safe save, Windows Debug hit MSVC C1902, and the replay
alias test could not make a hard link. All three passed outside the
sandbox. See `export.log`, `win-retry.log` and `replay-final.log`.
Both configurations in both trees passed 12/12 with the final
slot_clearance_step test. Use `head-final.log` for the headless
builds. The earlier `head.log` spans two versions. Both replay
readers matched 2,000 ticks and ten Release repeats. Each rejected
19 malformed recordings. All six files in the named export
`artifacts/slots-windows-2026-12-15` match the default package.

Offline victory and defeat appeared at 4,462 and 3,226. Both
restarted with eleven matching native reads each. All six cases
in the initial Windows network suite ran, but its Debug reader
changed during the build. Discard that run. All six passed again
with stable fingerprints in `client-repeat`. At synthetic 80 ms
RTT the three inputs per side gave execution p95 141.887/141.930,
display 153.650/154.567 and feedback 4.565/4.301 ms.

Two rendered Windows processes on loopback with seed 7 and two
ticks of delay reached player 0 victory at 7,208 with matching
hash `425326362735a00a` and returned offline. See `contested`
from `tools/run_net_match.ps1 -Contested -SuccessReturn -Ticks 8500`.
Their peak resident bytes were 239,865,856 and 239,984,640 in
368.61 seconds. The 44 commands all changed timing from the
Dec 14 match. Other payload bytes agree. After updating only
the old recording's content ID both native builds reproduced
all 7,212 old state hashes (`prior-match.json`).

Both new recordings matched byte for byte. The contested audit
with `--require-cargo` verified all 22 full playbacks, 128 prefix
checks, 82 phases across the two players and ten offline-return
playbacks. It rejected 39 corruptions. See
`contested-audit/summary.json` and `contested/p0-queued-combat.png`.

The 1080p profiles measured 300 frames after 60 warmup frames,
both continuously focused. Wall p95/p99 measured 20.499/21.807 ms
at 200 and 78.981/90.258 ms at 500. Both fail the 16.67 ms p99
budget. See `profile-checks.json` and the two slots-frame PNGs.
The 500-unit view shows the opening ranks. In the contested view
the lines of six orders cross fog and numbered markers cover unit
bodies. The frame captures overlapped native tests. No human input,
physical network, balance, representative battle, shipping or
reference hardware acceptance follows.

At fixed tick 40 the two 500-unit profiles produced byte-identical
PNGs and matching poses, 4,164 draw calls and 2,437,280 primitives.
After 60 warmup frames the next 300 had wall p95/p99 45.824/47.002
ms when seeking the same pose every frame and 18.211/19.051 ms
when retaining it. The scripted pose update itself was only
1.900 ms p95 in the first run. Investigate downstream skeleton and
render work before assuming script changes will close this gap.
This pair measures repeated pose submission and its consequences.
It cannot isolate GPU time or estimate normal animation cost.
See `pose.json` from `tools/compare_presentation_profiles.py`
with `--comparison pose` and the named package on both sides.

## 2026-12-14 — exact-contact crossings, peer diagnostics and replay inspection

Protocol 14, content `3e54bab62fe133cd`. Evidence under
`artifacts/passage-2026-12-14`. See both passage reviews under
`.voidfront-agent` for per-walker comparisons and viewer caveats.

The previous simulation failed both new one-tick crossings
(`red.log`). Early sidesteps failed both two-tick controls
(`early-red.log`). Requiring the failed retry to coincide with
follower rotation missed the guest-late control (`retry.log`).
The independent retry check passed all four and the queue and
interrupt case (`independent.log`). The tests independently
intersect each tick's relative paths with open collision interiors.

Run `python tools/verify_wall_crossing.py --build build/headless
--case host-late-38 --native-only --out artifacts/my-passage`
in a fresh output directory. For both partial rows supply
`--expect-arrivals 37`. For UDP replace `--native-only` with
`--tick-lead 3 --ticks 1600`. Each native row used both MSVC
readers. UDP rows require two distinct processes with separate
owner inputs, full live agreement and four archive reads.

| Case | Shift | Ticks | Arrivals | Last arrival | State hash |
| --- | ---: | ---: | ---: | ---: | --- |
| host-late-38 | 0 | 4000 | 38/38 | 1069 | a508cce26d5cb657 |
| slots-40 | 0 | 4000 | 37/40 | 1126 | 6115a564b8ec2738 |
| slots-40-3 | 0 | 4000 | 37/40 | 1126 | 274c57e70c2e934d |
| slots-40-4 | 0 | 4000 | 40/40 | 1460 | 6147a78bf222be14 |
| host-late-38 | 3 | 1600 | 38/38 | 1230 | eebd83e276e298d1 |
| stagger-48 | 3 | 1600 | 48/48 | 1395 | b18d7473f858d724 |

The shifted 38-walker row is under `udp38`. Maximum polling gaps reached
182.346 and 54.229 ms during other work. The guest recorded
37 stalls totaling 1,311 ms. Both confirmed tick 1,600.
The new command fixtures intervene at 1,400 and restore two
original goals at 1,403 or 1,404. The plain failure remains.

After the other tests completed, `isolated-48` repeated the
previous timeout case. Both peers confirmed all 1,600 ticks with
zero stalls. Maximum poll gaps were 14.203/4.648 ms. Longest tick
intervals were 56.243/52.322 ms. The tick 1,173 timeout has no
confirmed cause. Keep the failed Dec 13 exchange for comparison.

### Verification details

Godot 4.7.2 and the pinned template and godot-cpp checks passed.
The Windows Debug sandbox build hit C1902. The first external
retry spanned a candidate change and still ran the earlier crowd
executable. A sandboxed parallel headless build stopped making
progress and was stopped. The final serial builds passed CTest
12/12 each in both configurations of both trees. See `head-final.log`,
`win-final.log` and `pack.log`. A blocked hard-link check passed on
external retry. Each reader rejected 19 malformed recordings and
passed alias checks. All 2,000 hashes matched across configurations
and ten Release repeats (`replay-final.log`).

All 23 cases passed `tools/verify_network.py --build build/headless
--ticks 120 --jobs 2` in `network`. The session tests distinguish a
deliberate polling pause with a buffered turn from handshake timeout.
The CLI disconnect at 25 left the host with no next frame buffered.
See the movement review for the difference between stall time,
polling gaps and delayed progress. The threshold remains 2 seconds
in these fixtures.

The named package under `artifacts/passage-windows-2026-12-14`
matches the six default distribution files (`distribution.json`).
The offline victory and defeat first appeared at 4,462 and 3,226.
Both restarted and passed `tools/verify_match_capture.py` including
11 native replays each. See `victory-audit`, `defeat-audit` and
`outcomes.jpg`. Six packaged transport cases passed in
`client-transport`. At synthetic 80 ms RTT the three inputs per
player had p95 execution 134.241/133.880 ms, display 166.646/166.609
and feedback 16.526/16.417. The prior extra Stop did not recur.

The live Debug scene and the PCK passed `tools/test_replay_step.gd`.
See `visual/final.mp4` and the visual review including the excluded
shifted camera attempt. A separate reviewer found that at 512 the
bar is closer to enemy 30 than its owner 14. See `watchdog/review.png`.
The 720p click at (637,403) is ambiguous between 11's roof and 9's
chassis. No picking code changed. The cropped comparison loses the
owner near its right edge at the end. These scripted checks cannot
establish human control quality, sustained performance or release readiness.

### Windows contested match and performance

`tools/run_net_match.ps1 -Contested -SuccessReturn -Ticks 8500`
with the named package and seed 7 produced a player 0 victory at
7,212 and offline returns on both clients. Host record under
`contested` gives 369.78 seconds and 240,115,712/241,754,112 peak
resident bytes. The independent client views in `combat.jpg`
show crowded ranks and multiple dotted paths over the fog.
Thirteen of 44 command ticks changed since Dec 13. All other
command bytes match. With just the recording's content ID updated,
both final native builds reproduced all 7,176 prior state hashes
(`prior-match.json`). Use `--hash-mode state` for this comparison.
The default reader hash differs from the first tick.

Both recordings matched byte for byte. The contested audit with
`--require-cargo` matched 22 full native replays, 154 prefixes
and ten offline-return checks and rejected 39 corruptions.
Final state hash `4f73642f857babef`. See `contested-audit/summary.json`.

On the development host, `tools/profile.ps1` measured 300 frames
after 60 warmup frames at 1080p. Wall interval p95/p99 in ms was
26.586/27.965 for 200 and 87.517/93.573 for 500. Both miss the
16.67 ms p99 budget. See `profile-checks.json` and `frames.jpg`.
Opening ranks dominate these scenes. The 500-unit window was
not continuously focused and native archive checks ran concurrently.
The independent sequential headless crossing steps measured
2.567/2.966 and 3.887/4.633 ms p95/p99, with a 12.941 ms spike
at 500. Neither army delivered any units. These measurements
do not satisfy the representative battle requirement.

## 2026-12-13 — forward detours at Scale128

Protocol 14, content `1f9d798f42cc7798`. Evidence under
`artifacts/forward-2026-12-13`. The two added crowd cases fail on
f9c218b (`red.log`). A clipped trailing extent fixes only the
simultaneous case (`forward.log`). Allowing the paired retry beside
waiting ranks also fixes the delayed case (`pair.log`). See
`.voidfront-agent/review-forward-2026-12-13.md` for all 177 starts,
the 26-tick orbit and arrival delays. The 50-walker finish still
includes ten waits of at least 20 seconds, with walker 22 waiting
31.2 seconds (`visual/after-wait.json`).

Run `python tools/verify_wall_crossing.py --build build/headless
--case ranks-50 --native-only --out artifacts/my-forward` with a
fresh destination. For positive shifts replace `--native-only`
with `--tick-lead N --ticks 1600` to use two separate paced UDP
peers. Use `--expect-arrivals N` for the partial cases to reproduce
their current counts. This verifies the failure, not pathfinding
acceptance. Each audit checks both reader builds, authority hashes,
full position sweeps, health, assigned goals and Stop on arrival.

| Case | Shift | Arrivals | Last arrival | State hash |
| --- | ---: | ---: | ---: | --- |
| ranks-50 | 0 | 50/50 | 1517 | df0944ff6782fcf0 |
| ranks-50 | 3 | 26/50 | 1073 | 77ad17e2c8e38ab9 |
| ranks-50 | 20 | 50/50 | 1515 | 4213d5a095059c8d |
| stagger-48 | 3 | 48/48 | 1395 | b18d7473f858d724 |
| late-40 | 20 | 40/40 | 1322 | 2b7e5daf09af5a35 |
| ranks-52 | 0 | 26/52 | 1091 | e6371a7a08c603cd |
| host-late-38 | 0 | 2/38 | 776 | ed76574544d124e2 |
| host-late-38-short | 0 | 2/38 | 776 | 1d75faa34d4aab97 |
| host-late-38-near | 0 | 2/38 | 776 | 33c99c0627065ff3 |
| host-late-38-pulse | 0 | 38/38 | 1515 | a0fc881c1f336a0f |

Each unshifted run lasts 4,000 ticks. See `<case>-<shift>/audit.json`
except for `ranks-52-retry`. Its first Debug read timed out at 60 s
under concurrent load. Repeating with the same limit passed. Walker 9
in the host-late cases starts the jam at (16320,16128). The near and
pulse recordings send it to z=16065 and 16064 respectively at 800,
restoring its original goal at 802. The shorter control restores it
at 801 after one 32-coordinate step.

`tools/build.ps1` with and without `-SimOnly` passed all 12 tests in
Debug and Release, including the Windows Release run through
`tools/package.ps1 -Name forward-windows-2026-12-13`. The Windows
Debug build needed a retry outside the sandbox after MSVC C1902.
The first network attempt held the headless Debug peer open during
linking and ran with stale content. After relinking, all 23 cases of
`tools/verify_network.py --build build/headless --ticks 120 --jobs 2`
passed in `net-final`. Each standalone reader rejected 19 malformed
inputs. All 2,000 ticks matched across builds and ten Release repeats.
The historical comparison matched 571,781 economy hashes and both
four-walker orbit traces. The dense traces match the immediately
preceding build. Both crossings remain at zero arrivals. Full motion
checks passed for 800,200 and 2,000,500 samples. Release step p95/p99
was 2.532/2.926 and 3.496/4.130 ms under variable load (`dense.log`).

### Windows build and viewer

The SHA256 values in `distribution.json` match all six files in
the default package and the named export. `tools/test_replay_step.gd`
failed on the frozen scene before the change (`hud/red.log`) then
passed on source and in the exported PCK with its matching bridge
(`exported-step/engine.log`). Both 50-unit viewpoints matched all
4,000 Debug and Release viewer hashes through `6b39ee73b90ffaf0`.
One initial player 0 run ended without a report and was repeated.
The viewer uses a different hash mode from the crossing table.
See `visual/after-crossing.mp4` and `visual/after-hud.mp4`. The
short connector leaves five overlaps per 319 sampled roof points
at both resolutions. Its 44.96-pixel jump near 541 is worse than
the old 21-pixel maximum. The 720p click miss persists. See
`.voidfront-agent/review-forward-visual-2026-12-13.md`.

Packaged `tools/capture.ps1` with `-Victory -Ticks 4512` and
`-Match -Ticks 3227` passed `tools/verify_match_capture.py`.
First outcomes were at 4,462 and 3,226. Both restarted. See
`victory-audit`, `defeat-audit` and `outcomes.jpg`.

First `tools/verify_client_network.py` run failed the three-input
assertion in `client-transport/clean`. Guest received an additional
Stop at event tick 45 and confirmed all 240 ticks. Cause unknown.
Kept those reports. All six cases then passed in `transport-repeat`.
At synthetic 80 ms RTT, execution p95 was 134.538/134.992 ms,
display 183.099/168.565 and feedback 16.510/16.488. Sparse samples
under concurrent rendering do not establish input acceptance.
`tools/run_terminal_loss.py` verified two rounds and eight archive
reads. These are local two-process tests.

The two rendered clients in `contested` finished in 367.96 s.
`tools/run_net_match.ps1 -Contested -SuccessReturn -Ticks 8500`
produced identical archives and player 0 won at tick 7,176, hash
`18f872ee75040131`. Both players' commands differ in timing from
Dec 12. Across all 44 ordered records, every payload outside its
tick matches, and every tick differs. Replaying the previous
recording with only its content identity updated reproduced the
previous 7,205 state hashes exactly (`prior-match.json`).

`tools/profile.ps1` with the named package, 60 warmup and 300
measured frames at 1080p recorded wall interval p99 of 27.601 ms
at 200 and 77.186 ms at 500. Both miss 16.67 ms. See
`profile-checks.json` and `frames.jpg`. The opening formations,
unfocused windows, concurrent archive audit and development GPU
limit interpretation. Human, physical-link, sustained 30-minute
match, hardware, content and shipping gates remain open.

`tools/verify_net_match.py --require-cargo` checked 22 playbacks,
153 prefixes, 82 phases, ten offline return reads and 39 corruptions
for the Windows win (`contested-audit/summary.json`).

The initial three concurrent crossing sessions had long host tick
intervals and guest stalls. See the independent movement review.
After all audits and rendering finished, the isolated stagger-48
repeat timed out on both peers at 1,173. Both live traces equal
the first 1,173 Debug hashes, with 1,172 confirmed ticks.
Last recorded maximum intervals were 57.465 and 54.819 ms.
Neither peer recorded a stall before the timeout. Keep
`isolated-48/exchange` as failure evidence. The session watchdog
checks elapsed time before draining packets. Current diagnostics
cannot separate a scheduling pause from lost progress on the link.

A second isolated exchange outside the sandbox used the same 2,000 ms
watchdog. Both peers confirmed 1,600 ticks with zero stalls, 48
retransmissions each and maximum intervals 57.504 and 53.345 ms.
`repeat-48/audit.json` matches the original state hash and all 48
arrivals across four archive reads. The timeout remains unexplained.

## 2026-12-12 — staggered traffic at Scale128

Evidence under `artifacts/stagger-2026-12-12`. The original Debug and
Release reads at content `e71274d3b7879230` ended at 37/40, 40/40
with a reissue and 2/36. See `verifier` and `red.log`. At the old
40-unit finish walker 23 still had (16704,15424) before (4992,16512)
on its path despite sitting at (16707,15483). A new order cleared
that cache. Skipping a visible obsolete turn alone recovered all
three missing arrivals. The narrower searches address other jams.
The four-tile wait check limits early rerouting. When both existing
windows exceed capacity, try 512+64 then 320+64 with matching
collection and graph extents. The stationary search admits nine
rectangles for waiting Move orders after an intermediate build trapped
22 and 45 in the final ranks. All searches still share eight grants
per tick. See `.voidfront-agent/review-stagger-2026-12-12.md` for
alternative builds, timing regressions and peer stalls.

Run `python tools/verify_wall_crossing.py --build build/headless
--case late-40 --native-only --out artifacts/my-late-40`. Switch
case and output path for each row. For UDP replace `--native-only`
with `--tick-lead N --ticks 1600` using the listed shift.
For partial rows pass `--expect-arrivals` with the exact count to
reproduce the failure. Omit that argument to require everyone.

| Case | Shift | Arrived | Last arrival | State hash |
| --- | ---: | ---: | ---: | --- |
| late-40 | 0 | 40/40 | 1128 | b1dd4c55392ddbd7 |
| late-40-reissue | 0 | 40/40 | 1128 | c2412823a867beac |
| one-late-36 | 0 | 36/36 | 1408 | b7413a10bde9acef |
| crowd-50 | 0 | 33/50 | 1295 | 02c2a5ee5bb25bd6 |
| late-40 | 3 | 40/40 | 1290 | ae140e43f011fb78 |
| late-40 | 20 | 14/40 | 1035 | 91ca06740a21ce16 |
| one-late-36 | 20 | 36/36 | 1166 | bd3ca94750937b40 |
| crowd-50 | 20 | 50/50 | 1515 | 4213d5a095059c8d |

Unshifted reads cover 4,000 ticks. Both readers checked all
positions, sweeps, health, goals and Stop on arrival. UDP sessions
used separate loopback peers with local inputs only and four archive
reads per session. Each folder `<case>-<shift>` contains `audit.json`.
Moving the start changes retry phases and cooperative priority.
Deterministic agreement includes the stalled results.

MSVC Debug and Release passed 12/12 each with `tools/build.ps1`
both with and without `-SimOnly` (Windows Release via package).
Protocol 14, content `80e1126df5cf93e8`. Standalone replay checks
rejected 19 malformed recordings per reader and matched 2,000
hashes across builds and ten Release repeats. The 23-case native
network suite passed at 120 ticks. Historical replay checks matched
571,781 economy hashes and both four-walker orbits. Dense 200/500
traces changed at 438/496. Neither reached any assigned slot.
The existing MSVC shadow warning for `guard` remains.

The new retained `ranks-50`, `ranks-50-same`, `ranks-50-one` and
`ranks-50-step` cases all passed the same 4,000-tick native audit.
Plain and the unchanged Move control reach 33, ending respectively
at `02c2a5ee5bb25bd6` and `9673433ec31d7fb4`. For one tick at 1,500
order walker 23 south by one coordinate or one full step, then restore
its opening slot. Both reach 50, by 2,078 and 2,044. They converge
at `bc3043845fa2a190` despite different motion histories.

### Windows replay and HUD

The pinned 4.7.2 export under `artifacts/ranks-windows-2026-12-12`
matches all six default files by SHA256 (`distribution.json`).
`tools/test_replay_step.gd` failed on the original two-walker scene at
0.93 and 1.05. It passes in the edited scene and on the exported PCK
with its matching bridge (`exported-step/engine.log`). The single
inspected Scale128 bar treats projected heights 0.775 through 1.05
as obstacles, with a five-pixel margin. It retains the 18-pixel
shift bound. The independent visual review reports 70 to 24 and
71 to 25 overlapped points in 319 samples at 720p and 1080p. One
720p roof click still selects 9 instead of 11. See `visual/stills.png`
and `visual/after-sc2-reference.png`. The grid lacks terrain material
variation, adjacent cream silhouettes still merge and the bar can
appear attached to a different walker. Both full viewpoints matched
`07da8179442e7cb7` through tick 4,000 using the viewer hash mode.
The fixed-rate film does not measure frame pacing.

### Dense motion and matches

`dense-audit.json` checks 800,200 and 2,000,500 position records
including relative motion, terrain, commands and exact repeats of
the independently collected Release state traces. Active step p95/p99
2.200/2.558 and 3.055/3.290 ms with other work running. Zero arrivals
in both cases means neither satisfies pathfinding acceptance.

Named export, automated victory and defeat via `tools/capture.ps1`
with `-Victory -Ticks 4512` and `-Match -Ticks 3227`. Native
`tools/verify_match_capture.py` checks passed on each including
restart, outcome ticks 4,462 and 3,226. See `victory-audit` and
`defeat-audit`. All six cases in `client-transport/summary.json`
passed including the held frame, incompatible delay and disconnect.
At simulated 80 ms RTT the package reported execution p95 of
141.801/141.923 ms and feedback p95 of 4.329/4.033 ms. These
are automated local observations. The terminal loss test verified
two capped rounds and eight archive reads.

`tools/run_net_match.ps1 -Contested -SuccessReturn -Ticks 8500`
with the named export produced two identical archives. Player 0
won at 7,205, hash `7dadc23af13151cb`. The two clients ran for
368.58 s on loopback. `tools/verify_net_match.py --require-cargo`
checked 22 full playbacks, 122 prefixes, 44 commands, 82 phases,
10 offline return reads and 39 corruptions (`contested-audit/summary.json`).
After the match audit and profiles completed, the isolated 50-walker
+20 exchange repeated all arrivals, sweeps and final hash. Both peers
reported zero stalls and 48 retransmissions, with maximum intervals
58.187 and 52.442 ms. See `isolated-50/exchange`. The earlier stalls
have no established cause.

Packaged 1080p `tools/profile.ps1` at 100 and 250 per team with
60 warmup and 300 measured frames gave 20.782 and 72.444 ms wall
interval p99, both above target. Check `profile-checks.json` and
`runtime-review.jpg`. Concurrent native match audit, development
hardware and an opening formation limit the measurement. Human
play, balance, representative hardware, physical links, sustained
30-minute matches and shipping gates remain open.





## 2026-12-11 — opposing groups in the Scale128 passage

Artifacts below are relative to `artifacts/crowd-2026-12-11`. Baseline
`8272494` stopped seven walkers at the wall while 19 arrived. The
11-coordinate pulse still left seven there and the 12-coordinate
control delivered all 26. The new C++ regression failed on the old
rules (`red.log`). After the fix, walker 17 begins a turn south at
tick 612 and walker 6 moves at 616. No extra command is needed.
The two-tick retry phases distribute work within the existing eight
searches per tick. The four-tile lookahead and one-tile margin halve
together only if the window exceeds the 16-rectangle limit including
terrain. Waiting requests retain their age. Movement still checks
live sweeps. The new navigation tests cover tangent terrain, a
one-coordinate intersection and an exhausted budget.

Run `python tools/verify_wall_crossing.py --build build/headless
--case crowd --native-only --out artifacts/my-crowd` and repeat with
`--case crowd-pulse` and a new directory. The exact tick-zero orders
use both readers. The recorded 4,000 state hashes agree, ending at
`258d8a0eaf7298ba` and `169e2c99bcbb5b5c`. Each read verified 104,026
positions, the active goals, terrain and relative swept clearance.
All 26 finish at full health by 1,066. Protocol 14, content
`e71274d3b7879230`. Original VFRs remain unchanged. The verifier
checks their command bytes and uses a fresh compatible setup.

For loopback replace `--native-only` with `--tick-lead 3 --ticks 1320`
or `--tick-lead 20 --ticks 1320`. The two initial empty turns require
shifted orders. Four separate-process exchanges sent owner-only inputs,
reconstructed identical archives, and agreed through every tick and
four archive reads per exchange. Last arrivals at 1,047 and 1,069.
A changed live hash was caught at tick 10. See `peer/verified/summary.json`
and each case's audit. These are synthetic sessions on one machine.

Both standalone builds passed 12/12 with `tools/build.ps1 -SimOnly`
and each configuration. Both replay readers rejected 19 malformed
archives, preserved output aliases, agreed on 2,000 hashes and passed
ten Release repeats. The hard-link test required a host retry.
`tools/verify_network.py --build build/headless --ticks 120 --jobs 2`
passed 23 transport cases. Historical review in `replay-audit.json`
retained 571,781 economy guard hashes, both earlier wall-orbit traces
and the 200/500 crossing traces. The latter still have zero arrivals.
See `.voidfront-agent/review-crowd-2026-12-11.md` for roster and
timing variations and the limitations of concurrent timing samples.

### Packaged crossing and selection

The pinned engine, templates and godot-cpp revision passed the tool
checks. The first Windows Debug build reported MSVC C1902 in godot-cpp.
The host retry passed 12/12, as did Release during the named package
export. The pre-existing shadow warning for `guard` remains. The six
published files in the local default package match the named build in
`artifacts/crowd-windows-2026-12-11` by SHA256. The Blender 5.1.2
background generation reported a thumbnail-cache write error. The
editable source, actual beauty render and GLB all saved. Reimport and
`art/validate_walker.py` passed. The GLB retains 15 joints, five
surfaces, 8,888 triangles, 17,436 seam-separated vertices and five
clips. The previous and current GLBs have identical inverse bind
matrices and all 45 channels per action (`model-diff.json`).
The worker and Lancer still share this rig pending original models.

At half-unit spacing, on the old export, clicking the second Strider
at 0.93 and 1.05 heights selected its neighbor. The regression in
`tools/test_replay_step.gd` passes on the new scene and exported PCK,
including 0.50 clicks and the narrow drag box. Replay guards and gather
tests also pass. Window-coordinate tests at 1280×720 and 1920×1080
each found 31 wrong roof selections out of 223 in the old build and
zero now. Above the roof at 1.10 there were still five and four misses
respectively. These are scripted inputs. Human accuracy and physical
input latency remain unmeasured.

Both rendered viewpoints matched 4,000 recorded ticks with viewer
hash `691b4519979173fa`, including pending inputs. In the 20 Hz film
`visual/crowd-comparison.mp4` the cyan and orange panels are visible
at 459, the group separates by 640 and the wall clears by 739.
The old view retains seven clustered walkers. At tick 600 the selected
health bar overlaps the mass of bodies and the lower ring is partly
hidden. Walker 6 still spends 198 ticks without moving. In the retained
SC2 mineral-line comparison, the darker armor has clearer relief against
textured ground. The Voidfront floor is flat, ivory highlights wash out,
and overlapping legs and firing beams obscure individual bodies.
The reference is a different scene. Neither it nor the films measure
response time or prove production quality.

Scripted packaged offline captures reached victory at 4,462 and defeat
at 3,226. Both restarted with AI and passed eleven native playbacks
each. See `victory-audit/summary.json` and `defeat-audit/summary.json`.

### Remaining pathfinding controls

`extra-replays.json` and `late-replays.json` check the independent
Release traces against fresh Debug reads at 4,000 ticks each, with
canonical commands, goals, and full relative and terrain sweeps.
The ordinary 30- and 48-walker groups settle at 1,242 and 1,450.
In the 50-unit case only 16 arrive. A two-step control for walker 11
restores ten more arrivals, while one step gains none. Delaying
player 1 one tick at 36 walkers gives just two arrivals. At 40
walkers a two-tick offset leaves three behind and reissuing the
same goal for 23 delivers all 40 by 1,198. The six retained VFRs
are listed in the roadmap. The diagnostic pulses change command
streams and are excluded from the ordinary completion counts.

The single-process replay comparisons in `serial.json` alternated
old, new, new, old on each roster while a rendered match was running.
At 200 units the two candidate simulation p95/p99 measurements were
2.133/2.439 and 2.148/2.549 ms. At 500 they were 3.006/3.330 and
3.278/3.830 ms. One tick in the latter exceeded 8 ms. There was no
consistent separation from the prior build across both measurements.
The two fixed traces represent blocked streams. They cannot establish
the cost of a flowing battle or performance on reference hardware.

### Windows latency and frame measurements

All six packaged transport cases passed, plus the two capped terminal
rounds and eight archive reads. The guest observed EOF with 63 confirmed
ticks. In `client-transport/summary.json` the synthetic 80 ms RTT case
with 20 ms jitter, 1% loss and two ticks of input delay measured
execution p95 of 175.311 and 141.849 ms across the two peers, with local
feedback at 5.142 and 5.954 ms. The slower peer exceeded 150 ms. Other
rendered checks were active. Two serial repeats after the match clients
exited measured 141.920/141.765 and 141.862/141.812 ms respectively.
Each sample contains just three software commands per peer. The repeats
do not explain the outlier or establish a latency pass. See
`serial-rtt80-{1,2}/summary.json`. Physical links and 30-minute play
are still unverified.

The 1920×1080 ordinary profiles used the Ryzen 7 3700X and RTX 2070 SUPER
development host, Godot Compatibility renderer, 60 warmup and 300 focused
measured frames per roster, one renderer at a time. The native match
audit continued in the background. See `profile-checks.json` and
`artifacts/crowd-frame{200,500}-2026-12-11.json`. All 300 wall intervals
in each run exceeded 16.67 ms.

| Walkers | Wall p95 / p99 ms | Main callback p95 ms | HUD draw p95 ms | Median draw calls | Peak resident bytes |
| --- | --- | --- | --- | --- | --- |
| 200 | 19.440 / 21.042 | 3.143 | 1.938 | 1,730 | 241,786,880 |
| 500 | 69.881 / 73.980 | 17.665 | 5.334 | 4,170 | 295,485,440 |

The 500-unit still shows one tightly packed team at the spawn. These
profiles measure the scale scene with a standard camera. They leave
crowded combat, CPU/GPU attribution and reference hardware open.
The callbacks do not account for all frame work. The engine counters
can lag, and frame budgets remain unchanged.

The two rendered clients agreed on the contested victory at tick
7,205, hash `7dadc23af13151cb`, and both returned to offline play.
The match auditor checked 22 full playbacks, 119 prefixes, 82 phases,
ten offline return playbacks and 39 deliberate corruption rejections.
See `contested-audit/summary.json`. The rendered peers used local
loopback. Neither the match nor the input probes cover a physical LAN.

## 2026-12-10 — staggered wall detours and replay movement progress

The original ordinary Move recording repeats a 26-tick position cycle
beside the Scale128 wall. The new crowd regression failed on the
frozen prior rules at its exact-arrival assertion. The candidate first
diverges at tick 407 and units 1, 2 and 4 settle at 790, 811 and 800.
The parked walker stays still, every goal is preserved, and the
independent oracle checks full terrain and relative unit sweeps.
The independent 529-case comparison preserves all prior arrivals and
571,781 historical guard hashes. Fifteen slots take up to 12 more ticks,
with no later group completion. See
`.voidfront-agent/review-wall-orbit-2026-12-10.md`.

`python tools/verify_wall_crossing.py --case orbit --tick-lead 0
--ticks 4000 --out artifacts/my-orbit` uses the original departure
times and checks exact slots and full sweeps. This run used
`--build build/headless`. Two independent Debug and Release UDP
processes received only their own orders, reconstructed identical
archives and agreed at all 4,000 ticks through state hash
`e31c06cdc70bfc34`. Four archive reads matched the live trace.
Protocol 14, content `83f9c6eeff016ee3`. The 23-case native transport
suite used 120-tick ordinary cases, with synthetic impairment and
expected error controls.

The standalone and bridge build layouts each passed 12/12 CTest in
MSVC Debug and Release. Both native readers rejected 19 malformed
replays. All 2,000 cross-build hashes and ten Release repeats agreed.
The Windows export uses the pinned 4.7.2 engine, templates and
godot-cpp revision. Godot's sandboxed import hit a safe-save error and
the scoped host build/export passed. The named package is
`artifacts/orbit-windows-2026-12-10/Voidfront.exe`.

Both rendered Windows viewpoints replayed and audited the same 4,000
ticks, ending at the viewer hash `77b7f1ee9bfe8ab4`. The viewer hash
includes the empty pending-command field. The 12-second comparison
film is `artifacts/orbit-2026-12-10/orbit-comparison-labeled.mp4`.
The three walkers visibly separate by about tick 451 in the new
film. In the old film they are still clustered at 501.

`tools/test_replay_step.gd` passed with the live scene and exported
PCK. It checks display after 40 same-goal intervals, resets on a new
goal, and clears the readout on Hold and restart. The gather and
replay guard tests also pass. In the rendered payload at tick 501,
the selected walker shows 35.0 units remaining and 5.00 units closed
over two seconds. The readout clears at arrival on tick 790. In the
26-unit control without a nudge, the selected walker displays 44.8
remaining and +0.00 at tick 800. The credit and progress panels use
recorded snapshots. These captures leave manual controls, physical
networking, larger crowd readability and production art open.

Scripted offline outcomes were at 4,462 for the player and 3,226
for the AI. Both restarts advanced another 80 ticks with AI active.
All six packaged transport cases pass. The terminal-loss fixture
verified both rounds and eight archive reads, including the guest
EOF after 63 confirmed ticks. Package fingerprints and the audits
are in `artifacts/orbit-2026-12-10/`.

The two rendered clients confirmed the contested win at tick 7,206,
hash `3a6272958fef832c`, and both returned to offline play. The
audit passed 22 full replays, 123 prefixes, 82 phases, ten offline
return playbacks and 39 deliberate corruption rejections.

The 200- and 500-unit crossing traces retain zero exact arrivals by
4,000 and are identical to the earlier guard traces. In the 26-unit
fixture, Debug and Release agree on every tick in the plain, 11-unit
and 12-unit variants. The 12-unit pulse restores all 26 final slots
by 1,251, while the other two inputs deliver 19. The independent
motion oracle checked 104,026 unit positions in each variant along
with canonical commands and full relative sweeps. The roadmap
records the exact displacement and the frozen multi-blocker route.
Four separate peer exchanges verified all 1,320 hashes per archive
with a shared input lead. With a three-tick lead, the plain and pulse
variants settle 18 and 26 walkers, and the last control arrival is
at 1,297. At a 20-tick lead both variants settle 18. The two lead
values exercise different command timings. The tick-zero inputs match
across the native readers and require a lead for the peer's initial
empty input-delay frames.

The serial 1920×1080 ordinary profiles retained 300 focused frames
after 60 warmup frames at each roster size. On the Ryzen 7 3700X and
RTX 2070 SUPER, wall-interval p95/p99 were 19.135/19.408 ms for
200 units and 66.707/70.531 ms for 500. There were 291 and 300
frames over 16.67 ms, with peak working sets of 271,986,688 and
277,188,608 bytes. The integrity audit is
`artifacts/orbit-2026-12-10/profile-checks.json`. These development
profiles leave CPU/GPU attribution, human controls and reference
hardware performance open.

## 2026-12-09 — exact clearance beside the Scale128 wall

The retained tick-2 guest group Move and tick-3 host Move left all
three active walkers idle after tick 389. The added case in
`voidfront_crowd_tests` failed at the final-slot assertion before the
fix. With exact-clearance corners available after a failed padded
search, all three reached their original positions at 807, 788 and
777. The existing swept collision oracle checks unit speed, terrain,
relative positions, and firing immobility. The added case also checks
canonical slots, health, queue state, and the stationary walker.

`python tools/verify_wall_crossing.py --out artifacts/my-wall-crossing`
audits independent native UDP peers with a 20-tick startup lead. Use
`--tick-lead 0 --ticks 4000` for the original departure ticks. Both
peers matched all 4,000 original ticks at hash `7f0439a55d1816d6`.
The same old-content inputs had no arrivals. The 1,200-tick shifted
exchange settled at 827, 808 and 797 and matched hash
`1a89d38fb9f1ee9f`. The tool checks both exact input reconstructions,
both archive readers per peer, motion through the clearance envelopes,
and remaining at each goal after first arrival. The expected-arrival
check rejected the historical stall. Tests also rejected inconsistent
binary fingerprints and a changed command tick. The 23 native
transport cases pass. These are loopback sessions with scripted input.

Both headless MSVC configurations passed 12/12 and ten Release repeats
matched the cross-build 2,000-tick trace. Both native replay suites
rejected malformed files and passed all seven output-alias cases after
running the hardlink checks outside the filesystem sandbox. Protocol 14,
content `bc46bc6c366470c0`. The independent sweep and replay details
are in `.voidfront-agent/review-wall-crossing-2026-12-09.md` and
`artifacts/wall-review-2026-12-09/movement`. The replay and native
transport logs are in `artifacts/wall-network-2026-12-09/`.

The 4,000-tick headless crossing samples measured simulation-step
p95/p99 of 2.158/2.455 ms at 200 units and 3.020/3.326 ms at 500 units
on the development host. Both scenarios ended with zero arrivals.
These timings cover the headless runs and include incidental host load.

The pinned Godot 4.7.2 bridge builds also passed 12/12 in Debug and
Release. The Debug build required a host retry after a sandboxed MSVC
PDB error. The export is `artifacts/wall-crossing-windows-2026-12-09/`.
All six files match the default local package. Both exported Windows
viewpoints played all 4,000 ticks of the live archive. Both readers
agreed with each viewer. Adding the empty pending-command field to
the live hash reproduces all viewer hashes.

Scripted offline victory occurred at 4,462 and scripted AI victory
at 3,226. Both restarted, advanced another 80 ticks, and matched
eleven native playbacks each.

Two Windows clients confirmed the scripted contested win at tick
7,205 with hash `7dadc23af13151cb`. The audit passed 22 full native
playbacks, 119 prefixes, 10 offline returns, and 39 deliberate
corruption rejections. Evidence is in
`artifacts/wall-2026-12-09/{contested,contested-audit}`.

All six packaged transport cases passed. Under the synthetic 80 ms
RTT, 20 ms jitter and 1% loss profile, scripted execution p95 was
141.830 and 141.839 ms across the two peers. The sparse loopback inputs
cover client integration. The separate terminal-loss fixture completed
both rounds and eight replay checks, with the guest receiving EOF
after 63 confirmed ticks at the final checksum boundary.

The comparison film under `artifacts/wall-client-2026-12-09/` shows
the three walkers stop together by the wall, then separate in the
current build. At tick 500 the old walkers still occupy the corner.
In both versions the bright hulls and small color patches make team
identity difficult to read at contact. The film uses a fixed camera
and covers the turn. The full viewer and native ledgers cover arrivals.

Serial 1080p development-host profiles each retained 300 focused
frames after 60 warmup frames. At 200 units, wall interval p95/p99
were 19.477/21.001 ms and 290 frames exceeded 16.67 ms. At 500 units
the figures were 67.510/69.709 ms and 300 frames exceeded budget.
Peak working sets were 237,502,464 and 293,040,128 bytes. The near
formation obscures waypoint text at both sizes. These captures are
ordinary offline views on the Ryzen 7 3700X and RTX 2070 SUPER.
Reference hardware, frame-cost attribution, physical networking
and human controls still need evidence. See
`artifacts/wall-client-2026-12-09/profile-review.json` for the independent
recalculation and `artifacts/wall-2026-12-09/profile-checks.json` for the
integrity audit.

## 2026-12-08 — opposing walkers, live map admission and mineral labels

The original simultaneous Move/Move recording started its 26-tick orbit
at 410. The focused crowd test failed on the previous rules at the
exact-arrival assertion. Inspecting the detour legs showed that at 405
both walkers discarded their blocked turns toward the same side. The
existing isolated-pair wait now applies across ownership. The revised
test checks both arrival positions, continuous clearance, unchanged
targets, health and queue state, with five nearby departure offsets.
The unchanged tick-zero fixture now arrives at 772 and 774.

Run `python tools/verify_opposing_pair.py --out artifacts/my-pair` to
repeat the live crossing. The original peer binaries rejected Scale128.
Using the new map admission with the old simulation produced a successful
1,020-tick exchange that failed the endpoint check. The final peers both
got their local Move at 20 and first translated at 21. Units 1 and 2
first touched their exact goals at 792 and 794 and stayed there. The
peer archives match the submitted commands byte for byte. Both native
readers, both live traces and the sampled path run agree. See
`artifacts/pair-integration-2026-12-08/{original,pre-fix,final-first-arrival}`.
The 23-case native suite includes a Foundry/Scale128 mismatch at tick
zero. Peers remain loopback-only. The standalone and GDExtension builds
each passed 12/12 in MSVC Debug and Release. Both readers and ten Release
repeats agreed on 2,000 hashes. Godot 4.7.2 and the pinned dependency
verified. Protocol 14, content `803da6fd2629578b`.

An independent sweep used 1,080 group crossings with one to four walkers
per side and varied timing and targets. By 2,000 ticks, 16 groups were
unfinished, down from 358. No group lost an arrival. Eighteen previously
completed groups took longer, by up to 16 ticks. All 571,781 hashes in
18 historical games matched. Two later AttackMove tests changed from
wins to mutual elimination after the earlier Move paths diverged.
In 4,000-tick runs the 200- and 500-unit opposing streams retained their
entire previous state traces and zero exact arrivals. Concurrent headless
step p95/p99 on the development host were 2.789/3.594 ms and
3.578/4.159 ms. The sweeps and dense traces are in
`artifacts/pair-review-2026-12-08`.

The named Windows package is `artifacts/crossing-windows-2026-12-08`.
The old and current 12-second crossing films share a minimap-selected
camera at (64,64). Each filmed 620-tick replay matched both native
readers. In `artifacts/pair-integration-2026-12-08/crossing-comparison.jpg`
the walkers approach together, turn, and separate on the final rules.
At contact the bright, similarly shaped hulls are still hard to distinguish.
The independently audited native ledger continues through both arrivals.

The reserve label regression failed in the previous package and passed
in the new one. Each start supplied 132 rendered views including 120
consecutive motion ticks. The old player 0 reserve overlapped workers
in 108 motion frames and the HUD in 108. In the new moving samples the
label stayed visible and clear on both starts. Two panned static views
hid the label when the site was covered or off-screen. Both final Windows
replays matched both native readers for 9,600 ticks. Source artwork
and clustered mine geometry still make the site hard to recognize,
particularly when the player 1 label moves away from the pad.
See `artifacts/pair-client-2026-12-08/{official-summary.json,review.md,reserve-in-motion.mp4}`.

The next three-walker fixture has four 4,000-tick recordings and 48
shorter prefixes checked by both configurations. In two additional
4,000-tick live runs, the ordinary and corrected streams matched their
respective native traces and exact input bytes. The host supplied one
Move in the ordinary run and three in the corrected run. The guest
supplied its same group Move in both. The first crew was still blocked
at the cutoff. The second crew had arrived by 995. See
`artifacts/pair-integration-2026-12-08/trio-live-{plain,back-3}` and
`.voidfront-agent/review-opposing-2026-12-08.md`.

Both packaged viewpoints also played the complete 1,020-tick live pair
archive. Each viewer matched both native readers through the final tick,
with both walkers healthy and stopped at the requested coordinates.
The six-worker UDP economy control confirmed 12,020 ticks. Each side
banked 1,850 after the three paid recruits and every miner made eight
or nine deliveries in the closing quarter. The six packaged transport
cases passed. The terminal-loss fixture completed its second round and
all eight archive playbacks. Scripted offline victory and defeat occurred
at 4,462 and 3,226. Each restarted, ran another 80 ticks and passed eleven
native replays. The two rendered contested clients confirmed player 0's
win at 7,205 with hash `7dadc23af13151cb`.
The audit passed 22 full native playbacks, 119 shorter prefixes, 10
offline-return checks and 39 intentional corruptions. For the pair
replay, the offline viewer hashes include the empty pending-command
count. Extending each live state hash by that field reproduced all
1,020 viewer hashes on both sides.

The serial development-host 1080p captures each had 300 focused frames.
At 200 units frame-interval p95/p99 were 19.959/22.089 ms and 267 frames
exceeded 16.67 ms. At 500 units they were 66.458/70.163 ms and all 300
exceeded it. Peak working sets were 258,244,608 and 295,743,488 bytes
on the Ryzen 7 3700X and RTX 2070 SUPER. The dense walkers obscure the
cyan waypoint text. Raw frames are in `artifacts/pair-frame{200,500}-2026-12-08.json`,
with captures alongside and resampled percentiles in
`artifacts/pair-integration-2026-12-08/profile-checks.json`.

At 80 ms simulated RTT the packaged suite measured event-to-execution
p95 of 141.777/208.506 ms for the host and guest while other jobs ran.
An isolated repeat gave 158.426/141.725 ms. First display measured
169.304/152.775 ms and immediate feedback 2.831/3.272 ms on that repeat.
Each player supplied three scripted inputs. The 150 ms execution target
remains open, alongside physical networking, human play, reference
hardware and production content. See `artifacts/pair-integration-2026-12-08/isolated-rtt80`.

## 2026-12-07 — six-worker anchor traffic on Glass Reach

The 480/2,399/4,051 recruit opening places worker 7 between loaded
worker 3 and the field, with worker 9 queued behind 3. At tick 6,639
the new path targets (1703, 2984). Worker 7 moves to x=1693 at 6,640
and x=1703 at 6,641. Worker 3 moves to (1569, 2887) at 6,642. Both
starts bank the last salvage at 8,878. On the previous build, moving
worker 7 by 41 fixed units failed, 42 cleared the queue, and four
workers made no late payments under ordinary orders. A Stop or Hold
control keeps the targeted worker in place with its cargo.

The permanent economy test checks the three paid recruits, each worker's
late deposits, per-tick cargo and bank conservation, full settlement and
mirrored receipt times. It failed against `d75e5bd`. Across 916 independent
six-worker timings, 903 formerly settled by tick 16,000 and 905 now settle.
All 180 five-worker banks at 9,000 and all 571,781 hashes in 18 older games
matched. A separate 336-case sweep with a 20,000-tick allowance went
from 329 fully settled to 331. See `artifacts/six-review-2026-12-07/official`
and `artifacts/six-sim-2026-12-07/final/routing-evidence.json`.

Two separate native UDP peers received only their owner's seven commands,
with a 20-tick input offset. The new and previous builds received the
same command bytes. Both crews now bank 1,850 at 8,898 and have zero
stock or cargo left. At 9,620 the old crews held 1,530 each, with 289
salvage in each field. Across all 12,020 ticks each peer agreed with
both native readers. Every final miner made eight or nine deposits
after its team delivered the first 1,500 gross salvage. The earlier
rules left four workers per side with zero deposits in the corresponding
window. Run `python tools/verify_mining_crew.py --miners 6 --out
artifacts/my-six-worker-game`. The default five-worker fixture still
banked 1,070 on both sides after 6,020 confirmed ticks.

Each input result is checked immediately after its execution. A live
740-tick negative control transmitted all six commands and agreed on
every hash, but the guest's Gather on empty terrain failed at tick 730.
The new verifier rejected that input. An offline control accepting the
later Gather still ended with a full bank, illustrating why an endpoint
alone cannot establish acceptance. The archives are under
`artifacts/six-lockstep-2026-12-07/{previous,six-final,rejected-gather}`.

Pinned Godot 4.7.2, template and godot-cpp checks passed. Content is
`46c1222e1b97406b`, protocol 14. MSVC Debug and Release each passed
all 12 tests in both the standalone and GDExtension builds. The native
record/replay matched over 2,000 ticks across configurations and ten
Release repeats. Windows hard-link preservation passed on the host.
The 22 native transport cases and six packaged transport cases passed.
The terminal-loss test completed its second round and eight playbacks.
The named package and six default distribution files matched by SHA-256.

Both final executable replay views matched the native 9,600-tick traces
and banked 1,850. In the original stalled scene the old anchor nameplate
crossed two hulls. The adjusted nameplate cleared them at all three zoom
levels. At tick 9,600 in the final ordinary opening, its edge still
touches worker 9 at maximum zoom-out. At close zoom the salvage label
can also intersect the replay HUD. See `artifacts/six-client-2026-12-07`.

The 1080p counterattack capture shows the five selected Striders at their
Foundry. The damage capture shows an attacker firing on the local anchor
at 992 HP. Both formerly pointed into fog. Several hulls still overlap.
The packaged player victory first occurred at 4,462 of 4,512 recorded
ticks, and the real-time AI victory at 3,227 of 3,228. Both restarted.
Each recording matched eleven native playbacks. The two audit summaries
are in `artifacts/six-lockstep-2026-12-07/{victory,defeat}-audit`.

Two rendered clients played the contested opening through anchor
destruction. Player 0 won on tick 7,164. Both clients confirmed
`ccfd861c066d7ee9` and returned to offline play. The audit bound
82 phases and 32 cargo captures to the native state, checked 22 full
playbacks, 153 prefixes and ten offline-return traces, and rejected
39 deliberately corrupted records. See
`artifacts/six-lockstep-2026-12-07/contested-audit/summary.json`.

On the development RTX 2070 SUPER, the named Windows build measured
27.824/33.176 ms frame p95/p99 at 200 units and 88.324/98.682 ms at 500.
Every measured interval exceeded 16.67 ms in both 300-frame samples.
Peak working sets were 248,696,832 and 294,567,936 bytes. Separate
4,000-tick headless crossings measured p95/p99 of 2.256/2.570 and
3.219/3.629 ms respectively. All units survived and zero arrived in
either crossing. Raw evidence is in `artifacts/six-frame{200,500}-2026-12-07.json`
and `artifacts/six-crossing{200,500}-2026-12-07.json`.

A same-session repeat tested the previous and current packages in
sequence. Median frame intervals at 200 units were 25.185 and 25.387 ms,
with p99 of 28.169 and 30.837 ms. At 500, medians were 74.303 and
76.220 ms, with p99 of 88.370 and 103.297 ms. The previous/current
runs reported focus for 300/172 frames at 200 and 147/89 at 500.
Both packages exceeded the target. The differing focus and single
repeat leave the cause of the tail difference unresolved. Raw reports
are under `artifacts/six-compare-{previous,current}-{200,500}-2026-12-07.json`.

## 2026-12-06 — five workers sharing home salvage

In each December 5 ordinary replay, three miners made their last payments
at ticks 4,460, 4,480 and 4,484. The remaining two kept the team's balance
growing to 1,150 after two 50-salvage purchases by tick 9,000. The manual
control earned 1,670. On all four recordings the new headless per-worker
payment counts, amounts and latest ticks match the independent cargo
transition CSVs. See `artifacts/five-lockstep-2026-12-06/prior-diagnostic-check.json`.
In a depletion recording both readers credited nine salvage on the last
trip at tick 41,390. In the contested match both sides had delivered 80
flux by tick 5,300. Spending 50 on research at the first anchor changed
the team's balance without changing its workers' lifetime receipts.

The two-owner version shifts every input twenty ticks to accommodate
lockstep buffering. Both peers Gather with their starting workers at 20,
train at 500 and 2,419, and select their full crews to Gather again at 730
and 2,903. Each owner submits five local inputs. With the previous rules,
separate Debug and Release UDP processes confirmed all 6,020 ticks and
banked 880 salvage apiece. On each side, three miners last moved at 4,532,
4,546 and 4,532. The archives and per-tick hashes are in
`artifacts/five-lockstep-2026-12-06/previous-exchange`.

The five-miner regression checks each worker delivers twice after tick
8,000 on both starts, including the second purchase timings 2,399 and
1,841. In the shorter 159-case timing sweep, all five delivered twice
in all 159 cases (157 previously). End stalls over 400 ticks fell from
nine to zero. Service openings with four miners passed at all 286 timings
for both selection styles. Five of the five-miner timings and two of the
four-miner timings paid less by the short cutoff. All seven depleted their
deposits when allowed to continue. The 1,737 two-worker placements retained
the prior results, as did all 571,781 hashes across 18 historical matches.
See `artifacts/five-sim-2026-12-06/final/evidence-summary.json`.

In a separate review of 90 five-worker timings per spawn over 9,000 ticks,
all 26 former end stalls cleared. The final bank rose in 80 of 180 cases,
tied in 54, and fell in 46 (largest decrease 60). With a 25,000-tick
allowance, all 90 distinct timings delivered the full deposit versus 89
before. In 29 the last delivery was later, by at most 279 ticks. See
`artifacts/five-review-2026-12-06/mutual/comparison.json` and the adjacent
depletion report. These measurements cover throughput as well as liveness.

The final two-owner run used identical command bytes to the prior run.
Both UDP peers and both native readers agreed on every one of 6,020
hashes. In the window from tick 5,020 to 6,020, the five workers on
each team made 5, 5, 5, 4 and 5 deliveries. Each bank held 1,070 at
6,020, with 819 salvage left at home. The independent ledger verified
the cargo and deposit transitions across the complete run. See
`artifacts/five-lockstep-2026-12-06/final-crew/deliveries.json`.

Pinned standalone and GDExtension Debug and Release configurations each
passed 12/12 CTests. A 2,000-tick recording matched across configurations
and ten Release repeats. Both readers passed the hard-link preservation
checks on the host. The host Debug build and export succeeded after the
sandboxed compiler reported C1902 and the editor reported a safe-save
failure. All six distribution files in the named Windows package match
the default package. Evidence is in `artifacts/five-lockstep-2026-12-06`.

The final executable played both 9,000-tick ordinary five-worker archives.
The exported replay inspector matched both native readers for the four
ordinary and manual-control streams. On four 9,600-tick six-worker streams,
116 rendered samples matched the independent worker ledger. At tick 7,200
the ordinary group had four waiting workers. Tab cycled through 3, 7, 8,
9 and back to 3 on player 0. On player 1 it cycled through 6, 7, 8, 9
and back to 6. See `artifacts/five-client-2026-12-06/six-summary.json`.
All 22 native and six packaged transport cases passed. The terminal-loss
fixture also finished two capped rounds and replayed eight archives.

In the final package the scripted attacker won on 4,469 of 4,512 ticks.
The AI won at 3,227 in the real-time defeat fixture. Both restarted, and
eleven native playbacks reproduced each recording. Both counterattack and
under-attack captures point into fog. The surviving army overlaps its
salvage label in the victory frame. See the two `five-offline-*-audit-2026-12-06`
directories and the matching PNGs.

The contested game used two rendered processes on loopback, with separate
owner inputs. Both confirmed player 0's win at tick 7,207 with hash
`5270c80733c0a323`. The audit compared 82 phases, 22 full playbacks,
127 prefixes and 10 offline returns. All 39 deliberately corrupted
variants were rejected. See `artifacts/five-contested-audit-2026-12-06/summary.json`.
In the offline victory the AI's replacement worker died carrying ten
salvage. In defeat the AI issued no worker purchase.

A second live UDP game put the six-worker failure and its recovery on
opposite sides of the same map. Each owner submitted its own ordinary
opening. Only player 0 added the 42-unit Move and subsequent Gather.
After the 20-tick input offset, all 50,376 per-worker samples on each side
matched the corresponding solo replay in position, HP, order and goal.
Both peers confirmed all 9,620 hashes. The side that intervened banked
1,850 and emptied its deposit. The other banked 1,530 and had 289 salvage
left. The separate local input archives, traces and paired endpoints are
in `artifacts/five-lockstep-2026-12-06/six-worker-exchange`. The sample
comparison is in the neighboring `six-split-trajectories.json`.

After the last network game and replay audit finished, the named Windows
package ran 60 warmup and 300 measured 1080p frames per battle size on
the development RTX 2070 SUPER. In the 200-unit case frame p95/p99 were
19.727/20.479 ms, 287 frames exceeded 16.67 ms and peak working set was
240,742,400 bytes. At 500 units the figures were 68.801/72.900 ms, 300
over budget and 296,808,448 bytes. Both samples had 300 focused frames.
In separate 4,000-tick crossing runs on the 128-square map, simulation
p95/p99 was 2.053/2.468 ms at 200 units and 2.981/3.446 ms at 500.
All units survived and zero reached their exact goals in either run.
See `artifacts/five-frame{200,500}-2026-12-06.json`, the adjacent host
reports, and `artifacts/five-crossing{200,500}-2026-12-06.json`.

## 2026-12-05 — two miners on one Gather order

On Glass Reach, park worker 3 at (1456, 1912), then send workers 1 and
2 to home salvage at tick 120. The December 4 ordinary recordings and
Stop controls cover both spawns. On the original build, the ordinary
workers' last movements were at 153 and 157. The loaded miner held ten
salvage and both workers went unpaid through 4,000. The Stop/Gather
control paid at 456 and 654. The original live two-player run confirmed
1,200 hashes and zero salvage at both anchors. Its logs and final
snapshots are in `artifacts/mineral-network-original-2026-12-05`.

On content `107fd06be1b6101f`, the incoming miner takes a four-point
detour at 159 while its teammate is extracting. The ordinary worker
pair paid at 306 and 343 and again at 547 and 566, under the original
orders on both starts. Each made 18 ten-salvage deliveries by tick
4,000. The per-worker ledgers and swept-movement checks are in
`artifacts/mineral-sim-2026-12-05/paired-results`. Run
`python tools/verify_home_deliveries.py --mineral-queue --out artifacts/mineral-check`
to exercise the same placement in two owner-input UDP processes. Their
park commands start at tick 4 to allow input buffering.

The placement sweep checked 14,799,240 unit steps and 36,998,100 relative
sweeps. All 1,737 staged positions paid twice per worker by 1,420.
Forty previously failed that threshold. Sixty-two placement summaries changed,
and four banks held ten less salvage at that cutoff. See
`artifacts/mineral-sim-2026-12-05/paired-wide.json` and its CSV.
Both versions eventually banked all 2,000 salvage at those four placements.
Three depleted sooner. At (1576, 1752), the final delivery was 309 ticks
later. See `artifacts/mineral-review-2026-12-05/paired/throughput.csv`.

The first implementation also considered an isolated extracting teammate
stationary for local routing. It changed the tick 70,807 return route in
two long guard games. A later Gather no longer had its recruited worker,
and two other games missed their previous wins. The accepted condition
requires an additional stopped or holding neighbor constraining the
passage. The 18 guard recordings reproduced all 571,781 original hashes.
The original Stop/Hold semantics, movement sweeps and eight local
searches per tick still apply.

With the old simulation and revised replay HUD, selecting the pair at
tick 176 shows no wait. At 177 it shows one worker waiting 1.0 second.
At 274 it shows two workers and a longest wait of 5.9 seconds. At
4,000 the longest wait is 192.2 seconds. The frozen-simulation review
checked all selection subsets on both starts, on ordinary and Stop
recordings, including restart. See
`artifacts/mineral-client-2026-12-05/frozen-plain-p0-groups.log`.

**Adding paid workers.** In the 6,000-tick opening, the packaged client
issued Gather at 0, trained a worker at 480, then selected all four and
issued Gather at 710. Before the assignment fix it banked 350. The
three-command input produced by F1, right-click, anchor selection and W
matched the native fixture. Selecting only the recruit banked 1,040.
On the revised rules the group keeps its current assignments and earns
the same amount as the recruit-only command. Two owner-input native
processes also tested the opening with a one-second input offset.
After 2,400 confirmed ticks, select-all reserves in the original pair
were 170 per side, compared with 350 per side for the recruit-only
native control. An earlier baseline run timed out at confirmed tick
1,657. The retry completed. Receipts are in
`artifacts/mineral-recruit-2026-12-05/prior-opening-retry`.

**Reopening service slots.** Keeping assignments exposed a separate
problem if the miner's preferred slot was occupied when its trip began.
Two inbound miners could retain one fallback slot after the original
slot cleared. A loaded worker could also remain at the field, blocking
another miner's approach. Under the final rules, a stationary incoming
miner in either situation rechecks its own preferred slot on its existing
staggered service check. Switching requires current physical clearance
and a route. At training tick 480 and all-worker Gather at 700, this
raised the 6,000-tick bank from 350 to 1,000.

Exact final content is `675367fd022565cd`, protocol 14. In 286
four-worker timing cases, no worker finished the observation with more
than 600 ticks of immobility. Fifteen worker/timing pairs delivered more
loads than on the assignment-only version and none delivered fewer.
Against the original reissue behavior, 94 delivered more, 67 fewer,
and 983 the same. An independent 552-case suite saw all four workers pay
twice in every case. All 571,781 ticks in the 18 guard games matched.
See `artifacts/mineral-sim-2026-12-05/recovery-proof.json` and
`.voidfront-agent/review-mineral-2026-12-05.md`.

Adding a fifth worker still exposes traffic failures. Among 159
two-recruit timings, the number with all five paying twice rose from
156 to 157. Cases with an end stall longer than 400 ticks fell from
17 to nine, including one newly stalled opening. The roadmap gives the
ordinary and recovery inputs for that case.

**Final Windows and lockstep checks.** Standalone and GDExtension MSVC
Debug and Release each passed 12/12 CTests. The 2,000-tick replay matched
between configurations and over ten Release repetitions. The host run
passed the replay hard-link alias tests after the sandbox denied creation
of a hard link. The pinned Godot export passed after retrying the editor's
safe-save on the host. The six named distribution files match
`artifacts/package` and `artifacts/mineral-line-windows-2026-12-05`.

The final mineral-line UDP run credited five full loads per miner on both
sides by tick 1,200. In the separate 2,400-tick recruit opening the live
peers each banked 350, and every confirmed hash matched the recruit-only
control. All 22 native transport cases and six packaged transport cases
passed. The terminal disconnect check completed two capped rounds and
eight archive playbacks. See `artifacts/mineral-line-deliveries-2026-12-05`,
`artifacts/mineral-recruit-2026-12-05/final-opening`, and the
`mineral-line-{transport,client-transport,terminal}-2026-12-05` folders.

The final packaged offline game won at tick 4,469 in a 4,512-tick capture.
The AI won the second case at 3,227. Both restarted and each complete
recording matched eleven native playbacks. The normal packaged replay
viewer on each start also matched 4,000 native mineral-line hashes. In
the exported game resources, the 480/700 F1 opening generated the same
three canonical commands as the standalone recording. Both viewpoints
matched 6,000 native ticks and showed the selected recruit's 23 payouts.
The final film and RTS-scale comparison are in
`artifacts/mineral-client-2026-12-05/preferred`. The anchor label
occludes the returning worker around 289. Worker and structure materials
still blend together at normal zoom.

**Final scale measurements.** The 1080p development-host captures ran
serially after the other renderers exited. Each used 60 warmup and 300
measured frames. At 200 units the frame p95/p99 was 20.187/21.240 ms,
with 296 frames over 16.67 ms and peak working set 241,348,608 bytes.
At 500 units it was 68.452/72.538 ms, with all 300 frames over budget
and peak working set 278,056,960 bytes. In separate 4,000-tick
128-square opposing runs, simulation-step p95/p99 was 2.058/2.255 ms
and 2.937/3.212 ms respectively. Neither stream recorded an exact
arrival. See `artifacts/mineral-line-frame{200,500}-2026-12-05.json`
and `artifacts/mineral-line-crossing{200,500}-2026-12-05.json`.
Reference hardware, human input response and physical networking remain
untested this run.

The two final packaged clients confirmed player 0's contested win on
tick 7,206, hash `3a6272958fef832c`, then both returned to offline play.
The independent native readers reproduced 22 full playbacks, 123
prefixes, 82 match phases and ten offline-return checks. The verifier
rejected 39 deliberate evidence corruptions. The inputs, screenshots
and replay audit are in `artifacts/mineral-line-contested-2026-12-05`
and `artifacts/mineral-line-contested-audit-2026-12-05/summary.json`.

## 2026-12-04 — workers delivering at the home anchor

**Reproduction.** On content `99fdf3674c079b79`, both starts of the
December 3 ordinary replay filled the miner at tick 253. Its last movement
was at 296. At 1,200 the bank was empty and the worker still carried ten.
The short manual alignment deposited ten at 375 and the next trip
stalled. A post that departed and an absent post each allowed fifty salvage
by 1,200. Debug and Release agreed through all ten ordinary and control
recordings. The independent snapshots and traces are in
`artifacts/home-review-2026-12-04/baseline/play`.

**Exact clearance near the anchor.** The ordinary corner maneuver uses
extra padding around parked units. On a blocked approach near terrain,
the exact corner can remain reachable when its padded counterpart is
inside terrain. Allowing the existing bounded search in this case
raised first deliveries from 876 to 924 of 924 placements. The original
876 kept their first-payment tick. A separate 1,500-tick sweep observed
five payments per placement, 6,421,248 unit steps and 16,053,120 relative
sweeps. All 858 field approaches, 2,420 ridge trips and 571,781 hashes
across 18 full guard games matched the previous build.
See `artifacts/home-review-2026-12-04/trial/{sweep,sustained,guards}.json`.

**Live two-player reproduction.** Run
`python tools/verify_home_deliveries.py --out artifacts/home-check` after
building both Windows configurations. Each participant supplies its own
Move at tick 4 and Gather at 120. Both mirrored routes run in the same
game. On the original executables the two peers confirmed all 1,200
ticks while both banks stayed empty. On `eeed5dcce212c56e` each miner
paid ten at 309, 521, 733, 945 and 1,157. The two stationary workers
held position throughout gathering. Each transition matched both
native readers, the live traces and the replayed archives.
See `artifacts/home-network-original-2026-12-04` and
`artifacts/home-network-2026-12-04/deliveries.json`.

**Two workers on one Gather.** A friendly post at (1600, 3072) blocks
the second miner on Glass Reach. On the first fix, one miner paid and
its teammate stayed at spawn for 4,000 ticks. The blocked static turn
was 1,344 coordinate units from the post. The useful turn around the
post was only 64 units from the miner. The final change lets the
bounded local planner choose its own lookahead on that obstructed leg.
Its eight searches per tick and collision checks remain in force.
On both starts the second worker paid at 339 and 558. The original
earner paid at 306 and 537. Tests check each individual cargo transfer.
In a 774-case sweep, both workers made two payments by tick 1,200 in
746 cases, up from 706. Every previously observed first and second
payment still occurred. In a separate sweep of 7,728 solo approaches,
7,724 made two deliveries, up from 7,556 before the run. Among the
48 newly served original home approaches, 40 met the static route
length tolerance of 1% plus two coordinate units. See
`artifacts/home-sim-2026-12-04` and
`artifacts/home-review-2026-12-04/second`.

**Final Windows build and replay.** Pinned Godot 4.7.2 and the recorded
godot-cpp revision produced `artifacts/anchor-windows-2026-12-04`.
The six distribution files there match the six in `artifacts/package`.
Standalone and Windows MSVC Debug and Release each passed 12/12 CTests.
Ten Release playbacks and the cross-configuration run matched 2,000
hashes. During the first intermediate Windows build godot-cpp reported
MSVC C1902. The retry outside the sandbox and the final build both
completed. Logs are `artifacts/home-final-{headless-debug,headless-release,windows,package}-2026-12-04.log`.

In the ordinary Windows replay viewer both player viewpoints matched
1,200 native ticks. The selected worker showed five deliveries by
1,157. For a group Gather the HUD attributed all ten deliveries to the
correct workers on each side. The pin was present on each of 36 sampled
visible outstanding destinations; a separate scouting recording checked
416 unseen, six remembered and 64 currently visible slots. The wait
counter uses recorded time and resets on movement, a new assignment or
restart. See `artifacts/home-client-2026-12-04/review.md` and
`anchor-return.mp4` beside it. The film shows two trips past the parked
worker. At the closest pass the health bar crosses the neighboring hull.
The SC2 mineral-line comparison retains clearer differences between
workers, buildings and resource deposits at this scale. Fog and edge
framing also leave the opening in a small part of the screen. The
156-frame comparison contains no audio.

Both final two-player lockstep sessions used different processes and
owner-only inputs. Omitting the remote commands diverged at tick 5.
Under one group Gather the first miner on each side paid ten at 306,
537, 742, 947 and 1,152. Its teammate paid at 339, 558, 762, 967 and
1,172. Each bank ended at 100. Four native readers across the two
sessions and the live and archive traces agreed throughout. Run the
same verifier with `--miners 2` for group orders. See
`artifacts/home-final-network-{solo,group}-2026-12-04/deliveries.json`.

Both scripted offline matches restarted at tick 80. Player 0 won at
4,469 in a 4,512-tick capture. The AI won at 3,227. Each recording
matched eleven native playbacks. The defeat recording has no AI worker
purchase, so the optional recruit-delivery verifier rejected that
specific claim. Its entire trace matched the December 3 defeat recording.
The attack-warning camera captured mostly fog. The outcome is verified
by the simulation and replay. See `artifacts/home-victory-audit-2026-12-04`
and `artifacts/home-defeat-standard-audit-2026-12-04`.

**Transport and full match.** Twenty-two separate-process native cases
passed, including seven expected errors. The six packaged cases covered
clean play, 80 and 160 ms simulated RTT, a held frame, incompatible
delay and disconnect. The terminal-loss case retained four archives from
two capped rounds. The two packaged processes in the contested match
confirmed player 0's anchor victory at 7,205 with hash
`7dadc23af13151cb` and each returned to offline play. Its 44 commands,
82 audited phases, 22 full native playbacks, 119 native prefixes, ten
offline-return checks and 39 rejected evidence corruptions are in
`artifacts/home-contested-audit-2026-12-04/summary.json`. These are
scripted, host-local tests. Human play, physical-network conditions
and the 30-minute match gate remain open.

**Scale and frame pacing.** In serial 1080p runs on the development
Ryzen 7 3700X / RTX 2070 SUPER, each count had 60 warmup and 300
measured frames. At 200 units, frame p95/p99 was 19.275/20.617 ms and
269 frames exceeded 16.67 ms. At 500 units it was 68.481/71.732 ms and
all 300 exceeded budget. Peak process working sets were 252,768,256 and
296,800,256 bytes. In separate 4,000-tick native opposing-stream runs,
simulation step p95/p99 was 2.049/2.542 ms at 200 and 2.899/3.210 ms
at 500. All units survived. Zero reached their assigned destination in
either run. The 200-unit case last moved at 1,619. The 500-unit case
still had movement at 3,998. Raw data and the profile verifier are in
`artifacts/home-crossing{200,500}-2026-12-04.json` and
`artifacts/home-frames-2026-12-04.json`. Reference hardware and
successful representative crowd traversal remain open.

## 2026-12-03 — salvage collection past a parked worker

On Glass Reach the ordinary three-command recordings from December 2
failed on both starts under content `ef75e665c96d74fe`. The worker last
moved at tick 474. At 1,800 the salvage reserve, hold and bank showed zero
extraction or delivery. Reissuing Gather or sending the miner directly to
its assigned slot also failed. The manual alignment control paid at 1,234,
the moving-post control at 1,201, and the absent-post control at 1,068.
The independent baseline covers 12 recordings of 1,800 ticks in both
native readers. See `artifacts/miner-review-2026-12-03/baseline/proof`.

**Movement and the economy.** The intermediate-turn change, content
`4acd3c407e1a5205`, brought the original miner to the service slot at
491, extracted at 501, filled the tenth unit at 591 and deposited at
1,086. It served 832 of 858 ordinary near-deposit placements, up from
700. In the 26 remaining placements a different slot required a direct
approach close to both the stationary worker and the deposit. The
combined version, `99fdf3674c079b79` on protocol 14, uses the existing
bounded group search for that close final approach. All 858 ordinary
trips now pay. All 700 originally successful trips kept their first
payment tick. The 26 new direct approaches reach the slot at 510–512
and first pay at 1,103–1,106 on the canonical replay clock.

The representative intermediate approach traveled 979.533 coordinate
units against a 946.812 shortest continuous path. For the final 26
direct approaches, executed length was 1.00035–1.04259 times the
independent shortest path. Six met the static 1% plus two-coordinate-unit
yardstick. General dynamic route quality remains open.
See `artifacts/miner-sim-2026-12-03/final-lengths/results.json`.

Ten of 18 complete historical guard games kept their baseline tick hashes.
In the other eight the first difference at 14,399 or 14,421 was a miner
routing change. The miner reached its service point 191–323 ticks sooner
and still carried ten at the original match endpoint. Balances, HP,
combat targets, cooldowns, production, winner and outcome tick agreed
through the differing suffixes. The new path changed local vision. In
one mirrored pair a friendly Strider yielded a step to the returning
worker at 14,792. The final-leg change preserved all 571,781 guard ticks
from the intermediate build. Both candidates also preserved the 628,800
neighboring-formation ticks. See the review's `trial/semantics.json`
and `artifacts/miner-sim-2026-12-03/near-face`.

**Recorded worker activity.** Select the miner and press F to follow its
rendered position, including while stepping with N. A manual pan, minimap
click or Home releases the camera. The viewer also shows the worker's
activity and latest delivery. The first export simultaneously displayed
“Returning 10 salvage to anchor” and “Gather (mining)” on the extraction
that filled the hold. The corrected export says “Gather (load collected)”
on that tick. The next tick shows the return journey. A second recorded
miner exhausted a deposit on pickup of its ninth salvage at 41,337 and
paid nine at 41,390. Both native readers agreed through all 41,390 ticks.
The replay tests also checked a three-flux manual return, reissued Gather
with equal adjacent work counters, reselection, restart and camera release.

Both viewpoints in the unmodified corrected EXE agreed with standalone
Debug and Release on all 1,800 ticks. Final hashes were `355e57ea8d906318`
and `1879653ae39fabe3`. The selected-worker captures at 720p and 1080p
included 38 native prefix checks per viewpoint. The edited 9.8-second
film is `artifacts/miner-client-2026-12-03/miner-delivery-final.mp4`,
cut from 1600×900 playback. The selection outline and individual receipt
are legible. At closest approach the two pale hulls overlap each other
and the salvage pile. See the same-scale SC2 mineral-line comparison in
the client review and the independently decoded transition frames in
`artifacts/miner-review-2026-12-03/final/visual`.

**Live commands.** Separate Debug and Release UDP processes each received
one owner's input file. Live sessions moved the two opening Move orders
from tick 0 to 4 for startup buffering. On both spawns the original bend
case paid at 1,087 and the direct approach at 1,105. On the last tick
before payment the miner held ten and the bank was zero. Immediately
afterwards cargo was zero and the bank ten. Both peers reconstructed all
three commands and confirmed all 1,300 ticks in each of four sessions.
Playing a single owner's inputs alone diverged at tick 5. Four pairs of
old and current peers rejected the content mismatch before advancing.
See `artifacts/miner-runtime-2026-12-03/combined-{miner,direct}-p{0,1}`
and `mixed-versions` alongside them.

The native fault suite passed all 22 cases. Eight ordinary successes
ran 120 ticks. Seven successful fault cases ran 100. The remaining
seven exercised expected failures. The verifier now records the requested
limit and each failed peer's executed tick count. The earlier December 2
ledger's blanket 120-tick description of successful fault cases was
incorrect. See `artifacts/miner-transport-2026-12-03/summary.json`.

**Build and match checks.** MSVC Debug and Release each passed all 12
CTests in both the standalone and client builds. The two configurations
and ten repeated playbacks agreed across 2,000 ticks. The sandboxed
Debug attempt reported MSVC C1902 and the first Godot export failed a
safe save. The pinned Windows toolchain completed both after rerunning
with access to the compiler's PDB service and Godot's export files.
The final six-file export is `artifacts/delivery-windows-2026-12-03`.
Each of the six generated default distribution files in
`artifacts/package` matches its named counterpart byte for byte.

On this export the accelerated offline player won at 4,469 in a 4,512-tick
recording. The economic AI won its real-time game at 3,227. Both matches
restarted and advanced another 80 ticks. Each full command recording
matched eleven native playbacks. SHA256 receipts in both capture host
files identify the executable, PCK and DLL before and after play.
The earlier package's defeat screenshot looked into fog and missed the
attack on the player's anchor. No direct human playtest was performed.

The corrected EXE passed six packaged transport cases. At 80 ms simulated
RTT, three software inputs per peer gave p95 execution of 137.333 and
137.104 ms, first display of 161.479 and 168.415 ms, and local feedback
of 15.764 and 15.528 ms. Other scripted clients were running on the host.
Separate terminal-loss verification played two capped rounds and
replayed eight archives. The guest saw EOF at 64 with 63 ticks confirmed.
The results are loopback evidence only.

Two processes running the corrected named package used 44 player
commands in the contested Glass Reach fixture. Both confirmed victory
for the host at tick 7,205, hash `7dadc23af13151cb`, and returned to
offline play. The audit matched their byte-identical archives to 22 full
native playbacks, 120 replay prefixes and 82 phase snapshots, checked
ten offline-return playbacks and rejected 39 deliberately corrupted
inputs or observations. The guest's result banner identifies its lost
anchor while the camera faces fog. See
`artifacts/delivery-contested-audit-2026-12-03/summary.json`.

**Scale.** The development PC's serial 1080p frame profiles used 60 warmup
and 300 measured frames per size. At 200 and 500 units respectively the
wall frame p95 was 20.208 and 69.526 ms, and p99 was 21.291 and 71.034 ms.
All 600 measured intervals exceeded 16.67 ms. Peak process resident memory
was 240,971,776 and 278,138,880 bytes. The independent native 4,000-tick
opposing-stream runs took 2.799 and 4.081 ms at p99 per simulation step.
Both streams still had zero exact arrivals. The host is the Ryzen 7 3700X
with RTX 2070 SUPER. These captures record neither reference-hardware
performance nor physically displayed input latency.
See `artifacts/delivery-frame{200,500}-2026-12-03.json` and
`artifacts/miner-review-2026-12-03/final/frame-independent.json`.

## 2026-12-02 — a parked walker at a Foundry ridge turn

The previous Debug and Release readers on content `7ff4fd1ffafd33c9`
reproduced the December 1 corner-post replays on both spawns. Plain and
reissued Move last advanced at 177 and remained short at 1,800. Without
the post, arrival was 232. Moving the post at 300 gave arrival at 355.
The manual via and queued destination gave arrival at 381.

The final simulation uses protocol 14 and content `ef75e665c96d74fe`.
Both native configurations reached the original destination at 247 with
three ordinary commands and no movement by the parked ally after its
initial arrival. The ten original and control inputs account for
18,000 ticks across both spawns. See the independent baseline and final
receipts in `artifacts/ridge-review-2026-12-02`.

An independent geometry sweep covered two ridge ends, both starts and
nearby positions. Plain Move completed 2,420/2,420 trips, up from 1,574.
All 140 feasible control trips completed with their expected stance or
interruption, and all 20 occupied destinations stayed blocked. Against
an independent shortest continuous route, the executed length ratios
were 1.01954 median, 1.11445 p95 and 1.19617 worst. Applying the existing
static tolerance of 1% plus two coordinate units to these parked-post
trips, 1,312 exceeded it. Dynamic route quality remains open.

The final build retained every hash across 524 neighboring formation
recordings (628,800 ticks) and 18 guard games (571,781 ticks), as well
as the prior results for 1,440 formation permutations, 2,304 corridor
cases and 3,600 crossing cases. The broader private candidate also
finished the ridge trips but changed eight guard traces. In one case a
miner reached its service goal sooner around an enemy worker. The final
condition confines the change to the footprint near the terrain bend.

**Windows replay playback.** At 720p the selected traveler's bar had
109 light outline pixels at 178 while the post had none. Selecting the
post at 179 transferred the border. The 1080p mirrored view also
distinguished the two units. The HUD reads the snapshot's movement flag
even at a paused or final tick. The exported step and guard tests cover
moving, stationary, Stop, Hold, Attack Move, queued orders and a replay
that ends mid-stride. The two unmodified exported EXE views matched
both standalone readers for all 1,800 ticks on old and final rules.
See `artifacts/ridge-client-2026-12-02` for the scene receipts, both
`final-package-p*/audit` folders and the 6.9-second `ridge-passage.mp4`.

In the side-by-side film the revised traveler separates from the post
and crosses the ridge. Both pale hulls still merge on approach. The
retained Blizzard mineral-line image shows more visible team-colored
panels and dark joints at this scale. The HUD test and footage cover
recorded playback. Physical input response and production art remain open.

**Build and package.** Pinned Godot 4.7.2, templates and godot-cpp
`05057de7` passed the toolchain checks. Final MSVC Debug and Release
each passed all 12 CTests in both the standalone and client build
layouts. `tools/verify.ps1` compared 2,000 ticks across configurations
and ten repeat playbacks. Its first sandboxed attempt encountered MSVC
C1902 in godot-cpp. The final Windows log is
`artifacts/ridge-runtime-2026-12-02/final-windows.log`.

The previous shared export directory retained two Godot temporary files.
`tools/package.ps1 -Name ridge-windows-2026-12-02` staged the export
in a fresh directory and published precisely the six distribution files
after verifying the Release bridge. An existing snapshot name was
rejected before build, with its PCK hash preserved. The six current
payload files also match those in `artifacts/package`. All six packaged
transport cases ran against the named copy using
`tools/verify_client_network.py --package artifacts/ridge-windows-2026-12-02`.

**Offline outcomes.** The scripted player destroyed the enemy anchor at
4,456. The victory recording continued to 4,512, including 56 terminal
ticks. The economic AI won its real-time match at 3,227. Both games
restarted and advanced another 80 ticks. `verify_match_capture.py` now
reports the first outcome tick separately from recording length. Both
audits compared every hash over eleven native playbacks each. The
optional recruited-worker debit-and-delivery check found no qualifying
delivery in the defeat recording. The full outcome and economy audit is
in `artifacts/ridge-{victory,defeat}-final-audit-2026-12-02`.

**Live ridge commands.** Two separate Windows processes reenacted each
start in both rulesets. Moving the two initial orders from tick 0 to 4
allowed the input buffer to fill. The destination order stayed at 150.
All four sessions confirmed 320 ticks. In the final sessions, each
traveler stopped at its exact destination at 247 and stayed there through
320. The independent reviewer also gave the host an empty input file
and reconstructed all three guest commands over UDP. Both archives and
all state hashes matched. Four mixed-version peer pairs rejected the
content mismatch before advancing. See `artifacts/ridge-runtime-2026-12-02`
and the independent receipts in `artifacts/ridge-runtime-review-2026-12-02`.

The 22 native transport cases covered 15 completions and seven expected
failures. Each successful case ran 120 ticks. In the 240-tick packaged
test at 80 ms simulated RTT, three software inputs per player gave p95
execution at 141.793/141.825 ms, first presentation at 153.120/153.179 ms
and local feedback at 3.553/3.654 ms. The disconnect archives retained
52 matching ticks. The separate terminal-loss fixture played two capped
rounds, replayed eight archives and observed guest EOF at tick 64 with
63 ticks confirmed. Physical networks, a 30-minute complete match and
human responsiveness remain open.

**Contested match.** Two rendered processes in the named export issued
44 canonical orders, completed production and combat, and confirmed
the host's victory at 7,217 with hash `88e2c0fca0dadddd`. Their archives
were byte-identical. The audit verified 22 full native playbacks,
120 prefixes, 82 phase snapshots, 32 cargo views and ten offline-return
playbacks. It rejected 39 deliberate corruptions. At the guest's outcome
the banner identifies the lost anchor while the camera faces fog. The
six-unit queued combat view shows overlapping hulls and waypoint lines.
See `artifacts/ridge-contested-audit-2026-12-02/summary.json`.

**Scale128.** The 4,000-tick opposing-stream profiles still ended with
zero arrivals and all walkers alive at both sizes. Native simulation
step p95/p99 was 2.137/2.461 ms at 200 and 2.952/3.164 ms at 500.
The 1080p Windows client was measured separately, in serial runs on the
RTX 2070 SUPER development host after the match and replay checks.
Each hidden-window run used 60 warmup frames and 300 measured frames.

| Walkers | Frame interval p95 | Frame interval p99 | Frames over 16.67 ms | Peak resident bytes |
| ---: | ---: | ---: | ---: | ---: |
| 200 | 19.494 ms | 20.781 ms | 185/300 | 245,276,672 |
| 500 | 66.560 ms | 69.096 ms | 300/300 | 287,064,064 |

The verified raw captures are `artifacts/ridge-frame{200,500}-2026-12-02.json`.
The frame budget remains open on representative hardware. The 2,420 ridge
arrivals cover a different geometry from the opposing streams.

**Next recordings.** Both native configurations verified the
three-command Glass Reach mining stall at 474, and a control that banks
ten salvage at 1,234. Twelve recordings covered 21,600 paired tick hashes
and 158 prefix snapshots. The Foundry pair-orbit witness repeats from
229 every 26 ticks. A one-unit post pulse at 240 changes the pair's
arrivals to 261 and 265 on both starts. The four miner and four orbit
VFRs stamped with this content are in `.voidfront-agent/replays`.
The roadmap gives the ordinary orders and the intermediate controls.

## 2026-12-01 — reached orders, firing on the death tick and neighboring formations

**Foundry duel.** The November 30 Move and Stop files contain two orders.
The November 30 Debug and Release readers reproduced the one-sided loss
on Move. On `7ff4fd1ffafd33c9` both controls produced the same full trace.
Both units take their first hit at 193 and die at 313. The independent
96-recording corpus covered both players, reissuing a Move on the firing
tick, an exact or one-unit-away destination, queued duplicate waypoints,
promotion to Attack Move, explicit replacements and reissuing formation
slots. It compared 26,380 tick hashes and 148 prefix snapshots including
queue contents. See `artifacts/arrival-review-2026-12-01/{baseline,candidate}`.

For the live UDP control, the same two orders executed at tick 4 to
allow the input buffer to fill. Two stock Windows peers, one Debug and
one Release, confirmed 360 ticks per run. Previous Move ended with
health 0/100. Revised Move and both Stop controls ended at 0/0 on 317.
The guest had only its own commands. The verifier checked command bytes,
timing coverage, both live traces and both resulting archives against
native replay. See `artifacts/arrival-runtime-2026-12-01/{before,first,final}`.

**Screen input.** The pinned script-capable Godot executable loaded the
frozen PCK and its Release bridge. Software mouse events selected one
walker and issued five orders in the normal Scale128 scene. At both
1280×720 and 1920×1080, a second click on the same rounded screen pixel
sent (4800,16063) at tick 48, exactly the walker's current position.
It previously remained in Move. On the revised scene the next snapshot
reported Stop. At tick 52 an exact Move, a queued duplicate and a queued
trip to (5053,16323) now produce travel on tick 53 and arrival on 64.
The previous arrival was 65. Both native readers reproduced all 90 hashes
in each capture. See `input-*` under the three runtime directories above.
The packaged EXE separately ran the replay and the complete match fixtures.

**File compatibility.** A legacy VFR1 recording of the original duel has
no content stamp and gives a different winner under the same protocol.
New native offline recordings for every map use the 36-byte VFR3 header.
Both current Foundry recorders produced identical bytes and each old reader
rejected them. The two new readers retained VFR1 and VFR2 playback.
`tools/verify.ps1` passed in the Windows build, including 19 malformed
inputs and seven filename alias checks per configuration, 2,000 equal
tick hashes and ten repeat playbacks. Four old/new UDP pairs rejected
the content mismatch before advancing. Both normal build layouts passed
12/12 CTests in Debug and Release. An initial sandboxed MSVC Debug build
failed with C1902. Two test setups that relied on the broken Move behavior
were corrected and the full independent crowd ledger now observes the
departure shot at 185. It passed 20 runs and rejected 23 corrupted ledgers.
See `artifacts/arrival-runtime-2026-12-01` and
`artifacts/arrival-review-2026-12-01/official-recorder`.

**Neighboring slots.** In the original two-trio recordings the leading
walkers settled at 252 and 273. Both middle walkers repeated their approach
through 1,200. At 768 fixed units of row separation, the new planner
lets each finish at 294. It makes the exception only for two friendly
unqueued Moves on their last static route leg, and only for replacement
plans into a narrow gap between stopped neighbors. It includes detours
and current waypoints in the separation test. In 2,880 ridge trials an
endpoint-only experiment classified 33 bending routes as disjoint when
they entered the other approach. The final rule kept all previous arrivals
and full swept clearance. Both players together reenacted all four trios
in a 420-tick session with 24 commands. All 12 units arrived, up from eight.

| Checked cases | Previous | Final |
| --- | ---: | ---: |
| 334 translated groups with six settled | 134 | 324 |
| 1,440 permutations complete by 760 | 1,402 | 1,402 |
| 3,600 crossing pairs, individual arrivals | 7,200 | 7,200 |
| Last of 198 movers in independent trios on a 200-unit roster | 135 | 124 |
| Last of 498 movers in independent trios on a 500-unit roster | 135 | 125 |
| Opposing-stream arrivals at 4,000, 200 / 500 units | 0 / 0 | 0 / 0 |

Across the expanded set of 524 recordings, the private simulation and
both official readers agreed on 628,800 tick hashes and all endpoint
unit states. All 504 feasible groups finished. The 20 failures require
overlapping final footprints. The prior 18 guard games matched all
571,781 state hashes. The measured search maximum remained eight per
tick. Concurrent development-host headless crossing runs measured
simulation p95/p99 of 2.756/3.134 ms at 200 and 4.027/4.849 ms at 500.
See `artifacts/arrival-{sim,review}-2026-12-01` and the final runtime
directory for the unchanged dense crossing goals.

**Rendered combat.** The previous package showed both death clips but
neither beam from the fatal volley. Two full native readers matched every
tick of the revised 800-tick Windows playback. At 20 fps the final film
shows both teams firing on tick 313 and the beams gone on 314. In paused
single-step playback they persist through 314 and clear on 315. The rig's
tool tip supplies the origin. For a moving target, four earlier impacts
landed up to 0.1213 world units behind its displayed center. Across five
interpolation fractions all 110 revised impacts landed within 0.00000025
world units. Three 7,224-tick fog checks included deliberately hidden
targets and shooters. The final packaged duel's audio track was silent.
Destruction of an anchor still clears the target ID on its last tick.

I inspected the sampled combat frames, the 1080p victory frame and the
retained SC2 mineral-line reference. The two colored beams can be told
apart at normal zoom. Both players' cream hulls still share a silhouette,
and the fallen units lose contrast against the floor. The SC2 reference
retains visible team color and dark joints on small workers. The revised
film is `artifacts/arrival-client-2026-12-01/current-position-final.mp4`.
The independent visual receipt is in `artifacts/arrival-review-2026-12-01/visual`.

**Complete games and transport.** The final frozen export is
`artifacts/arrival-final-windows-2026-12-01/Voidfront.exe`. Its six
distribution files match the ordinary package. The scripted offline
player won at 4,512 (`ba108f70f9684049`). In the separate 20 Hz game
the AI won at 3,227 (`f310d1f335c4c917`). Both restarted. Eleven
native replays matched each full recording, and the audits rejected
13 and 11 altered results. The defeat fixture kept its camera across
the map after issuing an order. The counterattack and anchor-under-attack
stills mostly show fog. The anchor's damage is established by the
recording, while the attack's on-screen readability remains unchecked
in those captures.

The 120-tick native suite passed 22 fault and compatibility cases. Six
rendered transport cases passed, including 80/160 ms RTT, a withheld frame,
delay mismatch and disconnect. At 80 ms RTT with 20 ms jitter and 1%
simulated loss, the packaged clients each applied three software inputs.
Event-to-execution p95 was 150.581/146.174 ms. Immediate visual feedback
was 8.723/6.156 ms p95 and the first displayed execution was
166.519/162.400 ms p95. This was loopback during concurrent verification.
The host-side execution sample exceeded the 150 ms target. A separate
two-client rematch preserved eight archive playbacks, including a guest
EOF after 63 confirmed ticks in the second round. See the dated
`arrival-{net,client-net,terminal,victory-audit,defeat-audit}` directories.

After rendering finished, six serial 240-tick native peer trials ran
the delay study. At 80 ms configured RTT and a two-tick buffer, p95
from generated command to execution was 102.197/101.353 ms. The packet
relay dropped 31/24 packets in those directions. These timings exclude
Godot input and rendering. See `artifacts/arrival-delay-2026-12-01`.

Two rendered Windows clients played a contested Glass Reach game to the
first victory at 7,218 and agreed on `80b9878b0e55195a`. Both returned
to offline play. Their 44 commands and cargo views passed the two-player
audit with 22 full native runs, 123 prefixes, 82 phase snapshots, 32
cargo captures, 10 offline-return runs and 39 rejected corruptions.
The original recordings and PNGs are in `artifacts/arrival-contested-2026-12-01`.
The independent native playback results are in
`artifacts/arrival-contested-audit-2026-12-01/summary.json`.

**Development PC performance.** After the match audits finished, the final
Windows game ran the ordinary Scale128 profile at 1920×1080 on the RTX
2070 SUPER. Each roster had 60 warmup frames and 300 measured frames.

| Units | Frame interval p95 | Frame interval p99 | Frames over 16.67 ms | Peak resident memory |
| ---: | ---: | ---: | ---: | ---: |
| 200 | 19.384 ms | 20.143 ms | 211/300 | 242,167,808 bytes |
| 500 | 65.352 ms | 67.664 ms | 300/300 | 273,936,384 bytes |

Both p99 values exceed the 16.67 ms budget. The captures are in
`artifacts/arrival-frame{200,500}-2026-12-01.json` with separate host
receipts. The reference Ryzen 5 5600 / RTX 3060 has yet to be tested.
The independent reviewer checked focus, process IDs and prelaunch payload
hashes. At 500 units the main script alone took 16.250 ms p95, with
4,165–4,170 draw calls and roughly 2.44 million primitives per frame.
There was no GPU timing or complete CPU frame breakdown. The raw-sample
audit is in `artifacts/arrival-review-2026-12-01/performance/summary.json`.
Human play, balance, physical-network soak, content, terrain, final sound,
and independent shipping approval remain open.

**Next reproducible failure.** The four December 1 corner-post files in
`.voidfront-agent/replays` capture a parked ally blocking the first static
waypoint of another walker. Both Debug and Release binaries from both
build layouts replayed the ten ordinary and control recordings. All
72,000 full-playback tick hashes and 680 prefixes matched. With the ally
still parked, sending an explicit waypoint at 300 and queuing the original
goal reaches it at 381. The matching unassisted traveler last moved at 177
and stayed stuck through 1,800. See the roadmap for the exact coordinates.
A separate three-walker 26-tick cycle is recorded in
`artifacts/arrival-review-2026-12-01/next-pulse`. Shifting the settled
third walker one fixed unit on 240 and back on 241 let the original two
orders finish at 261 and 265. The same pulse one tick earlier or later
did not resolve it.

## 2026-11-30 — a narrow formation slot under simultaneous movement

In the November 29 three-walker recordings, the first two walkers settle
at ticks 212 and 233. Their centers are 258 fixed units apart. The prior
rules missed the second holder when searching for a local route and the
third walker repeated a 64-tick orbit. It traveled 26,172 fixed units
in the last 1,000 ticks. The assisted controls arrived at 391. Both
spawns reproduced in the previous Debug and Release readers. The
independent check covered 71,730 relative swept intervals over four
recordings. See `artifacts/trio-review-2026-11-30/stock`.

With the slot fix, the three ordinary orders settled at 212, 233 and
254. Under simultaneous arrivals in neighboring groups, a moving body
1,344 fixed units away could veto a route because its spatial bucket
extended into a 1,280-unit planning window. At the second checkpoint
the replacement route tests the observed span between that body's tick
start and current center. This refinement applies to goals in the
gap between the stationary holders. The per-tick search cap stays eight.

| Executed cases | November 29 | Slot fix | Slot and window fixes |
| --- | ---: | ---: | ---: |
| Reachable controlled slot trials complete | 1,656/2,016 | 2,016/2,016 | 2,016/2,016 |
| Complete varied two- to four-walker formations | 1,244/1,280 | 1,260/1,280 | 1,260/1,280 |
| 200-unit roster, movers home at 750 | 132/198 | 160/198 | 198/198 |
| 500-unit roster, movers home at 750 | 332/498 | 360/498 | 498/498 |
| Opposing streams home at 4,000, 200 / 500 units | 0 / 0 | 0 / 0 | 0 / 0 |

The 200/500 simultaneous-slot trials use 66/166 separate groups and
two idle units. All ordered walkers settled by 135 under the final
rules, with maximum measured search waits of 4/17 ticks. In the more
closely spaced two-group trials, 84 of 124 finished, up from 50 on the
slot fix alone. The 3,600 close moving-traffic controls retained their
results. All 1,402 previously complete six-walker formations finished
by 760. All 288 deliberately occupied destinations stayed inaccessible.
Private final Release measurements on the development PC gave headless
p95/p99 tick times of 2.099/2.541 ms at 200 and 3.417/3.824 ms at 500
during the opposing-stream test. Other development work was running.
See `artifacts/trio-review-2026-11-30/review.md` and
`artifacts/trio-sim-2026-11-30`.

For the paused viewer, the former ordering advanced a fresh Hold clip
to 50 ms immediately and 100 ms on the following tick. The corrected
order showed 0 and 50 ms. A 620-tick combat replay matched every
native state during single and burst stepping. Across 460 post-initial
clip changes, including eight deaths, each new clip started at zero.
The first two beams remained visible at 97 and 98 and expired at 99.
The rendered tick-by-tick comparison is
`artifacts/trio-client-2026-11-30/stance-steps.png`.

The PCK also passed the picker and manual stepping test with a fresh
620-tick combat recording. Previously, asking Godot to play a clip that
was already playing kept its phase. The new test caught 21 missed hit
restarts. It checks the first pose on a fresh hit, continuation on an
undamaged tick, attack priority on simultaneous fire and damage, and
redrawing a paused frame. A second Foundry recording showed all 23
consecutive hit events restarting. See `artifacts/trio-client-2026-11-30/frozen`.

Two stock Windows UDP peers, one Debug and one Release, exchanged the
formation orders on loopback. Each guest's input file omitted all host
commands. In the six-walker scenario, the twelve local commands put
both trios in position at 212, 233 and 254. In the twelve-walker case,
24 commands put all four trios in position at 252, 273 and 294.
Every peer confirmed tick 512. The verifier compared each full trace to
both native readers, checked each resulting archive's commands, map,
content and timings, and replayed it in the opposite configuration.
See `artifacts/trio-runtime-2026-11-30/{final,coupled}/network`.
The baseline captures use frozen November 29 simulation/session libraries
with the new CLI input provider. Both teams still had one walker circling
at 512. Four cross-revision peer pairs rejected incompatible content at
zero ticks. Both directions of replay incompatibility were also exercised.

For the recording-limit regressions each peer held a valid input file
within the VFR limits. Together their commands exceeded a single archive.
The former writer saved one command of the overflowing turn at the
100,000-command limit and two commands at 64 MiB. Both malformed game
histories loaded successfully. Their last state disagreed with the live
simulation. The new writer saved exactly 99,999 commands through 3,127
and 65,152 commands through 2,038, respectively. The latter archive was
67,106,592 bytes. Both sides' resulting files matched independent
whole-turn reconstruction, and opposite native readers matched the hash
traces. The session error reports the last recorded tick. The live
simulation had advanced one tick further. See
`artifacts/trio-client-2026-11-30/network-review`.

The nine-second comparison film uses 183 frames from two actual
Windows package recordings. At normal 1280×720 framing, the three
settled walkers' 29-pixel health bars share one X coordinate, spaced
15.5 pixels vertically. They make the three units easier to count than
their overlapping cream hulls and legs. The default replay camera also
places part of the right ground label behind the minimap. The retained
SC2 mineral-line screenshot shows the blue of small worker bodies
against darker joints, paving and grass. The Voidfront test arena has
uniform ground and bright repeating wall marks. These observations
describe the sampled views. The film and independent visual review are
in `artifacts/trio-runtime-2026-11-30/narrow-formation.mp4` and
`artifacts/trio-review-2026-11-30/review.md`.

The packaged scripted player destroyed the opposing anchor at 4,512,
hash `ba108f70f9684049`. In the separate real-time match, the AI won
at 3,227, hash `50dc9ed1db49fd4f`. Both clients restarted successfully.
One Debug and ten Release playbacks matched every tick for each match.
The standard victory and defeat audits rejected 13 and 11 altered reports.
The optional recruited-worker debit-and-delivery check found no such
delivery in the defeat recording. See `artifacts/trio-{victory,defeat}-audit-2026-11-30`.

The native 100-tick loopback suite passed all 22 transport cases plus
ten repeat playbacks. Six packaged transport cases passed at a 120-tick
cap, including delay mismatch, withheld input and disconnect. A separate
two-client lobby run preserved both capped rounds and all eight archive
playbacks when the guest saw EOF after 63 confirmed ticks. The short
transport suites ran alongside other work. See
`artifacts/trio-net-2026-11-30`, `artifacts/trio-client-net-2026-11-30`
and `artifacts/trio-terminal-2026-11-30`.

The first full contested game reproduced the incomplete November 29 run.
Player zero's fixture validated fixed point (2048,2560), exactly on a
cell boundary. Projecting the ground point to the window and back sent
(2047,2560). Both native readers returned InvalidPlacement on snapshot
3,291, with the bank still at 480. Both clients kept the same 12,000-tick
archive. The funded two-client repro confirmed that B was armed, three
workers were selected and the click fell outside the HUD. The fixture
now checks and clicks the center of the chosen cell using the same input
path. In the short rendered repro both Foundries appeared and each player
paid 100 salvage. See `artifacts/trio-contested-2026-11-30` and
`artifacts/trio-client-2026-11-30/build-input`.

The final export with the corrected fixture is
`artifacts/trio-verified-windows-2026-11-30/Voidfront.exe`. It ships
PCK `d426f709bcb382a7b1a53b31e1788acd7a3ef66b20d57fc944a0d7f4bfc6c42b`.
Its 801-tick focused two-client construction trace matched both native
readers. Fresh offline matches on that export produced a player win
at 4,512, hash `ba108f70f9684049`, and a real-time AI win at 3,228,
hash `9ff3df329ef7e504`, both with restart and eleven native playbacks.
The revised package also reproduced all 512 ticks of the formation
recording in the Windows viewer and passed the packaged hit-retrigger
and malformed-turn checks. See `artifacts/trio-verified-{victory,defeat}-audit-2026-11-30`
and `artifacts/trio-runtime-2026-11-30/verified/viewer-audit`.

On that same export the repaired, two-client contested match reached the
host's victory on tick 7,224 at hash `01da1dff867b2371` on both peers.
The recordings contain 44 commands. Both players paid for a Foundry,
researched, canceled a purchase and produced Striders and a Lancer.
The native audit matched 22 full playbacks, 159 prefixes and 82 phase
snapshots. It verified visible cargo in 16 captures per side, exercised
ten offline-return playbacks and rejected 39 corrupted reports/traces.
The completed-building and outcome captures show each player's own fog
and opposite final banners. See `artifacts/trio-contested-center-2026-11-30`
and `artifacts/trio-contested-audit-2026-11-30/summary.json`.

The final Windows package ran the ordinary 1920×1080 Scale128 profile
on the RTX 2070 SUPER development PC. An independent reviewer recomputed
the nearest-rank percentiles from all 300 measured frames per size after
60 warmup frames. All 600 measured frames exceeded the 16.67 ms budget.

| Units | Frame interval p95 | Frame interval p99 | Sampled peak resident memory |
| ---: | ---: | ---: | ---: |
| 200 | 29.694 ms | 32.230 ms | 263,843,840 bytes |
| 500 | 131.781 ms | 141.202 ms | 282,714,112 bytes |

Both runtime PIDs matched the sampled processes. All frames reported
focus and zero reported minimization. The profiler used its default
hidden launch. The measured main script callback alone reached 46.982 ms
p95 at 500 units. No GPU timing or complete CPU-frame breakdown was
captured. See `artifacts/trio-frame{200,500}-2026-11-30.json`, their
`-host.json` files and `artifacts/trio-runtime-2026-11-30/frame-verification.json`.

The separate native delay study ran six serial 240-tick sessions, with
20 ms of one-way jitter and 1% simulated loss on the impaired cases.
At 80 ms RTT and two ticks of input delay, generated-command latency was
101.116/101.700 ms p95 for the two peers. At 160 ms RTT it was
105.053/103.898 ms p95, and the peers advanced at 19.845/19.848 Hz.
Using four ticks at 160 ms brought both peers to 19.999 Hz while raising
p95 latency to 201.327/201.520 ms. Matched-delay traces and ten replay
repetitions per delay agreed. The 80 ms generated-command result met
the 150 ms target in this short loopback trial. Human input response and
the 30-minute physical-network soak are still open. Reproduce with
`python tools/verify_network.py --suite delay-study --ticks 240 --jobs 1 --out artifacts/recheck-trio-delay`.

Both the Windows client build tree and the standalone headless build
tree passed all 12 CTests in MSVC Debug and Release. The build verifier
compared 2,000 tick hashes across configurations and repeated playback
ten times. The independent movement review also compared 571,781 state
hashes across 18 economy recordings. To repeat the two-process
formation and recording-cap checks, use `tools/verify_peer_replay.py`
and `tools/verify_peer_record_limit.py`. The latter exercises the actual
command and byte limits with two individually valid local input streams.

The four November 29 VFRs in `.voidfront-agent/replays` use baseline
content `7f55682c960edaa4`. The six November 30 files use the final
content `6549a351be70d0ec`. The neighboring-slot pairs preserve the
remaining four-of-six result at 768 fixed units of separation and its
Hold/Move control on both spawns. The current-position pair reproduces a
combat failure with just two orders. A walker ordered to its own position
dies without firing while its opponent retains 100 HP. With Stop in place
of Move, both walkers die at tick 313.

After building, the following PowerShell commands replay the combat
pair in Release and compare the two players' archived orders in live UDP.
Choose a fresh output directory for each peer verifier run.

```powershell
build/windows/sim/Release/voidfront_headless.exe --replay .voidfront-agent/replays/2026-11-30-current-position-move.vfr --metrics artifacts/recheck-current-move.json
build/windows/sim/Release/voidfront_headless.exe --replay .voidfront-agent/replays/2026-11-30-current-position-stop.vfr --metrics artifacts/recheck-current-stop.json
python tools/verify_peer_replay.py artifacts/trio-runtime-2026-11-30/final/mirrored.vfr --out artifacts/recheck-trio-peers
python tools/verify_peer_record_limit.py --out artifacts/recheck-peer-capacity
```

## 2026-11-29 — camera overscroll

The packaged camera-edge fixture passed at 1920×1080 and 1024×768.
At minimum and maximum zoom, all four minimap corners exposed the raised
border with clearance from the HUD. Minimap dragging, middle-button
dragging and arrow-key panning reached the same limits as minimap clicks.
The worker could be selected and ordered in both lower corners with the
HUD visible. The partial-pan checks also exercised Space over covered ground.

The replay audit verified 23 camera footprints, 14 commands and 12 arrivals
in each run. Both native builds matched every tick of each recording
(3,104 at 1080p and 3,088 at 1024×768) and passed 12/12 CTests. Reports and
screenshots are under `artifacts/camera-pan-1920x1080*` and
`artifacts/camera-pan-1024x768*`.

## 2026-11-29 — production rally points

The full MSVC Debug and Release builds passed 12/12 CTests each. Native
production tests cover both producer types, foreign and missing IDs,
group command serialization, the guest's lockstep order, updated rally
points during training, arrival and assembly beside an occupied slot.

The Windows production fixture selected a Foundry and Anchor with
Shift-click, rallied both, then retargeted only the Anchor on the minimap.
Both Foundry recruits had settled near its flag by tick 2,047.
`artifacts/rally-playtest-distinct-rallies.png` shows two selected
structures, each linked to its own flag. A separate Godot input probe
box-selected both buildings and cleared both selection rings with F1.
The independent production audit matched all 2,064 ticks against one
Debug and ten Release replay runs and rejected seven corrupted reports.
Evidence is in `artifacts/rally-playtest-audit/summary.json` and
`artifacts/rally-box-check.log`.

## 2026-11-28 — formation yielding and replay playback

On `dev`, simulation `3174e90` has content ID `a7bbbc8c11f6ed71`.
The pinned Godot console reported 4.7.2.stable.official.ed1daf0bf.
The build scripts verified the editor and Windows template hashes and
godot-cpp revision 05057de73de4b99f114d36c40d84ca46926c0e25.

| Independent movement check | Prior rules | Current rules |
| --- | --- | --- |
| Six assigned slots in each original unassisted recording | 3/6 at 780 | 6/6 at 318, both spawns |
| Complete six-walker formations through 760 | 1,221/1,440 | 1,390/1,440 |
| Individual arrivals in those formations through 760 | 8,042/8,640 | 8,510/8,640 |
| Complete six-walker formations after extending prior failures to 4,000 | 1,221/1,440 | 1,394/1,440 |
| Complete two- to four-walker formations at varied spacing | 1,193/1,280 | 1,217/1,280 |
| Timed departures and offsets | 5,030/5,064 | 5,050/5,064 |
| Opposing streams on Scale128 through 4,000 | 0/200 and 0/500 | 0/200 and 0/500 |

The original commands, unit destinations, and three settled walkers
were preserved. On tick 277 a walker yielded 14 fixed units while its
neighbor advanced (19,−25) on player zero. All formerly arrived
individuals in the matrix still arrived. Three previously complete
cases took one extra tick. Speed, terrain and continuous relative
sweeps passed. Stock and final agreed on 2,888 solo, 1,152 one-neighbor
and 1,214 two-holder trials. The eight-search limit and 14-tick maximum
wait across 25,000 patrolling-neighbor trips held. The interruption
sweep exercised 1,092 Stop, Hold, retarget and queued-order branches.

Independent review rejected two candidates. The first stranded two
members of a previously complete formation while another walker was
passing. The second induced eight cycles when two units shifted by the
same vector. All eight now reach their assigned slots by tick 2,642.
Across the 219 prior failures extended through 4,000, no remaining
unfinished walker traveled farther than stock in the last 240 ticks.
The review and detailed traces are in
`artifacts/yield-review-2026-11-28/review.md`. The reviewer compared
17,199 full-replay hashes and 127 full/prefix endpoints per build on
12 recordings against two official readers and a private MSVC reader.

Fourteen short and four long guarded-economy games retained the
previous command bytes and event ledgers. Across 571,781 tick positions
the Debug and Release hashes agreed. All 4,459,136 per-unit position,
health, order and destination samples matched the previous rules.
The hashed wait counter changed eight short-game and 134 long-game
tick hashes against stock. See
`artifacts/yield-sim-2026-11-28/guard-position-equality.json` and
`route-summary.json` in the same directory.

Both full and standalone MSVC builds passed 12/12 CTests in Debug and
Release. `tools/verify.ps1` rejected 15 malformed replays per build,
checked file aliases, and reproduced 2,000 tick hashes across the two
builds and ten repeats. An early sandboxed Debug build failed with
C1902. A subsequent verification build tried to relink the still-running
earlier match test and failed with LNK1168. Both final runs completed
after that test exited. The navigation oracle and the 18-fixture crowd
ledger passed. Twenty-two native separate-process network cases passed.
Four mixed-version peer pairs and four cross-version loads rejected
incompatible content. At 80 ms emulated RTT the two native peers'
generated-command p95 was 110.77 and 101.59 ms. Concurrent headless
development-host crossing step p95 was 2.08–2.11 ms at 200 and
3.20–3.21 ms at 500. These timings include prolonged stalled traffic.

The Windows export, `artifacts/yield-windows-2026-11-28/Voidfront.exe`,
includes a 1,200-tick Glass Reach replay generated by the paired Release
headless build. All six distribution files matched the normal export.
Fingerprints and build logs are in `artifacts/yield-runtime-2026-11-28`.
The project control probe exercised both viewpoints across the three
maps, checked paused positions and hashes, selected a unit, rejected
live orders, resumed and restarted. An additional file-dialog test
entered from default setup, selected files from the list and confirmed
Open using Enter. An incompatible recording left passive seed 2 intact.
The valid file opened on player two, and Esc returned to the same
settings. Enter then started an ordinary match. This sequence also passed
all 13 checks with the exported PCK and Release DLL under the pinned
Godot editor executable. See `artifacts/yield-runtime-2026-11-28/menu-pack-runner/menu.json`.
The probe supplied Godot input events and selected the viewpoint control
in code. The separate desktop launch attempt timed out before a window
became available for OS-level input.

A multi-command turn with one rejected order previously changed the
bridge hash before advancing. Applying the turn atomically preserves the
last confirmed state. The dedicated bridge regression is
`tools/test_replay_guards.gd`. A paused combat replay also exposed an
attack clip resetting to its start. After correction, the tick, hash,
12 clip phases and live beam stayed fixed across 18 frames at ticks
97 and 104; resuming expired the beam. See `artifacts/yield-client-2026-11-28`.

The packaged viewer ran the original 12 command frames for 780 ticks
at both spawns. The final hashes were `409250116f396948` and
`4604d2047c0a913e`. Each matched both native readers at every tick.
The bundled economy opening viewed from player two matched tick 1,200
at `d4ef6ee1ac88e031`, including fog, actor visibility and the Foundry
queue. The 72-tick Scale128 replay matched `f69d42317c83ea6f`.
`tools/verify_replay_view.py` checks the input fingerprint, final image,
full trace, presented actor coordinates and native snapshots.
Audits are in `artifacts/yield-client-2026-11-28/audit-full-*`.

The two offline match captures restarted after a player victory at
4,512 (`626b249259694a35`) and an ordinary-clock AI victory at 3,227
(`718f4ad6fa4c2710`). Each passed eleven native replay runs; the
auditors rejected 13 and 11 corrupted reports. All six rendered
short-loopback scenarios passed, including delay mismatch and a
disconnect. In the concurrent 80 ms case, the three synthetic inputs
per peer had local feedback p95 of 11.20/11.10 ms, execution p95 of
171.71/138.04 ms, and first display p95 of 193.73/160.07 ms. One peer
exceeded the 150 ms execution target. Two further Windows clients
completed capped rounds of 32 and 64 ticks with a guest TCP EOF at
63 confirmed ticks and eight matching native archive playbacks.
See `artifacts/yield-{victory,defeat}-audit-2026-11-28`,
`yield-client-network-2026-11-28` and `yield-terminal-2026-11-28`.

The comparison movie is
`artifacts/yield-client-2026-11-28/formation-yield.mp4` (144 frames,
30 fps, 4.8 seconds). Two concurrent full-length encoding attempts
timed out. Both shorter movie runs completed with 506 frames each.
Each retained all twelve original commands and matched its native trace
through tick 336. Frames 350–493 cover displayed ticks 233–329 with
the same PCK, original commands and camera.
The previous group stays clustered while the revised group separates
and files into its slots. The completed 780-tick runs supply the full
traces separately. At close spacing the bright rigs still overlap and
the stationary formation gives little visual indication of which
walkers have outstanding orders. The retained SC2 mineral-line image at
`artifacts/tangent-runtime-2026-11-25/sc2-mineral-line.png` shows
distinct worker silhouettes against textured paving. In the current
Glass Reach replay, square fog boundaries and the plain orange Foundry
remain conspicuous at the normal camera distance.

A headless Godot probe loaded the exact packaged Release DLL and
replayed a 500-unit, 270-command recording four times. Each of its
180 tick hashes matched live play on every playback. After one warmup,
90 eight-order turns measured p95 of 1.144 ms for issuing the orders
and advancing live, and 1.227 ms for advancing the loaded replay.
The 360 empty turns measured 1.075 and 1.112 ms, respectively.
Snapshot extraction and display are outside these timings. See
`artifacts/yield-runtime-2026-11-28/viewer-cost.json`.

Two rendered Windows clients confirmed the contested economic match at
tick 7,227, player zero winning with hash `4b60e451be629dca`.
Both returned to offline play. The two identical 44-command recordings
passed 22 full native runs, 122 prefix checks, 82 phases, 32 visible
cargo frames and ten offline-return runs. The auditor rejected 39
corruptions. See `artifacts/yield-contested-audit-2026-11-28/summary.json`.

The full lobby rematch reused both Windows clients and their ports.
Player zero won the seed-7 game at 7,141 (`bacd1dad98389f45`, two-tick
input delay) and the seed-8 rematch at 7,089 (`6ed886afa964460c`,
three-tick delay). The native auditor verified the first winning tick,
70 phases and 22 full replays in each game. It checked 106 and 105
replay prefixes and rejected 28 corruptions in each round. All four
player archives survived the rematch under separate filenames. See
`artifacts/yield-rematch-audit-2026-11-28/summary.json`.

After the other game windows exited, the independent critic ran the
frozen package at 1080p with 60 warmup frames and 300 measured frames
per population. Both hidden windows reported focus throughout. On the
Ryzen 7 3700X / RTX 2070 SUPER development PC, 200-unit p95/p99 wall
intervals were 19.380/21.481 ms, with 215 frames over 16.67 ms and a
241,299,456-byte resident peak. At 500 they were 66.096/69.229 ms,
with all 300 over target and a 282,779,648-byte peak. The independent
audit checked PIDs, payloads, raw samples and ten corruptions per
population. See `artifacts/yield-review-2026-11-28/frame-audit.json`.
Foreground human play and reference-hardware measurements remain open.

## 2026-11-27 — serving actual blocked movers

Simulation `12dd38e`, content `6125bbe737311d56`. Client `232945a`.
The pinned engine reported `4.7.2.stable.official.ed1daf0bf`. The
toolchain script verified the editor, template and godot-cpp revision.

| Seed-42 recorded input | Previous arrival | Final arrival |
| --- | ---: | ---: |
| Move for walker 258 at 1,000 in a 500-unit match | 4,820 | 1,007 |
| Same setup with a queued alignment | 1,006 | 1,006 |
| Local player selects walker 8 and right-clicks at 1,031 | 4,882 | 1,038 |

The 499 other units retain their positions through each measured Move.
For walker 258 the first changed hash is at 1,002. The queued control
keeps every previous hash. The independent reviewer checked speed,
terrain and relative sweeps over 1,007,500 entity-tick samples including
staging. Debug and Release in both official build layouts matched at
24 native prefixes. The second route went through actual selection,
right-click and Hold handlers in an externally driven Godot project
scene. Its 13 bridge-recorded commands match the old inputs, and both
native builds matched the 1,038 resulting tick hashes. The previous
bridge returned no Scale128 replay. See
`artifacts/request-runtime-2026-11-27/{stock-1031,final-1031,final-official-routes}`.

On a tick with waiting movers the simulation chooses up to eight
eligible searches by blocked-step age, then stable ID. A mover at a
stationary gap can request the first available search. Nearby moving
units can receive a short grace period before a new maneuver. The
first candidate sent four previously completing formations into
deadlocks. Preserving that brief opportunity for moving neighbors
restored all four.

| Measured scenario | Result |
| --- | --- |
| 166 simultaneous movers, 500-unit field | Last exact arrival at 27, down from 3,820. Maximum wait for service 20 ticks. |
| 100 movers with patrolling neighbors across 250 start phases | All 25,000 reached their slots. Longest wait 14 ticks, including up to two ticks of grace. |
| Continuously repeated orders for 166 isolated groups | 3,992 searches over 500 ticks. Each mover completed 12–13 inward trips. |
| Stop, Hold, retarget, then resume during contention | 66 canceled movers held through 63. All 34 retargets kept their new goal. All 166 arrived by 77. |
| 66 permanently enclosed goals and 34 reachable goals | 34 arrived by 19. Enclosed movers used 3,958 unsuccessful searches. Opening the gates at 250 let all 100 reach their original goals by 279. |

Every instrumented tick stayed within eight expensive searches. The
2,888 solo, 1,152 one-neighbor, 1,214 two-holder and 5,064 timed-release
rows matched their prior trajectory summaries byte for byte. All 1,440
formation arrival counts were preserved. Of the 1,221 formations that
finished, 173 arrived sooner and two took 14 or 27 ticks longer. On the
unchanged opposing-stream ledger, 0/200 and 0/500 arrived in 4,000
ticks. Concurrent headless development-host runs measured whole-step
p95 of 2.57–2.65 ms and 3.41–3.43 ms respectively. The two 500-unit
runs had p99 of 3.82–3.98 ms. Details and the negative controls are in
`artifacts/request-review-2026-11-27/review.md`.

All four Debug/Release CTest runs (client and standalone builds)
passed 12/12. A mid-build correction to the test setup removed an
incorrect Stop assertion on a redundant initial Move. Both layouts
rebuilt the corrected test. Final destination assertions still require
Stop. Both configurations rejected 15 malformed recordings and
preserved their files in seven alias trials. The 2,000-tick traces
matched across builds and ten repeats. The static routing oracle
passed 51 cases ten times per build, and the existing 18-fixture
crowd ledger passed. The sandboxed compiler reported C1902 and denied
creation of a test hard link. Both checks passed locally.

Fourteen paid mining openings reproduced 208,721 tick positions in
Debug and Release with 64 payment/extraction prefix checks. All
command frames, logged events and terminal outcomes match the previous
openings. Three garrison runs changed a total of 20 intermediate state
hashes. The four longer guarded matches again ended at 84,412 or
97,118 on both spawns, with 44 purchase, retreat and mining prefixes.
See `artifacts/request-runtime-2026-11-27/openings` and
`artifacts/request-long-2026-11-27`.

### Worker bars, command recording and scaled input

The packaged seven-command passage finishes at tick 932. At 662 all
three full-health bars are individually visible. Both native readers
match the graphical trace and the ten audited prefixes. Independent
review measured the two held workers' bars at their original centers
in all 43 sampled consecutive frames. The moving bar changes vertical
position once. Its bright hull still merges briefly with the neighboring
rigs. The retained SC2 mineral-line reference shows small workers against
textured paving and darker machinery. In the Voidfront contact image
the terrain grid and square fog edges are conspicuous at gameplay zoom.
See the exported `artifacts/request-runtime-2026-11-27/passage.mp4`,
`artifacts/request-ui-2026-11-27/held-bars.png` and the reference at
`artifacts/tangent-runtime-2026-11-25/sc2-mineral-line.png`.

Bridge review reproduced loss of two applied commands on a rejected
network start. The fix preserves the applied recording across invalid
input, same-port setup and an occupied UDP port. A pending oversized
order leaves the previous prefix available until it advances. Both
native readers reproduced a recording of exactly 64 MiB and another
with 100,000 commands. Same-tick human and AI orders, failed resets,
map transitions and new-match state were also exercised. An updated
bridge contract failed twice against the first DLL and passed all
3,600 assertions against the final one. See
`artifacts/request-ui-2026-11-27/bridge-review/review.md`.

The existing large-map harness submitted a canvas position as a
window position. At 720p it lost the Move. At 1080p it reported
success with (23146,14484) as its target. Through the normal
transformed input helper both Moves now reach (27776,16512) exactly.
The final 500-unit 720p and 200-unit 1080p exported captures each
passed eleven full native replays, per-unit sweep checks and twelve
corruptions over 220 ticks. Re-run the audit with
`python tools/verify_scale_capture.py REPORT --out NEW_FOLDER --require-bridge-recording`.
This checks actual bridge bytes against the input observations, including
roster, tick, target and content identity. Older input-only reports
remain readable. The scripted dispatch does not measure human response.

### Packaged matches and compatibility

The final frozen game is `artifacts/request-windows-2026-11-27/Voidfront.exe`.
All five runtime/distribution files matched the normal export; their
hashes are in `artifacts/request-runtime-2026-11-27/final-package.json`.
Final PCK is `e336271f29df502d24a7e74b125667b9523d4668e9889d79e8c8afc30fd6ad46`.
Final bridge is `34114e2a3815ebac3bd8c387140c193a97d416c49f6b1e095eb7cb76f6d6c505`.
The sandboxed export reported a safe-save error. The local export
completed with Godot's safe-save setting enabled.

The scripted offline player won at 4,512 (`5a9f9a681876181e`).
The ordinary-clock economic AI won at 3,227 (`718f4ad6fa4c2710`).
Both games restarted and each matched eleven full native playbacks.
The result auditors rejected 13 and 11 corruptions respectively. A
separate worker delivered ten salvage at 1,563 after the original
Gather. Its 1,563 client ticks and 22 native prefixes matched.

All 22 separate-process native fault cases and six rendered client
network cases passed. The four mixed-revision handshakes and four
cross-version replay loads refused mismatched content. At emulated
80 ms RTT, generated native command p95 was 102.24/101.22 ms.
For three synthetic inputs per rendered client, execution p95 was
143.39/141.85 ms, first display 165.47/160.62 ms and local feedback
11.03/10.96 ms. These short loopback cases shared the development
machine with other verification. Two packaged clients also completed
a 32-tick round and a 64-tick rematch with a TCP disconnect at 63.
All eight archived replay checks passed.

The scripted contested game between two rendered Windows processes
finished at tick 7,183. Both confirmed player 0's victory and hash
`a9ea06b614096710`, then returned to offline play. The 44-command
recordings passed 22 complete native playbacks, 118 prefix checks,
82 phase comparisons and 32 cargo-view checks. The auditor rejected
39 corruptions and verified ten further offline-return playbacks and
prefixes. See `artifacts/request-contested-audit-2026-11-27/summary.json`.

After the matches and native audit exited, each 1080p Scale128 run
warmed up for 60 frames and measured 300. The game reported focus for
all 300 samples. These are ordinary opening scenes on the Ryzen 7
3700X / RTX 2070 SUPER development machine.

| Package and population | Frame interval p95 | Frame interval p99 |
| --- | ---: | ---: |
| Current, 200 | 19.408 ms | 20.656 ms |
| Current, 500 | 67.124 ms | 75.694 ms |
| Previous, 500, same session | 65.102 ms | 67.106 ms |
| Current, 500, repeated | 65.337 ms | 69.231 ms |

Peak working sets in the first two runs were 237,092,864 and
273,137,664 bytes. The 16.67 ms p99 target remains unmet. In the
three 500-unit captures the HUD draw p95 values were 5.339, 5.239
and 5.040 ms respectively. These observations do not isolate a cause
for the higher whole-frame p99. The integrity checker recomputed
the reported metrics and rejected ten mutations per capture.
See `artifacts/request-runtime-2026-11-27/{frame-audit,frame500-comparison}.json`.

## 2026-11-26 — passing stationary workers on Glass Reach

### Native reproduction and controls at `2f9d5be`

On seed 42, mouse selection, the Move button and the Hold hotkey reproduced
the seven command frames in the November 25 stall recording byte for byte.
The stock Windows project stopped at (7359,5868) at tick 662. Both stock
native readers matched all 1,442 captured ticks. At contact, terrain
allowed each of the seven step proposals, but each hit the first holder.
The remaining leg to the goal crossed terrain. None of the first holder's
corners could see the distant destination. Repeating Move at 912 made the
stock worker arrive at 1,182. A preplanned bypass arrived at 928.

The new search considers the next four tiles of a fresh terrain route with
up to eight nearby stationary footprints. Its window extends one more tile
and contains at most sixteen rectangles including terrain. Eight unit IDs are
eligible per tick. Each proposed step still goes through the regular speed
and relative swept-clearance checks. With no intervention, both spawns
arrived at 932. The new economy regression failed against the stock library.

| Executed cases | Prior arrivals | Arrivals at 2f9d5be |
| --- | ---: | ---: |
| Single worker | 2,888 / 2,888 | 2,888 / 2,888 |
| One neighbor | 1,152 / 1,152 | 1,152 / 1,152 |
| Two workers holding near flux | 1,036 / 1,214 | 1,214 / 1,214 |
| Offset posts and timed releases | 4,858 / 5,064 | 5,030 / 5,064 |
| All six walkers reach permuted slots | 57 / 1,440 | 1,221 / 1,440 |

The independent sweep found no overlap or overspeed and each old successful
two-holder trip kept its trajectory length. The normal worker traveled
15,344 fixed-point units against a shortest geometric route of 15,270.
Across all 1,214 trips, 446 exceeded the static navigation tolerance of
1% plus two units when applied to the executed route. Maximum excess was
3.914%. The static navigation API separately passed all 51 fixtures ten
times in each build. The 200- and 500-unit crossings reproduced all
800,200 and 2,000,500 stock rows. Neither had an exact arrival by 4,000.
The two-holder matrix does not establish general crowd progress.

The reversed six-walker rank finished at 339 and 341 on mirrored starts.
Each arriving unit stayed in its assigned slot on Stop through tick 760.
The checker previously accepted a false Move on an arrived walker at
740. It now rejects that corruption. The full 18-case ledger matched over
20 executions and rejected 23 corruptions. Six previously incomplete rank
permutations lost one arrival. In slot order 1,2,0,4,3,5 three walkers
retain Move and one another's next steps are blocked. All six arrive when
unit 2 makes a short retreat at 380 and queues its original destination.
The northwest stall and bypass recordings are in `.voidfront-agent/replays`.

Both MSVC configurations and the GDExtension built with the pinned Godot
4.7.2 engine, templates and godot-cpp. All 12 CTest entries passed per
configuration, with matching 2,000-tick traces and ten repeat playbacks.
Simulation content is `43cbd4c7f41b29ef`. All four old/new replay loads
and four mixed-revision peer pairs rejected before a command executed.
An initial sandboxed build reported C1902. The verified run used the local
compiler service. Logs and probes are in
`artifacts/holders-{implementation,review,runtime,navigation,crowds}-2026-11-26`.

Fourteen regenerated paid mining openings retained all winners. Ten retained
every command and state hash. The four- and eight-guard garrisons changed
on both sides starting at 2,344, shifting the endpoints by −33 to +37 ticks.
All 208,721 positions matched between Debug and Release generation and
playback. Sixty-four native prefixes checked source, ore, HP, cargo and
payment. Four longer full games finished at 84,412 (guard leaves) or
97,118 (guard stays) on each spawn. Forty-four native prefixes confirmed
the events. See `artifacts/holders-runtime-2026-11-26/openings` and
`artifacts/holders-long-2026-11-26`.

### Windows input, anchor and deposit labels

Use a fresh report directory for each capture.

```powershell
.\artifacts\package\Voidfront.exe --resolution 1280x720 -- --held-route-smoke --seed=42 --report=C:/dev/voidfront/artifacts/fresh-held-route
python tools/verify_held_route.py artifacts/fresh-held-route --out artifacts/fresh-held-audit
```

The input fixture selects
all three workers, uses the Move button to pick the precise ground and
the H hotkey to set the posts. The last Move is issued at 442.
At 662 the worker is at (7359,5868). At 710 it is at (8491,6534).
At 932 it stops at the original (14464,10144) destination. Both holders
keep their exact positions and orders on every tick. The two native readers
match all 932 graphical ticks and five prefixes per build. The separate
one-Gather fixture still pays at 1,563 and matches eleven prefixes per build.

The held-route checker decodes the four original PNGs, checks the phase
hashes and native actor states, and finds the ordinary friendly health
bars at their projected positions in each frame. Peer review rejected
all twelve exchanges of two different phases. Recomputing the PNG digest
used to let an exchange through. Review also found a stale selection ring
at launch and an obstructed destination label after the final camera pan.
The fixture now refreshes the actors, HUD and economy view at the recorded
tick before capture. Its clock is driven and its setup accelerated.
These are scripted input and appearance checks.

The new static command anchor exports from the editable Blender scene as
436 triangles, four material surfaces, UVs and unit normals. Re-exporting
the saved scene produced the same GLB SHA256
`c6505be2587cb3521b99797fd23b02d5b57fdb3564b592143d37517ae79d4675`.
At the rear of the anchor the fixed-pose masks recovered 239.71 of 253.21
unobstructed equivalent worker pixels on the northwest side and 194.15
of 202.40 on the southeast side. The old values were 2.16 and zero.
The actual paid frame improved from 1.12 to 232.41 of 240.67. Close
workers can still visually merge. Twenty-four label samples cover both
contacts, twelve mining positions, two destination views and eight zoomed
camera positions. The deposit text stayed inside the viewport and outside
the HUD in every sample. The southeast arrival still shows all of
SALVAGE 2000 with the selected miner and minimap visible. The enemy anchor
nameplate itself can clip at the edge of a zoomed view.

In the retained StarCraft II mineral-line screenshot, the dark support
feet leave visible gaps around bright workers. The Voidfront anchor's
lighter hood shares the workers' brightest values. Ground materials,
lighting and overlapping unit bars remain prominent differences at this
zoom. Blizzard also illustrates why units need reachable space behind
resource patches. [Blizzard mapmaking reference](https://news.blizzard.com/en-us/article/20521249/mastering-mapmaking-part-two)

See `artifacts/holders-visual-2026-11-26/review.md`,
`artifacts/holders-independent-visual-2026-11-26/mask-check.json` and
`artifacts/holders-runtime-2026-11-26/{passage,delivery}-audit/summary.json`.

### Open-ground orbit and final simulation content

On the three-walker Foundry setup, the expanded holder footprints meet at
z=2944. At tick 167 the middle walker receives a Move spanning 144 units
in x and 16 in z. In the first checkpoint it walked 67,474 units over
2,500 ticks without finishing. At 169 the last corner of its chosen
detour was (2160,2672). Its onward leg crossed the first holder's own
clearance rectangle. The exact two-corner choice recurred at 231.

When that onward leg crosses the stationary post, a replacement query
can now run if the spatial buckets in the local window contain no other
movers. A failed replacement keeps the previous maneuver. The final
single Move stops at 174 on either spawn, one tick after the manually
queued alignment. The mirrored CTest fails on the prior implementation.
The 1,214 two-holder route lengths and all 1,440 formation arrival counts
were preserved. Thirty-eight complete formations finished 26–34 ticks
sooner. In the 5,064 timed-release trials, 14 arrivals were later by up
to 13 ticks and four were earlier. The number of completions was unchanged.
All fourteen mining openings kept every command and state from the first
checkpoint. The four longer games repeated their terminal ticks and the
44 extraction, purchase, withdrawal and payment prefix checks.

Final simulation identity is `936b292c1236b4ff`. Both official builds
reproduced the 174-tick slot recordings and both ordinary 500-unit
recordings. On the latter, the lone walker missed its first 123 local
search opportunities while every other body remained stationary after
launch. It took 3,820 ticks for the 145-unit trip. All 2,410,500 rows of
the unassisted replay passed the independent speed, terrain and
unit-relative sweep checks. See the dated roadmap. The 200/500 opposing
crossings still have zero exact arrivals.

The Debug and Release suites, malformed-replay checks, output alias tests
and 2,000-tick determinism suite passed. The new identity exposed a faulty
negative test. Overwriting its first content byte with 0xff left the packet
untouched. The test now flips all eight bits at the chosen offset and checks
that rejection preserves the output. The decoder was unchanged. A separate
build attempt found the Debug reader locked by an earlier match audit. The
verified build ran after that audit exited. The paired-match auditor now
accepts `--native-dir` to use archived readers for an older game.

The final 22 separate-process network cases passed, including injected
checksum disagreements, delay and disconnects. Independent review replayed
76 peer archives, checked 11,196 tick hashes and reproduced the reported
confirmation boundaries. At emulated 80 ms RTT, generated-command p95 was
104.04/102.15 ms. The two-peer 160 ms case with four ticks of input delay
ran at about 20 Hz with command p95 of 201.22/202.88 ms. These were
240-tick loopback controls. The four mixed-version live pairs and four
cross-version replay loads also rejected incompatible content at startup.

Primary results are in `artifacts/orbit-runtime-2026-11-26`,
`artifacts/orbit-network-2026-11-26` and `artifacts/orbit-long-2026-11-26`.
The independent route and network audits are indexed by
`artifacts/holders-review-2026-11-26/review.md`.

### Final Windows build, matches and frame times at `6cea10f`

All five exported files matched the frozen copy in
`artifacts/voidfront-windows-2026-11-26`. The PCK SHA-256 was
`f1805979cd36f91fd441985b8e62734b97686d0aa298f42f26b7bd444346a295`
and the bridge SHA-256 was
`7ab7b13f3eeac91e2a6c04968ca1a7d757901f9be4ab60b9574b698d9dc5803b`.
`artifacts/orbit-runtime-2026-11-26/package.json` lists all five hashes.
The packaged seven-input flux passage matched all 932 ticks and ten native
prefix checks. Its recording is checked in as
`.voidfront-agent/replays/2026-11-26-through-held-workers-p0.vfr`.
The one-Gather trip matched 1,563 ticks and 22 prefix checks. The two
MP4s in the runtime directory use interpolated frames for visual inspection.

The offline win at tick 4,512 and defeat at 3,227 each passed restart
and eleven native replays. Their auditors rejected 13 and 11 malformed
records respectively. Requesting an extra AI recruitment witness on this
ordinary defeat failed because the AI made no such purchase. The ordinary
defeat audit passed. Paid recovery has separate guarded-opening evidence.
See `artifacts/orbit-victory-audit-2026-11-26` and
`artifacts/orbit-defeat-replay-2026-11-26`.

Two packaged processes finished the contested match with player 0 winning
at tick 7,228, hash `25c761d005eac6e5`. Both peers returned to offline
play. The auditor checked 44 commands, 82 phases, 22 full replays, 121
prefixes and ten offline-return runs. It rejected 39 corruptions.
A second pair exercised a 32-tick round and a 64-tick rematch. The host
closed the TCP connection with 63 ticks confirmed, the guest observed EOF,
and both archived all 64 ticks. See `artifacts/orbit-pair-audit-2026-11-26`
and `artifacts/orbit-rematch-2026-11-26`.

The six short packaged transport cases covered clean play, emulated 80 and
160 ms RTT, a held frame, mismatched input delay and disconnection. Ten
repeats reproduced the clean recording. At 80 ms RTT, the three sampled
inputs per peer had execution p95 of 141.840/141.765 ms, display p95 of
152.452/152.527 ms and local feedback p95 of 2.972/2.959 ms. These results
come from loopback emulation. Physical network and long-match latency
remain open. See `artifacts/orbit-client-network-2026-11-26/summary.json`.

The frozen build rendered at 1920×1080 on the Ryzen 7 3700X and RTX 2070
SUPER development PC. After 120 warmup frames, each sample contained 300
frame intervals. At 200 units, p95/p99 was 19.278/21.538 ms with a peak
working set of 237,486,080 bytes. At 500 it was 65.755/67.426 ms with
274,862,080 bytes. Both p99s exceed the 16.67 ms target. The frame auditor
recomputed the summaries and rejected ten malformed variants per size.
See `artifacts/orbit-frame-audit-2026-11-26.json`. Reference-hardware
timing, human control feel and production presentation remain open.

## 2026-11-25 — terrain tangent, worker delivery and resource readability

### Native movement and economy

The stock Debug and Release probes agree. On the isolated route the
integer step from (5820,4916) to (5847,4933) at 633–634 leaves the
remaining leg obstructed. At 703 all seven local candidates hit terrain,
with no unit blocker and zero blocked ticks. A single repeat Gather at
803 could deliver at 1,639. With the fix, the original Gather mines at
965 and pays at 1,540 on either spawn. The checked-in economy regression
uses an untouched starting state with all six workers present. It failed
against both stock libraries and now passes. Move arrives at 449, the
empty recall finishes at 928, and first extraction is at 1,429. One
Gather deposits ten at 2,014 and twenty cumulatively at 3,100. Each step
checks speed, swept clearance and conservation of the bank, load and ore.
The mirrored replays first differ from stock at 1,168. Twenty-four
official native prefix snapshots verify the loads and both payments.

Four full paid-guard games were regenerated with normal commands. The
two held-post games finish at 97,118. The two hidden departures finish
at 84,412. All 363,060 state positions match in MSVC Debug and Release.
Forty-four native prefixes check observed clearance, the purchase,
withdrawal, extraction and the individual workers' deposits. Home
salvage also runs out sooner (72,103 vs 91,434) because the invader's
middle worker recovers from the same terrain tangent. Relative to the
survivor's new Gather, its first payment improves from 13,134 ticks to
1,070. The recruit pays in 633 ticks on both revisions. The survivor
brings home 70 in the next 8,000 ticks, up from zero. The shorter
garrison, Hold and AttackMove controls retain all 208,712 state hashes
across 14 openings. Sixty-four additional prefixes check 10-salvage
payments. See `artifacts/tangent-{tests,review,implementation}-2026-11-25`.

The pinned toolchain built the Windows bridge and both configurations
passed all 12 CTests, 15 malformed-replay cases and seven file-alias
checks per build, the 2,000-tick comparison and ten repeat playbacks.
The sandboxed attempt failed with MSVC C1902. The verified build used
the local compiler service. The existing C4456 guard-name warning
remains. Four cross-revision native replay loads and four real peer
pairs rejected incompatible content before executing input
(`artifacts/tangent-runtime-2026-11-25/compatibility`).

The static route oracle passed 51 cases ten times per build. Independent
executed movement on Glass Reach arrived on 2,888/2,888 routes, up from
2,482. The largest excess over a continuous shortest feasible route
was 0.1743%. A further 1,152/1,152 one-neighbor trips arrived with clear
terrain and unit-relative sweeps. With two held workers the same tests
reached 1,036/1,214, up from 372. The canonical six-unit reversed-goal
case still stops one unit at (2448,2928). All 17 mandatory crowd
fixtures retained their expected outcomes in 20 executions, and the
checker rejected 22 deliberately damaged ledgers. See
`artifacts/tangent-{navigation,crowds}-2026-11-25`.

### Exported worker, resource models and command card

The frozen Windows build is in `artifacts/tangent-windows-2026-11-25`.
To reproduce the route, launch its executable with
`--resolution 1280x720 -- --worker-route-smoke --seed=42 --report=C:/dev/voidfront/artifacts/fresh-route`.
The report directory must be new. Run
`python tools/verify_worker_route.py artifacts/fresh-route --out artifacts/fresh-audit`
from the repository with Python and FFmpeg. The fixture uses the normal game scene, setup keys,
minimap, world picking and command-card button. It advances the game clock
explicitly. The full trace and eleven prefixes per build bind both crossing
thresholds, the observed worker, reserve, health and bank to native replay.
The verifier decodes each distinct 720p image, checks its event digest
and tests the actual HUD strings recorded at each transition.

The observer scouts and the middle worker recalls, then receives one
context Gather. At ticks 716 and 729 that worker reaches and passes the
flux obstacle. It mines at 978, starts back with ten at 1,068 and delivers
at 1,563. The 1,563 state hashes agree in the client, Debug and Release.
Six 1280×720 stills and the 316-frame, 60 fps movie are under
`artifacts/tangent-runtime-2026-11-25`. The movie container is 1600×900.
Most of the trip is accelerated. At the flux crossing it shows three
interpolated frames per simulation tick. Manual input latency was unmeasured.

Blender 5.1.2 exported the editable Salvage and Flux scenes twice with
identical GLBs. Changing only the brass material in a copied Blender file
changed only the salvage GLB. Explicit regeneration restored both hashes.
Both meshes have UVs, unit normals and three material surfaces. The 784
salvage triangles and 32 flux triangles fit their one-cell footprints.
A single selected worker's HUD shows its observed resource and tile
through the Gather approach, then its return and load. The route checks
the change from one to ten carried, then zero at payment.

The independent fixed-pose masks measured 104 to 214 equivalent visible
worker pixels at the flux tangent and 27 to 201 while mining. At all
twelve sampled service positions coverage improved. An initial raised
resource label disappeared behind the northwest status panel. Placing
the label below the deposit in this case restored 590 high-contrast
pixels at each of three affected positions. At payment the anchor still
hides nearly the whole worker (0.9 of 240.5 unobstructed equivalent pixels).
Far-side bars can align with resource silhouettes. See
`artifacts/tangent-art-review-2026-11-25/review.md` and the implementation
folder's `artist-edit`, `home-label` and `load-readability` captures.

In Blizzard's mineral-line image, varied mineral silhouettes and ground
shadows distinguish the workers and deposits without a persistent label
over each patch. Voidfront's brass ring and cyan fan now separate by
shape at RTS distance. Its flat terrain, stepped fog, block anchors and
the worker's occluded return remain visible in the exported footage.
[Blizzard mapmaking reference](https://news.blizzard.com/en-us/article/20521249/mastering-mapmaking-part-two)

### Dense crossings and terminal network recovery

At 200 and 500 units the 4,000-tick opposing crossings still finish
with zero exact arrivals. The longest pending stationary tails are 3,653
and 3,709 ticks. Independent checks validated the speed and full swept
clearance over 800,200 and 2,000,500 unit rows. Compared with stock, 90,779
and 261,366 trajectory rows changed. In alternating Release runs the
current simulation took 1.918–1.941 ms p95 and 1.998–2.125 ms p99 for
200 units, and 2.692–2.716 ms p95 and 2.952–2.985 ms p99 for 500. These
were blocked crossings on the development host with concurrent work.
Both dense Debug recordings reproduced all 4,000 Release state hashes.
See `artifacts/tangent-runtime-2026-11-25/crossing-comparison.json`.

The frozen export also ran ordinary 1920×1080 Scale128 games with 120
warmup frames followed by 300 measured frames per size, after the two
rendered multiplayer clients exited. Windows 10.0.26300, Ryzen 7 3700X,
RTX 2070 SUPER, the compatibility renderer and VSync were in use.

| Live units | Measured ticks | Frame interval p95 / p99 | Frames over 16.667 ms | Peak working set |
| --- | --- | --- | --- | --- |
| 200 | 46–152 | 19.382 / 20.740 ms | 240 / 300 | 305.4 MiB |
| 500 | 128–493 | 66.770 / 69.799 ms | 300 / 300 | 278.7 MiB |

All actors survived these windows. The inspected images show the near
side in tight ranks and the enemy on the minimap. Some native replay
work was concurrent. Neither ordinary window meets the frame target on
this host. Data from these opening formations do not establish the cost
of a representative battle or identify a CPU or GPU bottleneck. Ten
corruptions per report were rejected. See
`artifacts/tangent-frame-audit-2026-11-25.json` and its two input captures.

Two copies of the frozen export played successive 32- and 64-tick
sessions. The guest observed TCP EOF with 63 final ticks confirmed and
no archive yet. Both peers confirmed the 64th tick over UDP and archived
the round. Four archives and eight native replay traces matched. Both
players' home screenshots show the full salvage label. See
`artifacts/tangent-peer-2026-11-25/summary.json`.

### Complete offline and loopback games

Two rendered copies of the final export completed a contested match.
Player 0 won at 7,227 with final state hash `4b60e451be629dca`. The two
processes submitted 44 canonical commands. Both peers' recordings
passed 22 full native replays and 119 selected prefix checks, including
the first outcome. The audit checked 82 phases and 16 cargo captures per
peer, the offline return from both clients, ten offline-return replays
and 39 deliberate corruptions. See
`artifacts/tangent-pair-audit-2026-11-25/summary.json`.

In the final export, the offline victory occurs at 4,512 and the
ordinary-clock loss at 3,227. Each recording matched one Debug and ten
Release playbacks. The ledger audits inspect 39,164 and 21,600 unit rows
and 151 and 188 structure/unit damage ticks respectively. Both conserve
4,000 salvage and 2,000 flux. See `artifacts/tangent-win-audit-2026-11-25`
and `artifacts/tangent-loss-audit-2026-11-25`. The visual outcome overlay
still gives the replay instruction the same prominence as the result.

The three separate native peer pairs negotiated a 36,000-tick ceiling.
At 22,892 both anchors had eight HP and the match was active. At 22,893
both had zero HP and the game ended in a draw. Every peer confirmed the
same 22,893 per-tick hashes and wrote the same 180 canonical commands.
Both native builds reproduced the endpoint and its predecessor, and ten
additional Release replays matched the entire trace. The clean and 80 ms
sessions took 19.08 minutes of active wall time. At 160 ms they took
19.33 minutes. The two 80 ms command p95 measurements were 106.77 and
101.85 ms for generated AI commands. At 160 ms, pacing was 19.737 and
19.736 ticks/s and the peers recorded 12.34 and 11.87 seconds of stalls.
The impaired relays were configured for 20 ms one-way jitter and 1% loss.
The first verifier attempt discarded the relay counters on early match
end. The original peer reports and timing audit are retained in
`artifacts/tangent-soak-2026-11-25`. A 30-minute complete match, human
input timing and physical-network coverage remain open.

The checked-in recording is
`.voidfront-agent/replays/2026-11-25-seed9-network-draw.vfr`. The saved
peer reports can also be audited by running the economy suite with the
original `--ticks 36000`, its matching `--build`, and
`--economy-capture artifacts/tangent-soak-2026-11-25` into a fresh
`--out` directory. Each native replay must reproduce every executed
state and first reach its result on the last applied tick. A short
live control hit its 100-tick cap with the game still active at all
three impairments. The 80 ms and 160 ms relays dropped 27 and 45 packets
respectively. The original 22-case protocol and fault suite also passed.
Twenty corrupted captures or mismatched validation inputs were rejected, including a
correctly replayed 22,894-tick stream whose draw happened one tick
earlier. The archived and live controls are under
`artifacts/tangent-network-audit-2026-11-25`.

## 2026-11-24 — worker withdrawal and funded recovery

### A survivor in a game started from normal Glass Reach setup

The driver under `artifacts/unsafe-opening-2026-11-24/casualties` uses
ordinary commands. The mining player earns 50 salvage. The opponent
builds a Foundry, buys a Strider, kills the first and third workers,
then sends miners to exhaust the remaining 1,950 home salvage. The
middle worker survives. Rotation exchanges the players. The held-post
and hidden-departure games share the same opening.

| Event in the held-post game | Tick |
| --- | ---: |
| Home field runs dry | 91,434 |
| Survivor first sees the offset Strider | 91,851 |
| Survivor can see its exposed mining position | 91,882 |
| Survivor holds to inspect the reserve | 91,886 |
| Return order and 50-salvage hire | 91,900 |
| Survivor reaches home with 100 HP | 92,333 |
| Recruit first extracts alternate salvage | 92,522 |
| Recruit delivers ten at the anchor | 93,100 |

The player-view stills at 93,099 and 93,100 show the same selected recruit
at its anchor. Its ten salvage disappear as the bank rises from zero to
ten. At 91,901 the survivor's card shows full HP and an empty return,
and the anchor has one paid job. The 720p project renders and their
native prefix traces are under `artifacts/unsafe-survivor-views-p0-2026-11-24`.
The card is readable at this size. The bright cargo block covers much
of the recruit's silhouette, and the two workers at the dry home field
are hard to distinguish from the deposit.

Two recordings are checked into `.voidfront-agent/replays` so a fresh
checkout of this revision can play the held-post and hidden-departure
games. Their VFR3 content identity is `392287b032a0b6d2`.

```powershell
./build/windows/sim/Release/voidfront_headless.exe --replay .voidfront-agent/replays/2026-11-24-worker-guard-held-p0.vfr --hash-mode state --trace artifacts/miner-stay.trace
```

### Player recall

An empty selected worker now has the same Return to anchor card action
as a loaded worker. The economy fixture clicks it before mining, then
exercises the existing loaded group return via right click. Use a fresh
evidence directory when repeating the packaged check.

```powershell
./tools/capture.ps1 -Packaged -Economy -Ticks 1600 -Name worker-recall -Resolution 1280x720
python tools/verify_economy_capture.py artifacts/worker-recall.json --require-empty-recall --out artifacts/worker-recall-audit
```

The verifier checks the actual replay command, selected actor, anchor,
unchanged bystanders and bank, physical arrival and the following Stop
tick. Both native readers reconstruct snapshots at the first return tick,
one tick before arrival, arrival and Stop. The previous card failed the
empty click. An early verifier accepted a falsified stop time and changes
to intermediate worker health or a bystander's return state. Independent
retests are in `artifacts/unsafe-review-2026-11-24/visual-audit-retest.log`.

### Native results and independent review

All four canonical survivor games reproduced every state in stock Debug
and Release (449,092 tick positions). Forty-eight native prefixes checked
the guard and mining position becoming visible, the debit, cargo,
anchor position, deposit and bank. Each held-post game ended at 116,438
with a win for the mining player and 240 alternate salvage delivered.
Previously, that side lost both the survivor and its recruit, banked ten
and had no winner at 120,000. When the guard departed, both sides now
won at 108,108 with 250 delivered. The previous departure games already
won at 108,128. See `casualties/verified.json` in the opening evidence.

Fourteen shorter opening controls matched across 208,712 native tick
positions and 64 payment prefixes. All six fixed garrisons kept their
command streams and endpoint hashes. Offset AttackMove still paid at
14,603. Offset Hold and both centerline controls paid seven ticks later
than before (14,605 and 14,632). All eight approach games ended without
a worker death, hit or replacement order.

The original isolated miner died at 1,032 or 1,031. On the final policy,
an unfunded solo worker saw the exposed position and ordered a return at
416, reached home at 845 and stayed unharmed against a stationary guard.
With an unseen departure it saw the post clear at 1,443, mined at 1,535
and delivered at 2,110. Eight funded trials distinguished 49 from 50,
51 and 2,000 alternate salvage. The latter three supported one hire and
40 delivered through 5,000 ticks. A separate friendly-observer trial kept
the guard visible past the memory timeout. The miner waited until its
team saw the guard actually clear, then earned ten.

The controlled Godot bridge ran both branches for 5,000 ticks from the
same injected survivor state. In each branch all 5,001 snapshot hashes and
serialized commands matched the independent native caller. The old
bridge trace records all 13 hits through death. See
`artifacts/unsafe-bridge-2026-11-24`. Review tested 356 group, guard,
finite-stock, occupancy and paired-fog cases with the official Release
library. Eight individual changes to the stored retreat fields and removal
of either of two guard observations changed the state hash. The
payment delay at a departing far-side defender, the remaining six lethal
posts out of 18 per spawn and the group outcomes are detailed in
`artifacts/unsafe-review-2026-11-24/review.md`.

Each frozen MSVC configuration passed 12/12 CTest, 15 malformed replay
cases and seven alias checks. All 2,000 cross-build hashes and ten
repetitions matched. A sandboxed Debug build hit C1902. The first local
retry overlapped a change to the simulation class layout and five
intermediate Debug tests crashed. Rebuilding all consumers from the
frozen headers passed in both configurations. The compiler reported C4456
for a locally shadowed guard name in the AI. See
`artifacts/unsafe-final-verify-2026-11-24.log`.

In 4,708 post-depletion samples per profile and revision on the development
host, whole-tick p95/p99 for one purchased offset guard went from
88.6/142.0 to 95.5/173.9 microseconds. The eight-guard case went from
108.8/144.0 to 93.8/127.7. Other verification jobs shared the machine.
In the controlled first-sight trial the reviewer measured about 255
microseconds per policy call on each side. See
`artifacts/unsafe-performance-2026-11-24/generated-perf-final/summary.json`.

Six native 240-tick loopback profiles passed. Generated-command p95 at
80 ms RTT was 102.25/101.61 ms. At 160 ms with four buffered ticks the
peers ran at 19.37/19.28 Hz and p95 reached 252.08/249.51 ms.
Four mixed-revision peer pairs rejected each other before executing
commands, and both generations' native readers rejected the other
generation's recordings. See `artifacts/unsafe-network-2026-11-24`.

### Windows package and match results

The frozen export is `artifacts/unsafe-package-2026-11-24/Voidfront.exe`.
All five playable files match the default export. Package SHA256 is
`723a28337377ef68b9b82d3b8b7c84663d5b773fa3d24c741333eae527505242`
for the PCK and
`f2a8ab14a49dd3c3e24196553433f761b28f98693f5439681c23ff06f436f651`
for the DLL.

In the 720p packaged economy fixture, worker 1 received the card order
at 6, reached the anchor at 44 and stopped at 45. The fixture also
returned loaded workers, built a Foundry and restarted. Its 1,107 ticks
matched eleven native replays. Eight native snapshots checked the recall
transition; an additional independent set of ten prefixes and seven
targeted mutations is in `artifacts/unsafe-ui-2026-11-24`.

The accelerated scripted player victory reached 4,512, hash
`626b249259694a35`. The ordinary-clock economic opponent won at 3,228,
hash `c6eb050f1aa74eae`. Both restarted and matched eleven native
replays each, with 13 and 11 corrupted ledgers rejected. The 289-frame
1600×900 movie is `artifacts/unsafe-victory-2026-11-24.mp4`. At the
counterattack five Striders are selected offscreen over dark ground.
The SC2 reference gives its victory title and emblem more prominence
than the buttons below. In the current export the victory title and
restart instruction still carry equal visual weight.

Two rendered clients also confirmed capped rounds of 32 and 64 ticks.
The guest observed its lobby disconnect with 63 ticks confirmed, and
both peers archived the final state. All eight archive replays matched.
See `artifacts/unsafe-peer-2026-11-24/summary.json`.

Both clients also completed a full contested economy match and returned
to offline play. They confirmed winner 0 at 7,180, hash
`ab3c9c9c400bcbda`. Their byte-identical recordings contained 44
commands. The audit matched 22 full native runs, 148 prefixes and ten
offline-return runs. It checked 82 phases and 32 rendered cargo views,
and rejected all 39 deliberate corruptions. The reports, captures and
replays are in `artifacts/unsafe-contested-2026-11-24` and
`artifacts/unsafe-contested-audit-2026-11-24`. These were scripted
matches on one development computer. Human play, LAN/Internet,
reference performance, balance and shipping review remain open.

## 2026-11-23 — the offset salvage defender and worker selection

Start a normal Glass Reach opening with a purchased Strider one tile to
the side of the previous guard post. The offset follows the mining player's
orientation. Set `--mining-player 1` to rotate the scenario.

```powershell
./build/windows/sim/Release/voidfront_headless.exe --map economy --profile depleted-home --mining-player 0 --approach-guard attack-move --approach-offset -1 --ticks 15000 --record artifacts/offset.vfr --metrics artifacts/offset.json
```

The accepted lateral offsets are −3 through +1. The next two posts to
the right intersect the defender's anchor. In an early diagnostic run
the Strider walked to the nearest legal position and never armed at the
requested +2 post. The runner now rejects those settings before recording.
Omitting the offset selects the original central post.

On the November 22 simulation, an isolated full-health worker at either
spawn saw the offset Strider at 386 and died at 935 without bringing ore
home. In both ordinary openings the mining side exhausted its home salvage
at 13,423 and saw the guard at 13,850. Its scout took damage
at 13,872 and was down to 12 HP when it started mining at 14,505. At
victory (14,828), two workers held ten alternate salvage apiece and
neither had banked it. The Hold control banked ten at 14,538.
The original recordings, event logs and stock Release replayer are in
`artifacts/offset-opening-2026-11-23`.

The initial fix rescued the first and third starting workers, but a
reviewer found a lost payment when an enemy worker occupied the second
worker's preferred slot. On the centerline opening both branches saw
the Strider at 392 and could not yet see the parked worker. The initial
fix went straight in. The corrected AI approaches a safe side to inspect
the field and lets Gather choose the actual service slot. With the
blocker present it banked forty at full health through 5,000 ticks on
both sides, with first payments at 1,141 (offset) and 1,158 (center).
With the same slot unoccupied, the offset worker still died at 1,032
or 1,031. Fog comparisons found identical mining commands until the
miner's team could observe different occupancy.

The independent review replayed 216 near-field trials, 22 finite-ore
trials and 24 variations on starting worker and slot occupancy. None
ended with less banked salvage or lower worker HP than the previous
revision. Six of 18 AttackMove posts remained lethal on each side,
down from eight. See `artifacts/offset-review-2026-11-23/review.md`.

In 1280×720 project renders of the same original replay, the scout's
card showed 92/100 HP and empty cargo on first damage. At 14,505 it
showed 12/100 HP and one salvage. F1 selected workers 1–3 and showed
the group's lowest worker HP, one salvage and seven flux. The return
button was disabled for the empty group and enabled for the loaded one.
Both headings fit. The minimap and bright deposit still obscured part
of the scout in the world view. See `artifacts/offset-card-2026-11-23`.

### Paid openings, native playback and the Windows client

The 14 paid openings covered both spawns, Hold and AttackMove on the
old and offset approach, plus one, four and eight fixed guards. A
separate driver constructed the foundry, purchased the defenders and
recorded the miner's decisions. The stock Debug and Release generators
matched its canonical command bodies. Both readers reproduced every
tick in all 14 recordings (208,712 positions). All six fixed garrisons
retained their earlier endpoint hashes.

| Paid guard, either spawn | Previous first bank | Final first bank | Final damage to miners |
| --- | ---: | ---: | ---: |
| Offset AttackMove | None before victory | 14,603 | 0 |
| Offset Hold | 14,538 | 14,598 | 0 |
| Centerline AttackMove | 14,602 | 14,625 | 0 |
| Centerline Hold | 14,602 | 14,625 | 0 |

In the offset AttackMove opening the scout mined its first unit at
13,985. At 14,603 its cargo fell from ten to zero and the bank rose from
1,450 to 1,460. The same actor stood at its own anchor's service position.
Sixty-four independent native prefixes checked the eight approach games
across both builds. Seven 720p Godot **project** frames reproduced the
recorded positions, cargo, health and sight of both players. The full
evidence is in `artifacts/offset-opening-2026-11-23`, including
`summary.json`, `payments.json` and `final-views-p0` / `final-views-p1`.

The isolated Godot extension with an offset guard and one surviving
worker banked 10 at 1,099, 2,219 and 3,339. The November 22 extension
lost the worker at 935. At the final revision all 3,601 Godot states and
all 13 commands matched an independent native caller. The custom starting
state and binary fingerprints are in `artifacts/offset-bridge-2026-11-23`.
The mirrored service-slot, finite reserve and fog regressions are in
`artifacts/offset-tests-2026-11-23`.

Final Godot 4.7.2, templates and godot-cpp pins passed verification.
Both MSVC configurations reported content `5b9c4da1e9e37bbd`, 12/12
CTest, 15 malformed replay cases and seven alias cases. The 2,000-tick
cross-build trace and ten repeated traces matched. An initial sandboxed
build hit C1902, and a sandboxed package test timed out on its loopback
handshake. Scoped local retries completed. See
`artifacts/offset-final-{verify,package}-2026-11-23.log`.

The frozen Windows build is `artifacts/offset-package-2026-11-23/Voidfront.exe`.
Its five playable files matched the default export. The package PCK is
`cc5a7ec4ffb9e413ae224dcf097e6912a509ad4769f6d41914d8f0605d590e0a`
and the bridge DLL is `f27c3f9b2adfbfb311eb97a4728a7cfc6bcee32fb7b018a486298a2f54ac1aee`
(SHA256). Two old temporary files in the default package directory were
left intact.

The exported scripted win reached 4,512 (`626b249259694a35`, 42 commands)
and the ordinary-clock AI win reached 3,228 (`c6eb050f1aa74eae`,
21 commands). Both restarted and matched 11 native runs. Their audits
rejected 13 and 11 mutations. Production reached 1,992 with 12 commands,
11 matching native runs and seven rejected mutations. The 289-frame
movie at 1600×900 shows the worker card updating during gathering and
return, then production, combat, victory and restart. At counterattack
the camera showed largely dark ground while the card identified five
offscreen Striders. The retained SC2 outcome image gives more prominence
to victory and visually distinguishes the available actions. See
`artifacts/offset-{victory,defeat,production}-audit-2026-11-23` and
`artifacts/offset-victory-2026-11-23.mp4`.

### Timing and networking

Four alternating Release measurements per revision and profile covered
4,708 post-depletion ticks per group on the development host. The offset
interceptor's median/p95/p99 whole tick went from 40.1/80.5/128.0 µs to
41.1/88.8/168.2 µs. With eight fixed guards the corresponding numbers
were 68.4/133.0/333.7 and 67.1/140.3/356.5 µs. The final input phase
at 14,120 took 1.33–2.12 ms across runs and issued orders to three units.
The benchmark includes command recording and other jobs shared the host.
The representative large-battle and reference-hardware gates remain open.
See `artifacts/offset-review-2026-11-23/review.md`.

Six 240-tick native loopback profiles passed. At simulated 80 ms RTT
with 20 ms jitter and 1% loss, generated-command p95 was 109.55/108.64 ms.
At 160 ms, two buffered ticks ran at 18.58/18.63 Hz. Four buffered ticks
reached about 19.975 Hz without stalls at 202.87/203.18 ms p95. Each
profile supplied 12 commands per peer. Four mixed-revision pairs rejected
the other build before executing any command. Both packaged clients
also archived two capped rounds at 32 and 64 ticks, including guest
lobby loss with 63 confirmed, and all eight archive replays matched.
See `artifacts/offset-network-2026-11-23` and `artifacts/offset-peer-2026-11-23`.

In a full contested loopback match both clients confirmed winner 0 at
7,181, hash `9bc41ccdeb5367c7`, and returned to offline play. Their
byte-identical recordings reproduced 44 commands over 22 full native
runs and 153 prefixes. The audit checked 82 gameplay phases, ten
offline-return runs and both viewpoints at 32 cargo captures, and
rejected 39 deliberately corrupted reports. The host harvesting frame
showed three workers, ten salvage and one returning worker, matching
the snapshot at 3,285. The two processes took 367.7 seconds and peaked
at 251,334,656 and 246,198,272 bytes on this host during concurrent work.
See `artifacts/offset-contested-audit-2026-11-23/summary.json`.

## 2026-11-22 — approaching a mobile salvage defender

The seed-42 Glass Reach replay harness can now place one normally purchased
Strider six tiles along the approach to the alternate salvage field. The
defender receives either Hold or AttackMove at its own position. Both
players open with three workers. Home salvage runs out at tick 13,423.

```powershell
./build/windows/sim/Release/voidfront_headless.exe --map economy --profile depleted-home --mining-player 0 --approach-guard attack-move --ticks 15000 --record artifacts/approach.vfr --trace artifacts/approach.trace
```

Change `--mining-player` to 1 for the opposite spawn or `--approach-guard`
to `hold` for the stationary control. The numeric `--guards` option retains
the garrison beside the field. The runner rejects unknown stances, an
approach guard count other than one, an unrelated profile, and setup overrides
combined with replay input.

On the November 21 binary, both full openings first saw the Strider at
13,858. AttackMove hit the scout at 13,881, ReturnCargo followed at 13,940,
and the scout died at 14,058. Its team banked zero alternate salvage before
victory. Hold hit the scout at 13,900, but all three workers survived and
ten salvage reached the anchor at 14,542. The smaller controlled encounter
starts with one worker, one guard and an exhausted home field. There Hold
and AttackMove gave the mining side identical visible positions through
403. At 404 the guard began to move and a direct retreat was already too late.
Forcing ReturnCargo at 405 still lost the worker at 974 on both sides.
See `artifacts/interceptor-opening-2026-11-22/old-{hold,intercept}-p{0,1}.tsv`
and `artifacts/interceptor-review-2026-11-22`.

### Worker cargo at death and restart

The previous packaged guest defeat showed two cyan cubes on workers 4 and 6,
dead in explored fog with ten and four flux still recorded. Rendering
the same snapshots at 1280×720 showed zero bright cyan pixels in the two
original cargo patches after the fix (209 and 210 previously). Live flux
and salvage stayed visible. The independent review checked 96 worker
observations including 24 restart rows and nine loaded enemy observations
in fog. A separate comparison against retained native replay prefixes
checked the new capture records at all 32 screenshot events and rejected
12 deliberately damaged records. See `artifacts/cargo-view-2026-11-22/review.md`.
Use `--require-cargo` with `tools/verify_net_match.py` to require both clients'
observations. Older reports identify cargo visibility as unmeasured.

### Routing, partial loads and repeat deliveries

The tested approach uses visible armed contacts and their acquisition radii
to choose a waypoint, then resumes ordinary gathering. The worker can also
steer on the tick a full or final partial load starts its return. An early
candidate delivered once and died on the second trip. Another kept sending
the worker back to the same waypoint after it resumed Gather near a Hold
guard. The final route makes progress toward the destination and leaves
room beside the deposit for its service position.

| Full opening, either spawn | Workers lost | Alternate mined | Alternate banked | First bank tick | Victory tick |
| --- | ---: | ---: | ---: | ---: | ---: |
| Prior AttackMove | 1 | 10 | 0 | — | 14,824 |
| Final AttackMove | 0 | 20 | 10 | 14,602 | 14,815 |
| Prior Hold | 0 | 20 | 10 | 14,542 | 14,815 |
| Final Hold | 0 | 20 | 10 | 14,602 | 14,815 |

All four final scouts and their two teammates kept full HP. The detour
cost the Hold control 60 ticks (three simulated seconds) to its first
delivery. In both mobile openings a canonical Move was issued on sight at
13,858. Worker 3 or 6 mined the first unit at 14,013. Sixteen independent
native prefixes confirmed extraction, worker position at its own anchor,
cargo 10→0 and bank 1,450→1,460. The six prior one/four/eight-garrison
endpoints and state hashes also matched their historical results. All ten
openings matched an independent driver's command bodies and both MSVC
builds' generation and replay traces through 149,278 tick positions.
See `artifacts/interceptor-opening-2026-11-22/{summary,bank-prefixes}.json`.

With only one miner in the controlled scenario, both stances and
orientations now bank ten at 1,123 and thirty at 3,403 with 100 HP. A
defender withdrawing unseen after the first payment removes the need for
later detours once its absence can be observed. All 22 cases with 1–11
ore remaining banked the entire reserve and retained full HP through
5,000 ticks. Across 216 trials with 18 nearby guard positions and six
behaviors per orientation, AttackMove killed the worker at eight positions
per side (previously twelve). A guard at offset (-1,-6) still kills it at
935. The independent reviewer banked ten at 1,115 in that case with a
different canonical waypoint. See `artifacts/interceptor-review-2026-11-22/review.md`.

Both isolated Godot extensions used the same final simulation and a
controlled reset. With the previous bridge's 20-tick call interval, the
worker banked ten, took damage at 651 and died at 1,251. The new bridge
lets the simulation decide on every advance. Its off-cycle loaded Move
orders at 603, 1,743 and 2,883 led to three payments and full HP.
Both callers' complete command bodies and 3,601 snapshots each matched
their respective native oracle. The custom starting state is required
for this comparison. The ten normal-opening VFRs above replay from
standard setup. See `artifacts/interceptor-bridge-2026-11-22/review.md`.

With four alternating Release generations per version and profile, the
independent reviewer measured 4,708 post-depletion ticks per group. Whole
tick time including AI had p95/p99 of 67.4/107.8 µs before and
65.0/129.1 µs after for one interceptor. Eight fixed guards measured
90.2/143.6 µs before and 88.7/121.1 µs after. The development host
ran other jobs concurrently, and one-guard play changed between builds.
Reference-battle and frame-time gates remain open. See
`artifacts/interceptor-review-2026-11-22/generated-perf-fingerprinted/summary.json`.

### Windows package and replay evidence

Pinned Godot 4.7.2, templates and godot-cpp passed validation. The final
MSVC Debug and Release builds share content ID `620a43ec80fe00a1` and each
passed 12/12 CTest, 15 malformed replays and seven output-alias cases.
All 2,000 cross-build hashes and ten repeat traces matched. Both stock
readers rejected recordings from the other content revision. The initial
sandboxed build hit MSVC C1902. A local retry worked. One intermediate
package failed the repeated-trip test. The final package passed it.
See `artifacts/interceptor-final-{verify,package}-2026-11-22.log`.

In the 1600×900 exported player victory, 42 commands produced winner 0 at
4,512, hash `626b249259694a35`. In a separate ordinary-clock 1280×720
game, 21 commands produced AI victory at 3,227, hash `25791d3169eeb318`.
Both restarted and matched eleven native replays each. The audits rejected
13 and 11 corruptions. The 289-frame, 30 fps movie shows gathering,
training, the result and restart in accelerated play. Its 29.7 s capture
sampled 1,394,900,992 bytes peak working set. The ordinary-clock defeat
took 171.2 s and sampled 960,339,968 bytes. See
`artifacts/interceptor-{victory,defeat}-audit-2026-11-22/summary.json` and
`artifacts/interceptor-victory-2026-11-22.mp4`.

Separate 720p package processes played two capped rounds of 32 and 64
ticks. The guest observed lobby disconnect with only 63 confirmed and
an empty archive. Both clients subsequently confirmed 64 and saved
matching archives. All eight Debug/Release archive replays matched.
See `artifacts/interceptor-peer-2026-11-22/summary.json`.

The complete two-client contested match ended with winner 0 at 7,227,
hash `4b60e451be629dca`. Both clients returned to offline play. Their
byte-identical shared recordings matched 22 full native runs and 119
prefixes. The audit covered 44 commands, 82 gameplay phases, ten offline
return runs, all 32 captured cargo lists and 39 rejected corruptions.
At the final tick, only the host could see loaded worker 3. Guest workers
4 and 6 had zero HP and still held ten and four flux in the simulation.
The guest displayed no cargo. The two-process loopback run took 369.0 s
and sampled peak working sets of 245,727,232 and 240,783,360 bytes.
See `artifacts/interceptor-contested-audit-2026-11-22/summary.json`.

Six separate-process native pairs completed 240 ticks in the delay study.
Debug/Release traces and ten repeats agreed. At 80 ms simulated RTT with
20 ms jitter and 1% loss, generated-command p95 was 109.49/111.36 ms.
At 160 ms RTT, two buffered ticks produced 18.34/18.32 Hz. Four restored
19.98 Hz for both peers with command p95 of 205.38/206.13 ms. The
initial sandboxed peers timed out in their handshake. The local retry ran
one pair at a time while other jobs shared the development machine. This
measures generated commands over loopback. Physical-network, human input
and 30-minute soak gates remain open. See
`artifacts/interceptor-delay-verified-2026-11-22/summary.json`.

The 1280×720 replay samples at 13,941 show a damaged worker among enemy
units in the previous opening and a full-health worker outside the camp
in the revised one. At 14,013 the new worker has one salvage and the
reserve reads 1,839. Review caught a misleading passive-fixture briefing
on diagnostic renders. Recaptured frames label the original tick and player,
and their UTF-8 card text agrees with Godot's report. See
`artifacts/interceptor-opening-2026-11-22/{replay-prior,replay-final}`.
The new packaged guest defeat shows dark workers with both cargo blocks
gone. The retained StarCraft II outcome gives the result title much more
prominence than the action text. Voidfront still shows both lines at
similar size, and the terrain, structures and deposits remain blockouts.

The five frozen playable files in `artifacts/interceptor-package-2026-11-22`
matched `artifacts/package`. PCK SHA256 is
`763f93fd2e3685b146508e752b52c751820f8b7a6f7cff0037144ea4cba83dad`
and the bridge DLL SHA256 is
`140656318323e3d9305adbb4e42b74ad7891824304a41f9918c31731556c06f2`.

## 2026-11-21 — economic AI at a defended alternate salvage field

Source `b645fff`. In each seed-42 Glass Reach opening, three workers gathered all
2,000 home salvage before control passed to the economic AI. The opponent
used normal orders to build a Foundry, pay for its Striders, position them
on the approach and Hold. Its workers stopped mining after the last purchase.
Home ran dry at tick 13,423 with 1,980 in the mining player's bank. Each row
below was played from both spawns. Counts are per match.

| Hold guards | Worker deaths, old → new | Paid replacements, old → new | Alternate salvage mined, old → new | Banked before victory, old → new | First victory tick, old → new |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 1 | 1 → 0 | 1 → 0 | 26 → 1 | 0 → 0 | 14,885 → 14,884 |
| 4 | 1 → 0 | 1 → 0 | 20 → 0 | 0 → 0 | 14,963 → 14,967 |
| 8 | 2 → 0 | 2 → 0 | 10 → 0 | 0 → 0 | 15,095 → 15,158 |

With eight guards the scout saw the first defender at 13,855. Both friendly
Striders were more than eight tiles from the patch. The old AI assigned Gather
at 13,900 after its scout had taken damage. The scout died at 13,909 and a
second worker died at 14,167. Two payments reduced the bank from 1,450 to
1,350. The revised AI recalled the scout at 13,860. It lost sight at 13,866,
the army regained sight at 14,076, and workers received Gather at 14,900.
All three kept full HP. The eight-guard win took 63 additional ticks.

Reproduce either orientation by changing `--mining-player` to 0 or 1. For
one and four guards, use the corresponding tick count from the table. Omitting
both new options runs the original unguarded opening.

```powershell
./build/windows/sim/Release/voidfront_headless.exe --map economy --profile depleted-home --mining-player 0 --guards 8 --ticks 15158 --record artifacts/guard-check.vfr --trace artifacts/guard-check.trace
python -B tools/render_replay_samples.py artifacts/guard-check.vfr --player 0 --frame 13861:3 --frame 13888:3 --frame 14901:3 --out artifacts/guard-view
```

Both MSVC builds generated the same VFR bytes as a separately written opening
driver for all six cases. Generation and playback matched at every tick
(90,018 tick positions). The independent reviewer regenerated all 172 AI
orders after depletion. Changing a legal ReturnCargo to a legal Stop in a
prefix was accepted by playback and rejected by the independent policy
check. The unguarded control mined at 13,955 and banked ten at 14,542.
See `artifacts/defended-native-2026-11-21/summary.json`,
`artifacts/defended-review-2026-11-21/review.md` and
`artifacts/defended-unguarded-2026-11-21/ledger.log`.

The smaller native cases use a controlled starting state and both spawns.
Hidden guards and civilian twins produced the same orders until sight.
A defender can be visible before its deposit is visible. Seeing a deposit
does not reveal an adjacent guard in fog. A guardian leaving unseen allowed
the sole scout to retry at 1,040, mine at 1,547 and bank at 2,128. When
an escort visibly killed the guard at 54, an empty recalled scout turned
back at 60. The first implementation sent it all the way home until 500.
A scout carrying three instead banked all three at 492 and resumed at 500.
Six tiles beyond the field, a stationary Strider allowed a full delivery at
1,061. A longer-range Lancer in the same position prompted recall at 480.
The first candidate treated the distant Strider as a threat. Final coverage
uses weapon reach plus two tiles for the approach and service positions.

Pinned Godot 4.7.2, export templates and godot-cpp passed their checks.
Protocol 13 now has content ID `527afd5cffa8e588`. Stock readers rejected
the other content revision's VFR in both directions. The final Debug and
Release builds each passed 12/12 CTest, 15 malformed recordings and seven
output-alias cases. The 2,000-tick cross-build trace and ten repeats matched.
See `artifacts/defended-final-verify-2026-11-21.log`. A sandboxed loopback
handshake timed out and Godot's safe-save failed on the initial import.
Scoped retries passed. An intermediate verification used differing Debug
and Release content IDs. Final verification records the same ID twice.

The project renderer displayed adjacent native VFR snapshots with each
mining player's fog, scripted selection and camera. At 13,888 the old
scout is damaged beside the guards. The final scout is at full HP on its
return, with the enemy base under fog and “Returning to anchor” on its card.
The heading clears on its new Gather order. Position checks caught duplicate
actor nodes caused by JSON numeric IDs. Only the corrected stills under
`artifacts/defended-playback-2026-11-21/verified-{base,final}-p{0,1}`
support this comparison. The guarded frames are sampled project renders.
The separate Windows export played the complete offline and network fixtures.

The packaged player victory ended at 4,512 (`5a9f9a681876181e`, 43 orders).
The ordinary-clock AI victory ended at 3,227 (`718f4ad6fa4c2710`, 21 orders).
Both restarted, matched 11 native playbacks and rejected 13 and 11 corrupted
reports respectively. Final reserves replaced the active objective at
1080p victory (30 salvage, zero flux) and 720p defeat (both zero).
The victory movie shows the group heading “2 returning to anchor” and two
cargo blocks. Its 289 MP4 frames at 30 fps represent 578 source frames at
60 fps from accelerated play. The real-time defeat capture took 171.4 s
and sampled 963,813,376 B peak working set. Concurrent runs and test
instrumentation limit these measurements. See
`artifacts/defended-{victory,defeat}-audit-2026-11-21/summary.json` and
`artifacts/defended-victory-2026-11-21.mp4`.

The two-client lobby test played capped rounds of 32 and 64 ticks. Guest TCP
EOF occurred with 63 ticks confirmed. Both clients confirmed 64 and saved
matching archives. All eight Debug/Release archive playbacks passed.
See `artifacts/defended-final-peer-2026-11-21/summary.json`. Compared with
the retained SC2 result screenshot, Voidfront's result and keyboard action
share the same visual weight, and stacked garrison health bars are difficult
to associate with individual units. See the dated visual review.

The frozen export `artifacts/defended-package-2026-11-21` and
`artifacts/package` match across five playable files. PCK SHA256 is
`5501ef347e62e488f297261536ae9b8df559e6b58a45c8c498201e137bf942f7`.
Release bridge SHA256 is
`24ab7b355325fa53ea477ee64146200f0abd1b18dde75fa87ec245e5488de27a`.
The November 20 export remains available.

Two rendered clients also finished a contested 1v1 at 7,228 with state
hash `25c761d005eac6e5`. The winner's reserves were 65 salvage and five
flux and the loser's were 68 and five. Each client returned to offline
play and moved a worker. The 369.6 s local run sampled peak working sets
of 241,864,704 and 240,439,296 B. The final audit verified 44 canonical
commands, 22 full replays, 120 prefixes, 82 gameplay phases and ten
offline-return runs. It rejected 35 deliberate corruptions. See
`artifacts/defended-contested-audit-2026-11-21/summary.json`.
In the losing view, workers 4 and 6
were dead in explored fog but their cargo blocks remained bright. The
visual handoff is to hide or subdue cargo on a corpse while preserving
the recorded cargo. Images and snapshots are in
`artifacts/defended-contested-2026-11-21`.

The independent CPU diagnostic alternated four old and four final Release
runs with identical command bodies and matched gameplay metrics. It adjusted
the compatibility header for this measurement only. For 6,688 post-depletion
step samples per build, old median/p95/p99 were 47.7/84.0/115.8 µs and
final values were 48.1/71.7/106.8 µs. Concurrent host workloads and this
small 64×48 encounter preclude a performance improvement or budget claim.
See `artifacts/defended-review-2026-11-21/perf-527afd5cffa8e588/summary.json`.

**Remaining failure.** In a 60-case controlled survey a Strider on
AttackMove six tiles toward the approach intercepted the lone scout.
Both sides saw the guard at 394, took damage at 417 and recalled at 460.
The scouts died at 949 and 946 with zero banked. The same-position Hold
controls delivered ten at 1,061 with full HP. See
`artifacts/defended-native-2026-11-21/approaching-mirrored.log`.
Human matches, route safety, competitive balance, reference battle
performance, physical-network soak and the production gates remain open.

## 2026-11-20 — camera framing, covered corners and resource labels

The old 64×48 Glass Reach camera at size 27 projected player 0's Home view
from x −14 to 34 and z −5.13 to 30.13. Player 1's Home view reached x 86
and z 53.13. At the far zoom, the southeast minimap click reached x 94 and
z 69.51. The original source with the new input fixture failed all 19 of
its original floor-containment checks. Its worker still reached the four
open edges. See `artifacts/camera-baseline-2026-11-20/baseline.json` and
`artifacts/camera-projection-2026-11-20/baseline.log`.

Source `c3dc4be` bounds the orthographic ground footprint on both axes and
retains the requested Home or minimap focus through zoom. Player 0's new
default view covers x 0–48 and z 0–35.26. Player 1 sees x 16–64 and
z 12.74–48. In an intermediate build a selected worker could receive no
world order in either southern corner at sizes 14, 27 or 36. The old
camera had accepted all six clicks. Hold Space now exposes either target
for a normal click, preserving selection. Release, loss of window focus
and opening setup restore the HUD. The isolated focus test used Windows
activation messages and observed Godot's focus-exited signal.

The following runs used the same frozen Windows export. Each applied 14
canonical commands, retained 23 four-ray samples, clicked a worker at
each of four open edges and two HUD-covered corners, and mined one unit
from the opposing deposit. Each report matched a full Debug and Release
replay and twelve Release prefixes at the worker's stage and destination
positions. Actual input dispatch ticks can vary between captures.

| Window | Captured play area | Final tick | State hash | Sampled peak working set |
| --- | --- | ---: | --- | ---: |
| 1280×720 | 1280×720 | 2832 | `83994c7db0d9ddde` | 220,545,024 B |
| 1920×1080 | 1920×1080 | 2816 | `a5e555e19734a0ae` | 227,393,536 B |
| 1280×960 | 1280×720 | 2832 | `83994c7db0d9ddde` | 233,353,216 B |

The normal window preserves a 1600×900 logical viewport. The 4:3 window
exercised letterboxing and physical mouse-coordinate conversion. A separate
project probe resized the logical viewport itself through four aspect
ratios on the 32×24, 64×48 and 128×128 maps. All 148 projected corner
samples passed. The 32×24 movement fixture retained its three exact
arrivals and nine stationary ticks. Scale128 retained its Move, Stop and
restart with four walkers per side. See `artifacts/camera-projection-2026-11-20`.
With a forced 2560×720 logical viewport on the small map, both zoom limits
coincide at size 9. Normal letterboxed windows retain their zoom range.

Reproduce a packaged run and its native audit with fresh output names.

```powershell
./tools/capture.ps1 -Packaged -PackagePath artifacts/edge-package-2026-11-20/Voidfront.exe -CameraEdge -Resolution 1280x720 -Name edge-check
python -B tools/verify_camera_edges.py artifacts/edge-check.json --out artifacts/edge-check-audit
```

See `artifacts/edge-final-{720,1080,4x3}-2026-11-20-audit/summary.json`.
The independent reader unpacked all 14 commands from the 720p VFR, checked
both native traces and decoded all ten PNGs. It found the first auditor
accepted a screenshot timestamp of −20. The corrected audit binds each
image to the relevant camera or action interval. It rejected that timestamp,
a positive early capture and a false resolution. A 4:3 trial then exposed
an incorrect full-window PNG expectation. The final audit checks the
launcher's requested window, the fitted viewport dimensions and the
package fingerprints. See `artifacts/camera-edge-review-final-2026-11-20/focus`.

The project renderer also replayed the previous 15,000-tick mining sequence
and reproduced its VFR bytes. At the same extraction tick, 13,955, the
worker bar now occupies pixel rows 522–524 above the full reserve count.
The orange anchor's full HP label draws above the fog edge while its root
remains hidden outside current vision. Packaged capture and independent
pixel inspection confirmed both labels. See
`artifacts/edge-hud-2026-11-20/final/before-after-labels.png`,
`fog-pixel-audit.json`, `input-review.json` and `review.md` in that folder.

The retained SC2 result image has a more compact resource strip and
clickable outcome actions. Blizzard's resource guide also describes reading
reserves in the selected resource's status display. Voidfront's default
Home view still devotes much of the center to unexplored fog. At 720p the
instructions are dense, displaced bars can be hard to associate with
stacked workers, and the southern wall covers part of the selection ring.
In the guest's contested-combat view the minimap covers the end of the
southeast reserve label until the player clears the HUD. The offline
defeat screen still carries the opening objective above its result panel.
See `artifacts/outcome-sc2-reference-2026-11-17.jpg` and the
[StarCraft II resource guide](https://news.blizzard.com/en-us/article/4488900/game-guide-resources).

Pinned Godot 4.7.2, its Windows templates and godot-cpp revision
`05057de73de4b99f114d36c40d84ca46926c0e25` passed the build checks.
Both MSVC configurations passed 12/12 CTests, 15 malformed VFRs and seven
output aliases. The 2,000-tick cross-build replay and ten Release repeats
matched. An initial sandbox C1902 required a scoped build retry, then a
concurrent project probe held the Debug DLL during linking (LNK1168).
After the probe exited the full check passed. See
`artifacts/camera-native-final-2026-11-20.log`.

In the frozen package the scripted counterattack destroyed the enemy
anchor at tick 4,512, hash `a71732fb7ccf7c95`, then restarted. The 42
commands matched all 11 native replay runs and the audit rejected 13
mutated reports. On the ordinary 20 Hz clock the economic AI won at tick
3,227, hash `d9bc88be684ab7e0`. Restart restored the opening and the AI
resumed gathering. All 11 native runs matched and 11 mutations were
rejected. The latter instrumented run took 169.54 seconds and sampled a
peak working set of 964,341,760 bytes on the development host. The movie
fixture advances eight simulation ticks per rendered frame. Its 578 frames
are preserved at 30 fps, 1600×900, in `artifacts/edge-victory-2026-11-20.mp4`.
The inspected sequence shows production, camera changes during the assault,
the victory panel and the restarted base. Both audits are in
`artifacts/edge-{victory,defeat}-audit-2026-11-20/summary.json`.

Two separate rendered clients moved the camera away and used Home to return
to their own spawn. Their 720p captures show each side's three workers,
anchor and starting salvage. Both 32/64-tick rounds completed. In round
two the guest observed TCP EOF at tick 64 with 63 confirmed and no archive,
then both clients confirmed 64 and saved replays. Eight native archive runs
matched. See `artifacts/edge-peer-2026-11-20/summary.json` and the two
`p*-home.png` captures beside it.

The separate full contested match first ended at tick 7,227 with player 0
winning, hash `461e31da26616e72`. The two packaged clients recorded
byte-identical VFRs containing 44 commands and both returned to offline
play, selected their own three workers and moved them. The audit passed
22 complete native replays, 119 prefixes, 82 recorded phases and ten
offline-return replays or prefixes. It rejected 35 altered reports. The
loopback pair took 369.05 seconds and sampled peak working sets of
247,910,400 and 252,624,896 bytes. The captures exercised scripted combat
and the human-play and physical-network gates remain open. See
`artifacts/edge-contested-audit-2026-11-20/summary.json`.

All five playable files in `artifacts/package` match the frozen
`artifacts/edge-package-2026-11-20` export. Its PCK SHA-256 is
`ae76601bdbaed6cbd3d035e9b673134c70df86627c31dbc768ba24026197a327`
and the Release bridge is
`ca14ca512bb3eda74a777d6a2f75461b772958c7cbeaab3d7d2e1113d30eafd2`.
The previous `artifacts/finite-package-2026-11-19` export remains available.

An independent CPU timing comparison alternated the old and current HUD
implementations (old, current, current, old) in separate 1280×720 project
processes. Each discarded 50 draws and measured 250, using the same camera,
opening hash, three visible workers and two labels. For 500 draws per
version, median/p95/p99 HUD draw-submission times were 111/151/191 µs
before and 131/166/218 µs after. Per-run p95 values were 126/162/166/165 µs
in run order. Tails overlapped and native verification also used the host.
This measures one CPU submission function on the development RTX 2070 SUPER
machine with the simulation frozen. Whole frames, crowded battles, input
latency and reference hardware still need measurements. See
`artifacts/camera-hud-perf-2026-11-20/summary.json`.

## 2026-11-19 — scouting after the home deposit is empty

Glass Reach has two 2,000-salvage deposits, one at each start. The central
deposits supply flux. The pre-change Release library spent its last 50 on
a worker and issued zero Move or Gather orders over the next 2,000 ticks
when the other start was unexplored. Both spawn orientations reproduced
the stall with zero or one survivor and with the hidden deposit empty or
full. With the other deposit explored and dark, its actual contents changed
the old AI's first decision. See `artifacts/finite-baseline-2026-11-19`
and the independent counterexamples in `artifacts/critic-finite-2026-11-19`.

The native economy tests shorten reserves and apply controlled casualties
to reach the last-50 decision. They cover prior sight, remembered depletion,
partial worker loads, visible reserves of 1/49/50/99/100, a paid military
scout and a blocked Foundry exit. The hidden-stock twins compare canonical
orders before sight returns. The receipt and movement tests also cover a
previously assigned worker continuing an outbound or return trip in fog.

For a recording from ordinary opening state, use the following profile.
The initial command sends all three player-0 workers to gather. After
they exhaust the full deposit, the economic AI takes control. Player 1
holds its starting position. All orders enter the normal command pipeline.

```powershell
./build/windows/sim/Release/voidfront_headless.exe --map economy --profile depleted-home --ticks 15000 --record artifacts/depleted-home.vfr --trace artifacts/depleted-home.trace --metrics artifacts/depleted-home.json
```

**Results.** Final `tools/verify.ps1` passed all 12 CTest cases in both MSVC
configurations, 15 malformed replays and seven output-path alias checks per
configuration, the 2,000-tick cross-build comparison and ten Release repeats.
The final economy test logs are byte-identical. A survivor first saw the
alternate at 1,462, mined at 1,527 and delivered at 2,114. With no surviving
worker, the paid recruit reached those milestones at 1,562/1,640/2,213.
Each pair matched under 180-degree rotation. A trapped military scout with
all eight exits blocked triggered a worker purchase. An ordinary paid scout
revealed the alternate and the reserved 50 funded a worker at 5,101.

Independent probes found two issues during development. A worker already on
a valid trip reacted to a hidden stock change 49 tiles away. The final worker
continues until its team observes depletion and can finish returning cargo.
The second issue spent the last 50 on a miner when the sole remaining patch
held one salvage. In the final fixture with no workers, a ready Foundry and
the alternate known empty, the AI fielded a Strider at 3,660. With 50 still
in the patch, it hired a worker, mined all 50 and fielded a Strider at 4,840.
See `artifacts/finite-cases-{debug,release}-2026-11-19.log` and
`artifacts/critic-finite-2026-11-19/final*.log`.

The full-size opening recording is in `artifacts/finite-opening-2026-11-19`.
Debug and Release generated identical command bytes and 15,000 tick hashes.
The Godot project renderer reissued each order through the native bridge,
matched every hash and wrote the original VFR bytes back. Worker 3 started
scouting at command tick 13,460, extracted its first opposing salvage at
13,955 and delivered ten to its own anchor at 14,541 (bank 1,450 to 1,460).
Six independently replayed Release prefixes verified the adjacent states,
service positions, cargo and bank. See `project-render.json`, the three
`project-*.png` captures, and the critic's `prefix-review-project-render.json`.
The exported EXE opened its ordinary setup on the external-script attempt,
which timed out. The three opening images came from the project runtime.

In the separate packaged victory fixture, player 0 won at tick 4,512 with
hash `9207566f6fe14bbe` and restarted. The AI paid for worker 21 at 3,920.
It mined ten at home and died at 4,184 carrying all ten. The optional
`--require-ai-recruit` delivery check correctly failed. At both 3,900 and
4,060, the preceding version issued new Gather orders to a flux field under
explored fog (visibility 1). The revised AI issued neither order in this
raid. Both revisions' replay prefixes and the recruit's actual fate are in
`artifacts/finite-opening-2026-11-19/raid-review.json`.

The standard victory audit matched all 4,512 ticks in one Debug and ten
Release runs and rejected 13 altered reports. A second packaged match on
the normal 20 Hz clock ended in AI victory at 3,227, hash
`9176a5c03d0bb930`, and restarted. Its 21-command recording matched all 11
native replays and rejected 11 altered reports. The instrumented match took
169.5s and sampled 951,685,120 bytes peak working set. The reports are in
`artifacts/finite-victory-standard-audit-2026-11-19/summary.json` and
`artifacts/finite-defeat-audit-2026-11-19/summary.json`. Reproduce with
`tools/capture.ps1 -Packaged -Victory -Movie -Ticks 7000 -Name finite-victory`
or `tools/capture.ps1 -Packaged -Match -MatchRealtime -Ticks 4500 -Name finite-defeat`,
then run `python -B tools/verify_match_capture.py` on the report with a fresh
`--out` directory.

The frozen export is `artifacts/finite-package-2026-11-19`. Its five playable
files match `artifacts/package`; the preceding frozen package is retained.
The pinned engine reported `4.7.2.stable.official.ed1daf0bf` and godot-cpp
matched `05057de73de4b99f114d36c40d84ca46926c0e25`. Sandbox C1902 and
Godot safe-save failures cleared on scoped retries. Protocol 13 carries
content ID `88e62b3ede84819d`. Both the old and new readers rejected the
other version's opening VFR. Release bridge SHA256 is
`9872468d88a3058ef16e6e29a63e0e4165a35d023849e037175a032a4a2e4bb1`.

Two rendered clients confirmed 32 and 64 ticks in separate rounds; the
second crossed guest TCP loss with only 63 ticks confirmed. All four
archives replayed in Debug and Release. Results are in
`artifacts/finite-peer-2026-11-19/summary.json`. In a separate native
seed-42 mirrored AI duel both anchors fell on tick 20,622. The full
36,000-tick recording matched Debug playback. The old build still had both
anchors alive at the cap. This single symmetric matchup cannot establish
competitive balance.

The 578-frame packaged victory movie shows the home build, the fighting
and the result panel. Four sampled movie frames and the original PNGs show
large empty areas beyond the map. At 1280×720 the health bar obscures the
resource count at the opposing deposit. The retained SC2 victory reference
dims the field and presents distinct action buttons. Voidfront shows the
opening objective and a keyboard restart prompt over the result. The
instrumented movie sampled 1,396,375,552 bytes peak working set over 41.7s.
No reference-hardware performance, human play or defended alternate mining
acceptance is established by these captures.

## 2026-11-18 — economic AI replaces workers after a raid

The prior Release simulation library fails the new casualty test with
`funded AI failed to restore three workers through the anchor queue`.
The preceding packaged victory replay contains zero AI worker orders, even
though the opponent had two workers and 50 salvage at tick 3,920.
The prior library, replayer and failure logs are in
`artifacts/worker-recovery-baseline-2026-11-18`.

MSVC Debug and Release each passed all 12 CTest cases, 15 malformed-replay
cases and seven output-alias checks. The 2,000-tick traces agreed across
builds and ten further Release replays. Godot reported
`4.7.2.stable.official.ed1daf0bf`. The pinned templates and godot-cpp
`05057de73de4b99f114d36c40d84ca46926c0e25` passed the toolchain checks.
The initial sandbox build hit C1902 and the first sandboxed import reported
a safe-save failure. Both operations passed on scoped retries. See
`artifacts/worker-recovery-verify-approved-2026-11-18.log` and
`artifacts/worker-recovery-{import,export}-approved-2026-11-18.log`.

The mirrored native test mines the starting bank, applies controlled
casualties, and runs both players through canonical commands. Each step is
compared to a second simulation executing wire-decoded orders from the same
post-casualty state. The funded cases require three living workers per side
and a recruit delivering salvage. The bank below refers to earned salvage
before prepayment. The log files are `artifacts/worker-recovery-cases-{debug,release}-2026-11-18.log`.

| Survivors per side | Already paid | Starting bank | Additional worker purchases per side | Final tick |
| ---: | ---: | ---: | ---: | ---: |
| 0 | 0 | 50 | 3 | 2,940 |
| 1 | 1 | 150 | 1 | 3,371 |
| 1 | 0 | 40 | 2 | 1,720 |
| 0 | 0 | 40 | 0 | 1,002 |

Both builds produced identical hashes in all four cases. With one survivor
and 40 salvage, income paid for the first recruit. With no survivors and 40,
the fixture observed 200 further ticks with no income or orders to buy a
worker. The army-wipe regression now requires a new living combat unit.
The lone-miner regression requires each side to produce an additional
combat unit beyond the original paid Foundry queue.

The following commands exercise the normal packaged victory inputs and
audit the resulting recording. Use a new audit directory.

```powershell
./tools/capture.ps1 -Packaged -Victory -Movie -Ticks 10000 -Name ai-recruit
python -B tools/verify_match_capture.py artifacts/ai-recruit.json --require-ai-recruit --out artifacts/ai-recruit-audit
```

The retained run used the frozen executable at 1600×900, a 30 fps movie
clock and eight simulation ticks per rendered frame. Player 1 lost its
first worker at 3,887, paid 50 salvage at 3,920, and spawned worker 21 at
4,020. Its Gather order targeted the home deposit. On tick 4,095 the
deposit dropped by one and the worker gained its first salvage. On tick
4,233 the worker delivered ten at the anchor and the AI bank rose from
19 to 29. The raid killed that recruit at 4,278. Player 0 won at 4,512
with hash `34cab95c7f5d34b3` and restarted. The 44-command replay matched
every tick in one Debug and ten Release runs. The verifier rejected 13
altered reports. The independent reviewer also rejected nine targeted
mutations of the recruit evidence, including debiting the wrong player,
miscrediting the return, omitting a reservation, and shifting the mine or
spawn positions by one simulation unit. Those checks caught and corrected
two weaknesses in the initial verifier.

See `artifacts/worker-recovery-final-audit-2026-11-18/summary.json` and
`artifacts/worker-recovery-victory-2026-11-18.{json,vfr,mp4}`. The silent
578-frame movie shows the counterattack and return to base. The snapshot
and replay identify worker 21. The 22.1-second movie run peaked at
1,394,348,032 bytes sampled working set while retaining every snapshot and
encoding video. This measurement is specific to the capture harness.

The second packaged match used `./tools/capture.ps1 -Packaged -Match -MatchRealtime -Ticks 6000 -Name worker-recovery-defeat-2026-11-18`.
With the normal 20 Hz clock, the AI defeated the single-defender player
at tick 3,228, hash `af1391df1910ebb6`. Restart restored the opening state
and AI gathering resumed. All 3,228 ticks of the 21-command recording
matched one Debug and ten Release replays. Eleven altered reports failed.
See `artifacts/worker-recovery-defeat-audit-2026-11-18/summary.json`. The
169.7-second instrumented capture sampled a 963,096,576-byte peak working
set. The defeat PNG shows the result over an almost entirely fogged view.

Protocol 13 remains in use. The source-derived content ID changed from
`f6e4114c7278dc98` to `6e815ce77f1ce3af`. Each Release replayer rejected the
other version's victory VFR with `incompatible replay content`. The previous
package and replayer are retained. The five playable files in
`artifacts/package` match `artifacts/worker-recovery-package-2026-11-18`.
The latter contains Release DLL SHA256
`6d262700019a2838029ed2731ff26763245773d0c4503543257dad3f4e3b4c11`.

Two separate rendered clients using that export confirmed 32- and 64-tick
loopback rounds. The guest saw lobby EOF with tick 63 confirmed, then
confirmed tick 64 and saved its recording. Eight native archive replays
matched. See `artifacts/worker-recovery-peer-2026-11-18/summary.json`.

Primary and independent inspection found the result text readable, with
the bright in-match objective still visible. The counterattack camera
showed fog and a wide strip outside the map while the command card reported
five selected Striders. The retained SC2 result reference gives the
outcome and subsequent actions distinct visual treatments. Human
responsiveness, physical networking, balance and reference frame-time
budgets remain open.

## 2026-11-17 evening — lobby loss, command cards and match outcomes

Pinned Godot 4.7.2, templates and godot-cpp passed verification. Both MSVC
configurations passed 12/12 CTest cases, 15 malformed recording checks and
seven output-alias checks. The 2,000-tick traces matched across builds and
ten repeated Release replays. The TCP contract passed 77 checks. Logs are
`artifacts/outcome-verify-approved-2026-11-17.log` and
`artifacts/outcome-lobby-contract-2026-11-17.log`. The first sandbox build
hit MSVC C1902 and the first editor import reported a safe-save error.
The same pinned tools passed outside the sandbox.

The following command starts two separate rendered clients. Use a fresh output
directory. The host offers short limits through the lobby and the guest accepts
with Enter. Each player selects three workers and clicks the Stop button.

```powershell
python -B tools/run_terminal_loss.py artifacts/my-terminal-loss --resolution 1920x1080 --package artifacts/package/Voidfront.exe
```

The first round archives at 32 ticks. The second changes seed 7 to 8 and delay
2 to 3. The fixture holds the host's next poll after tick 64, closes its real
TCP socket and resumes polling after the guest observes EOF. At that instant
the guest is still finishing at 64, with 63 confirmed ticks and no archive.
Both processes subsequently confirm 64 and archive matching recordings. Eight
native runs per pair replay all four archives and match both live traces.
These two short rounds each end without a winner. They isolate an outstanding
final checksum while the host process and UDP endpoint remain available.

The first export passed this check at 1280×720 and 1920×1080 in
`artifacts/outcome-terminal-2026-11-17` and `artifacts/outcome-terminal-1080p-2026-11-17`.
An independent review caught a generic connection failure displayed after a
successful save. The final export passed the revised on-screen save and setup
checks at 1920×1080 in `artifacts/outcome-final-terminal-2026-11-17`,
PIDs 38908/46680, ports 56490/56491, final hash `131117b24e23f73a`.
Its package and replay fingerprints, paired reports, four screenshots, and
individual replay traces are indexed in that directory's `summary.json`.

The final package also won the offline economic-AI fixture at tick 4,656,
hash `20cd1c4ff342bba2`, then restarted and resumed AI gathering. The audit
matched all ticks in one Debug and ten Release replays and rejected 13 altered
reports. See `artifacts/outcome-offline-audit-2026-11-17/summary.json`.
The silent `artifacts/outcome-offline-movie-2026-11-17.mp4` contains 596
frames at 1600×900, 30 fps. The fixture advances eight simulation ticks per
rendered frame. The inspected end sequence shows the anchor under fire,
the victory panel and the restored starting base. Encoding and concurrent
process timings cannot establish frame stability or input latency.

The contested pair used the first export, before the detached-lobby wording
change. Its direct-launch route exercises the Foundry card for Strider training,
cancel/refund, plating and Lancer training on both players. The fixture checks
each button is visible and enabled, clicks its center through Godot input,
then checks canonical execution, exact resource changes and Foundry feedback.
It also checks the visible mixed-army heading. The old fixture expected a
roster string retired by the command-card change.

```powershell
./tools/run_net_match.ps1 -Out artifacts/my-contested -PackagePath artifacts/outcome-package-2026-11-17/Voidfront.exe -Contested -SuccessReturn
python -B tools/verify_net_match.py artifacts/my-contested --out artifacts/my-contested-audit
```

PIDs 8104/28772 confirmed player 0 at tick 7,152, hash `9742de7328f6f34b`.
Both clients then used R, F1 and a right click to move three workers offline.
The two retained recordings contain 44 commands and match byte for byte.
Raw evidence is in `artifacts/outcome-contested-2026-11-17`. The host measured
365.88 seconds and peak working sets of 251,793,408 and 231,755,776 bytes.
Other verification workloads overlapped. These process measurements carry
no representative battle or reference-hardware performance verdict.

The independent replay audit passed 22 complete Debug/Release match replays,
152 native prefixes, 82 phase snapshots, ten offline-return replay runs and
35 deliberate corruption rejections. The preceding native tick (7,151) has
no winner. The shared recording SHA256 is
`8c4be1ef019b51bb76738f3358106bf38c8906e7f6e49067953e67babfdb28b0`.
See `artifacts/outcome-contested-audit-2026-11-17/summary.json`.

Independent review compared the old and new offer/outcome PNGs, both
short-pair reports, recording bytes, native traces, and eight altered
terminal event sequences. Previously visible health bars now stop at the
victory panel. The guest can read and accept the new settings on the same
panel. The review still found health bars crossing the resource strip and
anchor label in ordinary play, and overlapping numbered group waypoints.

In the published SC2 victory capture, the battlefield dims behind a distinct
faction emblem and separately framed actions. Voidfront's static panel
makes the result readable, but restart receives the same emphasis as victory.
The terminal actions use keys and the active objective remains bright.
The comparison covers still-image presentation. Human play, input latency,
animation quality, competitive balance, impairment/soak, production art
and shipping gates remain open.
[StarCraft II victory reference](https://interfaceingame.com/screenshots/starcraft-ii-legacy-of-the-void-victory-2/)

## 2026-11-15 - loopback setup and rematch

`tools/verify.ps1` passed pinned Godot 4.7.2, the recorded godot-cpp SHA,
MSVC Debug/Release 12/12 CTest each, 15 malformed replay and seven output
alias checks per build, 2,000 cross-build tick hashes and ten repeat traces.
Log: `artifacts/rematch-verify-final-2026-11-15.log`. Retained initial
environment failures: sandbox compiler C1902, first approved link LNK1104
while a source parser check overlapped, and sandboxed editor safe-save error.
Approved builds and import/export passed without changing the tool pins.

The pinned headless `res://network_lobby_test.gd` passed 77 checks over
loopback TCP, including delayed consent, fragmented frames, invalid and
duplicate messages, a fresh round, setup cancellation and disconnect.
This contract does not reproduce TCP closing during native UDP final
confirmation; that transition was independently reviewed in source.

The frozen `artifacts/rematch-final-package-2026-11-15/Voidfront.exe`
passed the accelerated offline player-victory and keyboard restart fixture
against the economic AI: tick 4,656, winner 0, hash `e8cf6921fb460733`.
`tools/verify_match_capture.py` matched all ticks in 1 Debug and 10
Release replays and rejected 13 corruptions. See
`artifacts/rematch-offline-victory-2026-11-15-audit/summary.json`.

To rerun the two rendered clients and independent replay audit:

```powershell
python -B tools/run_rematch.py artifacts/my-rematch --package artifacts/package/Voidfront.exe
python -B tools/verify_rematch.py artifacts/my-rematch --out artifacts/my-rematch-audit
```

Use fresh output directories. The first paired attempt never reached TCP
consent; the retry launches the rendered windows hidden, with both peers
reaching native readiness. The failed attempt remains in
`artifacts/rematch-pair-2026-11-15` and is not match evidence.

Final rendered clients PIDs 25364/12760 reused UDP ports 59535/59536 and
TCP port 59535. The guest launched with seed 99 and delay 11; the observed
offer and both native reports agreed on seed 7/delay 2, then seed 8/delay 3.
Both maps were Glass Reach with a 12,000 tick cap and different identities.
Each client captured and archived a recording before rematching. Both
peers confirmed the first outcome in each match:

| Round | Winner | Confirmed tick | State hash |
| --- | --- | ---: | --- |
| 1 | Player 0 | 7,145 | `14de9413d247dd2a` |
| 2 | Player 0 | 7,088 | `c8e5299259527d3a` |

Raw reports, recordings, offer/terminal PNGs and process logs:
`artifacts/rematch-final-pair-2026-11-15`. The 725-second wall duration is a
host diagnostic for the pair. Both games were scripted with a holding
defender; this does not demonstrate human play, competitive balance,
network impairment or reference performance.

`artifacts/rematch-final-audit-2026-11-15/summary.json` passed 44 complete
Debug/Release replays, 262 native prefixes, 80 canonical commands, 140
phase snapshots and 48 deliberate corruption rejections across the two
games. Native prefixes show no winner one tick before each confirmed
endpoint. The audit compared all four archives to the captured replays
after both games, and checked each process captured the first outcome
before it started the rematch. An independent reviewer also ran the two
first-outcome checks directly and inspected actual offer/terminal PNGs.
See `.voidfront-agent/review-rematch-2026-11-15.md`.

## 2026-11-08 - fresh-session endpoint isolation

`tools/verify.ps1` passes pinned Godot4.7.2/MSVC Debug and Release12/12
CTest each,15 malformed recordings and7 output aliases/config,2000 cross-build
hashes and ten repeats. Log: `artifacts/session-verify-approved-2026-11-08.log`.
The initial sandbox compiler tree stalled; it was identified and stopped before
the approved unchanged retry. This is an environment failure, not product proof.

`python tools/verify_session_reuse.py --out artifacts/session-reuse-final-2026-11-08`
passes two actual mixed-build peer pairs,100 ticks each, reusing ports56569/56571.
First PIDs39788/26096; fresh PIDs35384/23568. The fresh pair changes externally
agreed identity64040903->64040904 and seed42->99;3507 authentic old packets per
peer cover all7 kinds through the configured remote endpoints. Both confirm100
ticks and hash4549765800361604596. Four opposite-build replays match. Fingerprints,
raw wire packets, reports and traces are retained. Fail-before evidence:
`artifacts/session-reuse-before-fingerprinted-2026-11-08`: first pair succeeds,
both fresh peers reject at0 with incompatible session. Initial sandbox-only
handshake failure is retained separately and is not a reproduction of that defect.

Native contract tests also require stale-only handshake timeout, no readiness or
simulation effects from reordered old traffic, fresh canonical replay, and strict
current-identity rejection. Godot `res://bridge_network_test.gd` completes two
sessions on the same bridges/ports with new identity/seed/map/delay, fresh command
sequences and timing, preserved first evidence and offline reset. Log
`artifacts/session-bridge-2026-11-08.log`: ok:true. Same-process contract only.

`python tools/verify_network.py --ticks 100 --jobs 3 --out
artifacts/session-network-final-2026-11-08` passes22 cases, opposite-build replays,
ten repeats per delay and malformed replays. Includes0/80/160ms,20ms jitter,1%
loss, withheld input/checksum/readiness, ACK/terminal loss, incompatibility,
disconnect and desync. Runs overlap: timing is diagnostic, not acceptance. This
short regression does not replace earlier1000tick evidence or30minute soak.

Independent review: `.voidfront-agent/review-session-2026-11-08.md`.
Pinned import/export logs: `artifacts/session-{import,export}-2026-11-08.log`;
frozen package `artifacts/session-package-2026-11-08/Voidfront.exe`, copied to
`artifacts/package` after preserving the prior package. Packaged offline400tick
input/selection/stop/combat/restart smoke passes, hash`af2f6380026525c2`, winner1.
`artifacts/session-offline-2026-11-08.json` and its battle PNG were inspected.
Requested animation clips do not prove transitions or deformation. Framep99
7.358ms/bridgep99.052ms are12unit concurrent-run diagnostics, not budget acceptance.

Final paired audit passes22 full Debug/Release replays,121 native prefixes,
44 commands,82 phases,35 deliberate corruptions and10 separate offline full/prefix
runs. First outcome7207/hash`311581103f35b35a`; preceding native tick has no winner.
Reports: `artifacts/session-net-audit-2026-11-08/summary.json` and
`.voidfront-agent/session-results-2026-11-08.json`. Both shared recordings are
byte-identical; both offline recordings preserve the expected canonical movement.
Independent image review additionally found player1 defeat/return text clipped
at the right edge; retain this concrete fix in next run's player-flow work.
Host367.714s,225394688/222416896B are concurrent process diagnostics only.

No simulation/content/protocol change. Coordinated setup/rematch negotiation,
player flow and a second packaged shared game remain open. No human, balance,
art/animation/audio, reference-performance or shipping acceptance is implied.

## 2026-11-01 - strict contested queues and successful-pair offline return

MSVC Debug/Release12/12 CTest each,15 malformed recordings+7 alias cases/config,
2000 cross-build tick hashes and ten repeats pass via `tools/verify.ps1`.
Log `artifacts/contested-verify-approved-2026-11-01.log`; initial sandbox compiler
stall retained in `contested-verify-2026-11-01.log`, verified owned tree stopped
before approved identical retry. No authoritative source/content/protocol change.

Pinned Godot4.7.2 imports and Windows export pass; final logs
`contested-final2-import-2026-11-01.log` / `contested-final-export-2026-11-01.log`.
Frozen package `artifacts/contested-final-package-2026-11-01/Voidfront.exe`.
Executed `tools/run_net_match.ps1 -Out artifacts/contested-final-match-2026-11-01
-PackagePath artifacts/contested-final-package-2026-11-01/Voidfront.exe -Contested
-SuccessReturn`, then `python tools/verify_net_match.py
artifacts/contested-final-match-2026-11-01 --out artifacts/contested-final-audit-2026-11-01`.
Two rendered PIDs21612/37192 / UDP64091/64092 confirm first winner0 at7277<12000,
hash `8dc6aebe3034b10b`; both shared recordings SHA256
`d020234f1048bde0d0e9401e20c5f562fbc73cb1e0f95a26189b192bddb8cf8d`.

Audit passes22 full Debug/Release replays (ten repeats per player),119 Debug
native prefixes including7276 no winner/7277 winner,44 canonical inputs,82 phases,
32 fixture PNGs and35 deliberate corrupted-evidence rejections. Native comparisons
bind all phase/input/capture snapshots. New corruptions cover offline ownership,
network detachment, movement, replay truncation/setup and shot cooldown/damage,
worker-target substitution, lost queue and missing resume. Existing cap/terminal,
trace, command, resource, queue, target and replay rejection cases remain.

Perpeer consecutive native states prove P0 Lancer10 -> P1 Lancer9 at6583/6584,
HP38->32; P1 Lancer9 -> P0 Strider13 at6551/6552, HP150->144. Cooldown0->10,
stationary positions and exact pending queue retained. Both combat armies take
damage; defender dies6651; the same P0 firing survivor resumes original tail6694
without later own commands. This proves the existing queue/combat rules through
actual packaged input, not a new combat system or a balance result.

Before R, original player/winner/tick/trace/replay/terminal PNG are frozen. Each
client then returns to offline player0/AI, selects three workers, submits Move
at5 and moves at6. Separate VFR3 recordings are both SHA256
`9ab8bce7090d715a677b907d6deca26018d4e3e4cc901928bf416da580b0c63e`.
Four Debug/Release offline full replays and six Debug prefixes at1/5/6 compare
all snapshot state and full hashes. The two terminal and two offline PNGs remain
separate from32 fixture captures. Final offline full hash `ecbea8c0d03b2a1c`.

First candidate is retained at `artifacts/contested-net-match-2026-11-01`:
script completed7277/offline6 but first P0 shot targeted a worker. Strengthened
auditor rejects it at the precise combat-kind assertion; rejection log
`artifacts/contested-first-audit-rejection-2026-11-01.log`. Both observation and
auditor tightened, package re-exported, real pair rerun. Independent short offline
audit for that initial candidate also passes; it does not accept its combat proof.
Current auditor structurally accepts retained Oct25 passive route; not rerun live.

Independent review `.voidfront-agent/review-contested-2026-11-01.md` inspected
source, full traces and actual final PNGs. Unequal scripted6vs2 only. No new movie,
human/motion/audio/SC2, impairment/soak/physical network, reference performance,
balance or production-quality acceptance. Host wall371.224s and resident peaks
232873984/230592512B are diagnostics. No SPEC budget was changed; every existing
failed or unverified shipping gate remains. Package fingerprints and all results
are bound in `artifacts/contested-final-audit-2026-11-01/summary.json` and
`.voidfront-agent/contested-results-2026-11-01.json`.

## 2026-10-25 - recovery regression, tier-two audit and fresh package

`tools/verify.ps1` passed pinned MSVC Debug/Release12/12 each,15 malformed
replays+7 aliases/config,2000 cross-build tick hashes and ten repeats. Final log
`artifacts/recovery-verify-approved-2026-10-25.log`; separate
`recovery-{Debug,Release}-CTest-2026-10-25.log`. Initial sandbox compiler stall
retained, verified owned helpers stopped before approved unchanged retry.

Fail-before: tests-only Debug `voidfront_match_tests` rejected exactly
`sole flux workers never resumed salvage income`; logs
`recovery-before-{build,tests}-2026-10-25.log`. Fixed AI passes controlled mirrored
one-worker/partial-flux casualty recovery, new salvage, replacement production
beyond paid reservations, per-tick rotation and canonical replay parity. Natural
duel separately proves replacement after prior army wipe; no forced winner.
Source-current16000/16020 metrics prove22->32salvage; initial pre-existing-binary
probes alone did not establish correspondence with baseline source. Old replay
content rejection log `recovery-old-content-rejection-2026-10-25.log`.

Pinned import/export logs `recovery-{import,export}-2026-10-25.log`; package frozen
`artifacts/recovery-package-2026-10-25` and copied to `artifacts/package`.
Executed `capture.ps1 -Packaged -Exploration -Ticks 10000 -Name recovery-exploration-2026-10-25`
and `verify_exploration_capture.py ... --out artifacts/recovery-exploration-audit-2026-10-25`:
2864ticks/37checks/11replays/5corruptions. Executed `capture.ps1 -Packaged -Victory
-Ticks 12000 -Name recovery-victory-2026-10-25` and `verify_match_capture.py ...
--out artifacts/recovery-victory-audit-2026-10-25`:4512ticks/38934rows/7roleevents,
11replays/13report corruptions, winner0/hash`fa4c07b256e51eaf`; restart passes.
Both captures accelerated8ticks/frame; no frame/response acceptance.

New validator handles orders9..12, typed Lancer queue/resource costs, separate
resource conservation, plating and Lancer structure shots. Four positive helper
boundaries and five deliberate helper corruptions are separate synthetic checks;
offline victory contains noResearch/Lancer commands. Root and independent critic
actually inspected PNGs: fog,scout,victory,defeat,reset visible; counterattack PNG
misses army. Review `.voidfront-agent/review-recovery-2026-10-25.md`. No human,
new motion/audio/SC2/reference performance, balance or shipping claim.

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
## 2026-10-19 - rotational AI/service policies and structure lane

`tools/verify.ps1` (log `artifacts/lane-verify-2026-10-19.log`): Debug/Release 12/12
CTest, malformed/alias/cross-build/ten-repeat checks pass. New `mirrored_economy`
(match_tests) proves both AI economies are exact 180-degree images (units, orders,
cargo, goals, structures, balances) every tick until armies come within 12 cells;
`economy_tests` covers the two-cell structure lane. Packaged, rebuilt twice:
`capture.ps1 -Packaged -Victory` + `verify_match_capture.py` (4528 ticks, winner 0,
11 corruptions rejected); `-Exploration` + `verify_exploration_capture.py`
(`artifacts/lane3-exploration-*`: 2864 ticks, 37 checks, 5 corruptions rejected);
`run_net_match.ps1` + `verify_net_match.py` (`artifacts/lane-net-match-*`: both
peers confirm winner 0 at tick 7145). Failed attempts retained: net match before
the lane fix (builder deadlocked, `policy-net-match-2026-10-19`), exploration before
retiming (`policy-exploration-2026-10-19`, `lane-exploration`, `lane2-exploration`).
Screenshots from the new runs were not inspected. Human play, balance, performance
and shipping gates unchanged.

## 2026-10-18 - symmetric-map package and first-outcome audit

`tools/verify.ps1` then `tools/package.ps1`: pinned Debug/Release12/12 each,
malformed/output-alias/cross-build/repeat checks pass. Logs,package hashes and
limits in latest PROGRESS and `.voidfront-agent/symmetry-results-2026-10-18.json`.
Godot `bridge_network_test.gd` passes. `bridge_scale_test.gd` initially fails only
stale protocol4; repaired source run passes3591checks. Test-only repair postdates
export; packaged gameplay files are unchanged. Failed and repaired logs retained.

Executed current-layout captures/audits:

- `tools/capture.ps1 -Packaged -Exploration -Ticks 10000 -Name weekly-exploration-2026-10-18`
- `python tools/verify_exploration_capture.py artifacts/weekly-exploration-2026-10-18.json --out artifacts/weekly-exploration-audit-2026-10-18`
- `tools/capture.ps1 -Packaged -Victory -Ticks 12000 -Name weekly-victory-2026-10-18`
- `python tools/verify_match_capture.py artifacts/weekly-victory-2026-10-18.json --out artifacts/weekly-victory-audit-2026-10-18`
- `tools/run_net_match.ps1 -Out artifacts/net-match-symmetry-2026-10-18 -PackagePath artifacts/symmetry-package-2026-10-18/Voidfront.exe`
- `python tools/verify_net_match.py artifacts/net-match-symmetry-2026-10-18 --out artifacts/critic-symmetry-net-audit-2026-10-18`

Exploration3032ticks/36checks/11replays/5corruptions. Offline victory4432ticks,
winner0/hash6fb7a43ab1ef02f3,38736unitrows/11replays/11corruptions; restart passes.
Both accelerated8ticks/frame. Paired20Hz clients complete first winner7088,
hashc68e8d4f139b2618,cap12000;22fullreplays/105prefixes/70phases/28captures/
24corruptions pass. Native7087 has no winner; coherent terminal padding rejects
at the exact intended assertion. Both canonical streams byte-identical.

Actual primary/critic PNG inspection confirms fog/retreat,defeat,victory/restart,
formations,anchor damage and completed terminal UI. P0 combat/counterattack PNGs
miss the army. Held defender and all attacker combat units remain fullHP; no
contested1v1 claim. Source ownership and independent checks in dated reviews.
No new movie/audio/human/SC2/LAN/Internet/impairment/soak/performance/shipping proof.
Offline captures overlap paired run; process time/memory are diagnostics only.
All existing crowd/budget/quality failures remain. PROGRESS corrects the earlier
unisolated ID-bias diagnosis and states exact next tests/gameplay work.


## 2026-10-11 - paired economy route and accurate unit feedback

Pinned `tools/verify.ps1`: MSVC Debug/Release12/12 CTest each,15 malformed replays
and7 output aliases/config,2000 cross-build hashes and ten repeated traces pass.
Log `artifacts/weekly-build-approved-2026-10-11.log`; initial sandbox helper stalls
are retained in `weekly-build-2026-10-11.log` and `weekly-build-attempt2-2026-10-11.log`.
Full snapshot diagnostics add target/moving/cooldown/work/cargo/queue/vision/results
to headless metrics without changing simulation rules/content. Final diagnostic
Debug target rebuilt (`weekly-diagnostic-debug-2026-10-11.log`), final Release
package built/tested12/12 (`weekly-package-2026-10-11.log`).

Final source import/export with common.ps1 `Assert-Godot`/`Invoke-ProjectGodot`
to `artifacts/net-match-package-2026-10-11/Voidfront.exe`: logs
`weekly-final-{import,export}-2026-10-11.log`. EXE SHA256
`d34d36f3be1a6c49c56525ae86469b92e4f417ddf0b43cf00dd80c385c4b0562`,
PCK `ca457e6e5f0813851256dd734ad91ec68ae7930075367669846909b8b5326391`,
DLL `4bbf602b1faccfc36a39339b9ad5f4224ecad4ae74228f19004df0c17ede7400`.
The identical verified EXE/PCK/DLL are copied to `artifacts/package` after audit.

`tools/run_net_match.ps1 -Out artifacts/net-match-final-2026-10-11 -PackagePath
artifacts/net-match-package-2026-10-11/Voidfront.exe -Ticks 12000`: two real rendered
processes51428/16808, ports57754/57755, seed7,delay2, session179648752. Both complete
and confirm12000 ticks, winner0/hash`e359f92446957c54`;75/63checks,22/18inputs,
39/31full phases and14PNG each. Exact stopped-worker debits/refund, flux visibility,
research/Lancer, mixed-unit four-leg formation queues, damage6772/outcome6988.
The defender army remains undamaged in Hold; this is scripted anchor reachability,
not contested competitive1v1. Hostwall608.1437505s and peak resident
272330752/267759616B are nonisolated process observations, not performance gates.

Audit: `python tools/verify_net_match.py artifacts/net-match-final-2026-10-11 --out
artifacts/net-match-final-audit-2026-10-11`. Full paired traces/canonical inputs,
Debug+ten Release replays/player, command/phase/capture prefix snapshots, economic
rules, exact queued goals and deliberate corruptions are checked; see its summary
and independent `.voidfront-agent/review-net-match-2026-10-11.md` for executed counts.
Final audit PASS: byte-identical VFR3 inputs and12000 state hashes,22 complete
replays,106 unique Debug prefixes,70 phases+28 capture snapshots,19 deliberate
corruptions rejected. Final hash `e359f92446957c54`. Prefix comparison includes
all exported unit/economy/vision fields and exact command tick/result binding.
The verifier was authored by the deterministic critic; playability critic also
reviewed its source. Source fields/phase prefixes are compared rather than treating
fixture booleans or screenshot names as independent semantic proof.

Retained failure: `net-match-first-2026-10-11`/`net-match-first-package-preserved-2026-10-11`.
Attacker475-salvage wait2000 failed; defender later fails combat after that abort.
Both10000-tick recordings replay Debug/Release and traces agree; `failed-route-audit.json`
and critic `failed-audit.json` retain rejection. Only fixture wait/cap changed;
no costs, roster, fixed clock, route goals or SPEC budgets were weakened.

Offline regression: `tools/capture.ps1 -Packaged -Queue -Ticks 1000 -Name
weekly-queue-regression-2026-10-11`; `python tools/verify_queue_capture.py
artifacts/weekly-queue-regression-2026-10-11.json --out artifacts/weekly-queue-audit-2026-10-11`.
168ticks/17inputs/1014rows,15presentation phases,16 corruptions and Debug+ten
Release replays pass. This capture used the first package; final export changes
only the network fixture deadline/exact arrival predicate/defaultcap/report note.

Actual screenshots reviewed by root and independent playability critic; report
`.voidfront-agent/review-playability-2026-10-11.md`. Six-unit ordinal clutter and
HUD occlusion remain; Lancer/health/role labels are improved. Acquisition PNGp0
is empty dark ground; anchor-damage/outcome images supply distinct visible evidence.
Winner confirmed6988 still waits for cap12000(250.6s) before local offline return;
outcome-driven shared completion/rematch is next. Queues drained before fighting,
so packaged pending-leg firing suspension is still open (Oct5 sim test is separate).
No human play, movie/motion/audio/newSC2 comparison, LAN/Internet/soak, impaired
economy rerun, frame/latency/representative hardware, balance or shipping acceptance.

## 2026-10-04 - authoritative queued-destination feedback and terminal network HUD

The packaged client now displays selected live-owned units' accepted queued destinations: active 0, pending 1-4, cyan Move / amber AttackMove and a full-capacity label. Snapshot copies include goals/queued legs; connectors join destinations rather than navigation paths. Stop/Hold/replacement/deselection/restart remove the overlays as appropriate. Canonical rules, protocol12 and content are unchanged.

Final frozen package: `artifacts/package/Voidfront.exe`. Identity is recorded in `.voidfront-agent/queue-results-2026-10-04.json` (PCK `bcabd8c6c601c7e2d55fcc7dd9931523c66a26706d4953003ff25f8ffd300d59`; bridge DLL `42172b8fa9d090d23b650f70fe789fd381a8b996ba96524dc360bed634abc023`). Prior package/preimages: `artifacts/queue-prior-package-2026-10-04` and `queue-baseline-2026-10-04`.

Commands: `tools/verify.ps1` for pinned MSVC integrated Debug/Release builds, 12/12 CTest each, 15 malformed replay cases and 7 output aliases/config, 2,000 identical cross-build hashes and ten repeated traces. Initial approved pass: `artifacts/queue-build-elevated-2026-10-04.log`; final rerun after headless diagnostic parity repair: `artifacts/queue-final-verification-2026-10-04.log`. `tools/package.ps1` and pinned import/export passed; final export log `queue-final-export-approved-2026-10-04.log`. Sandbox-only failures are retained: MSVC C1902, local UDP session handshake timeout, Godot safe-save permissions. Scoped approved runs passed without changing gates.

`tools/capture.ps1 -Packaged -Queue -Ticks 1000 -Name queue-final-2026-10-04`: 169 normal20Hz ticks,17 ordinary software InputEvents, five exact FIFO destinations plus plain retarget, four promotions, ignored fifth pending leg, Stop/Hold/replacement clearing, reselection and restart. `python tools/verify_queue_capture.py artifacts/queue-final-2026-10-04.json --out artifacts/queue-final-replay-diagnostic-2026-10-04` independently binds all canonical commands, audits170 snapshots/1020 unit rows/static and relative sweeps,15 presentation phases, five stationary positions after Stop/Hold,16 rejected report/replay corruptions and Debug+ten Release tick hashes. Earlier source/final audit directories retain their historical binary fingerprints.

`tools/capture.ps1 -Packaged -NetworkReturn -Name network-return-final-2026-10-04`:16 checks, one actual missing-peer handshake timeout, early R rejection at tick0, R detaches native session and switches player1 to offline player0, ticking resumes and one accepted group Move displaces workers by tick7. Baseline reset already returned offline; this run verifies it. Fixed economy HUD overwrite of terminal status/help/outcome and stale active-session notice; expanded panel encloses error/briefing. Actual filled/drained/stopped and timeout/offline PNGs inspected by root and critic. No new movie or SC2 comparison.

`python tools/verify_client_network.py --case clean --out artifacts/queue-client-network-2026-10-04`: two distinct rendered package processes,240 ticks,3 inputs/peer, equal traces, cross-build replays and ten repeats. Clean0ms combat skirmish only; no economic queue11/12 exercise. Six sparse software timings are retained without response-budget acceptance; other captures overlapped, so no isolated performance claim. The suite's CLI fingerprints precede the diagnostic-only JSON repair; package fingerprints remain unchanged.

`tools/capture.ps1 -Packaged -Production -Ticks 2400 -Name queue-production-regression-2026-10-04`:27 checks/1794 ticks; `python tools/verify_production_capture.py artifacts/queue-production-regression-2026-10-04.json --out artifacts/queue-production-replay-final-2026-10-04`. The first audit retained a structures-field mismatch: headless JSON omitted `queue_lancers`, introduced earlier for Lancers, although tick hashes matched. Added that authoritative diagnostic field; no validation field was ignored or rule changed. Final audit retains full structure equality and Debug+ten Release replays.

Independent bounded review: `.voidfront-agent/review-queues-2026-10-04.md`. QueueAttackMove here uses a worker; firing/acquisition suspension, multi-unit formations/clutter, economy-network research/Lancer/queue/combat/victory, successful-pair rematch and human latency remain unverified. Dense crowd/performance failures, full factions/maps/content, production art/animation/audio/VFX, balance, human play and all final SPEC/shipping gates remain open. No COMPLETE.md.

## 2026-10-04 - networked economy match (loopback lockstep)

Change: `Session`/`Lockstep` accept the Economy map (`SessionOptions::map`, folded into the high 16 bits of the handshake count
field so the 44-byte header and relay offsets are unchanged; lockstep protocol 3). Economy receive-time validation only bounds
IDs; ownership/existence is checked by `Sim::submit` on the execution copy (a frame referencing a foreign structure makes
`advance()` return Invalid without changing state - unit test `economy_map_commands`). Peer CLI gains `--map 2` and writes VFR3.
Bridge: `network_start(..., economy, seed)`, structure-ID orders 7..10, orders 0..12 on the economy map, VFR3 report replay.
Also fixed: bridge `issue()` rejected orders 11/12 (Shift-queued Move/AttackMove) offline because of an `order > 10` bound.
Client: `--network-economy`, `--network-economy-smoke`, `--seed=`; HUD keeps session state text above the economy briefing.

Commands: `tools/verify.ps1 -Network` (Debug+Release 12/12 CTest incl. new economy lockstep case, 2,000 cross-build hashes, ten repeats,
22-case combat network suite; log `artifacts/verify-net-econ-2026-10-04.log`);
`python tools/verify_network.py --suite economy --ticks 2000 --jobs 1 --out artifacts/economy-network-2026-10-04` (separate
Debug/Release processes through the relay: clean, 80 ms/20 ms jitter/1% loss, 160 ms; 255/273 and 397/406 packets dropped;
all peer traces equal the clean trace, ten replays agree); direct CLI run `artifacts/econ-net-2026-10-04` (3,000 ticks mixed
Debug/Release, replay equal); packaged: `tools/package.ps1`, `bash tools/run_net_economy.sh artifacts/netecon-final-2026-10-04 601 3000 7`,
`python tools/verify_net_economy.py artifacts/netecon-final-2026-10-04` (two rendered clients drive gather -> build Foundry ->
train Strider through InputEvents; hashes equal for 3,000 ticks; both recordings replay in Debug and Release to the same trace).
Offline regressions on the rebuilt package: `-Economy -Ticks 1600` (1,045 ticks) and `-Production -Ticks 2400` (1,792 ticks) pass.
Limits: scripted software input, loopback only, no complete networked match to victory, no human playtest, no latency
measurement for the economy path, Shift-queue not exercised by a packaged fixture, no performance/balance acceptance.

## 2026-10-01 - contested flux and research verification

Commands (all from the repository root; Windows PowerShell 5.1 needs `-ExecutionPolicy Bypass -File`):
`tools/verify.ps1` (Debug + Release 12/12 CTest, malformed replays, 2,000 cross-build hashes, ten repeats; log
`artifacts/flux-verify-2026-10-01.log`), `python tools/verify_network.py` (passes; `artifacts/flux-network-2026-10-01.log`),
`tools/package.ps1`, `tools/capture.ps1 -Packaged -Flux -Ticks 3600 -Name flux-package-2026-10-01` then
`python tools/verify_flux_capture.py artifacts/flux-package-2026-10-01.json --out artifacts/flux-replay-2026-10-01`
(2,602 ticks, 70 flux mined, 4 corruptions rejected, Debug + ten Release replays match client hashes).
Regressions: `-Production -Ticks 2400 -Name production-regression-2026-10-01` (1,796 ticks) and
`-Victory -Ticks 12000 -Name victory-regression-2026-10-01` (4,488 ticks, winner 0) pass their audits.
Headless AI duel (seed 5, 6,000 ticks) hashes identical in Debug and Release. Audit tools now expect four deposits and
count flux banks and the 50-flux research cost in conservation. Limits: scripted software input, offline economy only, no
human playtest, no independent critic, no performance or balance acceptance.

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

## 2026-09-29 worker/army selection and player victory

`tools/verify.ps1` passed pinned Godot 4.7.2/templates/godot-cpp, MSVC integrated
Debug/Release builds, 10/10 CTest each, 15 malformed replays + 7 aliases each,
2,000 cross-build hashes and ten repeats. `victory-build-2026-09-29.log` retains
results. No sim/network/bridge/rule change; protocol 8 / content unchanged.
Final `tools/package.ps1` passed import/export/Release regression; log at
`artifacts/victory-final-package-build-2026-09-29.log`. PCK SHA256
`ba97185f30d99b40fdfd94bcfda97870a9e19b785f9a039804c45520df21fcb3`; DLL
`f5dbc1c19ea85dd4d6231fc47fa2c2c9618bdc3a5f0ca536a8f077457f311ca8`. Previous package copied to
`artifacts/victory-prior-package-2026-09-29`; source snapshots remain preserved.

`tools/capture.ps1 -Packaged -Victory -Ticks 12000 -Name victory-package-2026-09-29`
passes 29 checks / 6,408 ticks, hash`cfad785ac934e8e0`. This first package
had the old help-panel height; final HUD repair is exercised by
`-Packaged -Victory -MatchRealtime -Ticks 12000 -Name victory-realtime-2026-09-29`:
29 checks / 6,556 ticks, hash`c0ba2300ef0084ab`, winner 0.
The real-time route uses the normal 20 Hz accumulator; script decisions remain
snapshot-driven software input, with no injected resources/units/damage.
It starts with workers, gathers/builds/trains/defends/counterattacks, destroys
the opposing anchor, shows victory, hides that anchor, restarts and observes AI
resume. Two earlier source probes also won; final source 29 checks / 6,408 ticks and
its audit remain under `victory-source-final*`. No route failures were suppressed.

`python tools/verify_match_capture.py <report> --out <unique-directory>` audits
both-player command ownership and player-input bindings, resource/population,
static/relative swept clearance, conservative structure-damage budgets, outcome,
terminal freeze and restart. Victory role events bind exact live-owned kinds,
empty starting army, pending-mode reset, F2 selection to actual army AttackMove,
and next-tick Gather/resource preservation for all working miners. Accelerated
51,847 unit rows / 145 damage observations; ordinary
51,674 unit rows / 148 damage observations;4,000 salvage
conserved. Both compare all hashes against Debug plus ten Release replays and
reject 11 corruptions (including wrong route/role selection/retained build mode).
Summaries: `artifacts/victory-package-replay-2026-09-29/summary.json` and
`artifacts/victory-realtime-replay-2026-09-29/summary.json`.

Preservation on first package: defeat 27 checks / 2,856 ticks plus 9 corruptions;
production 27 checks / 1,798 ticks, 10,930 rows, 3 purchases / 1 refund / 2 spawns / 7 corruptions;
economy 25 checks / 1,055 ticks, 6,336 rows, 100 construction increments / 7 corruptions.
Each includes Debug+ten Release hash replay equality. Reports use
`artifacts/victory-{defeat,production,economy}-regression-2026-09-29.json`;
audits use `victory-{defeat,production,economy}-replay-2026-09-29/summary.json`.
Combat 400 passes F2/selection/orders/restart with winner 1; frame p99 = 17.212 ms
FAIL 16.67 ms. Only HUD panel height changed between these and final package.
Final `verify_client_network.py --case clean --out artifacts/victory-client-network-2026-09-29`
passes distinct rendered peer processes, 240 ticks / 3 inputs each, trace agreement,
cross-build replays and ten repeats. This is combat-only loopback, no impairment
or physical-endpoint/full-match test; unchanged broader suites were not rerun.

Primary and independent critic inspect actual final-package production,
counterattack/victory/restart PNGs. Critic found and confirmed the help clipping
repair; report `.voidfront-agent/review-victory-2026-09-29.md` retains findings.
Ordinary host wall 335.908 s, peak RSS 1,079,848,960 B
are fixture observations with every snapshot retained; initial network
verification overlapped. These do not measure normal gameplay memory. No isolated
frame/input/performance acceptance, new movie/animation assessment, human play,
SC2 comparison, full-small-match, AAA or shipping claim. Existing dense-crowd,
response/frame and production-content failures remain. No COMPLETE.md.

## 2026-09-29 economic AI and anchor combat verification

`tools/verify.ps1` built pinned Godot4.7.2/MSVC Debug+Release, passed10/10
CTest each,15 malformed VFR cases+7 output aliases/config,2,000 cross-build
hashes+ten repeats (`artifacts/match-build-2026-09-29.log`). Final strengthened
`voidfront_match_tests` was rebuilt and rerun in Debug after the full suite;
Release already included those assertions. Rule tests cover unit-before-building
priority, footprint range, Hold/Move, separate hashed building target/reset,
simultaneous anchor draw, paid-queue loss/no refund, spawn-before-lethal-damage,
destroyed-footprint traversal and receipt-time-independent terminal commands.
These combat isolation tests mutate fixtures; uninjected AI tests separately
reach passive defeat at2304 and AI-duel outcome at6348. Full7,000tick AI-duel
recordings/traces match Debug/Release in `artifacts/match-headless-2026-09-29`.
Protocol8 and changed content reject the previous protocol7 production replay
before touching an existing output; rejection log retained in that directory.

Pinned import/export passed, package `artifacts/package/Voidfront.exe`; prior
package retained at `artifacts/match-prior-package-2026-09-29`. Launch normally
for active economic AI. Legacy economy/production fixtures explicitly disable
AI. `tools/capture.ps1 -Packaged -Match -Ticks 12000 -Name match-package-2026-09-29`
passes27 software InputEvent checks over2,856ticks, hash`0c492e6de53740e4`.
`-Match -MatchRealtime -Ticks 5000 -Name match-realtime-2026-09-29` passes27checks
over2,849ticks, hash`15ed20dd06504f87`, using the ordinary20Hz accumulator.
Schedules/hashes differ because software event dispatch occurs at different
ticks; each own stream is fully retained. Both routes gather/build/train a
player Strider, context AttackMove toward enemy anchor, observe economic AI,
lose the player Foundry/anchor, show defeat, then restart to initial hash and
observe AI resume. No injected funds/units or hidden authoritative changes.

`python tools/verify_match_capture.py <report> --out <unique-dir>` binds both
players' VFR3 commands to ownership and player input evidence; audits resources,
population, full-tick static/relative sweeps including structures destroyed at
tick end, conservative structure firing budgets, anchor outcome, terminal
freeze, restart and rendered structure-target/attack-clip request bindings.
It is not an independent complete combat-priority simulator. Accelerated/
ordinary audits check18,573/18,393unit rows,194/188building-damage observations,
4,000salvage and193/187rendered attack requests. Both compare every tick with
Debug+ten Release replays and reject8 report mutations. Evidence directories:
`artifacts/match-replay-2026-09-29` and `match-realtime-replay-2026-09-29`.
No paid queue is lost in these package routes; forfeiture remains rule-test
coverage. Package player victory and simultaneous draw remain unverified.

Preservation: `match-production-regression-2026-09-29.json` passes27checks/
1,799ticks; `match-production-replay-2026-09-29` audits10,938unit rows,3purchases,
1refund,2spawns,100construction/200production increments,4,000salvage,
Debug+10Release and7corruptions. `match-combat-regression-2026-09-29.json`
passes400tick selection/orders/combat/restart, winner1. `verify_network.py --out
artifacts/match-network-2026-09-29 --jobs 3` passes22actual separate-process
cases and cross-build/repeat replays. `verify_client_network.py --out
artifacts/match-client-network-2026-09-29` passes6rendered cases and repeats.
These network tests still exercise combat skirmishes, not economic multiplayer.

Concurrent timing is diagnostic only: rendered80ms executionp95=150.335/134.243ms,
first peer misses150ms; combat framep99=17.473ms misses16.67ms. Headless80ms
rates19.934/19.928Hz and160ms(delay2)~17.75Hz retain strict20Hz failure. No isolated
reference-hardware, latency, frame stability, large-battle or soak acceptance.
Ordinary match host wall148.994s and peak resident356,945,920B are process
observations, not budget acceptance. Historical dense500crossing remains failed.

Primary+critic inspected package1920x1080 production/attack/defeat/restart PNGs,
including ordinary-speed992HP anchor beam. Blocks/reused workers/overlapping
health text remain production-art failures. No human play, balance, continuous
animation-quality, new SC2 side-by-side comparison or shipping approval.
Independent review: `.voidfront-agent/review-match-2026-09-29.md`. Full RTS
flux/tech/fog/setup, queued orders/focus targeting, economic multiplayer,
complete-match/player-victory evidence and all SPEC gates remain required.

Movie evidence: `tools/capture.ps1 -Packaged -Match -Movie -Ticks 12000 -Name
match-movie-2026-09-29` passes27checks/2,856ticks with the same canonical input
stream as the accelerated package. Its separate full audit/replays pass in
`artifacts/match-movie-replay-2026-09-29`. Retained AVI and MP4 are371frames,
60fps,1600x900,6.183333seconds; eight ticks/frame compress roughly143seconds
of simulation into six seconds of video. Primary and critic inspect extracted
half-second samples at `artifacts/match-movie-contact-2026-09-29.png`, showing
harvesting, construction, production and advancing/attacking units. This is
sampled-state visual evidence, not continuous playback, ordinary-motion or
animation-quality evidence. Encoding timing is excluded from performance claims.

## 2026-09-27 paid unit production verification

Source checkpoint: `19847cc`, pushed to origin/dev. Protocol 7 and content
`6b60e3504b2e7828` add structure-based TrainStrider/CancelProduction commands.
VFC1 layout is unchanged. Protocol 6 recordings reject without changing an
existing output (`artifacts/production-protocol-rejection-2026-09-27.json`).

`./tools/verify.ps1` verifies pinned Godot 4.7.2, templates and godot-cpp, builds
MSVC Debug/Release, and passes 9/9 CTest suites each, 15 malformed replays and
seven output aliases each, 2,000 cross-build tick hashes and ten Release repeats.
Log: `artifacts/production-build-2026-09-27.log`.
Production tests cover ownership/producer IDs, readiness, same-tick overdrafts,
five-item queues, tail refunds, exact 100-tick spawning, commandable new IDs,
shared population 12, death release, lifetime roster reservation (4,096), eight
blocked exits/recovery, hashing and receipt-order determinism. Injected funds
and geometry isolate these rules; these are not full gameplay fixtures.

Pinned import/export passed (`production-import-2026-09-27.log` and
`production-package-2026-09-27.log`). Package: `artifacts/package/Voidfront.exe`.
The prior package remains at `artifacts/production-prior-package-2026-09-27`.
PCK SHA256: `272bffcfdeb9036c34dfe9f39f357aba67d7256aa2421e3c0c9e1bc845f98de8`.
DLL SHA256: `bb100611b891fc41c96c8704151929ae8ed2922785104c1c8b60328414085e1a`.
No authoritative/client source changed after the successful builds and export.

`./tools/capture.ps1 -Packaged -Production -Ticks 2400 -Name production-package-2026-09-27`
passes 27 software InputEvent checks, ending at tick 1,795, hash
`73ccf6ab3b32fdae`. The player gathers 200 salvage, builds a Foundry, queues two
Striders, refunds the tail without resetting front progress, requeues it, sees
an unaffordable purchase rejected, then selects/moves a spawned Strider and
restarts into the identical initial state. HUD and world labels expose costs,
queue occupancy, progress and population reservations.

`python tools/verify_production_capture.py artifacts/production-package-2026-09-27.json --out artifacts/production-replay-2026-09-27`
audits 10,912 unit rows, conserves 4,000 total salvage, and verifies three
purchases, one refund, two spawns, 200 production increments and 100 construction
increments. It checks every recorded movement/static/unit-relative sweep, safe
spawns and nine actual canonical inputs. Debug and ten Release replays match
every client hash and final economic state; seven corrupt reports reject.
The source probe separately passed 27 checks over 1,794 ticks; its input schedule
differs from the package. Queue/population saturation and fully blocked exits
remain C++ fixture evidence, not coverage in this two-Strider packaged route.

Preservation checks:
- Packaged economy: 25 checks, 1,045 ticks, 6,276 worker rows, conservation and
  construction audit, Debug plus ten Release replays, seven corruptions rejected.
  Paths: `production-economy-regression-2026-09-27.json` and
  `production-economy-regression-replay-2026-09-27/summary.json`.
- Packaged combat: 400 ticks, selection/movement/Stop/combat/restart pass, winner 1.
  Path: `production-combat-regression-2026-09-27.json`.
- `verify_crowds.py`: 17 bounded fixtures, 20 runs, 30,254 audited rows and 22
  mutation rejections (`production-crowds-2026-09-27/summary.json`).
- `verify_scale_inputs.py`: 25 replay/setup negatives, 18 aliases, 14 corrupt
  ledgers and two analytic controls (`production-replay-inputs-2026-09-27/summary.json`).
- `verify_network.py --out artifacts/production-network-2026-09-27 --jobs 3`:
  22 separate-process UDP cases, cross-build replays and repeats pass.
- `verify_client_network.py --out artifacts/production-client-network-2026-09-27`:
  six rendered cases, cross-build replays and ten repeats pass.

Rendered 80 ms RTT execution p95 was 141.940/141.888 ms, display
153.419/153.687 ms and feedback 3.317/3.217 ms, from only three software inputs
per peer. Headless jobs and captures overlapped. These are regression diagnostics,
not isolated timing acceptance. Strict 20 Hz, broader response sampling, physical
endpoints and full-match soak remain open. Network sessions still use the combat
scenario; economy/production multiplayer is neither implemented nor proven.
The historical failed dense-progress/scale-performance gates remain unchanged.

Primary and independent critic inspected fresh 1920x1080 package PNGs. The review
at `.voidfront-agent/review-production-2026-09-27.md` accepts bounded offline
production only. Similar cube buildings, scaled worker silhouettes, overlapping
health bars/names and crowded spawn labels remain. No human play, balance,
SC2 comparison, new art/audio/VFX, or shipping acceptance is claimed.
The isolated final movie (`production-movie-final-2026-09-27.mp4`, original AVI
retained) passes all 27 checks with its own 1,791-tick input schedule. Its audit
(`production-movie-replay-2026-09-27/summary.json`) checks 10,886 unit rows,
identical conservation/progression requirements and Debug plus ten Release
replays. The movie has 5,377 frames at 60 FPS, 1600x900, lasting 89.616667 seconds.
Encoding took approximately 275 seconds; movie timings are excluded from
performance acceptance. A three-second-spaced contact sheet samples the final
construction/queue/first-spawn sequence; it is not continuous playback or
proof of animation quality, human input responsiveness or fun.

The concurrent first movie attempt exceeded its 180-second helper watchdog;
failed AVI/logs remain under `production-movie-2026-09-27.*`. The movie-only wall
watchdog now scales with requested clip length for offline encoding. The
isolated rerun passed without changing simulation ticks or SPEC budgets.

Next: canonical-command economic AI and anchor combat/victory/restart. Queued
movement orders, explicit enemy context targeting, flux/technology/fog,
complete 1v1/1vAI matches, authored content and all scale/quality gates remain.

## 2026-09-26 first playable economy verification

Final source uses simulation protocol 6 and a new Map::Economy=2. Existing
Foundry/Scale128 and VFC1 wire layout remain; older simulation recordings reject.
`artifacts/economy-final-build-2026-09-26.log`: `./tools/verify.ps1` verifies
pinned Godot 4.7.2/templates/godot-cpp and builds MSVC Debug/Release, 8/8 CTest
each, 15 malformed replays and seven output alias cases each, 2,000 matching
cross-build hashes and ten Release repeats. The initial in-flight build's
service-slot regression failure remains at `economy-build-2026-09-26.log`;
the fresh focused and final integrated runs pass the completed recovery fix.

Final package is `artifacts/package/Voidfront.exe`; prior package preserved at
`artifacts/economy-prior-package-2026-09-26`. After the full build, the pinned
console completed `--headless --path client --editor --import` and
`--headless --path client --export-release "Windows Desktop" artifacts/package/Voidfront.exe`.
`./tools/package.ps1` remains the full reproducible build/import/export command.
No source changed after these builds or the successful final export.

`./tools/capture.ps1 -Packaged -Economy -Ticks 1600 -Name economy-package-2026-09-26`
passes **25** software InputEvent checks, ending at tick1045, full hash
`805025cf101424f6`. Real selection, gather, explicit cargo return, repeated
harvesting, Stop, invalid placement/no debit, placement cancellation, paid
construction, Stop/resume without repayment, progress selection and identical
restart are exercised. Initial balance0, cost100 and finite reserves unchanged.
The earlier source fixture allowed insufficient funding time: salvage91 at
tick779 with active workers. Failed `economy-source-probe-2026-09-26.*` is kept;
probe2 and package pass after extending fixture time, without economic tuning.

`python tools/verify_economy_capture.py artifacts/economy-package-2026-09-26.json --out artifacts/economy-replay-2026-09-26`
audits all1,046 snapshots /6,276 worker rows, preserves4,000 total salvage across
reserves/cargo/bank/spent cost, validates100 construction increments and exact
rational swept unit/terrain/structure/deposit clearance. Eight actual inputs bind
to VFR3 bytes. All1,045 client hashes and final economic fields match one Debug
and ten Release replays. Seven intentionally corrupted reports reject. Mutation
rejection does not imply each validator branch is independently isolated.

`artifacts/economy-startup-2026-09-26.json` verifies default package starts six
workers, --skirmish starts12 combat units, and --economy --network rejects exit2.
`economy-combat-regression-2026-09-26.json` passes existing400-tick packaged
selection/move/Stop/combat/restart, winner1, hash55e093f505012de9.
`economy-replay-inputs-2026-09-26/summary.json` passes25 malformed/setup cases,
18 preserved aliases,14 ledger corruptions and two analytic sweep controls.
`economy-crowds-2026-09-26/summary.json` preserves17 small crowd fixtures,
20 executions,30,254 audited rows and22 mutation rejections. No full Scale128
arrival/performance rerun or new general crowd acceptance is claimed.

`python tools/verify_network.py --out artifacts/economy-network-2026-09-26 --jobs 3`
passes22 actual separate-process headless cases, impairment/fault/replay checks
and ten repeats per delay. Concurrent jobs and runtime captures make timings
regression diagnostics, not isolated acceptance measurements.
`python tools/verify_client_network.py --out artifacts/economy-client-network-2026-09-26`
passes six rendered package cases plus cross-build replay and ten clean repeats.
At80msRTT the three software inputs per peer yield execution p95
141.754/150.161ms, display154.164/161.233ms, feedback4.143/3.968ms. The second
peer exceeds150ms; no response or strict-pacing gate is accepted. These sessions
remain combat-skirmish loopback, not economy multiplayer or full matches.

Primary and independent critic inspected final harvesting/construction/completed
1920x1080 PNGs. Cost/cargo/resources/progress are legible; health bars overlap
labels, workers reuse scaled striders and cargo/deposits/buildings are blockouts.
No authored worker assets, construction animation, sound, human play, balance,
reference hardware or SC2 visual approval follows. Package sampled resident peak
267,206,656 bytes is a process observation, not performance acceptance. Review:
`.voidfront-agent/review-economy-2026-09-26.md`.

A second packaged `-Movie -Economy -Ticks 1600` capture also passes; its separate
command schedule replays across Debug and ten Release repeats with the same
1,045-tick/6,276-row safety/conservation audit (`economy-movie-replay-2026-09-26`).
`economy-movie-2026-09-26.mp4` is52.3seconds,3,138frames,60fps,1600x900. AVI retained;
FFmpeg produced H.264 and a five-second-spaced contact sheet. Primary inspected
the contact sheet showing harvest trips and construction; this is sampled-state
review, not continuous playback, detailed deformation or responsiveness proof.
Movie timings are encoding-distorted and excluded from performance acceptance.

Exact next capability: resource-funded unit production with queues/population,
then economic AI/anchor victory, flux/tech/fog/setup and complete matches. All
previous dense-stream, frame/response, art/audio/content and shipping gaps remain.

## 2026-09-26 cooperative follower verification

Source checkpoint `704e293` implements bounded atomic follower retries and
simulation compatibility version 5. Old VFR1 protocol-4 input is rejected before
playback (`artifacts/cooperative-legacy-rejection-2026-09-26.log`). The preserved
old package is `artifacts/cooperative-prior-package-2026-09-26`.

`artifacts/cooperative-final-build-2026-09-26.log`: pinned Godot 4.7.2 and
godot-cpp verification, integrated MSVC Debug/Release 7/7 CTest each, 15 malformed
replays and seven output aliases each, 2,000 cross-build hashes and ten repeated
Release replays pass. `cooperative-package-2026-09-26.log` records the final
Release package build, tests, import and export. No native source changed after
these builds; subsequent handoff edits are documentation only.

`artifacts/cooperative-small-2026-09-26/summary.json`: 17 default fixtures,
30,254 independently swept-checked rows, ten runs per configuration, 22 rejected
evidence mutations. Both six-unit tangent chains move exactly 32 units of fixed
point per tick for 16 ticks. Stop/Hold leaders remain fixed; failed dependencies
cannot partially advance the first blocked tick. Mid-convoy retarget responds
on its first tick and preserves every exact goal. Transaction cap exhaustion,
arbitrary cycle resolution and general crowd liveness are not covered.

The frozen baseline library, linked to the new convoy fixtures, fails both
chains with artificial waiting and lateral detours. Its complete 16-tick
ledgers and endpoints are `artifacts/cooperative-baseline-2026-09-26/chains.csv`
and `chain-endpoints.json`. The baseline has no new cooperative code.

`artifacts/cooperative-navigation-2026-09-26/summary.json`: all 51 static-route
fixtures pass ten Debug and ten Release runs with zero observed reference excess.
The independent analytic/collision reference self-tests pass. This preserves
bounded static geometry coverage, not arbitrary terrain or dynamic-route quality.

The optional `--redistribution` test deliberately remains outside the default
suite and fails with five of six exact arrivals. Final evidence is
`artifacts/cooperative-final-redistribution-2026-09-26.csv` and `.log`.
Only ID2 remains at (2448,2928), goal (2304,2944), stationary since tick332.
`cooperative-final-redistribution-static-paths-2026-09-26.json` validates a
frozen-scene vertical alignment then horizontal approach using the independent
geometry oracle. It is not an executed policy or arrival proof. The earlier
probe1 four-arrival result is superseded by this final-source diagnostic.

`artifacts/cooperative-scale-2026-09-26/summary.json`: all eight 200/500-unit,
4,000-tick cases pass independent full relative sweeps and exact command/goal
checks: 11,202,800 ledger rows, 96 executions, 384,000 matching tick hashes.
Every recording matches one Debug and ten Release replays, including final
routing metadata. All 88 Release record/replay observations meet the numeric
4/8 ms p95/p99 limits and headless 2 GB memory limit on this development host.
Maximum observed p95/p99 is 3.4181/3.9573 ms, resident peak 5,468,160 bytes.
The largest individual step is retained at 21.2734 ms, not filtered. Record-only
samples follow (replays and every raw sample remain in the artifact directory):

| Scenario | Alive / exact goals | Step p95 / p99 / max ms |
| --- | ---: | --- |
| 200-crossing | 200 / 0 | 1.9503 / 2.4495 / 6.8821 |
| 200-repeated | 200 / 0 | 2.2173 / 2.4839 / 4.2851 |
| 200-moving-blockers | 200 / 0 | 1.8243 / 2.0530 / 2.7380 |
| 200-ai | 10 / 2 | 0.7603 / 0.9833 / 1.3444 |
| 500-crossing | 500 / 0 | 2.7471 / 3.0667 / 7.1788 |
| 500-repeated | 500 / 0 | 3.2742 / 3.7505 / 5.0344 |
| 500-moving-blockers | 500 / 0 | 2.8185 / 3.2617 / 4.2644 |
| 500-ai | 48 / 0 | 3.3485 / 3.7615 / 5.2034 |

All six noncombat cases have zero exact arrivals and fail the unchanged crowd
progress gate. AI survivors/goal matches are combat diagnostics, not complete
RTS matches. Stationary tails remain included; these costs do not establish
moving production battles, renderer performance, human responsiveness or the
reference-hardware budget. The fresh baseline crossing p95/p99 was
1.6006/1.9193 ms versus final 2.7471/3.0667 ms; the new following path adds cost,
not a claimed speedup, and host scheduling prevents causal timing precision.

`artifacts/cooperative-scale-inputs-{Debug,Release}-2026-09-26/summary.json`:
25 malformed replay/setup cases rejected, 18 output aliases preserved, 14
ledger corruptions rejected and two analytic sweep controls per configuration.

`artifacts/cooperative-network-2026-09-26/summary.json`: all 22 isolated
separate-process UDP cases pass, including 1,000-tick clean/mixed builds,
80/160 ms RTT with jitter/loss, both input delays, withheld frames/checksums,
lost acknowledgements, incompatibility, terminal recovery, desync and disconnect.
Opposite-build replay traces and ten repeats agree; all four final peer/replayer
fingerprints match. At 80 ms, generated-command p95 is 101.8206/101.4633 ms.
Strict >=20 Hz remains false; 160 ms with delay 2 runs about 19.776 Hz. Sparse
generated skirmish commands, loopback fault injection and replayable prefixes
do not establish physical networking, human latency or 30-minute complete matches.

Fresh packaged reports are `artifacts/cooperative-{movement,crowd,offline,
scale-controls}-2026-09-26.json` and corresponding `-verified` reports/logs.
Single-unit direct/detour/retarget paths retain 184 oblique steps and nine
stationary Stop ticks. The 400-tick crowd fixture audits 4,800 unit rows and
rejects eight corruptions. Offline click/drag/orders/combat/restart pass at tick
400, winner 1, hash `c73aa7a670a4df81` (compatibility version changed).

The 500-unit controls capture passes all 23 assertions; its 700 tick hashes
match Debug plus ten Release replays in
`artifacts/cooperative-scale-client-replays-2026-09-26/summary.json`.
The independent audit checks 350,500 swept rows and rejects eight corruptions.
This is the existing one-sided controls fixture, not dense opposing-stream
arrival. Scripted hidden captures record frame p99 17.002 ms for offline twelve
units and 118.716 ms for scale controls. Both exceed 16.67 ms; capture overhead
and differing states preclude ordinary-play speedup or reference acceptance.

`artifacts/cooperative-crowd-movie-2026-09-26.mp4` is video-only, 1600x900,
60 fps, 1,201 frames / 20.016667 seconds. Its 400-tick trajectory also passes
4,800-row/eight-corruption checks. Swap tick31 versus normal capture32 follows
different frame-dispatched input timing, not identical input streams. Primary
and independent critic inspect the ten sampled frames in
`cooperative-crowd-contact-2026-09-26.png` and fresh movement, crowd and 500-unit
PNGs. Selected motion/settling and rendered feedback are visible; continuous
playback, detailed deformation, human responsiveness and production readability
remain unverified. Movie timings are encoding-distorted. Overbright surfaces,
stacked silhouettes/health bars, crowded cyan selection and blockout terrain
remain explicit debt. No new SC2 reference comparison or production claim.

`artifacts/cooperative-client-network-2026-09-26/summary.json`: all six
rendered separate-process cases pass their functional/replay checks, with ten
clean repeats and five matching final payload/replayer fingerprints. Main and
held-frame cases complete 240 ticks; mismatch rejects at zero and disconnect
prefixes replay through 52 ticks. At 80 ms RTT, event-to-execution p95 is
200.337/133.904 ms: **player 0 misses the 150 ms response target**. Display p95
is 233.327/166.692 ms; feedback p95 is 16.553/16.545 ms. Only three synthetic
inputs per peer; this miss is retained, with no causal attribution or resampling
to obtain a passing result. Functional network success is not response-budget,
physical endpoint, 30-minute full-match or shipping acceptance.

Independent review: `.voidfront-agent/review-cooperative-2026-09-26.md`.
Compact evidence hashes and limitations: `.voidfront-agent/cooperative-results-2026-09-26.json`.

## 2026-09-26 crowd regression and diagnosis checkpoint

`artifacts/crowd-final-build-2026-09-26.log`: pinned Godot 4.7.2 and recorded
toolchain verified; integrated MSVC Debug and Release each pass 7/7 CTest.
Malformed replay and output-alias preservation checks pass in both builds;
2,000 cross-build hashes and ten repeated Release replays agree.

`artifacts/crowd-final-small-2026-09-26/summary.json`: twelve trajectories,
17,630 independently audited rows, ten runs per configuration (20 total), and
17 deliberately corrupted evidence cases rejected. The original seven fixtures
retain their speed, clearance, arrival, stationary and avoidance bounds. Five
new fixtures check disjoint travel, firing before target departure, opposed
Stop/Hold with retarget, and the upper-channel approach prefix. The last fixture
does not establish arrival after contact. C++ now additionally checks full
relative unit sweeps, terrain sweeps and firing immobility, with analytic
corner-crossing and exact-tangent controls.

Six exploratory Release runs on the unchanged 500-unit/4,000-tick crossing
reached 25/0/12/49/84/72 exact destinations; every candidate failed the progress
gate and was removed. Candidate full-ledger safety, cross-build repeat coverage
and packaged gameplay acceptance were not established. Timings and source
archive are indexed by `.voidfront-agent/crowd-recovery-results-2026-09-26.json`
and `.voidfront-agent/experiments/README.md`; the independent review explicitly
rejects a movement-progress claim. The retained headless JSON routing fields
report existing state after the run and do not change authoritative logic.

`artifacts/crowd-final-scale-2026-09-26/summary.json`: the unchanged 500-unit
crossing audits all 2,000,500 rows, including 118,406 oblique steps, full relative
sweeps and exact canonical goals. All 4,000 hashes and routing objects match
Debug playback and ten Release repeats; the final record trace also exactly
matches the pre-experiment baseline. Authoritative content ID remains
2323859433208175334. All 500 live units remain unfinished; last motion is tick
530 and maximum pending idle is 3,709 ticks. Release record step p95/p99/max is
1.7505/1.9971/2.4291 ms, peak process resident memory 5,054,464 bytes. These
stationary-tail timings satisfy this diagnostic's numerical limits only;
the crowd-progress gate still fails. Other scale profiles were not rerun.

This pass has no new export, movie, screenshot inspection, human playtest,
separate-process network suite or representative frame capture. The prior
packaged EXE/PCK/DLL are retained unchanged; the final build regenerated local
client/bin libraries only. Previous dated network, runtime and art evidence
remains scoped to its original payload. No full RTS match or shipping claim.

## 2026-09-25 controlled presentation diagnostics and static batching

`artifacts/weekly-build-2026-09-25.log`: pinned Godot 4.7.2, templates and
godot-cpp checks, integrated MSVC Debug/Release **7/7 CTest** each, 15 malformed
replays and seven output-alias cases per build, 2,000 cross-build tick hashes
and ten repeated Release replays pass. Simulation, network, bridge, assets and
tool pins are unchanged. `presentation-batched-package-2026-09-25.log` records
the final Release build, tests, import and export. No later native rebuild.

Repeated static boxes now use translation-only MultiMeshes grouped by exact
mesh dimensions, material and center chunk. Original mesh arrays, transforms,
materials and shadow settings are preserved; floor/borders, actors, animation
and transient beams keep their original paths. Expanded geometry accounts for
all **1,090** boxes, hash
`7da1ffb6c4f10273c8e1fbcd029a5e7894160b413869b707cd0516cfae94c44f`.
500-unit scene nodes fall **4,608 -> 3,781**; 500 skeletons/7,500 bones remain.
Chunk culling can submit more triangles: standard/overview observations add
1,080/1,620 primitives. Long grid strips still span the map despite grouping
by their centers. Dynamic terrain is not implemented by this static setup.

Controlled diagnostics freeze seed 1 at tick 40, fixed camera, input and clip
phase 0.25 seconds. Both variants initialize exactly the same bone poses;
`pose-refresh` repeatedly seeks with update=true, while `pose-frozen` retains
the pose without automatic animation processing. Raw state/camera/pose and
geometry invariants are checked. This measures manual pose resubmission and
downstream effects, **not ordinary animation, isolated skeleton CPU or GPU time**.
The same-payload baseline refresh/frozen means were 44.658/17.429 ms with
identical 4,393 draw calls. No animation throttling or quality change is shipped.

The first unbatched/batched timing comparison was rejected because rebuilding
changed the native DLL fingerprint. Those artifacts remain descriptive only.
`artifacts/presentation-matched-baseline-package-2026-09-25/composition.json`
records a retained unbatched PCK combined with the final native EXE/DLL.
Four serial 360-frame/60-warmup captures then used this identical native payload
in A/B/B/A order (A unbatched, B batched):

| Run | Mean / p95 / p99 frame interval ms | Draw calls |
| --- | --- | --- |
| A1 | 53.530 / 66.830 / 70.774 | 4,393 |
| B1 | 52.013 / 57.755 / 62.090 | 4,164 |
| B2 | 53.427 / 61.779 / 66.299 | 4,164 |
| A2 | 57.319 / 67.118 / 70.597 | 4,393 |

Both strict paired comparisons pass; baseline drift and only two observations
per implementation prevent a general speedup or statistical performance claim.
The accepted improvement is fewer scene nodes and draw submissions. Overview
draw observations are 10,779 -> 8,715; paired overview PNGs have zero changed
pixels. Strict ABBA A-A/B-B PNGs are identical; A-B differs at 20 of 2,073,600
pixels (maximum channel delta 18), inside the walker raster region. Primary and
critic inspected actual overview, ordinary and selected choke screenshots.
This does not establish production readability, animation quality or human play.

Reproduction (use fresh names):

```powershell
./tools/profile.ps1 -Packaged -UnitsPerTeam 250 -Frames 360 -Warmup 60 -Controlled pose-refresh -Capture -Name controlled-refresh
./tools/profile.ps1 -Packaged -UnitsPerTeam 250 -Frames 360 -Warmup 60 -Controlled pose-frozen -Camera overview -Capture -Name controlled-overview
python tools/verify_presentation_profile.py artifacts/controlled-refresh.json artifacts/controlled-overview.json
```

Use `-PackageDirectory` for a retained package; default is `artifacts/package`.
`tools/compare_presentation_profiles.py` accepts `--comparison pose` for paired
variants with identical payloads or `--comparison implementation` for identical
variants/native binaries and differing PCKs. Optional `--left-package` and
`--right-package` audit actual retained payload files against recorded hashes.
Six comparison corruptions reject. Individual integrity checks reject 10
ordinary and 14 controlled corruptions; all 16 retained reports pass, including
legacy ordinary format compatibility. Eight malformed new CLI combinations
reject with exit 2 before match setup (`presentation-invalid-options-2026-09-25.json`).
Compact paths, hashes, comparisons and limitations are committed in
`.voidfront-agent/presentation-results-2026-09-25.json`; independent findings
are `.voidfront-agent/review-presentation-2026-09-25.md`.

Final ordinary AI-play captures use 360 frames/60 warmup at 1920x1080, hidden
launch, observed focused/nonminimized windows, matching runtime/host PIDs:

| Units | Measured seconds / ticks | Frame p95 / p99 ms | Peak resident bytes |
| --- | --- | --- | --- |
| 12 Foundry | 6.005 / 24..144 | 17.128 / 17.336 | 233,840,640 |
| 200 Scale128 | 7.950 / 29..188 | 25.696 / 27.531 | 244,510,720 |
| 500 Scale128 | 35.383 / 115..821 | 130.709 / 137.834 | 313,151,488 |

Reports: `artifacts/presentation-ordinary{12,200,500}-final-2026-09-25.json`
and companion host files/PNGs. All miss the 16.67 ms p99 target in these runs.
Different tick windows and uncontrolled host/display scheduling preclude causal
ordinary-play before/after attribution. No reference-hardware, unoccluded human
foreground, sustained full match or shipping acceptance; budgets unchanged.

`presentation-scale-controls-2026-09-25.json` passes all 23 packaged 500-unit
InputEvent checks through 700 ticks, including first-tick Stop (14 stationary
samples), resume, control groups and reset. `presentation-scale-replay-2026-09-25/summary.json`
verifies every hash against Debug and ten Release runs, rejects eight corruptions,
and independently checks all 350,500 swept unit rows. This is a one-sided fixture,
not the retained failed opposing-stream gate. `presentation-offline-final-2026-09-25.json`
passes default 400-tick controls/combat/restart, unchanged hash `1b35fbb0222cbc7b`,
winner 1. No new movie/manual play or full static-route/crowd/22-case headless
transport rerun; authoritative source is unchanged and prior evidence stays dated.

`python tools/verify_client_network.py --out artifacts/presentation-network-final-2026-09-25`
passes all six rendered separate-process cases: clean, 80/160 ms RTT with
jitter/loss, withheld frame, mismatched input delay and disconnect. Applied
recordings replay in the opposite build; ten clean repeats and all five final
payload/replayer fingerprints pass. This preserves Foundry loopback coverage,
not physical endpoints, complete RTS matches or a 30-minute soak.

## 2026-09-20 ordinary presentation profiling and HUD submission

`artifacts/weekly-build-2026-09-20.log` records pinned Godot 4.7.2/templates/
godot-cpp verification, integrated MSVC Debug/Release **7/7 CTest** each,
15 malformed replay and seven output-alias cases per configuration, 2,000
cross-build tick hashes and ten repeats. Authoritative sim/net/bridge, assets,
engine pins and compatibility identity are unchanged in this increment.

`tools/profile.ps1` profiles ordinary offline AI play without smoke commands or
in-window screenshots. Default warmup/measurement counts are 120/600; these
bounded observations explicitly used 60/360. Raw warmup is retained separately,
with no outlier/focus filtering. Script durations include main callback, bridge
advance, snapshot (hash plus marshaling), actor presentation and HUD callbacks.
HUD draw has independent redraw cadence; engine counters can describe prior work.
These are not GPU timings or complete CPU frame measurements. The helper rejects
reused artifact names, fingerprints sources/payload before launch and samples
Windows process counters. Console source launches may be wrappers: game RSS/CPU
is accepted only when the reported runtime PID equals the sampled PID. Timeout
cleanup kills only the owned process tree. Explicit `-Visible` is available for
a user-operated window; hidden is the default and focus is observed separately.

```powershell
./tools/profile.ps1 -Packaged -UnitsPerTeam 250 -Frames 360 -Warmup 60 -Capture -Name presentation-package500-final-2026-09-20
./tools/profile.ps1 -Packaged -UnitsPerTeam 100 -Frames 360 -Warmup 60 -Capture -Name presentation-package200-final-2026-09-20
./tools/profile.ps1 -Packaged -Map Foundry -Frames 360 -Warmup 60 -Capture -Name presentation-package12-final-2026-09-20
python tools/verify_presentation_profile.py artifacts/presentation-package12-final-2026-09-20.json artifacts/presentation-package200-final-2026-09-20.json artifacts/presentation-package500-final-2026-09-20.json --out artifacts/presentation-final-integrity-2026-09-20.json
```

Choose fresh names when repeating. The independent verifier passes all three
final reports and ten deliberate corruptions per report; it checks raw counts,
wall telescoping, tick/catch-up correspondence, stage containment, snapshot
boundaries and independently recomputed nearest-rank statistics. All final
payload fingerprints and runtime/host PIDs match. Each final measurement has
360 focused, nonminimized frames and enabled AI/animation with zero selection.

| Units | Measured seconds / ticks | Frame p95 / p99 ms | HUD draw p95 ms | Peak resident bytes |
| --- | --- | --- | --- | --- |
| 12 Foundry | 0.802 / 7..23 | 2.794 / 3.249 | 0.165 | 222,687,232 |
| 200 Scale128 | 6.400 / 26..154 | 19.787 / 20.400 | 1.948 | 255,201,280 |
| 500 Scale128 | 20.038 / 62..462 | 61.222 / 63.897 | 4.501 | 321,359,872 |

The 12-unit sample is particularly short and does not establish sustained combat
performance. No reference-hardware, human response, unoccluded foreground or full
match acceptance. 200/500 still fail the 16.67 ms frame target. Source profiling
loads the Debug bridge and is separately dated; it is not a Release baseline.

Before HUD changes, `presentation-package500-before-2026-09-20.json` records HUD
p95 6.097 ms and frame p95/p99 62.607/66.953 ms; the first after report records
4.573 and 60.745/63.859 ms. Their tick windows differ (65..476 versus 61..460),
so these are observed distributions, not an identical-state causal full-frame
speedup. Final repeat above uses the final option-validation package. The
optimization batches static obstacle cells into a cached 2D MultiMesh and skips
projection for hidden full-health unselected Scale128 bars. Measured GPU draw
calls did not decrease. Static minimap regions (24,206 pixels) are identical
before/after; selected bars, unit dots and square/rectangular maps are inspected
in final captures. Runtime resizing remains untested. Future dynamic terrain
must invalidate the static batch. No art/animation/readability acceptance.

Baseline source/PCK/bridge are retained in
`artifacts/presentation-before-source-2026-09-20/`; compact metrics/hashes are
`.voidfront-agent/presentation-results-2026-09-20.json`. Independent findings:
`.voidfront-agent/review-presentation-2026-09-20.md`. Final import/export log:
`artifacts/presentation-final-package-2026-09-20.log`.

`./tools/capture.ps1 -Packaged -Scale -UnitsPerTeam 250 -Ticks 700 -Name presentation-scale-controls-2026-09-20`
passes 23 checks: selection/groups, far-map orders, first-tick Stop, 11 stationary
Stop samples, resume and restart state. `tools/verify_scale_capture.py` writes
`artifacts/presentation-scale-replay-2026-09-20/summary.json`: all 700 hashes
match Debug and ten Release replays, 350,500 swept rows pass the independent
oracle, and eight corruptions reject. This remains a one-sided fixture, not the
failed opposing-stream progress gate or proof of ticking after restart.
`presentation-offline-final-2026-09-20.json` passes the default 400-tick
controls/combat/restart fixture, winner 1 and unchanged hash 1b35fbb0222cbc7b.
No new movement/network simulation logic or Blender sources changed. No movie,
human playtest, full RTS match, shipping review or COMPLETE.md this run.

Final `python tools/verify_client_network.py --out artifacts/presentation-network-final-2026-09-20`
passes all six rendered separate-process cases (clean, 80/160 ms RTT with
jitter/loss, withheld frame, mismatched input delay and disconnect), opposite-build
recording replays and ten clean repeats. All five final package/replayer hashes
match the summary. This preserves Foundry loopback coverage, not physical networks,
complete matches or a 30-minute soak. The 22-case headless transport and static
navigation/full crowd suites were not rerun; their source is unchanged and prior
evidence remains dated. Four malformed profile option combinations exit 2 before
world setup; report `artifacts/presentation-invalid-options-2026-09-20.json`.

## 2026-09-13 offline large-map client and rejected crowd experiments

The interrupted scale/control-group source was revalidated and published as
de74df7. `artifacts/weekly-baseline-build-2026-09-13.log` records integrated
Debug/Release 7/7 CTest, replay/alias regressions, 2,000 cross-build tick hashes
and ten repeats. Both `weekly-scale-inputs-{Debug,Release}-2026-09-13/summary.json`
reports pass 25 malformed/setup cases, 18 output aliases, 14 corrupt ledgers and
two analytic controls per configuration. Existing staged work was preserved.

### Recovery experiments are rejected, not part of the final source

Both probes retain the unchanged 128x128/500-unit/4,000-tick crossing scenario.
Early right-hand steering (`artifacts/crowd-prevention-2026-09-13.*`) produced
zero arrivals, p95/p99 3.7909/4.2554 ms and a 3,718-tick maximum idle tail.
Coordinated equal-displacement groups (`artifacts/crowd-yield-2026-09-13.*`)
also produced zero arrivals, p95/p99 1.8708/1.9892 ms and a 3,651-tick maximum
idle tail. These are exploratory Release measurements, not cross-build acceptance.
The latter's entire 2,000,500-row ledger passes the independent swept oracle;
the former has no full ledger. Sources are retained alongside the artifacts.

Independent review found many legal lateral actions in the final jam, but the
last active units merely oscillate between two positions. Raising component
limits cannot by itself establish progress. A postpass firing-eligibility bug
was also identified. Both experiments were removed; final sim source is identical
to de74df7 and simulation compatibility remains 4. See
`.voidfront-agent/review-crowd-recovery-2026-09-13.md`. Purposeful backward
decompression with a retained passing side is the next movement experiment.

### Actual large-map adapter and package

`--scale128 [--units-per-team=100]` instantiates the existing authoritative map
offline; default population is 250 per side. Terrain, camera/order bounds and
minimap derive from snapshot dimensions. R preserves the selected map/population.
Network sessions remain Foundry; the validated scale reset rejects an active
session. No authoritative movement, wire layout, engine, templates or art changed.

`artifacts/scale-client-build-2026-09-13.log` records final integrated MSVC
Debug/Release 7/7 CTest, malformed replay/alias tests, 2,000 cross-build hashes
and ten repeats. Godot 4.7.2/template/godot-cpp pin guards pass. The new headless
bridge contract passes 3,591 checks, including 200/500 actual units, far-map
commands, rejected setup preserving queued inputs and active-session protection.
Existing bridge network contract passes. Logs: `scale-bridge-test-2026-09-13.log`,
`scale-client-final-bridge-2026-09-13.log` and
`scale-bridge-network-regression-2026-09-13.log` under artifacts.

Final rendered commands:

```powershell
./tools/capture.ps1 -Packaged -Scale -UnitsPerTeam 100 -Ticks 700 -Name scale-client-final-200-2026-09-13
./tools/capture.ps1 -Packaged -Scale -UnitsPerTeam 250 -Ticks 700 -Name scale-client-final-500-2026-09-13
python tools/verify_scale_capture.py artifacts/scale-client-final-200-2026-09-13.json --out artifacts/scale-client-final-200-replay-2026-09-13
python tools/verify_scale_capture.py artifacts/scale-client-final-500-2026-09-13.json --out artifacts/scale-client-final-500-replay-2026-09-13
```

Both reports pass 23 checks: actual rendered populations, InputEvent F2/groups,
right-click coordinates beyond both former bounds, motion, first-application
Stop for nine/eleven ticks, resume and R restoring the exact initial map/state.
R is checked at tick zero while the fixture freezes advancement; this does not
prove subsequent rendered ticking after restart. Smoke enemy AI is disabled;
these one-sided fixtures do not replace the failed opposing-stream scenario.

The verifier reconstructs VFR3 from actual input coordinates/ticks, compares all
700 client hashes in Debug plus ten Release replays per capture, and independently
audits 490,700 replayed unit rows and six canonical commands. It checks final
positions/HP and rejects eight evidence corruptions, including collapsed Stop
duration and false first-application tick. Input dispatch differs across captures;
only each recording's own replays are compared. Final binary fingerprints:
`artifacts/scale-client-final-fingerprints-2026-09-13.json`.

| Units | Frame interval p95 / p99 ms | Bridge advance p95 / p99 ms | Peak resident bytes |
| --- | --- | --- | --- |
| 200 | 77.408 / 101.006 | 0.264 / 0.355 | 282,304,512 |
| 500 | 152.062 / 168.804 | 0.974 / 1.027 | 369,451,008 |

Raw frame/bridge samples and Windows host observations are retained in each
report and `-host.json`. No build, replay audit or other owned benchmark overlapped
these final captures. The helper launches hidden windows; intervals include
presentation, fixture, screenshot, scheduling and background-window behavior.
The same-run twelve-unit Foundry control also records p95/p99 68.984/72.206 ms.
Thus targets fail in these capture conditions, but these are not isolated CPU/GPU
profiles or proof that scale alone caused the slowdown. Profile ordinary play
and separate snapshot, skeleton, draw-call and HUD costs before optimizing.
This is the development host, not reference-hardware acceptance.

Primary and independent critic inspect the actual wide/choke 1920x1080 PNGs.
Final health bars shrink with zoom and omit undamaged unselected units, removing
the earlier overview stripes. Bright meshes, selection rings and dense choke
overlap still obscure silhouettes. No movie, human responsiveness, production
readability, full economy/AI match, large-map networking or shipping acceptance.
Review: `.voidfront-agent/review-scale-client-2026-09-13.md`.

### Final Foundry and network preservation

`artifacts/scale-client-network-regression-2026-09-13/summary.json` passes all
six rendered two-process cases: clean, 80/160 ms RTT, held frame, mismatched
delay and disconnect, with opposite-build replay and ten clean repeats. This is
Foundry loopback coverage, not large-map networking or a physical-network soak.
The 22-case CLI transport suite was not rerun: final simulation/session sources
are unchanged; its prior evidence remains dated to the earlier checkpoint.

`scale-client-offline-regression-2026-09-13.json` passes the default 400-tick
selection/move/Stop/combat/restart fixture, hash 1b35fbb0222cbc7b, winner 1.
`scale-client-movement-verified-2026-09-13.json` checks all 400 positions,
184 oblique steps, three exact arrivals, nine Stop ticks and <=0.018590% route
excess. `scale-client-crowd-verified-2026-09-13.json` checks 4,800 unit rows,
swap at tick 32, nine Stop ticks and eight rejected evidence mutations. These
reports and their matching runtime artifacts are under artifacts/. No owned
game, peer or build helper remains after verification.

## 2026-09-11 actual 128x128 map and control groups

### Final transport preservation

`artifacts/final-network-2026-09-12/summary.json` passes all 22 isolated
1,000-tick headless cases with current fingerprints, cross-build replay and ten
repeated traces (05:39:49-05:48:03 UTC). Delay-2 trace SHA256 is
`a2f6495a941ca51596a52e559e669cb71cd0ef37a3fbd1fd67d44af2f7f53d06`;
delay-4 is `9213be50d47da867e41a07eaf0470eec0d8ae4da2258f387a48cb1eddaec9fd1`.
At 80 ms RTT, generated-command p95 is 101.7855/101.6848 ms and pacing is
19.988537/19.996511 Hz; 231 actual random drops occurred. At 160 ms/delay 4,
command p95 is 201.2201/201.8524 ms and pacing is 19.999483/19.999682 Hz.
Strict 20 Hz remains unaccepted. This is sparse canonical-input loopback combat,
not human latency, physical endpoints, a complete economic match or a soak.

`artifacts/final-client-network-2026-09-12/summary.json` passes all six rendered
client cases (05:48:03-05:49:39 UTC), with current package/headless fingerprints,
cross-build replay and ten clean repeats. Clean, 80/160 ms RTT and held-frame
pairs finish 240 ticks; mismatched delay rejects before advancement; disconnect
retains matching 52-tick prefixes. At 80 ms RTT, event-to-execution p95 is
133.969/133.830 ms and first display 166.769/166.671 ms. At 160 ms/delay 4,
these are 267.304/233.971 ms and 300.166/266.691 ms. Each positive peer/profile
contains only three synthetic inputs. Broad input phase/cadence, queued inputs
during stalls, post-advance packaged desync, physical endpoints, complete matches
and 30-minute soak remain separate gates. Independent review is retained in
`.voidfront-agent/review-scale-controls-2026-09-12.md`.

### Build, admission and independent evidence checks

`artifacts/scale-integrated-build-2026-09-12.log` records integrated MSVC
Debug/Release builds, 7/7 CTest each, legacy 15 malformed replay and seven alias
cases per configuration, 2,000 cross-build hashes and ten repeated traces.
Map tests independently sort exhaustive candidate cells to check distance-ring
assignment for both maps, six boundary/ridge requests and 2/17/100/250 selected
units, plus mixed live/dead selection. They cover 500 valid spawns, exact large
routes, both coordinate axes and active-map admission in Sim and Lockstep.

`tools/verify_scale_inputs.py` passes in both configurations:
`artifacts/scale-inputs-{Debug,Release}-2026-09-12/summary.json` records 25 replay
or override rejections, 18 output-alias preservation cases, 14 rejected ledger
corruptions and two analytic controls each. VFR3 binds the actual map/content;
replay setup overrides reject. Exact paths, Windows case aliases and hard links
are checked before opening outputs. This covers the specified malformed files;
it is not a claim that every semantic command rejection is preflighted.

`artifacts/scale-crowds-2026-09-12/summary.json` preserves seven small crowd
fixtures x10/configuration with identical full ledgers and 12 rejected mutations.
The scale oracle separately verifies actual canonical commands and independently
assigned goals, all ticks/IDs, speed, terrain/bounds and relative swept clearance.
First-application Stop drift and frozen Move false arrivals are explicit negative
controls. Timing and memory are measured only in the non-authoritative harness.

The first final navigation invocation used `--self-test`, which returns before
running probes; that log is oracle-only evidence. After the network suites
completed, `python tools/verify_navigation.py --out artifacts/final-navigation-2026-09-12`
passed all 51 fixtures x10/configuration with zero observed route excess,
unchanged 1% plus two-coordinate-unit tolerance and current probe fingerprints.
See its `summary.json` and `artifacts/final-navigation-full-2026-09-12.log`.

### Full scale results, including failed progress

Complete cases are the five entries in
`artifacts/scale-verified-2026-09-12/summary.json` and the three entries in
`artifacts/scale-retry-2026-09-12/summary.json`. The first runner disappeared after
five completed cases; its partial 500-repeated files are excluded. The retry uses
`python tools/verify_scale.py --counts 250 --profiles repeated moving-blockers ai
--out artifacts/scale-retry-2026-09-12` with the same verified binaries. Combined:
eight cases, 4,000 ticks each, one Release record + one Debug replay + ten Release
replays per case, 384,000 matching tick hashes and 11,202,800 audited unit rows.
Fingerprints, per-case hashes, timing ranges and outcome counts are retained in
`.voidfront-agent/scale-results-2026-09-12.json` and independently reviewed.

The table reports the worst p95/p99/max across ten Release replay executions,
in milliseconds. Raw record and replay samples, including expensive command
ticks and all stationary tails, remain in the evidence folders.

| Units/profile | Worst p95 | Worst p99 | Maximum | Outcome at tick 4,000 |
| --- | ---: | ---: | ---: | --- |
| 200 crossing | 0.5990 | 0.6884 | 1.1985 | 0 arrivals, 200 alive |
| 200 repeated | 0.8180 | 0.9644 | 1.3483 | 0 arrivals, 200 alive |
| 200 Stop/resume | 0.6253 | 0.7288 | 1.1260 | 0 arrivals, 200 alive |
| 200 combat AI | 0.9065 | 1.3892 | 6.8467 | winner 1, 10 alive |
| 500 crossing | 1.7912 | 2.0169 | 4.4262 | 0 arrivals, 500 alive |
| 500 repeated | 3.6451 | 4.7759 | 28.6680 | 0 arrivals, 500 alive |
| 500 Stop/resume | 2.0260 | 2.3983 | 16.9730 | 0 arrivals, 500 alive |
| 500 combat AI | 3.4603 | 3.8190 | 5.2639 | ongoing, 48 alive |

All Release record/replay p95 <=4 ms, p99 <=8 ms and peak process resident
memory <=2 GB (largest observed 4,677,632 bytes). Debug timings are retained and
do not meet those budgets. These are real Sim scenarios on a 128x128 map, but
stationary traffic and primitive combat do not establish a representative
production battle. First-motion tick is once per run, not per-command response.
Stop/resume verifies application and safety, not a causal proof of successful
replanning. The traffic scenarios fail progress with maximum pending idle tails
of 3,653/3,709 ticks. No builds, captures, encoding or other benchmarks overlapped
these final measured suites. Earlier rejected experiments are excluded and
documented in `.voidfront-agent/crowd-failure-2026-09-12.md`.

### Exported controls and preserved gameplay

The normal `--controls-smoke` entry runs the actual client scene in source and
export. `artifacts/controls-final-source.json` passes 16 checks;
`artifacts/controls-final-packaged.json` passes 17 including screenshot capture.
Real keyboard InputEvents cover replace/add/recall/empty/echo groups 0-9,
selection filtering, Stop/Hold marker position, casualty ID 1 at tick 346 and
actual restart. Expected surviving IDs are derived independently of the helper
being tested. Both reports contain zero errors. The earlier exported `--script`
attempts hung and were stopped by owned-process watchdogs; they are not passing
evidence. The normal entry is the verified supported test path.

Primary and independent critic inspected
`artifacts/controls-final-packaged.png` at 1920x1080: three shortcut rows are
visible inside the panel and the marker is by the selected actors. Overlapping
selection rings, marker contrast and blockout art remain visual debt. No new
manual/animation-quality acceptance is implied.

Final exported package regressions:
`artifacts/final-crowd-verified-2026-09-12.json` verifies 4,800 unit rows, swap at
tick 32, nine stationary Stop ticks and eight rejected mutations.
`artifacts/final-movement-verified-2026-09-12.json` verifies 400 positions,
184 oblique steps, three exact arrivals with <=0.019% reference route excess,
and nine stationary Stop ticks. `artifacts/final-offline-2026-09-12.json` passes
selection/move/Stop/combat/restart, winner 1, hash `1b35fbb0222cbc7b`.
Its twelve-unit vsync frame interval p95/p99 is 16.957/17.272 ms and bridge step
0.043/0.054 ms; frame p99 misses 16.67 ms. These are neither complete CPU-frame
nor representative/reference-hardware measurements. Package pins are unchanged.

## 2026-09-11 local crowd detours

### Final transport preservation

`python tools/verify_network.py --ticks 1000 --jobs 1 --out artifacts/detour-network-2026-09-12`
passes all 22 cases (21:12:29-21:20:46 America/Los_Angeles). Independent review
checks 44 recordings, 316 applied local timing identities, 38 replayed nonempty
traces, 20 repeated traces and four current fingerprints. Eight ordinary pairs
confirm 1,000 ticks; mismatch, missing data/ACKs, desync, terminal loss and
disconnect retain their required behavior. Delay2/4 trace SHA256:
f047a902494e7e1ea2e7a2bf035b7fba6042ca50dba97eb591eb04be0423aa93 and
a915503012ceb812d91f2236844b9fbc88a003d67d8b02d6babcecb8caa9da55.
At 80 ms RTT with jitter/loss, generated-command p95 is101.391/101.8711 ms;
rates19.98905/19.99997 Hz,226 actual random drops. Four-tick160 ms p95 is
201.3565/202.6516 ms with rates19.99963/19.99987 Hz. Strict20 Hz remains unmet.

The original combined exec session disappeared during the first rendered-client
case; no owned processes or completion reports remained. Retained folder
`artifacts/detour-client-network-2026-09-12` is inconclusive, not a passing run.
A fresh `tools/verify_client_network.py` run at
`artifacts/detour-client-network-retry-2026-09-12` passes all six cases
(21:26:34-21:28:11 local). All 12 recordings, 28 applied inputs, 20 cross-build
replay traces, ten repeats and five current fingerprints were independently
verified. Four positive pairs confirm240 ticks, mismatch rejects0/0, and
disconnect retains52/51-tick matching prefixes. At80 ms RTT event-to-execution
p95 is133.881/134.063 ms; first render166.713/166.701 ms. At160 ms/delay4 these
are233.902/233.827 ms and266.927/266.752 ms. Three synthetic inputs per player
per profile; strict20 Hz, physical networking, human latency, complete economic
matches and30-minute soak remain open. No build, capture or encoding overlapped
the measured suites. Independent review is retained with the crowd review.

The preserved pre-fix fixture (`artifacts/crowd-before-2026-09-12.{log,csv}`)
fails stationary blocker, five-blocker chain, opposing swap and detour-Stop
activation. Moving blockers and occupied-goal waiting already passed. The local
maneuver implementation resolves all six. Independent review additionally
reproduced pursuit invalidating avoidance every tick; the new moving-target
fixture fails before the correction (`artifacts/crowd-attack-target-before.log`)
and passes afterward. Pursuit retains local avoidance, while canonical new
orders clear it. Abandoning or completing a maneuver refreshes its static route.
The pursuit fixture proves activation and safety, not catching/killing its target.

Final integrated `./tools/verify.ps1` passes Debug/Release 6/6 CTest each,
malformed replay/output-alias regressions, 2,000-tick cross-build equality and ten
repeats (`artifacts/detour-allocation-build-2026-09-12.log`). The late-receipt
regression now selects a casualty from an independent canonical probe because
movement changes can change the winning side; it still asserts that the actual
subject is dead before late admission and compares early/late hashes through
execution. Simulation compatibility 3 rejects older movement replays; VFC1 and
lockstep transport protocol2 layouts are unchanged. Content identity updates
automatically from authoritative sources.

`python tools/verify_crowds.py --out artifacts/crowds-final-2026-09-12` passes
seven fixtures x10/configuration, with identical full CSV ledgers and current
executable fingerprints. The independent rational midpoint oracle checks every
unit segment against terrain and every pair's relative interpolated motion;
speed, unchanged blockers, exact arrivals, complete roster/ticks and Stop are
asserted. Twelve evidence mutations reject, including speed-valid displacement
and false arrival. Analytic corner-crossing and tangent controls validate the
oracle. The C++ test explicitly compares the pre-Stop position with its first
application tick. All observed moves remain <=32 coordinate units/tick.

The unchanged static navigator passes 51 fixtures x10/configuration with zero
observed route excess (`artifacts/detour-navigation-2026-09-12`). This suite
predates the allocation-only rebuild; retained probe fingerprints are from that
run, not the final binaries. Navigation source was unchanged by that refinement.

### Allocation refinement and current-map cost

Initial detour 200/500-unit diagnostics: active-tick p95/p99 1.153/1.305 ms and
4.303/4.786 ms. The 500-unit p95 still failed the unchanged budget. Replaced
per-bucket allocations with contiguous linked entries and reused candidate/query
scratch buffers. Both complete 2,000-tick traces match before/after this refinement.
Final isolated active-tick p95/p99: **200 units 0.924/1.097 ms; 500 units
3.548/3.858 ms**. Logs/traces: `artifacts/detour-{,final-}{200,500}-2026-09-12.*`.
The 200-unit skirmish reaches winner0 at tick1363; the 500-unit skirmish remains
ongoing at tick2000. Whole-harness timing includes AI/command work and excludes
trace hash/write. These are the 32x24 map and development host, not representative
128x128/reference-hardware acceptance. Builds, capture and encoding were stopped
before measurement; no target or sample filter changed.

### Packaged crowd and preserved controls

The package uses the verified Release bridge and pinned Godot4.7.2/templates.
After the integrated build, the existing import/export commands were invoked
directly through `tools/common.ps1`; log `artifacts/detour-package-final-2026-09-12.log`.
The first helper import caught a missing GDScript type annotation; corrected
before export. No runtime error remains except the previously documented root
certificate-store diagnostic.

`./tools/capture.ps1 -Packaged -Crowd -Ticks 400 -Name packaged-crowd-2026-09-12`
passes real InputEvent selection, opposing swap, detour through a stationary
chain, immediate Stop and resume. Independent
`tools/verify_crowd_capture.py` checks all4,800 unit rows, all five canonical input
attempts, every swept segment/pair, swap at tick32, nine stationary Stop ticks
including the first application tick, and final exact chain arrival at tick113.
Its eight corruptions reject. The independent critic found that comparing Stop
only to its first post-application snapshot missed first-tick drift; the verifier
now uses the event-tick position and rejects a deliberate +1 displacement across
the whole Stop interval. Actual runtime evidence passes unchanged.

Normal crowd report: `artifacts/packaged-crowd-verified-2026-09-12.json`;
frame interval p95/p99 2.885/3.280 ms, bridge advance0.026/0.034 ms, resident peak
247,181,312 bytes at1920x1080 with twelve walkers. These are software interval and
bridge measurements, not full CPU frame or human/reference-hardware acceptance.
Root and critic inspected all normal screenshots. Sideways movement and final
position are visible, but overbright meshes/rings obscure close separation and
Stop feedback still appears at map origin. No production visual approval.

The `-Movie` crowd capture and independent verifier also pass all4,800 rows and
eight mutations. Swap occurs at31 rather than32 because these are separately
generated InputEvent streams; no equal-input/hash claim across recordings.
`artifacts/packaged-crowd-2026-09-12.mp4` is1600x900,60fps,1,201frames,20.016667s.
`artifacts/crowd-contact-2026-09-12.png` samples the first six seconds at2fps.
Movie timing includes encoding and is excluded from performance evidence.

Existing packaged movement and offline400tick controls/combat/restart tests pass:
`artifacts/packaged-detour-movement-verified-2026-09-12.json` and
`artifacts/packaged-detour-offline-2026-09-12.json`. Dedicated single-unit
movement retains184 oblique steps, three exact arrivals, nine stationary Stop
ticks and maximum integrated route excess0.018590%. No human input test or
production animation/deformation approval is implied.

## 2026-09-11 spatial broadphase preservation

`./tools/verify.ps1` passes integrated MSVC Debug/Release and 5/5 CTest per
configuration, 15 malformed replay and seven output-alias cases/configuration,
2,000-tick cross-configuration equality and ten repeat playbacks. Pinned engine,
templates and godot-cpp checks pass. Log: `artifacts/broadphase-build-2026-09-12.log`.
After adding exact boundary cases, the Debug spatial test was rebuilt/retested
(`artifacts/broadphase-boundary-debug-2026-09-12.log`); Release included these.
Spatial regressions exhaustively compare candidate coverage over 100 seeded
500-unit layouts, including current target positions and conservative sweeps.
Explicit cases cover map/query extremes, reversed insertion IDs, output clearing,
collision offsets +/-191/192 and acquisition offsets +/-1568.

Before editing, ran the Release headless executable for 2,000 ticks with
`--units-per-team 100` and `250`, retaining full traces/logs/source in
`artifacts/crowd-baseline-2026-09-12`. After builds/tests ended, repeated both
commands into `artifacts/broadphase-2026-09-12`. `tools/compare_traces.py` passes
all 2,000 hashes in each comparison. Baseline versus post-change p95/p99:
200 units 2.440/2.933 -> 0.965/1.532 ms; 500 units 15.259/16.373 -> 3.898/5.240 ms.
These are whole-harness active ticks on the 32x24 prototype map/development host,
including AI/command work and excluding trace hash/write. Both scenarios remain
ongoing at tick 2,000. No representative 128x128, crowd-progress, new packaged
runtime or reference-hardware acceptance follows from this isolated optimization.

Build and test instructions and measured results are added as working increments land. All commands run from C:\dev\voidfront in PowerShell. A compilation result proves only compilation. Headless simulation tests do not prove networking or visual quality. A screenshot does not prove input response or stable frame time.

Required validation: MSVC Debug/Release sim regressions and cross-config traces; Godot version/import check; C++ extension in packaged build; Blender skeleton/clips and actual running animation; screenshots inspected at game distance; independent deterministic and visual/playability critics. Future milestones add separate-process network impairment, complete AI matches and representative battle profiling.

Evidence goes in ignored artifacts/; durable results and commands go here and in PROGRESS.md. No shipping gates have passed yet.

## 2026-09-03 verified foundation

Reproduce from the project root:

```powershell
./tools/bootstrap.ps1
./tools/export_assets.ps1
./tools/verify.ps1
./tools/package.ps1
./tools/capture.ps1 -Packaged -Name packaged-smoke -Ticks 400
./tools/capture.ps1 -Packaged -Movie -Name packaged-animation -Ticks 400
```

`build.ps1` verifies pinned Godot version, executable/template hashes and godot-cpp revision before configuring CMake and MSVC. It normalizes duplicate PATH/Path keys from the desktop host and uses one MSBuild node, with compiler parallelism inside godot-cpp. Godot automation uses artifacts/godot-profile to preserve the user's editor settings; Windows templates are copied and hash-checked. Import/export exit codes AND script/resource errors are fatal. One precisely recognized sandbox diagnostic remains: `ERROR: Failed to read the root certificate store.` This run does not use runtime TLS; all other runtime errors are fatal to capture verification.

Godot observed: 4.7.2.stable.official.ed1daf0bf. Windows release template independently reports the same version. Compiler: MSVC 19.38.33145.0, VS2022 Professional tool directory 14.38.33130; SDK 10.0.26100.0. Blender 5.1.2 ec6e62d40fa9. Dependency rationale: official godot-cpp explicitly supports its 4.7 API target; a narrow RefCounted/OS profile avoids generating the entire engine API. See https://github.com/godotengine/godot-cpp/tree/05057de73de4b99f114d36c40d84ca46926c0e25 and https://docs.godotengine.org/en/4.7/tutorials/scripting/cpp/index.html.

### Determinism and replay

Integrated MSVC Debug and Release CTest: 1/1 executable passes in each configuration. Coverage includes canonical serialization/truncation/version bounds, invalid ownership/IDs/duplicates, command sequence/tick ordering, ridges and blocked goals, immediate stop, twelve-unit spacing, combat/AI and repeated replay. Independent critic's arrival-time dead-unit command admission defect was fixed and regressed.

`verify.ps1` also invokes distinct recording and playback processes in each configuration; replay playback consumes recorded canonical inputs and generates no AI. Both 2,000-tick traces match, plus ten repeated Release playback traces. Trace SHA256: B5FBB540C91632A5FDF71952A3E8C6B315526AC3C500FE5F7E171C2ACECFD1B1. Fifteen malformed saved replay fixtures are rejected per configuration, and a valid empty-input replay remains idle. `tools/compare_traces.py` reports the first differing trace line/tick. Evidence: artifacts/verification.log and artifacts/determinism/{Debug,Release}/record.vfr, record.trace, replay.trace. These are separate file-playback processes, **not communicating network peers**.

### Packaged runtime and art

artifacts/package/Voidfront.exe loads its adjacent PCK and Release C++ bridge. The final normal capture passes all assertions: click selects one, drag selects six, Move/Stop/AttackMove accepted, no stop drift, actual combat damage, five imported clips with idle/walk/attack/hit/death requests, and restart recreates initial state. 400-tick terminal hash b559cd93ea152fc0; scripted player loses. The movie run reaches the same hash and passes. This is programmatic input, not a manual playtest.

Artifacts: packaged-smoke.json, packaged-smoke-host.json, packaged-smoke-engine.log, packaged-smoke.png, packaged-smoke-battle.png. Screenshots are 1920x1080. packaged-animation.avi and MP4 have 1,202 frames at 60 FPS, 20.033 seconds, **1600x900**: Godot's movie writer uses the project's base viewport despite the requested window size. Do not call the movie native 1080p. animation-overview.png, walk-contact.png and combat-contact.png are extracted sequences used for actual visual inspection. Movie encoding took longer than real time; its frame timings are excluded from performance claims.

Blender validation: 15 joints, normalized skin weights, UV/normal attributes, five clips, 8,888 triangles and five surfaces. Source: art/cairn_walker.blend; reproducible generator/validator plus GLB. Imported animation and moving limbs/corpse poses are visible in recorded sequences. This does not establish production deformation, foot contact or transitions. Lighting, corpse visibility and outcome panel were improved after screenshot criticism. Final restart no longer logs GLES3 null-material errors after sharing cached presentation materials. No 2D raster assets were needed in this milestone; HUD is native controls/drawing.

### Measurements and limits

Development machine: Ryzen 7 3700X, RTX 2070 SUPER, 68,644,352,000 bytes physical RAM visible to Windows; not the reference target. Normal 12-unit package, requested 1920x1080 window: p95/p99 wall-clock frame intervals **17.075/17.503 ms**, bridge advance **0.046/0.084 ms**, peak resident working set **231,268,352 bytes**, sampled via Windows Process.PeakWorkingSet64. Frame intervals include vsync/scheduling; advance timings exclude snapshot extraction. Godot static allocator monitor returns zero in Release and is unavailable, not zero memory use. The frame p99 exceeds 16.67 ms; target is unchanged. CPU frame-time percentiles and input-to-response latency have not been measured.

Standalone active-tick preliminary Release results: 200 units p95/p99 314/638 us over 939 active ticks; 500 units 1132/1694 us over 1992 active ticks. Both use the prototype 32x24 map and may include concurrent-build noise. They do not meet the required 128x128 benchmark or establish large-battle rendering/crowd quality.

Independent reports: .voidfront-agent/review-simulation-2026-09-03.md and review-visual-2026-09-03.md. No independent shipping approval. Official SC2 screenshots could not be retrieved for direct side-by-side comparison; that evidence remains missing.

Not executed/implemented: real network exchange, latency/jitter/loss, complete economic AI or 1v1 matches, production-map performance, manual input responsiveness, dynamic-blocker/opposing-flow crowd suite, complete content, audio or production animation polish. No COMPLETE.md is justified.

## 2026-09-06 recovered network checkpoint

The earlier ledger above describes the foundation at its date. This run resumes saved dev commit 96e56a9 and preserves its implementation. Godot 4.7.2.stable.official.ed1daf0bf, matching template hashes and pinned godot-cpp revision passed the existing build guards.

### Replay evidence preservation

`./tools/verify.ps1` passes integrated MSVC Debug/Release builds and 2/2 CTest executables per configuration, fifteen malformed replay fixtures per configuration, 2,000-tick cross-configuration trace equality, and ten repeat playbacks. It now also runs `tools/verify_output_aliases.py`: seven Windows cases per configuration require nonzero exit, the expected alias diagnostic and preservation of original bytes (exact path, hard link and case variant for replay/record, plus case aliases of nonexistent output). A disposable pre-fix fixture demonstrated that replay/hardlink output was accepted. Fixed in 24b4842. Logs: `artifacts/output-aliases-before.log`, `artifacts/replay-alias-verification-2026-09-06.log`.

### Packaged local skirmish regression

`./tools/package.ps1` and `./tools/capture.ps1 -Packaged -Name packaged-network-regression -Ticks 400` pass. Current package remains `artifacts/package/Voidfront.exe`. Programmatic click/drag selection, Move/Stop/AttackMove, combat damage, no stop drift and restart pass; terminal hash remains b559cd93ea152fc0. Five clips are imported/requested. This is local offline gameplay, despite the capture filename; Godot networking is not attached. No new animation movie or manual playtest was run.

Primary and independent runtime critic actually inspected both current 1920x1080 screenshots. Overbright walker surfaces, crowded selection indicators, blockout terrain, incomplete animation evidence and ambiguous defeat wording remain open. No unexpected engine error was logged; only the recognized certificate-store diagnostic remains. Report: `.voidfront-agent/review-runtime-2026-09-06.md`. Logs: `artifacts/package-2026-09-06.log`, `artifacts/capture-2026-09-06.log`, `artifacts/packaged-network-regression{,-host}.json`, matching engine log and screenshots.

Observed normal twelve-unit frame interval p95/p99 3.036/3.611 ms, bridge advance 0.036/0.056 ms and sampled resident peak 235,040,768 bytes over 21.774 seconds. Unchanged client code and unnormalized presentation/scheduling conditions do not establish an optimization relative to the previous ~17 ms run. These are neither CPU-frame/input-latency measurements nor representative 128x128, 200/500-unit battle results; SPEC budgets remain unchanged.

### Separate-process UDP lockstep

Final command: `python tools/verify_network.py --out artifacts/network-verified-2026-09-06`. All eleven cases pass with distinct Windows peer processes and real UDP relaying. Current evidence: `artifacts/network-verified-2026-09-06/summary.json`, initial `run.json`, per-case reports/logs, canonical VFR2 records and traces; console log `artifacts/network-verified-2026-09-06.log`. UTC run interval is 2026-09-06 17:29:21 through 17:33:51. Binary SHA256 fingerprints are recorded for both configurations of peers/replayers.

| Case | Executed ticks per peer | Result |
| --- | ---: | --- |
| Debug/Debug and Release/Release clean | 1,000 | All hashes agree; 49.08/49.03 seconds including confirmation linger and replay work |
| Debug/Release, 80 ms RTT, 20 ms one-way jitter, 1% loss | 1,000 | 82/73 actual random drops by direction; all hashes agree; 143.52 seconds |
| Release/Debug, 160 ms RTT, 20 ms one-way jitter, 1% loss | 1,000 | 106/101 actual random drops; all hashes agree; 220.83 seconds |
| Forced terminal loss | 100 | Twelve Finish/FinishAck packets dropped across both directions; recovery succeeds |
| Withheld frame | 100 | Eleven copies of player 1 tick 25 withheld for 0.5 seconds; no packet indicating advancement beyond held tick |
| Lost tick ACK | 100 | Three tick-25 ACKs dropped; overtaking frame/retry recovery succeeds |
| Incompatible content and protocol | 0 | Both peers fail before advancement with incompatibility diagnostics |
| Injected desync and disconnect | 25 | Both peers stop with diagnostic; applied failure prefixes replay identically |

Every successful pair's recording replays in the opposite configuration. The four 1,000-tick configurations/impairment traces agree with the clean baseline and ten repeated Release playbacks; trace SHA256 `3cda78f81a85a1a9f45175d5566a5090db3216c1b7394b70ecb892fcbc68823e`. Three malformed VFR2 cases reject changed content, truncated content identity and trailing data. Full suite includes seeded random duplication/reordering and records actual relay delays; this is controlled loopback impairment, not a physical network benchmark.

The interrupted implementation initially failed this run because the Python relay treated Windows UDP `ConnectionResetError`/10054 notifications as fatal. The C++ peer already handled the corresponding notification. A fresh fifty-tick probe reproduced the harness failure; after the narrow relay repair all eleven probe and full cases pass. Reset handling is actually exercised (clean cases one notification; full negative cases up to 43 per direction) while authoritative progress timeout still rejects disconnects. Other socket errors remain fatal. Per-case failures now print immediately. Default output is a new timestamped directory under `artifacts/network/`; explicit `--out` must not exist. A rejected reuse preserved the prior summary hash (`artifacts/network-reuse-rejected-2026-09-06.log`). Pre-repair evidence in `artifacts/network/` and `artifacts/network-probe-2026-09-06` must not be substituted for the fresh final suite.

Independent network source and executed-evidence review: `.voidfront-agent/review-network-2026-09-06.md`. This accepts only the bounded transport/replay foundation. `stall_count` counts completed turns and `stall_ms` sums whole elapsed turns, including handling; neither is pure network-stall or input latency. The stop-and-wait harness has no real-time pacing and cannot sustain 20 Hz at 80/160 ms RTT (roughly 7/4.5 ticks per second including harness overhead). Next: scheduled input delay, a bounded pipeline, tick-tagged lagged checksums, measured 20 Hz/response behavior, and then two packaged clients. Complete economic games, 30-minute network soak, LAN/Internet transport, representative performance and all production/shipping gates remain open.

## 2026-09-06 scheduled pipeline and timer correction

Protocol 2 closes future commands without a future state hash. Peers sample AI from deterministic source state t and schedule its commands for t+2 in the verification suite; initial frames are empty. Input receipt acknowledgements and tick-tagged executed checksums are separate. Execution can proceed without an input ACK, but at most 16 states may remain beyond contiguous mutual checksum confirmation. All executed checksums must be confirmed before successful terminal exchange. Both negative and successful sessions retain only applied commands in VFR2 recordings. No transport clock enters sim/.

`./tools/verify.ps1` passed integrated MSVC Debug/Release builds and 2/2 CTest each, fifteen malformed legacy replay fixtures/configuration, seven output-alias preservation cases/configuration, 2,000-tick cross-configuration equality and ten repeated replays. Log: `artifacts/pipeline-build-fixed-2026-09-06.log`. Added simulation tests schedule AI at delays 1, 2 and 16, round-trip wire data, deliver reversed/duplicate frames, and compare every executed hash with an independent canonical-input Sim. The first new test failed because its reference used default seed 1 while Lockstep used 42; explicit seed 42 corrected the fixture. Subsequent peer-only Debug/Release builds and both CTest suites passed after final CLI/comment changes.

The first 50-tick, 14-case process probe passed protocol checks but exposed a pacing defect: approximately 16.00 Hz, clean tick p95 63.54 ms and 80 ms RTT generated-command p95 188.56/187.53 ms. Preserved evidence: `artifacts/pipeline-probe-2026-09-06/summary.json`. Added balanced process-scoped timeBeginPeriod(1)/timeEndPeriod(1) and absolute 50 ms scheduling; genuine missing-data stalls reset the schedule. Ordinary scheduler lateness may produce a shorter phase-correction interval; missed full slots do not cause unbounded catch-up. Timing remains outside the simulation. The corrected short probe (`artifacts/pipeline-probe-fixed-2026-09-06/summary.json`) passes all 14 cases and raw timing recomputation, but its 80 ms RTT first-command sample still reaches 152.00 ms. It is not final acceptance evidence.

Peer reports preserve raw tick deadlines, execution times, lateness, intervals and local command source/execution ticks, sequences and generation/application times. The verifier recomputes interval and command percentiles, scheduled tick mapping, elapsed rate, backlog bounds and confirmation count. Strict timing-target booleans are distinct from protocol success. Sparse tick-aligned AI commands omit human polling phase, client dispatch and rendering; the first command's measured delay includes initial frame warmup. None of these samples proves mouse-to-screen responsiveness.

### Packaged local regression

`./tools/package.ps1` and `./tools/capture.ps1 -Packaged -Name packaged-pipeline-regression -Ticks 400` pass. Current package is `artifacts/package/Voidfront.exe`. Selection, Move/Stop/AttackMove, no stop drift, combat, imported/requested five clips and restart pass with unchanged terminal hash `b559cd93ea152fc0`. Both 1920x1080 screenshots were inspected by primary; independent review is recorded separately. Existing overbright walkers, dense selection cues, blockout terrain and ambiguous Signal Lost defeat text remain. No new movie, animation transition validation or manual playtest occurred; the Godot client still runs offline only.

Current twelve-unit frame interval p95/p99: 17.006/17.412 ms; bridge advance p95/p99: 0.048/0.070 ms; sampled peak resident memory: 242,659,328 bytes. Frame p99 misses 16.67 ms. These are scheduling/vsync intervals, not CPU-frame or human input measurements and not representative battle performance. Evidence: `artifacts/packaged-pipeline-regression{,-host}.json`, screenshots and engine log, plus `artifacts/pipeline-{package,capture}-2026-09-06.log`. PCK SHA256 remains `4F0C729801EE6D86ABD9B1C52A56DDF6F6D9AEEEDC0058EB730778E633E17379`; packaged bridge SHA256 is `BA0B56C92F0C0BDF94BD97A9642F8ECFF3B7268D6B14C161CCA9F6140BBE5D9F`.

### Initial buffer readiness correction

The first complete isolated pipeline suite at `artifacts/pipeline-verified-2026-09-06/summary.json` passed all 15 protocol cases but measured 80 ms RTT command p95 163.7463/131.9515 ms. All twelve local command samples were retained: source tick 0 was the slow sample; the other player-0 samples were approximately 99-102 ms. Checkpoint `8e17ab9` preserves that functional increment and its explicit timing miss.

The peer now enters an explicit initial readiness phase: receive every remote initial empty frame and actual receipt ACKs for every local initial frame before sampling source-zero canonical input or starting its first pacing deadline. It keeps sending/retrying during setup and retains a progress timeout. Nonempty initial frames reject. Setup duration is separately visible as session_ready_ms/startup_duration_ms; command timestamps are neither reset nor filtered. The new verifier checks all command samples occur after readiness, requires source-zero/sequence-one input still present, and adds a withheld initial ACK case to prove the transition. Both final peer configurations build and their 2/2 CTest suites pass. This changes only the headless transport harness; the packaged local runtime evidence above remains applicable.

### Final isolated process evidence

`python tools/verify_network.py --ticks 1000 --jobs 1 --out artifacts/pipeline-ready-verified-2026-09-06` passes all **16 cases**. Final evidence is `artifacts/pipeline-ready-verified-2026-09-06/summary.json`, with per-case PIDs, actual relay impairments, reports, raw timing, applied VFR2 inputs and traces; console log is `artifacts/pipeline-ready-verified-2026-09-06.log`. Run interval: 2026-09-06 19:08:33 through 19:13:08 UTC. Network cases ran one at a time after builds and packaged capture ended. This is still controlled loopback, not physical-network/reference-hardware profiling.

| Case | Executed ticks each | Paced Hz, player 0/1 | Command p95 ms, player 0/1 | Actual random drops, direction 0/1 |
|---|---:|---|---|---|
| Debug clean | 1,000 | 19.99937 / 19.99941 | 102.082 / 102.443 | 0 / 0 |
| Release clean | 1,000 | 19.99986 / 19.99988 | 101.709 / 102.188 | 0 / 0 |
| Mixed, 80 ms RTT, +/-20 ms one-way jitter, 1% loss | 1,000 | 19.99472 / 19.99979 | 102.558 / 101.880 | 116 / 106 |
| Mixed, 160 ms RTT, +/-20 ms one-way jitter, 1% loss | 1,000 | 19.75528 / 19.76406 | 101.414 / 130.312 | 197 / 202 |

Each peer supplies twelve sparse, tick-aligned canonical AI command samples, including source tick zero. At 80 ms RTT the measured generated-command p95 meets 150 ms; startup is separately 130.949/147.050 ms. At 160 ms, startup is 256.089/271.509 ms and missing-data stalls total 503/487 ms. The 160 ms rate remains below 20 Hz with a two-tick input delay. Strict at-least-20-Hz booleans remain false even in the nearly-20-Hz clean cases; no tolerance was silently substituted for the target. This accepts a bounded timing improvement, not the full human/network response gate. An 80 ms phase-correction interval reached 18.560 ms after scheduler lateness; no claim that every interval is 50 ms or that all response jitter is solved.

The four 1,000-tick traces and ten repeated playbacks agree, SHA256 `b4aac2b20ec6ec7ae028341a6488abbd00938e62a3e00b3d6f0c19561a8d0776`. Every positive peer recording replays in the opposite build configuration. Three malformed VFR2 fixtures still reject. Build fingerprints in the summary identify all four peer/replayer binaries.

Fault evidence: terminal loss drops twelve Finish/FinishAck packets; withheld frame drops thirteen copies and observes no executed state beyond 25 during the hold; lost frame ACK drops three copies and the relay observes state 26 before releasing the held ACK. Withheld initial ACK drops fourteen copies, delaying that peer's readiness beyond 500 ms without any gameplay frame/checksum from it before readiness. Withheld checksum drops twenty-seven copies and exercises the exact 16-tick lag limit with 312/311 ms stalls; lost checksum ACK drops three copies and recovers. Content/protocol/input-delay mismatches reject at zero. Injected desync stops at applied prefixes 25/27, final-state desync at 100/100, and disconnect at 27/25; all nonzero prefixes independently replay and common prefixes agree. Final-state desync cannot be reported as successful completion.

Independent reviews: `.voidfront-agent/review-pipeline-2026-09-06.md` and `.voidfront-agent/review-runtime-pipeline-2026-09-06.md`. These cover actual source/evidence and local screenshots, not shipping approval. Next: test a larger agreed delay for 160 ms RTT against an identically delayed clean baseline while retaining the 80 ms latency evidence; then a reusable nonblocking session and two packaged clients with explicit readiness/stall/disconnect/outcome UI and actual human-input measurements. Any-angle movement, complete economy/AI/matches, 30-minute networking, production content and representative performance remain mandatory. No COMPLETE.md.

Final incremental pin/build/test evidence: artifacts/pipeline-readiness-build-2026-09-06.log records the final Godot version guard, both peer targets and 2/2 CTest per configuration. This post-suite log capture made no source changes or recompilation; its binaries retain the final suite fingerprints.

## 2026-09-07 nonblocking session and matched delay study

`./tools/verify.ps1` passes integrated MSVC Debug/Release builds and **3/3 CTest**
per configuration, fifteen malformed legacy replays and seven output-alias cases
per configuration, 2,000-tick cross-configuration equality and ten repeated
playbacks. Evidence: `artifacts/session-build-2026-09-07.log`. Godot
4.7.2.stable.official.ed1daf0bf, matching template hashes and the recorded
godot-cpp SHA pass the existing guards. No simulation, client, art or tool pins
changed. Compilation is not gameplay evidence.

The new direct Session API CTest passed in 3.84 seconds Debug and 3.79 seconds
Release. It tests caller-provided empty/custom canonical input against a separately
authored Move/Hold schedule and serialized applied-frame replay in a plain Sim;
exactly-once eligible source sampling; at most one tick per overdue poll; rejected
ownership/player and provider exceptions without authoritative advancement;
exclusive socket binding and immediate reuse after cancel/error/completion or
destruction; terminal idempotence; and retained applied frames when a checksum
error follows advancement within the same poll. These are paired sessions in one
test process, not separate-process networking evidence or a poll-time benchmark.

The CLI now uses `vf::net::Session` for transport and retains its evidence files,
AI provider, scoped Windows timer resolution and Sleep(1) loop. The library
exposes read-only simulation/statistics and explicit lifecycle states. It drains
at most 256 datagrams and advances at most one tick per poll, without sleeping or
waiting for transport. Provider/simulation work and OS scheduling remain outside
any wall-time guarantee. The Godot client is still offline; no new packaged
playtest, screenshots, animation, input-to-display or frame-time capture was run.
Prior presentation evidence remains dated evidence, not a fresh verification.

### Complete command timing coverage

`verify_network.py` now matches every command timing event's execution tick and
sequence to every applied local command in its VFR2 recording, including failed
prefixes. This closes the independent reviewer's gap where internally consistent
timing arrays could omit a later command. `artifacts/command-coverage-regression-2026-09-07.log`
checks all 32 prior peer recordings and rejects deliberately omitted, duplicated,
reordered and wrong-sequence timing events. The twelve frozen baseline recordings
also pass (`artifacts/delay-baseline-coverage-2026-09-07.log`). Timing begins after
the command provider returns; original input queue residence, provider cost,
human polling phase and presentation are unmeasured.

### Pre-extraction control study

After the clean baseline build/test completed, its four peer/replayer executables
were copied to `artifacts/session-baseline-binaries-2026-09-07`. Then
`python tools/verify_network.py --suite delay-study --ticks 1000 --build artifacts/session-baseline-binaries-2026-09-07 --out artifacts/delay-baseline-2026-09-07`
ran six isolated profiles. All passed; no build/capture ran concurrently. Each
impaired case has a clean control with the same input delay and player/build
assignment. The suite checks every same-delay trace, opposite-build recording
playback and ten repeated replays per delay. Different delays deliberately have
different canonical streams and are not compared for hash equality.

| Profile | Input delay | Paced Hz, player 0/1 | Missing-data stall ms, player 0/1 | Generated-command p95 ms, player 0/1 |
|---|---:|---|---|---|
| Mixed clean, 80 ms control | 2 | 19.99935 / 19.99934 | 0 / 0 | 101.855 / 101.672 |
| Mixed 80 ms RTT | 2 | 19.99757 / 19.99673 | 4 / 2 | 101.685 / 101.437 |
| Mixed clean, 160 ms control | 2 | 19.99670 / 19.99755 | 0 / 0 | 101.394 / 112.573 |
| Mixed 160 ms RTT | 2 | 18.81376 / 18.81937 | 2293 / 2227 | 133.318 / 103.138 |
| Mixed clean, 160 ms control | 4 | 19.99924 / 19.99971 | 0 / 0 | 201.739 / 201.173 |
| Mixed 160 ms RTT | 4 | 19.99957 / 19.99962 | 0 / 0 | 201.323 / 201.801 |

Impaired cases use +/-20 ms one-way jitter and 1% loss, with 231/405/403 total
random drops in the 80 ms/two-tick 160 ms/four-tick 160 ms cases. Four-tick startup
at 160 ms is 287.163/273.252 ms, separately retained. Four ticks improved observed
pacing at the cost of about 100 ms more scheduled response. This is an explicit
configuration experiment; defaults remain two ticks, both peers must agree, and
there is no automatic latency-based negotiation. Strict at-least-20-Hz assessments
remain false; no target was weakened. Sparse tick-aligned twelve-unit skirmish
commands do not establish human response, physical-network performance, complete
matches or a 30-minute soak.

Baseline trace SHA256 by input delay: two ticks
`b4aac2b20ec6ec7ae028341a6488abbd00938e62a3e00b3d6f0c19561a8d0776`;
four ticks `db91bcbf2beb5bb497c2b4f21c0175bbf7a1e206da3619cb0a6697cd4d324734`.
Reports, raw timing, PIDs, actual relay impairments and executable fingerprints
are in `artifacts/delay-baseline-2026-09-07/summary.json` and its case folders.

### Final extracted-session process regression

`python tools/verify_network.py --ticks 1000 --jobs 1 --out artifacts/session-verified-2026-09-07`
passes all **22 cases** from 2026-09-07 15:04:59 through 15:13:16 UTC. Evidence:
`artifacts/session-verified-2026-09-07/summary.json`, its per-case reports/recordings/
traces and `artifacts/session-verified-2026-09-07.log`. All eight ordinary profiles
execute 1,000 ticks per peer; bounded fault fixtures run shorter prefixes. No
build, API test or packaged capture overlaps these isolated network cases.

| Profile | Input delay | Paced Hz, player 0/1 | Missing-data stall ms, player 0/1 | Generated-command p95 ms, player 0/1 |
|---|---:|---|---|---|
| Mixed clean, 80 ms control | 2 | 19.99983 / 19.99982 | 0 / 0 | 101.793 / 101.201 |
| Mixed 80 ms RTT | 2 | 19.99569 / 19.99488 | 7 / 8 | 101.490 / 101.364 |
| Mixed clean, 160 ms control | 2 | 19.99956 / 19.99966 | 0 / 0 | 101.709 / 102.151 |
| Mixed 160 ms RTT | 2 | 19.73730 / 19.73503 | 547 / 553 | 104.331 / 104.502 |
| Mixed clean, 160 ms control | 4 | 19.99938 / 19.99962 | 0 / 0 | 201.554 / 202.245 |
| Mixed 160 ms RTT | 4 | 19.99954 / 19.99935 | 0 / 0 | 201.292 / 201.416 |

Debug/Debug and Release/Release clean profiles also pass, with no stalls and
approximately 19.9995/19.9996 Hz. Every ordinary peer has twelve applied-command
timing samples, all matched to the recording. The three impaired profiles incur
231, 398 and 397 actual random drops respectively. Startup is 149.851/138.256 ms
at 80 ms and 271.734/279.101 ms at four-tick 160 ms. Complete raw metrics and
same-delay/build control deltas are retained. At 80 ms, generated-command p95 is
below 150 ms; every strict at-least-20-Hz assessment remains false. Four ticks
again remove observed missing-data stalls for this 160 ms run at the cost of
about 100 ms more command delay. Different OS/packet scheduling between runs
prevents attributing baseline-versus-extraction timing variation to an optimization.

Both delay trace SHA256 values exactly match the pre-extraction study above.
Every positive recording replays in the opposite configuration; ten repeat
playbacks pass for each delay, and three malformed VFR2 fixtures reject. The
verifier checks full command timing coverage on all 44 peer recordings, including
failed zero/nonzero prefixes. Current executable fingerprints are recorded in
the summary; no binaries were rebuilt after this suite started.

Faults preserve the existing behavior: terminal loss drops twelve Finish/FinishAck
packets; withheld input blocks execution beyond its tick; lost input ACK still
allows execution before its release; withheld startup ACK blocks that peer's
canonical input until readiness. Withheld checksums hit exactly the 16-state
verification cap at both delays (350/350 ms stalls at two ticks; 353/353 ms at
four ticks). Lost checksum ACKs recover. Protocol/content/input-delay mismatches
reject at zero; desync retains 25/27-tick applied prefixes, final-state desync
retains 100/100 and cannot report completion. Disconnect ends at 27/25 ticks with
delay two and 29/25 with delay four, respecting scheduled-input bounds. Every
nonzero failed prefix independently replays and common peer prefixes agree.

The reviewer independently audited all 44 reports/recordings, all 288 applied
local command events, raw timing calculations, repeats, failure prefixes, four
current executable fingerprints and both frozen-baseline hashes. The held-startup-ACK
case retains a 529.120 ms command p95 on the already-ready counterpart: readiness
is local buffer readiness, not a simultaneous start, and the fault sample is
neither filtered nor claimed to meet ordinary response targets.

Independent source/evidence review: `.voidfront-agent/review-session-2026-09-07.md`.
This is acceptance of the bounded session extraction and retained protocol/replay
behavior only. Godot networking, actual input-to-execution/display measurements,
strict pacing, LAN/Internet, complete economic matches, 30-minute soak, any-angle
pathfinding, production presentation and representative performance/shipping
remain open. No fresh runtime/visual approval or COMPLETE.md is justified.

## 2026-09-07 packaged loopback client integration

This entry supersedes the earlier offline-only client status. The bridge now owns
a nonblocking Session; the Godot client queues canonical commands for its selected
player and interpolates authoritative snapshots. Normal offline play keeps its
original command path. A network session has explicit handshake, buffer readiness,
running, stalled, final confirmation, complete and error states. Active shared
matches reject local restart; terminal R returns that window to offline play.

Reproduction:

```powershell
./tools/verify.ps1
. ./tools/common.ps1
Invoke-ProjectGodot @('--headless','--path',"$Repo/client",'--script','res://bridge_network_test.gd')
./tools/package.ps1
python tools/verify_client_network.py
./tools/capture.ps1 -Packaged -Name packaged-client-offline-regression -Ticks 400
```

Integrated MSVC Debug and Release each pass 3/3 CTest, legacy malformed replay
and output-alias preservation checks, cross-configuration 2,000-tick equality and
ten repeat playbacks. Log: `artifacts/client-network-build-2026-09-07.log`.
Pinned engine/templates/godot-cpp checks pass. Time is added to the narrow bridge
API profile to share Godot's exact microsecond clock with event ingress.

The direct Godot bridge regression passes with the Debug extension:
`artifacts/bridge-api-2026-09-07.log`. It rejects invalid player, pre-ready input,
enemy/unknown unit, invalid order/destination, queue slot 65 and unschedulable tail
input. All 64 accepted queue slots execute with consecutive identities; both
bridge states agree. Terminal rejection, socket reuse and offline reset/step
also pass. This is a same-process adapter test, distinct from packaged UDP proof.
Queue capacity is 64; replay evidence is capped at 100,000 commands/64 MiB.
Exceeding replay storage fails visibly with incomplete-evidence status. The client
keeps normal-play transition history bounded and only collects per-event/render
telemetry in network smoke mode.

The package harness launches two rendered Windows processes through a bounded
loopback UDP relay, retains PIDs/binary fingerprints/actual packet losses and
checks every tick hash plus every applied recording in both build configurations.
Every original accepted event is joined by identity to queue timing, canonical
recording, executed input and post-draw observation, including failure prefixes.
Ten repeated Release playbacks of the new clean recording also run. The harness
rejects reused evidence directories and unexpected runtime errors. Zero-tick
failure headers are validated but not replayed: the VFR2 reader intentionally
requires a nonzero applied prefix.

Synthetic F2, right-click Move, S Stop and A+click AttackMove run through
Input.parse_input_event. Timing starts at `_input`, before unhandled dispatch and
queuing; it excludes physical input and the OS-to-Godot event queue. `executed_usec`
is the first bridge observation after Session.poll returns, including poll and
provider cost. Display timing observes frame_post_draw after the first positive
snapshot interpolation; it is software rendering evidence, not monitor photons.
Feedback timing observes the order ring; Stop still places that ring at the map
origin, so useful unit-local stop acknowledgement is not established. Only three
orders per peer/profile are sampled. No sample is removed or retried to improve
latency. Human responsiveness, strict pacing, representative battle performance,
LAN/Internet, 30-minute soak and full RTS content remain unaccepted.

The first full harness attempt is preserved at
`artifacts/client-network-verified-2026-09-07`: four positive cases passed before
an overly strict mismatch assertion failed. Actual mismatch reports show one
peer rejecting incompatible input delay at tick zero and the other timing out
in handshake at zero after the rejecting peer closed. The corrected assertion
requires both zero-prefix errors and at least one exact incompatibility diagnostic;
it accepts that asymmetric handshake timeout without claiming both peers received
the mismatch. No simulation or transport rule was weakened.

### Final packaged evidence

`python tools/verify_client_network.py --out artifacts/client-network-final-2026-09-07`
passes **6/6 cases**, 2026-09-07 19:46:16 through 19:47:50 UTC, followed by ten
clean-recording repeats. All four positive pairs confirm 240 ticks; mismatch
fails at zero (both peers receive incompatibility in this final run), and the
disconnect retains 52/51-tick prefixes after the relay cuts communication.
Every common prefix agrees; twenty nonzero Debug/Release replay traces match.
All twelve recordings and 28 applied local commands have complete identity and
timing coverage. Evidence: that folder's `summary.json`, per-peer JSON/VFR/log/PNG,
per-case `verification.json` and `artifacts/client-network-final-2026-09-07.log`.

| Profile | Delay ticks | Event to observed execution p95 ms, player 0/1 | Event to first rendered state p95 ms, player 0/1 | Ring feedback p95 ms, player 0/1 |
| --- | ---: | --- | --- | --- |
| Clean | 2 | 133.957 / 133.871 | 166.652 / 166.736 | 16.555 / 16.577 |
| 80 ms RTT, 20 ms jitter, 1% loss | 2 | 133.749 / 133.874 | 166.673 / 166.654 | 16.604 / 16.599 |
| 160 ms RTT, 20 ms jitter, 1% loss | 4 | 250.795 / 234.510 | 283.503 / 266.842 | 16.591 / 16.541 |

Only three orders per peer/profile: these nearest-rank p95 values are sample
maxima, not stable population estimates. Actual random drops are 54/76 at
80/160 ms; withheld-frame fixture drops thirteen copies over 0.6 seconds and
exposes stalled state without advancing past the missing turn. Disconnect drops
1,206 packets. Paced rates at 80 ms are 19.873/19.928 Hz with 66/33 ms stalls;
strict 20 Hz is unmet. There is no matched clean four-tick client control, so this
run makes no comparative delay optimization claim. All samples remain retained.

Additional `--case clean --ticks 1000 --out artifacts/client-network-combat-2026-09-07`
passes: both packages confirm 1,000 ticks, both recordings replay in Debug and
Release, and ten repeats match. Both report winner 1; actual terminal screenshots
show defeat for player 0 and victory for player 1. This demonstrates a scripted
combat skirmish outcome, not an economic RTS match, balance or a 30-minute soak.
Session completion still waits for the configured tick cap/confirmation after
combat victory. Network terminal R was source-reviewed and bridge reset tested;
the packaged network-to-offline R input path has not been exercised.

Packaged offline capture passes all existing assertions and unchanged hash
`b559cd93ea152fc0`, including click/drag/move/stop/combat/restart and imported clip
requests. Logs: `artifacts/client-offline-capture-2026-09-07.log`,
`artifacts/packaged-client-offline-regression{,-host}.json` and matching PNGs.
Frame interval p95/p99 is 16.871/17.243 ms; bridge advance 0.044/0.065 ms; sampled
peak resident memory 242,016,256 bytes. Twelve units at 1920x1080 on the existing
development host; frame p99 still misses 16.67 ms. Network captures use 1280x720
with two rendered processes; neither capture establishes representative hardware
or large-battle budgets. No new movie or manual playtest was performed.

Primary and independent critic inspected actual final network active/error/outcome
and offline screenshots. Lifecycle/role/outcome text is readable. Overbright
walkers/rings, narrow queued formations, blockout terrain, ambiguous defeat wording
and production presentation debt remain. Independent review:
`.voidfront-agent/review-client-network-2026-09-07.md`. Same-poll post-advance
desync recording is covered in the underlying Session API but still lacks a
Godot adapter fault fixture. No shipping acceptance or COMPLETE.md is justified.

## 2026-09-07 bounded any-angle movement (bounded increment verified)

`./tools/verify.ps1` passed integrated MSVC Debug/Release **4/4 CTest** each,
15 malformed replay and seven output-alias cases/configuration, 2,000-tick
cross-configuration hashes and ten repeat playbacks. Evidence:
`artifacts/any-angle-build-fixed-2026-09-07.log`. Godot 4.7.2, template hashes
and godot-cpp pin remain verified. The initial build failed on a probe/test API
mismatch; retained in `artifacts/any-angle-build-2026-09-07.log`.

Independent review derived a valid tangent route that component truncation could
permanently stop: (3968,3920) to (4570,1835). The corrected integrator considers
neighboring integer samples with stable error ordering, bounded speed, strict
waypoint progress and full swept clearance. The simulation regression covers
this fixture and off-center arrival, direct non-axis/non-45-degree travel,
obstacle routes, instant Stop and live retarget. A natural two-unit combat fixture
also verifies attack-move resumes after firing: clearing a route now invalidates
its cache key. That additional test passes Debug/Release in
`artifacts/any-angle-resume-test-2026-09-07.log`. The previous unproven speed-loss
comment was removed. Candidate sampling over deltas [0,500]^2 observed a minimum
full-step length 30.610456 versus nominal32; this limited calculation is not a
global uniform-speed bound. Final short arrival steps and collision waits differ.

`python tools/verify_navigation.py --out artifacts/navigation-verified-2026-09-07`
passes **51 fixtures x10 runs in each configuration**, with byte-identical route
JSON and zero observed worst/mean route-length excess against the independent
Euclidean reference. Predeclared tolerance is 1% plus two coordinate units;
contract: `.voidfront-agent/navigation-contract.md`. The oracle uses a different
candidate superset and exact rational edge-event/midpoint collision, cross-checked
with slabs on 4,000 random segments plus fixture pairs. Analytic open, box,
long-detour, passage and unreachable cases validate it separately. Inputs,
per-fixture results, raw routes and binary hashes are retained in that directory.
This is bounded axis-aligned rectangle geometry: the angled fixture is a staircase,
the capacity fixture uses64 duplicate boxes, and the 1024 exposed-vertex cap is
not stress-tested. No dynamic/crowd, arbitrary polygon or performance acceptance.

Simulation compatibility version2 rejects older movement recordings. VFC wire1
is unchanged; navigation sources join the automatic VFR2/network content hash.
Old recorded hashes are intentionally not expected to match changed movement.

### Separate-process regression after movement changes

`python tools/verify_network.py --ticks 1000 --jobs 1 --out artifacts/any-angle-network-2026-09-07`
passes all 22 cases, 20:09:28-20:17:47 UTC. Eight ordinary pairs execute1,000 ticks;
all fault, content/protocol, input-delay, missing-frame/checksum/ACK, terminal,
desync and disconnect cases retain expected behavior. All44 VFR2 recordings,
436 applied local-command timing identities and38 nonzero replay traces were
independently reviewed. Common prefixes agree, ten repeats per delay match, and
four current peer/headless binary fingerprints match the summary. Delay2 trace
SHA256774f5fff200d480c75dffe38ad9866f372df995218be0623f71396bd0faa37fe;
delay 4 a923285a4ced2818b59321803405b4c5264644bbeb53197c8037f8d2fd2d3bc8.

At 80 ms RTT with 20 ms jitter/1% loss, generated command p95=101.468/100.993 ms,
paced rate19.97374/19.98119 Hz and231 random drops. At 160 ms delay 2,
p95=157.013/166.737 ms and19.06791/19.06941 Hz. Delay4 reaches
19.99952/19.99956 Hz with 201.091/201.406 ms p95 and400 random drops.
Matched controls remain in the same report; no pacing tolerance, sample filtering,
default-delay change or optimization claim was introduced. CLI timing excludes
original human input/queue/display and does not establish the full response gate.
Builds, package capture and benchmarks did not overlap this suite.

### Packaged exact movement and recording

Rebuilt pinned package with `./tools/package.ps1`. Normal command:
`./tools/capture.ps1 -Packaged -Movement -Ticks 400 -Name packaged-movement-2026-09-07`.
The new fixture uses actual InputEvents and the production order conversion,
disables only enemy AI for this fixture, and retains six canonical order attempts
plus all400 unit-position rows. Independent
`python tools/verify_movement_capture.py artifacts/packaged-movement-2026-09-07.json --out artifacts/packaged-movement-verified-2026-09-07.json`
checks complete data, every swept segment with the separate midpoint oracle,
maximum speed32,184 non-axis/non-45-degree steps, instant Stop and nine stationary
ticks, real movement before Stop/live retarget, actual ridge crossing and exact
arrival at all three completed legs. Actual integrated path-length excess is
0.018590% direct,0.013368% detour and0.013346% retarget. This includes stepping
variation, separately from the static graph's zero observed error. Arrival ticks
are76,170,219. This is one scripted walker, not crowd or human play acceptance.

Independent verifier review initially found weak assertions allowing omitted
coordinates and fake Stop/detour evidence. Corrected checks now reject all 25
adversarial cases; log `artifacts/movement-verifier-review-2026-09-07.log` records
the source/report hashes and results. Source review also caught the two simulation
regressions described above, both now covered by passing C++ tests.

`-Movie -Name packaged-movement-movie-2026-09-07` passes the same400-row verification.
Canonical event ticks differ by one from normal capture due frame/input dispatch;
spatial routes and their lengths agree. No identical-stream claim across these
separate input recordings. Converted movie:
`artifacts/packaged-movement-2026-09-07.mp4`,1600x900,60 fps,1201 frames,20.016667s.
Primary and independent reviewer inspected actual ridge/detour PNGs and the
12-frame,1 fps extracted contact `artifacts/movement-contact-2026-09-07.png`.
Oblique departure and ridge/retarget progression are visible, with no obvious
teleport in sampled frames. Detailed deformation, temporal smoothness and manual
responsiveness remain unverified; movie timings are encoding-distorted.

Normal movement frame p95/p99=16.997/17.369 ms, bridge advance0.027/0.031 ms,
resident peak238,157,824bytes. Existing offline400 tick capture
`artifacts/packaged-any-angle-offline.json` passes click/drag/groupMove/Stop/
AttackMove/combat/clip requests/restart; changed hash f2870e230c766422 and winner-1
at 400. Offline frame17.071/17.443 ms, bridge0.040/0.055 ms, resident235,126,784bytes.
Both normal captures use1920x1080 on the recorded development machine and twelve
walkers (only one moving in the dedicated fixture). Framep99 still misses16.67 ms;
no reference-hardware or representative-battle performance acceptance.

### Packaged networking and scale diagnostics

`python tools/verify_client_network.py --out artifacts/any-angle-client-network-2026-09-07`
passes6/6 cases: four positive240 tick pairs, zero-tick mismatched-delay rejection,
and replayable52/52 tick disconnect prefixes. All ten clean repeats pass. At 80 ms
RTT, event-to-observed-execution p95=133.781/133.861 ms and first-render
166.824/166.708 ms; at 160 ms withdelay 4,234.258/233.869 ms execution and
266.826/266.782 ms render. Only three synthetic inputs/player/profile; full human
latency and pacing gates remain open. A separate `--case clean --ticks 1000 --out
artifacts/any-angle-client-combat-2026-09-07` passes confirmed1,000 ticks and ten
repeats, with winner1 reported by both clients. Actual outcome screenshots were
inspected: player0 defeat, player1 victory, both complete/confirmed1000. Across
the two suites, all 14 recordings retain Debug/Release replay equality and common
prefix agreement; five current package/replayer fingerprints match their reports.
This is a scripted combat skirmish, not a complete economy/AI RTS match or soak.

After builds, capture, encoding and network sessions ended, ran the Release
headless executable for2,000 ticks with `--units-per-team 100` and250. Current
32x24-map diagnostics: **200 units p95/p99=2.465/2.704 ms;500 units=15.740/16.815 ms**.
Logs: `artifacts/any-angle-{200,500}unit-2026-09-07.log`; traces retained alongside.
Both runs remain winner-1 at2,000 ticks. These are whole-harness active-tick timings
including AI/command work, excluding trace hash/write, not isolated pathfinding
or representative128x128 measurements. The500 unit case already exceeds the4/8 ms
simulation budgets on this smaller map. Conservative waiting and repeated unit
collision scans are unfinished scale/crowd work; neither no-lock nor performance
acceptance is supported. Next: spatial broadphase and deterministically bounded
collision/replanning work with explicit crowd progress regressions, then genuine
128x128 group-order/replan benchmarks. Do not lower the budgets.

Independent final review: `.voidfront-agent/review-movement-2026-09-07.md` accepts
only the bounded any-angle/static-route and transport preservation increment.
Production art/audio/UI, true angled terrain, dynamic blockers/streams/chokes,
full economy/technology/fog/AI, LAN/Internet,30-minute matches, manual controls,
reference hardware, balance and shipping gates remain open. No COMPLETE.md.
