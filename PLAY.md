# Voidfront — salvage outpost

Launch `Voidfront.exe` beside its .pck and DLL. The default offline mode uses a 64 x 48 battlefield (four times the former area), with your outpost in the northwest and the opponent in the southeast. It starts with three workers, a command anchor and a finite salvage deposit for each side. The opponent gathers resources, constructs a Foundry, researches plating, trains Striders and Lancers, and attacks through the same simulation commands. Destroy its command anchor while protecting yours. Faction breadth, production art and balance remain unfinished.

- A skirmish setup screen opens first: Tab toggles the Economic AI or a passive opponent, Left/Right change the match seed, Enter starts. R restarts with the chosen settings; M returns to setup (offline only).
- Left click selects a worker, anchor, deposit or Foundry. Drag selects units. F1 selects your living workers; F2 selects your living army, so army orders leave miners working.
- Select a Command Anchor or Foundry and right-click the ground or minimap to set its rally point. New units move there when they spawn. Shift-click adds or removes producers. A selection box containing only friendly structures also selects them together. Selected producers show a gold flag and a dashed line to their destination.
- Select a friendly unit or structure to open its command card in the lower left. Click Gather and then a deposit, or Build Foundry and then a site near your anchor. Select a completed Foundry to train units, research Hardened Plating or cancel the last queued unit for a refund. Hover over a dimmed button to see what it needs. Cancel or Esc leaves targeting mode.
- Select workers and right click a salvage deposit. They mine, carry up to 10 salvage each, return it to your anchor, and repeat until the deposit is depleted.
- Choose **Return to anchor** on the worker card or right click your anchor to withdraw selected workers. They deliver any salvage or flux they carry and stop at the anchor.
- Select your command anchor and click **Train Worker** or press **W**. Each worker costs 50 salvage, takes five seconds and uses one population slot. Click **Cancel last unit** or press **X** for a full refund. The new worker appears beside the anchor and can gather or build immediately.
- With workers selected, press B and click a valid site to construct a Foundry for 100 salvage. Green preview means affordable and geometrically valid; red means blocked or unaffordable. Sites must be within eight world units of your anchor and leave clearance around structures, deposits and terrain. Construction takes five seconds of worker activity after arrival.
- S stops work without losing carried salvage or an unfinished foundation. Right click an unfinished Foundry with workers selected to resume it without paying again.
- Select your completed Foundry and press T to train a Strider for 50 salvage. Each unit takes five seconds, and a Foundry holds up to five queued units. The population cap is 12, including living workers, Striders and reserved queue slots.
- With a Foundry selected, X cancels its last queued unit and refunds 50 salvage. Remaining active training keeps its progress; canceling the only unit clears progress. A blocked exit keeps the completed unit queued: move nearby units to open space.
- Select a newly produced Strider and right click to move it; A then click attack-moves, S stops and H holds. Right click an enemy building to attack-move toward it; nearby enemy units can take priority, so this is not a target lock.
- Shift + right click queues movement; A then Shift + left click queues attack-move. Each unit holds four pending legs beyond its active destination. Selected units show numbered destinations: 0 is active, 1-4 are pending; cyan means move and amber means attack-move. Dashed lines join destinations and may cross terrain the unit will route around. A full queue ignores extra legs. Stop, Hold and ordinary replacement orders clear it; deselection hides the markers.
- Scout the cyan flux deposits and send a worker to gather. Select a completed Foundry and press G to research Hardened Plating for 50 flux. Once complete, L trains a ranged Lancer for 75 salvage and 25 flux; X refunds both resources when canceling a queued Lancer.
- Destroyed buildings disappear from the field and minimap. Losing a Foundry loses its paid queue without a refund. Destroying a command anchor ends gameplay and displays victory or defeat; workers alone cannot shoot buildings.
- Escape or right click cancels placement. R restarts the economy, clears selections and control groups, and starts the opponent again.
- Ctrl + 0–9 saves a control group; 0–9 recalls it. Ctrl + Shift + number adds to a group; Shift + number adds a group to selection. Groups clear on restart.
- Pan with the arrow keys, a middle-button drag, or a click or drag on the minimap. Hold Shift to pan faster with the keys. At the scroll limits, the top map edge sits below the status panel and the bottom edge sits above the command card and minimap. Home returns to your anchor. The mouse wheel zooms and the minimap outline shows your view. Close the window to quit.
- Hold Space during play to hide the interface and click the ground beneath the command card or minimap. Release Space to restore the interface. Your selection stays active.
- Explore with workers or Striders: unexplored ground is black, explored ground outside current vision is dim, and nearby terrain is fully visible. Workers reveal a seven-unit radius, Striders nine, anchors ten and Foundries seven. Team vision is shared; ridges currently block movement but do not block sight.
- Enemy units, structures, deposits, labels, health bars and minimap markers are hidden outside current vision. Explored terrain remains known, but hidden buildings are not shown as remembered silhouettes. Moving the camera reveals nothing. Use right-click movement or A + click to scout dark terrain; R clears exploration for a new match.
- The AI uses the same vision sources and commands. It can raid the known opposite starting location without first seeing the anchor. Full fog-aware strategic scouting remains future work.

