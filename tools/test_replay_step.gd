extends SceneTree

var failures: Array[String] = []

func _initialize() -> void:
	run.call_deferred()

func check(ok: bool, why: String) -> void:
	if not ok: failures.append(why)

func key(code: Key, echo := false) -> void:
	for pressed in [true, false]:
		var event := InputEventKey.new()
		event.physical_keycode = code
		event.keycode = code
		event.pressed = pressed
		event.echo = pressed and echo
		root.push_input(event, true)

func positions_match(game) -> bool:
	for unit in game.current.units:
		var at: Vector3 = game.actors[unit.id].root.position
		if at.x * 256 != unit.x or at.z * 256 != unit.z: return false
	return true

func click_actor(game, id: int) -> void:
	var at: Vector3 = game.actors[id].root.position + Vector3.UP * 0.5
	for pressed in [true, false]:
		var event := InputEventMouseButton.new()
		event.button_index = MOUSE_BUTTON_LEFT
		event.position = game.camera.unproject_position(at)
		event.pressed = pressed
		root.push_input(event, true)

func check_combat_reactions(live: RefCounted) -> void:
	live.reset_scale(42, 6, true)
	var army := PackedInt32Array()
	var destination: Dictionary = live.snapshot().units[-1]
	for unit in live.snapshot().units:
		if unit.player == 0: army.append(unit.id)
	check(live.issue(2, army, destination.x, destination.z), "record combat approach")
	for tick in 620: live.advance()
	var bytes: PackedByteArray = live.replay_bytes()
	var recording := FileAccess.create_temp(FileAccess.READ_WRITE, "voidfront-hit", "vfr")
	if bytes.is_empty() or not recording or not recording.store_buffer(bytes):
		failures.append("record combat reactions")
		return
	recording.flush()
	key(KEY_P)
	var picker: FileDialog = current_scene.replay_picker
	picker.hide()
	picker.file_selected.emit(recording.get_path_absolute())
	await scene_changed
	var game = current_scene
	key(KEY_SPACE)
	var prior_hits := {}
	var repeated_hits := 0
	var shot_while_hit := 0
	for tick in 620:
		var previous_units: Array = game.current.units
		key(KEY_N)
		for index in previous_units.size():
			var old: Dictionary = previous_units[index]
			var unit: Dictionary = game.current.units[index]
			var actor: Dictionary = game.actors[unit.id]
			if unit.hp <= 0: continue
			if unit.hp < old.hp:
				if unit.cooldown > old.cooldown:
					shot_while_hit += 1
					check(actor.clip == "attack", "shot takes priority over damage")
				elif prior_hits.has(unit.id):
					repeated_hits += 1
					check(actor.clip == "hit" and is_zero_approx(actor.animation.current_animation_position),
						"new damage restarts the hit pose at tick %d" % game.current.tick)
					if repeated_hits == 1:
						for idle_frame in 3: await process_frame
						check(is_zero_approx(actor.animation.current_animation_position), "repeated hit stays paused")
			elif actor.clip == "hit" and prior_hits.has(unit.id):
				check(is_equal_approx(actor.animation.current_animation_position, prior_hits[unit.id] + game.STEP),
					"undamaged tick continues the hit clip")
			if actor.clip == "hit": prior_hits[unit.id] = actor.animation.current_animation_position
			else: prior_hits.erase(unit.id)
	check(repeated_hits > 0 and shot_while_hit > 0, "combat includes consecutive hits and shots under fire")

