"""Deterministic generator for the SchedulePlanner semantic test suite.

Writes tests/cases/*.in plus tests/manifest.json. Expected outputs are produced
by tests/gen_cases.py's companion command
`python3 infra/smoke_runner.py --record-oracle --project <dir>`.
"""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
MANIFEST_PATH = os.path.join(BASE, "manifest.json")
TASK_ID = "p185_scheduleplanner"

rng = random.Random(2026)

CASES = []


def add_case(cid, tag, description, lines):
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "description": description,
            "lines": lines,
        }
    )


def carrier(tid, dur, prio, deadline):
    return "ADD %s %d %d %d" % (tid, dur, prio, deadline)


def metric(tid, dur, prio, deadline):
    return "UPD %s %d %d %d" % (tid, dur, prio, deadline)


# ---------------------------------------------------------------- smoke
add_case(
    "01_smoke_basic",
    "smoke",
    "Three inserts followed by an id-sorted listing.",
    [
        "ADD alpha 30 3 120",
        "ADD beta 45 5 60",
        "ADD gamma 15 1 300",
        "LIST",
    ],
)

add_case(
    "02_smoke_workflow",
    "smoke",
    "Full mini workflow: create, plan two slots, complete, list, stats, rank.",
    [
        "ADD design 60 5 200",
        "ADD build 90 4 400",
        "PLAN design 0",
        "PLAN build 60",
        "DONE design",
        "LIST",
        "STATS",
        "RANK 2",
    ],
)


# ----------------------------------------------------------- functional
add_case(
    "03_func_create_query",
    "functional",
    "Create tasks, reject a duplicate id, then list and rank the survivors.",
    [
        "ADD roomA 40 3 500",
        "ADD roomB 25 3 500",
        "ADD roomA 10 1 10",
        "ADD roomC 80 5 20",
        "LIST",
        "RANK 3",
        "STATS",
    ],
)

add_case(
    "04_func_update_reset",
    "functional",
    "Updating a planned task resets it to pending with no interval.",
    [
        "ADD sprint 120 4 800",
        "PLAN sprint 100",
        "STATS",
        "UPD sprint 60 5 150",
        "LIST",
        "PLAN sprint 100",
        "STATS",
    ],
)

add_case(
    "05_func_delete_lookup",
    "functional",
    "Delete removes the row, a second delete reports NO_ID, undo restores it.",
    [
        "ADD a1 10 2 40",
        "ADD b2 20 3 80",
        "ADD c3 30 4 120",
        "DEL b2",
        "LIST",
        "DEL b2",
        "UNDO",
        "LIST",
        "RANK 4",
    ],
)

add_case(
    "06_func_plan_conflict",
    "functional",
    "Half-open intervals: touching slots are legal, every overlap is refused.",
    [
        "ADD first 30 3 100",
        "ADD second 30 3 100",
        "ADD third 60 3 100",
        "PLAN first 0",
        "PLAN second 30",
        "PLAN third 40",
        "PLAN third 59",
        "PLAN third 60",
        "PLAN first 500",
        "LIST",
        "STATS",
    ],
)

add_case(
    "07_func_complete_state",
    "functional",
    "DONE requires a planned status; progress only advances on legal completion.",
    [
        "ADD jobX 25 1 10",
        "DONE jobX",
        "PLAN jobX 0",
        "DONE jobX",
        "DONE jobX",
        "PLAN jobX 100",
        "LIST",
        "RANK 2",
    ],
)

add_case(
    "08_func_rank_tiebreak",
    "functional",
    "Equal scores fall back to prio, deadline and finally the identifier.",
    [
        "ADD tie_a 50 3 100",
        "ADD tie_b 50 3 100",
        "ADD tie_c 50 3 100",
        "ADD prio5 50 5 100",
        "ADD prio4 50 4 100",
        "ADD early 50 3 20",
        "RANK 6",
    ],
)

add_case(
    "09_func_undo_chain",
    "functional",
    "Three inserts undone in LIFO order, then an empty stack reports NO_UNDO.",
    [
        "ADD u1 10 1 10",
        "ADD u2 20 2 20",
        "ADD u3 30 3 30",
        "LIST",
        "UNDO",
        "LIST",
        "UNDO",
        "UNDO",
        "LIST",
        "UNDO",
        "STATS",
    ],
)

add_case(
    "10_func_stats_report",
    "functional",
    "Aggregates across pending, planned and done rows with a known utilisation.",
    [
        "ADD s1 10 3 100",
        "ADD s2 20 2 200",
        "ADD s3 30 1 300",
        "ADD s4 40 5 400",
        "ADD s5 50 4 500",
        "PLAN s2 0",
        "PLAN s4 60",
        "DONE s2",
        "STATS",
        "LIST",
    ],
)

