"""Deterministic generator for the Layout Designer semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
SEED = 2026
CASES = []


def box(name, x, y, w, h, layer=0):
    return "DEFINE %s %d %d %d %d %d" % (name, x, y, w, h, layer)


def add_case(cid, tag, lines, description, timeout=2000):
    if not lines or lines[-1] != "QUIT":
        lines.append("QUIT")
    CASES.append({
        "id": cid,
        "tag": tag,
        "body": lines,
        "description": description,
        "timeout": timeout,
    })


def smoke_basic():
    lines = [
        "GRID 8",
        box("hero", 0, 0, 100, 50, 0),
        box("logo", 10, 10, 60, 40, 1),
        box("note", 200, 100, 40, 20, 2),
        "STATS",
        "TOP 2",
        "EXPORT",
    ]
    add_case("01_smoke_basic", "smoke", lines, "grid setup, three shapes, stats, top-2 and export")


def smoke_workflow():
    lines = [
        "GRID 4",
        box("a", 0, 0, 50, 50, 0),
        box("b", 60, 0, 50, 50, 0),
        box("c", 0, 60, 120, 40, 1),
        "MOVE b 70 5",
        "RESIZE a 60 60",
        "ALIGN Y c a b",
        "SELECT 0 0 200 200",
        "UNDO",
        "UNDO",
        "EXPORT",
    ]
    add_case("02_smoke_workflow", "smoke", lines, "two-step undo after align and resize")


def func_grid_define():
    lines = ["GRID 0", "STATS"]
    for layer in range(10):
        lines.append(box("g%d" % layer, layer * 12, layer, 10 + layer, 20, layer))
    lines += ["GRID 16", "GRID 4096", "STATS", "TOP 3", "EXPORT"]
    add_case("03_func_grid_define", "functional", lines, "all ten layers plus grid reconfiguration")


def func_move_resize():
    lines = [
        box("p", 10, 10, 30, 30, 0),
        box("q", 100, 100, 40, 20, 1),
        "MOVE p 55 65",
        "RESIZE p 80 10",
        "MOVE q 0 0",
        "RESIZE q 100 100",
        "STATS",
        "SELECT 0 0 200 200",
        "UNDO",
        "STATS",
        "EXPORT",
    ]
    add_case("04_func_move_resize", "functional", lines, "move and resize with undo rollback of resize")


def func_align_x():
    lines = [
        box("anchor", 40, 300, 20, 20, 0),
        box("m1", 10, 10, 20, 20, 1),
        box("m2", 90, 50, 20, 20, 2),
        box("m3", 0, 0, 20, 20, 3),
        "ALIGN X anchor m1 m2 m3",
        "EXPORT",
        "ALIGN Y anchor m1 anchor",
        "STATS",
    ]
    add_case("05_func_align_x", "functional", lines, "x alignment then y alignment including the anchor id")


def func_align_y_atomic():
    lines = [
        box("base", 0, 77, 10, 10, 0),
        box("left", 5, 0, 10, 10, 1),
        box("right", 50, 9, 10, 10, 1),
        "ALIGN Y base left ghost",
        "EXPORT",
        "ALIGN Y base left right",
        "EXPORT",
        "UNDO",
        "EXPORT",
    ]
    add_case("06_func_align_y_atomic", "functional", lines, "failed align leaves state untouched, valid align then undo")


def func_select_region():
    lines = [
        box("inner", 10, 10, 20, 20, 0),
        box("half", 15, 15, 40, 40, 1),
        box("exact", 0, 0, 64, 64, 2),
        box("outside", 200, 200, 10, 10, 3),
        "SELECT 0 0 64 64",
        "SELECT 10 10 20 20",
        "SELECT 0 0 100 100",
        "SELECT 300 300 5 5",
        "UNDO",
        "SELECT 0 0 1000 1000",
    ]
    add_case("07_func_select_region", "functional", lines, "containment scan distinguishes nested and partial boxes")


def func_top_ranking():
    lines = [
        box("zeta", 0, 0, 10, 10, 0),
        box("alpha", 0, 0, 10, 10, 0),
        box("mid", 0, 0, 10, 10, 1),
        box("big", 0, 0, 30, 30, 4),
        box("wide", 0, 0, 90, 1, 2),
        "TOP 1",
        "TOP 3",
        "TOP 5",
        "TOP 4096",
        "TOP 6",
    ]
    add_case("08_func_top_ranking", "functional", lines, "area ordering with layer and identifier tie-breaks")


def func_stats_overlap():
    lines = [
        box("s1", 0, 0, 10, 10, 0),
        box("s2", 5, 5, 10, 10, 1),
        box("s3", 8, 2, 10, 10, 1),
        box("s4", 100, 100, 1, 1, 9),
        "STATS",
        "RESIZE s4 300 300",
        "STATS",
        "MOVE s1 100 0",
        "STATS",
        "UNDO",
        "STATS",
    ]
    add_case("09_func_stats_overlap", "functional", lines, "overlap counting and extreme tracking across updates")


def func_undo_chain():
    lines = [
        box("u1", 0, 0, 10, 10, 0),
        box("u2", 1, 1, 20, 20, 1),
        "GRID 32",
        "MOVE u1 4 4",
        "RESIZE u2 5 5",
        "ALIGN X u2 u1",
        "EXPORT",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "EXPORT",
        "STATS",
    ]
    add_case("10_func_undo_chain", "functional", lines, "six mutations unwound one by one until the stack empties")


def edge_empty():
    lines = ["", "   ", "\t", "  \t  "]
    add_case("11_edge_empty", "boundary", lines, "whitespace-only stream exits 0 with no output")


def edge_thresholds():
    lines = [
        "GRID 4096",
        "GRID 4097",
        "GRID 0",
        box("edge", 100000, 100000, 100000, 100000, 9),
        box("over", 100001, 0, 1, 1, 0),
        box("zero", 0, 0, 0, 10, 0),
        "TOP 4096",
        "TOP 4097",
        "SELECT 100000 100000 100000 100000",
        "SELECT 99999 99999 1 1",
        "STATS",
    ]
    add_case("12_edge_thresholds", "boundary", lines, "exact inclusive limits on grid, coordinates, size, layer and k")


def edge_zero_neg():
    lines = [
        "GRID -1",
        "GRID 0007",
        box("negcoord", -1, 0, 10, 10, 0),
        box("negzero", -0, -0, 10, 10, 0),
        box("negwidth", 0, 0, -5, 10, 1),
        "MOVE negzero -0 0005",
        "RESIZE negzero 00010 10",
        box("huge", 0, 0, 1234567890, 10, 1),
        "TOP 0",
        "STATS",
        "EXPORT",
    ]
    add_case("13_edge_zero_neg_extremes", "boundary", lines, "negative, signed-zero, leading-zero and oversized tokens")


def edge_single_ties():
    lines = [
        box("only", 3, 4, 7, 9, 5),
        "STATS",
        "TOP 1",
        "TOP 9",
        "SELECT 3 4 7 9",
        box("t1", 0, 0, 10, 10, 3),
        box("t2", 0, 0, 5, 20, 3),
        box("t3", 0, 0, 20, 5, 1),
        "TOP 3",
        "STATS",
        "UNDO",
        "TOP 3",
    ]
    add_case("14_edge_single_and_ties", "boundary", lines, "single record, then three equal-area ties resolved by layer and id")


def cf_early_exits():
    lines = [
        "BOGUS 1 2 3",
        box("keep", 0, 0, 10, 10, 0),
        "MOVE keep 3",
        "MOVE keep 3 3",
        "QUIT",
        box("never", 0, 0, 1, 1, 0),
        "STATS",
    ]
    add_case("15_cf_early_exits", "control_flow", lines, "unknown command and QUIT short-circuit the remaining stream")


def cf_loop_continue_break():
    lines = ["GRID 2"]
    for step in range(24):
        lines.append(box("l%02d" % step, step * 3, step * 2, 6, 6, step % 4))
    for step in range(24):
        if step % 5 == 0:
            lines.append("SELECT %d %d %d %d" % (step, step, 20, 20))
        elif step % 3 == 0:
            lines.append("TOP %d" % (step + 1))
        elif step % 2 == 0:
            lines.append("UNDO")
        else:
            lines.append("ALIGN X l00 l%02d" % step)
    lines += ["STATS", "EXPORT"]
    add_case("16_cf_loop_continue_break", "control_flow", lines, "alternating branch ladder over generated shape ids")


def err_syntax_args():
    lines = [
        "GRID",
        "GRID 8 9",
        box("ok1", 0, 0, 10, 10, 0),
        "DEFINE a 0 0 10 10",
        box("toolongidentifier", 0, 0, 1, 1, 0),
        box("spacey", 0, 0, 1, 1, 0).replace("spacey", "sp ace"),
        "DEFINE 0 0 0 0 0 0",
        "MOVE ok1 one two",
        "MOVE ok1 1",
        "RESIZE ok1 x 2",
        "TOP",
        "TOP nope",
        "SELECT 0 0 1",
        "ALIGN Z ok1 ok1",
        "ALIGN X ok1",
        "UNDO 1",
        "STATS",
    ]
    add_case("17_err_syntax_args", "error_handling", lines, "token count, identifier and integer type failures then recovery")


def err_domain_recovery():
    lines = [
        box("r1", 0, 0, 10, 10, 0),
        box("r1", 5, 5, 5, 5, 1),
        "MOVE ghost 1 1",
        "RESIZE ghost 4 4",
        "ALIGN X ghost r1",
        "ALIGN X r1",
        "MOVE r1 20 20",
        "UNDO",
        "SELECT 0 0 30 30",
        "RESIZE r1 100001 1",
        "RESIZE r1 50 50",
        "STATS",
        "UNDO",
        "UNDO",
        "STATS",
    ]
    add_case("18_err_domain_recovery", "error_handling", lines, "duplicate and missing-id errors followed by valid recovery")


def stress_scale(rng):
    lines = ["GRID 8"]
    for i in range(180):
        lines.append(box("s%03d" % i, rng.randrange(0, 900), rng.randrange(0, 700),
                         rng.randrange(1, 120), rng.randrange(1, 90), i % 10))
    for i in range(180):
        lines.append("MOVE s%03d %d %d" % (i, rng.randrange(0, 900), rng.randrange(0, 700)))
    for i in range(90):
        lines.append("RESIZE s%03d %d %d" % (i, rng.randrange(1, 140), rng.randrange(1, 100)))
    for i in range(60):
        lines.append("SELECT %d %d %d %d" % (rng.randrange(0, 300), rng.randrange(0, 300),
                                             rng.randrange(50, 500), rng.randrange(50, 400)))
    for i in range(30):
        lines.append("TOP %d" % rng.randrange(1, 20))
    for i in range(30):
        lines.append("STATS")
    for i in range(20):
        lines.append("UNDO")
    lines += ["EXPORT"]
    add_case("19_stress_scale", "stress", lines, "593 commands over 180 shapes with interleaved scans and undo")


def stress_churn(rng):
    lines = []
    live = []
    counter = 0
    for step in range(320):
        action = rng.randrange(0, 9)
        if action == 0 or not live:
            counter += 1
            name = "c%04d" % counter
            lines.append(box(name, rng.randrange(0, 500), rng.randrange(0, 500),
                             rng.randrange(1, 80), rng.randrange(1, 80), counter % 10))
            live.append(name)
        elif action == 1:
            lines.append("MOVE %s %d %d" % (rng.choice(live), rng.randrange(0, 600), rng.randrange(0, 600)))
        elif action == 2:
            lines.append("RESIZE %s %d %d" % (rng.choice(live), rng.randrange(1, 90), rng.randrange(1, 90)))
        elif action == 3:
            anchor = rng.choice(live)
            lines.append("ALIGN %s %s %s" % (rng.choice(["X", "Y"]), anchor, rng.choice(live)))
        elif action == 4:
            lines.append("SELECT %d %d %d %d" % (rng.randrange(0, 200), rng.randrange(0, 200),
                                                 rng.randrange(20, 400), rng.randrange(20, 400)))
        elif action == 5:
            lines.append("TOP %d" % rng.randrange(1, 12))
        elif action == 6:
            lines.append("STATS")
        elif action == 7:
            lines.append("UNDO")
        else:
            lines.append("MOVE ghost%02d 1 1" % step)
    lines += ["STATS", "EXPORT"]
    add_case("20_stress_adversarial_churn", "stress", lines, "321 churn steps mixing mutations, scans and stale-id probes")


def func_export_order():
    lines = [
        box("Zulu", 0, 0, 5, 5, 0),
        box("alpha", 1, 1, 6, 6, 1),
        box("Alpha", 2, 2, 7, 7, 2),
        box("b1", 3, 3, 8, 8, 3),
        box("B2", 4, 4, 9, 9, 4),
        box("a_1", 5, 5, 10, 10, 5),
        box("a-1", 6, 6, 11, 11, 6),
        box("a.1", 7, 7, 12, 12, 7),
        "EXPORT",
        "TOP 8",
    ]
    add_case("21_func_export_order", "functional", lines, "byte-lexicographic ordering over mixed-case punctuation ids")


def edge_capacity_limit():
    lines = []
    for i in range(513):
        lines.append(box("s%03d" % i, i % 100, i % 90, 1 + (i % 5), 1 + (i % 7), i % 10))
    lines += ["STATS", "TOP 2", "UNDO", "STATS", "UNDO"]
    add_case("22_edge_capacity_limit", "boundary", lines, "shape capacity ceiling at 512 plus rollback below it")


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    rng = random.Random(SEED)
    smoke_basic()
    smoke_workflow()
    func_grid_define()
    func_move_resize()
    func_align_x()
    func_align_y_atomic()
    func_select_region()
    func_top_ranking()
    func_stats_overlap()
    func_undo_chain()
    edge_empty()
    edge_thresholds()
    edge_zero_neg()
    edge_single_ties()
    cf_early_exits()
    cf_loop_continue_break()
    err_syntax_args()
    err_domain_recovery()
    stress_scale(rng)
    stress_churn(rng)
    func_export_order()
    edge_capacity_limit()
    entries = []
    for case in CASES:
        name = case["id"]
        in_path = os.path.join(CASE_DIR, name + ".in")
        payload = "\n".join(case["body"]) + "\n"
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(payload)
        entries.append({
            "id": name,
            "tag": case["tag"],
            "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out",
            "expected_exit_code": 0,
            "timeout_ms": case["timeout"],
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p165_layout_designer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
