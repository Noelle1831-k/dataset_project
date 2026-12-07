"""Deterministic generator for the 22-case semantic-preservation suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
TASK_ID = "p390_photo_frame_organizer"


def write_case(case_id, tag, description, lines):
    path = os.path.join(CASES_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines))
        handle.write("\n")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def build_basic():
    lines = [
        "CATEGORY rustic wood",
        "CATEGORY modern steel",
        "FRAME f1 alpha rustic 120 180 7400",
        "FRAME f2 beta modern 200 260 8100",
        "TAG f1 warm",
        "TAG f2 cool",
        "SEARCH * 0 -",
        "STATS",
        "RANK 2",
        "QUIT",
    ]
    return lines


def build_workflow():
    return [
        "CATEGORY vintage sepia",
        "CATEGORY gallery white",
        "FRAME fr_a dawn vintage 300 400 6200",
        "FRAME fr_b dusk gallery 500 700 9000",
        "TAG fr_a soft",
        "TAG fr_b bold",
        "TAG fr_b soft",
        "UPDATE fr_a 8800",
        "APPLY ph1 fr_b",
        "APPLY ph2 fr_a",
        "PHOTO ph1",
        "SEARCH gallery 8000 soft",
        "RANK 3",
        "STATS",
        "HISTORY",
        "UNDO",
        "UNDO",
        "STATS",
        "HISTORY",
        "QUIT",
    ]


def build_categories():
    return [
        "CATEGORY rustic wood",
        "CATEGORY rustic wood",
        "CATEGORY modern steel",
        "CATEGORY ornate gold",
        "CATEGORY ornate gold",
        "STATS",
        "CATEGORY holz wood",
        "CATEGORY bohemian rattan",
        "HISTORY",
        "QUIT",
    ]


def build_frames():
    lines = ["CATEGORY rustic wood", "CATEGORY modern steel"]
    for index in range(1, 9):
        fid = "f" + str(index)
        cat = "rustic" if index % 2 == 1 else "modern"
        lines.append("FRAME " + fid + " name" + str(index) + " " + cat + " " + str(100 + index) + " " + str(200 + index) + " " + str(1000 * index))
    lines.extend(["STATS", "RANK 4", "SEARCH rustic 0 -", "QUIT"])
    return lines


def build_tags():
    return [
        "CATEGORY rustic wood",
        "FRAME f1 alpha rustic 100 200 5000",
        "FRAME f2 beta rustic 300 400 6000",
        "TAG f1 warm",
        "TAG f1 warm",
        "TAG f2 warm",
        "TAG f2 bold",
        "TAG f1 soft",
        "TAGSCAN warm",
        "SEARCH * 0 warm",
        "SEARCH * 0 bold",
        "HISTORY",
        "UNDO",
        "TAGSCAN warm",
        "STATS",
        "QUIT",
    ]


def build_update_delete():
    return [
        "CATEGORY modern steel",
        "CATEGORY rustic wood",
        "FRAME f1 alpha modern 100 200 3000",
        "FRAME f2 beta modern 100 200 4000",
        "FRAME f3 gamma rustic 100 200 5000",
        "UPDATE f2 9500",
        "UPDATE f1 0",
        "DELETE f3",
        "SEARCH * 0 -",
        "STATS",
        "RANK 3",
        "UNDO",
        "UNDO",
        "SEARCH * 0 -",
        "CATLIST modern",
        "QUIT",
    ]


def build_search():
    lines = ["CATEGORY rustic wood", "CATEGORY modern steel"]
    ratings = [1200, 4000, 4000, 7000, 7000, 9999, 10000, 0]
    for index, rating in enumerate(ratings):
        fid = "sf" + str(index)
        cat = "rustic" if index % 3 == 0 else "modern"
        lines.append("FRAME " + fid + " pic" + str(index) + " " + cat + " 100 200 " + str(rating))
    lines.append("TAG sf0 gold")
    lines.append("TAG sf3 gold")
    lines.append("TAG sf5 gold")
    lines.extend([
        "SEARCH * 7000 -",
        "SEARCH modern 4000 -",
        "SEARCH rustic 0 gold",
        "SEARCH * 10000 -",
        "SEARCH * 10001 -",
        "CATLIST rustic",
        "QUIT",
    ])
    return lines


def build_rank_ties():
    lines = ["CATEGORY modern steel"]
    for index in range(10):
        fid = "rk" + str(index)
        rating = 6000 if index % 2 == 0 else 9000
        lines.append("FRAME " + fid + " n" + str(index) + " modern 100 200 " + str(rating))
    lines.extend(["RANK 1", "RANK 5", "RANK 10", "RANK 11", "RANK 0", "RANK 101", "RANK abc", "QUIT"])
    return lines


def build_apply():
    return [
        "CATEGORY rustic wood",
        "FRAME f1 alpha rustic 100 200 5000",
        "FRAME f2 beta rustic 300 400 6000",
        "APPLY ph1 f1",
        "APPLY ph1 f2",
        "APPLY ph2 f1",
        "PHOTO ph1",
        "PHOTO ph2",
        "PHOTO ph3",
        "STATS",
        "UNDO",
        "UNDO",
        "PHOTO ph1",
        "UNDO",
        "PHOTO ph1",
        "APPLY ph3 f1",
        "STATS",
        "QUIT",
    ]


def build_undo_chain():
    return [
        "CATEGORY rustic wood",
        "CATEGORY modern steel",
        "FRAME u1 alpha rustic 100 200 3000",
        "TAG u1 warm",
        "TAG u1 soft",
        "UPDATE u1 9000",
        "FRAME u2 beta modern 100 200 4000",
        "APPLY ph u2",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "HISTORY",
        "QUIT",
    ]


def build_empty():
    return ["", "   ", "\t", ""]


def build_thresholds():
    return [
        "CATEGORY modern steel",
        "FRAME t0 zero modern 1 1 0",
        "FRAME t1 low modern 1 1 4000",
        "FRAME t2 mid modern 1 1 4001",
        "FRAME t3 high modern 10000 10000 10000",
        "SEARCH * 0 -",
        "SEARCH * 10000 -",
        "SEARCH * 4001 -",
        "SEARCH * 4002 -",
        "UPDATE t0 10000",
        "UPDATE t0 10001",
        "RANK 4",
        "STATS",
        "QUIT",
    ]


def build_zero_extremes():
    return [
        "CATEGORY modern steel",
        "FRAME z0 zed modern 1 1 0",
        "FRAME z1 zed modern 9999 9999 0",
        "UPDATE z0 999999999999",
        "UPDATE z1 10000",
        "FRAME z2 zed modern 0 10 5000",
        "FRAME z3 zed modern 10 0 5000",
        "FRAME z4 zed modern 10000 10 5000",
        "FRAME -bad zed modern 10 10 5000",
        "FRAME z5 zed modern 10 10 -1",
        "STATS",
        "RANK 2",
        "QUIT",
    ]


def build_single_ties():
    return [
        "CATEGORY gallery white",
        "FRAME solo one gallery 100 200 5000",
        "TAG solo only",
        "SEARCH * 5000 only",
        "SEARCH * 5001 only",
        "RANK 1",
        "STATS",
        "APPLY p solo",
        "APPLY p solo",
        "UNDO",
        "STATS",
        "QUIT",
    ]


def build_early_exits():
    return [
        "CATEGORY rustic wood",
        "FRAME f1 alpha rustic 100 200 5000",
        "",
        "BOGUS",
        "FRAME f1 duplicate rustic 100 200 5000",
        "STATS",
        "QUIT",
        "FRAME f2 afterquit rustic 100 200 5000",
        "STATS",
    ]


def build_loops():
    lines = ["CATEGORY modern steel", "CATEGORY rustic wood"]
    for index in range(12):
        lines.append("")
        if index % 4 == 3:
            lines.append("TAG ghost trig")
            continue
        fid = "lp" + str(index)
        cat = "modern" if index % 2 == 0 else "rustic"
        lines.append("FRAME " + fid + " p" + str(index) + " " + cat + " 100 200 " + str(1000 * (index + 1)))
    lines.append("FRAME lp1 duplicate modern 100 200 3000")
    lines.append("TAG lp0 fast")
    lines.append("TAG lp0 slow")
    lines.append("SEARCH modern 5000 -")
    lines.append("STATS")
    lines.append("RANK 3")
    lines.append("QUIT")
    return lines


def build_err_syntax():
    return [
        "FRAME",
        "FRAME only",
        "FRAME a b",
        "CATEGORY",
        "CATEGORY rustic",
        "TAG a",
        "UPDATE a",
        "DELETE",
        "SEARCH",
        "SEARCH * x -",
        "APPLY a",
        "RANK",
        "CATLIST",
        "TAGSCAN",
        "PHOTO",
        "NOPE",
        "CATEGORY rustic wood",
        "FRAME f1 alpha rustic 100 200 5000",
        "SEARCH * 0 -",
        "QUIT",
    ]


def build_err_domain():
    return [
        "CATEGORY modern steel",
        "FRAME f1 alpha modern 100 200 5000",
        "FRAME f1 again modern 100 200 6000",
        "FRAME f2 ghost missing 100 200 6000",
        "CATEGORY modern steel",
        "TAG nope warm",
        "UPDATE nope 5000",
        "UPDATE f1 10001",
        "DELETE nope",
        "APPLY ph nope",
        "PHOTO ph",
        "UNDO",
        "UNDO",
        "STATS",
        "CATEGORY rustic wood",
        "FRAME f2 beta rustic 100 200 6000",
        "TAG f2 warm",
        "SEARCH rustic 6000 warm",
        "STATS",
        "QUIT",
    ]


def build_stress_scale():
    rng = random.Random(2026)
    lines = ["CATEGORY rustic wood", "CATEGORY modern steel", "CATEGORY gallery white"]
    for index in range(60):
        fid = "s" + str(index)
        cat = ["rustic", "modern", "gallery"][index % 3]
        lines.append("FRAME " + fid + " frm" + str(index) + " " + cat + " " + str(100 + index) + " " + str(200 + index) + " " + str(rng.randint(0, 10000)))
    for index in range(60):
        fid = "s" + str(index)
        lines.append("TAG " + fid + " t" + str(index % 7))
        if index % 3 == 0:
            lines.append("TAG " + fid + " featured")
    for step in range(420):
        pick = rng.randint(0, 5)
        fid = "s" + str(rng.randint(0, 59))
        if pick == 0:
            lines.append("UPDATE " + fid + " " + str(rng.randint(0, 10000)))
        elif pick == 1:
            lines.append("SEARCH " + ["rustic", "modern", "gallery", "*"][rng.randint(0, 3)] + " " + str(rng.randint(0, 9000)) + " " + ["-", "featured", "t0", "t3"][rng.randint(0, 3)])
        elif pick == 2:
            lines.append("RANK " + str(rng.randint(1, 20)))
        elif pick == 3:
            lines.append("STATS")
        elif pick == 4:
            lines.append("TAG " + fid + " t" + str(rng.randint(0, 9)))
        else:
            lines.append("HISTORY")
    lines.extend(["STATS", "HISTORY", "QUIT"])
    return lines


def build_churn():
    rng = random.Random(2026)
    lines = ["CATEGORY rustic wood", "CATEGORY modern steel", "CATEGORY gallery white"]
    alive = []
    for step in range(360):
        pick = rng.randint(0, 9)
        if pick == 0:
            fid = "c" + str(step)
            cat = ["rustic", "modern", "gallery"][rng.randint(0, 2)]
            lines.append("FRAME " + fid + " n" + str(step) + " " + cat + " " + str(100 + step % 50) + " 200 " + str(rng.randint(0, 10000)))
            alive.append(fid)
        elif pick == 1 and len(alive) > 0:
            fid = alive[rng.randint(0, len(alive) - 1)]
            lines.append("UPDATE " + fid + " " + str(rng.randint(0, 10000)))
        elif pick == 2 and len(alive) > 1:
            fid = alive.pop(rng.randint(0, len(alive) - 1))
            lines.append("DELETE " + fid)
        elif pick == 3:
            lines.append("UNDO")
        elif pick == 4 and len(alive) > 0:
            fid = alive[rng.randint(0, len(alive) - 1)]
            lines.append("TAG " + fid + " tag" + str(rng.randint(0, 5)))
        elif pick == 5:
            lines.append("RANK " + str(rng.randint(1, 12)))
        elif pick == 6:
            lines.append("SEARCH " + ["rustic", "modern", "gallery", "*"][rng.randint(0, 3)] + " " + str(rng.randint(0, 8000)) + " -")
        elif pick == 7:
            lines.append("STATS")
        elif pick == 8 and len(alive) > 0:
            fid = alive[rng.randint(0, len(alive) - 1)]
            lines.append("APPLY ph" + str(rng.randint(0, 9)) + " " + fid)
        else:
            lines.append("HISTORY")
    lines.extend(["STATS", "SEARCH * 0 -", "HISTORY", "UNDO", "STATS", "QUIT"])
    return lines


def build_mixed_state():
    return [
        "CATEGORY rustic wood",
        "CATEGORY modern steel",
        "FRAME m1 one rustic 400 600 4500",
        "FRAME m2 two modern 800 1000 4500",
        "FRAME m3 three rustic 200 300 9000",
        "TAG m1 sale",
        "TAG m3 sale",
        "TAG m2 new",
        "APPLY photo9 m3",
        "SEARCH rustic 4500 sale",
        "SEARCH * 0 sale",
        "RANK 3",
        "PHOTO photo9",
        "DELETE m1",
        "STATS",
        "UNDO",
        "STATS",
        "SEARCH * 0 -",
        "QUIT",
    ]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = [
        ("01_smoke_basic", "smoke", "Category and frame registration with listing and ranking.", build_basic()),
        ("02_smoke_workflow", "smoke", "End-to-end registration, tagging, applying and undo.", build_workflow()),
        ("03_func_categories", "functional", "Category creation with duplicates and history log.", build_categories()),
        ("04_func_frames", "functional", "Eight frames across two categories, stats and ranking.", build_frames()),
        ("05_func_tags", "functional", "Tag attachment, dedup, tag scans and filtered search.", build_tags()),
        ("06_func_update_delete", "functional", "Rating updates, deletion and undo restoration.", build_update_delete()),
        ("07_func_search_filters", "functional", "Search predicate combinations across rating floors and tags.", build_search()),
        ("08_func_rank_ties", "functional", "Ranking with ties, truncation and out-of-range k.", build_rank_ties()),
        ("09_func_apply_photo", "functional", "Frame application to photos with re-apply and undo.", build_apply()),
        ("10_func_undo_chain", "functional", "Deep undo chain across mixed mutation kinds.", build_undo_chain()),
        ("11_edge_empty", "boundary", "Whitespace-only stdin produces no output.", build_empty()),
        ("12_edge_thresholds", "boundary", "Exact rating boundaries 0, 4000, 4001 and 10000.", build_thresholds()),
        ("13_edge_zero_neg_extremes", "boundary", "Zero dimensions, extreme ratings and negative tokens.", build_zero_extremes()),
        ("14_edge_single_and_ties", "boundary", "Single frame with tie-sensitive searches.", build_single_ties()),
        ("15_cf_early_exits", "control_flow", "QUIT short-circuits trailing input; duplicate guard.", build_early_exits()),
        ("16_cf_loop_continue_break", "control_flow", "Blank lines, skipped frames and duplicate suppression.", build_loops()),
        ("17_err_syntax_args", "error_handling", "Bad arity, bad types and unknown commands with recovery.", build_err_syntax()),
        ("18_err_domain_recovery", "error_handling", "Duplicate ids, missing entities, range faults then recovery.", build_err_domain()),
        ("19_stress_scale", "stress", "Sixty frames, tags and 420 interleaved operations.", build_stress_scale()),
        ("20_stress_adversarial_churn", "stress", "Churn of create/update/delete/undo/query/apply.", build_churn()),
        ("21_func_history_limit", "functional", "History rendering order and undo of applications.", build_mixed_state()),
        ("22_func_cross_state", "functional", "Cross-command state coupling of stats, search and rank.", build_mixed_state()),
    ]
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, description, lines in cases:
        manifest["cases"].append(write_case(case_id, tag, description, lines))
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(manifest["cases"]), "cases")


if __name__ == "__main__":
    main()