add_case(
    "11_func_replan_chain",
    "functional",
    "Re-planning frees the old interval, and undo replays the earlier slot.",
    [
        "ADD move 40 2 300",
        "PLAN move 0",
        "ADD block 40 2 300",
        "PLAN block 40",
        "PLAN move 80",
        "LIST",
        "PLAN block 100",
        "UNDO",
        "LIST",
        "STATS",
    ],
)

add_case(
    "12_func_mixed_session",
    "functional",
    "Long mixed session combining every command at least twice.",
    [
        "ADD m1 15 5 90",
        "ADD m2 45 3 200",
        "ADD m3 25 1 700",
        "PLAN m1 0",
        "PLAN m2 15",
        "DONE m1",
        "RANK 3",
        "STATS",
        metric("m3", 35, 4, 40),
        "PLAN m3 200",
        "DEL m2",
        "UNDO",
        "LIST",
        "RANK 1",
        "STATS",
    ],
)


# ------------------------------------------------------------- boundary
add_case(
    "13_edge_empty",
    "boundary",
    "Whitespace-only input and an empty store: zero rows, zero statistics.",
    [
        "   ",
        "",
        "\t\t",
        "LIST",
        "RANK 5",
        "STATS",
        "   ",
        "QUIT",
    ],
)

add_case(
    "14_edge_thresholds",
    "boundary",
    "Every documented limit accepted exactly at the edge and rejected one past it.",
    [
        carrier("lo", 1, 1, 0),
        carrier("hi", 10000, 5, 1000000),
        "PLAN lo 0",
        "PLAN hi 1",
        carrier("bad_lo_dur", 0, 3, 10),
        carrier("bad_hi_dur", 10001, 3, 10),
        carrier("bad_lo_prio", 10, 0, 10),
        carrier("bad_hi_prio", 10, 6, 10),
        carrier("bad_dead", 10, 3, 1000001),
        "PLAN lo -1",
        "LIST",
        "RANK 9",
        "STATS",
    ],
)

add_case(
    "15_edge_zero_neg_extremes",
    "boundary",
    "Zero, negative zero and deeply negative integers across every field.",
    [
        "ADD z0 -0 0 -0",
        "ADD z1 5 3 -0",
        "PLAN z1 -0",
        metric("z1", -5, 3, 7),
        carrier("neg", -1, -1, -1),
        "PLAN z1 -1",
        "PLAN z1 -1000000",
        carrier("huge", 999999999999999999999999, 3, 5),
        carrier("huge2", 5, 3, 999999999999999999999999),
        "RANK 1000",
        "LIST",
        "STATS",
    ],
)

add_case(
    "16_edge_single_and_ties",
    "boundary",
    "A one-row store plus many exact score ties resolved by identifier order.",
    [
        "ADD solo 1 1 0",
        "PLAN solo 0",
        "STATS",
        "DONE solo",
        "STATS",
        "ADD t1 100 2 300",
        "ADD t2 100 2 300",
        "ADD t3 100 2 300",
        "ADD t4 100 2 300",
        "RANK 1000",
        "UNDO",
        "RANK 4",
        "LIST",
    ],
)

add_case(
    "17_edge_horizon_bounds",
    "boundary",
    "Planning at the horizon, zero-length adjacency after a maximum slot.",
    [
        "ADD late 1 5 1000000",
        "ADD later 1 4 1000000",
        "PLAN late 1000000",
        "PLAN later 999999",
        "PLAN later 1000001",
        "ADD tiny 2 3 0",
        "PLAN tiny 1000000",
        "PLAN tiny 1000001",
        "LIST",
        "STATS",
    ],
)


# --------------------------------------------------------- control flow
add_case(
    "18_cf_early_exits",
    "control_flow",
    "Malformed QUIT keeps the loop alive, unknown words exit each branch, EOF ends.",
    [
        "ADD e1 10 1 10",
        "QUIT extra",
        "NOPE",
        "",
        "LIST",
        "quit",
        "RANK 1",
        "QUIT",
        "ADD never_reached 1 1 1",
        "LIST",
    ],
)

add_case(
    "19_cf_loop_continue_break",
    "control_flow",
    "Blank lines, tabs and repeated add/delete cycles exercise skip and stop paths.",
    [
        "",
        "   ADD c1   12   2   30   ",
        "\tADD\tc2\t24\t4\t60",
        "",
        "DEL c1",
        "DEL c1",
        "ADD c1 13 2 31",
        "DEL c1",
        "DEL c2",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST",
        "STATS",
        "",
        "QUIT",
    ],
)

