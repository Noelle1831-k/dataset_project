"""Deterministic generator for the 20-case semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK_ID = "p341_photo_layout_designer"


def seed_creates(n, w=1200, h=800, step=37):
    """Grid of non-overlapping-enough tiles with varied fields."""
    lines = ["CANVAS %d %d" % (w, h)]
    for i in range(n):
        x = (i * step) % (w - 60)
        y = (i * (step + 11)) % (h - 60)
        tw = 20 + (i * 7) % 100
        th = 15 + (i * 13) % 90
        z = (i * 5) % 40
        border = i % 5
        tone = (i * 29) % 256
        lines.append("CREATE t%02d %d %d %d %d %d %d %d" % (
            i, x, y, tw, th, z, border, tone))
    return lines


def basic_case():
    lines = ["CANVAS 100 100", ""]
    lines.append("CREATE a 0 0 10 20 1 2 100")
    lines.append("CREATE b 5 5 30 10 2 1 200")
    lines.append("CREATE c 60 60 40 40 0 0 255")
    lines.append("LIST")
    lines.append("QUERY 6 6")
    lines.append("RANK 2")
    lines.append("STATS")
    return lines


def workflow_case():
    lines = ["CANVAS 400 300"]
    lines.append("CREATE hero 0 0 200 150 3 4 180")
    lines.append("CREATE thumb1 210 0 90 60 5 1 40")
    lines.append("CREATE thumb2 210 70 90 60 6 1 220")
    lines.append("RESIZE hero 180 140 6")
    lines.append("MOVE thumb1 300 200")
    lines.append("MOVE thumb2 10 160")
    lines.append("LIST")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("LIST")
    lines.append("QUERY 250 30")
    lines.append("QUERY 399 299")
    lines.append("RANK 10")
    lines.append("STATS")
    return lines


def layer_case():
    lines = ["CANVAS 500 500", "CREATE base 0 0 500 500 0 0 10"]
    for i, z in enumerate([9, 4, 12, 1, 4, 7]):
        lines.append("CREATE l%d %d %d 40 40 %d %d %d" % (
            i, 10 + i * 50, 20 + i * 40, z, i, 10 * i + 5))
    lines.append("LIST")
    lines.append("QUERY 10 20")
    lines.append("QUERY 60 60")
    lines.append("QUERY 490 490")
    lines.append("RANK 3")
    return lines


def tie_case():
    lines = ["CANVAS 200 200"]
    lines.append("CREATE d 0 0 40 40 1 0 50")
    lines.append("CREATE a 40 0 40 40 1 0 50")
    lines.append("CREATE c 80 0 40 40 1 0 50")
    lines.append("CREATE b 120 0 40 40 1 0 50")
    lines.append("CREATE e 0 80 20 20 1 0 200")
    lines.append("LIST")
    lines.append("QUERY 0 0")
    lines.append("QUERY 120 0")
    lines.append("QUERY 199 199")
    lines.append("RANK 9")
    lines.append("STATS")
    return lines


def resize_undo_case():
    lines = ["CANVAS 300 300"]
    lines.append("CREATE s 10 10 50 50 2 3 100")
    lines.append("RESIZE s 80 80 0")
    lines.append("RESIZE s 120 40 9")
    lines.append("MOVE s 200 200")
    lines.append("MOVE s 0 0")
    lines.append("LIST")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("LIST")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("LIST")
    lines.append("STATS")
    return lines


def delete_case():
    lines = ["CANVAS 240 240"]
    for i in range(6):
        lines.append("CREATE k%d %d %d 30 %d 1 %d %d" % (i, i * 35, i * 20, 30, i, 9 - i))
    lines.append("DELETE k2")
    lines.append("DELETE k0")
    lines.append("LIST")
    lines.append("UNDO")
    lines.append("LIST")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("LIST")
    lines.append("RANK 4")
    return lines


def query_case():
    lines = ["CANVAS 300 200"]
    for i in range(8):
        lines.append("CREATE q%d %d %d %d %d %d 1 %d" % (i, i * 30, (i % 4) * 40, 32, 44, i % 3, i * 30))
    for px, py in [(0, 0), (31, 43), (32, 44), (299, 199), (100, 100), (-1, 0)]:
        lines.append("QUERY %d %d" % (px, py))
    lines.append("LIST")
    lines.append("STATS")
    return lines


def stats_case():
    lines = ["CANVAS 1000 1000"]
    areas = [(10, 10), (20, 20), (30, 40), (50, 2), (7, 7), (100, 10)]
    for i, (w, h) in enumerate(areas):
        lines.append("CREATE m%d %d %d %d %d %d %d %d" % (i, i * 20, 0, w, h, i, i % 4, i * 40))
    lines.append("STATS")
    lines.append("DELETE m5")
    lines.append("STATS")
    lines.append("DELETE m0")
    lines.append("DELETE m1")
    lines.append("STATS")
    lines.append("RANK 2")
    return lines


def rank_case():
    lines = ["CANVAS 800 600"]
    for i in range(10):
        lines.append("CREATE r%d %d %d %d %d %d %d %d" % (
            i, i * 40, i * 30, 20 + (i % 3) * 10, 20 + (i % 4) * 5,
            i % 2, i % 6, (i * 37) % 256))
    lines.append("RANK 0")
    lines.append("RANK 1")
    lines.append("RANK 4")
    lines.append("RANK 100")
    lines.append("RANK 1001")
    lines.append("STATS")
    return lines


def empty_case():
    return ["", "   ", "\t", "", "   "]


def threshold_case():
    lines = ["CANVAS 100 100"]
    lines.append("CREATE edge0 0 0 100 100 0 0 0")
    lines.append("CREATE edge1 0 0 100 100 999 64 255")
    lines.append("CREATE edge2 0 0 100 100 0 65 0")
    lines.append("CREATE edge3 0 0 100 100 1000 0 0")
    lines.append("CREATE edge4 0 0 100 101 0 0 0")
    lines.append("CREATE edge5 99 99 1 1 0 0 0")
    lines.append("CREATE edge6 100 0 1 1 0 0 0")
    lines.append("CREATE edge7 0 100 1 1 0 0 0")
    lines.append("CREATE edge8 1 1 5 5 0 0 256")
    lines.append("CREATE edge9 1 1 0 5 0 0 0")
    lines.append("LIST")
    lines.append("QUERY 99 99")
    lines.append("QUERY 100 100")
    lines.append("RANK 3")
    lines.append("STATS")
    return lines


def extremes_case():
    lines = ["CANVAS 1 1", "CREATE p 0 0 1 1 0 0 0"]
    lines.append("RESIZE p -5 -5 -1")
    lines.append("MOVE p -1 -1")
    lines.append("MOVE p 1 1")
    lines.append("CREATE q 0 0 1 1 -1 0 0")
    lines.append("CREATE r 0 0 1 1 0 -1 0")
    lines.append("STATS")
    lines.append("CANVAS 0 0")
    lines.append("CANVAS 20000 20000")
    lines.append("DELETE p")
    lines.append("CANVAS 7 9")
    lines.append("CREATE big 0 0 7 9 0 0 255")
    lines.append("RANK 1")
    lines.append("STATS")
    return lines


def single_tie_case():
    lines = ["CANVAS 50 50", "CREATE solo 0 0 50 50 5 2 128"]
    lines.append("LIST")
    lines.append("QUERY 0 0")
    lines.append("QUERY 49 49")
    lines.append("QUERY 50 0")
    lines.append("RANK 1")
    lines.append("STATS")
    lines.append("RESIZE solo 25 25 0")
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("STATS")
    return lines


def early_exit_case():
    lines = ["CANVAS 500 500"]
    for i in range(5):
        lines.append("CREATE e%d %d %d 60 60 %d 1 %d" % (i, i * 70, 0, i, i * 50))
    lines.append("QUERY 0 0")
    lines.append("DELETE no_such")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("LIST")
    lines.append("QUIT")
    lines.append("CREATE after 0 0 10 10 0 0 0")
    return lines


def loop_control_case():
    lines = ["CANVAS 600 400"]
    for i in range(12):
        if i % 3 == 0:
            lines.append("CREATE loop%d %d %d %d %d %d %d %d" % (
                i, i * 40, i * 20, 30, 30, i % 7, i % 3, i * 20))
            continue
        if i % 3 == 1:
            lines.append("MOVE loop%d %d %d" % (i - 1, i * 30, i * 10))
            continue
        lines.append("RESIZE loop%d %d %d %d" % (i - 2, 20 + i, 20 + i, 1))
    lines.append("LIST")
    lines.append("STATS")
    lines.append("RANK 5")
    lines.append("QUERY 30 30")
    return lines


def syntax_case():
    lines = ["CANVAS 100 100", "CREATE", "CREATE a", "CREATE a 1 2 3 4 5 6",
             "CREATE a 1 2 3 4 5 6 7 8 9", "CREATE a x 2 3 4 5 6 7",
             "CREATE a 1.5 2 3 4 5 6 7", "CREATE a+ 1 2 3 4 5 6 7",
             "MOVE a 1", "MOVE a 1 2 3", "RESIZE a 1 2", "DELETE",
             "DELETE a b", "QUERY 1", "QUERY 1 2 3", "QUERY a b",
             "RANK", "RANK a", "RANK 1 2", "LIST extra", "STATS 1",
             "UNDO now", "NOPE 1", "CANVAS 10", "CANVAS 10 10 10",
             "CANVAS a b", "", "   ", "LIST", "STATS"]
    return lines


def domain_recovery_case():
    lines = ["CANVAS 100 100"]
    lines.append("CREATE ok 10 10 20 20 1 1 100")
    lines.append("CREATE ok 20 20 20 20 1 1 100")
    lines.append("CREATE bad1 0 0 0 10 0 0 0")
    lines.append("CREATE bad2 0 0 10 10 0 0 999")
    lines.append("CREATE bad3 0 0 10 10 0 0 -1")
    lines.append("CREATE bad4 95 95 10 10 0 0 0")
    lines.append("CREATE bad5 0 0 10 10 1000 0 0")
    lines.append("MOVE ok 95 95")
    lines.append("LIST")
    lines.append("RESIZE ok 100 100 0")
    lines.append("RESIZE ok 50 50 64")
    lines.append("MOVE ghost 1 1")
    lines.append("DELETE ghost")
    lines.append("RANK 2")
    lines.append("STATS")
    lines.append("CREATE ok2 50 50 10 10 2 0 20")
    lines.append("LIST")
    lines.append("STATS")
    return lines


def stress_scale():
    rng = random.Random(2026)
    lines = ["CANVAS 1200 800"]
    for i in range(120):
        x = rng.randint(0, 1100)
        y = rng.randint(0, 700)
        w = rng.randint(4, 90)
        h = rng.randint(4, 90)
        z = rng.randint(0, 30)
        b = rng.randint(0, 4)
        tone = rng.randint(0, 255)
        lines.append("CREATE st%03d %d %d %d %d %d %d %d" % (i, x, y, w, h, z, b, tone))
        if i % 9 == 0:
            lines.append("STATS")
        if i % 7 == 0:
            lines.append("RANK 3")
        if i % 11 == 0:
            lines.append("QUERY %d %d" % (x, y))
    for i in range(120):
        lines.append("MOVE st%03d %d %d" % (i, (i * 13) % 1100, (i * 7) % 700))
        if i % 10 == 0:
            lines.append("LIST")
    for i in range(120):
        lines.append("RESIZE st%03d %d %d %d" % (i, 8 + (i % 40), 8 + (i % 30), i % 5))
    for i in range(60):
        lines.append("DELETE st%03d" % (i * 2))
    for i in range(40):
        lines.append("UNDO")
    lines.append("STATS")
    lines.append("RANK 10")
    lines.append("LIST")
    return lines


def stress_churn():
    rng = random.Random(2026)
    lines = ["CANVAS 900 700"]
    live = []
    for step in range(560):
        op = step % 8
        if op == 0 or not live:
            tid = "c%03d" % (step % 200)
            w = rng.randint(5, 120)
            h = rng.randint(5, 120)
            lines.append("CREATE %s %d %d %d %d %d %d %d" % (
                tid, rng.randint(0, 800), rng.randint(0, 600), w, h,
                rng.randint(0, 20), rng.randint(0, 3), rng.randint(0, 255)))
            live.append(tid)
        elif op == 1:
            lines.append("MOVE %s %d %d" % (live[step % len(live)],
                                            rng.randint(0, 800), rng.randint(0, 600)))
        elif op == 2:
            lines.append("RESIZE %s %d %d %d" % (live[step % len(live)],
                                                 rng.randint(5, 100), rng.randint(5, 100),
                                                 rng.randint(0, 4)))
        elif op == 3:
            idx = step % len(live)
            lines.append("DELETE %s" % live[idx])
            live.pop(idx)
        elif op == 4:
            lines.append("UNDO")
        elif op == 5:
            lines.append("QUERY %d %d" % (rng.randint(0, 900), rng.randint(0, 700)))
        elif op == 6:
            lines.append("RANK %d" % rng.randint(0, 6))
        else:
            lines.append("STATS")
        if step % 37 == 0:
            lines.append("LIST")
    lines.append("STATS")
    lines.append("LIST")
    return lines


SPECS = [
    ("01_smoke_basic", "smoke", "Canvas setup, three creates, list, hit test, rank and stats.", basic_case),
    ("02_smoke_workflow", "smoke", "Create/move/resize/undo workflow with queries and ranking.", workflow_case),
    ("03_func_layer_order", "functional", "Layer ordering drives LIST and QUERY output.", layer_case),
    ("04_func_tie_break", "functional", "Equal areas and tones resolved by ascending id.", tie_case),
    ("05_func_resize_undo", "functional", "Resize and move reverted through journal replay.", resize_undo_case),
    ("06_func_delete_undo", "functional", "Deletes restored by undo, then re-applied by undo of undo.", delete_case),
    ("07_func_query_hits", "functional", "Point hit tests at edges, interiors and out-of-range points.", query_case),
    ("08_func_stats_aggregate", "functional", "Integer mean, lower median, extremes and coverage.", stats_case),
    ("09_func_rank_topk", "functional", "Top-K ranking with k=0, k>n and out-of-range k.", rank_case),
    ("10_func_multi_step_state", "functional", "Cross-command state after mixed layout edits.", workflow_case),
    ("11_edge_empty", "boundary", "Whitespace-only input produces no output.", empty_case),
    ("12_edge_thresholds", "boundary", "Exact inclusive limits for size, z, border, tone and bounds.", threshold_case),
    ("13_edge_zero_neg_extremes", "boundary", "Zero and negative arguments, tiny and maximal canvases.", extremes_case),
    ("14_edge_single_and_ties", "boundary", "Single tile hit tests, then resize and undo.", single_tie_case),
    ("15_cf_early_exits", "boundary", "QUIT stops the loop; repeated undo drains the journal.", early_exit_case),
    ("16_cf_loop_continue_break", "control_flow", "Alternating create/move/resize with skipped steps.", loop_control_case),
    ("17_err_syntax_args", "error_handling", "Malformed arity, non-numeric tokens and bad identifiers.", syntax_case),
    ("18_err_domain_recovery", "error_handling", "Domain and bounds failures followed by valid recovery.", domain_recovery_case),
    ("19_stress_scale", "stress", "~700 deterministic commands over 120 tiles.", stress_scale),
    ("20_stress_adversarial_churn", "stress", "Interleaved create/move/resize/delete/undo churn.", stress_churn),
]


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = []
    for cid, tag, desc, builder in SPECS:
        lines = builder()
        body = "\n".join(lines)
        if body and not body.endswith("\n"):
            body += "\n"
        in_path = os.path.join(CASES, cid + ".in")
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(body)
        cases.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(cases))


if __name__ == "__main__":
    main()
