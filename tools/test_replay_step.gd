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

func click_actor(game, id: int, height := 0.5) -> void:
	var at: Vector3 = game.actors[id].root.position + Vector3.UP * height
	click_point(game.camera.unproject_position(at))

func click_point(point: Vector2, ctrl := false, shift := false) -> void:
	for pressed in [true, false]:
		var event := InputEventMouseButton.new()
		event.button_index = MOUSE_BUTTON_LEFT
		event.position = point
		event.ctrl_pressed = ctrl
		event.shift_pressed = shift
		event.pressed = pressed
		root.push_input(event, true)

func check_packed_selection(live: RefCounted) -> void:
	live.reset_scale(42, 3, false)
	var first: Dictionary = live.snapshot().units[0]
	check(live.issue(1, [2], first.x, first.z + 128), "move two Striders into contact")
	for tick in 8: live.advance()
	var recording := FileAccess.create_temp(FileAccess.READ_WRITE, "voidfront-picking", "vfr")
	if not recording or not recording.store_buffer(live.replay_bytes()):
		failures.append("record close selection")
		return
	recording.flush()
	key(KEY_P)
	var picker: FileDialog = current_scene.replay_picker
	picker.hide()
	picker.file_selected.emit(recording.get_path_absolute())
	await scene_changed
	var game = current_scene
	key(KEY_SPACE)
	for tick in 6: key(KEY_N)
	var left: Vector3 = game.actors[1].root.position
	var right: Vector3 = game.actors[2].root.position
	check(right - left == Vector3(0, 0, 0.5), "adjacent walkers at half-unit clearance")
	for id in [1, 2]:
		for height in [0.5, 0.93, 1.05]:
			click_actor(game, id, height)
			check(game.selected == [id], "inspect walker %d at height %.2f" % [id, height])
	# Selecting the nearer walker used to cover the far walker's roof
	# with the health bar and its selection outline.
	var labels: Array[Rect2] = []
	var bar: Rect2 = game.hud._health_bar_rect(right, 24, labels, {}, game.hud.get_viewport_rect().size, true)
	check(game.hud._inspection_leader(right, bar).is_empty(), "vertical clearance needs no leader")
	for height in [0.775, 0.93, 1.05]:
		var roof: Vector2 = game.camera.unproject_position(left + Vector3.UP * height)
		check(not bar.grow(3).has_point(roof), "inspected bar obscures adjacent roof at %.2f" % height)
	var center: Vector2 = game.camera.unproject_position(left + Vector3.UP * 0.5)
	game._select(center - Vector2(6, 2), center + Vector2(6, 2), false)
	check(game.selected == [1], "drag selection keeps its original center")
	check_replay_cycle(game)
	check_packed_inspection(game)
	check_interpolated_inspection(game)

