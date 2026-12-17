# Independent simulation foundation

`voidfront_sim` is C++20 with no Godot dependency. Coordinates are integer 1/256 world units; one `step()` is exactly 1/20 second. The default 32x24 Foundry map has two ridges and three passages, with six walkers per side. Construct a new `Sim(seed,count)` to restart; 1..250 units per side are supported. `Sim(seed,count,Map::Scale128)` constructs a real 128x128 terrain scenario with opposing formations and an eight-cell central passage. Map identity is fixed for the lifetime of a simulation and included in state hashes. The offline client exposes Scale128 through `--scale128` and `--units-per-team`. Native UDP peers can select Scale128 with `--map 1` or a matching replay. Both peers must agree on the map and roster size.

Submit commands for the current or a future tick before advancing it. IDs must exist and belong to the issuing player. Admission does not depend on unit health at receipt time; commands skip dead units at execution time. Submission sorts IDs; duplicate IDs are rejected. Positive sequence numbers are unique per player; tick order and sequence order must agree. Arrival order may vary. All commands execute in `(tick,player,sequence)` order. `state_hash()` serializes map identity, last applied sequences, RNG state and every executed authoritative field into FNV-1a, excluding pending receipts. `hash()` extends that checksum with queued commands. Simulation compatibility version 8 invalidates previous recordings; VFC command wire layout remains version 1. Wire coordinates are bounded to 0..32767 on each axis; Sim and lockstep receipt additionally enforce the selected map's bounds. Neither hash is a cryptographic integrity check.

Economy production: `TrainStrider=7` and `CancelProduction=8` use exactly one
structure ID and zero x/z operands. They cannot alias unit IDs on combat maps.
A completed owned Foundry charges 50 salvage and reserves one population slot
at execution, with up to five queued Striders and 12 live-plus-reserved units
per player. One unit takes 100 fixed ticks. Cancel removes the last queued item
and refunds its full cost; front progress is retained unless the queue empties.
The completed front waits if all eight perimeter exits are obstructed. Spawns
have monotonic IDs and enter the collision index before movement that tick;
existing units are never displaced to make room. Tombstones retain dead IDs,
and all queues reserve lifetime roster space within the 4096-entry limit.
Population, production and readiness rules are tested independently from actual
packaged gathering/construction/production replay evidence. Destruction loses
all remaining paid items without refunds, releases reservations, and clears
production progress and blocked-spawn flags. Production executes before combat:
a unit completed on the lethal tick has already spawned and survives independently.
Dead structures retain IDs and remove their navigation footprints immediately.

Protocol 14 adds `SetRally=14` on the economy map. Its operands are one or
more owned producer IDs and a fixed-point ground destination. Each living
producer stores its rally independently, including during construction.
New recruits receive a Move on the tick they spawn. If a friendly unit
occupies or is moving to that slot, the recruit takes a nearby formation
slot. Changing a rally affects subsequent spawns.

Economy combat uses enemy-unit priority, then nearest enemy structure footprint
distance with stable ID ties. Striders acquire buildings within six world units
of the footprint and fire within three; only AttackMove pursues them. Unit and
structure target IDs remain distinct and are both hashed. Workers cannot fire.
Destroying an anchor wins; simultaneous anchor destruction draws. Losing workers
does not end a match. After the result, gameplay is frozen, targets/movement are
cleared, and fixed ticks plus buffered command sequence receipts continue. Thus
already-scheduled inputs remain replayable but cannot spend/refund/move/attack.

The canonical command byte format is little-endian: magic bytes `56 46 43 01`, u32 tick, u32 sequence, u8 player, u8 order, u32 x, u32 z, u32 count, then count u32 IDs in strictly increasing order. Exact length, version, ID ordering, coordinate bounds, player/order values and list limits are validated before output is changed. Maximum list size is 256, future horizon 1200 ticks, pending queue 4096 commands. The lockstep wrapper closes commands into one immutable frame per player/tick, including empty input. Protocol 2 separates executed-state checksums from future input frames: a sender cannot know a future state hash when scheduling input. Both players' commands validate on a copy before a tick is committed, so an invalid second player cannot partially apply the first. Frames are bounded to 16 commands and 64 future ticks, with static ownership checks, strict canonical ordering and conflicting-duplicate rejection. The transport verifies tick-tagged executed-state hashes with bounded lag; the independent simulation contains no pacing clock. See `net/README.md` for separate-process transport and source content compatibility.