The HUD shows resources, carried salvage, costs, construction, production queue/progress, live and reserved population, and purchase rejection or blocked-exit feedback. Workers reuse the existing walker mesh, and buildings/deposits are readable blockouts, not finished production art. Crowds, audio, animation polish and performance acceptance remain unfinished.

## Watch a replay

Press **P** on the skirmish setup screen. Choose a viewpoint and open a
`.vfr` file. Escape returns to setup with your opponent and seed settings.
The package includes `glass-reach-opening.vfr`, the first minute of a
seed-42 game between two economic AIs.

Launch the packaged game with a local recording. Use its absolute file path
when starting outside the folder that contains it.

```powershell
./Voidfront.exe -- "--replay=C:\matches\final.vfr" --player=1
```

Player 0 is the default viewpoint. Economy replays show that player's
fog of war. Space pauses or resumes. While paused, press N to advance
one simulation tick (50 ms) and inspect the walkers at their recorded
positions. Select one unit to read its number and order. When units
overlap, hold **Ctrl** and click the same spot again to cycle through
nearby units on your side, nearest first. A plain click returns to
the closest unit. For Move and Attack Move,
the readout shows whether the unit moved on the displayed tick. A white
border marks the selected unit's health bar. While paused, its single
destination appears as a ring. Numbered markers show queued destinations
in order. R restarts playback. Selection, pan, minimap navigation and zoom
are available throughout the recording. Select a single unit and press **F**
to follow it across the map. This works while playing, paused or stepping.
Press F again, pan, click the minimap or press Home to release the camera.
For a worker on Gather, the readout distinguishes travel, mining and waiting.
Pause to see the worker's destination if the deposit or anchor slot is visible.
If it waits short of that point for a second, the readout shows how long
it has been still in the recording. Select several workers to see how many
have been waiting for at least a second and the longest current wait.
Press **Tab** to select and follow each waiting worker on your side in
unit-number order. Its number appears in the selection panel. **F1** selects
all your workers again. Pausing playback freezes the timer.
After a delivery, selecting that worker shows the resource, amount and tick
of its most recent deposit.
At the last recorded tick the camera stays active for inspection.
The viewer accepts the same VFR files as the native reader. Protocols
must match, and VFR2 and VFR3 also require a matching content ID.
Legacy VFR1 files contain no content ID and play with the installed rules.

For a diagnostic capture, add `--report=C:\matches\new-report`.
Supply a new directory under an existing parent. The game writes the
per-tick hash trace, final snapshot and rendered PNG, then exits.

## Combat skirmish

Launch `./Voidfront.exe -- --skirmish` for the existing six-versus-six offline combat trial. Enemy attack orders begin after five seconds; eliminate the opposing team. Right click moves, A then left click attack-moves, S stops and H holds. R restarts that skirmish.

## Large offline field

From the package directory, launch `./Voidfront.exe -- --scale128` for the
128x128 terrain field with 250 walkers per side. Use `--units-per-team=100`
with that option for 200 total walkers. Controls are the same; R preserves the
large map and chosen population. The camera starts over your army; arrows pan
across the field and the wheel zooms out for an overview. The minimap shows the
whole map. Enemy combat AI starts after five seconds.

This field exposes the existing scale scenario for offline play and diagnosis.
Dense crowds still jam, and rendering budgets and complete RTS features remain
unfinished. The Windows lobby offers Glass Reach for network play. Developers
can also run the 128-square crossing between two native UDP peers.

## Experimental two-window loopback skirmish

From the package directory, launch these commands in two PowerShell terminals:

```powershell
./Voidfront.exe -- --network --player=0 --port=39000 --remote-port=39001 --session=12345 --delay=2 --ticks=36000
./Voidfront.exe -- --network --player=1 --port=39001 --remote-port=39000 --session=12345 --delay=2 --ticks=36000
```