func check_replay_cycle(game) -> void:
	# Tick 520, walkers 9 and 11. At 720p the rear chassis and front roof
	# land on the same pixel. Keep an enemy in that column throughout.
	game.camera_target = Vector3(63.999897, 0, 60.862694)
	game._update_camera()
	var rear := Vector3(16352, 0, 16224) / 256.0
	var front := Vector3(16352, 0, 16352) / 256.0
	game.actors[1].root.position = rear
	game.actors[2].root.position = front
	game.actors[4].root.position = rear.lerp(front, 0.5)
	var body: Vector2 = game.camera.unproject_position(rear + Vector3.UP * 0.5)
	var roof: Vector2 = game.camera.unproject_position(front + Vector3.UP * 1.05)
	var pixel := (body * 0.8).round()
	check(pixel == Vector2(637, 403) and pixel == (roof * 0.8).round(), "720p shared chassis and roof pixel")
	var point := pixel / 0.8
	var before: String = game.current.hash
	click_point(point)
	check(game.selected == [1], "ordinary click keeps closest chassis")
	click_point(point, true)
	check(game.selected == [2], "Ctrl-click reaches overlapping roof")
	click_point(point, true)
	check(game.selected == [1], "cycle wraps past enemy")
	click_point(point, true, true)
	check(game.selected.is_empty(), "Shift still toggles nearest unit")
	click_point(point, true)
	check(game.selected == [1], "cycle starts at nearest with empty selection")
	click_point((roof * 1.2).round() / 1.2)
	check(game.selected == [2], "1080p roof remains a direct hit")
	click_point((body * 1.2).round() / 1.2)
	check(game.selected == [1], "1080p chassis remains a direct hit")
	# Add 14 to the cycle. Moving down one window pixel now swaps 9 and
	# 11's ranks, so a fresh sort would skip the intended second walker.
	game.actors[3].root.position = Vector3(16337, 0, 16532) / 256.0
	var below := point + Vector2.DOWN / 0.8
	click_point(point)
	click_point(below, true)
	check(game.selected == [2], "one pixel of drift keeps paused cycle order")
	click_point(point, true)
	check(game.selected == [3], "drifting back reaches the third walker")
	click_point(below, true)
	check(game.selected == [1], "paused cycle wraps at its original anchor")
	click_point(below)
	check(game.selected == [2], "plain click rechecks nearest even inside drift margin")
	click_point(point)
	click_point(below, true)
	click_point(point + Vector2.DOWN * 2.5, true)
	check(game.selected == [1], "successive nudges do not move the original anchor")
	click_point(point)
	click_point(point + Vector2.DOWN * 4, true)
	check(game.selected == [3], "deliberate retarget reorders the cycle")
	click_point(point)
	game._control_group(1, true, false)
	key(KEY_F2)
	key(KEY_1)
	click_point(below, true)
	check(game.selected == [3], "selection recall resets a paused cycle")
	click_point(point)
	game.actors[3].root.position += Vector3.LEFT * 0.1
	click_point(below, true)
	check(game.selected == [3], "changed projections invalidate paused order")
	game.actors[3].root.position += Vector3.RIGHT * 8
	click_point(point)
	game.actors[2].root.position += Vector3.RIGHT * 8
	click_point(point, true)
	check(game.selected == [1] and game.current.hash == before, "cycle rechecks range without advancing")
	# Keep the projected poses identical across a step to isolate the tick
	# guard. Running playback must always use the current cursor.
	var third := Vector3(16337, 0, 16532) / 256.0
	game.actors[2].root.position = front
	game.actors[3].root.position = third
	click_point(point)
	key(KEY_N)
	game.actors[1].root.position = rear
	game.actors[2].root.position = front
	game.actors[3].root.position = third
	click_point(below, true)
	check(game.selected == [3], "stepping resets anchor even for stationary walkers")
	key(KEY_SPACE)
	click_point(point)
	click_point(below, true)
	check(not game.replay_paused and game.selected == [3], "running playback uses current cursor")
	key(KEY_SPACE)

