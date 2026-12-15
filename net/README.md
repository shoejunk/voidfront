# Lockstep transport milestone

`voidfront_peer.exe` is a Windows loopback UDP evidence harness. Each process
supplies its own player's inputs. The peers exchange scheduled turn frames,
verify the hash of each executed tick and advance the standalone simulation.
The default provider generates AI commands.

Pass `--input-replay path.vfr` to supply the local player's recorded commands
at their original execution ticks. The peer takes the map, seed, unit count
and tick limit from the file. Both players can use the same recording, or
each can supply its own side of the match. Remote orders arrive over UDP.
A side with zero recorded orders sends empty frames. Live session rules
apply, including empty startup frames, at most 16 commands per player per
turn, and an immediate finish at an economy victory. The supported maps are
Foundry, Scale128 and Economy. Economy starts with three workers per player.

Run `python tools/verify_opposing_pair.py --out artifacts/pair-crossing`
to exchange simultaneous Move orders in the 128-square central passage.
The verifier checks both walkers against their exact destinations and audits
terrain and unit clearance throughout the crossing.

To rerun a network recording with the Debug and Release peers and compare
every applied command and confirmed tick with both standalone readers, run
`python tools/verify_peer_replay.py match.vfr --out artifacts/peer-playback`.
Pass the original `--input-delay-ticks` if its opening orders precede the
default two-tick delay. The verifier gives each peer a file containing only
its own commands and checks that both peers reconstruct the full archive.

An archive can hold 100,000 commands and 64 MiB including its header.
If a combined turn would cross either limit, the peer ends the session
and finalizes the archive and hash trace at the last whole turn that fit.
The error gives that tick. The report also counts the turn the simulation
had already executed when its recording filled.
Run `python tools/verify_peer_record_limit.py --out artifacts/peer-record-limits`
to exercise both limits with the Debug and Release peers. Each source stays
within the input limits. The check reconstructs the last complete turn from
both senders' original inputs and replays each resulting archive.

Build/test from the repository root with `./tools/verify.ps1 -Network`, or run
`python tools/verify_network.py` after building both configurations. Evidence is
written to a fresh timestamped directory under `artifacts/network/`, including
`run.json`, `summary.json` and per-case logs, peer reports,
canonical input recordings and tick/hash traces. The harness checks distinct
peer PIDs, compares every executed tick across configurations/impairments, replays
each recording in the opposite configuration, and runs ten repeated playbacks.
The relay uses real UDP sockets, not calls into either peer simulation. Seeded
per-direction random streams choose loss, jitter and duplication; actual packet
counts and relay delays are recorded. OS scheduling means exact packet histories
are not reproducible; canonical applied inputs and resulting state traces are.
Each run records UTC times and SHA256 fingerprints of both peer and replay
executables. An explicit `--out` must name a nonexistent directory, so failed
reruns cannot inherit an old successful report. Case failures print immediately
while other bounded workers finish. The relay counts and tolerates Windows UDP
connection-reset notifications from endpoints that have not bound or have closed;
all other socket errors remain fatal and peers retain progress timeouts.

The transport checks protocol, source content identity, session, player assignment,
seed, unit count and requested tick count in every datagram. The handshake also
requires identical input delay. It binds exclusively
to `127.0.0.1`, accepts only its configured endpoint, retries unacknowledged frames,
and pipelines future input without waiting for receipt ACKs to execute a turn.
Missing frames stall authoritative advancement. No-advancement timeouts report the current
tick; duplicate traffic cannot keep a stalled match alive indefinitely. Each peer
confirms every executed checksum, compares and acknowledges terminal state hashes,
and lingers for a timeout interval
to answer retransmitted terminal packets. Finite packet loss can still cause a
disconnect; successful local termination cannot guarantee the remote peer received
every final ACK under an indefinite one-way partition.

The CLI peer's JSON `watchdog` object records local diagnostics only.
`poll_gap_ms` measures the final interval between active poll entries.
The first interval begins at session construction. `max_poll_gap_ms`
includes setup and terminal linger, with `max_poll_gap_tick` giving the
executed tick count at the end of that interval. Each gap includes the
preceding poll's work and time outside the adapter. A gap alone cannot
distinguish local simulation work, caller delay or OS scheduling.

