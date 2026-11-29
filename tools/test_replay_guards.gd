extends SceneTree

# Exercise the read-only viewer with the bridge's own two-command recording.
# The second file has valid syntax, but its second order belongs to the enemy.
var failures: Array[String] = []

func check(condition: bool, message: String) -> void:
	if not condition: failures.append(message)

func _initialize() -> void:
	var bridge: RefCounted = ClassDB.instantiate("VoidfrontBridge")
	if not bridge or not bridge.reset_scale(1, 1, false):
		push_error("Cannot start the replay guard fixture.")
		quit(1)
		return
	bridge.advance()
	var prefix: Dictionary = bridge.snapshot()
	for x in [2200, 2400]:
		check(bridge.issue(1, PackedInt32Array([1]), x, 9000), "record a Move")
	bridge.advance()
	var endpoint: Dictionary = bridge.snapshot()
	var bytes: PackedByteArray = bridge.replay_bytes()
	var good := FileAccess.create_temp(FileAccess.READ_WRITE, "voidfront-orders", "vfr")
	var bad := FileAccess.create_temp(FileAccess.READ_WRITE, "voidfront-wrong-owner", "vfr")
	if not good or not bad or bytes.size() < 4:
		push_error("Cannot create temporary replay fixtures.")
		quit(1)
		return
	good.store_buffer(bytes)
	good.flush()
	# Each canonical Move ends with its sole 32-bit unit ID.
	bytes.encode_u32(bytes.size() - 4, 2)
	bad.store_buffer(bytes)
	bad.flush()
	check(bridge.open_replay(good.get_path_absolute()).is_empty(), "read the valid recording")
	check(bridge.advance_replay().is_empty() and bridge.snapshot().hash == prefix.hash, "play to first tick")
	check(not bridge.issue(1, PackedInt32Array([1]), 2200, 9000), "reject live orders")
	bridge.advance()
	check(bridge.snapshot().hash == prefix.hash and bridge.replay_bytes().is_empty(), "ordinary advance cannot mutate playback")
	check(bridge.advance_replay().is_empty() and bridge.snapshot().hash == endpoint.hash, "play accepted orders")
	check(bridge.advance_replay().is_empty() and bridge.snapshot().tick == 2, "stop at the recorded endpoint")
	check(bridge.open_replay(bad.get_path_absolute()).is_empty() and bridge.advance_replay().is_empty(), "reach the malformed turn")
	var before: Dictionary = bridge.snapshot()
	var error: String = bridge.advance_replay()
	check(not error.is_empty() and error == bridge.advance_replay(), "retain the first runtime rejection")
	check(bridge.snapshot() == before, "reject the full turn and retain the last committed hash")
	check(bridge.restart_replay() and bridge.snapshot().tick == 0, "restart after rejection")
	check(bridge.advance_replay().is_empty() and bridge.snapshot().hash == prefix.hash, "restart restores the recorded prefix")
	bridge.reset(1, false)
	check(bridge.issue(1, PackedInt32Array([1]), 2200, 2000), "reset restores ordinary command input")
	print("REPLAY GUARDS ", "passed" if failures.is_empty() else str(failures))
	quit(0 if failures.is_empty() else 1)