func run() -> void:
	var live: RefCounted = ClassDB.instantiate("VoidfrontBridge")
	live.reset_scale(42, 2, false)
	var unit: Dictionary = live.snapshot().units[0]
	var hashes := [live.snapshot().hash]
	check(live.issue(1, PackedInt32Array([unit.id]), unit.x + 2048, unit.z), "record Move")
	for i in 32:
		match i:
			6: check(live.issue(3, [unit.id], 0, 0), "record Hold")
			8: check(live.issue(2, [unit.id], unit.x + 2048, unit.z), "record AttackMove")
			11: check(live.issue(11, [unit.id], unit.x + 2048, unit.z + 1024), "record queued Move")
			14: check(live.issue(0, [unit.id], 0, 0), "record Stop")
			17:
				var now: Dictionary = live.snapshot().units[0]
				check(live.issue(1, [unit.id], now.x + 64, now.z), "record short Move")
		live.advance()
		hashes.append(live.snapshot().hash)
	var recording := FileAccess.create_temp(FileAccess.READ_WRITE, "voidfront-step", "vfr")
	if not recording or not recording.store_buffer(live.replay_bytes()):
		printerr("Cannot create the replay step fixture.")
		quit(1)
		return
	recording.flush()
	change_scene_to_file("res://main.tscn")
	await scene_changed
	key(KEY_P)
	var picker: FileDialog = current_scene.replay_picker
	check(picker.visible, "setup file picker")
	picker.hide()
	picker.file_selected.emit(recording.get_path_absolute())
	await scene_changed
	var game = current_scene
	check(game.replay_from_setup, "setup viewer")
	while game.current.tick == 0: await process_frame
	var tick: int = game.current.tick
	key(KEY_N)
	check(game.current.tick == tick and not game.replay_paused, "N while playing")
	key(KEY_SPACE)
	check(game.replay_paused and positions_match(game), "pause at exact positions")
	key(KEY_F2)
	check(game.selected.size() == 2 and game._order_paths().is_empty(), "group without queued orders")
	click_actor(game, unit.id)
	check(game.selected == [unit.id] and game._order_paths().size() == 1, "inspect one moving walker")
	var animation: AnimationPlayer = game.actors[unit.id].animation
	var phase := animation.current_animation_position
	for frame in 6: await process_frame
	check(game.current.tick == tick and animation.current_animation_position == phase, "pose frozen")
	key(KEY_N, true)
	check(game.current.tick == tick, "key repeat ignored")
	key(KEY_N)
	tick += 1
	check(game.replay_paused and game.current.hash == hashes[tick] and positions_match(game), "one tick")
	check(not is_equal_approx(phase, animation.current_animation_position), "step animates the moving walker")
	phase = animation.current_animation_position
	for frame in 6: await process_frame
	check(game.current.tick == tick and animation.current_animation_position == phase, "step remains paused")
	check("next tick" in game.hud.connection.text, "next tick hint")
	key(KEY_SPACE)
	check(game._order_paths().is_empty(), "resume hides the inspected goal")
	while game.current.tick == tick: await process_frame
	check(game.current.hash == hashes[game.current.tick], "resume at next recorded state")
	key(KEY_SPACE)
	# Several presses can land in one drawn frame.
	for next_tick in range(game.current.tick + 1, hashes.size()):
		key(KEY_N)
		check(game.current.tick == next_tick and game.current.hash == hashes[next_tick]
			and positions_match(game), "stepped snapshot %d" % next_tick)
		var paths: Array = game._order_paths()
		var walker: Dictionary = game.current.units[0]
		if next_tick == 7:
			check(animation.current_animation.ends_with("idle") and is_zero_approx(animation.current_animation_position),
				"Hold starts the idle clip at its first pose")
		elif next_tick == 8:
			check(is_equal_approx(animation.current_animation_position, game.STEP), "existing idle clip advances one tick")
		if next_tick in [7, 15, 32]:
			check(paths.is_empty(), "Hold, Stop or arrival at %d" % next_tick)
		elif next_tick in [9, 12]:
			var points := [{"order": walker.order, "x": walker.goal_x, "z": walker.goal_z}]
			points.append_array(walker.order_queue)
			check(paths.size() == 1 and paths[0].id == unit.id and paths[0].points == points,
				"active destination and queued legs at %d" % next_tick)
			await process_frame
			await process_frame
			check(("WAYPOINTS" in game.hud.selection.text) == (next_tick == 12), "waypoint count at %d" % next_tick)
	for frame in 6: await process_frame
	key(KEY_N)
	key(KEY_SPACE)
	check(game.replay_paused and game.current.hash == hashes[-1] and "Finished" in game.hud.status.text,
		"finished replay remains at its endpoint")
	key(KEY_R)
	check(not game.replay_paused and game.current.tick == 0 and game.current.hash == hashes[0], "restart")
	key(KEY_ESCAPE)
	await scene_changed
	check(current_scene.setup_open, "return to setup")
	await check_combat_reactions(live)
	print("REPLAY STEP ", "passed" if failures.is_empty() else str(failures))
	quit(0 if failures.is_empty() else 1)
