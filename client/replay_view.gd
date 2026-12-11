extends RefCounted

const MOVE_PROGRESS_TICKS := 40

var trace: FileAccess
var report_directory := ""
var recording_digest := ""
var effects: Dictionary[Node3D, Tween] = {}
var mining_workers: Dictionary[int, bool] = {}
var last_deliveries: Dictionary[int, Dictionary] = {}
var service_wait_starts: Dictionary[int, int] = {}
var move_starts: Dictionary[int, int] = {}
var move_positions: Array[PackedVector2Array] = []

func open(game, path: String, report: String) -> String:
	if not game.replay_from_setup:
		var error: String = game.bridge.open_replay(ProjectSettings.globalize_path(path))
		if not error.is_empty(): return error
	var initial: Dictionary = game.bridge.snapshot()
	game.replay_ticks = initial.replay_ticks
	game.economy = initial.map_id == 2
	game.scale128 = initial.map_id == 1
	if report.is_empty(): return ""
	if DisplayServer.get_name() == "headless":
		return "Rendered replay reports require a display."
	recording_digest = FileAccess.get_sha256(ProjectSettings.globalize_path(path))
	if recording_digest.is_empty(): return "Cannot fingerprint the replay file."
	# Create a fresh directory so an audit can never truncate a recording or
	# silently reuse output from a previous playback.
	report_directory = ProjectSettings.globalize_path(report)
	if DirAccess.make_dir_absolute(report_directory) != OK:
		return "Replay report needs a new directory inside an existing parent."
	trace = FileAccess.open(report_directory.path_join("ticks.trace"), FileAccess.WRITE)
	if not trace: return "Cannot create the replay trace."
	return ""

func track_effect(beam: Node3D, lifetime: Tween) -> void:
	effects[beam] = lifetime
	beam.tree_exiting.connect(_forget_effect.bind(beam), CONNECT_ONE_SHOT)

func _forget_effect(beam: Node3D) -> void:
	effects.erase(beam)

func service_wait_ticks(id: int, tick: int) -> int:
	var elapsed := tick - int(service_wait_starts.get(id, tick))
	return elapsed if elapsed >= 20 else 0

func next_waiting_worker(tick: int, after_id := 0) -> int:
	var first := 0
	var next := 0
	for id in service_wait_starts:
		if service_wait_ticks(id, tick) == 0: continue
		if first == 0 or id < first: first = id
		if id > after_id and (next == 0 or id < next): next = id
	return next if next else first

func move_progress(unit: Dictionary, tick: int) -> Array[float]:
	if not move_starts.has(unit.id): return []
	var goal := Vector2(unit.goal_x, unit.goal_z)
	var distance := goal.distance_to(Vector2(unit.x, unit.z))
	if tick - move_starts[unit.id] < MOVE_PROGRESS_TICKS: return [distance]
	var first := move_positions[(tick - MOVE_PROGRESS_TICKS) % move_positions.size()][unit.id - 1]
	return [distance, goal.distance_to(first) - distance]

func reset() -> void:
	mining_workers.clear()
	last_deliveries.clear()
	service_wait_starts.clear()
	move_starts.clear()
	move_positions.clear()
	for beam in effects:
		effects[beam].kill()
		beam.queue_free()
	effects.clear()

func pause_animations(game, paused: bool) -> void:
	for actor in game.actors.values():
		if actor.animation: actor.animation.speed_scale = 0.0 if paused else 1.0
	for lifetime: Tween in effects.values():
		if paused: lifetime.pause()
		else: lifetime.play()

func settle_positions(game, delta := 0.0) -> void:
	# The paused camera and selection should see the exact tick shown on the HUD.
	game._present(1.0, delta)
	game.previous = game.current
	game.accumulator = 0.0

func advance_tick(game) -> bool:
	var error: String = game.bridge.advance_replay()
	if not error.is_empty():
		game.option_error = error
		game.replay_paused = true
		settle_positions(game)
		pause_animations(game, true)
		push_error(error)
		if trace: game.get_tree().quit(2)
		return false
	game.previous = game.current
	game.current = game.bridge.snapshot()
	_record_move_positions(game)
	if game.economy: _record_worker_activity(game)
	if trace: trace.store_line("%d %s" % [game.current.tick, game.current.hash])
	return true

