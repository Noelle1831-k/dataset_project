"""Deterministic generator for the Animation Creator semantic test suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")


def emit(cmds):
    return "\n".join(cmds) + "\n"


def case_basic():
    return emit([
        "DEF 1 hero char",
        "KEY 1 0 0 0 linear",
        "KEY 1 10 100 50 easein",
        "QUERY 1 5",
        "QUERY 1 10",
        "LIST char",
        "STATS",
    ])


def case_workflow():
    return emit([
        "DEF 5 walker char",
        "DEF 6 crate prop",
        "KEY 5 0 0 0 linear",
        "KEY 5 8 80 16 easein",
        "KEY 6 2 10 10 easeout",
        "QUERY 5 4",
        "DEL 6",
        "UNDO",
        "LIST -",
        "RANK 3",
        "STATS",
        "QUIT",
        "DEF 9 ignored fx",
    ])


def case_crud():
    return emit([
        "DEF 10 walker char",
        "DEF 20 prop_box prop",
        "DEF 30 bg_sky scene",
        "DEF 40 spark fx",
        "KEY 10 0 0 0 linear",
        "KEY 10 12 60 0 linear",
        "KEY 10 24 120 40 easein",
        "QUERY 10 0",
        "QUERY 10 6",
        "QUERY 10 12",
        "QUERY 10 18",
        "QUERY 10 24",
        "QUERY 10 100",
        "KEY 20 5 -5 -5 easeout",
        "QUERY 20 5",
        "LIST -",
        "STATS",
    ])


def case_linear():
    return emit([
        "DEF 5 slide scene",
        "KEY 5 0 -1000 500 linear",
        "KEY 5 10 1000 -500 linear",
        "QUERY 5 0",
        "QUERY 5 1",
        "QUERY 5 3",
        "QUERY 5 5",
        "QUERY 5 7",
        "QUERY 5 9",
        "QUERY 5 10",
        "QUERY 5 11",
        "STATS",
    ])


def case_ease():
    return emit([
        "DEF 1 a char",
        "DEF 2 b char",
        "DEF 3 c char",
        "KEY 1 0 0 0 linear",
        "KEY 1 10 100 100 linear",
        "KEY 2 0 0 0 easein",
        "KEY 2 10 100 100 easein",
        "KEY 3 0 0 0 easeout",
        "KEY 3 10 100 100 easeout",
        "QUERY 1 3",
        "QUERY 2 3",
        "QUERY 3 3",
        "QUERY 1 7",
        "QUERY 2 7",
        "QUERY 3 7",
        "STATS",
    ])


def case_delete_restore():
    return emit([
        "DEF 7 star fx",
        "KEY 7 0 0 0 linear",
        "KEY 7 4 40 8 linear",
        "KEY 7 9 90 27 easein",
        "DEL 7",
        "QUERY 7 4",
        "LIST -",
        "UNDO",
        "QUERY 7 4",
        "STATS",
        "UNDO",
        "QUERY 7 9",
        "UNDO",
        "QUERY 7 0",
        "STATS",
    ])


def case_list_filter():
    return emit([
        "DEF 1 alpha char",
        "DEF 2 alpha prop",
        "DEF 3 beta char",
        "DEF 4 beta char",
        "DEF 5 gamma scene",
        "DEF 6 delta fx",
        "KEY 1 0 0 0 linear",
        "KEY 1 5 5 5 linear",
        "KEY 3 0 0 0 linear",
        "LIST char",
        "LIST prop",
        "LIST scene",
        "LIST fx",
        "LIST -",
        "LIST dance",
        "DEL 3",
        "LIST char",
    ])


def case_rank_ties():
    return emit([
        "DEF 4 d char",
        "DEF 2 b char",
        "DEF 9 z char",
        "DEF 7 g char",
        "KEY 4 0 0 0 linear",
        "KEY 4 5 10 10 linear",
        "KEY 2 0 0 0 linear",
        "KEY 2 5 10 10 linear",
        "KEY 9 0 5 5 linear",
        "KEY 9 5 15 15 linear",
        "KEY 7 0 0 0 linear",
        "KEY 7 5 30 0 linear",
        "RANK 2",
        "RANK 9",
        "RANK 0",
        "DEL 9",
        "RANK 2",
        "STATS",
    ])


def case_stats():
    return emit([
        "DEF 1 one char",
        "DEF 2 two char",
        "DEF 3 three char",
        "DEF 4 four fx",
        "KEY 1 0 0 0 linear",
        "KEY 1 10 100 0 linear",
        "KEY 2 0 0 0 easein",
        "KEY 2 4 40 40 easeout",
        "KEY 2 9 10 5 linear",
        "KEY 3 2 -2 -2 linear",
        "STATS",
        "DEL 3",
        "STATS",
        "DEL 4",
        "STATS",
        "UNDO",
        "UNDO",
        "STATS",
    ])


def case_undo_chain():
    return emit([
        "DEF 1 hero char",
        "KEY 1 0 0 0 linear",
        "KEY 1 6 60 60 easein",
        "DEL 1",
        "UNDO",
        "QUERY 1 3",
        "STATS",
        "UNDO",
        "QUERY 1 6",
        "UNDO",
        "QUERY 1 0",
        "UNDO",
        "LIST -",
        "STATS",
        "UNDO",
    ])


def case_reorder():
    return emit([
        "DEF 8 track char",
        "KEY 8 30 300 30 easeout",
        "KEY 8 10 100 10 easein",
        "KEY 8 20 200 20 linear",
        "KEY 8 0 0 0 linear",
        "LIST -",
        "QUERY 8 5",
        "QUERY 8 15",
        "QUERY 8 25",
        "QUERY 8 35",
        "STATS",
    ])


def case_empty():
    return "\n   \n\n\t\n"


def case_thresholds():
    return emit([
        "DEF 1 low char",
        "DEF 9999 high fx",
        "KEY 1 0 -1000000 1000000 linear",
        "KEY 1 100000 1000000 -1000000 linear",
        "KEY 9999 0 0 0 linear",
        "QUERY 1 0",
        "QUERY 1 100000",
        "QUERY 1 50000",
        "QUERY 9999 0",
        "RANK 1",
        "RANK 2",
        "STATS",
    ])


def case_extremes():
    return emit([
        "DEF 1 neg char",
        "KEY 1 0 -7 -9 linear",
        "KEY 1 3 8 11 easein",
        "KEY 1 6 -13 17 easeout",
        "QUERY 1 1",
        "QUERY 1 2",
        "QUERY 1 4",
        "QUERY 1 5",
        "KEY 1 7 0 0 linear",
        "STATS",
        "RANK 5",
        "DEL 1",
        "UNDO",
        "STATS",
    ])


def case_single():
    return emit([
        "DEF 1 solo char",
        "KEY 1 42 5 -5 easein",
        "QUERY 1 0",
        "QUERY 1 42",
        "QUERY 1 99999",
        "DEF 2 solo char",
        "KEY 2 0 3 4 easeout",
        "DEF 3 solo char",
        "KEY 3 7 -3 -4 linear",
        "KEY 3 9 -3 -4 linear",
        "LIST solo",
        "LIST -",
        "RANK 3",
        "STATS",
    ])


def case_early_exits():
    return emit([
        "DEF 1 a char",
        "DEF 2 b prop",
        "KEY 1 0 0 0 linear",
        "DEF 4",
        "DEF 4 x",
        "DEF 4 ok char",
        "KEY 1 0 1 1 linear",
        "KEY 1 1 1 1 bounce",
        "QUIT",
        "DEF 3 ghost char",
        "LIST -",
        "STATS",
    ])


def case_loops():
    return emit([
        "DEF 1 a char",
        "KEY 1 0 0 0 linear",
        "KEY 1 4 40 0 linear",
        "KEY 1 9 90 10 easein",
        "KEY 1 100 1000 1000 easeout",
        "QUERY 1 2",
        "QUERY 1 6",
        "QUERY 1 50",
        "QUERY 1 99",
        "DEF 2 b char",
        "DEF 3 c char",
        "DEL 2",
        "KEY 2 0 0 0 linear",
        "DEL 3",
        "UNDO",
        "UNDO",
        "LIST -",
        "RANK 3",
        "STATS",
    ])


def case_err_syntax():
    return emit([
        "DEF 1 hero",
        "DEF 1",
        "DEF",
        "KEY 1 0 0 0",
        "KEY 1 zero 0 0 linear",
        "KEY 1 0 0 0",
        "QUERY 1 0",
        "QUERY",
        "STATS now",
        "RANK 1 2",
        "UNDO extra",
        "LIST",
        "LIST char extra",
        "def 1 x char",
        "FLY 1",
    ])


def case_err_domain():
    return emit([
        "DEF 1 hero char",
        "DEF 1 twin char",
        "DEF 0 bad char",
        "DEF 2 Bad char",
        "DEF 3 bob sprite",
        "DEF 9999 ok prop",
        "DEF 10000 x char",
        "KEY 1 0 0 0 linear",
        "KEY 1 0 1 1 linear",
        "KEY 1 100001 0 0 linear",
        "KEY 1 5 2000000 0 linear",
        "KEY 1 5 0 0 bounce",
        "KEY 42 5 0 0 linear",
        "QUERY 9999 0",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST char",
        "STATS",
        "DEF 1 hero char",
        "KEY 1 0 0 0 easeout",
        "QUERY 1 0",
        "RANK 4",
        "STATS",
    ])


def case_history_cap():
    cmds = []
    for n in range(1, 206):
        cmds.append("DEF %d cap%03d char" % (n, n))
    for _ in range(200):
        cmds.append("UNDO")
    cmds.append("STATS")
    cmds.append("LIST char")
    return emit(cmds)


def case_stress_scale():
    rng = random.Random(2026)
    kinds = ["char", "prop", "scene", "fx"]
    cmds = []
    for n in range(1, 41):
        cmds.append("DEF %d anim%02d %s" % (n, n, kinds[n % 4]))
    for n in range(1, 41):
        base = rng.randint(0, 400)
        x = rng.randint(-500, 500)
        for step in range(9):
            frame = base + step * 5
            x += rng.randint(-40, 40)
            y = rng.randint(-100, 100)
            ease = ["linear", "easein", "easeout"][step % 3]
            cmds.append("KEY %d %d %d %d %s" % (n, frame, x, y, ease))
    for _ in range(150):
        tid = rng.randint(1, 40)
        cmds.append("QUERY %d %d" % (tid, rng.randint(0, 600)))
    for _ in range(25):
        cmds.append("LIST %s" % rng.choice(kinds + ["-"]))
    for _ in range(20):
        cmds.append("RANK %d" % rng.randint(1, 30))
    for _ in range(10):
        cmds.append("UNDO")
    for _ in range(5):
        cmds.append("STATS")
    cmds.append("QUIT")
    return emit(cmds)


def case_churn():
    rng = random.Random(2026)
    cmds = []
    for n in range(1, 17):
        cmds.append("DEF %d churn%d %s" % (n, n, ["char", "prop", "fx", "scene"][n % 4]))
        cmds.append("KEY %d 0 0 0 linear" % n)
    for step in range(500):
        pick = rng.randint(0, 99)
        tid = rng.randint(1, 16)
        if pick < 35:
            frame = step * 3 + rng.randint(0, 2)
            cmds.append("KEY %d %d %d %d %s" % (
                tid, frame, rng.randint(-200, 200), rng.randint(-200, 200),
                ["linear", "easein", "easeout"][step % 3]))
        elif pick < 60:
            cmds.append("QUERY %d %d" % (tid, rng.randint(0, 900)))
        elif pick < 70:
            cmds.append("DEL %d" % tid)
        elif pick < 85:
            cmds.append("UNDO")
        elif pick < 90:
            cmds.append("LIST %s" % rng.choice(["char", "prop", "fx", "scene", "-"]))
        elif pick < 95:
            cmds.append("RANK %d" % rng.randint(1, 8))
        else:
            cmds.append("STATS")
    return emit(cmds)


CASES = [
    ("01_smoke_basic", "smoke", "Basic define, keyframe, sample, list and stats.", case_basic),
    ("02_smoke_workflow", "smoke", "Create, delete, undo, rank and quit mid-stream.", case_workflow),
    ("03_func_track_crud", "functional", "All four track kinds with keyframes and clamped sampling.", case_crud),
    ("04_func_interp_linear", "functional", "Linear interpolation across negative coordinates.", case_linear),
    ("05_func_interp_eases", "functional", "Ease-in and ease-out sampling on identical segments.", case_ease),
    ("06_func_delete_restore", "functional", "Delete then undo restores track with all keyframes.", case_delete_restore),
    ("07_func_list_filter", "functional", "Kind filtering plus name and id ordering in listings.", case_list_filter),
    ("08_func_rank_ties", "functional", "Motion ranking with ascending id tie-breaks and clamped k.", case_rank_ties),
    ("09_func_stats_aggregate", "functional", "Aggregate keys, motion, mean, median and span across deletes.", case_stats),
    ("10_func_undo_chain", "functional", "Chained undo steps peel back keyframes, deletes and definitions.", case_undo_chain),
    ("11_edge_empty", "boundary", "Empty stdin, whitespace-only lines and tabs produce no output.", case_empty),
    ("12_edge_thresholds", "boundary", "Exact id, frame and coordinate limits plus clamped ranking.", case_thresholds),
    ("13_edge_zero_neg_extremes", "boundary", "Zero motion, negative deltas and truncation toward zero.", case_extremes),
    ("14_edge_single_and_ties", "boundary", "Single-keyframe tracks, empty tracks and equal-motion ties.", case_single),
    ("15_cf_early_exits", "control_flow", "Guard-clause failures and QUIT stopping later commands.", case_early_exits),
    ("16_cf_loop_continue_break", "control_flow", "Segment scan loops across missing tracks and undo replays.", case_loops),
    ("17_err_syntax_args", "error_handling", "Wrong arity, non-integers, unknown verbs and bad casing.", case_err_syntax),
    ("18_err_domain_recovery", "error_handling", "Domain rejections followed by valid recovery commands.", case_err_domain),
    ("19_stress_scale", "stress", "610 deterministic commands over 40 tracks with queries and reports.", case_stress_scale),
    ("20_stress_adversarial_churn", "stress", "500 interleaved key, delete, undo and query operations.", case_churn),
    ("21_func_keyframe_reorder", "functional", "Out-of-order keyframe inserts keep frames sorted for sampling.", case_reorder),
    ("22_edge_history_cap", "boundary", "History capped at 200 entries across 205 definitions.", case_history_cap),
]


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p096_animation_creator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, description, build in CASES:
        text = build()
        in_name = cid + ".in"
        with open(os.path.join(CASE_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
