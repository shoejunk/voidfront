# Independent movement review, December 9, 2026

Reviewed the MSVC candidate with content `bc46bc6c366470c0` against
frozen baseline content `803da6fd2629578b`. The original three active
walkers all stop at tick 389 and are still short of their goals at
4,000 on both baseline readers. The candidate changes the first state
at tick 411. Units 2, 3 and 4 settle at 807, 788 and 777, with full
health. The simultaneous control retains its full previous trace and
arrivals at 769, 758 and 762. The back-two input that previously stalled
also clears under the candidate. The six-walker host-plus-seven input
goes from three to six arrivals, last at 811. The neighboring
host-plus-eight input retains its full previous trace and last arrival
at 790.

MSVC Debug and Release agree for all 24,000 ticks across the six
recordings. An independent ledger verified 112,028 unit samples for
canonical goal slots, movement limits, full relative swept clearance,
terrain clearance and stationary orders. The replay files used for this
comparison retain every original command byte and carry the candidate's
content ID in the header. See
`artifacts/wall-review-2026-12-09/movement/probe/replays.json` and its
`fixture` and `six_walkers` directories.

The candidate keeps the padded corner order and tie-break. Only a
failed padded search between opposing Move units with 20 accumulated
wait ticks can try the exact corners. The exact route checks the
onward leg against current terrain and occupied sweeps as well as the
corner approach. The blocker follows its own order, and each later tick
checks movement against live sweeps. Eligibility is limited to opposing
Move orders.

## Independent sweep

The review ran 529 canonical-input cases through 1,650 ticks or settlement.
The test varied which side owned the solo walker, both sides' destinations
and departure order, and ran separate controls that reissued Hold, Stop
or AttackMove at 390. Its integer interval test verified 3,458,311
candidate relative unit sweeps and 3,868,326 terrain sweeps.

| Orders | Cases | Fully arrived before | Fully arrived after | Shared completions later |
| --- | ---: | ---: | ---: | ---: |
| Three active Move walkers | 350 | 344 | 348 | 0 |
| Six active Move walkers | 125 | 112 | 125 | 8 |
| Late Hold | 18 | 12 | 12 | 0 |
| Late Stop | 18 | 12 | 12 | 0 |
| Late AttackMove | 18 | 0 | 0 | 0 |

No case lost an arrival or a survivor. The eight later six-walker
completions took 7 to 94 additional ticks. The two largest changes were
851 to 945 ticks. All 54 late-order controls retained their aggregate
state hash over the observed ticks. All 571,781 individual state hashes in
18 historical guard games matched. The 200- and 500-unit dense opposing
crossings also retained their complete 4,000-tick traces and zero
arrivals. See `artifacts/wall-review-2026-12-09/movement/{sweep.cpp,baseline-sweep.csv,probe-sweep.csv,probe/sweep.json}`.

These checks support the change for the observed small wall crossing.
Dense crossing liveness remains open. Eight tested groups take longer,
and the 1,650-tick cutoff and sampled departures leave other states
uncovered. Frame cost, human controls and physical networking require
separate evidence.

## Remaining 26-tick crossing cycle

On Scale128 with two units per owner, order player 0's units 1 and 2 to
(27776,15104) at tick 2. Their exact slots are (27776,15232) and
(27776,14976). Order player 1's unit 4 to (5248,15360) at tick 3.
Unit 3 stays at spawn. The three active walkers repeat their positions
every 26 ticks from 399 through 4,000. Issuing both orders at 2 yields
arrivals at 767, 782 and 771. Issuing the guest Move at 1 also stalls.

At tick 600 unit 1 is at (16414,15582), unit 2 is at (16264,15584), and
unit 4 is at (16552,15584). With the other footprints frozen, the
independent open-rectangle test clears unit 4 from there to
(16552,15454) and then directly to (5248,15360). The second leg starts
tangent to unit 1's expanded footprint. In live simulation unit 4
installs a padded north detour at tick 601. All three translate north.
At tick 607, unit 1 is at (16408,15440). Its conflict rectangle is
x=16280–16536, z=15312–15568, blocking unit 4's horizontal leg from
(16558,15438) toward (16270,15438). Unit 4 replaces that leg southward at
614 and the positions recur. All three have at most eight consecutive
stationary ticks in the recording. The fallback for a stationary jam
cannot address this moving cycle at its 20-tick threshold.

A one-fixed-unit Move west by unit 1 to (16413,15582) at tick 600, then
its original exact slot at tick 601, stays within the same canonical
Move interface. Unit 1 then takes the south leg instead of joining the
northward movement. Units 1, 2 and 4 settle at 974, 1,005 and 988 with
full health. Twenty-seven Hold/reissue controls also released the
column, but each caused eight damage, so they are a different combat
case. The ordinary, one-unit Move, simultaneous and guest-early
recordings matched both MSVC readers across 16,000 complete replay
ticks plus 18,334 ticks across 30 shorter prefixes. The source VFRs
and the exact per-tick evidence are in
`artifacts/wall-review-2026-12-09/movement/remaining-probe`, including
`guest-late.vfr`, `move-u1-at600--1-0.vfr` and `cycle.json`.
