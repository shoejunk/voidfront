# Replay inspection and readability, 2026-12-14

Evidence under `artifacts/passage-2026-12-14/visual`. I implemented
the HUD change and reviewed its rendered results. The simulation
and its inputs came from outside this work.

## Same replay, same camera

I used the Dec 13 export and then the revised client with its old
Release bridge. The Scale128 recording has 20 walkers per team,
guest two ticks late. The runner sends window-rounded roof clicks
through the viewport of the pinned Godot engine. The broad probes
sample both players at eleven paused ticks, 450 through 800. A hit
means the selected bar grown by two logical pixels contains any
walker's center at height 0.775, 0.93 or 1.05.

| Probe | Before | Short leader | Exact limit |
| --- | ---: | ---: | ---: |
| 720p | 5/319 | 3/319 | 0/319 |
| 1080p | 5/319 | 3/319 | 0/319 |
| 14, every tick 450–599 | 1/150 | 0/150 | 0/150 |
| 23, every fifth tick 480–850 | 0/75 | 0/75 | 0/75 |

See `{baseline,new,limit}-review.json`. All 863 selected IDs,
projected points and visible rings matched the original run.
Every sampled tick matched the corresponding standalone trace.
Short leaders now appear in 61 of 319 clicks per resolution
instead of 25, with a minimum six logical pixels from the line
to the nearest sampled point. The three residual cases after the
first change all involved 5 masking 4. At 450, 480 and 520, the
exact upper limit clears the next target's five-pixel gutter by
0.055, 0.354 and 0.653 pixels respectively. This tests projected
centers and cannot establish clearance of heads, feet or shoulders.

At 720p the click on 11 at 520 still selects 9. The bar fix leaves
this single miss intact. Check the small-window hit regions around
the point rounded to (637, 403) against 1080p before changing picks.

The frozen poses in `tools/test_replay_step.gd` caught two defects
in sequence. The bar switched sides of a stationary owner's roof
and a pixel snap discarded a clear location by 0.095 pixels.
See `red.log`, `green.log`, `red-limit.log` and `green-limit.log`.
The first test visits poses in forward, reverse and skipped order.
This checks layout independence from drawing history. The viewer
has no reverse-step or arbitrary-seek control.

In `limit.mp4` the old HUD is left and the new one right, one
paused tick per frame at 20 fps. I inspected the decoded frames
in `limit-review.png`. At 516 the short diagonal exposes 30's
roof. At 540–542, the small white bead stays on 14's shoulder
and 11 stays visible. The bar stays 24 logical pixels left of
14's projected center at height 0.93 through 518–543. The 44.96
pixel jump at 541 is gone. The bar still jumps 39.75 pixels at
512 when 10 closes the left gap and 11 blocks the right. At
544, 14 moves south and the bar snaps 29.21 pixels back overhead.
Try grading candidates by clearance to approaching shoulders.
Allowing longer diagonal detours when vertical placements work
predicted an even larger left-to-right swap at 516 in `third.py`.

## Readability

The bar at 520 still looks close to a different cyan body. A ring
hidden by legs and another ivory chassis cannot reliably identify
the owner. In `reference.png`, the retained SC2 mineral line uses
dark equipment and legible team lights on textured ground. Here,
bright shoulders join into a continuous mass over the flat grid.
The different activities, zoom and densities limit comparison.
These scripted probes do not test human aiming, action latency,
animation pacing or performance.

## Final build

The live Debug scene and the Dec 14 PCK with its matching Release
bridge passed the full step script (`live.log`, `final-step/engine.log`).
The first 1080p player 0 sweep had a shifted camera and 153 samples.
Walker 14 was displaced by (37.63, 15.34) at 450. I excluded it
and repeated that viewpoint with identical settings. Use
`repeat-0-1920x1080-p0` and the other five `final-*` captures.

The input in `final.vfr` changes only the content identity. Both
4,000-tick native traces are identical. All 863 measurements match
the isolated exact-limit run, including geometry, selections, rings,
leader endpoints, bar locations and hashes. See `final-review.json`
and `final-compare.json`. I inspected the exported film's 540–542
sequence in `final-541.png` and the incorrect 720p pick in
`final-0-1280x720-p0/select-520-11.png`. The matched side-by-side
film `final.mp4` is byte-identical to `limit.mp4`.
