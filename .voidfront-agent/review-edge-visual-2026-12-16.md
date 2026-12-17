# Independent replay and controls review, December 16

I evaluated the Dec 15 Windows PCK, isolated client scripts on the
same bridge, and the intermediate edge-trial export in pinned Godot
4.7.2. I did not implement the client changes. Evidence lives in
`artifacts/edge-2026-12-16/visual`. The source is the archived
20-per-side Scale128 input from the Dec 15 visual review, guest
two ticks late. The playback driver replaces only the content ID
to match each tested bridge. Both native traces match at all
4,000 states. The initial scratch copy had a stale Dec 14 DLL.
The rejected trials used labels starting with trial. The test
and short labels use the corrected Dec 15 DLL.

## Pointer drift

At tick 520 on a 720p display, walker 11's roof and 9's body both
round to (637,403). An ordinary click picks 9. Ctrl at (637,404)
used to pick 14 because the distance ranks of 9 and 11 reversed.
Now it picks 11, then 14. At 1080p the roof and torso are one pixel
apart and a direct roof click still picks 11.

I pressed and released window-rounded mouse events through the
viewport for both players' friendlies at heights 0.5, 0.775 and
1.05, centered or two physical pixels above, below, left or right,
at ticks 510, 512, 516, 520, 523, 544 and 546. I independently
sorted the projected anchors by distance for each full cycle.
The first picks, steady cycles and wrap match the previous PCK
at all 8,400 probes. One steady Ctrl retry recovers all 159 misses.

For each miss I shifted the pointer one physical pixel in each of
four cardinal directions. At 720p one Ctrl click recovered 388/388
instead of 322. At 1080p it recovered 246/248 instead of 214.
Both remaining misses are for 22 at (1013,498) moving up one pixel
on ticks 544 and 546. Unit 25 drops out of range and 22 and 23 flip
ranks. The new selection order goes 23, 21, 24. Prefer refreshing
the list over retaining stale targets. These are synthetic aims,
including repeated pixels. They cannot establish player intent.

## Bar position and occlusion

I compared visible model coverage using an extra unshaded rendering
pass, with red enemies, green allies and a magenta owner. For each
pixel of a pure mask color in the center crop, I counted a change
greater than 8 in any RGB channel when the HUD was visible. These
are pixel counts summed over 168 frames per size. The mask ignores
partially covered edge pixels. It measures HUD coverage over the
whole visible rig, including feet, without inferring which pixels
are useful to a player. See `overlap.py`, `test-overlap.txt` and
`short-overlap.txt`. The latter two used isolated script copies.

| Size | Diagonal priority | Enemy | Other ally | Selected |
| --- | --- | ---: | ---: | ---: |
| 720p | Previous PCK | 1,944 | 3,217 | 5,125 |
| 720p | Start at −16 | 1,720 | 3,145 | 5,460 |
| 720p | Start at −8 | 1,619 | 3,188 | 5,457 |
| 1080p | Previous PCK | 4,823 | 8,541 | 12,373 |
| 1080p | Start at −16 | 4,349 | 8,354 | 13,120 |
| 1080p | Start at −8 | 4,080 | 8,488 | 13,110 |

The shorter diagonal covers fewer enemy pixels at 1080p in frames
60 and 61, down from 171 and 175 originally to 35 and 11. It
still covers more in frame 63, from 10 to 29, and the selected
unit loses visible area overall. I recommended trying −8 first
because it hides less of the surrounding group overall. The
intermediate export with −16 yielded a byte-identical 60 fps crop
movie to the isolated −16 test. See `midrun.mp4` and `testmotion.mp4`.

## Camera and fallback

I panned the actual camera to place 14's roof at ten distances
from 7 to 40 logical pixels inside each viewport edge and beside
five panel edges, across eight ticks at 720p. Each pan rendered one
frame. I checked the bar with a 2.75-pixel outline, connector box
expanded by 2 and tip radius 3.25 against the view and panels.
These conservative bounds flagged 141 of 720 placements on the old
build and 114 with the shorter diagonal, without new failures.
I also reserved the old first choice as a synthetic existing bar
at every pose. These separate layout calls reduced edge, panel
or reserved-bar conflicts from 282 to 278 without new conflicts.
See `fixed.py`, `checkfixed.py` and `short-fixed.txt`.

The reservation exposed a better placement for 26 of the 114
remaining failures. At tick 512, roof (400,183), the bar at
(388,149) disappears under the status panel ending at y=170.
Reserving that slot yields a safe left callout at (364,182.35).
See `shortpan-1280x720/pan-512-status.png` and `recover.py`.
Check the vertical fallback against panels and view edges before
accepting it. Try more legal sides before returning an unsafe
fallback. Preserve the full roof gutter and existing reservations.

## Readability

In the retained StarCraft II mineral-line comparison
`final-sc2.png`, dark machines and brighter lights remain distinct
against grass and worn paving. Its zoom, density, activity and
lighting differ. At the choke in Voidfront, shoulders merge into
a bright column, similar legs cover selection rings and the pale
leader endpoint blends into armor. Small team rectangles help
only while exposed. The HUD number disambiguates selection at
the cost of looking away. The wall and grid remain test geometry.
No human control, reference hardware or production verdict.

## Final export

I repeated the measurements on the exported PCK and Release DLL
in `artifacts/edge-windows-2026-12-16`, using the pinned engine
and an external SceneTree driver. The fingerprint checks passed.
The saved Windows reader, near.exe and Dec 15 recording replayed
the same 4,000 hashes. See `packaged.py` and `packaged.log`.
The final mask totals and pan ledger are byte-identical to the
short trial. See `finalmask-overlap.log`, `finalpan-checkfixed.log`
and `finalpan-1280x720/pan-512-status.png`.

I inspected the 720p full frame at tick 520 and decoded frames from
`cross.mp4` in `cross-flips.png`. At both sizes 14's bar stays left
at tick 517. Frame 62's jump falls from 49.82 logical pixels to
zero relative to 14's roof. The move at frame 50 falls from 39.75
to 20.10. The largest jumps are still 29.21 at 502 and 544.
Across 168 moving frames per size, the smallest axis gap from the
unoutlined bar to a projected unit's vertical aim segment is 5.046
pixels. The leader box stays at least six pixels away before
adding the stroke and tip. These clearances still permit visible
mesh occlusion, as the masks demonstrate.

For ticks 498–550 both player views agreed with all 212 reverse
and 212 skipped layout calls. The latter revisit stored poses in
stride 23 modulo 53. These exercise drawing order only. See
`final-jumps.png` and `final-cycles.png` decoded from the paused
pose film `final-compare.mp4`. The bar moves to opposite sides of
the pack for walkers 9 and 11 at tick 520, giving a stronger cue
than the partially hidden ring. The ID remains useful.

All 8,400 first picks and cycles, 159 steady retries and 634/636
drift recoveries repeated. In 90 more Ctrl clicks per size, every
frame had the expected selection, HUD ID, visible ring flag and
unchanged state hash. Dispatch p95 was 0.368/0.340 ms and time from
synthetic press to frame_post_draw p95 was 15.808/9.945 ms at
720p/1080p. These are paused, fixed-step, vsync-off samples during
other work. They exclude hardware input, scanout and live command
execution. See `final-check.log` and `final-gaps.log`.

The two-logical-pixel drift limit corresponds to 1.6 and 2.4
physical pixels here. A projection model in `pointer_model.py`
predicts that at two physical pixels of cardinal drift only 275/388
retries recover at 720p, compared with 242/248 at 1080p. These are
predictions from recorded poses. Test real viewport events at that
distance before making a change.
