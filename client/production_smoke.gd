extends RefCounted
# Uses the ordinary UI InputEvent path. All recorded state comes from the bridge.
const CardAction = preload("res://command_card.gd").Action
var game
var initial: Dictionary
var samples: Array[Dictionary] = []
var inputs: Array[Dictionary] = []
var checks: Array[String] = []
var errors: Array[String] = []
var captures: Array[Dictionary] = []
var label := ""
var last_tick := -1

func _init(owner) -> void:
	game = owner
	initial = game.current.duplicate(true)
	samples.append(initial)
	last_tick = int(initial.tick)

func check(ok: bool, message: String) -> void:
	if ok: checks.append(message)
	else: errors.append(message)
	print("VOIDFRONT_PRODUCTION_CHECK tick=", game.current.tick, " ok=", ok, " ", message)

func tick() -> void:
	if int(game.current.tick) > last_tick:
		samples.append(game.current.duplicate(true))
		last_tick = int(game.current.tick)
	if game.current.tick >= game.finish_tick: game.completed = true

func record_input(accepted: bool, order: int, at: Vector3, command_actors: Array[int]) -> void:
	inputs.append({"label": label, "accepted": accepted, "order": order, "units": command_actors.duplicate(),
		"x": int(at.x * 256), "z": int(at.z * 256), "event_tick": game.current.tick})

func frames() -> void:
	await game.get_tree().process_frame
	await game.get_tree().process_frame

func key(code: Key) -> void:
	game._smoke_key(code)
	await frames()

func click_command(action: int) -> void:
	var button: Button = game.hud.command_card.buttons[action]
	check(button.is_visible_in_tree(), "Command card shows " + button.text.get_slice("\n", 0))
	if not button.is_visible_in_tree(): return
	var center := button.get_global_rect().get_center()
	game._smoke_mouse(MOUSE_BUTTON_LEFT, center, true)
	game._smoke_mouse(MOUSE_BUTTON_LEFT, center, false)
	await frames()

func mouse(button: MouseButton, point: Vector3, shift := false) -> void:
	var screen: Vector2 = game.camera.unproject_position(point)
	var view: Vector2 = game.get_viewport().get_visible_rect().size
	if not Rect2(Vector2(100, 150), view - Vector2(200, 340)).has_point(screen):
		var rect: Rect2 = game.hud.minimap_rect()
		var nav_point := rect.position + Vector2(point.x, point.z) / Vector2(game.map_size) * rect.size
		game._smoke_mouse(MOUSE_BUTTON_LEFT, nav_point, true)
		game._smoke_mouse(MOUSE_BUTTON_LEFT, nav_point, false)
		await frames()
		screen = game.camera.unproject_position(point)
	game._smoke_mouse(button, screen, true, shift)
	game._smoke_mouse(button, screen, false, shift)
	await frames()

func until(predicate: Callable, limit: int) -> bool:
	while game.current.tick < mini(limit, game.finish_tick) and not predicate.call():
		await game.get_tree().process_frame
	return bool(predicate.call())

func advance_ticks(count: int) -> void:
	var target: int = game.current.tick + count
	await until(func(): return game.current.tick >= target, target)

func carried() -> int:
	var total := 0
	for unit in game.current.units:
		if unit.player == 0: total += int(unit.cargo)
	return total

func own_foundries() -> Array:
	return game.current.structures.filter(func(s): return s.player == 0 and s.kind == 1)

func capture(name: String) -> void:
	if game.capture_path.is_empty(): return
	await RenderingServer.frame_post_draw
	var path: String = game.capture_path.get_basename() + "-" + name + ".png"
	var result: int = game.get_viewport().get_texture().get_image().save_png(path)
	captures.append({"label": name, "tick": game.current.tick, "path": path, "error": result})
	check(result == OK, "Saved " + name + " screenshot")

func striders() -> Array:
	return game.current.units.filter(func(u): return u.player == 0 and u.kind == 0 and u.hp > 0)