func check_interpolated_inspection(game) -> void:
	# Frames 60–63 of the 60 fps replay at tick 517. Offsets are the
	# projected centers of 10, 11, 30, 31 and 9 relative to walker 14.
	var frames := [
		[Vector2(-18.01, 1.13), Vector2(16.75, -16.55), Vector2(0.09, -21.87), Vector2(33.42, -9.11), Vector2(16.75, -33.57)],
		[Vector2(-19.36, 2.26), Vector2(15.41, -17.55), Vector2(-1.26, -21.80), Vector2(32.08, -9.04), Vector2(15.41, -32.44)],
		[Vector2(-20.70, 3.39), Vector2(14.06, -18.54), Vector2(-2.60, -21.74), Vector2(30.73, -8.97), Vector2(14.06, -31.31)],
		[Vector2(-22.05, 4.52), Vector2(12.72, -18.48), Vector2(-3.95, -21.67), Vector2(29.38, -8.91), Vector2(12.72, -31.24)],
	]
	var owner := Vector3(64, 0, 64)
	game.actors[1].root.position = owner
	var ground: Vector2 = game.camera.unproject_position(owner)
	var roof: Vector2 = game.camera.unproject_position(owner + Vector3.UP * 0.93)
	var labels: Array[Rect2] = []
	var view: Vector2 = game.hud.get_viewport_rect().size
	var seen := {}
	for frame in [0, 1, 2, 3, 1, 3, 0]:
		for i in frames[frame].size():
			game.actors[i + 2].root.position = game._world_at(ground + frames[frame][i])
		var bar: Rect2 = game.hud._health_bar_rect(owner, 24, labels, {}, view, true)
		check(bar.end.x < roof.x, "avoid the right shoulder at frame %d" % (60 + frame))
		if frame > 0:
			check(bar.get_center().distance_to(seen[frame - 1].get_center()) < 10, "no bar flip at %d" % (60 + frame))
		if seen.has(frame): check(seen[frame] == bar, "history independent replay layout")
		seen[frame] = bar
	# Block both horizontal lanes. The left diagonal would leave the bar
	# itself clear but project its outline into the panel or off screen.
	var panel: Rect2 = game.hud._status_panel_rect()
	for pivot in [Vector2(35, 450), Vector2(panel.end.x + 35, panel.get_center().y)]:
		var blockers: Array[Rect2] = [
			Rect2(pivot + Vector2(-24, -1), Vector2(4, 2)),
			Rect2(pivot + Vector2(20, -1), Vector2(4, 2))]
		var desired := Rect2(pivot - Vector2(12, 18), Vector2(24, 4))
		var placed: Rect2 = game.hud._side_bar(pivot, desired, blockers, view, desired)
		check(placed.position.x > pivot.x and Rect2(Vector2.ZERO, view).encloses(placed.grow(3))
			and not panel.intersects(placed.grow(3)), "diagonal clears panel and viewport")

func check_packed_inspection(game) -> void:
	# Freeze the projected column from tick 520 of the 20 vs 20 crossing
	# (guest two ticks late). Use displayed poses so a route change cannot
	# silently remove this layout from the regression.
	var poses := [Vector2(16337, 16532), Vector2(16352, 16352), # 14, 11
		Vector2(16352, 16224), Vector2(16224, 16320)] # 9, 30
	game.camera_target = Vector3(64, 0, 60.862694)
	game._update_camera()
	for i in poses.size():
		game.actors[i + 1].root.position = Vector3(poses[i].x, 0, poses[i].y) / 256.0
	var owner: Vector3 = game.actors[1].root.position
	var labels: Array[Rect2] = []
	var view: Vector2 = game.hud.get_viewport_rect().size
	var bar: Rect2 = game.hud._health_bar_rect(owner, 24, labels, {}, view, true)
	var leader: PackedVector2Array = game.hud._inspection_leader(owner, bar)
	var screen: Vector2 = game.camera.unproject_position(owner + Vector3.UP * 1.8)
	check(leader.size() == 2, "a lateral bar needs a leader")
	if leader.size() != 2: return
	check(absf(bar.get_center().x - screen.x) <= 48 and absf(bar.position.y - screen.y) <= 18,
		"inspected bar stays local")
	var roof: Vector2 = game.camera.unproject_position(owner + Vector3.UP * 0.93)
	check(bar.grow(1).has_point(leader[0]) and roof.distance_to(leader[1]) <= 7, "leader links bar and owner")
	for i in poses.size():
		for height in [0.775, 0.93, 1.05]:
			var at: Vector3 = game.actors[i + 1].root.position + Vector3.UP * height
			var target: Vector2 = game.camera.unproject_position(at)
			check(not bar.grow(3).has_point(target), "column bar covers pose %d at %.3f" % [i, height])
			var nearest := Geometry2D.get_closest_point_to_segment(target, leader[0], leader[1])
			check(nearest.distance_to(target) >= 3, "leader covers pose %d at %.3f" % [i, height])
	# Reserve the first choice as an existing health bar and try again.
	var cell := Vector2i((bar.get_center() / 48.0).floor())
	var cells := {cell: [bar.grow(3)]}
	var alternate: Rect2 = game.hud._health_bar_rect(owner, 24, labels, cells, view, true)
	check(cells[cell][0] == bar.grow(3) and not alternate.grow(3).intersects(bar), "respect a resting bar")
	check(not game.hud._inspection_leader(owner, alternate).is_empty(), "use another free side")
	var plain: Rect2 = game.hud._health_bar_rect(owner, 24, labels, {}, view)
	check(is_equal_approx(plain.get_center().x, screen.x), "uninspected health remains centered")
	# At 540–542 walker 14 stands still as 11 and 31 move behind it.
	# Visit displayed poses out of order too. Placement cannot depend on
	# which frame the viewer last drew or whether it skipped a frame.
	var column := [[16352, 16352, 16490, 16293], [16351, 16321, 16492, 16262],
		[16349, 16290, 16494, 16231]]
	owner = Vector3(16399, 0, 16528) / 256.0
	game.actors[1].root.position = owner
	game.actors[4].root.position = Vector3(16552, 0, 16571) / 256.0
	var anchor := Rect2()
	for frame in [0, 1, 2, 1, 0, 2]:
		var pose: Array = column[frame]
		game.actors[2].root.position = Vector3(pose[0], 0, pose[1]) / 256.0
		game.actors[3].root.position = Vector3(pose[2], 0, pose[3]) / 256.0
		var placed: Rect2 = game.hud._health_bar_rect(owner, 24, labels, {}, view, true)
		if anchor == Rect2(): anchor = placed
		check(placed == anchor and game.hud._inspection_leader(owner, placed).size() == 2,
			"stationary owner retains a clear side bar at %d" % (540 + frame))
	# The full-pixel snap can overshoot by a fraction. Reproduce the
	# narrow opening above 5 at tick 450, with both sides blocked.
	owner = Vector3(16190, 0, 15678) / 256.0
	game.actors[1].root.position = owner
	game.actors[2].root.position = Vector3(16095, 0, 15427) / 256.0
	game.actors[3].root.position = Vector3(16223, 0, 15495) / 256.0
	game.actors[4].root.position = Vector3(16055, 0, 15614) / 256.0
	screen = game.camera.unproject_position(owner + Vector3.UP * 1.8)
	cell = Vector2i((screen / 48.0).floor())
	cells = {cell: [Rect2(screen + Vector2(17, -18), Vector2(44, 40))]}
	var edge: Rect2 = game.hud._health_bar_rect(owner, 24, labels, cells, view, true)
	check(is_equal_approx(edge.position.y, screen.y - 18), "use exact travel limit before covering a roof")
	for id in [1, 2, 3, 4]:
		for height in [0.775, 1.05]:
			var at: Vector3 = game.actors[id].root.position + Vector3.UP * height
			check(not edge.grow(5).has_point(game.camera.unproject_position(at)), "keep the full roof gutter")

