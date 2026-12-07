"""Deterministic generator for the TaskOrganizer semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
SEED = 2026


def add_line(tid, prio, dur, start, deadline, tag):
    return "ADD {} {} {} {} {} {}".format(tid, prio, dur, start, deadline, tag)


def build_smoke_basic():
    return [
        add_line("a1", 3, 60, 100, 200, "work"),
        add_line("b2", 5, 30, 150, 400, "home"),
        "LIST ALL",
        "STATS",
        "QUIT",
    ]


def build_smoke_workflow():
    return [
        add_line("alpha", 4, 45, 0, 120, "study"),
        add_line("beta", 2, 90, 60, 300, "study"),
        "PROG alpha 50",
        "LIST OPEN",
        "PLAN",
        "STATS",
        "UNDO",
        "STATS",
        "QUIT",
    ]


def build_crud_lifecycle():
    return [
        add_line("k1", 3, 40, 10, 100, "misc"),
        add_line("k2", 4, 20, 30, 120, "deep"),
        "UPD k1 prio 5",
        "UPD k1 dur 55",
        "UPD k2 tag urgent",
        "DEL k1",
        "LIST ALL",
        "UNDO",
        "UNDO",
        "LIST ALL",
        "DEL k2",
        "STATS",
        "QUIT",
    ]


def build_update_fields():
    return [
        add_line("u1", 1, 15, 0, 50, "a"),
        "UPD u1 prio 5",
        "UPD u1 dur 480",
        "UPD u1 start 25",
        "UPD u1 deadline 200",
        "UPD u1 tag beta",
        "UPD u1 tag gamma",
        "UPD u1 start 250",
        "UPD u1 deadline 200",
        "UPD u1 prio 9",
        "UPD u1 nope 5",
        "UPD u9 prio 3",
        "LIST ALL",
        "QUIT",
    ]


def build_progress_clamp():
    return [
        add_line("c1", 2, 10, 0, 10, "t"),
        "PROG c1 40",
        "PROG c1 40",
        "PROG c1 40",
        "PROG c1 -30",
        "PROG c1 -100",
        "PROG c1 -1",
        "PROG c1 150",
        "PROG c1 100",
        "LIST ALL",
        "PROG c1 -10",
        "LIST OPEN",
        "STATS",
        "QUIT",
    ]


def build_list_filters():
    lines = [
        add_line("f1", 1, 30, 0, 100, "red"),
        add_line("f2", 2, 40, 100, 250, "blue"),
        add_line("f3", 3, 50, 200, 300, "red"),
        add_line("f4", 4, 60, 300, 500, "green"),
        "PROG f1 100",
        "PROG f3 100",
        "LIST ALL",
        "LIST OPEN",
        "LIST DONE",
        "LIST TAG red",
        "LIST TAG none",
        "LIST WIN 0 150",
        "LIST WIN 120 260",
        "LIST WIN 90 310",
        "LIST WIN 500 600",
        "QUIT",
    ]
    return lines


def build_rank_tiebreak():
    return [
        add_line("r1", 5, 30, 0, 100, "a"),
        add_line("r2", 5, 30, 0, 100, "a"),
        add_line("r3", 5, 30, 0, 100, "a"),
        add_line("r4", 3, 120, 0, 100, "b"),
        add_line("r5", 4, 600, 0, 100, "c"),
        add_line("r6", 4, 700, 0, 100, "d"),
        "RANK 3",
        "RANK 10",
        "PROG r1 100",
        "RANK 2",
        "RANK 100",
        "RANK 0",
        "RANK -3",
        "QUIT",
    ]


def build_plan_packing():
    return [
        add_line("p1", 2, 60, 0, 200, "s"),
        add_line("p2", 3, 30, 30, 200, "s"),
        add_line("p3", 4, 45, 60, 200, "s"),
        add_line("p4", 1, 20, 200, 400, "s"),
        add_line("p5", 5, 10, 90, 400, "s"),
        add_line("p6", 2, 15, 100, 400, "s"),
        "PLAN",
        "PROG p2 100",
        "PLAN",
        "UPD p5 dur 500",
        "PLAN",
        "DEL p1",
        "PLAN",
        "QUIT",
    ]


def build_undo_replay():
    return [
        add_line("h1", 2, 25, 0, 60, "x"),
        add_line("h2", 3, 35, 10, 90, "y"),
        "UPD h1 prio 5",
        "PROG h2 60",
        "DEL h1",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST ALL",
        "STATS",
        "UNDO",
        "QUIT",
    ]


def build_stats_aggregates():
    return [
        add_line("s1", 1, 30, 0, 50, "a"),
        add_line("s2", 2, 40, 0, 60, "b"),
        add_line("s3", 3, 50, 0, 70, "c"),
        add_line("s4", 4, 60, 0, 80, "d"),
        add_line("s5", 5, 70, 0, 90, "e"),
        "STATS",
        "PROG s1 100",
        "PROG s5 100",
        "STATS",
        "DEL s3",
        "STATS",
        "UNDO",
        "STATS",
        "QUIT",
    ]


def build_edge_empty():
    return ["", "   ", "\t", "", "QUIT", ""]


def build_edge_thresholds():
    return [
        add_line("e1", 1, 1, 0, 1, "a"),
        add_line("e2", 1, 1, 0, 0, "a"),
        add_line("e3", 5, 480, 100000, 200000, "z"),
        add_line("e4", 5, 481, 100000, 200000, "z"),
        add_line("e5", 6, 10, 0, 50, "a"),
        add_line("e6", 0, 10, 0, 50, "a"),
        add_line("e7", 1, 0, 0, 50, "a"),
        add_line("e8", 1, 10, 100001, 200000, "a"),
        add_line("e9", 1, 10, 0, 200001, "a"),
        "UPD e1 dur 480",
        "UPD e3 start 199999",
        "UPD e3 deadline 199999",
        "UPD e1 prio 5",
        "LIST ALL",
        "QUIT",
    ]


def build_edge_zero_neg_extremes():
    return [
        add_line("z1", 1, 1, 0, 1, "x"),
        "PROG z1 -100",
        "PROG z1 -5",
        "PROG z1 0",
        add_line("z2", 5, 480, 0, 200000, "longtagvalue123456789012"),
        "ADD z3 -1 10 0 20 t",
        "ADD z4 2 -5 0 20 t",
        "ADD z5 2 10 -1 20 t",
        "ADD z6 2 10 0 -20 t",
        "UPD z2 start -1",
        "UPD z2 deadline 0",
        "PROG z1 -101",
        "PROG z1 101",
        "LIST ALL",
        "STATS",
        "QUIT",
    ]


def build_edge_single_ties():
    return [
        add_line("only", 3, 60, 5, 65, "solo"),
        "LIST ALL",
        "RANK 1",
        "PLAN",
        "STATS",
        "DEL only",
        "LIST ALL",
        "RANK 1",
        "PLAN",
        "STATS",
        "UNDO",
        "RANK 1",
        "QUIT",
    ]


def build_cf_early_exits():
    return [
        "ADD",
        "ADD a",
        "ADD a 1 10 0 20",
        add_line("a", 3, 20, 10, 40, "t"),
        "ADD a 1 10 0 20 t",
        "UPD",
        "UPD a",
        "UPD a prio",
        "UPD missing prio 2",
        "PROG a",
        "PROG a 10 20",
        "PROG missing 5",
        "DEL missing",
        "LIST",
        "LIST TAG",
        "RANK",
        "PLAN extra",
        "STATS extra",
        "LIST ALL",
        "QUIT",
    ]


def build_cf_loop_continue_break():
    lines = []
    for index in range(6):
        lines.append(add_line("c{}".format(index), 1 + index % 5, 10 + index, index * 50, index * 50 + 40, "tag{}".format(index % 2)))
    lines.append("PROG c0 100")
    lines.append("PROG c2 50")
    lines.append("PROG c4 100")
    lines.append("LIST OPEN")
    lines.append("LIST DONE")
    lines.append("RANK 4")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("LIST DONE")
    lines.append("PLAN")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def build_err_syntax_args():
    return [
        "ADD",
        "ADD a 1 10 0",
        "ADD a one 10 0 20 t",
        "ADD a 1 ten 0 20 t",
        "ADD a 1 10 zero 20 t",
        "ADD a 1 10 0 twenty t",
        "ADD bad!id 1 10 0 20 t",
        "ADD toolongidentifier123 1 10 0 20 t",
        "UPD a prio many",
        "UNDO extra",
        "FLUSH",
        "STATS",
        "QUIT",
    ]


def build_err_domain_recovery():
    return [
        add_line("g1", 3, 20, 10, 60, "ok"),
        "ADD g2 9 20 10 60 ok",
        "ADD g3 2 0 10 60 ok",
        "ADD g4 2 20 60 60 ok",
        "ADD g5 2 20 -5 60 ok",
        add_line("g6", 2, 20, 10, 60, "ok"),
        "UPD g1 dur 999",
        "UPD g1 start 100",
        "UPD g1 deadline 50",
        "PROG g1 -200",
        "PROG g1 100",
        "DEL g6",
        "LIST ALL",
        "UNDO",
        "LIST ALL",
        "STATS",
        "QUIT",
    ]


def build_stress_scale():
    rng = random.Random(SEED)
    lines = []
    live = []
    for index in range(80):
        tid = "t{:03d}".format(index)
        start = (index * 37) % 4000
        dur = 15 + (index % 8) * 10
        deadline = start + 60 + (index % 6) * 30
        lines.append(add_line(tid, 1 + index % 5, dur, start, deadline, "T{}".format(index % 4)))
        live.append(tid)
    tags = ["T0", "T1", "T2", "T3", "hot", "cold"]
    for step in range(620):
        mode = rng.randrange(100)
        if mode < 34 and live:
            tid = live[rng.randrange(len(live))]
            field = ["prio", "dur", "start", "deadline", "tag"][rng.randrange(5)]
            if field == "tag":
                value = tags[rng.randrange(len(tags))]
            elif field == "prio":
                value = 1 + rng.randrange(5)
            elif field == "dur":
                value = 5 + rng.randrange(200)
            elif field == "start":
                value = rng.randrange(3000)
            else:
                value = 100 + rng.randrange(6000)
            lines.append("UPD {} {} {}".format(tid, field, value))
        elif mode < 62 and live:
            tid = live[rng.randrange(len(live))]
            lines.append("PROG {} {}".format(tid, rng.randrange(-40, 61)))
        elif mode < 74 and live:
            tid = live[rng.randrange(len(live))]
            lines.append("DEL " + tid)
            live.remove(tid)
        elif mode < 82:
            lines.append("UNDO")
        elif mode < 90:
            lines.append("LIST " + ["ALL", "OPEN", "DONE"][rng.randrange(3)])
        elif mode < 94:
            lines.append("RANK " + str(1 + rng.randrange(20)))
        elif mode < 98:
            lines.append("PLAN")
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def build_stress_adversarial_churn():
    rng = random.Random(SEED + 1)
    lines = []
    live = []
    for index in range(40):
        tid = "x{:02d}".format(index)
        lines.append(add_line(tid, 1 + index % 5, 10 + index % 90, index * 11, index * 11 + 120, "g{}".format(index % 3)))
        live.append(tid)
    for step in range(380):
        mode = rng.randrange(100)
        if mode < 30:
            tid = "n{:03d}".format(step)
            lines.append(add_line(tid, 1 + rng.randrange(5), 5 + rng.randrange(120), rng.randrange(2000), 2000 + rng.randrange(4000), "g{}".format(rng.randrange(3))))
            live.append(tid)
        elif mode < 50 and live:
            tid = live[rng.randrange(len(live))]
            lines.append("PROG {} {}".format(tid, rng.choice([-100, -60, -25, 10, 25, 50, 100])))
        elif mode < 64 and live:
            tid = live[rng.randrange(len(live))]
            lines.append("DEL " + tid)
            live.remove(tid)
        elif mode < 78:
            lines.append("UNDO")
        elif mode < 86 and live:
            tid = live[rng.randrange(len(live))]
            lines.append("UPD {} dur {}".format(tid, 1 + rng.randrange(480)))
        elif mode < 92:
            lines.append("LIST WIN {} {}".format(rng.randrange(0, 1500), 1500 + rng.randrange(0, 1500)))
        elif mode < 97:
            lines.append("RANK " + str(1 + rng.randrange(12)))
        else:
            lines.append("STATS")
    lines.append("PLAN")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def build_cross_command_state():
    return [
        add_line("m1", 4, 50, 0, 200, "team"),
        add_line("m2", 4, 50, 10, 210, "team"),
        add_line("m3", 2, 20, 30, 90, "ops"),
        "PROG m1 25",
        "RANK 3",
        "UPD m2 prio 5",
        "RANK 3",
        "LIST WIN 0 100",
        "PLAN",
        "PROG m3 100",
        "RANK 2",
        "DEL m1",
        "STATS",
        "UNDO",
        "PLAN",
        "LIST ALL",
        "QUIT",
    ]


def build_edge_win_bounds():
    return [
        add_line("w1", 1, 10, 0, 100, "a"),
        add_line("w2", 2, 10, 100, 200, "b"),
        add_line("w3", 3, 10, 199, 400, "c"),
        "LIST WIN 0 1",
        "LIST WIN 0 200000",
        "LIST WIN 99 100",
        "LIST WIN 100 101",
        "LIST WIN 5 5",
        "LIST WIN 6 5",
        "LIST WIN -1 10",
        "LIST WIN 0 200001",
        "LIST WIN zero 10",
        "LIST WIN 0 ten",
        "QUIT",
    ]


CASES = [
    ("01_smoke_basic", "smoke", build_smoke_basic(), "Basic add, list and stats on two tasks"),
    ("02_smoke_workflow", "smoke", build_smoke_workflow(), "Add, progress, plan, stats and undo round trip"),
    ("03_func_crud_lifecycle", "functional", build_crud_lifecycle(), "Full CRUD plus undo restore of deleted task"),
    ("04_func_update_fields", "functional", build_update_fields(), "Every update field with boundary and error paths"),
    ("05_func_progress_clamp", "functional", build_progress_clamp(), "Progress clamping to 0..100 and status flips"),
    ("06_func_list_filters", "functional", build_list_filters(), "ALL/OPEN/DONE/TAG/WIN filter coverage"),
    ("07_func_rank_tiebreak", "functional", build_rank_tiebreak(), "Score ranking with id ascending tie-break"),
    ("08_func_plan_packing", "functional", build_plan_packing(), "Greedy slot packing with slack and shrinking set"),
    ("09_func_undo_replay", "functional", build_undo_replay(), "Chained inverse replay across add/update/progress/delete"),
    ("10_func_stats_aggregates", "functional", build_stats_aggregates(), "Integer avg, upper median, top and done counts"),
    ("11_edge_empty", "boundary", build_edge_empty(), "Empty and whitespace-only stdin"),
    ("12_edge_thresholds", "boundary", build_edge_thresholds(), "Exact prio/dur/start/deadline range thresholds"),
    ("13_edge_zero_neg_extremes", "boundary", build_edge_zero_neg_extremes(), "Zero values, negatives and extreme limits"),
    ("14_edge_single_and_ties", "boundary", build_edge_single_ties(), "Single task lifecycle and empty-state queries"),
    ("15_cf_early_exits", "control_flow", build_cf_early_exits(), "Guard clauses, arity rejects and early returns"),
    ("16_cf_loop_continue_break", "control_flow", build_cf_loop_continue_break(), "Filter loops, undo underflow and alternating branches"),
    ("17_err_syntax_args", "error_handling", build_err_syntax_args(), "Bad arity, malformed numbers, unknown commands"),
    ("18_err_domain_recovery", "error_handling", build_err_domain_recovery(), "Domain errors followed by valid recovery commands"),
    ("19_stress_scale", "stress", build_stress_scale(), "700 deterministic mixed scale commands"),
    ("20_stress_adversarial_churn", "stress", build_stress_adversarial_churn(), "Interleaved add/update/del/undo/query churn"),
    ("21_func_cross_command_state", "functional", build_cross_command_state(), "Ranking and plan react to prior mutations"),
    ("22_edge_win_bounds", "boundary", build_edge_win_bounds(), "Window filter boundary inclusion and rejects"),
]


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p282_taskorganizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, lines, desc in CASES:
        text = "\n".join(lines)
        if text:
            text += "\n"
        in_name = cid + ".in"
        with open(os.path.join(CASE_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(text)
        timeout = 4000 if tag == "stress" else 2000
        manifest["cases"].append(
            {
                "id": cid,
                "tag": tag,
                "in_file": "cases/" + in_name,
                "out_file": "cases/" + cid + ".out",
                "expected_exit_code": 0,
                "timeout_ms": timeout,
                "description": desc,
            }
        )
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")
    print("generated {} cases".format(len(CASES)))


if __name__ == "__main__":
    main()
