# December 7 independent development review

## Simulation and network

The independent simulation reviewer accepted the fix for the six-worker
opening on both Glass Reach starts. It gives the empty worker the 42 fixed
units of clearance seen in the original manual control. Across 916 nearby
six-worker timings, two more crews settled by tick 16,000 and none lost a
previous settlement. Of the cases settling under both builds, sixteen
finished earlier and twenty-two later. Eleven incompletes remain. The
permanent regression failed on the prior binary. Stop and Hold controls
kept the targeted worker and its cargo at the ordered position.

The routing specialist independently reviewed the primary agent's network
verifier. A later accepted Gather could conceal a rejected middle Gather
while producing the expected closing bank. The verifier now checks each
result at its execution tick. A deliberately invalid guest target was
rejected in a live 740-tick exchange. In the ordinary opening both actual
native peers exchanged seven inputs apiece. The peers and native readers
agreed on all 12,020 hashes, the final balances and each worker's receipts.
The solo fixtures and owner-local command archives are retained.

Detailed receipts are in `artifacts/six-review-2026-12-07/review.md`,
`artifacts/six-sim-2026-12-07/udp-review/verified.json` and the
`previous-six-audit`, `six-final` and `rejected-gather` subdirectories
of `artifacts/six-lockstep-2026-12-07`. These are loopback sessions.

## Client and presentation

The presentation specialist inspected the two final offline action
captures independently of their author. The damaged anchor and attacker
are visible with a beam between them. The counterattack frame shows all
five selected Striders at the Foundry, with four hulls overlapping.
The independent simulation reviewer also inspected the result screens.
Both communicate the outcome and restart key. The defeated player's
field is almost entirely dark and the surviving army crowds a site label.

In the final package's sixteen-second replay film the bank rises from
1,210 to 1,310 across the sampled action. The anchor label clears the
return route, but the mineral label can cross workers and the replay HUD.
An isolated repositioning experiment cleared one such overlap while
moving the label 3.69 world units from the deposit. It remains an
experiment. At maximum zoom-out after depletion the anchor nameplate's
edge also touches worker 9. The comparison against Blizzard's mineral
line shows clearer worker silhouettes, distinct patches and materially
richer terrain in StarCraft II. See `artifacts/six-client-2026-12-07/review.md`,
`final-mineral-line-comparison.jpg`, `final-views.json` and
`six-worker-return.mp4` in that directory.

## Remaining movement failures

The independent reviewer verified the last five salvage in an unassisted
opening can orbit for 345 cycles. A ReturnCargo input works in all 20
phases on both starts. The replay wait selector misses that moving miner.
The small 128-square crossing also reproduces a 26-tick oscillation with
only two enemy walkers. The reviewer compared 20,000 official Debug and
Release hashes across five variants and independently checked 40,000
pair sweeps. Delaying the guest by one tick lets both walkers arrive.
Both failures and their controls are retained in the roadmap.

## Performance

The performance reviewer checked the captured 1080p frames, host
fingerprints and raw samples. With 200 units, p95/p99 frame intervals
were 27.824/33.176 ms, with a median 1,730 draw calls. At 500 they were
88.324/98.682 ms with 4,170 draw calls. All 300 intervals per size
exceeded 16.67 ms. The separate 4,000-tick headless crossings measured
p95/p99 of 2.256/2.570 and 3.219/3.629 ms respectively, and no unit
reached its exact destination in either run. The measured host used an
RTX 2070 SUPER. Human input latency, reference-hardware performance and
shipping acceptance remain open.