func run() -> void:
	await frames()
	check(initial.map_id == 2 and initial.units.size() == 6, "Production starts from economy workers")
	var deposit: Dictionary = initial.deposits[0]
	var anchor: Dictionary = initial.structures[0]
	var worker: Dictionary = initial.units[0]
	await mouse(MOUSE_BUTTON_LEFT, Vector3(worker.x / 256.0, 0.5, worker.z / 256.0))
	check(game.selected == [worker.id] and game.hud.command_card.buttons[CardAction.GATHER].is_visible_in_tree(), "Clicking a worker opens its gathering commands")
	check(game.hud.command_card.heading.text == "Worker   ·   %d/%d HP   ·   Empty cargo" % [worker.hp, worker.max_hp], "Fresh worker card shows its health and empty hold")
	await mouse(MOUSE_BUTTON_LEFT, Vector3(anchor.x / 256.0, 0.5, anchor.z / 256.0))
	check(game.hud.command_card.buttons[CardAction.WORKER].disabled, "Anchor shows unaffordable worker training at match start")
	await click_command(CardAction.SELECT_WORKERS)
	check(game.selected == [1, 2, 3], "Anchor card selects its workers")
	await click_command(CardAction.MOVE)
	await click_command(CardAction.CANCEL_TARGET)
	check(game.target_order == -1 and inputs.is_empty(), "Cancel targeting consumes the card click without issuing a world order")
	label = "gather_for_worker"
	await click_command(CardAction.GATHER)
	var deposit_point := Vector3(deposit.x / 256.0, 0.5, deposit.z / 256.0)
	await mouse(MOUSE_BUTTON_LEFT, deposit_point)
	check(await until(func(): return game.current.salvage[0] >= game.current.worker_cost, 800), "Workers fund their first recruit")
	await click_command(CardAction.STOP)
	await advance_ticks(3)
	await mouse(MOUSE_BUTTON_LEFT, Vector3(anchor.x / 256.0, 0.5, anchor.z / 256.0))
	var worker_bank: int = game.current.salvage[0]
	label = "train_worker"
	await click_command(CardAction.WORKER)
	await advance_ticks(2)
	check(game.current.structures[0].production_queue == 1 and game.current.population_reserved[0] == 1 and game.current.salvage[0] == worker_bank - game.current.worker_cost, "Train Worker charges salvage and reserves one slot at the anchor")
	await capture("training-worker")
	check(await until(func(): return game.current.units.size() > initial.units.size(), game.current.tick + 150), "A trained unit emerges beside the anchor")
	var recruit_id: int = initial.units.size() + 1
	await click_command(CardAction.SELECT_WORKERS)
	check(game.selected == [1, 2, 3, recruit_id] and game.current.population_reserved[0] == 0, "The anchor selects the new worker with the original three")
	label = "gather_for_production"
	await click_command(CardAction.GATHER)
	await mouse(MOUSE_BUTTON_LEFT, deposit_point)
	check(await until(func(): return game.current.units.size() >= recruit_id and game.current.units[recruit_id - 1].cargo > 0, game.current.tick + 350), "The trained worker mines salvage")
	check(await until(func(): return int(game.current.salvage[0]) >= 200, game.finish_tick - 450), "Gathering funds Foundry and two Striders")
	await capture("workers")
	label = "stop_workers"
	await click_command(CardAction.STOP)
	await advance_ticks(3)
	var balance: int = game.current.salvage[0]
	var site := Vector3(9.5, 0, 12.5)
	label = "build_foundry"
	await click_command(CardAction.BUILD)
	await mouse(MOUSE_BUTTON_LEFT, site)
	check(await until(func(): return own_foundries().size() == 1 and own_foundries()[0].build_ticks == game.current.build_duration, game.finish_tick - 240), "Worker completes purchased Foundry")
	check(game.current.salvage[0] == balance - game.current.foundry_cost, "Foundry charges displayed salvage cost")
	await mouse(MOUSE_BUTTON_LEFT, site + Vector3(0, 0.5, 0))
	check(game.selected.is_empty() and game.selected_entity.get("kind", -1) == 1, "Foundry selects without pretending it is a worker")
	var anchor_point := Vector3(anchor.x / 256.0, 0.5, anchor.z / 256.0)
	await mouse(MOUSE_BUTTON_LEFT, anchor_point, true)
	check(game.selected_structures.size() == 2, "Shift-click selects the Foundry and anchor together")
	label = "shared_rally"
	await mouse(MOUSE_BUTTON_RIGHT, Vector3(11.25, 0, 16.25))
	await advance_ticks(2)
	var shared: Dictionary = game.current.structures[0]
	var foundry: Dictionary = own_foundries()[0]
	check(shared.rally_x >= 0 and shared.rally_x == foundry.rally_x and shared.rally_z == foundry.rally_z,
		"The group right-click sets the same rally for both producers")
	await capture("shared-rally")
	await mouse(MOUSE_BUTTON_LEFT, site + Vector3(0, 0.5, 0), true)
	check(game.selected_structures == [anchor.id], "Shift-click removes only the Foundry")
	label = "anchor_minimap_rally"
	var minimap: Rect2 = game.hud.minimap_rect()
	var map_point := minimap.position + Vector2(7.5, 16.5) / Vector2(game.map_size) * minimap.size
	game._smoke_mouse(MOUSE_BUTTON_RIGHT, map_point, true)
	game._smoke_mouse(MOUSE_BUTTON_RIGHT, map_point, false)
	await advance_ticks(3)
	check(game.current.structures[0].rally_x != shared.rally_x and own_foundries()[0].rally_x == shared.rally_x,
		"Minimap retarget changes only the selected anchor")
	await mouse(MOUSE_BUTTON_LEFT, site + Vector3(0, 0.5, 0), true)
	await capture("distinct-rallies")
	await mouse(MOUSE_BUTTON_LEFT, site + Vector3(0, 0.5, 0))
	check(game.selected_structures == [foundry.id], "Reselecting the Foundry restores its rally")
	label = "train_first"
	await click_command(CardAction.STRIDER)
	await advance_ticks(2)
	label = "train_second"
	await key(KEY_T)
	await advance_ticks(5)
	check(own_foundries().size() == 1 and own_foundries()[0].production_queue == 2, "Train button and hotkey each queue one Strider")
	check(game.current.salvage[0] == balance - game.current.foundry_cost - 2 * game.current.strider_cost, "Training charges two displayed unit costs")
	check(game.current.population_reserved[0] == 2, "Queued units reserve population")
	await capture("queued")
	var before_cancel: Dictionary = game.current.duplicate(true)
	label = "cancel_tail"
	await click_command(CardAction.CANCEL_UNIT)
	await advance_ticks(2)
	check(own_foundries().size() == 1 and own_foundries()[0].production_queue == 1, "Cancel removes last queued unit")
	check(game.current.salvage[0] == before_cancel.salvage[0] + game.current.strider_cost, "Cancel refunds full unit cost")
	var previous_foundry: Dictionary = before_cancel.structures.filter(func(s): return s.player == 0 and s.kind == 1)[0] if own_foundries().size() == 1 else {}
	check(not previous_foundry.is_empty() and own_foundries()[0].production_ticks >= previous_foundry.production_ticks, "Cancel preserves active head progress")
	check(game.current.population_reserved[0] == 1, "Cancel releases reserved population")
	await capture("refunded")
	label = "train_replacement"
	await key(KEY_T)
	await advance_ticks(2)
	var before_failure: int = game.current.salvage[0]
	var before_disabled := inputs.size()
	await click_command(CardAction.STRIDER)
	check(game.hud.command_card.buttons[CardAction.STRIDER].disabled and inputs.size() == before_disabled and game.selected_entity.get("kind", -1) == 1, "Unaffordable card click preserves selection and submits no order")
	label = "unaffordable_train"
	await key(KEY_T)
	await advance_ticks(2)
	check(game.current.command_results[0] == 3 and game.current.salvage[0] == before_failure, "Unaffordable purchase rejects without debit")
	check(game.economy_notice.begins_with("Not enough salvage"), "Purchase rejection is visible in HUD")
	await capture("purchase-rejected")
	check(await until(func(): return striders().size() >= 2, game.finish_tick - 50), "Paid queue produces two live Striders")
	check(await until(func():
		for u in striders():
			if u.order != CardAction.STOP or Vector2(u.x - shared.rally_x, u.z - shared.rally_z).length() > 512: return false
		return striders().size() == 2, game.finish_tick - 30), "Both recruits reached the selected Foundry's rally area")
	check(game.current.population_reserved[0] == 0 and game.current.population_used[0] == 6, "Spawning transfers reserved population to four workers and two Striders")
	await capture("produced")
	if not striders().is_empty():
		var unit: Dictionary = striders()[0]
		await mouse(MOUSE_BUTTON_LEFT, Vector3(unit.x / 256.0, 0.5, unit.z / 256.0))
		check(game.selected == [unit.id] and game.selected_entity.is_empty(), "Produced unit can be selected")
		label = "move_produced"
		await click_command(CardAction.MOVE)
		await mouse(MOUSE_BUTTON_LEFT, Vector3(12.5, 0, 14.5))
		check(await until(func():
			for moved in striders():
				if moved.id == unit.id and Vector2(moved.x - unit.x, moved.z - unit.z).length() > 256: return true
			return false, game.finish_tick), "Produced Strider responds to movement input")
		await capture("moved")
	game.completed = true
	var final_snapshot: Dictionary = game.current.duplicate(true)
	var replay_path: String = game.report_path.get_basename() + ".vfr"
	var replay: PackedByteArray = game.bridge.replay_bytes()
	var replay_file := FileAccess.open(replay_path, FileAccess.WRITE)
	check(replay_file != null and not replay.is_empty(), "Replay bytes available")
	if replay_file:
		replay_file.store_buffer(replay)
		replay_file.close()
	if not game.capture_path.is_empty():
		await RenderingServer.frame_post_draw
		check(game.get_viewport().get_texture().get_image().save_png(game.capture_path) == OK, "Final screenshot saved")
	await key(KEY_R)
	check(game.current.tick == 0 and game.current.hash == initial.hash, "Input restart restores identical economy state")
	check(game.selected.is_empty() and game.selected_entity.is_empty() and not game.build_pending and not game.order_mark.visible, "Restart clears selections and feedback")
	var trace: Array = []
	for snapshot in samples: trace.append({"tick": snapshot.tick, "hash": snapshot.hash})
	var report := {"ok": errors.is_empty(), "mode": "production", "setup": {"map_id": initial.map_id, "width": initial.width, "height": initial.height, "protocol": initial.protocol, "content_id": initial.content_id},
		"initial_snapshot": initial, "final_snapshot": final_snapshot, "snapshots": samples, "trace": trace, "inputs": inputs,
		"checks": checks, "errors": errors, "captures": captures, "replay_path": replay_path,
		"note": "Packaged input events cover an anchor-trained worker mining salvage, Foundry construction, two Strider spawns, cancellation, purchase rejection, movement and restart."}
	var output := FileAccess.open(game.report_path, FileAccess.WRITE)
	if output: output.store_string(JSON.stringify(report, "\t"))
	else: errors.append("Cannot save report")
	print("VOIDFRONT_PRODUCTION ok=", errors.is_empty(), " tick=", final_snapshot.tick, " errors=", errors)
	game.get_tree().quit(0 if errors.is_empty() else 1)
