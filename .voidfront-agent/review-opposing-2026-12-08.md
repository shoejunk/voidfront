# Independent review, 2026-12-08

Evidence paths below are relative to `artifacts/pair-review-2026-12-08`.

The opposing Move pair now separates on the 128-square map. The final simulation uses content 803da6fd2629578b. In source, the existing one-step wait still requires two active Move orders with nonempty detours, the obstructing unit's newly replaced first leg, the retry threshold, and no adjacent third body in the checked region. Removing the same-owner restriction lets an enemy Move qualify. The candidate does not move the other unit or exempt either trajectory from its existing clearance checks.

Across 1,080 group crossings using one to four walkers per side, both ends of the passage, three opposing lateral offsets and five departure alignments, the number of incomplete crossings at tick 2,000 fell from 358 to 16. Every one of the 342 improved cases fully settled. No case had fewer arrivals and every unit survived. Eighteen previously completed crossings finished later. The largest delay was 16 ticks, from 914 to 930. See groups-summary.json, groups.csv and groups-baseline.csv.

The 436 dedicated two-unit, order-switch and parked-unit cases used an independent integer slab test on every surviving pair's relative swept segment and both expanded terrain rectangles. All 1,749,247 pair sweeps and 4,158,778 static sweeps passed. The 130 departure timings and reflected goals gained four complete crossings. All 130 lateral variations completed, compared to 94 before. Of 98 parked-unit cases the number with both arrivals grew from two to 82. The parked actor never moved. An enemy died to fire in each of the remaining 16. Among 78 midroute order changes the 60 issued before tick 405 had identical state sequences. At 428, switching either side to AttackMove produced mutual elimination where the switching side previously won. Geometry had already diverged. See final-pairs-analysis.json and corresponding CSVs. All 571,781 states in 18 previous guard games matched the earlier official traces. See final-games/summary.json.

Plain 200- and 500-unit 4,000-tick crossings preserved all baseline state hashes and delivered zero exact arrivals at both sizes. Concurrent development-host p95/p99 tick costs were 2.789/3.594 ms and 3.578/4.159 ms respectively. Peak process working sets were 6,361,088 and 6,569,984 bytes. The samples are headless. The representative hardware, contested frame cost and complete pathfinding requirements remain open. See final-scale/summary.json.

An additional native 3v3 case needs only two ordinary group Moves from spawn. Host orders (27776,15232), guest orders (5248,14720). Three of six units stop beside the lower wall at 387–388. All six retain full health. Both groups issuing at zero, a host delay of seven and a guest delay of eight each leave three unarrived at 4,000. A host delay of eight resolves all six by 790. Both native configurations agreed for every tick of all four recordings, and a separate per-unit ledger checked canonical slots, bounds and continuous swept clearance across 96,024 rows. See wall-cross/summary.json and four accompanying recordings.

The native two-peer verifier splits commands by owner before launch, compares both complete on-wire reconstructed streams and both readers, and matches the audited movement ledger against live trace bytes. The final verifier measures first exact entry in that ledger and rejects subsequent departures. Independent negative native sessions with different map IDs or different Scale128 counts ended before tick one. One side identified incompatible setup and its peer timed out. Two 250-per-side native peers admitted four ticks with matching Scale128 archive headers. Unknown map IDs 3, 65537 and 4294967295 failed. See map-admission/summary.json. The separate physical-network and interactive large map match gates remain open.

In the centered Windows films both walkers appear to merge at four seconds. At seven and ten seconds the candidate's walkers occupy opposite sides of the passage, while the old walkers remain gathered at the center. Tiny team-colored accents on the same bright chassis are difficult to read at contact. The low-contrast floor grid and blockout walls provide limited scale cues. The 620-tick film ends before the endpoint and was recorded from a fixed viewpoint. See pair-film.jpg. Human responsiveness, manual control and production art require further work.

The old close-up mineral label crosses the P0 replay HUD and crew at 7,200. In the new close and ordinary views its amount is legible outside the hulls, and it remains stable in steps 7,207 and 7,217. On P1 the close label is about 150 pixels above the largely obscured mineral pad, making the association weak. P0 workers at the top still fall under replay chrome. See mineral.jpg and the frozen package screenshots.

Accept this bounded movement and label improvement. Dense crossing liveness, screen readability, human play, balance, reference-machine performance and shipping remain open.

## Final Windows performance review

The reviewer recalculated p95/p99 frame intervals across 300 focused
1080p frames at each size. The 200-unit run measured 19.959/22.089 ms,
with 267 frames above 16.67 ms. The 500-unit run measured 66.458/70.163 ms,
with all 300 above target. Median draw calls were 1,730 and 4,170. Both
screenshots showed the near-side formation obscuring its cyan waypoint text.
The Ryzen 7 3700X and RTX 2070 SUPER are the development host. CPU frame
cost and the performance bottleneck have yet to be isolated.
