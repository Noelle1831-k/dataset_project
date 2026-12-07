"""Deterministic generator for the Travel Companion case corpus."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
MODES = ("walk", "bike", "bus", "train", "car", "ferry")


def add(rid, name, mode, start, end, dist, cost):
    return "ADD %s %s %s %d %d %d %d" % (rid, name, mode, start, end, dist, cost)


def smoke_basic():
    return [
        add("a1", "CityWalk", "walk", 480, 540, 420, 0),
        add("a2", "MetroLine", "bus", 540, 600, 1800, 275),
        add("a3", "FerryCross", "ferry", 610, 640, 900, 480),
        "GET a1",
        "LIST * *",
        "STATS",
    ]


def smoke_workflow():
    return [
        add("t1", "RidgeTrail", "bike", 360, 420, 2400, 100),
        "UPDATE t1 cost 350",
        "RANK 2 value",
        "PLAN 300 800",
        "UNDO",
        "GET t1",
        "DEL t1",
        "STATS",
        "QUIT",
    ]


def func_add_get():
    return [
        add("r1", "HarborLoop", "walk", 0, 45, 380, 0),
        add("r2", "AirportExpress", "train", 300, 360, 4200, 890),
        add("r3", "NightBus", "bus", 1320, 1380, 2600, 340),
        add("r4", "TaxiShort", "car", 900, 915, 750, 1250),
        "GET r1",
        "GET r2",
        "GET r3",
        "GET r4",
        add("r1", "Dup", "walk", 0, 10, 10, 10),
        "GET nope",
    ]


def func_update_fields():
    return [
        add("u1", "OldName", "walk", 100, 130, 500, 100),
        "UPDATE u1 name NewName",
        "UPDATE u1 mode train",
        "UPDATE u1 start 90",
        "UPDATE u1 end 200",
        "UPDATE u1 dist 1650",
        "UPDATE u1 cost 655",
        "GET u1",
        "UPDATE u1 mode plane",
        "UPDATE u1 dist abc",
        "UPDATE u1 bogus 5",
        "STATS",
    ]


def func_delete_undo():
    return [
        add("d1", "Alpha", "bus", 0, 30, 900, 200),
        add("d2", "Beta", "bus", 40, 70, 800, 150),
        "DEL d1",
        "GET d1",
        "UNDO",
        "GET d1",
        "DEL d1",
        "DEL d2",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
    ]


def func_list_filters():
    lines = [
        add("f1", "WalkZero", "walk", 0, 20, 200, 0),
        add("f2", "WalkMid", "walk", 20, 40, 300, 120),
        add("f3", "BusFast", "bus", 40, 55, 900, 300),
        add("f4", "BusSlow", "bus", 60, 100, 1400, 40),
        add("f5", "TrainLong", "train", 100, 200, 8000, 900),
        add("f6", "FerryBlue", "ferry", 210, 260, 3000, 500),
        "LIST bus *",
        "LIST * 0",
        "LIST * 120",
        "LIST walk 1000",
        "LIST ferry 100",
        "LIST bike *",
    ]
    return lines


def func_rank_keys():
    return [
        add("k1", "A", "walk", 0, 10, 100, 0),
        add("k2", "B", "bike", 0, 20, 400, 50),
        add("k3", "C", "bus", 0, 30, 900, 900),
        add("k4", "D", "car", 0, 60, 3000, 300),
        add("k5", "E", "train", 0, 120, 9000, 100),
        "RANK 3 value",
        "RANK 2 cost",
        "RANK 2 dist",
        "RANK 2 dur",
        "RANK 200 value",
        "RANK 1 bogus",
        "RANK 0 value",
    ]


def func_plan_windows():
    return [
        add("s1", "EarlyShort", "walk", 0, 20, 400, 0),
        add("s2", "EarlyLong", "bus", 0, 60, 2000, 50),
        add("s3", "MidHop", "bike", 20, 40, 500, 0),
        add("s4", "LateHop", "bike", 60, 80, 600, 80),
        add("s5", "LateLong", "train", 30, 90, 5000, 900),
        "PLAN 0 80",
        "PLAN 0 45",
        "PLAN 0 60",
        "PLAN 100 200",
        "PLAN 0 0",
        "PLAN 50 40",
    ]


def func_stats_aggregate():
    return [
        add("g1", "One", "walk", 0, 10, 100, 0),
        add("g2", "Two", "walk", 10, 30, 200, 100),
        add("g3", "Three", "bus", 30, 60, 400, 300),
        add("g4", "Four", "train", 60, 100, 900, 700),
        "STATS",
        add("g5", "Five", "car", 100, 160, 1500, 1100),
        "STATS",
        "DEL g2",
        "STATS",
    ]


def func_cross_state():
    return [
        add("x1", "Base", "bus", 0, 60, 1200, 200),
        "UPDATE x1 dist 2400",
        "UPDATE x1 cost 400",
        "RANK 1 value",
        "UNDO",
        "UNDO",
        "GET x1",
        "PLAN 0 120",
        "STATS",
        "UNDO",
        "STATS",
    ]


def edge_empty():
    return ["", "   ", "\t", "", "     "]


def edge_thresholds():
    return [
        add("e1", "ZeroCost", "walk", 0, 1440, 1, 0),
        add("e2", "MaxCost", "car", 0, 1, 100000, 1000000),
        add("e3", "MidSpan", "train", 720, 721, 5000, 500000),
        "LIST * 0",
        "LIST * 1000000",
        "RANK 200 cost",
        "PLAN 0 1440",
        "PLAN 1440 1440",
        "UPDATE e2 end 1440",
        "GET e2",
        "UPDATE e2 start 1441",
        "GET e2",
    ]


def edge_extremes():
    return [
        add("z1", "Neg", "walk", -1, 10, 5, 5),
        add("z2", "Neg2", "walk", 0, -1, 5, 5),
        add("z3", "ZeroDur", "walk", 10, 10, 5, 5),
        add("z4", "ZeroDist", "walk", 0, 10, 0, 5),
        add("z5", "HugeDist", "walk", 0, 10, 100001, 5),
        add("z6", "NegCost", "walk", 0, 10, 5, -1),
        add("z7", "HugeCost", "walk", 0, 10, 5, 1000001),
        "GET z1",
        add("z8", "Tiny", "walk", 0, 1, 1, 0),
        "LIST * *",
        "STATS",
        "UPDATE z8 dist 0",
        "UPDATE z8 cost -5",
        "UPDATE z8 start -0",
        "GET z8",
    ]


def edge_single_ties():
    return [
        add("t1", "TieA", "walk", 0, 10, 100, 0),
        add("t2", "TieB", "walk", 100, 110, 100, 0),
        add("t3", "Big", "bus", 200, 220, 200, 0),
        "RANK 3 value",
        "RANK 1 dist",
        "PLAN 0 10",
        "PLAN 0 110",
        "STATS",
    ]


def cf_early_exits():
    return [
        add("c1", "First", "walk", 0, 10, 100, 0),
        "QUIT",
        add("c2", "Second", "bus", 0, 10, 100, 0),
        "STATS",
    ]


def cf_loop_continue_break():
    lines = []
    for i in range(1, 13):
        lines.append(add("w%02d" % i, "Leg%d" % i, MODES[i % 3],
                         (i - 1) * 20, i * 20, 100 * i, 10 * i))
    lines.append("LIST walk *")
    lines.append("LIST bus 50")
    lines.append("RANK 4 cost")
    lines.append("PLAN 0 120")
    lines.append("PLAN 20 100")
    lines.append("LIST train *")
    return lines


def err_syntax_args():
    return [
        "ADD onlysix args here 0 10 5",
        "ADD x1",
        "UPDATE x1",
        "UPDATE x1 cost",
        "DEL",
        "GET",
        "LIST *",
        "RANK 2",
        "PLAN 0",
        "STATS extra",
        "UNDO extra",
        "FLY x1",
        add("ok1", "Valid", "walk", 0, 10, 100, 0),
        "GET ok1",
        "add ok2 Lower bus 10 20 100 10",
        "ADD ok3 Bad!Mode walk 0 10 5 5",
        "ADD ok4 Name walk 0 10 5 5 extra",
        "ADD bad*id Name walk 0 10 5 5",
        "ADD ok5 X walk ten 20 5 5",
        "ADD ok6 X walk 0 20 5 5.5",
        "STATS",
    ]


def err_domain_recovery():
    return [
        "UNDO",
        "UNDO",
        "GET ghost",
        "DEL ghost",
        "UPDATE ghost cost 10",
        add("m1", "Real", "bus", 0, 60, 1200, 200),
        add("m1", "Again", "bus", 0, 60, 1200, 200),
        "UPDATE m1 start 60",
        "UPDATE m1 end 30",
        "GET m1",
        "UPDATE m1 end 120",
        "GET m1",
        "PLAN 120 0",
        "PLAN 0 120",
        "STATS",
    ]


def stress_scale():
    rng = random.Random(2026)
    lines = []
    live = []
    counter = 0
    for step in range(600):
        bucket = step % 10
        if (bucket < 3 and len(live) < 150) or not live:
            counter += 1
            rid = "s%03d" % counter
            start = 5 * (counter % 60)
            span = 10 + (counter * 7) % 90
            lines.append(add(rid, "Stop%d" % (counter % 89), MODES[counter % 6],
                             start, start + span, 100 + (counter * 13) % 9000,
                             (counter * 29) % 900))
            live.append(rid)
        elif bucket == 3:
            lines.append("GET " + rng.choice(live))
        elif bucket == 4:
            rid = rng.choice(live)
            field, value = [("dist", 500 + step), ("cost", step % 700),
                            ("start", step % 200), ("name", "N%d" % step)][step % 4]
            lines.append("UPDATE %s %s %s" % (rid, field, value))
        elif bucket == 5:
            lines.append("DEL " + live.pop(rng.randrange(len(live))))
        elif bucket == 6:
            lines.append("UNDO")
        elif bucket == 7:
            lines.append("RANK %d %s" % (1 + step % 5, ("cost", "dist", "dur", "value")[step % 4]))
        elif bucket == 8:
            lines.append("PLAN %d %d" % (step % 300, 300 + step % 300))
        else:
            lines.append("STATS")
        if step % 97 == 0:
            lines.append("LIST * %d" % (step % 600))
    return lines


def stress_churn():
    rng = random.Random(2027)
    lines = []
    live = []
    counter = 0
    for step in range(420):
        bucket = step % 7
        if bucket in (0, 1) and len(live) < 120:
            counter += 1
            rid = "h%03d" % counter
            start = (counter * 3) % 240
            lines.append(add(rid, "Hop%d" % counter, MODES[counter % 6],
                             start, start + 5 + counter % 40,
                             50 + (counter * 11) % 4000, (counter * 7) % 400))
            live.append(rid)
        elif bucket == 2 and live:
            rid = rng.choice(live)
            lines.append("UPDATE %s %s %d" % (rid, ("dist", "cost")[step % 2], 20 + step % 900))
        elif bucket == 3 and live:
            idx = rng.randrange(len(live))
            lines.append("DEL " + live.pop(idx))
        elif bucket == 4:
            lines.append("UNDO")
        elif bucket == 5:
            lines.append("GET " + (rng.choice(live) if live else "h001"))
        else:
            lines.append("PLAN %d %d" % (step % 150, 150 + step % 150))
    lines.append("STATS")
    return lines


def update_guard():
    return [
        add("g1", "Guard", "walk", 100, 200, 500, 50),
        "UPDATE g1 start 250",
        "UPDATE g1 end 50",
        "GET g1",
        "UPDATE g1 start 200",
        "UPDATE g1 start 50",
        "UPDATE g1 end 1440",
        "GET g1",
        "STATS",
    ]


def capacity():
    lines = []
    for i in range(1, 201):
        lines.append(add("c%03d" % i, "Cap%d" % i, MODES[i % 6],
                         (i * 2) % 400, (i * 2) % 400 + 10, 10 * i, i % 50))
    lines.append(add("c201", "Overflow", "walk", 0, 10, 10, 1))
    lines.append("STATS")
    lines.append("DEL c100")
    lines.append(add("c201", "Refill", "walk", 0, 10, 10, 1))
    lines.append("GET c201")
    lines.append("STATS")
    return lines


def plan_tiebreak():
    return [
        add("q1", "TwinOne", "walk", 0, 60, 600, 0),
        add("q2", "TwinTwo", "walk", 0, 60, 600, 0),
        add("q3", "Follower", "bike", 60, 120, 600, 0),
        "PLAN 0 200",
        "DEL q1",
        "PLAN 0 200",
        "GET q3",
        "RANK 3 value",
        "STATS",
    ]


def stress_plan():
    lines = []
    for i in range(1, 121):
        start = (i - 1) * 5
        lines.append(add("p%03d" % i, "Seg%d" % i, MODES[i % 6],
                         start, start + 5 + (i * 3) % 25,
                         100 + (i * 17) % 7000, (i * 23) % 600))
    for w in range(0, 600, 60):
        lines.append("PLAN %d %d" % (w, w + 60))
    lines.append("PLAN 0 600")
    lines.append("STATS")
    lines.append("RANK 10 value")
    return lines


CASES = [
    ("01_smoke_basic", "smoke", "Three legs, one lookup, unfiltered list and stats.", smoke_basic),
    ("02_smoke_workflow", "smoke", "Happy path across add, update, rank, plan, undo, delete.", smoke_workflow),
    ("03_func_add_get", "functional", "Repeated inserts, point lookups, duplicate and unknown id.", func_add_get),
    ("04_func_update_fields", "functional", "Every mutable field plus rejected field values.", func_update_fields),
    ("05_func_delete_undo", "functional", "Deletes followed by inverse replay down to empty history.", func_delete_undo),
    ("06_func_list_filters", "functional", "Mode filters, cost caps and empty selections.", func_list_filters),
    ("07_func_rank_keys", "functional", "All four ranking keys, top-k truncation and id tie-breaks.", func_rank_keys),
    ("08_func_plan_windows", "functional", "Weighted interval scheduling over nested and disjoint windows.", func_plan_windows),
    ("09_func_stats_aggregate", "functional", "Totals, integer means, lower median with odd and even counts.", func_stats_aggregate),
    ("10_func_cross_state", "functional", "Update then undo then rank, plan and stats see the same state.", func_cross_state),
    ("11_edge_empty", "boundary", "Blank and whitespace-only input produces no output.", edge_empty),
    ("12_edge_thresholds", "boundary", "Exact minimum, maximum, zero and k=200 boundaries.", edge_thresholds),
    ("13_edge_zero_neg_extremes", "boundary", "Negative, zero and out-of-range numeric arguments.", edge_extremes),
    ("14_edge_single_and_ties", "boundary", "Single leg plus equal-value ranking ties.", edge_single_ties),
    ("15_cf_early_exits", "control_flow", "QUIT truncates the stream and later commands never run.", cf_early_exits),
    ("16_cf_loop_continue_break", "control_flow", "Filter loops skip rows while plan loops break early.", cf_loop_continue_break),
    ("17_err_syntax_args", "error_handling", "Arity, unknown command, type and token errors then recovery.", err_syntax_args),
    ("18_err_domain_recovery", "error_handling", "Duplicate, missing, empty-history and window errors with recovery.", err_domain_recovery),
    ("19_stress_scale", "stress", "600 deterministic mixed commands over a large leg set.", stress_scale),
    ("20_stress_adversarial_churn", "stress", "420 interleaved inserts, edits, deletes, undos and plans.", stress_churn),
    ("21_func_update_guard", "functional", "Updates that would invert the interval are rejected atomically.", update_guard),
    ("22_edge_capacity", "boundary", "Capacity ceiling, overflow error and reuse after delete.", capacity),
    ("23_func_plan_tiebreak", "functional", "Equal-value plans resolve by cost, leg count and sequence sum.", plan_tiebreak),
    ("24_stress_plan", "stress", "120 chained segments with repeated windowed optimisation.", stress_plan),
]


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p224_travel_companion",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, builder in CASES:
        lines = builder()
        text = "\n".join(lines)
        if text:
            text += "\n"
        path = os.path.join(CASE_DIR, cid + ".in", )
        with open(path, "w", encoding="utf-8", newline="\n") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8", newline="\n") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(CASES))


if __name__ == "__main__":
    main()
