"""Deterministic semantic-preservation case generator for BudgetOptimizerLiteEZ."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASE_DIR = HERE / "cases"
RNG = random.Random(2026)
CATS = ["food", "rent", "fun", "travel", "health", "tech"]


def add(eid, kind, cat, cents, day):
    return "ADD %d %s %s %d %d" % (eid, kind, cat, cents, day)


def build_smoke():
    return [
        ("01_smoke_basic", "smoke", [
            add(1, "I", "salary", 500000, 1),
            add(2, "E", "food", 1250, 2),
            add(3, "E", "rent", 90000, 2),
            "LIST ALL 0 1000000000",
            "STATS",
        ], "basic add, list and stats report"),
        ("02_smoke_workflow", "smoke", [
            add(10, "I", "salary", 400000, 1),
            add(11, "E", "food", 3200, 2),
            add(12, "E", "fun", 1800, 3),
            "GOAL food 3000",
            "GOAL fun 2000",
            "RANK 3",
            "STATS",
            "UPD 11 4200 4",
            "STATS",
            "UNDO",
            "LIST food 0 1000000000",
            "QUIT",
        ], "goal workflow, ranking, update and undo"),
    ]


def build_functional():
    cases = []
    cases.append(("03_func_crud_lifecycle", [
        add(1, "E", "food", 500, 5),
        add(2, "E", "rent", 90000, 1),
        add(3, "I", "salary", 120000, 1),
        add(4, "E", "fun", 700, 8),
        "LIST ALL 0 1000000000",
        "UPD 2 95000 2",
        "DEL 4",
        "LIST ALL 0 1000000000",
        "STATS",
        "UNDO",
        "LIST ALL 0 1000000000",
        "UNDO",
        "LIST rent 90000 95000",
        "UNDO",
        "LIST ALL 0 1000000000",
    ], "full create/update/delete plus inverse replay"))
    cases.append(("04_func_list_filters", [
        add(21, "E", "food", 199, 1),
        add(22, "E", "food", 200, 2),
        add(23, "E", "food", 900, 3),
        add(24, "E", "fun", 200, 4),
        add(25, "I", "salary", 200, 5),
        "LIST food 0 1000000000",
        "LIST ALL 200 900",
        "LIST 0 0 0",
        "LIST food 200 200",
        "LIST ALL 901 1000",
        "LIST fun 0 1000000000",
        "LIST ALL 0 0",
        "QUIT",
    ], "category filters and inclusive amount windows"))
    cases.append(("05_func_ranking_ties", [
        add(31, "E", "food", 700, 1),
        add(32, "E", "rent", 700, 1),
        add(33, "E", "fun", 1200, 2),
        add(34, "I", "salary", 5000, 2),
        add(35, "E", "travel", 1200, 3),
        add(36, "E", "health", 50, 4),
        "RANK 1",
        "RANK 3",
        "RANK 5",
        "RANK 6",
        "RANK 101",
        "RANK 0",
        "LIST food 0 1000000000",
    ], "ranking order, ties, truncation and bad counts"))
    cases.append(("06_func_goals_alerts", [
        add(41, "E", "food", 600, 1),
        add(42, "E", "food", 399, 2),
        add(43, "E", "rent", 5000, 3),
        add(44, "E", "fun", 1000, 4),
        "GOAL food 1000",
        "GOAL rent 4999",
        "GOAL fun 1000",
        "STATS",
        "UPD 42 400 2",
        "STATS",
        "GOAL food 500",
        "STATS",
        "UNDO",
        "STATS",
        "DEL 43",
        "STATS",
        "UNDO",
        "STATS",
    ], "strict over-budget threshold, alert order and goal undo"))
    cases.append(("07_func_stats_aggregation", [
        add(51, "I", "salary", 500, 1),
        add(52, "E", "food", 100, 1),
        add(53, "E", "food", 300, 2),
        add(54, "E", "rent", 500, 3),
        add(55, "E", "fun", 700, 4),
        "STATS",
        add(56, "I", "gift", 50, 5),
        add(57, "E", "health", 25, 6),
        "STATS",
        "UPD 55 1 4",
        "STATS",
    ], "mean floor, lower median parity and net sign"))
    cases.append(("08_func_undo_replay", [
        add(61, "E", "food", 100, 1),
        add(62, "I", "pay", 10000, 2),
        "GOAL food 900",
        "GOAL food 50",
        "DEL 61",
        "STATS",
        "UNDO",
        "LIST food 0 1000000000",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
    ], "deep undo of delete, goal replacement and add"))
    cases.append(("09_func_cross_state", [
        add(71, "I", "salary", 300000, 1),
        add(72, "E", "food", 12000, 2),
        add(73, "E", "rent", 150000, 2),
        add(74, "E", "food", 800, 9),
        "GOAL food 10000",
        "GOAL rent 150000",
        "UPD 72 9000 3",
        "DEL 71",
        "STATS",
        "LIST ALL 0 1000000000",
        "RANK 2",
        "UNDO",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
    ], "cross-command state, income deletion and shared totals"))
    cases.append(("10_func_bulk_queries", [
        add(81, "E", "food", 100, 1),
        add(82, "E", "food", 250, 1),
        add(83, "E", "rent", 4000, 2),
        add(84, "E", "rent", 4000, 2),
        add(85, "I", "salary", 9000, 3),
        add(86, "E", "fun", 250, 3),
        add(87, "E", "travel", 7000, 4),
        "GOAL travel 6999",
        "GOAL food 349",
        "LIST ALL 0 1000000000",
        "RANK 10",
        "STATS",
        "UPD 86 260 10",
        "LIST fun 0 1000000000",
        "STATS",
        "DEL 87",
        "STATS",
        "UNDO",
        "RANK 4",
        "UNDO",
        "UNDO",
        "STATS",
    ], "bulk queries interleaved with mutations"))
    return cases


def build_boundary():
    cases = [
        ("11_edge_empty", ["", "   ", "\t\t", "", "QUIT"], "empty and whitespace-only stdin"),
        ("12_edge_thresholds", [
            add(91, "E", "food", 1, 1),
            add(92, "E", "food", 1000000000, 366),
            add(93, "E", "rent", 2, 365),
            "LIST ALL 1 1",
            "LIST ALL 2 999999999",
            "LIST ALL 0 1000000000",
            "GOAL food 1",
            "STATS",
            "GOAL food 2",
            "STATS",
            "GOAL food 1000000001",
            "RANK 2",
            "LIST ALL 1000000000 1000000000",
        ], "inclusive boundaries at 1, 1e9, day 1 and 366"),
        ("13_edge_zero_neg_extremes", [
            add(0, "E", "food", 100, 1),
            add(94, "E", "food", 0, 1),
            add(95, "E", "food", -5, 1),
            add(96, "E", "food", 1000000001, 1),
            add(97, "E", "food", 100, 0),
            add(98, "E", "food", 100, 367),
            add(99, "E", "food", 1, 366),
            "GOAL food 0",
            "LIST ALL -1 10",
            "LIST ALL 10 5",
            "STATS",
            "UNDO",
            "STATS",
            "UNDO",
            "RANK 0",
        ], "zero, negative, out-of-range and extreme integers"),
        ("14_edge_single_and_ties", [
            add(101, "E", "food", 333, 7),
            "LIST ALL 0 1000000000",
            "RANK 1",
            "RANK 2",
            "STATS",
            add(8, "E", "fun", 333, 7),
            add(3, "E", "travel", 333, 7),
            add(5, "E", "rent", 333, 6),
            "RANK 4",
            "LIST ALL 333 333",
            "DEL 5",
            "RANK 3",
            "UNDO",
            "RANK 3",
        ], "single entry and identical-amount tie ordering"),
    ]
    return cases


def build_control():
    return [
        ("15_cf_early_exits", [
            add(111, "E", "food", 400, 1),
            add(111, "E", "rent", 900, 2),
            "UPD 999 100 1",
            "DEL 999",
            "GOAL food 0",
            "GOAL food 700",
            "LIST ALL 0 1000000000",
            "STATS",
            add(112, "I", "pay", 2000, 3),
            "LIST ALL 0 1000000000",
            "DEL 999 1",
            "STATS",
        ], "guard clauses reject failures without state changes"),
        ("16_cf_loop_continue_break", [
            add(121, "E", "food", 50, 1),
            add(122, "E", "food", 500, 2),
            add(123, "E", "rent", 5000, 3),
            add(124, "E", "fun", 50, 4),
            "LIST ALL 100 1000",
            "LIST ALL 0 1000000000",
            "RANK 2",
            "UPD 124 5100 5",
            "RANK 2",
            "UPD 124 50 4",
            "RANK 2",
            "UNDO",
            "UNDO",
            "LIST fun 0 1000000000",
            "UNDO",
            "UNDO",
            "STATS",
            "STATS",
        ], "filter skipping, ranking truncation and alternating updates"),
    ]


def build_errors():
    return [
        ("17_err_syntax_args", [
            "FOO 1 2",
            "ADD 1 E food 100",
            "ADD 1 E food 100 5 extra",
            "add 1 E food 100 5",
            "ADD x E food 100 5",
            "ADD 1 X food 100 5",
            "ADD 1 E food! 100 5",
            "ADD 1 E ALL 100 5",
            "GOAL food",
            "DEL",
            "RANK",
            "STATS now",
            "LIST ALL 10",
            add(131, "E", "food", 100, 5),
            "LIST ALL 0 1000000000",
            "STATS",
            "UP D 3",
        ], "bad arity, unknown commands and malformed tokens"),
        ("18_err_domain_recovery", [
            "ADD 0 E food 100 5",
            "ADD 141 E food 0 5",
            "ADD 141 E food 100 400",
            "ADD 141 E food 100 0",
            "GOAL food 1000000001",
            "LIST ALL -1 10",
            "LIST ALL 10 5",
            "RANK 0",
            "RANK 101",
            "UPD 141 100 5",
            add(141, "E", "food", 100, 5),
            "STATS",
            "UPD 141 250 6",
            "GOAL food 200",
            "STATS",
            "UNDO",
            "STATS",
            "UNDO",
            "STATS",
            "UNDO",
            "STATS",
        ], "domain rejections followed by valid recovery commands"),
    ]


def build_stress():
    scale = []
    ids = []
    eid = 1
    for i in range(150):
        cat = CATS[i % len(CATS)]
        kind = "E" if i % 5 != 0 else "I"
        cents = 100 + (i * 137) % 9000
        scale.append(add(eid, kind, cat, cents, 1 + i % 366))
        ids.append(eid)
        eid += 1
    for step in range(380):
        pick = RNG.randrange(100)
        if pick < 38:
            kind = "E" if step % 7 else "I"
            cat = RNG.choice(CATS)
            scale.append(add(eid, kind, cat, 1 + RNG.randrange(20000), 1 + step % 366))
            ids.append(eid)
            eid += 1
        elif pick < 60 and len(ids) > 0:
            target = ids[RNG.randrange(len(ids))]
            scale.append("UPD %d %d %d" % (target, 1 + RNG.randrange(20000), 1 + step % 366))
        elif pick < 72 and len(ids) > 0:
            pos = RNG.randrange(len(ids))
            scale.append("DEL %d" % ids[pos])
            ids.pop(pos)
        elif pick < 85:
            cat = RNG.choice(CATS + ["ALL"])
            low = RNG.randrange(0, 9000)
            scale.append("LIST %s %d %d" % (cat, low, low + RNG.randrange(0, 20000)))
        elif pick < 94:
            scale.append("RANK %d" % (1 + RNG.randrange(20)))
        elif pick < 98:
            scale.append("STATS")
        else:
            cat = RNG.choice(CATS)
            scale.append("GOAL %s %d" % (cat, 1000 + RNG.randrange(30000)))

    churn = []
    live = []
    eid = 1
    for i in range(80):
        kind = "E" if i % 3 else "I"
        churn.append(add(eid, kind, CATS[i % len(CATS)], 500 + (i * 97) % 7000, 1 + i % 366))
        live.append(eid)
        eid += 1
    for step in range(520):
        pick = RNG.randrange(100)
        if pick < 30:
            churn.append(add(eid, "E", RNG.choice(CATS), 1 + RNG.randrange(9000), 1 + step % 366))
            live.append(eid)
            eid += 1
        elif pick < 50 and len(live) > 0:
            target = live[RNG.randrange(len(live))]
            churn.append("UPD %d %d %d" % (target, 1 + RNG.randrange(9000), 1 + step % 366))
        elif pick < 64 and len(live) > 0:
            pos = RNG.randrange(len(live))
            churn.append("DEL %d" % live[pos])
            live.pop(pos)
        elif pick < 78:
            churn.append("UNDO")
        elif pick < 90:
            cat = RNG.choice(CATS + ["ALL"])
            churn.append("LIST %s 0 1000000000" % cat)
        elif pick < 96:
            churn.append("RANK %d" % (1 + RNG.randrange(10)))
        else:
            churn.append("STATS")
    return [
        ("19_stress_scale", "stress", scale, "530 deterministic mixed-scale operations"),
        ("20_stress_adversarial_churn", "stress", churn, "600 interleaved churn and undo operations"),
    ]


def main():
    cases = []
    smoke = build_smoke()
    cases.extend([(cid, tag, lines, desc) for cid, tag, lines, desc in smoke])
    cases.extend([(cid, "functional", lines, desc) for cid, lines, desc in build_functional()])
    cases.extend([(cid, "boundary", lines, desc) for cid, lines, desc in build_boundary()])
    cases.extend([(cid, "control_flow", lines, desc) for cid, lines, desc in build_control()])
    cases.extend([(cid, "error_handling", lines, desc) for cid, lines, desc in build_errors()])
    cases.extend([(cid, tag, lines, desc) for cid, tag, lines, desc in build_stress()])

    CASE_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for cid, tag, lines, desc in cases:
        in_name = "cases/" + cid + ".in"
        path = HERE / in_name
        path.write_text("\n".join(lines) + "\n")
        manifest_cases.append({
            "id": cid,
            "tag": tag,
            "in_file": in_name,
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })

    payload = {
        "schema_version": "2.0",
        "task_id": "p452_budgetoptimizerliteez",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (HERE / "manifest.json").write_text(json.dumps(payload, indent=2) + "\n")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
