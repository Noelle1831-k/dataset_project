"""Deterministic generator for the TimeMaster semantic-preservation suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(ROOT, "cases")
RNG = random.Random(2026)

CASES = []


def emit(cid, tag, desc, lines):
    """Write one .in file and register its manifest entry."""
    os.makedirs(CASE_DIR, exist_ok=True)
    path = os.path.join(CASE_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + ("\n" if lines else ""))
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def smoke_cases():
    emit("01_smoke_basic", "smoke", "INIT plus a single ADD and LIST round-trip", [
        "INIT 90",
        "ADD alpha 3 45 4 work",
        "REPORT LIST *",
        "REPORT STATE",
    ])
    emit("02_smoke_workflow", "smoke", "Add three tasks, step a day, read the state", [
        "INIT 120",
        "ADD t1 5 60 2 work",
        "ADD t2 2 30 3 home",
        "ADD t3 4 45 5 study",
        "STEP 1",
        "REPORT STATE",
        "REPORT STATS",
        "QUIT",
    ])


def functional_cases():
    emit("03_func_add_list", "functional", "Distinct tags, wildcard and tag filters, empty filter result", [
        "INIT 240",
        "ADD k1 5 30 3 work",
        "ADD k2 2 15 3 home",
        "ADD k3 4 50 9 work",
        "ADD k4 1 10 9 hobby",
        "REPORT LIST *",
        "REPORT LIST work",
        "REPORT LIST none",
        "REPORT LIST hobby",
    ])
    emit("04_func_update_del", "functional", "Update fields, delete middle task, verify both indexes", [
        "INIT 100",
        "ADD u1 1 20 7 work",
        "ADD u2 3 40 7 work",
        "ADD u3 5 60 7 home",
        "UPDATE u1 5 25 12",
        "REPORT LIST *",
        "DEL u2",
        "REPORT LIST *",
        "REPORT STATS",
    ])
    emit("05_func_step_schedule", "functional", "Greedy scheduler order: priority, remaining, id", [
        "INIT 100",
        "ADD s1 4 40 4 w",
        "ADD s2 5 20 4 w",
        "ADD s3 5 30 4 w",
        "ADD s4 3 50 4 w",
        "STEP 1",
        "REPORT LIST *",
        "STEP 1",
        "REPORT STATE",
    ])
    emit("06_func_overdue_penalty", "functional", "Deadline miss applies -300 and locks the task", [
        "INIT 40",
        "ADD o1 2 10 1 w",
        "ADD o2 2 70 5 w",
        "STEP 1",
        "REPORT STATS",
        "STEP 3",
        "REPORT LIST *",
        "REPORT STATE",
    ])
    emit("07_func_undo_chain", "functional", "Nested undo across ADD, UPDATE, DEL and STEP", [
        "INIT 80",
        "ADD h1 4 20 3 w",
        "ADD h2 2 30 3 w",
        "STEP 1",
        "UPDATE h1 5 10 6",
        "DEL h2",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "REPORT STATE",
        "UNDO",
        "UNDO",
        "UNDO",
    ])
    emit("08_func_rank_ties", "functional", "RANK with equal priority and equal remaining ids", [
        "INIT 200",
        "ADD r9 3 20 5 w",
        "ADD r1 3 20 5 w",
        "ADD r5 5 20 5 w",
        "ADD r2 5 10 5 w",
        "ADD r7 1 10 5 w",
        "REPORT RANK 5",
        "REPORT RANK 2",
        "REPORT RANK 9",
    ])
    emit("09_func_stats_tags", "functional", "Tag aggregation ordering and integer mean priority", [
        "INIT 300",
        "ADD a1 5 10 2 work",
        "ADD a2 1 20 2 work",
        "ADD b1 3 30 2 home",
        "ADD c1 2 40 2 home",
        "ADD d1 4 50 2 home",
        "ADD e1 5 60 2 gym",
        "REPORT TAGS",
        "REPORT STATS",
    ])
    emit("10_func_cross_state", "functional", "Revive a done task, replay it, then undo twice", [
        "INIT 60",
        "ADD x1 5 60 2 w",
        "ADD x2 3 90 6 w",
        "STEP 1",
        "REPORT STATS",
        "REPORT LIST *",
        "UPDATE x1 2 15 9",
        "STEP 2",
        "REPORT STATE",
        "UNDO",
        "REPORT STATE",
    ])
    emit("21_func_revive_missed", "functional", "Missed task revived by UPDATE and rescheduled", [
        "INIT 30",
        "ADD m1 1 50 1 w",
        "ADD m2 3 30 2 w",
        "STEP 2",
        "REPORT STATS",
        "UPDATE m1 4 20 9",
        "REPORT STATS",
        "STEP 1",
        "REPORT LIST *",
    ])
    emit("22_func_capacity_pressure", "functional", "Many tiny tasks drain capacity exactly", [
        "INIT 60",
        "ADD z1 5 10 2 w",
        "ADD z2 5 10 2 w",
        "ADD z3 5 10 2 w",
        "ADD z4 5 10 2 w",
        "ADD z5 5 10 2 w",
        "ADD z6 5 10 2 w",
        "ADD z7 5 10 2 w",
        "STEP 1",
        "REPORT STATE",
        "STEP 1",
        "REPORT STATS",
        "REPORT TAGS",
    ])


def boundary_cases():
    emit("11_edge_empty", "boundary", "Blank and whitespace-only input yields no output", [
        "",
        "   ",
        "\t",
        "",
    ])
    emit("12_edge_thresholds", "boundary", "Exact bounds accepted, one-past bounds rejected", [
        "INIT 1",
        "ADD e1 1 1 1 t",
        "ADD e2 5 1440 365 t",
        "ADD e3 0 1 1 t",
        "ADD e4 6 1 1 t",
        "ADD e5 1 0 1 t",
        "ADD e6 1 1441 1 t",
        "ADD e7 1 1 0 t",
        "ADD e8 1 1 366 t",
        "REPORT RANK 1000",
        "INIT 1440",
        "ADD e9 5 1440 365 t",
        "STEP 1",
        "STEP 365",
        "REPORT STATE",
    ])
    emit("13_edge_zero_neg_extremes", "boundary", "Zero, negatives, huge magnitudes and signed tokens", [
        "INIT 0",
        "INIT -1",
        "INIT 1441",
        "INIT 999999999",
        "INIT 00120",
        "ADD q1 0 0 0 t",
        "ADD q2 -1 -5 -9 t",
        "ADD q3 5 10 3 t",
        "ADD q4 0005 0010 0003 t",
        "ADD q5 +5 +10 +3 t",
        "ADD q6 999999999 10 3 t",
        "REPORT LIST *",
        "STEP 0",
        "STEP -2",
        "STEP 999999999",
        "UNDO",
    ])
    emit("14_edge_single_and_ties", "boundary", "One task, then seven identical key tuples", [
        "INIT 15",
        "ADD only 3 15 1 w",
        "STEP 1",
        "REPORT STATS",
        "UNDO",
        "DEL only",
        "ADD tie7 3 15 4 w",
        "ADD tie6 3 15 4 w",
        "ADD tie5 3 15 4 w",
        "ADD tie4 3 15 4 w",
        "ADD tie3 3 15 4 w",
        "ADD tie2 3 15 4 w",
        "ADD tie1 3 15 4 w",
        "REPORT RANK 7",
        "STEP 1",
        "REPORT LIST *",
    ])


def control_flow_cases():
    emit("15_cf_early_exits", "control_flow", "QUIT terminates the loop; trailing commands are ignored", [
        "INIT 60",
        "ADD q1 2 10 3 m",
        "QUIT",
        "ADD q2 1 5 2 m",
        "REPORT LIST *",
        "STEP 9",
    ])
    emit("16_cf_loop_continue_break", "control_flow", "Exact capacity drain followed by alternating recovery", [
        "INIT 25",
        "ADD c1 5 10 2 w",
        "ADD c2 5 10 2 w",
        "ADD c3 5 5 2 w",
        "STEP 1",
        "ADD bad 6 10 2 w",
        "REPORT STATE",
        "ADD c4 1 10 3 w",
        "DEL missing",
        "STEP 1",
        "STEP 1",
        "REPORT TAGS",
        "REPORT STATS",
    ])


def error_cases():
    emit("17_err_syntax_args", "error_handling", "Unknown verbs, wrong arity, bad report modes", [
        "INIT 50",
        "BOGUS",
        "ADD",
        "ADD only_id",
        "ADD a1 3 10 2",
        "ADD a1 3 10 2 w extra",
        "UPDATE a1 3 10",
        "DEL",
        "DEL a1 b1",
        "STEP",
        "STEP 1 2",
        "UNDO now",
        "REPORT",
        "REPORT NOPE",
        "REPORT LIST",
        "REPORT LIST * extra",
        "REPORT RANK",
        "REPORT RANK abc",
        "REPORT STATS extra",
        "REPORT STATE extra",
    ])
    emit("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery commands", [
        "INIT 75",
        "ADD g1 3 20 2 w",
        "ADD g1 4 20 2 w",
        "UPDATE gx 3 10 2",
        "DEL gx",
        "UNDO",
        "ADD g2 2 25 2 h",
        "STEP 2",
        "ADD g3 1 10 5 x",
        "STEP abc",
        "REPORT RANK -3",
        "REPORT LIST bad tag",
        "REPORT STATS",
        "UNDO",
        "REPORT LIST *",
        "QUIT",
    ])


def stress_cases():
    lines = ["INIT 240"]
    ids = []
    for i in range(700):
        pick = RNG.randint(0, 99)
        if pick < 62:
            tid = "s%d" % RNG.randint(1, 90)
            tag = RNG.choice(["work", "home", "study", "gym"])
            lines.append("ADD %s %d %d %d %s" % (
                tid, RNG.randint(1, 5), RNG.randint(1, 200),
                RNG.randint(1, 40), tag))
            ids.append(tid)
        elif pick < 71 and ids:
            lines.append("UPDATE %s %d %d %d" % (
                RNG.choice(ids), RNG.randint(1, 5), RNG.randint(1, 200),
                RNG.randint(1, 40)))
        elif pick < 78 and ids:
            lines.append("DEL %s" % RNG.choice(ids))
        elif pick < 84:
            lines.append("STEP %d" % RNG.randint(1, 5))
        elif pick < 90:
            lines.append("UNDO")
        elif pick < 94:
            lines.append("REPORT RANK %d" % RNG.randint(1, 12))
        elif pick < 97:
            lines.append("REPORT LIST %s" % RNG.choice(["*", "work", "home"]))
        else:
            lines.append("REPORT STATS")
    lines.append("REPORT STATE")
    lines.append("REPORT TAGS")
    emit("19_stress_scale", "stress", "700 deterministic mixed operations over 90 identities", lines)

    churn = ["INIT 300"]
    churn_ids = ["c%d" % i for i in range(1, 26)]
    for i in range(620):
        pick = RNG.randint(0, 99)
        tid = RNG.choice(churn_ids)
        if pick < 30:
            churn.append("ADD %s %d %d %d %s" % (
                tid, RNG.randint(1, 5), RNG.randint(1, 120),
                RNG.randint(1, 25), RNG.choice(["work", "home", "study"])))
        elif pick < 45:
            churn.append("UPDATE %s %d %d %d" % (
                tid, RNG.randint(1, 5), RNG.randint(1, 120), RNG.randint(1, 25)))
        elif pick < 58:
            churn.append("DEL %s" % tid)
        elif pick < 72:
            churn.append("UNDO")
        elif pick < 82:
            churn.append("STEP %d" % RNG.randint(1, 3))
        elif pick < 92:
            churn.append("REPORT LIST %s" % RNG.choice(["*", "study", "ghost"]))
        else:
            churn.append("REPORT RANK %d" % RNG.randint(1, 30))
    churn.append("REPORT STATS")
    churn.append("REPORT TAGS")
    churn.append("REPORT STATE")
    emit("20_stress_adversarial_churn", "stress", "620 interleaved add/update/del/undo/query cycles", churn)


def main():
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p269_timemaster",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