func check_move_progress(live: RefCounted) -> void:
	live.reset_scale(42, 1, false)
	var unit: Dictionary = live.snapshot().units[0]
	check(live.issue(1, [unit.id], unit.x + 4096, unit.z), "record progress Move")
	for tick in 94:
		if tick == 47:
			check(live.issue(1, [unit.id], unit.x + 4096, unit.z + 256), "record progress retarget")
		if tick == 92: check(live.issue(3, [unit.id], 0, 0), "record progress Hold")
		live.advance()
	var recording := FileAccess.create_temp(FileAccess.READ_WRITE, "voidfront-progress", "vfr")
	if not recording or not recording.store_buffer(live.replay_bytes()):
		failures.append("record progress inspection")
		return
	recording.flush()
	key(KEY_P)
	var picker: FileDialog = current_scene.replay_picker
	picker.hide()
	picker.file_selected.emit(recording.get_path_absolute())
	await scene_changed
	var game = current_scene
	key(KEY_SPACE)
	key(KEY_F2)
	for mark in [40, 41, 48, 87, 88, 93]:
		for step in range(game.current.tick, mark): key(KEY_N)
		check(game.current.tick == mark, "stepped progress sample to tick %d" % mark)
		game.hud._process(0.0)
		var line: String = game.hud.connection.text
		check(("Goal distance" in line) == (mark != 93), "active Move distance at tick %d" % mark)
		check(("2 s progress" in line) == (mark in [41, 88]), "same-goal history at tick %d" % mark)
		if mark == 41:
			check(line.ends_with("Goal distance 10.9 units    ·    2 s progress +5.00"), "straight-line progress")
	key(KEY_R)
	check(game.replay_view.move_starts.is_empty() and game.replay_view.move_positions.is_empty(),
		"replay restart clears Move history")