func _record_move_positions(game) -> void:
	if move_positions.is_empty(): move_positions.resize(MOVE_PROGRESS_TICKS + 1)
	var positions := PackedVector2Array()
	positions.resize(game.current.units.size())
	var tick: int = game.current.tick
	for unit in game.current.units:
		if unit.player != game.local_player: continue
		if unit.hp <= 0 or unit.order != game.Action.MOVE:
			move_starts.erase(unit.id)
			continue
		var index: int = unit.id - 1
		var prior: Dictionary = game.previous.units[index] if index < game.previous.units.size() else {}
		if not move_starts.has(unit.id) or unit.goal_x != prior.goal_x or unit.goal_z != prior.goal_z:
			move_starts[unit.id] = tick
		positions[index] = Vector2(unit.x, unit.z)
	move_positions[tick % move_positions.size()] = positions

func _record_worker_activity(game) -> void:
	mining_workers.clear()
	# Pausing settles both display poses to the current tick. Compare the two
	# authoritative snapshots here, while the preceding tick is still available.
	for worker in game.previous.units:
		if worker.kind != 1 or worker.player != game.local_player: continue
		var now: Dictionary = game.current.units[worker.id - 1]
		# Count recorded intervals at rest with the same outstanding service goal.
		# A worker mining, changing assignment, or already at its slot is clear.
		var waiting: bool = (game.previous.winner == -1 and now.hp > 0
			and now.order in [game.Action.GATHER, game.Action.RETURN_CARGO]
			and (now.x != now.goal_x or now.z != now.goal_z)
			and now.x == worker.x and now.z == worker.z
			and now.goal_x == worker.goal_x and now.goal_z == worker.goal_z
			and now.order == worker.order and now.resource_id == worker.resource_id and now.returning == worker.returning)
		if waiting:
			if not service_wait_starts.has(worker.id): service_wait_starts[worker.id] = game.previous.tick
		else:
			service_wait_starts.erase(worker.id)
		# Work is performed before movement. Reissuing Gather at the deposit
		# can reset its timer and earn the same first work tick twice.
		var worked_at_goal: bool = (game.previous.winner == -1 and now.order == game.Action.GATHER
			and not now.returning and now.work_ticks > 0 and worker.x == now.goal_x and worker.z == now.goal_z)
		if worked_at_goal or now.cargo > worker.cargo:
			mining_workers[worker.id] = true
		# The simulation empties a loaded worker's hold when it credits its anchor.
		# Team reserves alone can also change through purchases and other workers.
		if worker.cargo > 0 and now.cargo == 0:
			last_deliveries[worker.id] = {"tick": game.current.tick, "amount": worker.cargo, "kind": worker.cargo_kind}

func step(game) -> void:
	if not advance_tick(game): return
	# The elapsed interval belongs to the old poses and beams. Clips and
	# effects triggered by this snapshot start at its tick boundary.
	for lifetime: Tween in effects.values():
		if lifetime.is_valid(): lifetime.custom_step(game.STEP)
	for actor in game.actors.values():
		if actor.animation:
			actor.animation.speed_scale = 1.0
			actor.animation.advance(game.STEP)
	settle_positions(game, game.STEP)
	pause_animations(game, true)
	if game.current.tick == game.replay_ticks: finish.call_deferred(game)

func finish(game) -> void:
	if game.current.tick != game.replay_ticks: return
	game.replay_paused = true
	pause_animations(game, true)
	if not trace: return
	trace.flush()
	trace.close()
	await RenderingServer.frame_post_draw
	var folder := report_directory
	var image: Image = game.get_viewport().get_texture().get_image()
	if image.save_png(folder.path_join("final.png")) != OK:
		push_error("Could not write the final replay frame.")
		game.get_tree().quit(2)
		return
	var report := FileAccess.open(folder.path_join("final.json"), FileAccess.WRITE)
	if not report:
		push_error("Could not write the final replay snapshot.")
		game.get_tree().quit(2)
		return
	var presented := []
	for unit in game.current.units:
		var actor: Dictionary = game.actors[unit.id]
		var at: Vector3 = actor.root.position
		presented.append([unit.id, roundi(at.x * 256), roundi(at.z * 256), actor.root.visible])
	report.store_string(JSON.stringify({"player": game.local_player, "snapshot": game.current, "recording_sha256": recording_digest,
		"frame_sha256": FileAccess.get_sha256(folder.path_join("final.png")),
		"presented": presented, "camera": [game.camera_target.x, game.camera_target.z],
		"renderer": RenderingServer.get_video_adapter_name()}, "  "))
	report.close()
	game.get_tree().quit()
