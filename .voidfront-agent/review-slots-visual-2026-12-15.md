# Independent replay review, December 15

Evidence is under `artifacts/slots-2026-12-15/visual`. I tested
the previous Windows PCK and an isolated copy of the revised client
scripts with the previous Release bridge. I did not implement the
client change. The scene uses the 20-per-side Scale128 recording
from the Dec 14 visual review, with guest input two ticks late.
The pinned Godot 4.7.2 engine dispatched window-rounded button events
through the viewport. I compared both player views at 720p and 1080p.

## Reaching a specific walker

At tick 520 the projections of 9's torso and 11's roof both round
to (637,403) at 720p. Walker 9's selection point is 6.256 logical
pixels from the click and 11's is 6.532 away. At 1080p the two
clicks round to (955,604) and (955,605), respectively. Changing
nearest-pick priority would just exchange one ambiguity for another.

I sampled every friendly at heights 0.5, 0.775 and 1.05, both at
the rounded pixel and two physical pixels above, below, left and
right. Ticks 510, 512, 516, 520, 523, 544 and 546 give 4,200 probes
at each size. I checked the whole cycle and wrap against distances
computed independently from the projected positions. These are
synthetic aim points. A single physical pixel may occur more than
once and the tests cannot infer which walker a person intended.

| Size | Center misses | Offset misses | Recovered with one Ctrl click | Recovered after one pixel of pointer drift |
| --- | ---: | ---: | ---: | ---: |
| 720p | 3/840 | 94/3360 | 97/97 | 322/388 |
| 1080p | 0/840 | 62/3360 | 62/62 | 214/248 |

The first clicks all matched the previous export. Before this
change, further Ctrl clicks at the same point had no effect. With
the new scripts 720p cycles through 9, 11, 14 then 9. At 1080p it
goes 11, 9, 14 then 11. The hint fits in both paused and running
playback, and the ID confirms a selection even when a shoulder
covers the entire ring. See `live-hints.png` and `playing.png`.

One-pixel drift means four more trials for each initial miss, one
for each cardinal direction. At (637,403), then Ctrl at (637,404),
9 and 11 swap distance ranks. The new cycle goes to 14 first, then
11. Of 636 shifted trials, 100 still miss after one Ctrl click and
91 after two. Up to eight units fall within the radius. Pausing and
keeping the pointer steady helps. Try preserving the initial order
for a small pointer movement while paused only if the tick, view,
eligible units and selection continuity remain unchanged.

## Bar ownership in motion

I recorded 53 exact poses from tick 498 through 550 for 14 and 23
and recomputed the bar layout in reverse from stored actor positions.
The reverse layout agreed at all 212 samples across both resolutions.
This tests drawing history without requiring reverse replay controls.
Walker 14's bar still jumps 39.75 logical pixels at 512. Through 514
the bar center is 9.86 pixels from enemy 30 at height 0.93 and 31.69
from its own walker. It has no connector. The nearest sampled roof
point clears the unoutlined bar by 5.18 pixels. A five-pixel gutter
cannot establish correct ownership. The return overhead at 544 is a
29.21-pixel jump.

The moving viewer reveals a larger error. `flow.mp4` shows crops at
native scale, 720p left and 1080p right, from fixed 60 fps playback.
I inspected decoded frames in `flow-flips.png`. The bar covers an
amber shoulder on the right for frames 60 and 61. At frame 62 it
swaps to the left. Its offset from 14 changes by 49.82 logical
pixels in one frame. The HUD reads 517. This motion occurs between
paused poses and is absent from the single-step measurement.

In `base-sc2.png`, the retained StarCraft II mineral-line reference
has dark equipment, contrasting body lights, textured terrain and
distinct building silhouettes. Here the striders' ivory shoulders
form a single bright column. Their small roof panels merge and the
legs cover the ring. The broad flat grid and wall still look like
test geometry. The reference differs in activity, density and zoom.
The HUD change cannot establish comparable readability or human
control quality.

## Final export

I repeated the above tests on `artifacts/slots-windows-2026-12-15`
using its PCK and matching Release bridge in the pinned engine.
The archived commands are unchanged. I updated the content ID in
the input header to match the package. Both native traces agree on
all 4,000 state hashes. The first attempt to establish the baseline
picked up an older reader from last run's visual folder and rejected
the recording before playback. I used the saved Dec 14 Release
reader from `audit/base.exe` instead.

All 8,400 initial selections, full cycles, 636 drift trials and
212 reverse layouts agreed with the isolated trial. I inspected
`final-1280x720-p0/select-1.png` and decoded frames of
`final-compare.mp4` in `final-jumps.png` and `final-cycles.png`.
The first 53 frames are paused poses, then each of five button
results is held for one second. The ID clarifies the target. The
outline only moves 5.4 physical pixels vertically between 9 and 11
at 720p and still overlaps another body.

At tick 520 I timed 90 additional Ctrl clicks per size, one
per submitted frame. Dispatch p95 was 0.268/0.350 ms and time from
synthetic press through `frame_post_draw` was 16.085/15.653 ms at
720p/1080p. Every frame had the expected selection, visible ring
flag, number in the HUD string and unchanged game hash. This was
paused fixed-step playback with vsync disabled during other work.
It excludes hardware input and scanout and does not establish
in-match response, stable frame time or reference performance.

The generated `cross.mp4` is byte-identical to `flow.mp4`. The
49.82-pixel swap is visible in `cross-flips.png` at both sizes.
Use `capture.py` for paused probes and `play.py` for moving frames.
Each takes a fresh label, package folder, source VFR and matching
native executable. Run from the repository root. The final labels
were `final` and `cross`. See `final-log.txt`, `final-verify.txt`
and `cross-1920x1080/motion.json`.

For the next trial, `active.py` tests a 22-pixel horizontal reach
after the preferred horizontal leader fails, before trying other
diagonals. It checks vertical offsets −8, −12, −16, −20 and −24
on the left before trying the right. This keeps frame 60 on the
left, so the jump at 62 shrinks below ten pixels. The move at
frame 50 drops from 39.75 to 20.10 pixels. The jumps at 18 and
144 remain 29.21. See `trial.txt`. This projection model changes
18 of 168 rendered poses per resolution and 25 of 863 prior paused
samples. It only checks the bar and connector against projected
unit gutters. Check panels, outlines, other bars, view edges and
occluded shoulders in a rendered regression before adopting it.