Both windows run on this computer. The transport currently supports loopback only;
these commands do not connect other computers. Both players must use matching
session, delay and tick limits. Player 0 controls cyan walkers, player 1 amber;
there is no AI in this mode. The HUD shows readiness, delayed input, stalls,
confirmation and connection errors. Select and order your own army after readiness.
Two delay ticks schedule input at least 100 ms ahead of its sampled source turn.
The 36,000-tick limit is a configured 30-minute session cap, not a verified soak.

Closing either window makes the other time out. R returns to the offline skirmish
after a network session completes or fails; it cannot restart an active shared
session. To play another network skirmish, close both windows and launch both
commands again with the same new session number. This is an experimental combat
skirmish, with no LAN/Internet support or complete RTS match content yet.

From source, run `./tools/build.ps1 -Configuration Debug`, then `./tools/run.ps1`. Rebuild assets with `./tools/export_assets.ps1`. Produce the release package with `./tools/package.ps1`. Tool paths and dependency revision are pinned in tools/toolchain.json; build instructions and evidence are in TESTING.md.

To keep a particular Windows build, run `./tools/package.ps1 -Name ridge-build`.
The six distribution files appear together in `artifacts/ridge-build` after
the export finishes. Choose a new name for each build. To run the two-client
network checks against that copy, use
`python tools/verify_client_network.py --package artifacts/ridge-build`.

Movement verification from source: `./tools/capture.ps1 -Packaged -Movement -Ticks 400 -Name packaged-movement` exercises actual selection/orders, exact oblique arrival, a ridge detour, Stop and live retarget. Add `-Movie` for a recording. Rebuild the package first. Simulation compatibility changed for this movement increment; older recordings and old-build network peers are rejected rather than reinterpreted.
- Two cyan flux deposits lie on the dark central crossing. Scout them (units reveal fog), then right click one with workers to mine flux; it is banked separately from salvage. Select your Foundry and press G to spend 50 flux on Hardened Plating (200 ticks): every Strider gains +50 hp.

## Two-window economy match and rematch (loopback)

The same lockstep session now carries the 64x48 economy map: each player starts with
an anchor and three workers, gathers salvage and flux, builds Foundries, trains Striders
and Lancers, researches Hardened Plating and fights for the opposing anchor. There is no
AI in this mode. Open the game twice on one computer:

1. Press H at skirmish setup in the first window, then J in the second.
2. In the host window, use [ and ] for the seed and − and = for input delay.
   Press Enter when the guest connects to offer those settings.
3. Review the map, seed, input delay and tick limit in the guest window and press Enter. Both windows then
   connect to the shared match. Orders become available once the game is ready.
4. After both windows confirm the outcome, the host can change the seed or delay
   and offer a rematch with Enter. The new settings appear on the guest's
   outcome panel. Press Enter there to accept. Each confirmed game has its own replay under the game's Godot user
   data folder, in `network-replays`.

Esc closes the lobby while waiting or after a match. Shift+Esc leaves an active
shared match, while plain Esc still cancels building placement. R returns to
offline play after a network match ends; M then opens skirmish setup. If the
default ports are occupied, start both windows with `-- --lobby-port=39002`
(TCP and UDP on the chosen port, plus UDP on the next port). Both windows must
be on the same computer. If the lobby disconnects during final confirmation,
keep the windows open while the shared match finishes. A confirmed session
saves its replay. Return to skirmish setup to open a new lobby.

Direct launch is also available with matching settings:

```powershell
./Voidfront.exe -- --network-economy --player=0 --port=39000 --remote-port=39001 --session=12345 --seed=7 --ticks=36000
./Voidfront.exe -- --network-economy --player=1 --port=39001 --remote-port=39000 --session=12345 --seed=7 --ticks=36000
```

Controls are the offline economy controls (B build, T/L train, G research, Shift-queued orders).
An anchor outcome freezes gameplay and the session ends after both peers confirm
the final state. R returns to offline play. Direct launches require relaunching
both windows for another game; use the lobby to rematch in place. LAN/Internet
play, a 30-minute network soak and human playtesting remain open.

From source, `./tools/run_net_match.ps1 -Out artifacts/my-network-match` runs the
packaged scripted economy route in two rendered processes using separate local ports.
It covers paid production/refund, flux/research/Lancer, group queues and an attacker
against a holding defender. `python tools/verify_net_match.py artifacts/my-network-match
--out artifacts/my-network-match-audit` checks the retained canonical recordings.
Use fresh output directories; this fixture does not establish competitive balance.