Move suppresses acquisition; attack-move acquires within six units and fires within three. Stop and hold stand and fire within range and stop immediately on the command tick. Retargeting abandons an obsolete waypoint immediately. Single-unit orders preserve exact valid fixed-point destinations; group orders still assign distinct cell centers near the click. Blocked requested points retain the existing nearest unblocked goal-cell assignment; an unreachable static route waits rather than reporting false arrival.

Group slots are enumerated once in Manhattan-distance rings with row-major ties, preserving the former exhaustive assignment while avoiding a complete map scan for every unit. Dead selected IDs consume no slots. An independent exhaustive reference checks both maps, border/ridge requests and 2/17/100/250-unit groups. Goal uniqueness is per command, not a global reservation across independent commands.

Static navigation uses a cached visibility graph over the two merged terrain ridges, expanded by square half-extent 64. Bounds shrink by the same clearance; exact tangency is allowed. Integer ceil-Euclidean edge costs and stable ties determine routes; all remaining waypoints and cache keys are hashed. Arbitrary-heading movement chooses nearby fixed-point samples nearest the projected 32-unit step, requires speed <=32 and progress toward its waypoint, and rechecks swept terrain clearance. Neighboring lattice choices prevent component rounding from trapping valid tangent routes. Per-heading quantization remains measurable; this is not exact real-valued uniform speed.

Unit collision uses stable sequential iteration and conservative square swept bounds of other live units (both their tick-start and current positions). A tick-start spatial index returns ascending IDs; queries expand by both participants' maximum displacement for collision and by prior movement for targeting. Its flat bucket entries and shared per-tick scratch vectors avoid per-bucket/per-unit allocation churn.

After two blocked ticks, a unit can plan a local maneuver around the first blocking sweep: four padded corners, at most two segments, twelve candidate corner pairs, integer costs and a right-hand tie preference. Every actual step rechecks current swept clearance. Paths reserve no future space; waiting, pending detours and route cache keys are hashed. Pursuit updates preserve local avoidance; explicit Stop/Hold/retarget clears it immediately. Completing or abandoning a detour refreshes the global route. A stationary unit occupying the actual destination is waited for, never pushed or reported as arrival. Seven small fixtures cover stationary blockers/chains, a swap, moving blockers, Stop/retarget, occupied goals and avoidance activation while chasing a moving target. They do not establish successful pursuit, arbitrary crowd deadlock resolution, choke/stream robustness or dynamic construction. Many simultaneous retries remain a scale concern. Static route quality must not be presented as dynamic crowd acceptance. Damage remains accumulated after iteration, with existing side-dependent acquisition timing. See `.voidfront-agent/navigation-contract.md` for geometry limits, independent reference and predeclared route tolerance.

`make_ai_commands` uses Gather, Build, TrainStrider and AttackMove through the
public command interface on Economy. It starts with workers/anchor and zero
salvage, funds a forward Foundry, restores an interrupted builder, keeps idle
workers harvesting and sends produced Striders toward the enemy anchor. It is a
bounded small-match opponent, without technology, scouting/fog, tactical
counterplay or balance acceptance. Foundry/Scale128 retain unit-elimination
skirmish behavior. Economy networking, queued orders, flux, technology, fog,
general production crowd routing and reconnect remain open. Network tick
exchange, timeout and desync diagnostics exist in a headless loopback harness;
two packaged loopback clients are integrated, with physical-network and full-match
gates still open. Neither in-process decoded-command tests nor separate file
replay processes establish network behavior.

`voidfront_headless --map economy --profile economic-ai --ticks 6000` runs player
1 AI against a passive player 0. The default `--profile ai` runs both AIs. Both
profiles support canonical recordings, hash traces and metrics. `match_tests`
covers real unmodified-start economy command/replay matches, plus explicitly
injected boundary fixtures for target priority, simultaneous kills, destruction,
navigation recovery and commands arriving around terminal victory. Fixture
success is not evidence of human play or complete small-match acceptance.

Standalone build: `cmake -S sim -B build/sim -G "Visual Studio 17 2022" -A x64`, then `cmake --build build/sim --config Debug -- /m:1` and `ctest --test-dir build/sim -C Debug --output-on-failure`; repeat Release. On this host normalize duplicate PATH/Path environment entries before CMake/MSBuild. The headless harness accepts `--ticks`, `--units-per-team`, `--seed`, `--trace`. It prints hash and p95/p99 wall-time microseconds for both the whole run and only ticks before victory; timing is measured outside authoritative code and includes AI/command work but excludes trace hashing/writes. Trace rows are tick plus state hash. Timing a small prototype map does not satisfy the 128x128 production performance gate.

