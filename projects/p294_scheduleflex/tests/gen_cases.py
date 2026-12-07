"""Deterministic generator for the ScheduleFlex semantic-preservation suite."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"


def collect():
    cases = []

    def add(cid, tag, desc, lines):
        cases.append({"id": cid, "tag": tag, "desc": desc, "lines": lines})

    add(
        "01_smoke_basic",
        "smoke",
        "Two tasks placed and inspected",
        [
            "ADD a1 alpha 3 60 600",
            "ADD a2 beta 5 30 300",
            "SCHED a1 540",
            "SCHED a2 620",
            "QUERY 500 700",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "02_smoke_workflow",
        "smoke",
        "Hours, break, auto placement, rank, undo",
        [
            "HOURS 480 1080",
            "BREAK 720 780",
            "ADD w1 write 4 90 900",
            "ADD w2 review 2 45 700",
            "AUTO w1",
            "AUTO w2",
            "QUERY 0 1440",
            "RANK 5",
            "UNDO",
            "STATS",
            "UNDO",
            "UNDO",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "03_func_add_del",
        "functional",
        "Add, duplicate, delete and rank refresh",
        [
            "ADD t1 one 1 30 200",
            "ADD t2 two 2 40 250",
            "ADD t3 three 3 50 300",
            "ADD t2 dup 2 40 250",
            "RANK 2",
            "DEL t2",
            "QUERY 0 1440",
            "ADD t2 again 4 40 150",
            "RANK 3",
            "DEL t9",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "04_func_place_move",
        "functional",
        "Placement, overlap rejection, move and undo",
        [
            "ADD m1 job 3 60 800",
            "ADD m2 job2 4 30 500",
            "SCHED m1 600",
            "SCHED m2 620",
            "SCHED m1 700",
            "SCHED m1 700",
            "SCHED m2 640",
            "QUERY 0 1440",
            "UNDO",
            "QUERY 0 1440",
            "UNDO",
            "UNDO",
            "QUERY 0 1440",
            "QUIT",
        ],
    )
    add(
        "05_func_auto_pack",
        "functional",
        "Auto packing around a break and capacity exhaustion",
        [
            "HOURS 540 600",
            "BREAK 555 565",
            "ADD p1 x 1 20 600",
            "ADD p2 y 1 20 600",
            "ADD p3 z 1 45 560",
            "AUTO p1",
            "AUTO p2",
            "AUTO p3",
            "AUTO p1",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "06_func_rank_ties",
        "functional",
        "Score ties resolved by deadline then id",
        [
            "ADD r1 a 3 60 300",
            "ADD r2 b 3 40 280",
            "ADD r3 c 3 80 320",
            "ADD r4 d 5 10 900",
            "ADD r5 e 1 100 1000",
            "ADD r6 f 3 60 280",
            "RANK 10",
            "RANK 2",
            "QUIT",
        ],
    )
    add(
        "07_func_query_windows",
        "functional",
        "Half-open range scans at slot boundaries",
        [
            "ADD q1 a 1 10 500",
            "ADD q2 b 1 10 500",
            "ADD q3 c 1 10 500",
            "SCHED q1 500",
            "SCHED q2 510",
            "SCHED q3 520",
            "QUERY 510 520",
            "QUERY 500 511",
            "QUERY 0 0",
            "QUERY 0 1440",
            "QUERY 1000 2000",
            "QUIT",
        ],
    )
    add(
        "08_func_hours_breaks",
        "functional",
        "Window edits and break invariant rejection",
        [
            "ADD h1 a 2 60 900",
            "SCHED h1 600",
            "HOURS 600 900",
            "HOURS 610 900",
            "HOURS 500 700",
            "HOURS 500 660",
            "BREAK 620 640",
            "BREAK 630 650",
            "BREAK 640 660",
            "HOURS 500 700",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "09_func_undo_chains",
        "functional",
        "Long undo chain back to the initial configuration",
        [
            "HOURS 500 1000",
            "BREAK 700 730",
            "ADD u1 a 2 50 900",
            "ADD u2 b 3 40 800",
            "ADD u3 c 1 30 700",
            "SCHED u1 500",
            "SCHED u2 600",
            "DEL u3",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "10_func_stats_mix",
        "functional",
        "Aggregates over scheduled, pending and late tasks",
        [
            "HOURS 480 1020",
            "BREAK 720 750",
            "ADD s1 a 5 120 600",
            "ADD s2 b 2 60 700",
            "ADD s3 c 4 90 500",
            "ADD s4 d 1 30 800",
            "ADD s5 e 3 45 1000",
            "SCHED s1 480",
            "SCHED s2 600",
            "SCHED s3 660",
            "STATS",
            "DEL s2",
            "STATS",
            "QUERY 0 1440",
            "QUIT",
        ],
    )
    add(
        "11_edge_empty",
        "boundary",
        "Whitespace-only stdin terminates cleanly",
        ["", "   ", "\t", ""],
    )
    add(
        "12_edge_thresholds",
        "boundary",
        "Exact window, deadline and utilisation boundaries",
        [
            "HOURS 540 1020",
            "ADD b1 a 1 60 600",
            "SCHED b1 540",
            "ADD b2 b 1 60 659",
            "SCHED b2 600",
            "ADD b3 c 1 60 660",
            "SCHED b3 660",
            "ADD b4 d 5 1 0",
            "SCHED b4 1020",
            "ADD b5 e 5 1 999999",
            "SCHED b5 1019",
            "QUERY 540 541",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "13_edge_zero_neg_extremes",
        "boundary",
        "Invalid zero, negative and oversized numeric arguments",
        [
            "ADD z1 a 0 10 100",
            "ADD z2 a 6 10 100",
            "ADD z3 a 1 0 100",
            "ADD z4 a 1 -5 100",
            "ADD z5 a 1 10 -1",
            "ADD z6 a 1 1441 100",
            "ADD z7 a 1 10 1000001",
            "ADD z8 a 1 +10 -0",
            "ADD z9 a 2 10 000100",
            "ADD z10 a 1 10 100",
            "SCHED z10 -0",
            "SCHED z10 +540",
            "SCHED z10 999999",
            "SCHED z10 700",
            "QUERY -0 +1440",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "14_edge_single_and_ties",
        "boundary",
        "Single entity and identical pending twins",
        [
            "ADD s1 solo 3 60 300",
            "SCHED s1 700",
            "QUERY 700 701",
            "RANK 1",
            "STATS",
            "ADD s2 twin 3 60 300",
            "ADD s3 twin 3 60 300",
            "RANK 5",
            "UNDO",
            "UNDO",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "15_cf_early_exits",
        "control_flow",
        "Guard clauses reject before mutating state",
        [
            "ADD x1 a 9 10 100",
            "ADD x1 b 3 10 100",
            "ADD x2 c -1 10 100",
            "ADD x3 d 3 10 100",
            "SCHED x1 600",
            "SCHED x1 700",
            "SCHED x9 600",
            "QUERY 900 100",
            "RANK 0",
            "HOURS 1000 900",
            "BREAK 900 1000",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "16_cf_loop_continue_break",
        "control_flow",
        "Auto search skips a break and a run of booked slots",
        [
            "HOURS 540 1080",
            "BREAK 540 700",
            "ADD c1 a 1 30 1080",
            "ADD c2 b 1 40 1080",
            "ADD c3 c 1 50 1080",
            "ADD c4 d 1 60 900",
            "AUTO c1",
            "AUTO c2",
            "AUTO c3",
            "AUTO c4",
            "SCHED c1 540",
            "AUTO c2",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "17_err_syntax_args",
        "error_handling",
        "Unknown commands and wrong arities never abort the loop",
        [
            "FOO",
            "ADD",
            "ADD only 3",
            "add lower 1 10 100",
            "SCHED",
            "SCHED a 600",
            "QUERY 1",
            "QUERY 0 10 extra",
            "RANK",
            "RANK 1 2",
            "STATS 1",
            "UNDO 1",
            "DEL",
            "DEL a",
            "HOURS 5",
            "HOURS 5 10 15",
            "BREAK 1 2 3",
            "QUIT now",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "18_err_domain_recovery",
        "error_handling",
        "Domain errors followed by valid recovery commands",
        [
            "ADD d1 a 2 30 500",
            "ADD d1 b 3 30 600",
            "SCHED d9 600",
            "SCHED d1 1000",
            "SCHED d1 600",
            "QUERY 900 800",
            "RANK 5000",
            "UNDO",
            "DEL d9",
            "ADD d2 c 4 20 400",
            "AUTO d2",
            "AUTO d2",
            "HOURS 900 800",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "21_edge_break_overlap",
        "boundary",
        "Break placement versus booked slots",
        [
            "HOURS 540 780",
            "BREAK 600 660",
            "ADD n1 a 2 60 780",
            "ADD n2 b 2 200 780",
            "SCHED n1 600",
            "SCHED n1 540",
            "SCHED n2 540",
            "BREAK 700 760",
            "BREAK 700 780",
            "ADD n3 c 2 60 900",
            "AUTO n3",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "22_func_auto_deadline",
        "functional",
        "Deadline-bounded auto placement and FULL reporting",
        [
            "HOURS 600 900",
            "BREAK 660 720",
            "ADD a1 a 1 30 700",
            "ADD a2 b 1 30 750",
            "ADD a3 c 1 120 900",
            "AUTO a1",
            "AUTO a2",
            "AUTO a3",
            "STATS",
            "QUIT",
        ],
    )
    add("19_stress_scale", "stress", "600-command mixed deterministic workload", stress_scale())
    add("20_stress_adversarial_churn", "stress", "500-command churn of add/sched/del/undo", churn())
    return cases


def stress_scale():
    rnd = random.Random(2026)
    lines = ["HOURS 540 1020", "BREAK 720 750"]
    pool = []
    for i in range(60):
        tid = "g%03d" % i
        pool.append(tid)
        lines.append("ADD %s task%d %d %d %d" % (tid, i, rnd.randint(1, 5), rnd.choice([15, 20, 25, 30, 45, 60, 90]), rnd.randint(560, 1600)))
    total = 0
    while total < 540:
        pick = rnd.randrange(100)
        tid = rnd.choice(pool)
        if pick < 30:
            lines.append("SCHED %s %d" % (tid, rnd.randrange(540, 1001)))
        elif pick < 38:
            lines.append("AUTO %s" % tid)
        elif pick < 52:
            lines.append("DEL %s" % tid)
        elif pick < 66:
            extra = "g%03d" % rnd.randrange(0, 120)
            lines.append("ADD %s n%d %d %d %d" % (extra, total, rnd.randint(1, 5), rnd.choice([10, 20, 35, 50]), rnd.randint(500, 1500)))
        elif pick < 76:
            low = rnd.randrange(0, 900)
            lines.append("QUERY %d %d" % (low, low + rnd.randrange(0, 300)))
        elif pick < 84:
            lines.append("RANK %d" % rnd.randint(1, 6))
        elif pick < 92:
            lines.append("STATS")
        elif pick < 98:
            lines.append("UNDO")
        else:
            start = rnd.randrange(540, 1000)
            lines.append("BREAK %d %d" % (start, start + rnd.choice([10, 15, 30])))
        total += 1
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def churn():
    rnd = random.Random(2043)
    lines = ["HOURS 540 1020", "BREAK 700 760"]
    ids = ["k%02d" % i for i in range(8)]
    for step in range(500):
        tid = ids[rnd.randrange(len(ids))]
        pick = step % 12
        if pick < 2:
            lines.append("ADD %s job%d %d %d %d" % (tid, step, rnd.randint(1, 5), rnd.choice([20, 30, 45, 60]), rnd.randint(600, 1400)))
        elif pick < 4:
            lines.append("SCHED %s %d" % (tid, rnd.randrange(540, 1000)))
        elif pick == 4:
            lines.append("AUTO %s" % tid)
        elif pick < 7:
            lines.append("DEL %s" % tid)
        elif pick == 7 or pick == 8:
            lines.append("UNDO")
        elif pick == 9:
            low = rnd.randrange(0, 900)
            lines.append("QUERY %d %d" % (low, low + rnd.randrange(0, 200)))
        elif pick == 10:
            lines.append("RANK %d" % rnd.randint(1, 4))
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = collect()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p294_scheduleflex",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for entry in cases:
        cid = entry["id"]
        in_name = cid + ".in"
        payload = "\n".join(entry["lines"]) + "\n"
        (CASES / in_name).write_text(payload, encoding="utf-8")
        manifest["cases"].append(
            {
                "id": cid,
                "tag": entry["tag"],
                "in_file": "cases/" + in_name,
                "out_file": "cases/" + cid + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": entry["desc"],
            }
        )
    (BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