On timeout, compare `timeout_progress_age_ms` to `timeout_ms` and the
final poll gap. Progress includes execution and newly confirmed states.
`timeout_remote_frame_buffered` reports whether the next remote turn was
already accepted before the watchdog check, which precedes socket draining.
This field is null when no turn remains. Both timeout observations are null
if the watchdog never fired. `last_frame_tick` and `last_checksum_tick`
identify the latest received valid peer frame and checksum in arrival order,
including matching duplicate packets. They start at null, can go backwards
and do not imply contiguous or mutually confirmed progress.

The core frame buffer in `sim/lockstep.*` supports 64 future ticks and 16 commands
per player/frame. Transport protocol 2 removes the impossible requirement for a
future input to contain its preceding future state hash. Kinds 6/7 carry separate
executed-state checksums and acknowledgements (u32 state tick, u64 hash). An input
receipt ACK confirms bytes received; a checksum ACK confirms compared execution.
The verification window permits at most 16 executed ticks beyond contiguous
mutually confirmed state. Missing checksums eventually stop execution even while
future inputs arrive. This detects divergence with bounded delay rather than
requiring a round trip before every step.

`--input-delay-ticks` schedules commands sampled from deterministic state tick t
for command tick t+delay (1..16, both peers must agree). The initial delay frames
are empty. Samples are taken once per source tick and never depend on packet
arrival order. Transport pacing targets one step per 50 ms; clocks and timing
samples remain outside `sim/`. Changing delay changes the canonical input stream,
so cross-impairment trace comparisons use the same delay. The suite retains the
two-tick profiles and adds a four-tick 160 ms RTT profile with its own clean
control. Controls use the same player/build assignment as their impaired case.
Four ticks are an experiment, not an automatic delay negotiation policy; both
peers must still be explicitly configured to agree. The default remains two.
Before accepting any canonical input, each peer requires all initial remote empty
frames and receipt acknowledgements for all its own initial empty frames. It
continues retrying during this readiness phase and times out if it cannot finish.
`session_ready_ms` / `startup_duration_ms` expose that wait separately; source-zero
command samples remain in the measurements with their actual creation times.
This establishes local buffer readiness, not simultaneous clocks or a shared
wall-clock start. Ordinary deadline phase correction can shorten an interval;
actual missing-data stalls and fully missed slots reset the pacing deadline.

This is protocol and generated-command timing evidence, not human input-response,
playable multiplayer, reference hardware performance, LAN/Internet transport or
a 30-minute complete-match soak. `vf::net::Session` extracts the peer's transport
state machine into a reusable library; Godot integration, match setup and UI
remain open. Authentication, NAT traversal, reconnect,
resynchronization, packet fragmentation and hostile remote networking are absent.

Manual paired process invocation (separate terminals):

```powershell
./build/windows/Debug/voidfront_peer.exe --player 0 --port 42000 --remote-port 42001 --session 42 --ticks 1000 --trace artifacts/p0.trace --record artifacts/p0.vfr --report artifacts/p0.json
./build/windows/Release/voidfront_peer.exe --player 1 --port 42001 --remote-port 42000 --session 42 --ticks 1000 --trace artifacts/p1.trace --record artifacts/p1.vfr --report artifacts/p1.json
```

