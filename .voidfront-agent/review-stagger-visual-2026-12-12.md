# Independent Scale128 replay and HUD review, 2026-12-12

Evidence lives in `artifacts/stagger-2026-12-12/visual`. The starting
Windows package is `artifacts/crowd-windows-2026-12-11`. Its original
40-Strider replay delays player 2 by two ticks. Walkers 21 to 23 remain
at the wall after 4,000 ticks. The two exported viewpoints reproduce
every native Debug and Release hash, ending at `cf9841bf16cc7d5e`.
Walker 23 last moves at 564. The subsequent 3,436 idle ticks span
171.8 seconds. At tick 624 its HUD shows Move (stationary), a remaining
distance of 45.9 units and no progress over two seconds.

## Selected-unit feedback

The packaged PCK and matching Release bridge run under the pinned Godot
4.7.2 engine at 1920×1080. A simulated click at walker 23's projected
roof uses the actual viewport transform and rounded window pixels.
`feedback.gd` selects it at tick 520 and tracks the ring, health bar,
progress and hash at eight paused frames. `mask.gd` selects it at tick
480. Every five ticks through 850 it checks the bar and two-pixel
outline against every other unit's projected center at heights 0.775,
0.93 and 1.05. On the previous build the bar covers walker 22's 1.05
roof point in 75 of 75 samples. The 0.93 point also falls inside
the outline. At tick 850 the bar starts at logical (830.06,401.65)
and measures 24×4. Walker 22's roof lies at (841.67,404.97).

Both `artifacts/stagger-windows-2026-12-12` and the final
`artifacts/ranks-windows-2026-12-12` use content 80e1126df5cf93e8
and the exact same VFR. With the movement change alone, 51 of 75
samples still cover the roof, through tick 730 inclusive. With the
new HUD geometry, none of the 75 samples cover any tested point,
even including the outline. Walker 23 stays selected. At tick 800
its remaining distance reads 37.4 and its two-second progress reads
+4.87. See `prehud-mask-p1` and `after-mask-p1` for the measured
positions. At 520 the lifted bar clears the roof yet can still read
as belonging to the rear walker. The front walker's selection ring
is partly hidden by feet and armor. A thin connector or distinct
selected shoulder highlight warrants a separate visibility test.

## Packaged crossing

Only the content ID changes between the original VFR and
`artifacts/stagger-2026-12-12/audit/ranks/20_0_2.vfr`. The final
Windows viewer reproduces all 4,000 Debug and Release ticks for
each player, ending at hash `07da8179442e7cb7`. The first differing
hash compared with the old build is tick 731. Both 850-tick movie
prefixes agree with their full views. These hashes include submitted
inputs. See `review.json` and the `audit/summary.json` in each view.

`stagger-comparison.mp4` places the same portion of the 1600×900
movie frame from both exports side by side. Both run in a 1280×720
window and use the same minimap click and fixed camera. Source HUD
readings at frames 480, 600, 624 and 830 confirm one tick per frame.
The 18-second clip spans ticks 480 through 839. At 600, opposing
teams still merge in the opening. At 730, three amber walkers remain.
By 736 they separate in the revised film. By 760 they have cleared
the wall. Both final 4,000-tick frames show the cleared passage, and
native state confirms all 40 at full health on their original slots
by 1,128. Walker 6 remains motionless for 230 consecutive ticks,
or 11.5 seconds. Even this successful case leaves a long visible delay.

`after-sc2-reference.png` compares the selected group at 520 with the
retained `artifacts/tangent-runtime-2026-11-25/sc2-mineral-line.png`.
The reference shows ground shadows, material variation and dark
chassis silhouettes against stone paving. The two activities and
densities differ. Voidfront's colored roofs separate opposing sides,
but the flat gridded floor, repeated wall blocks and merged bright
shoulders leave significant visual debt.

## Broader click sweep

`sweep.gd` selects visible friendly Striders one at a time from each
view at eleven paused ticks between 450 and 800. Each input uses the
1.05 roof point and rounds to real window coordinates. Every hash and
selection result agrees across the two candidate packages. `sweep-review.json`
records 319 clicks per resolution on each build. Counts below include
a sample if any of the three projected heights is inside the rectangle.

| Window | Bar and outline before | Bar and outline after | Filled bar before | Filled bar after |
| --- | ---: | ---: | ---: | ---: |
| 1280×720 | 70 | 24 | 58 | 23 |
| 1920×1080 | 71 | 25 | 59 | 24 |

Packed columns still trigger the 18-pixel placement limit. At tick 520
selecting 14 covers all three tested points on 11. Inspect
`after-sweep-1920x1080-p0/occlusion-520-14.png` and
`blocked-1920x1080.json`. Evaluate a short side offset and connector
when no vertical position is available. Keep resting bars stable.

Both candidates also have one targeting miss at 720p and none at
1080p. At tick 520 on player 1, aiming at 11 selects 9. The
pre-HUD bar locations and orthographic vertical offset imply a roof
at logical y 504.373 and nearest-center boundary at y 503.888.
720p rounds 403.498 to row 403, or 503.75 logical. At 1080p
row 605 maps to 504.167, correctly favoring 11. Retain this
rounding case when testing future input changes.

The measured improvement applies to this crossing, zoom and replay
selection. These scripted probes do not establish human aim, moving
target performance, input latency, stable frame times, full mesh
visibility or production readiness.
