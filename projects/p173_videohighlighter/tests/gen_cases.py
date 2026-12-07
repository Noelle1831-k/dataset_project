"""Deterministic generator for the VideoHighlighter semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
TASK_ID = "p173_videohighlighter"


def smoke_basic():
    return [
        "CONFIG 30000 5 100",
        "ADD a1 0 5000 800",
        "ADD b2 6000 12000 600",
        "STATS",
        "LIST",
    ]


def smoke_workflow():
    return [
        "CONFIG 20000 3 0",
        "ADD c1 1000 4000 500",
        "ADD c2 5000 9000 700",
        "ADD c3 10000 13000 300",
        "BUILD",
        "UPDATE c2 900",
        "BUILD",
    ]


def func_config_echo():
    return [
        "STATS",
        "CONFIG 1000 1 500",
        "CONFIG 3600000 100 1000",
        "CONFIG 60000 10 0",
        "CONFIG 1 100 0",
        "BUILD",
    ]


def func_add_del_counts():
    return [
        "ADD d1 0 1000 400",
        "ADD d2 1000 2000 500",
        "LIST",
        "DEL d1",
        "LIST",
        "DEL d1",
        "ADD d1 0 1000 400",
        "STATS",
    ]


def func_update_shifts_rank():
    return [
        "CONFIG 60000 3 0",
        "ADD u1 0 2000 600",
        "ADD u2 5000 7000 600",
        "ADD u3 9000 11000 600",
        "BUILD",
        "UPDATE u3 950",
        "BUILD",
        "UPDATE u2 950",
        "BUILD",
    ]


def func_build_budget():
    return [
        "CONFIG 10000 4 0",
        "ADD x1 0 3000 900",
        "ADD x2 3000 6000 850",
        "ADD x3 6000 9000 800",
        "ADD x4 9000 12000 750",
        "BUILD",
        "CONFIG 10000 2 0",
        "BUILD",
        "CONFIG 3000 10 0",
        "BUILD",
    ]


def func_build_overlap_reject():
    return [
        "CONFIG 60000 10 0",
        "ADD o1 0 4000 900",
        "ADD o2 2000 6000 880",
        "ADD o3 4000 8000 870",
        "ADD o4 3900 4100 100",
        "ADD o5 8000 9000 860",
        "BUILD",
        "DEL o1",
        "BUILD",
    ]


def func_list_filter_range():
    return [
        "ADD f1 0 100 100",
        "ADD f2 100 200 300",
        "ADD f3 200 300 500",
        "ADD f4 300 400 700",
        "ADD f5 400 500 900",
        "LIST",
        "LIST 300 700",
        "LIST 700 300",
        "LIST 500 500",
        "LIST 0 1000",
    ]


def func_undo_stack():
    return [
        "UNDO",
        "CONFIG 12000 2 0",
        "ADD n1 0 2000 500",
        "ADD n2 3000 5000 700",
        "UNDO",
        "LIST",
        "UNDO",
        "LIST",
        "UNDO",
        "UNDO",
        "STATS",
    ]


def func_stats_median():
    return [
        "ADD m1 0 100 10",
        "ADD m2 100 300 90",
        "ADD m3 250 500 50",
        "STATS",
        "ADD m4 600 700 40",
        "STATS",
        "DEL m3",
        "STATS",
        "DEL m1",
        "DEL m2",
        "DEL m4",
        "STATS",
    ]


def func_build_tiebreak_order():
    return [
        "CONFIG 60000 10 0",
        "ADD t2 5000 7000 700",
        "ADD t1 0 2000 700",
        "ADD t4 9000 11000 700",
        "ADD t3 5000 9000 700",
        "ADD t9 0 4000 700",
        "BUILD",
        "LIST",
    ]


def edge_empty():
    return ["", "   ", "\t", "", "   \t  "]


def edge_thresholds():
    return [
        "CONFIG 1 1 1000",
        "CONFIG 3600000 100 0",
        "ADD e1 0 1 0",
        "ADD e2 3599999 3600000 1000",
        "ADD e3 0 3600000 500",
        "ADD e4 0 1 1001",
        "ADD e5 -1 5 500",
        "BUILD",
        "CONFIG 2 2 1001",
        "CONFIG 2 0 0",
        "CONFIG 0 1 0",
    ]


def edge_zero_neg_extremes():
    return [
        "ADD z1 5 5 0",
        "ADD z2 -0 100 0",
        "ADD z3 0007 0009 000",
        "ADD z4 0 100 -1",
        "ADD z5 0 100 999999999999999",
        "ADD z6 0 -5 100",
        "CONFIG 0 0 0",
        "CONFIG -1 5 5",
        "LIST",
        "STATS",
        "BUILD",
        "CONFIG 600 3 0",
        "BUILD",
    ]


def edge_single_and_ties():
    return [
        "ADD g1 0 1000 500",
        "STATS",
        "BUILD",
        "ADD g2 1000 2000 500",
        "ADD g0 2000 3000 500",
        "ADD g3 3000 4000 500",
        "STATS",
        "CONFIG 4000 2 0",
        "BUILD",
        "LIST",
    ]


def cf_early_exits():
    return [
        "ADD q1 0 100 500",
        "QUIT",
        "ADD q2 100 200 600",
        "LIST",
    ]


def cf_loop_continue_break():
    return [
        "CONFIG 50000 2 0",
        "ADD w0 0 1000 900",
        "ADD w1 500 1500 800",
        "ADD w2 2000 3000 700",
        "ADD w3 3000 4000 600",
        "ADD w4 4000 5000 500",
        "BUILD",
        "CONFIG 2500 10 0",
        "BUILD",
        "CONFIG 50000 10 0",
        "ADD w5 1000 2000 400",
        "ADD w6 1500 2500 300",
        "BUILD",
    ]


def err_syntax_args():
    return [
        "CONFIG",
        "CONFIG 1",
        "CONFIG 1 2",
        "CONFIG 1 2 3 4",
        "ADD",
        "ADD a 1 2",
        "ADD a b c d",
        "ADD a 1 2 3 4",
        "UPDATE",
        "UPDATE a",
        "UPDATE a 1 2",
        "DEL",
        "DEL a b",
        "LIST 1",
        "LIST 1 2 3",
        "UNDO 1",
        "BUILD 1",
        "STATS 1",
    ]


def err_domain_recovery():
    return [
        "ADD r1 0 100 500",
        "ADD r1 100 200 600",
        "ADD !! 0 100 500",
        "ADD toolongidentifier12345 0 100 500",
        "ADD r2 200 100 500",
        "UPDATE missing 500",
        "UPDATE r1 1001",
        "UPDATE r1 -5",
        "DEL missing",
        "DEL r1",
        "ADD r1 0 100 500",
        "LIST",
        "UPDATE r1 900",
        "BUILD",
        "STATS",
    ]


def err_cmd_unknown():
    return [
        "NOPE 1 2 3",
        "",
        "HELP",
        "add r1 0 100 500",
        "list",
        "stats",
        "build",
        "QUITTER",
        "UNDO",
        "list 100 200",
    ]


def stress_scale():
    rng = random.Random(2026)
    lines = ["CONFIG 240000 40 200"]
    for i in range(120):
        start = i * 3000
        lines.append("ADD s%03d %d %d %d" % (i, start, start + 2000, rng.randint(0, 1000)))
    for i in range(120):
        if i % 7 == 0:
            lines.append("UPDATE s%03d %d" % (i, rng.randint(0, 1000)))
    lines.append("BUILD")
    for i in range(120):
        if i % 5 == 0:
            lines.append("LIST %d %d" % (rng.randint(0, 500), rng.randint(500, 1000)))
    lines.append("STATS")
    for i in range(90):
        lines.append("ADD k%03d %d %d %d" % (i, rng.randint(0, 3500000), rng.randint(1, 20000), rng.randint(0, 1000)))
    for i in range(90):
        if i % 3 == 0:
            lines.append("DEL k%03d" % i)
        elif i % 3 == 1:
            lines.append("UNDO")
    lines.append("BUILD")
    lines.append("STATS")
    for i in range(30):
        lines.append("CONFIG %d %d %d" % (rng.randint(1000, 300000), rng.randint(1, 50), rng.randint(0, 400)))
    lines.append("BUILD")
    lines.append("LIST")
    lines.append("STATS")
    return lines


def stress_adversarial_churn():
    rng = random.Random(2026)
    lines = ["CONFIG 90000 12 100"]
    ids = ["ch%02d" % i for i in range(25)]
    for step in range(480):
        pick = rng.randint(0, 99)
        cid = ids[rng.randint(0, len(ids) - 1)]
        if pick < 34:
            start = rng.randint(0, 300000)
            lines.append("ADD %s %d %d %d" % (cid, start, start + rng.randint(1, 30000), rng.randint(0, 1000)))
        elif pick < 56:
            lines.append("UPDATE %s %d" % (cid, rng.randint(0, 1000)))
        elif pick < 70:
            lines.append("DEL %s" % cid)
        elif pick < 82:
            lines.append("UNDO")
        elif pick < 90:
            lines.append("LIST %d %d" % (rng.randint(0, 400), rng.randint(400, 1000)))
        elif pick < 96:
            lines.append("STATS")
        else:
            lines.append("BUILD")
    return lines


CASES = [
    ("01_smoke_basic", "smoke", "Config, two clips, aggregate stats and a registry listing.", smoke_basic),
    ("02_smoke_workflow", "smoke", "Add clips, build a reel, retune one score and rebuild.", smoke_workflow),
    ("03_func_config_echo", "functional", "Default config visible in STATS then four CONFIG sweeps echoed back.", func_config_echo),
    ("04_func_add_del_counts", "functional", "Insert, delete, reinsert and observe count transitions.", func_add_del_counts),
    ("05_func_update_shifts_rank", "functional", "Score updates reorder the priority queue between builds.", func_update_shifts_rank),
    ("06_func_build_budget", "functional", "Budget and max-clip caps truncate the greedy reel.", func_build_budget),
    ("07_func_build_overlap_reject", "functional", "Overlapping candidates are skipped, freeing budget after a delete.", func_build_overlap_reject),
    ("08_func_list_filter_range", "functional", "Score-range filters including an inverted range.", func_list_filter_range),
    ("09_func_undo_stack", "functional", "Repeated undo walks the snapshot stack back to the empty registry.", func_undo_stack),
    ("10_func_stats_median", "functional", "Even and odd medians plus overlap pair counts across deletes.", func_stats_median),
    ("21_func_build_tiebreak_order", "functional", "Full tie on score, duration and start resolved by ascending id.", func_build_tiebreak_order),
    ("11_edge_empty", "boundary", "Whitespace-only stdin produces no output and exit code zero.", edge_empty),
    ("12_edge_thresholds", "boundary", "Exact inclusive limits on target, max clips, score and duration.", edge_thresholds),
    ("13_edge_zero_neg_extremes", "boundary", "Zero-width clips, negative literals and oversized integers.", edge_zero_neg_extremes),
    ("14_edge_single_and_ties", "boundary", "Single-clip registry then four identical scores.", edge_single_and_ties),
    ("15_cf_early_exits", "control_flow", "QUIT short-circuits the remaining input lines.", cf_early_exits),
    ("16_cf_loop_continue_break", "control_flow", "Continue on overlap and break on the max-clip guard.", cf_loop_continue_break),
    ("17_err_syntax_args", "error_handling", "Every arity mistake across all commands.", err_syntax_args),
    ("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.", err_domain_recovery),
    ("22_err_cmd_unknown", "error_handling", "Unknown commands, mixed case aliases and empty lines.", err_cmd_unknown),
    ("19_stress_scale", "stress", "Roughly 620 commands mixing wide inserts, builds and filters.", stress_scale),
    ("20_stress_adversarial_churn", "stress", "480 interleaved mutations, undos, queries and rebuilds.", stress_adversarial_churn),
]


def build():
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for case_id, tag, description, builder in CASES:
        body = "\n".join(builder())
        if body:
            body += "\n"
        in_name = "cases/%s.in" % case_id
        out_name = "cases/%s.out" % case_id
        with open(os.path.join(HERE, in_name), "w", encoding="utf-8") as handle:
            handle.write(body)
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": in_name,
            "out_file": out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(entries)


if __name__ == "__main__":
    total = build()
    print("generated %d cases" % total)