The automated relay additionally tests 0/80/160 ms configured RTT, up to 20 ms
one-way jitter, 1% random loss, duplication, deliberately dropped ACK/terminal
packets, withheld startup ACKs/frames/checksums, incompatible protocol/content/input delay,
desync and disconnect. Lagged verification can let peers end at different bounded
ticks after a fault; each applied prefix is replayed and their common prefix must
agree. Desync diagnostics identify the mismatched executed-state tick.
Use `--ticks` and `--jobs` on `verify_network.py` to control duration/concurrency.
Cases run serially by default. `--suite delay-study --ticks 1000` runs only six
matched clean/impaired profiles (80 ms at two ticks; 160 ms at two and four ticks)
and requires one worker. The full suite includes those controls and the existing
fault regressions. `matched_delay_comparisons` records per-player clean/impaired
metrics and observed differences, without converting an improvement into target
acceptance. Each distinct delay has its own trace hash and ten repeat replays.
Concurrent cases are correctness tests; elapsed times are not isolated benchmarks.
Peer reports now distinguish missing-data stalls from scheduled waits, expose
tick timestamps and command generation/application events, and record bounded
backlog peaks. The verifier recomputes rates/percentiles from raw samples and
checks source-to-execution tick mapping. Pacing excludes startup and terminal
linger. Command timing starts at generated canonical input; sparse tick-aligned
AI commands omit the human polling phase, client dispatch and presentation.
`summary.json` records strict timing-target booleans separately from protocol
success; a passing protocol suite does not silently accept a missed budget.
Every timing event is checked against every applied local command in the VFR2
recording, including failure prefixes; omitted/duplicated/reordered samples fail.
Use `--jobs 1` to measure cases without other network cases running concurrently.
The withheld-frame fixture watches executed checksum packets to reject advancement
beyond the held turn; future input transmission is expected during a stall.

Network recordings use VFR2: the VFR1 24-byte header with container byte 2 followed
by an 8-byte little-endian authoritative source content ID, then the same canonical
commands. The ID is the leading 64 bits of a SHA256 over normalized authoritative
source/header contents, generated during CMake configuration. It is a compatibility
tag, not a security/authentication mechanism. Whitespace-only source edits also
invalidate compatibility. Failed sessions finalize their applied input prefix;
zero-tick failures are intentionally not playable replays. Replaying records with
`voidfront_headless --replay ... --hash-mode state --trace ...` compares executed
state independently of future input receipts. Legacy VFR1 files retain their
protocol-only compatibility and default full-hash behavior.

## Nonblocking session adapter

`net/session.hpp` exposes a single-threaded `Session` with explicit Handshake,
Readiness, Running, Stalled, Finishing, Complete and Error states. `poll()` uses
nonblocking UDP, drains at most 256 datagrams and advances at most one tick. It
does not sleep or wait for a peer. Callers must poll frequently; arbitrary provider
work, simulation work and OS scheduling mean this is not a wall-time guarantee.
The CLI owns its scoped 1 ms Windows timer request and Sleep(1) loop. A client
must validate its own cadence, rendering cost and input response.

The caller supplies a canonical command provider; the CLI explicitly supplies
the existing AI. After readiness, the provider receives read-only source state,
local player and sequence counter. The adapter schedules and validates its output.
Empty output closes an empty frame. A client can drain queued input here, but
must retain original input timestamps externally: current generated-command
timing starts after the provider returns and excludes queue residence, provider
execution cost, human polling phase and presentation.

Read-only simulation/statistics expose state for snapshots and status UI.
`applied_frames()` contains just the most recent poll's executed tick, in player
order, including a tick whose subsequent checksum comparison fails. Consume it
before the next poll to preserve a replay prefix. The CLI owns recording and
reports, independently of the session. Cancel is a local error state; it closes
the socket immediately and the remote peer subsequently times out. Errors,
completion (after terminal retry linger), and destruction also release WinSock
and the exclusive bind. The adapter retains match-bounded histories and metrics;
it is not a constant-memory production networking implementation.

### Fresh-session endpoint reuse

Callers must agree a fresh nonzero session identity before starting another
match on the same endpoints. A full transport envelope with valid magic and a
different identity is discarded before its compatibility fields or payload are
interpreted. It cannot join, acknowledge, advance or refresh the progress timeout.
Current-identity protocol/content/player/settings/input-delay errors still fail.
Malformed envelopes still fail; this is session isolation, not authentication.

`python tools/verify_session_reuse.py --out artifacts/session-reuse-UNIQUE`
launches two successive Debug/Release peer pairs on the same ports and changes
the externally agreed identity and seed. During the second pair it injects all
seven authentic captured packet kinds from the prior pair through the configured
remote endpoint, repeatedly and reordered. It binds both traces to opposite-build
replays and saves executable fingerprints and raw packet witnesses. Native
session tests separately cover stale-only timeout and current-identity errors.
This is a transport prerequisite; coordinated setup/rematch negotiation and its
packaged player flow remain unimplemented.
