# Independent mineral-line review, December 5, 2026

**Verdict.** Accept the bounded two-miner repair and four-worker assignment and
service-slot changes on protocol 14, content `675367fd022565cd`. Five-worker
routes still stall on Glass Reach. The movement, production-art, human-play
and shipping gates remain open.

**Original game evidence.** Copied the baseline MSVC readers before integration.
On each start, both readers replayed the ordinary two-worker assignment for
4,000 ticks. The two workers last moved at 153 and 157 and the wallet stayed
empty. Giving the full worker Stop at 400 and Gather at 401 made the workers
pay at 456 and 654 and the bank reached 350. In the corrected ordinary game
each worker first paid at 306 and 343. Both starts banked 360 at 4,000. The
receipts check each worker's cargo reduction against extraction and the wallet.
Evidence is under `artifacts/mineral-review-2026-12-05/{baseline,paired}/original`.

**Regression found during review.** On the discarded `6be66258e4894644` candidate,
two retained 84,412-tick wins became ongoing games. Two more historical recordings
rejected a command at 78,640. In the player 0 recording the first different
detour occurred at 70,807. Worker 9, the target of the rejected Gather, had
been produced in the original match, but the candidate had only eight units.
The final implementation preserves every state hash in all 18 guard recordings,
571,781 ticks in total. See `second/regression-games.json` and
`recovery/regression-games.json` under the same review artifact directory.

**Placement and throughput.** All 924 single-worker home placements made five
payments. All 858 ordinary field approaches and 2,420 ordinary ridge journeys
retained their original measurements. Both workers earned twice in all 238
staged group cases from a 2,200-tick anchor grid. The wider 1,420-tick field
grid improved from 1,697 to 1,737 successes out of 1,737 staged games. A
second grid varied the parked worker and its position near the deposit. Both
miners made two payments on all 1,914 placements. The checks also cover
terrain clearance, unit speed and relative swept separation on each step.

Four placements in the wider grid had one fewer payment by the cutoff.
Both builds subsequently recovered all 2,000 salvage in all four. Final
depletion was 20, 97 and 160 ticks earlier in three, and 309 ticks later
at (1576,1752). The cutoff gains therefore coexist with a measured sustained
throughput loss on one route. See `{baseline,recovery}/throughput.csv` plus
`recovery/{sustained,ledger,neighborhood,traffic,wide}-summary.json`,
`recovery/dense.csv` and `recovery/comparison-fingerprints.json`.

**Group Gather and recruits.** Previously the 1,200/1,540 train-and-Gather
opening produced 410 banked salvage and no payment by the recruit. Sending
only the recruit to the same deposit produced 1,000 salvage and 19 recruit
payments by 6,000. The 480/710 group opening earned 350 against 1,040,
and a two-recruit group opening earned 630 against 1,070. Each pair was
replayed from both starts. Intermediate comparisons are in
`paired/proof/recruit.json` and `join/proof/recruit.json`.

Independent timing variations used 138 purchase/order pairs, each with four
different selections, all followed for 2,200 ticks. On final rules all 552
cases paid at least twice per miner. No miner ended with more than 300 ticks
without movement. The join-only checkpoint had two such timings, repeated
under all four selections. Final rules gave the same or higher bank in all
552 comparisons to join-only. Trials at 503/963 and 1,235/1,695 reached
1,010 and 960 by 6,000, including 22 and 19 payments by their recruits.
Cross-resource tests redirected a worker carrying one, five or nine salvage
or flux on each start. The old cargo reached the correct bank, the worker
began delivering its new resource, and all 3,000 subsequent hashes per case
matched an order addressed only to that worker. See `recovery/timing.csv`,
`recovery/intent.csv` and `recovery/reassign/report-plain.json`.

On the final readers, all three failing group openings matched every hash
of their respective recruit-only controls on both starts. The independent
native check also replayed an ordinary three-worker Gather and an explicit
repeat to those same workers. Both histories retained all prior state hashes.
Twenty complete Debug/Release comparisons are in `recovery/native/summary.json`.

