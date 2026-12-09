extends SceneTree

const Action = preload("res://command_card.gd").Action
var failures: Array[String] = []

func _initialize() -> void:
	run.call_deferred()

func check(ok: bool, reason: String) -> void:
	if not ok and reason not in failures: failures.append(reason)

func key(code: Key) -> void:
	for pressed in [true, false]:
		var event := InputEventKey.new()
		event.keycode = code
		event.physical_keycode = code
		event.pressed = pressed
		root.push_input(event, true)

func run() -> void:
	var live: RefCounted = ClassDB.instantiate("VoidfrontBridge")
	live.reset_economy(42, false)
	var initial: Dictionary = live.snapshot()
	var salvage: Dictionary = initial.deposits[0]
	var flux: Dictionary = initial.deposits[2]
	check(live.issue(Action.GATHER, [1], salvage.x, salvage.z), "order salvage")
	check(live.issue(Action.GATHER, [2], flux.x, flux.z), "order flux")
	var distant: Dictionary = initial.deposits[1]
	check(live.issue(Action.GATHER, [3], distant.x, distant.z), "record worker approaching unseen ground")
	var payments := {}
	var reissued_at := -1
	for tick in 2000:
		var prior: Dictionary = live.snapshot()
		if reissued_at < 0 and prior.units[0].work_ticks == 1:
			check(live.issue(Action.GATHER, [1], salvage.x, salvage.z), "reissue at the working slot")
			reissued_at = prior.tick + 1
		if prior.units[1].cargo == 3 and not prior.units[1].returning:
			check(live.issue(Action.RETURN_CARGO, [2], 0, 0), "recall partial flux")
		live.advance()
		var now: Dictionary = live.snapshot()
		for resource in ["salvage", "flux"]:
			var credited: int = now[resource][0] - prior[resource][0]
			if credited > 0:
				var worker_id := 1 if resource == "salvage" else 2
				payments[worker_id] = {"amount": credited, "resource": resource, "tick": now.tick}
				if worker_id == 1: live.issue(Action.STOP, [1], 0, 0)
		if payments.size() == 2: break
	if payments.size() != 2 or payments[1].amount != 10 or payments[2].amount != 3:
		printerr("Missing full salvage and partial flux payments: ", payments)
		quit(2)
		return
	live.advance()
	var recording := FileAccess.create_temp(FileAccess.READ_WRITE, "voidfront-deliveries", "vfr")
	if not recording or not recording.store_buffer(live.replay_bytes()):
		quit(2)
		return
	recording.flush()
	change_scene_to_file("res://main.tscn")
	await scene_changed
	key(KEY_P)
	var picker: FileDialog = current_scene.replay_picker
	picker.hide()
	picker.file_selected.emit(recording.get_path_absolute())
	await scene_changed
	var game = current_scene
	key(KEY_SPACE)
	check(game.replay_paused, "paused viewer")
	var phases := {}
	var service_pins := {}
	var loaded_approaches := 0
	var deposit_checks := 0
	for tick in game.replay_ticks:
		var prior: Dictionary = game.current
		key(KEY_N)
		var worker: Dictionary = game.current.units[0]
		if worker.work_ticks > 0 and 1 not in game.selected:
			game._present_economy()
			var reserve: Label3D = game.economy_actors.deposits1.label
			var ppu: float = root.get_visible_rect().size.y / game.camera.size
			var rect: Rect2 = game.hud.world_label_rect(reserve, ppu)
			var position_on_map: Vector3 = game.actors[1].root.position
			var head: Vector2 = game.camera.unproject_position(position_on_map + Vector3(-0.25, 0.85, -0.25))
			var foot: Vector2 = game.camera.unproject_position(position_on_map + Vector3(0.25, 0, 0.25))
			check(reserve.is_visible_in_tree() and game.hud.world_label_fits(rect) and not rect.intersects(Rect2(head, foot - head)),
				"reserve stays legible beside an unselected miner")
			deposit_checks += 1
		if worker.cargo > 0 and worker.returning:
			# The first full load crosses the anchor nameplate on the way home.
			game._present_economy()
			var label: Label3D = game.economy_actors.structures1.label
			var ppu: float = root.get_visible_rect().size.y / game.camera.size
			var label_rect: Rect2 = game.hud.world_label_rect(label, ppu)
			var hull_center: Vector2 = game.camera.unproject_position(game.actors[1].root.position + Vector3.UP * 0.65)
			check(not label_rect.has_point(hull_center), "anchor label clears the returning worker")
			loaded_approaches += 1
		for id in [1, 2, 3]:
			game.selected.assign([id])
			game.hud._process(0.0)
			var unit: Dictionary = game.current.units[id - 1]
			var old: Dictionary = prior.units[id - 1]
			if unit.order in [Action.GATHER, Action.RETURN_CARGO]:
				var paths: Array = game._order_paths()
				var at_goal: bool = unit.x == unit.goal_x and unit.z == unit.goal_z
				var visible_goal: bool = game._vision_at(unit.goal_x / game.SCALE, unit.goal_z / game.SCALE) == 2
				if at_goal or not visible_goal:
					check(paths.is_empty(), "hide occupied or unseen service point")
					service_pins["arrived" if at_goal else "fog"] = true
				else:
					var point := {"order": unit.order, "x": unit.goal_x, "z": unit.goal_z}
					check(paths.size() == 1 and paths[0].id == id and paths[0].points == [point], "pin the visible service point")
					service_pins[unit.order] = true
			if id == 3: continue
			if unit.order == Action.GATHER:
				var mined: bool = unit.work_ticks > old.work_ticks or unit.cargo > old.cargo
				if id == 1 and game.current.tick == reissued_at:
					check(old.work_ticks == 1 and unit.work_ticks == 1, "reissued Gather restarts the work timer")
					mined = true
				var phase := "mining" if mined else ("moving" if unit.moving else "stationary")
				if mined and unit.returning: phase = "load collected"
				check(game.hud.selection.text.ends_with("Gather (%s)" % phase), "Gather " + phase)
				phases[phase] = true
			var paid: Dictionary = payments[id]
			var receipt := "Last delivery by this worker: %d %s at tick %d" % [paid.amount, paid.resource, paid.tick]
			if game.current.tick >= paid.tick:
				check(game.hud.connection.text.ends_with(receipt), "credit for selected " + str(id))
			else:
				check("Last delivery" not in game.hud.connection.text, "no credit before delivery")
	check(phases.size() == 4, "observed moving, stationary, mining and the loaded return")
	check(loaded_approaches > 0, "checked the loaded worker on its return")
	check(deposit_checks > 0, "checked the active deposit with its worker unselected")
	check(service_pins.size() == 4, "checked visible Gather and Return, arrival, and fog")
	game.selected.assign([1, 2])
	game.hud._process(0.0)
	check("Last delivery" not in game.hud.connection.text, "group selection clears individual credit")
	# Exercise the readout at the threshold with different selected subsets.
	var waits: Dictionary = game.replay_view.service_wait_starts
	waits.clear()
	waits[1] = game.current.tick - 19
	waits[2] = game.current.tick - 20
	waits[3] = game.current.tick - 60
	game.hud._process(0.0)
	check(game.hud.connection.text.ends_with("1 worker waiting short of destination  ·  longest 1.0 s"),
		"exclude waits under one second and workers outside the selection")
	game.selected.assign([2, 3])
	game.hud._process(0.0)
	check(game.hud.connection.text.ends_with("2 workers waiting short of destination  ·  longest 3.0 s"),
		"show longest wait among selected workers")
	check("Tab  inspect wait" in game.hud.connection.text, "offer inspection when a worker waits for a second")
	for id in [2, 3, 2]:
		key(KEY_TAB)
		game.hud._process(0.0)
		check(game.selected == [id] and game.replay_follow_id == id,
			"Tab follows each eligible worker in unit order and wraps")
		check(game.hud.selection.text.begins_with("Worker %d " % id),
			"show the inspected worker number")
	key(KEY_R)
	game.selected.assign([1, 2])
	key(KEY_TAB)
	game.hud._process(0.0)
	check(game.current.tick == 0 and waits.is_empty() and game.replay_view.last_deliveries.is_empty(),
		"restart clears wait and delivery history")
	check("waiting short" not in game.hud.connection.text, "group wait disappears after restart")
	check(game.selected == [1, 2] and game.replay_follow_id == 0 and "Tab  inspect wait" not in game.hud.connection.text,
		"Tab leaves selection and camera alone when no workers are waiting")
	print("REPLAY GATHER ", "passed" if failures.is_empty() else str(failures), " ", payments)
	quit(0 if failures.is_empty() else 1)
