# Independent review of the Scale128 crossing and Strider selection

## Reproduction and evidence

The original 26-walker replay and the new crowd-0 recording have the same
commands, start ticks, seed, roster and duration. Only the eight content
bytes differ. The prior Windows export gives 19 exact arrivals and the
viewer ends at hash `ae281b6baeb4e6b9`. Both player views reproduce
4,000 hashes each against the Debug and Release readers. Viewer hashes
include pending commands. Compare network traces separately.

The probes and recordings are in `artifacts/crowd-2026-12-11/visual/`.
`capture.py` launches the Windows executable. The fixed-camera film uses
the first 850 ticks, with a minimap click to center the passage. Its
20 FPS movie mode advances one tick per frame. The 1280×720 client
window writes a 1600×900 movie, matching the logical viewport.
`compare.py` crops the same region at native movie resolution from both
AVIs for ticks 380 through 739. No simulation inputs were added.

In the new Windows export the two player views each match all 4,000
native Debug and Release ticks, ending at `691b4519979173fa`. Both
850-tick film traces also match the corresponding full prefixes.
The first hash change occurs at 611 and the first position change is
walker 17 at 612. All 26 arrive by 1,066 at full health. See
`after-full-p{0,1}/audit/summary.json`, `final.csv` and `review.json`.

## Picking at close spacing

The old point picker projects every Strider at height 0.5. In the
original art, the ceramic capsule spans roughly 0.81 through 1.05.
At tick 600 walker 6 has its roof at logical (791.41, 431.59). The
pick point for walker 4 lies about one pixel from that roof. A left
click there selects walker 4. The corresponding player 2 click on 14
selects 16. In both cases the wrong ring, bar and progress readout
persist during single-step playback through 680. See
`before-feedback-p{0,1}/frames.json` and the associated PNGs.

`probe.gd`, `physical.gd` and `feedback.gd` load the exported PCK and
its matching bridge through the pinned 4.7.2 engine. The probes pause,
step and click using InputEvent. They exercise the actual replay
selection path. Each matched sample uses the same hash and projected
center from both packages. The 223 friendly actor samples across both
viewpoints come from ticks 380, 417, 440, 459, 479, 500, 520, 550 and
600. Tick 800 is excluded from the comparison because the actors have
different positions. Heights refer to points on the actor's vertical
axis. These samples do not measure actual mesh coverage or human aim.

The revised Strider click target is midway between the old center and
the nominal roof at height 0.775. Box selection retains the old center.
The two window tests apply Godot's viewport transform, round to integer
window pixels and pass those points back through the viewport. The
logical test directly supplies rounded logical coordinates.

| Coordinate system | Old misses at 0.90 | Old misses at 1.05 | New misses at 0.90 and 1.05 | New misses at 1.10 |
| --- | ---: | ---: | ---: | ---: |
| Logical | 16 | 30 | 0 | 3 |
| 1280×720 window | 16 | 31 | 0 | 5 |
| 1920×1080 window | 15 | 31 | 0 | 4 |

Each column reports wrong selections out of 223 at that height. All
13 sampled heights from 0.50 through 1.05 succeed in the revised
build. At 1.10, just above the nominal roof, logical clicks intended
for walker 3 still select walker 1 at ticks 440 and 459. See
`windows.json` and `review.json`. In the separate feedback probe,
both desired actors now remain selected through 680. Walker 6 shows
+0.00 over two seconds at 600 and +2.75 at 680. Walker 14 shows
+0.00 and +4.86. The selected actor's bar at 600 still covers part of
a neighboring roof, and much of its own ring is hidden by legs.

## Visual and playability findings

The expanded team panels visibly distinguish cyan and amber at 417 in
`crowd-comparison.mp4`. At 600, both films show seven overlapping
walkers. In the revised film two walkers have stepped down by 640 and
the wall is clear by 739. The prior recording still has the cluster.
The delay is substantial. Walker 6 waits 198 consecutive ticks, or
9.9 seconds, after 417 before moving again. Check waits as well as
final arrival rates when evaluating dense crossings.

In the matched 720p stills, an 11×11 pixel patch around each projected
roof contains a median of 56 strongly cyan pixels for player 1 and
45 strongly orange pixels for player 2, up from 18 and 16. The proxy
counts green minus red of at least 48 for cyan and the inverse for
orange. The gains also hold at thresholds 32 and 64. Patches can
include neighboring actors. This measures local color separation,
without establishing recognition by a player.

`after-sc2-reference.png` places tick 417 alongside the retained
`artifacts/tangent-runtime-2026-11-25/sc2-mineral-line.png` crop.
The reference separates dark chassis details, broad colored armor
and ground shadows against varied paving. The revised team panels
remain legible in the upper passage, but bright ceramic surfaces
still merge in the lower column. Flat gridded ground and identical
wall blocks provide little orientation. The reference shows a
different activity and crowd density.

These checks support the specific crossing and click improvements.
They leave mixed unit sizes, alternate zooms, movement during a
physical click, human readability, input latency, frame stability and
shipping quality open. Next check whether selected-unit feedback can
stay distinct from neighboring roofs during close crossings.