**Five-worker counterexample and handoff.** Among 159 five-worker openings,
cases where everyone paid twice rose from 156 to 157. Cases ending with a
worker motionless for over 400 ticks fell from 17 to nine, with one newly
stalled timing. Four cases earned less by the 2,600-tick cutoff. In the newly
stalled game the three original workers receive Gather at 0. Recruit at 480
and assign all four at 710. Recruit again at 2,399 and assign all five at
2,883. The join-only checkpoint earned 1,740 by 9,000, the final rules earned
1,150. Workers 1, 2 and 8 made their last payments at 4,460, 4,480 and 4,484.
They last moved at 4,512, 4,526 and 4,512. Workers 3 and 7 continued to
earn. The ledger verifies both 50-salvage purchases, each transaction, and
all remaining/carrying balances. Player 1 reproduces the same timing.

At 5,200 the loaded worker 1 is at (1696,1920) with goal (800,3200). The
two approaching workers are at (1558,1869) and (1630,2073). One control
requests Move for worker 1 to (1750,1950). The sim resolves that blocked
click to (1664,1920). Sample 5,202 has two detour legs, then the worker
moves to (1697,1889) and (1698,1858). At 5,204 worker 8 moves and worker
2 acquires its own detour. Gather at 5,204 returns worker 1 to its original
assignment. Workers 1, 2 and 8 deposit at 5,280, 5,388 and 5,407. All five
remain productive, with 1,670 banked at 9,000. A separate ordinary control
issues the last group Gather at 2,885, two ticks later. It earns 1,740.
Giving the jammed group an identical Gather at 5,200 leaves it stalled.

Start the next investigation with
`artifacts/mineral-review-2026-12-05/recovery/fifth/2026-12-05-five-miners-{plain,via_0_1750_1950_4}-p{0,1}.vfr`.
The CSVs next to the inputs retain the executed position, goal, individual
transfer, stock and wallet on every tick. Check how the loaded Gather return
and ordinary Move search for the first escape leg from the same positions.
The two remaining miners' income makes the team wallet an insufficient
criterion. Preserve the first payouts and sustained deliveries from all five.
Both final-build readers agreed across the four 9,000-tick normal and recovery
recordings and 176 separately encoded prefixes. The delayed-order control
added two full recordings and 82 prefixes. At the sampled ticks each
worker's position, detour length, cargo and wallet were cross-checked
against the independently linked per-tick ledger. See `recovery/proof/handoff.json`.

**Presentation and scale.** On the frozen baseline, the 720p group status
shows two waiting workers and 192.2 seconds elapsed. The 1080p individual
control reports the correct ten-salvage delivery at 654. The two mineral-line
hulls overlap in the camera projection. Selection rings are easier to
distinguish than the hulls. Much of the view is occupied by fog. In the
final victory capture the outcome and restart key are legible, but
the army stacks into a small cluster beside the salvage label. In the final
defeat fixture's earlier production view, the flat Foundry silhouette,
two adjacent workers and their labels compete in a small lit area. The retained
SC2 outcome screen has a focal emblem, terrain material detail and a clear
action hierarchy. Inspect `artifacts/mineral-client-2026-12-05/frozen-plain-p0-frames/tick-4000-pick-0.png`,
its `frozen-stop-p1-frames/tick-0654-pick-5.png` counterpart,
`artifacts/mineral-line-victory-2026-12-05-victory.png`,
`artifacts/mineral-line-defeat-2026-12-05-opposing-production.png` and
`artifacts/outcome-sc2-reference-2026-11-17.jpg`.

The 128-square, 4,000-tick development-host crossing inspection on the
intermediate `107fd06be1b6101f` build found zero exact arrivals out of 200
and 500. Simulation p95/p99 were 2.584/3.059 and 3.413/3.833 ms.
`paired/scale-review.json` fingerprints those specific runs. This review
establishes deterministic small-game behavior and identifies a remaining
economy defect. Human interaction, production-quality visuals, reference
hardware, frame stability and physical network play need their own evidence.
