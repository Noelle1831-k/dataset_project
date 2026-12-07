#!/usr/bin/env python3
"""Generate deterministic protocol cases and the manifest (seed 7777)."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)
TASK_ID = "p278_profit_margin_analyzer"
RECORDS = []


def add_case(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    RECORDS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", "Register, inspect, and rank two products.",
          ["REGISTER id=widget revenue=250000 cost=150000",
           "REGISTER id=gadget revenue=400000 cost=250000",
           "REPORT id=widget",
           "LEADERBOARD top=2",
           "EXIT"])

add_case("02_smoke_workflow", "smoke", "End-to-end create, update, filter, undo, report.",
          ["REGISTER id=alpha revenue=100000 cost=70000",
           "REGISTER id=beta revenue=100000 cost=95000",
           "UPDATE id=alpha cost=60000",
           "FILTER min_bps=3000 sort=margin order=desc",
           "ROLLBACK steps=1",
           "REPORT",
           "EXIT"])

add_case("03_func_register", "functional", "Creation variants, zero amounts, and duplicate rejection.",
          ["REGISTER id=P-1 revenue=0 cost=0",
           "REGISTER cost=45000 revenue=90000 id=P_2",
           "REGISTER id=loss revenue=250000 cost=300000",
           "REGISTER id=P-1 revenue=10 cost=2",
           "REGISTER id=ledger revenue=100000000 cost=0",
           "REPORT",
           "EXIT"])

add_case("04_func_update", "functional", "Partial and full updates including zero crossings.",
          ["REGISTER id=a revenue=100000 cost=60000",
           "REGISTER id=b revenue=50000 cost=45000",
           "REGISTER id=c revenue=0 cost=0",
           "UPDATE id=a revenue=120000",
           "UPDATE id=b cost=20000",
           "UPDATE id=c revenue=30000 cost=10000",
           "UPDATE id=a cost=90000 revenue=110000",
           "REPORT id=a",
           "FILTER sort=profit order=desc limit=5",
           "EXIT"])

add_case("05_func_remove", "functional", "Deletion changes aggregates and ranking membership.",
          ["REGISTER id=keep revenue=80000 cost=50000",
           "REGISTER id=drop1 revenue=20000 cost=19000",
           "REGISTER id=drop2 revenue=30000 cost=31000",
           "REGISTER id=tail revenue=60000 cost=30000",
           "REMOVE id=drop1",
           "REMOVE id=does_not_exist",
           "REMOVE id=drop2",
           "LEADERBOARD top=5 metric=profit",
           "REPORT",
           "EXIT"])

add_case("06_func_rollback", "functional", "Long rollback chain, empty undo, and post-undo mutation.",
          ["REGISTER id=x revenue=100000 cost=80000",
           "REGISTER id=y revenue=200000 cost=100000",
           "UPDATE id=x cost=95000",
           "REMOVE id=y",
           "ROLLBACK steps=3",
           "ROLLBACK",
           "REGISTER id=z revenue=40000 cost=10000",
           "ROLLBACK steps=3",
           "REPORT",
           "ROLLBACK steps=2",
           "REGISTER id=after revenue=90000 cost=30000",
           "REPORT",
           "EXIT"])

add_case("07_func_filter", "functional", "Inclusive ranges, every sort, limits, and empty matches.",
          ["REGISTER id=f1 revenue=100000 cost=80000",
           "REGISTER id=f2 revenue=100000 cost=80000",
           "REGISTER id=f3 revenue=50000 cost=25000",
           "REGISTER id=f4 revenue=200000 cost=220000",
           "FILTER min_bps=5000 max_bps=5000 sort=margin order=asc",
           "FILTER min_bps=0 max_bps=5000 sort=revenue order=desc",
           "FILTER min_bps=0 max_bps=10000 sort=profit order=asc limit=2",
           "FILTER min_bps=0 max_bps=10000 sort=id order=desc limit=3",
           "FILTER min_bps=6000 max_bps=9000",
           "FILTER min_bps=5000 max_bps=0",
           "EXIT"])

add_case("08_func_leaderboard", "functional", "Top-K metrics, ascending/descending, and id tie breaks.",
          ["REGISTER id=r1 revenue=100000 cost=70000",
           "REGISTER id=r2 revenue=100000 cost=70000",
           "REGISTER id=r3 revenue=50000 cost=35000",
           "REGISTER id=r4 revenue=250000 cost=150000",
           "LEADERBOARD top=4 metric=margin order=desc",
           "LEADERBOARD top=3 metric=margin order=asc",
           "LEADERBOARD top=2 metric=revenue order=desc",
           "LEADERBOARD top=2 metric=profit order=asc",
           "LEADERBOARD top=99 metric=revenue",
           "EXIT"])

add_case("09_func_report", "functional", "Entity reports, loss annotations, and aggregate statistics.",
          ["REGISTER id=win revenue=100000 cost=55000",
           "REGISTER id=mid revenue=80000 cost=68000",
           "REGISTER id=loss revenue=30000 cost=45000",
           "REGISTER id=zero revenue=0 cost=0",
           "REPORT id=win",
           "REPORT id=loss",
           "REPORT id=zero",
           "REPORT",
           "EXIT"])

add_case("10_func_cross_command", "functional", "Cross-command state after update, remove, filter, rollback.",
          ["REGISTER id=core revenue=400000 cost=250000",
           "REGISTER id=aux revenue=100000 cost=90000",
           "UPDATE id=core cost=180000",
           "FILTER min_bps=2000 sort=profit order=desc limit=2",
           "REMOVE id=aux",
           "LEADERBOARD top=2 metric=margin",
           "ROLLBACK steps=2",
           "REPORT id=aux",
           "REPORT",
           "FILTER sort=id order=asc",
           "EXIT"])

add_case("11_edge_empty", "boundary", "All query commands on an empty repository; EOF termination.",
          ["FILTER",
           "LEADERBOARD",
           "REPORT",
           "   ",
           "REMOVE id=ghost"])

add_case("12_edge_thresholds", "boundary", "Exact grade and alert thresholds from 0 through 10000 bps.",
          ["REGISTER id=t000 revenue=10000 cost=10000",
           "REGISTER id=t999 revenue=10000 cost=9001",
           "REGISTER id=t1000 revenue=10000 cost=9000",
           "REGISTER id=t1999 revenue=10000 cost=8001",
           "REGISTER id=t2000 revenue=10000 cost=8000",
           "REGISTER id=t2999 revenue=10000 cost=7001",
           "REGISTER id=t3000 revenue=10000 cost=7000",
           "REGISTER id=t10000 revenue=10000 cost=0",
           "REGISTER id=tneg revenue=10000 cost=10001",
           "FILTER min_bps=1000 max_bps=1999 sort=margin order=asc",
           "FILTER min_bps=2999 max_bps=3000 sort=id order=asc",
           "REPORT",
           "EXIT"])

add_case("13_edge_zero_neg_extremes", "boundary", "Zero revenue, maximum amounts, and huge negative margins.",
          ["REGISTER id=z0 revenue=0 cost=0",
           "REGISTER id=z1 revenue=0 cost=100",
           "REGISTER id=tiny revenue=1 cost=100000000",
           "REGISTER id=top revenue=100000000 cost=0",
           "REPORT id=tiny",
           "FILTER min_bps=-1000000000 max_bps=10000 sort=margin order=asc limit=5",
           "UPDATE id=tiny cost=99999999",
           "UPDATE id=top revenue=0 cost=99999999",
           "ROLLBACK steps=2",
           "REPORT id=top",
           "REPORT",
           "EXIT"])

add_case("14_edge_single_and_ties", "boundary", "Single record, top over-fetch, and equal-metric id ordering.",
          ["REGISTER id=only revenue=12345 cost=6789",
           "LEADERBOARD top=20 metric=margin order=desc",
           "FILTER sort=margin order=desc limit=10",
           "REPORT id=only",
           "REGISTER id=a revenue=100000 cost=70000",
           "REGISTER id=b revenue=100000 cost=70000",
           "REGISTER id=c revenue=50000 cost=35000",
           "LEADERBOARD top=2 metric=margin order=desc",
           "FILTER sort=revenue order=desc limit=2",
           "REPORT",
           "EXIT"])

add_case("15_cf_early_exits", "control_flow", "Invalid exit stays alive; EXIT and QUIT stop immediately.",
          ["REGISTER id=a revenue=1000 cost=800",
           "EXIT extra=1",
           "REPORT id=a",
           "LEADERBOARD top=1",
           "QUIT",
           "REGISTER id=ignored revenue=5 cost=1"])

add_case("16_cf_loop_continue_break", "control_flow", "Blank/whitespace lines plus alternating recoveries and guards.",
          ["   ",
           "REGISTER id=loop revenue=20000 cost=12000",
           "",
           "UPDATE id=missing revenue=1",
           "UPDATE id=loop revenue=25000",
           "FILTER min_bps=1000 sort=bogus",
           "FILTER min_bps=1000 sort=margin order=desc limit=1",
           "ROLLBACK steps=0",
           "REMOVE id=missing",
           "REMOVE id=loop",
           "ROLLBACK steps=3",
           "REPORT id=loop",
           "REGISTER id=loop2 revenue=10000 cost=9500",
           "FILTER min_bps=499 max_bps=501 limit=1",
           "REPORT",
           "EXIT"])

add_case("17_err_syntax_args", "error_handling", "Malformed tokens and missing/extra arguments followed by recovery.",
          ["REGISTER id=a revenue=10 cost=5 junk=1",
           "REGISTER id=a revenue=10",
           "REGISTER revenue=10 cost=5",
           "REGISTER id=a revenue=10 cost=5 cost=6",
           "REGISTER a 10 5",
           "WIBBLE",
           "UPDATE id=a",
           "UPDATE id=ghost revenue=3",
           "FILTER min_bps=oops",
           "FILTER min_bps=10 max_bps=5",
           "LEADERBOARD top=0",
           "REPORT id=missing",
           "REGISTER id=a revenue=10 cost=5",
           "REPORT id=a",
           "EXIT"])

add_case("18_err_domain_recovery", "error_handling", "Id, type, bounds, duplicate, undo, and empty-state failures.",
          ["REGISTER id= revenue=1 cost=1",
           "REGISTER id=bad! revenue=1 cost=1",
           "REGISTER id=ok revenue=-1 cost=2",
           "REGISTER id=ok2 revenue=100000001 cost=2",
           "REGISTER id=ok3 revenue=1.5 cost=2",
           "REGISTER id=ok revenue=5 cost=2",
           "REGISTER id=ok revenue=6 cost=2",
           "UPDATE id=ok",
           "UPDATE id=ok revenue=1 cost=2 extra=3",
           "REMOVE id=nope",
           "ROLLBACK steps=9",
           "FILTER sort=bogus",
           "FILTER order=sideways",
           "FILTER limit=0",
           "REPORT id=",
           "REPORT",
           "ROLLBACK steps=1",
           "FILTER",
           "REGISTER id=recovered revenue=100 cost=80",
           "REPORT id=recovered",
           "QUIT"])

def make_scale():
    lines = []
    active = []
    for index in range(150):
        entity_id = "sku%04d" % index
        revenue = RNG.randint(0, 100000)
        cost = RNG.randint(0, 100000)
        lines.append("REGISTER id=%s revenue=%d cost=%d" % (entity_id, revenue, cost))
        active.append(entity_id)
    while len(lines) < 599:
        roll = RNG.randrange(10)
        if roll <= 5:
            entity_id = RNG.choice(active)
            revenue = RNG.randint(0, 100000)
            cost = RNG.randint(0, 100000)
            if roll % 2 == 0:
                lines.append("UPDATE id=%s revenue=%d" % (entity_id, revenue))
            else:
                lines.append("UPDATE id=%s cost=%d" % (entity_id, cost))
        elif roll <= 7:
            low = RNG.randint(-1000, 6000)
            high = low + RNG.randint(0, 5000)
            lines.append("FILTER min_bps=%d max_bps=%d sort=margin order=%s limit=15"
                         % (low, high, RNG.choice(["asc", "desc"])))
        elif roll == 8:
            lines.append("LEADERBOARD top=%d metric=%s order=%s"
                         % (RNG.randint(1, 12),
                            RNG.choice(["margin", "profit", "revenue"]),
                            RNG.choice(["asc", "desc"])))
        else:
            lines.append("REPORT" if RNG.randrange(3) else "REPORT id=%s" % RNG.choice(active))
    lines.append("EXIT")
    return lines


add_case("19_stress_scale", "stress", "Six hundred deterministic mixed mutation/query commands.",
          make_scale())

def make_churn():
    active = {}
    stack = []
    lines = []
    counter = 0
    for index in range(20):
        entity_id = "c%04d" % index
        rev = RNG.randint(1000, 100000)
        cost = RNG.randint(500, 100000)
        active[entity_id] = (rev, cost)
        lines.append("REGISTER id=%s revenue=%d cost=%d" % (entity_id, rev, cost))
        stack.append(("reg", entity_id))
        counter = index + 1
    while len(lines) < 499:
        roll = RNG.randrange(12)
        if roll <= 2:
            entity_id = "c%04d" % counter
            counter += 1
            rev = RNG.randint(0, 100000)
            cost = RNG.randint(0, 100000)
            active[entity_id] = (rev, cost)
            lines.append("REGISTER id=%s revenue=%d cost=%d" % (entity_id, rev, cost))
            stack.append(("reg", entity_id))
        elif roll <= 6:
            entity_id = RNG.choice(list(active.keys()))
            rev, cost = active[entity_id]
            if roll % 2 == 0:
                rev = RNG.randint(0, 100000)
                lines.append("UPDATE id=%s revenue=%d" % (entity_id, rev))
            else:
                cost = RNG.randint(0, 100000)
                lines.append("UPDATE id=%s cost=%d" % (entity_id, cost))
            stack.append(("upd", entity_id, rev, cost))
            active[entity_id] = (rev, cost)
        elif roll == 7 and len(active) > 5:
            entity_id = RNG.choice(list(active.keys()))
            old = active.pop(entity_id)
            lines.append("REMOVE id=%s" % entity_id)
            stack.append(("rem", entity_id, old))
        elif roll == 8:
            steps = RNG.randint(1, min(3, len(stack))) if stack else 1
            lines.append("ROLLBACK steps=%d" % steps)
            for _ in range(steps):
                undo = stack.pop()
                if undo[0] == "reg":
                    active.pop(undo[1], None)
                elif undo[0] == "upd":
                    active[undo[1]] = (undo[2], undo[3])
                else:
                    active[undo[1]] = undo[2]
        elif roll == 9:
            low = RNG.randint(-500, 4000)
            high = low + RNG.randint(0, 4000)
            lines.append("FILTER min_bps=%d max_bps=%d sort=%s order=%s limit=12"
                         % (low, high, RNG.choice(["margin", "profit", "revenue", "id"]),
                            RNG.choice(["asc", "desc"])))
        elif roll == 10:
            lines.append("LEADERBOARD top=%d metric=%s" % (RNG.randint(1, 8),
                                                               RNG.choice(["margin", "profit", "revenue"])))
        else:
            lines.append("REPORT id=%s" % RNG.choice(list(active.keys())))
    lines.append("EXIT")
    return lines


add_case("20_stress_adversarial_churn", "stress", "Five hundred interleaved create/update/remove/rollback/query cycles.",
          make_churn())

manifest = {
    "schema_version": "2.0",
    "task_id": TASK_ID,
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": RECORDS,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases with seed 7777" % len(RECORDS))
