"""Deterministic semantic-preservation case generator (seed 2026)."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
rng = random.Random(2026)
CASES_LIST = []


def add(case_id, tag, text, description):
    """Write one .in case and register its manifest entry."""
    os.makedirs(CASES, exist_ok=True)
    name = "cases/" + case_id + ".in"
    with open(os.path.join(BASE, name), "w", encoding="utf-8") as handle:
        handle.write(text)
    if not text.endswith("\n"):
        handle.write("\n")
    CASES_LIST.append({
        "id": case_id,
        "tag": tag,
        "in_file": name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def script(lines):
    return "\n".join(lines) + "\n"


def smoke_basic():
    lines = [
        "DEF hero 6 4 11",
        "BG hero 40",
        "SELECT hero 1 1 3 2",
        "QUERY hero",
        "REPLACE hero 0",
        "CROP hero",
        "QUERY hero",
        "STATS",
    ]
    add("01_smoke_basic", "smoke", script(lines),
        "Create canvas, detect background, refine selection, crop and query.")


def smoke_workflow():
    lines = [
        "DEF studio 5 5 9",
        "DEF studio_b 4 3 21",
        "BG studio 50",
        "SELECT studio 0 0 2 2",
        "BG studio_b 10",
        "TOP 4",
        "UNDO",
        "TOP 1",
        "STATS",
        "REPLACE studio -1",
        "QUERY studio",
    ]
    add("02_smoke_workflow", "smoke", script(lines),
        "Two-canvas workflow with ranking, undo of BG and transparent export.")


def func_def_query():
    lines = ["DEF alpha 4 3 7", "QUERY alpha", "DEF beta 7 2 100", "QUERY beta",
             "DEF gamma 3 3 0", "STATS", "TOP 3"]
    add("03_func_def_query", "functional", script(lines),
        "Canvas synthesis formula, empty-mask metrics and multi-canvas stats.")


def func_bg_detection():
    lines = ["DEF photo 8 6 13", "BG photo 0", "QUERY photo", "BG photo 25",
             "QUERY photo", "BG photo 120", "QUERY photo", "TOP 2"]
    add("04_func_bg_detection", "functional", script(lines),
        "Background detection sweep across exact, mid and wide tolerances.")


def func_select_refine():
    lines = ["DEF mask 6 6 5", "BG mask 200", "QUERY mask",
             "SELECT mask 2 2 4 4", "SELECT mask 0 0 1 1", "SELECT mask 4 1 5 5",
             "QUERY mask", "SELECT mask 9 9 12 12", "QUERY mask"]
    add("05_func_select_refine", "functional", script(lines),
        "Selection refinement with clipping and an out-of-range rectangle.")


def func_crop_export():
    lines = ["DEF c1 7 5 31", "BG c1 90", "QUERY c1", "SELECT c1 3 1 5 3",
             "CROP c1", "QUERY c1", "REPLACE c1 128", "QUERY c1",
             "CROP c1", "QUERY c1", "STATS"]
    add("06_func_crop_export", "functional", script(lines),
        "Crop to subject bbox, replacement colour persistence and repeat crop.")


def func_undo_chain():
    lines = ["DEF u1 5 4 8", "BG u1 30", "SELECT u1 1 1 2 2", "CROP u1",
             "UNDO", "UNDO", "UNDO", "QUERY u1", "UNDO", "QUERY u1",
             "UNDO", "QUERY u1", "UNDO", "TOP 2", "UNDO"]
    add("07_func_undo_chain", "functional", script(lines),
        "Deep undo chain including removal of a canvas created by DEF.")


def func_ranking_ties():
    lines = ["DEF t1 4 4 1", "DEF t2 4 4 1", "DEF t3 4 4 1", "DEF t4 3 3 2",
             "BG t1 60", "BG t2 60", "BG t3 5", "BG t4 60",
             "SELECT t2 0 0 1 1", "TOP 2", "TOP 9", "TOP 1", "QUERY t2"]
    add("08_func_ranking_ties", "functional", script(lines),
        "Ranking ties resolved by ascending identifier and K truncation.")


def func_stats_aggregate():
    lines = ["DEF s1 3 2 2", "DEF s2 2 5 9", "DEF s3 1 1 500",
             "BG s1 15", "SELECT s2 1 0 1 4", "REPLACE s3 -1",
             "STATS", "QUERY s1", "QUERY s2", "QUERY s3", "STATS"]
    add("09_func_stats_aggregate", "functional", script(lines),
        "Workspace totals, global floor mean and per-canvas metrics.")


def func_cross_command():
    lines = ["DEF layer 6 5 17", "BG layer 45", "SELECT layer 1 2 4 3",
             "REPLACE layer 200", "CROP layer", "QUERY layer", "TOP 2",
             "UNDO", "QUERY layer", "SELECT layer 0 0 1 1", "TOP 1", "STATS"]
    add("10_func_cross_command", "functional", script(lines),
        "Interleaved detection, refinement, crop, ranking and rollback.")


def edge_empty():
    add("11_edge_empty", "boundary", "\n \n\t\n   \n", "Whitespace-only stdin yields no output.")


def edge_thresholds():
    lines = ["DEF e1 5 5 3"]
    for tol in (0, 1, 2, 3, 254, 255, 0, 64, 192):
        lines.append("BG e1 %d" % tol)
        lines.append("QUERY e1")
    lines.append("TOP 1")
    add("12_edge_thresholds", "boundary", script(lines),
        "Tolerance equality boundaries from 0 through 255 and full-coverage BG.")


def edge_zero_neg_extremes():
    lines = ["DEF z1 1 1 0", "BG z1 255", "QUERY z1", "SELECT z1 -4 -4 -1 -1",
             "SELECT z1 -3 -2 0 0", "QUERY z1", "REPLACE z1 -1", "REPLACE z1 255",
             "REPLACE z1 0", "QUERY z1", "DEF z2 1 1 1000", "BG z2 0", "QUERY z2",
             "CROP z1", "QUERY z1"]
    add("13_edge_zero_neg_extremes", "boundary", script(lines),
        "Signed coordinate guards plus extreme colours, seeds and sizes.")


def edge_single_and_ties():
    lines = ["DEF a 1 1 4", "DEF b 1 1 4", "DEF c 1 1 4", "DEF d 1 1 5",
             "BG a 255", "BG b 255", "BG c 255", "BG d 255",
             "QUERY a", "QUERY b", "QUERY d", "TOP 3", "TOP 1", "STATS"]
    add("14_edge_single_and_ties", "boundary", script(lines),
        "One-pixel canvases with identical ratios and identifier tie-breaks.")


def cf_early_exits():
    lines = ["DEF q1 3 4 6", "QUERY q1", "BADCMD now", "QUIT",
             "DEF ignored 2 2 1", "QUERY ignored", "STATS"]
    add("15_cf_early_exits", "control_flow", script(lines),
        "QUIT terminates the loop early so following commands never execute.")


def cf_loop_continue_break():
    lines = ["DEF flow 4 4 12", "BG flow 20"]
    for step in range(14):
        if step % 3 == 0:
            lines.append("QUERY flow")
        elif step % 3 == 1:
            lines.append("SELECT flow 0 0 %d %d" % (step % 4, (step + 1) % 4))
        else:
            lines.append("BG flow %d" % (step * 7))
    lines.extend(["TOP 1", "STATS", "UNDO", "QUERY flow", "UNDO", "UNDO",
                  "UNDO", "QUERY flow", "TOP 2", "STATS"])
    add("16_cf_loop_continue_break", "control_flow", script(lines),
        "Alternating command families plus undo drain past the recording floor.")


def err_syntax_args():
    lines = ["DEF", "DEF onlyid", "def Bad 3 3 1", "DEF bad-id 2 2 1",
             "DEF toolongidentifier 2 2 1", "DEF x 0 2 1", "DEF y 2 65 1",
             "DEF z 2 2 1001", "DEF f 2.5 2 1", "DEF g +3 2 1",
             "BG a", "SELECT a 1 2", "TOP", "TOP 0", "TOP 101", "STATS extra",
             "UNDO now", "NOPE", "DEF ok 2 2 1", "QUERY ok"]
    add("17_err_syntax_args", "error_handling", script(lines),
        "Syntax, arity and range violations followed by a valid recovery.")


def err_domain_recovery():
    lines = ["QUERY ghost", "UNDO", "UNDO", "DEF r 3 3 4",
             "CROP r", "DEF r 2 2 5", "REPLACE r 300",
             "SELECT r 5 5 7 7", "SELECT r 2 2 1 1", "BG r -1",
             "BG r 30", "SELECT r 0 0 1 1", "CROP r", "QUERY r",
             "TOP 2", "STATS", "UNDO", "TOP 1"]
    add("18_err_domain_recovery", "error_handling", script(lines),
        "Missing ids, empty subject crop, duplicate ids and recovery flow.")


def stress_scale():
    lines = ["STATS"]
    ids = []
    for i in range(18):
        width = 8 + (i % 5) * 4
        height = 6 + (i % 4) * 3
        ident = "img%03d" % i
        lines.append("DEF %s %d %d %d" % (ident, width, height, (i * 53) % 1001))
        lines.append("BG %s %d" % (ident, 38 + (i % 20)))
        ids.append(ident)
    steps = 560
    for step in range(steps):
        pick = ids[(step * 7) % len(ids)]
        action = step % 9
        if action == 0:
            x2 = 3 + step % 6
            y2 = 2 + step % 4
            lines.append("SELECT %s 0 0 %d %d" % (pick, x2, y2))
        elif action == 1:
            lines.append("BG %s %d" % (pick, (step * 3) % 256))
        elif action == 2:
            lines.append("QUERY %s" % pick)
        elif action == 3:
            lines.append("REPLACE %s %d" % (pick, (step % 256)))
        elif action == 4:
            lines.append("UNDO")
        elif action == 5:
            lines.append("TOP %d" % (1 + step % 6))
        elif action == 6:
            lines.append("STATS")
        elif action == 7:
            lines.append("CROP %s" % pick)
        else:
            lines.append("SELECT %s 1 1 %d %d" % (pick, 2 + step % 4, 1 + step % 3))
    lines.append("STATS")
    lines.append("TOP 18")
    add("19_stress_scale", "stress", script(lines),
        "Six hundred mixed commands over eighteen canvases with periodic undo.")


def stress_churn():
    lines = []
    live = []
    for step in range(320):
        action = step % 7
        ident = "ch%03d" % (step % 40)
        if action == 0:
            lines.append("DEF %s %d %d %d" % (ident, 2 + step % 5, 2 + step % 4, step % 997))
            live.append(ident)
        elif action == 1:
            lines.append("BG %s %d" % (ident, (step * 11) % 256))
        elif action == 2:
            lines.append("SELECT %s %d %d %d %d" % (ident, 0, 0, step % 4, step % 3))
        elif action == 3:
            lines.append("CROP %s" % ident)
        elif action == 4:
            lines.append("UNDO")
        elif action == 5:
            lines.append("QUERY %s" % ident)
        else:
            lines.append("TOP 3")
    lines.extend(["STATS", "TOP 10", "UNDO"])
    add("20_stress_adversarial_churn", "stress", script(lines),
        "Interleaved create, refine, crop, undo and query churn with id reuse.")


def extra_undo_crop():
    lines = ["DEF deep 9 9 77", "BG deep 12", "SELECT deep 2 2 6 6", "QUERY deep",
             "CROP deep", "QUERY deep", "UNDO", "QUERY deep", "UNDO", "QUERY deep",
             "UNDO", "QUERY deep", "UNDO", "QUERY deep", "TOP 1", "STATS"]
    add("21_func_undo_crop", "functional", script(lines),
        "Crop and selection undo replay of width, height and mask.")


def extra_err_mixed():
    lines = ["DEF 1bad 2 2 1", "DEF ok1 2 2 1", "QUERY OK1", "query ok1",
             "SELECT ok1 a b c d", "SELECT ok1 0 0 1 1", "REPLACE ok1 256",
             "REPLACE ok1 -2", "TOP -1", "TOP zero", "STATS", "UNDO", "QUERY ok1",
             "DEF ok2 1 2 3", "BG ok2 255", "CROP ok2", "QUERY ok1"]
    add("22_err_mixed_protocol", "error_handling", script(lines),
        "Mixed case commands, non-numeric args, domain limits and recovery.")


def main():
    """Generate all cases and the manifest."""
    smoke_basic()
    smoke_workflow()
    func_def_query()
    func_bg_detection()
    func_select_refine()
    func_crop_export()
    func_undo_chain()
    func_ranking_ties()
    func_stats_aggregate()
    func_cross_command()
    edge_empty()
    edge_thresholds()
    edge_zero_neg_extremes()
    edge_single_and_ties()
    cf_early_exits()
    cf_loop_continue_break()
    err_syntax_args()
    err_domain_recovery()
    stress_scale()
    stress_churn()
    extra_undo_crop()
    extra_err_mixed()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p383_photo_background_remover",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES_LIST))


if __name__ == "__main__":
    main()
