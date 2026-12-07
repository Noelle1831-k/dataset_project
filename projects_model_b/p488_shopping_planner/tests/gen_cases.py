#!/usr/bin/env python3
"""Generate 20 deterministic Model-B protocol cases and the manifest."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)


def write_case(cases, case_id, tag, lines, description):
    """Write one .in file and register its manifest entry."""
    rel_in = "cases/{}.in".format(case_id)
    rel_out = "cases/{}.out".format(case_id)
    text = "\n".join(lines)
    if text:
        text += "\n"
    (BASE / rel_in).write_text(text, encoding="utf-8")
    cases.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": rel_in,
            "out_file": rel_out,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def add_line(item_id, name, cat, qty, cents, priority):
    return "ADD id={} name={} cat={} qty={} cents={} priority={}".format(
        item_id, name, cat, qty, cents, priority
    )


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = []
    write_case(
        cases, "01_smoke_basic", "smoke",
        [
            add_line("MILK", "milk", "dairy", 2, 350, 70),
            add_line("BREAD", "bread", "bakery", 1, 220, 40),
            "FILTER cat=dairy",
            "REPORT",
            "EXIT",
        ],
        "Add two items and inspect a category report.",
    )
    write_case(
        cases, "02_smoke_workflow", "smoke",
        [
            add_line("A1", "soap", "home", 3, 150, 55),
            add_line("A2", "tea", "grocery", 2, 480, 80),
            "UPDATE id=A1 qty=4 priority=60",
            "PLAN budget=1000",
            "ROLLBACK steps=2",
            "REPORT",
            "QUIT",
        ],
        "Create, update, plan, then rewind two snapshots.",
    )

    func = []
    func += [
        add_line("F1", "apple", "fruit", 4, 25, 30),
        add_line("F2", "beef", "meat", 1, 900, 90),
        "UPDATE id=F1 qty=6 cents=20",
        "UPDATE id=F1 priority=35",
        "FILTER cat=fruit",
        "REPORT",
        "EXIT",
    ]
    write_case(cases, "03_func_add_update", "functional", func,
               "Partial updates preserve untouched fields.")
    func = [
        add_line("R1", "rice", "grocery", 2, 400, 50),
        add_line("R2", "rubber", "home", 1, 300, 20),
        add_line("R3", "rose", "garden", 5, 120, 60),
        "REMOVE id=R2",
        "FILTER cat=grocery",
        "FILTER minp=50",
        "ROLLBACK steps=1",
        "REPORT",
    ]
    write_case(cases, "04_func_remove_filter", "functional", func,
               "Removal, inclusive filters, and a one-step undo.")
    func = [
        add_line("P1", "bulk", "grocery", 10, 500, 40),
        add_line("P2", "small", "grocery", 1, 100, 90),
        add_line("P3", "free", "misc", 2, 0, 25),
        add_line("P4", "mid", "grocery", 3, 250, 70),
        "PLAN budget=600",
        "PLAN budget=100",
        "PLAN budget=0",
    ]
    write_case(cases, "05_func_plan_budget", "functional", func,
               "Efficiency ranking under three budget levels.")
    func = [
        add_line("Q1", "jam", "pantry", 2, 300, 10),
        add_line("Q2", "juice", "pantry", 3, 200, 40),
        add_line("Q3", "toy", "kids", 1, 100, 40),
        add_line("Q4", "tape", "home", 4, 50, 90),
        "FILTER cat=pantry minp=10 maxp=40",
        "FILTER minp=41 maxp=100",
        "FILTER cat=missing",
    ]
    write_case(cases, "06_func_filter_bands", "functional", func,
               "Category and inclusive priority-band branches.")
    func = [
        add_line("S1", "salt", "pantry", 1, 80, 20),
        add_line("S2", "silk", "cloth", 2, 700, 100),
        add_line("S3", "soup", "pantry", 3, 150, 55),
        add_line("S4", "soda", "drink", 1, 90, 55),
        "REPORT",
        "FILTER minp=55",
    ]
    write_case(cases, "07_func_report_stats", "functional", func,
               "Average, lower median, and top-value ties.")
    func = [
        add_line("C1", "one", "x", 1, 100, 10),
        add_line("C2", "two", "x", 1, 200, 20),
        add_line("C3", "three", "x", 1, 300, 30),
        "ROLLBACK steps=1",
        "UPDATE id=C2 priority=99",
        "ROLLBACK steps=2",
        "ROLLBACK steps=5",
        "REPORT",
    ]
    write_case(cases, "08_func_rollback_chain", "functional", func,
               "Nested snapshots and over-long rollback clamps to root.")
    func = [
        add_line("X1", "xray", "tech", 2, 40, 10),
        add_line("X2", "xmas", "party", 1, 500, 15),
        "PLAN budget=80",
        "UPDATE id=X1 qty=3",
        "REMOVE id=X2",
        "ROLLBACK steps=2",
        "FILTER cat=party",
        "REPORT",
    ]
    write_case(cases, "09_func_cross_state", "functional", func,
               "Plans and reports observe restored cross-command state.")
    func = [
        add_line("T1", "aaa", "same", 1, 100, 50),
        add_line("T2", "bbb", "same", 2, 50, 50),
        add_line("T3", "ccc", "same", 1, 60, 50),
        "FILTER minp=50",
        "REPORT",
        "PLAN budget=200",
    ]
    write_case(cases, "10_func_tie_order", "functional", func,
               "Id-based tie breaks in filters, report, and plan.")

    write_case(
        cases, "11_edge_empty", "boundary",
        ["", "   ", "REPORT", "FILTER", "PLAN budget=0", "ROLLBACK", "EXIT"],
        "Empty state, blank lines, and empty rollback history.",
    )
    write_case(
        cases, "12_edge_thresholds", "boundary",
        [
            add_line("E0", "zero", "band", 1, 10, 0),
            add_line("E1", "ten", "band", 1, 10, 10),
            add_line("E2", "fifty", "band", 1, 10, 50),
            add_line("E3", "hundred", "band", 1, 10, 100),
            "FILTER minp=0 maxp=0",
            "FILTER minp=10 maxp=10",
            "FILTER minp=50 maxp=50",
            "FILTER minp=100 maxp=100",
            "FILTER minp=51 maxp=99",
        ],
        "Exact inclusive priority boundaries and an empty band.",
    )
    write_case(
        cases, "13_edge_zero_neg_extremes", "boundary",
        [
            add_line("Z1", "free", "zero", 1, 0, 0),
            "ADD id=BAD qty=-1",
            "ADD id=BAD2 name=x cat=y qty=0 cents=0 priority=0",
            "ADD id=BAD3 name=x cat=y qty=999 cents=99999 priority=100",
            "UPDATE id=BAD3 qty=-5",
            "PLAN budget=-1",
            "PLAN budget=1000000",
            "REPORT",
        ],
        "Zero values, negative arguments, and maxima.",
    )
    write_case(
        cases, "14_edge_single_and_ties", "boundary",
        [
            add_line("ONLY", "solo", "one", 1, 99999, 1),
            "FILTER",
            "REPORT",
            "PLAN budget=99999",
            add_line("TIE1", "t1", "one", 1, 1, 1),
            add_line("TIE2", "t2", "one", 1, 1, 1),
            "PLAN budget=2",
            "FILTER minp=1 maxp=1",
        ],
        "Single item then equal-score tie handling.",
    )

    write_case(
        cases, "15_cf_early_exits", "control_flow",
        [
            add_line("G1", "gate", "flow", 1, 50, 5),
            "EXIT",
            add_line("NEVER", "dead", "flow", 1, 90, 90),
            "REPORT",
        ],
        "EXIT short-circuits all following lines.",
    )
    write_case(
        cases, "16_cf_loop_continue_break", "control_flow",
        [
            add_line("L1", "alpha", "keep", 1, 10, 1),
            add_line("L2", "beta", "skip", 1, 20, 80),
            add_line("L3", "gamma", "keep", 1, 30, 50),
            add_line("L4", "delta", "skip", 1, 40, 20),
            "FILTER cat=keep minp=0 maxp=100",
            "FILTER cat=skip minp=0 maxp=49",
            "PLAN budget=30",
            "",
            "REPORT",
        ],
        "Predicate continue branches and early loop termination.",
    )

    write_case(
        cases, "17_err_syntax_args", "error_handling",
        [
            "NOPE",
            "ADD",
            "ADD id=1 name=n cat=c qty=x cents=1 priority=1",
            "ADD id=1 name=n cat=c qty=1 cents=1 priority=1 extra=2",
            "ADD id=1 name=n cat=c qty=1 qty=2 cents=1 priority=1",
            "ADD =n cat=c qty=1 cents=1 priority=1",
            "REPORT now",
            add_line("OK1", "ok", "valid", 1, 10, 10),
        ],
        "Malformed syntax followed by a valid recovery.",
    )
    write_case(
        cases, "18_err_domain_recovery", "error_handling",
        [
            "ROLLBACK",
            "UPDATE id=MISSING qty=2",
            "REMOVE id=MISSING",
            "ADD id=D1 name=d cat=c qty=1 cents=0 priority=0",
            "ADD id=D1 name=d cat=c qty=1 cents=0 priority=0",
            "UPDATE id=D1 cents=-2",
            "FILTER minp=90 maxp=10",
            "PLAN budget=9000000",
            "UPDATE id=D1 qty=2",
            "FILTER",
            "ROLLBACK steps=1",
            "REPORT",
        ],
        "Domain, duplicate, and range errors do not break recovery.",
    )

    stress = []
    for index in range(280):
        stress.append(add_line(
            "IT{:03d}".format(index),
            "name{}".format(index),
            ["fresh", "pantry", "home", "tech"][index % 4],
            1 + (index % 20),
            (index * 37) % 900,
            (index * 13) % 101,
        ))
    for index in range(140):
        ident = "IT{:03d}".format(index * 2)
        stress.append("UPDATE id={} qty={} priority={}".format(
            ident, 1 + ((index + 3) % 30), (index * 17) % 101
        ))
    for index in range(60):
        ident = "IT{:03d}".format(index * 2 + 1)
        stress.append("REMOVE id={}".format(ident))
    for index in range(40):
        stress.append("PLAN budget={}".format((index * 431) % 5000))
        stress.append("FILTER cat={} minp={}".format(
            ["fresh", "pantry", "home", "tech"][index % 4], index % 60
        ))
    for index in range(40):
        stress.append("REPORT")
        stress.append("ROLLBACK steps={}".format(1 + index % 4))
    stress.append("REPORT")
    stress.append("EXIT")
    write_case(cases, "19_stress_scale", "stress", stress,
               "Deterministic 600+ command scale exercise.")

    churn = []
    for cycle in range(55):
        ident = "C{:03d}".format(cycle % 12)
        if cycle < 12:
            churn.append(add_line(ident, "part{}".format(cycle), "churn",
                                  1 + cycle % 5, 50 + cycle, cycle % 101))
        elif cycle % 5 == 0:
            churn.append("REMOVE id={}".format(ident))
        elif cycle % 5 == 1:
            churn.append("UPDATE id={} qty={} priority={}".format(
                ident, 1 + (cycle * 3) % 12, (cycle * 7) % 101
            ))
        elif cycle % 5 == 2:
            churn.append("ROLLBACK steps={}".format(1 + cycle % 3))
        elif cycle % 5 == 3:
            churn.append("PLAN budget={}".format((cycle * 97) % 1200))
        else:
            churn.append("FILTER cat=churn minp={}".format(cycle % 50))
        if cycle % 7 == 0:
            churn.append("REPORT")
    churn += ["ROLLBACK steps=8", "REPORT", "FILTER", "QUIT"]
    write_case(cases, "20_stress_adversarial_churn", "stress", churn,
               "Interleaved create/update/remove/rollback/query cycles.")

    manifest = {
        "schema_version": "2.0",
        "task_id": "p488_shopping_planner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