add_case(
    "20_cf_alternating_guards",
    "control_flow",
    "Alternating legal and illegal plans walk every guard branch in PLAN and DONE.",
    [
        "ADD g1 30 5 10",
        "ADD g2 30 4 20",
        "ADD g3 30 3 30",
        "PLAN g1 0",
        "PLAN g1 0",
        "PLAN g2 10",
        "PLAN g2 30",
        "DONE g2",
        "DONE g2",
        "DONE g1",
        "PLAN g1 90",
        "DONE g1",
        "DONE g3",
        "PLAN g3 60",
        "RANK 3",
        "STATS",
        "LIST",
    ],
)


# -------------------------------------------------------- error handling
add_case(
    "21_err_syntax_args",
    "error_handling",
    "Arity, type and range mistakes for every arity-bearing command word.",
    [
        "ADD",
        "ADD only",
        "ADD a 1",
        "ADD a 1 2",
        "ADD a 1 2 3 4",
        "ADD a x 2 3",
        "ADD a 1 y 3",
        "ADD a 1 2 z",
        "ADD -bad 1 2 3",
        "ADD bad! 1 2 3",
        "UPD",
        "UPD ghost 1 2 3",
        "DEL",
        "DEL ghost",
        "PLAN",
        "PLAN a",
        "PLAN a b",
        "PLAN ghost 0",
        "RANK",
        "RANK 0",
        "RANK -3",
        "RANK x",
        "RANK 1001",
        "STATS 1",
        "UNDO 1",
        "LIST 1",
        "QUIT 1",
        "ADD ok 5 3 55",
        "LIST",
        "STATS",
    ],
)

add_case(
    "22_err_domain_recovery",
    "error_handling",
    "Domain failures (DUP_ID, NO_ID, STATE, CONFLICT) each followed by recovery.",
    [
        "ADD r1 20 3 50",
        "ADD r1 30 4 60",
        "PLAN r1 0",
        "DONE r1",
        "PLAN r1 10",
        "DONE r1",
        "ADD r2 20 2 70",
        "PLAN r2 15",
        "DEL r2",
        "PLAN r2 0",
        "UNDO",
        "UNDO",
        "LIST",
        "UPD r1 40 5 90",
        "PLAN r1 0",
        "DONE r1",
        "STATS",
        "DEL r1",
        "DEL r1",
        "UNDO",
        "RANK 2",
        "STATS",
    ],
)


# ---------------------------------------------------------------- stress
def stress_scale():
    lines = []
    for i in range(100):
        lines.append(
            carrier(
                "t%03d" % i,
                15 + (i * 7) % 120,
                1 + i % 5,
                (i * 13) % 900,
            )
        )
    for round_no in range(420):
        idx = (round_no * 37) % 100
        tid = "t%03d" % idx
        mode = round_no % 6
        if mode == 0:
            lines.append("PLAN %s %d" % (tid, 5000 + idx * 200))
        elif mode == 1:
            lines.append("DONE %s" % tid)
        elif mode == 2:
            lines.append("RANK %d" % (1 + round_no % 9))
        elif mode == 3:
            lines.append("STATS")
        elif mode == 4:
            lines.append(metric(tid, 20 + idx, 1 + idx % 5, idx * 3))
        else:
            lines.append("UNDO")
    lines.append("LIST")
    return lines


def stress_churn():
    lines = []
    for i in range(60):
        lines.append(carrier("c%02d" % i, 10 + i, 1 + i % 5, 100 + i))
    for round_no in range(200):
        idx = (round_no * 11) % 60
        tid = "c%02d" % idx
        mode = round_no % 7
        if mode == 0:
            lines.append("DEL %s" % tid)
        elif mode == 1:
            lines.append("UNDO")
        elif mode == 2:
            lines.append("PLAN %s %d" % (tid, 2000 + idx * 50))
        elif mode == 3:
            lines.append("DONE %s" % tid)
        elif mode == 4:
            lines.append("UPD %s %d %d %d" % (tid, 12 + idx, 1 + (idx + 2) % 5, 300 + idx))
        elif mode == 5:
            lines.append("RANK %d" % (2 + round_no % 7))
        else:
            lines.append("STATS")
    lines.append("LIST")
    return lines


add_case(
    "23_stress_scale",
    "stress",
    "521 commands: 100 inserts plus 420 interleaved plan/done/rank/stats/update/undo.",
    stress_scale(),
)

add_case(
    "24_stress_adversarial_churn",
    "stress",
    "261 commands of adversarial churn mixing deletes, undos, re-plans and updates.",
    stress_churn(),
)


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        name = case["id"] + ".in"
        path = os.path.join(CASES_DIR, name)
        text = "\n".join(case["lines"]) + "\n"
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest_cases.append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": "cases/" + name,
                "out_file": "cases/" + case["id"] + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": case["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(MANIFEST_PATH, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases (rng seed %d)" % (len(CASES), 2026))


if __name__ == "__main__":
    main()