Persist canonical inputs with `voidfront_headless --ticks 2000 --seed 42 --record match.vfr --trace original.trace`. A separate `voidfront_headless --replay match.vfr --trace replay.trace` process reads setup from the file and generates no AI inputs. Replay cannot be combined with explicit seed/unit-count/tick-count or recording. Commands are submitted at their recorded execution tick; this harness currently records only immediate AI commands and does not represent receipt timing of future network packets.

The standalone recorder writes VFR3 for all maps. Its 36-byte header contains the magic bytes `56 46 52 03`, followed by little-endian u32 protocol, seed, units per team, ticks and command count, then the u64 authoritative content ID and u32 map ID (0 Foundry, 1 Scale128, 2 Economy). Each command has a u32 payload length and canonical command bytes. Commands appear in increasing tick/player/sequence order before the declared end. Limits are 64 MiB, 100,000 commands, 1–250 units per team, 1–10,000,000 ticks and 30–1050 bytes per command. The reader checks truncation, trailing data, protocol, content and map bounds. Both older containers imply Foundry. VFR2 has a 32-byte header with a content ID. VFR1 has a 24-byte header and only identifies the protocol, so a legacy recording can play differently when the rules change. Use its original build to reproduce historical outcomes. Use `--hash-mode state` to compare executed states with network peers. The default `full` hash also includes pending input.

Scale diagnostic: `voidfront_headless --map scale128 --profile crossing --units-per-team 250 --ticks 4000 --record crossing.vfr --trace crossing.trace --samples crossing.csv --metrics crossing.json`. Other profiles are `repeated`, `moving-blockers` and `ai`. Replay owns map/setup/profile and cannot be combined with setup options. Every input/output path must differ, including hard-link and Windows case aliases. JSON retains setup geometry, each unit's initial/final/assigned positions, first motion, pending idle tails, and raw per-tick nanosecond samples. Each unit also reports its final `routing` state: next waypoint, effective route goal, blocked-tick counter, remaining static path and local detour. These diagnostic copies distinguish a stalled route from a completed canonical destination; reporting does not advance or alter the simulation. `step_ns` includes command execution plus the complete Sim step; `harness_ns` additionally includes input generation/admission and recording writes. Hashing, full ledger writes, and metrics reporting are outside these samples. Peak resident memory is process-wide on Windows; zero on an unsupported platform is unavailable, not a passing result. First motion is measured once per run, not per-command response latency.

`tools/verify_scale.py` runs actual 200/500-unit scenarios for all 4000 ticks, independently validates canonical goal assignment and complete swept motion, compares Debug playback plus ten Release repeats, and retains all unfinished/dead IDs. It reports performance and progress separately. A passing replay/safety audit with stalled armies is a failed crowd gate. The fixed terrain is a diagnostic scenario, not a finished representative production map. `tools/verify_scale_inputs.py` covers malformed VFR3/setup conflicts, output preservation and intentional ledger corruptions.

Process verification: `pwsh -NoProfile -File sim/verify_replay.ps1 -Executable build/sim/Release/voidfront_headless.exe -OutputDirectory build/sim/replay-evidence`. The script compares full record/replay traces, verifies empty-input playback has no AI, and requires nonzero exits for malformed headers, truncated frames, excessive limits, out-of-range command ticks, foreign ownership and trailing data. Repeat with Debug and compare configuration traces. These are separate file-playback processes, not a network transport test.

Opposing Move orders can request a local visibility search after one
second of waiting. Allies can also request this search when both
have waited that long and the requester is within four tiles of its
goal on both axes. Up to eight searches run per tick in blocked-age
order, breaking ties by entity ID. Terrain and expanded swept footprints
share a cap of 16 rectangles. If all four square searches exceed that
cap, a final window extends 576 coordinates to the front and sides and
256 behind the mover along the dominant axis toward its assigned slot.
The same clipped bounds govern footprint collection, terrain capacity
and the graph. The route targets a 512-coordinate prefix. No partial
set of footprints is used. A distant waiting rank outside either
walker's contact range no longer prevents a pair from staggering
detour retries. Actual steps still check every relevant live sweep.

After ordinary movement and combat decisions, unfinished Move units
that have not moved may retry their current waypoint as an atomic
dependency transaction. Exact relative sweeps replace the conservative occupied
sweep box for this retry, so tangent followers can advance together. Stop, Hold,
AttackMove, arrived units and already moved units remain immutable participants;
other units' actual full-tick sweeps are checked. Transactions contain at most
32 units, with at most 16 roots and 2,048 candidate attempts per tick. Stable
identity order and tick-based root rotation determine the search. All tentative
members roll back together on failure; the complete transaction is revalidated
before commit. A successful retry restores its pre-search detour rather than
retaining a speculative diversion installed by the ordinary failed step.

