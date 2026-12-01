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
	print("REPLAY STEP ", "passed" if failures.is_empty() else str(failures))
	quit(0 if failures.is_empty() else 1)