func check_combat_reactions(live: RefCounted, team_size: int, duration: int) -> void:
	var duel := team_size == 1
	live.reset_scale(42, team_size, not duel)
	var army := PackedInt32Array()
	var destination: Dictionary = live.snapshot().units[-1]
	for unit in live.snapshot().units:
		if unit.player == 0: army.append(unit.id)
	check(live.issue(2, army, destination.x, destination.z), "record combat approach")
	for tick in duration: live.advance()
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
	var fatal_shots := 0
	for tick in duration:
		var previous_units: Array = game.current.units
		var previous_beams: Array = game.replay_view.effects.keys()
		var shooters := []
		var first_repeated_hit: AnimationPlayer
		key(KEY_N)
		for index in previous_units.size():
			var old: Dictionary = previous_units[index]
			var unit: Dictionary = game.current.units[index]
			var actor: Dictionary = game.actors[unit.id]
			if unit.target and unit.cooldown > old.cooldown:
				shooters.append(unit)
				if unit.hp <= 0:
					fatal_shots += 1
					check(actor.clip == "death", "last shot preserves the death pose")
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
						first_repeated_hit = actor.animation
			elif actor.clip == "hit" and prior_hits.has(unit.id):
				check(is_equal_approx(actor.animation.current_animation_position, prior_hits[unit.id] + game.STEP),
					"undamaged tick continues the hit clip")
			if actor.clip == "hit": prior_hits[unit.id] = actor.animation.current_animation_position
			else: prior_hits.erase(unit.id)
		var fresh_beams := []
		for beam in game.replay_view.effects:
			if not beam in previous_beams: fresh_beams.append(beam)
		check(fresh_beams.size() == shooters.size(), "one beam per shot at tick %d" % game.current.tick)
		for index in mini(fresh_beams.size(), shooters.size()):
			var beam: MeshInstance3D = fresh_beams[index]
			var shooter: Dictionary = shooters[index]
			var tail: Vector3 = beam.position + beam.basis.z * beam.mesh.size.z * 0.5
			var tip: Vector3 = beam.position - beam.basis.z * beam.mesh.size.z * 0.5
			var rig: Skeleton3D = game.actors[shooter.id].model.get_node("CairnWalker/Skeleton3D")
			var bore := rig.to_global(rig.get_bone_global_pose(rig.find_bone("tool")) * Vector3(0, 0.343, 0.026))
			check(tail.distance_to(bore) < 0.001, "shot starts at the animated tool tip at tick %d" % game.current.tick)
			var target: Vector3 = game.actors[shooter.target].root.position + Vector3.UP * 0.8
			check(tip.distance_to(target) < 0.001, "shot ends on the displayed target at tick %d" % game.current.tick)
		if first_repeated_hit:
			for idle_frame in 3: await process_frame
			check(is_zero_approx(first_repeated_hit.current_animation_position), "repeated hit stays paused")
	if duel:
		check(fatal_shots == 2, "both walkers fire on the tick they trade kills")
	else:
		check(repeated_hits > 0 and shot_while_hit > 0, "combat includes consecutive hits and shots under fire")