After a one-second wait an allied blocker may yield by just enough
to make a normal step tangent. If the requester has waited less than
a second, only its final unqueued Move step qualifies, and the yield
must reduce the blocker's Manhattan distance to its own goal. The
requester itself is excluded from the surrounding traffic wait check.
The yield still needs a clear sweep and cannot push a third walker.

After a failed scheduled detour retry, offset opponents less than
one stride from contact can trigger a slide. Both must be waiting
on Move orders. The requester checks for flowing Move traffic within
six tiles, then tests up to three tangent turns within one tile.
Each turn must leave a full diameter clear ahead. Another footprint
on that leg extends the turn to its outside edge. Both legs must
advance toward the assigned slot without overshooting either axis.
The route uses the ordinary detour queue. Live movement can still
close the lane and stop the walker. See offset_face_orders for
interruption, queue preservation and a Hold versus moving opponent.

These are bounded local maneuvers. Full opposing-stream routing and goal
redistribution remain open. Default crowd regressions include both six-unit tangent convoy
directions, blocked Stop/Hold leaders and mid-convoy canonical retargeting.
`voidfront_crowd_tests <ledger.csv> --redistribution` is a deliberately separate
acceptance probe for six reversed goals; failure keeps that requirement open.
Transaction-cap exhaustion and arbitrary dependency cycles are not claimed solved.

## First playable economy increment

`Sim(seed, count, Map::Economy)` uses the 32x24 field with exactly three workers
per player, two command anchors and finite 2,000-salvage deposits. Count remains
validated but does not alter this authored setup. Headless `--map economy` and
VFR3 replay map ID 2 select it; the packaged offline client defaults to it.
Network sessions still select the combat Foundry map. Economy multiplayer,
unit production, economic AI, technology, fog and anchor victory remain open.

Orders 4/5/6 are Gather, ReturnCargo and Build, using existing canonical x/z
coordinates. Resource and placement conditions are evaluated at application,
so an unaffordable or occupied-site command is a deterministic reported no-op.
Workers extract one salvage per ten work ticks, carry ten, return to their own
anchor and repeat. Stop/Move keep carried resources. Explicit ReturnCargo banks
cargo then stops. Resource state, worker tasks, deposits, structures and last
execution result/sequence are hashed; protocol 6 rejects old recordings.

Build snaps to cell center, checks own-anchor range (eight units), resource
cost (100), bounds, terrain/deposit/structure spacing, live unit clearance and
reachable worker access before creating a blocking two-unit-square foundation.
At most 30 structures are accepted. The lowest living selected worker builds
for 100 adjacent work ticks; other selected workers keep their tasks. Stop
leaves progress intact. Build on the same unfinished site resumes without a
second cost. Navigation is rebuilt and all routes invalidated on insertion.
Occupied service slots are reconsidered on staggered deterministic 20-tick
checks; no worker is pushed or teleported. General crowd liveness remains open.

`voidfront_economy_tests` covers conservation, depletion, ownership/stale input,
apply-time failure, competing same-tick purchases, interruption/resume,
held service blockers, dynamic-foundation routing and receipt-time independence.
The dynamic-route test starts its Move after the foundation exists; insertion
midway through an existing route is source-reviewed, not a dedicated regression.
`tools/verify_economy_capture.py` audits packaged snapshot conservation and
independent full-tick sweeps, binds actual InputEvents to VFR3 commands, and
compares every hash with Debug playback and ten Release repeats.

Flux and research: Economy deposits carry `kind` (0 salvage, 1 flux); two 1,000-flux deposits sit on the central
crossing. Gathered cargo keeps its kind and is credited to the matching bank; ordering a worker with other-kind cargo to a
deposit delivers that cargo first. `Research=9` takes exactly one owned completed Foundry ID and zero x/z, charges 50 flux and
runs a 200-tick player-wide Hardened Plating timer (rejects: InsufficientFlux, AlreadyResearched). Striders gain +50 hp when it
completes and spawn with it afterwards. Flux banks, research state, deposit kind and cargo kind are hashed (protocol 10).
Combat-map lockstep rejects Research like other structure orders. The AI assigns a worker to flux when the deposit is visible and another worker can gather salvage. A miner can continue an assigned trip through fog. Each team remembers deposits it has seen empty. On Glass Reach, an AI whose home salvage is exhausted can scout the opposing start before committing workers to its deposit.
