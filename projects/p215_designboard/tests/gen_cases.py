"""Deterministic generator for the DesignBoard semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")

KINDS = ("SHAPE", "IMAGE", "ICON", "NOTE")


def blank():
    return ""


def smoke_basic():
    lines = [
        "CANVAS 200 150",
        "ADD hero SHAPE 10 10 40 30",
        "ADD logo IMAGE 60 20 30 30",
        "STYLE hero 4",
        "LINK logo hero",
        "QUERY ID hero",
        "STATS",
        "EXPORT",
        "QUIT",
    ]
    return lines


def smoke_workflow():
    lines = [
        "CANVAS 120 90",
        "ADD bg SHAPE 0 0 120 90",
        "ADD card ICON 20 20 40 40",
        "ADD cap NOTE 70 30 24 24",
        "",
        "MOVE card 10 5",
        "STYLE cap 7",
        "LINK bg card",
        "LINK card cap",
        "QUERY ID card",
        "QUERY BOX 0 0 120 90",
        "RANK 3",
        "STATS",
        "EXPORT",
        "UNDO",
        "UNDO",
        "QUERY ID cap",
    ]
    return lines


def func_canvas_bounds():
    lines = [
        "ADD pre SHAPE 0 0 1 1",
        "CANVAS 100 60",
        "ADD full SHAPE 0 0 100 60",
        "ADD w1 SHAPE 99 59 1 1",
        "ADD bad1 SHAPE 0 0 101 1",
        "ADD bad2 SHAPE 1 0 100 1",
        "ADD bad3 SHAPE 0 60 1 1",
        "ADD bad4 SHAPE -1 0 5 5",
        "ADD zero SHAPE 0 0 0 5",
        "ADD tall SHAPE 0 0 5 61",
        "QUERY BOX 0 0 100 60",
        "STATS",
    ]
    return lines


def func_move_edges():
    lines = [
        "CANVAS 80 50",
        "ADD m SHAPE 0 0 10 10",
        "MOVE m 70 40",
        "MOVE m 0 0",
        "MOVE m -5 0",
        "MOVE m 0 -3",
        "MOVE m +2 +2",
        "MOVE m 10 10",
        "MOVE m -69 -39",
        "QUERY ID m",
        "MOVE ghost 1 1",
        "MOVE m x 4",
        "MOVE m",
    ]
    return lines


def func_style_kinds():
    lines = ["CANVAS 300 300"]
    for index in range(10):
        lines.append("ADD s%d SHAPE %d %d 12 12" % (index, index * 7, index * 5))
        lines.append("STYLE s%d %d" % (index, index))
    lines.append("ADD i1 IMAGE 10 10 20 20")
    lines.append("ADD i2 ICON 40 10 20 20")
    lines.append("ADD i3 NOTE 70 10 20 20")
    lines.append("STYLE s0 10")
    lines.append("STYLE s1 -1")
    lines.append("STYLE s2 abc")
    lines.append("ADD i4 STICKER 0 0 5 5")
    lines.append("QUERY KIND shape")
    lines.append("QUERY KIND image")
    lines.append("RANK 4")
    return lines


def func_links_degrees():
    lines = [
        "CANVAS 200 200",
        "ADD n1 SHAPE 0 0 20 20",
        "ADD n2 SHAPE 30 0 20 20",
        "ADD n3 SHAPE 60 0 20 20",
        "ADD n4 SHAPE 90 0 20 20",
        "LINK n1 n2",
        "LINK n2 n3",
        "LINK n3 n1",
        "LINK n1 n4",
        "LINK n1 n4",
        "LINK n2 n2",
        "LINK n9 n1",
        "QUERY ID n1",
        "QUERY ID n2",
        "QUERY ID n3",
        "DEL n2",
        "QUERY ID n1",
        "STATS",
        "LINK n1 n2",
        "ADD n2 IMAGE 5 5 10 10",
        "LINK n1 n2",
        "EXPORT",
    ]
    return lines


def func_query_box_order():
    lines = ["CANVAS 400 400"]
    coords = [(10, 10), (10, 30), (30, 10), (30, 30), (50, 10),
              (10, 50), (70, 70), (90, 20)]
    for index in range(len(coords)):
        lines.append("ADD q%d SHAPE %d %d 8 8" % (index, coords[index][0], coords[index][1]))
    lines.append("QUERY BOX 0 0 100 100")
    lines.append("QUERY BOX 20 20 40 40")
    lines.append("QUERY BOX 200 200 10 10")
    lines.append("QUERY BOX 0 0 50 50")
    lines.append("QUERY NEAR 10 10")
    lines.append("QUERY NEAR 200 200")
    lines.append("QUERY LAYER 3")
    lines.append("QUERY LAYER 99")
    return lines


def func_rank_tiebreak():
    lines = [
        "CANVAS 300 300",
        "ADD t1 SHAPE 0 0 10 10",
        "ADD t2 SHAPE 20 0 10 10",
        "ADD t3 SHAPE 40 0 10 10",
        "ADD u1 SHAPE 60 0 20 20",
        "ADD u2 SHAPE 80 0 20 20",
        "STYLE t3 6",
        "STYLE t2 6",
        "STYLE t1 3",
        "STYLE u2 1",
        "STYLE u1 1",
        "RANK 0",
        "RANK 1",
        "RANK 3",
        "RANK 5",
        "RANK 99",
        "RANK -2",
        "RANK abc",
    ]
    return lines


def func_undo_rollback():
    lines = [
        "CANVAS 150 150",
        "ADD a SHAPE 10 10 20 20",
        "MOVE a 20 20",
        "UNDO",
        "QUERY ID a",
        "STYLE a 9",
        "UNDO",
        "QUERY ID a",
        "ADD b IMAGE 50 50 20 20",
        "LINK a b",
        "UNDO",
        "STATS",
        "DEL a",
        "UNDO",
        "QUERY ID a",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
    ]
    return lines


def func_export_layers():
    lines = [
        "CANVAS 250 250",
        "ADD z9 SHAPE 0 0 10 10",
        "ADD a1 IMAGE 10 10 10 10",
        "ADD m5 ICON 20 20 10 10",
        "STYLE z9 8",
        "STYLE a1 2",
        "ADD b2 NOTE 30 30 10 10",
        "EXPORT",
        "DEL m5",
        "EXPORT",
        "UNDO",
        "EXPORT",
        "RANK 4",
        "STATS",
    ]
    return lines


def edge_empty():
    return blank()


def edge_thresholds():
    lines = [
        "CANVAS 10 10",
        "ADD edge SHAPE 0 0 10 10",
        "ADD corner SHAPE 9 9 1 1",
        "QUERY BOX 0 0 10 10",
        "QUERY BOX 0 0 9 9",
        "QUERY BOX 0 0 11 11",
        "QUERY LAYER 0",
        "QUERY LAYER 1",
        "STYLE edge 0",
        "STYLE edge 9",
        "STYLE edge 10",
        "RANK 0",
        "RANK 100",
        "QUERY NEAR 10 10",
        "QUERY NEAR 9 9",
    ]
    return lines


def edge_zero_neg_extremes():
    lines = [
        "CANVAS 5000 5000",
        "ADD big SHAPE 0 0 5000 5000",
        "ADD small SHAPE 4999 4999 1 1",
        "MOVE small -4999 -4999",
        "QUERY ID small",
        "MOVE small -100000 0",
        "MOVE big 0 -1",
        "ADD dup SHAPE 0 0 1 1",
        "ADD dup SHAPE 0 0 1 1",
        "STYLE big 000",
        "MOVE small 0001 -0001",
        "QUERY ID small",
        "RANK 2",
        "STATS",
    ]
    return lines


def edge_single_and_ties():
    lines = [
        "CANVAS 100 100",
        "ADD solo SHAPE 5 5 10 10",
        "QUERY ID solo",
        "QUERY BOX 0 0 100 100",
        "QUERY NEAR 0 0",
        "RANK 1",
        "STATS",
        "ADD b1 IMAGE 5 5 10 10",
        "ADD b2 ICON 5 5 10 10",
        "ADD b3 NOTE 5 5 10 10",
        "RANK 4",
        "QUERY KIND NOTE",
        "QUERY BOX 0 0 20 20",
        "EXPORT",
    ]
    return lines


def cf_early_exits():
    lines = [
        "CANVAS 60 60",
        "ADD a SHAPE 0 0 10 10",
        "MOVE b 1 1",
        "STYLE b 3",
        "DEL b",
        "LINK a b",
        "QUERY ID b",
        "QUERY BOX 0 0 60 60",
        "QUIT",
        "ADD after SHAPE 0 0 5 5",
        "STATS",
    ]
    return lines


def cf_loop_continue_break():
    lines = ["CANVAS 200 200"]
    for index in range(12):
        if index % 3 == 0:
            lines.append("ADD f%d SHAPE %d %d 4 4" % (index, index * 3, 150))
        else:
            lines.append("ADD f%d SHAPE %d %d 4 4" % (index, index * 3, index * 2))
    lines.append("QUERY BOX 0 0 40 40")
    lines.append("QUERY BOX 0 150 40 40")
    lines.append("QUERY NEAR 0 0")
    lines.append("QUERY NEAR 199 199")
    lines.append("QUERY KIND SHAPE")
    lines.append("RANK 12")
    lines.append("STATS")
    return lines


def err_syntax_args():
    lines = [
        "CANVAS",
        "CANVAS 10",
        "CANVAS 10 10 10",
        "CANVAS abc 10",
        "CANVAS 0 10",
        "CANVAS -5 10",
        "CANVAS 10 10",
        "ADD",
        "ADD q1",
        "ADD q1 SHAPE 1 1 2",
        "ADD q1 SHAPE 1 1 2 2 2",
        "ADD Q1 SHAPE 1 1 2 2",
        "ADD q1 SHAPE 1.5 1 2 2",
        "ADD q1 SHAPE 1 1 -2 2",
        "ADD q1 SHAPE 1 1 2 2",
        "ADD q1 SHAPE 1 1 2 2",
        "QUERY",
        "QUERY BOGUS 1",
        "QUERY ID",
        "QUERY ID q1 extra",
        "QUERY BOX 1 2 3",
        "QUERY LAYER",
        "QUERY NEAR 1",
        "RANK",
        "STATS extra",
        "UNDO extra",
        "EXPORT extra",
    ]
    return lines


def err_domain_recovery():
    lines = [
        "ADD first SHAPE 0 0 5 5",
        "STATS",
        "EXPORT",
        "RANK 3",
        "QUERY ID first",
        "UNDO",
        "CANVAS 40 40",
        "ADD a SHAPE 0 0 10 10",
        "ADD b SHAPE 0 0 10 10",
        "ADD a SHAPE 11 11 5 5",
        "DEL a",
        "DEL a",
        "LINK a b",
        "UNDO",
        "QUERY ID a",
        "MOVE a 100 100",
        "MOVE a 100 100",
        "MOVE a 0 0",
        "STYLE b 42",
        "STYLE b 2",
        "STATS",
        "EXPORT",
    ]
    return lines


def stress_scale():
    rnd = random.Random(2026)
    lines = ["CANVAS 400 300"]
    ids = []
    for index in range(120):
        ident = "e%03d" % index
        kind = KINDS[index % 4]
        x = rnd.randrange(0, 360)
        y = rnd.randrange(0, 260)
        w = rnd.randrange(1, 40)
        h = rnd.randrange(1, 40)
        lines.append("ADD %s %s %d %d %d %d" % (ident, kind, x, y, w, h))
        ids.append(ident)
        if index % 5 == 0:
            lines.append("STYLE %s %d" % (ident, rnd.randrange(0, 10)))
    for step in range(140):
        pick = ids[rnd.randrange(0, len(ids))]
        lines.append("LINK %s %s" % (pick, ids[rnd.randrange(0, len(ids))]))
        if step % 4 == 0:
            lines.append("MOVE %s %d %d" % (pick, rnd.randrange(-20, 21),
                                            rnd.randrange(-20, 21)))
    for step in range(120):
        lines.append("QUERY NEAR %d %d" % (rnd.randrange(0, 400), rnd.randrange(0, 300)))
        if step % 6 == 0:
            lines.append("QUERY BOX %d %d %d %d" % (rnd.randrange(0, 200), rnd.randrange(0, 150),
                                                     rnd.randrange(20, 200), rnd.randrange(20, 150)))
        if step % 10 == 0:
            lines.append("RANK %d" % rnd.randrange(0, 20))
        if step % 15 == 0:
            lines.append("STATS")
    for index in range(0, 100, 3):
        lines.append("UNDO")
    lines.append("EXPORT")
    lines.append("STATS")
    return lines


def stress_adversarial_churn():
    rnd = random.Random(777)
    lines = ["CANVAS 300 200"]
    live = []
    counter = 0
    for step in range(300):
        action = step % 6
        if action == 0 or len(live) == 0:
            ident = "c%03d" % counter
            counter += 1
            lines.append("ADD %s %s %d %d %d %d" % (
                ident, KINDS[counter % 4], rnd.randrange(0, 280),
                rnd.randrange(0, 180), rnd.randrange(1, 15), rnd.randrange(1, 15)))
            live.append(ident)
        elif action == 1:
            pick = live[rnd.randrange(0, len(live))]
            lines.append("MOVE %s %d %d" % (pick, rnd.randrange(-6, 7), rnd.randrange(-6, 7)))
        elif action == 2:
            pick = live[rnd.randrange(0, len(live))]
            lines.append("STYLE %s %d" % (pick, rnd.randrange(0, 10)))
        elif action == 3:
            src = live[rnd.randrange(0, len(live))]
            dst = live[rnd.randrange(0, len(live))]
            lines.append("LINK %s %s" % (src, dst))
        elif action == 4:
            lines.append("UNDO")
        else:
            pick = live[rnd.randrange(0, len(live))]
            lines.append("DEL %s" % pick)
            if pick in live:
                live.remove(pick)
        if step % 11 == 0 and len(live) > 0:
            lines.append("QUERY ID %s" % live[0])
        if step % 17 == 0:
            lines.append("QUERY BOX 0 0 300 200")
        if step % 23 == 0:
            lines.append("STATS")
    lines.append("EXPORT")
    return lines


def main():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    entries = []
    specs = [
        ("01_smoke_basic", "smoke", smoke_basic, "basic canvas lifecycle and export"),
        ("02_smoke_workflow", "smoke", smoke_workflow, "full add/move/style/link/query workflow"),
        ("03_func_canvas_bounds", "functional", func_canvas_bounds, "canvas reset and boundary rejection"),
        ("04_func_move_edges", "functional", func_move_edges, "translation clamps and signed deltas"),
        ("05_func_style_kinds", "functional", func_style_kinds, "style range sweep across all kinds"),
        ("06_func_links_degrees", "functional", func_links_degrees, "connector degrees and delete cleanup"),
        ("07_func_query_box_order", "functional", func_query_box_order, "box/near/layer ordering rules"),
        ("08_func_rank_tiebreak", "functional", func_rank_tiebreak, "rank order with area/style/id ties"),
        ("09_func_undo_rollback", "functional", func_undo_rollback, "undo across every mutation verb"),
        ("10_func_export_layers", "functional", func_export_layers, "layer export ordering and undo"),
        ("11_edge_empty", "boundary", edge_empty, "empty stdin produces no output"),
        ("12_edge_thresholds", "boundary", edge_thresholds, "exact boundary comparisons and caps"),
        ("13_edge_zero_neg_extremes", "boundary", edge_zero_neg_extremes, "zero, negative and extreme values"),
        ("14_edge_single_and_ties", "boundary", edge_single_and_ties, "single element plus four-way ties"),
        ("15_cf_early_exits", "control_flow", cf_early_exits, "QUIT early exit and guard clauses"),
        ("16_cf_loop_continue_break", "control_flow", cf_loop_continue_break, "filtered scans and capped loops"),
        ("17_err_syntax_args", "error_handling", err_syntax_args, "syntax, arity and type errors"),
        ("18_err_domain_recovery", "error_handling", err_domain_recovery, "domain errors followed by recovery"),
        ("19_stress_scale", "stress", stress_scale, "600+ command scale workload"),
        ("20_stress_adversarial_churn", "stress", stress_adversarial_churn, "interleaved churn with undo"),
        ("21_func_stats_integer", "functional", func_stats_integer, "integer floor mean and empty stats"),
        ("22_edge_deep_undo_depth", "boundary", edge_deep_undo_depth, "undo stack depth cap behaviour"),
    ]
    for case_id, tag, builder, description in specs:
        lines = builder()
        body = "\n".join(lines)
        if len(body) > 0:
            body = body + "\n"
        path = os.path.join(CASES, case_id + ".in")
        with open(path, "w") as handle:
            handle.write(body)
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p215_designboard",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


def func_stats_integer():
    lines = [
        "CANVAS 100 100",
        "STATS",
        "EXPORT",
        "ADD a SHAPE 0 0 3 3",
        "ADD b SHAPE 3 0 5 5",
        "ADD c IMAGE 8 0 7 7",
        "STATS",
        "DEL b",
        "STATS",
        "DEL a",
        "DEL c",
        "STATS",
        "RANK 2",
    ]
    return lines


def edge_deep_undo_depth():
    lines = ["CANVAS 100 100", "ADD base SHAPE 0 0 4 4"]
    for index in range(70):
        lines.append("MOVE base 1 0")
        lines.append("STYLE base %d" % (index % 10))
    for index in range(66):
        lines.append("UNDO")
    lines.append("QUERY ID base")
    lines.append("UNDO")
    lines.append("UNDO")
    return lines


if __name__ == "__main__":
    main()