func run() -> void:
	var live: RefCounted = ClassDB.instantiate("VoidfrontBridge")
	live.reset_scale(42, 2, false)
	var unit: Dictionary = live.snapshot().units[0]
	var hashes := [live.snapshot().hash]
	check(live.issue(1, PackedInt32Array([unit.id]), unit.x + 2048, unit.z), "record Move")
	for i in 34:
		match i:
			6: check(live.issue(3, [unit.id], 0, 0), "record Hold")
			8: check(live.issue(2, [unit.id], unit.x + 2048, unit.z), "record AttackMove")
			11: check(live.issue(11, [unit.id], unit.x + 2048, unit.z + 1024), "record queued Move")
			14: check(live.issue(0, [unit.id], 0, 0), "record Stop")
			17:
				var now: Dictionary = live.snapshot().units[0]
				check(live.issue(1, [unit.id], now.x + 64, now.z), "record short Move")
			33: check(live.issue(1, [unit.id], unit.x + 2048, unit.z), "end replay during a Move")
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
	key(KEY_F)
	check(game.replay_follow_id == 0, "group selection leaves the camera free")
	click_actor(game, unit.id)
	check(game.selected == [unit.id] and game._order_paths().size() == 1, "inspect one moving walker")
	key(KEY_F)
	key(KEY_F, true)
	check(game.replay_follow_id == unit.id and game.camera_focus == game.actors[unit.id].root.position,
		"follow centers the selected actor and ignores key repeat")
	var animation: AnimationPlayer = game.actors[unit.id].animation
	var phase := animation.current_animation_position
	for frame in 6: await process_frame
	check(game.current.tick == tick and animation.current_animation_position == phase, "pose frozen")
	check("Move (moving)" in game.hud.selection.text, "paused inspector keeps the recorded movement")
	check("Strider %d" % unit.id in game.hud.selection.text and "Ctrl+click" in game.hud.connection.text,
		"replay shows the inspected unit number and cycling hint")
	key(KEY_N, true)
	check(game.current.tick == tick, "key repeat ignored")
	key(KEY_N)
	tick += 1
	check(game.replay_paused and game.current.hash == hashes[tick] and positions_match(game), "one tick")
	check(game.camera_focus == game.actors[unit.id].root.position, "follow a paused step")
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
			await process_frame
			await process_frame
			var order_label := "Hold" if next_tick == 7 else "Stop"
			check(game.hud.selection.text.ends_with(order_label), "inspected %s at %d" % [order_label, next_tick])
		elif next_tick in [9, 12]:
			var points := [{"order": walker.order, "x": walker.goal_x, "z": walker.goal_z}]
			points.append_array(walker.order_queue)
			check(paths.size() == 1 and paths[0].id == unit.id and paths[0].points == points,
				"active destination and queued legs at %d" % next_tick)
			await process_frame
			await process_frame
			check(("WAYPOINTS" in game.hud.selection.text) == (next_tick == 12), "waypoint count at %d" % next_tick)
			check("Attack-move (moving)" in game.hud.selection.text, "inspected attack-move at %d" % next_tick)
	for frame in 6: await process_frame
	key(KEY_N)
	key(KEY_SPACE)
	check(game.replay_paused and game.current.hash == hashes[-1] and "Finished" in game.hud.status.text,
		"finished replay remains at its endpoint")
	check("Move (moving)" in game.hud.selection.text, "finished inspector keeps the last tick's movement")
	check(game.replay_follow_id == unit.id and game.camera_focus == game.actors[unit.id].root.position,
		"follow the selected actor to the final recorded position")
	var minimap := InputEventMouseButton.new()
	minimap.button_index = MOUSE_BUTTON_LEFT
	minimap.pressed = true
	minimap.position = game.hud.minimap_rect().get_center()
	root.push_input(minimap, true)
	minimap.pressed = false
	root.push_input(minimap, true)
	check(game.replay_follow_id == 0 and game.camera_focus != game.actors[unit.id].root.position,
		"a minimap click releases the camera at the end of playback")
	key(KEY_F)
	key(KEY_F)
	check(game.replay_follow_id == 0, "F releases a followed actor")
	key(KEY_F)
	key(KEY_R)
	check(not game.replay_paused and game.current.tick == 0 and game.current.hash == hashes[0], "restart")
	check(game.replay_follow_id == 0, "restart restores the spawn camera")
	key(KEY_ESCAPE)
	await scene_changed
	check(current_scene.setup_open, "return to setup")
	await check_packed_selection(live)
	key(KEY_ESCAPE)
	await scene_changed
	await check_move_progress(live)
	key(KEY_ESCAPE)
	await scene_changed
	await check_combat_reactions(live, 6, 620)
	key(KEY_ESCAPE)
	await scene_changed
	await check_combat_reactions(live, 1, 880)
	print("REPLAY STEP ", "passed" if failures.is_empty() else str(failures))
	quit(0 if failures.is_empty() else 1)
