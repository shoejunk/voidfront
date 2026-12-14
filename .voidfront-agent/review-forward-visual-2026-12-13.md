# Independent replay and selection review, 2026-12-13

Files are under `artifacts/forward-2026-12-13/visual`. The Windows
baseline is the Dec 12 ranks export. The 50-Strider recording uses
the original simultaneous orders. The separate inspection test uses
the 40-Strider recording where the second player starts two ticks
later. For each replay, the new copy changes only the eight content
bytes, preserving initial setup, order payloads and timing.

## Choke passage

The old executable's two camera views each match the full Debug and
Release traces for 4,000 ticks, hash `79cf71db7953b296`. Only 33 of
50 arrive. Strider 23 waits through ticks 392–4,000 at (16342,15742).
The final frame still shows two opposing colors pressed against the
north end of the opening while the south end is empty. The central
blot on the minimap barely resolves the blocked teams.

The 50-unit check on `artifacts/forward-windows-2026-12-13` uses
content `1f9d798f42cc7798`. Both exports ran the first 1,200 ticks
from the player 1 viewpoint at fixed 20 FPS for the movies. The
native readers agree with their respective exported traces. I checked
the recorded HUD against frame indices 840, 910, 1,040 and 1,199 in
both. The comparison `after-crossing.mp4` uses those native 1600×900
movie frames cropped around the same minimap click and camera. The
first hash difference is tick 911. At 930 a cyan Strider emerges on
the right in the new movie. By 1,060 both teams spread apart. The
center is clear at 1,180 while the old knot persists.

The original attempt at the revised first viewpoint exited successfully
at the process level but stopped recording after 144 ticks without a
final report. There was no engine error in the log. The cause is open.
I excluded that run. `after-second-full-p0` and `after-full-p1` are
the full reads. Both match the movie prefix and both Debug and Release
viewer-mode traces through 4,000 ticks at final hash `6b39ee73b90ffaf0`.

The clearance is slow enough to read as a broken order for half a
minute. `waiting.py` counts stationary ticks while still short of
the original destination and checks them against the native maximum
for each actor. Ten walkers wait at least 400 consecutive ticks apiece.
Strider 23 waits 520 ticks at the same point before stepping on 912.
Strider 22 stays at (16316,15450) for 624 ticks, from 422 through
1,045, or 31.2 seconds. All 50 reach their intended slots by 1,517.
See `after-wait.json` and `after-50.csv`.

## Inspection method

The isolated, SHA-checked Godot 4.7.2 runner loads the exported PCK
with the accompanying Release bridge. It sends rounded window clicks
through the viewport at height 1.05, on friendly walkers in the center
region. It checks the resulting selection, ring, bar and replay hash.
The sweep covers eleven paused ticks from 450 to 800 in each viewpoint.
A hit means the 24×4 bar grown by two logical pixels includes a center
projected at 0.775, 0.93 or 1.05 on at least one walker. This metric
samples the roof and chassis and misses other parts of the meshes.

One 720p baseline pass for the second player advanced instead of
staying paused. Its 206 samples are excluded. `before-repeat-0-1280x720-p1`
contains the 161 samples at the requested ticks. Timing and geometry
must match before comparing counts. This is verified by `score.py`.
The baseline records 24 hits among 319 clicks at 720p, 25 at 1080p.

On the old bridge, an initial tip above the roof improved the 1080p
count by only one. Tracking 14 for 150 consecutive ticks found five
remaining hits at 523–527. After feedback, moving the tip beside the
roof at height 0.93 reduced these to a single earlier hit at 516.
The dry renders are retained as `dry-review.json` and `side-review.json`.

## Final exported HUD

The 40-unit traces agree at all 4,000 ticks across revisions. Every
accepted probe frame matches native Release playback. The final PCK
retains the same projected geometry, selection results and visible
rings as the baseline. At each resolution 25 samples receive a leader.
All sampled center points are at least six logical pixels from the
leader centerline. The stroke is four pixels wide and the tip radius
is 3.25. These checks use the engine's projected endpoints and bar
rectangles. They do not measure full pixel coverage or visibility of
every foot and shoulder.

| Probe | Previous hits | Final hits |
| --- | ---: | ---: |
| 1280×720, 319 clicks | 24 | 5 |
| 1920×1080, 319 clicks | 25 | 5 |
| 14, ticks 450–599, 1080p | 13 | 1 |
| 23, every fifth tick 480–850, 1080p | 0 | 0 |

The five remaining broad hits in both windows are 5 over 4 at 450,
480 and 520, 38 over 33 and 39 over 37 at 450. None were introduced
by this change. Four involve the bar proper. In the continuous 14
probe the remaining hit is over 30 at tick 516.

I inspected frames from `after-hud.mp4`. The dark endpoint makes the
short white line easier to follow to the middle cyan walker at tick
520 while 11's roof is visible again. At 720p the bar sits just above
a second cyan body and the ring is partly hidden, which still makes
ownership ambiguous. In `hud-contact.png`, the first three rows show
515–529 and the last row shows 539–543. At 540–542 the owner's roof
stays fixed. The bar jumps 44.96 logical pixels left and down, then
32.50 back toward the center in one frame. The baseline's largest
jump over 150 frames was 21. See `after-review.json` for the tradeoff.

Try retaining a valid side placement until the crowd clears.
`alternatives.py` rechecks the captured geometry. The same offset
(-30,0) from 14's projected center at height 0.93 fits every tick
from 518 through 550, including the leader's bounding rectangle.
A shorter fallback with offsets (-24,-12) for 14 at 516, (-24,-18)
for 38 and (24,-18) for 39 at 450 also fits. These are geometry
predictions. Test readability, seek and restart behavior in-engine
before adopting persistent placement.

The independent targeting issue persists. Clicking 11 at tick 520
selects 9 at 720p. `after-rounded.json` maps logical (795.837,504.373)
to window (637,403), back to (796.25,503.75). This is 6.256 logical
pixels from 9's aim center and 6.532 from 11's. At 1080p the same
roof maps to (955,605) and correctly selects 11. There were no other
misses. The nearest-center reconstruction matches all 638 selections.

`after-sc2-reference.png` uses the retained SC2 mineral line from
`artifacts/tangent-runtime-2026-11-25/sc2-mineral-line.png`. The
activities and densities differ. Dark chassis, strong ground shadows
and varied paving anchor the SC2 workers. Voidfront's team roofs read
at this zoom but cream shoulders merge, and the uniform floor and
repeated wall caps still look like diagnostic geometry.

The clips use fixed replay steps. These tests leave active play,
human target acquisition, frame pacing, input latency and production
quality unverified.
