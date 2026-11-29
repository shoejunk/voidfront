"""Compare a packaged --replay / --report run with both native replay readers."""
import argparse
import json
from pathlib import Path
import statistics
import subprocess

from verify_net_match import ROOT, SCALARS, UNIT_FIELDS, digest, require, trace_equal
from verify_rematch import capture_evidence


def verify_snapshot(report, native, player):
    snapshot = report["snapshot"]
    require(native["replay"] and report["player"] == player, "wrong viewpoint or native mode")
    require(snapshot["enemy_ai"] is False and snapshot["replay_complete"], "playback state")
    for key in ("protocol", "width", "height"):
        require(native[key] == snapshot[key], f"setup field {key}")
    require(native["map"] == snapshot["map_id"] and native["ticks"] == snapshot["tick"] == snapshot["replay_ticks"],
            "wrong map or incomplete recording")
    require(int(native["content_id"]) == int(snapshot["content_id"], 16), "different simulation content")

    economy = native["map"] == 2
    # Outside economy, the bridge omits fog cells and exposes an unused tuning
    # constant for population cap. The native diagnostics emit empty player arrays and zero.
    vision = [json.loads(v) if isinstance(v, str) else v for v in snapshot["vision"]]
    require(vision == (native["vision"] if economy else []), "fog differs")
    for key in SCALARS:
        if key != "vision" and (key != "population_cap" or economy):
            require(native[key] == snapshot[key], f"match field {key}")
    require(len(snapshot["units"]) == len(native["units"]) == len(report["presented"]), "different actor counts")
    for unit, expected, actor in zip(snapshot["units"], native["units"], report["presented"], strict=True):
        for key in UNIT_FIELDS:
            require(unit[key] == expected[key], f"unit {expected['id']} field {key}")
        x, z = expected["end"]
        require([unit["x"], unit["z"]] == [x, z] and
                [unit["goal_x"], unit["goal_z"]] == expected["goal"], f"unit {expected['id']} route")
        visible = not economy or expected["player"] == player or vision[player][z // 256 * native["width"] + x // 256] == 2
        require(actor == [expected["id"], x, z, visible], f"actor {expected['id']} position or visibility")


def check_recording(recording, folder, out, player, natives):
    report = json.loads((folder / "final.json").read_text(encoding="utf-8"))
    image_path = folder / "final.png"
    frame = capture_evidence(image_path)
    require(report["renderer"] and report["frame_sha256"] == frame["sha256"], "rendered frame fingerprint")
    require(report["recording_sha256"] == digest(recording), "capture used another recording")
    pixels = subprocess.run(["ffmpeg", "-v", "error", "-xerror", "-err_detect", "crccheck+explode",
                             "-i", image_path, "-frames:v", "1", "-vf", "scale=160:90:flags=area",
                             "-pix_fmt", "gray", "-f", "rawvideo", "pipe:1"], check=True, capture_output=True).stdout
    require(len(pixels) == 160 * 90 and statistics.pstdev(pixels) >= 8, "blank or unreadable final frame")
    builds = []
    out.mkdir(parents=True, exist_ok=False)
    for i, exe in enumerate(natives):
        metrics, trace = out / f"reader-{i}.json", out / f"reader-{i}.trace"
        subprocess.run([exe, "--replay", recording, "--trace", trace, "--metrics", metrics],
                       check=True, stdout=subprocess.DEVNULL)
        native = json.loads(metrics.read_text())
        verify_snapshot(report, native, player)
        expected_count = native["ticks"]
        def completed_rows():
            count = 0
            last_hash = None
            with trace.open() as native_file:
                for count, line in enumerate(native_file, 1):
                    tick, last_hash = map(int, line.split())
                    require(tick == count, "nonconsecutive native trace")
                    yield tick, last_hash
            require(count == expected_count and last_hash == int(report["snapshot"]["hash"], 16),
                    "wrong final tick or hash")

        with (folder / "ticks.trace").open() as view_file:
            rows = ((int(t), int(h, 16)) for t, h in (line.split() for line in view_file))
            trace_equal(rows, completed_rows(), str(exe))
        builds.append({"executable": str(exe), "sha256": digest(exe), "ticks": expected_count})
    summary = {"readers": builds, "replay_sha256": digest(recording), "player": player, "frame": frame,
               "hash": report["snapshot"]["hash"], "ticks": report["snapshot"]["tick"]}
    (out / "summary.json").write_text(json.dumps(summary, indent=2) + "\n")
    print(f"{summary['ticks']} viewer ticks and {len(builds)} native replays matched: {out}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("recording", type=Path)
    parser.add_argument("report", type=Path)
    parser.add_argument("--player", type=int, required=True, choices=(0, 1))
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--native", type=Path, action="append", help="reader to run; repeat for additional builds")
    args = parser.parse_args()
    require(not (ROOT / ".voidfront-agent/STOP").exists(), "stop switch present")
    check_recording(args.recording, args.report, args.out, args.player, args.native or
                    [ROOT / f"build/windows/sim/{cfg}/voidfront_headless.exe" for cfg in ("Debug", "Release")])
