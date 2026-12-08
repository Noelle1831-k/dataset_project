"""Deterministic generator for the FinanceMaster conformance cases."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
TASK_ID = "p280_financemaster"
SEED = 7777

CASES = []


def add(case_id, tag, description, lines):
    """Register one case with its newline-terminated protocol input."""
    text = "\n".join(lines) + "\n"
    CASES.append({"id": case_id, "tag": tag, "description": description,
                  "text": text})


def stress_scale():
    """600+ mixed commands driven by the fixed 7777 generator."""
    rng = random.Random(SEED)
    kinds = ["INVEST", "PRICE", "HIRE", "CUT", "MARKET"]
    lines = ["INIT cash=50000000 revenue=1200000 opex=800000"]
    for _ in range(560):
        roll = rng.randrange(100)
        if roll < 55:
            kind = kinds[rng.randrange(len(kinds))]
            if kind == "PRICE":
                amount = rng.randrange(5000, 15001)
            elif kind == "HIRE":
                amount = rng.randrange(1, 51)
            elif kind == "CUT":
                amount = rng.randrange(1, 400000)
            elif kind == "MARKET":
                amount = rng.randrange(1, 900000)
            else:
                amount = rng.randrange(1, 1500001)
            lines.append("ACT kind=%s amount=%d" % (kind, amount))
        elif roll < 68:
            lines.append("STEP n=%d" % rng.randrange(1, 6))
        elif roll < 74:
            lines.append("UNDO n=%d" % rng.randrange(1, 4))
        elif roll < 84:
            lines.append("QUERY sort=%s limit=%d" % (
                ("id", "amount", "top")[rng.randrange(3)], rng.randrange(0, 8)))
        elif roll < 92:
            lines.append("STATS")
        else:
            lines.append("REPORT")
    lines.extend(["REPORT", "STATS", "QUERY sort=top limit=5", "QUIT"])
    return lines


def stress_churn():
    """Interleaved create/update/remove/rollback/query cycles."""
    lines = ["INIT cash=20000000 revenue=900000 opex=600000"]
    for cycle in range(40):
        lines.append("ACT kind=INVEST amount=%d" % (25000 + cycle * 1000))
        lines.append("ACT kind=HIRE amount=2")
        lines.append("ACT kind=PRICE amount=%d" % (9000 + cycle * 100))
        lines.append("QUERY sort=top limit=3")
        lines.append("UNDO n=1")
        lines.append("ACT kind=MARKET amount=%d" % (12000 + cycle * 500))
        lines.append("UNDO n=2")
        lines.append("REPORT")
        if cycle % 5 == 0:
            lines.append("STEP n=2")
        if cycle % 7 == 0:
            lines.append("STATS")
        if cycle % 11 == 0:
            lines.append("QUERY status=void limit=4")
    lines.extend(["STATS", "QUERY sort=amount", "REPORT", "EXIT"])
    return lines


add("01_smoke_basic", "smoke", "Initialise, invest once, evaluate and roll up.",
    ["INIT cash=5000000 revenue=900000 opex=700000",
     "ACT kind=INVEST amount=1000000",
     "REPORT", "STATS", "EXIT"])

add("02_smoke_workflow", "smoke", "Two actions, a settlement batch and a query.",
    ["INIT cash=4000000 revenue=800000 opex=650000",
     "ACT kind=HIRE amount=3",
     "ACT kind=PRICE amount=10500",
     "STEP n=2",
     "QUERY sort=id",
     "REPORT",
     "EXIT"])

add("03_func_actions_matrix", "functional", "Every action kind applied once.",
    ["INIT cash=8000000 revenue=1000000 opex=600000",
     "ACT kind=INVEST amount=500000",
     "QUERY",
     "ACT kind=HIRE amount=4",
     "ACT kind=PRICE amount=11000",
     "ACT kind=MARKET amount=250000",
     "ACT kind=CUT amount=120000",
     "REPORT", "STATS", "QUERY sort=amount", "EXIT"])

add("04_func_pricing_elastic", "functional", "Price index sweep through elasticity and penalties.",
    ["INIT cash=3000000 revenue=1000000 opex=500000",
     "REPORT",
     "ACT kind=PRICE amount=5000",
     "REPORT",
     "ACT kind=PRICE amount=12000",
     "REPORT",
     "ACT kind=PRICE amount=12001",
     "REPORT",
     "ACT kind=PRICE amount=15000",
     "REPORT", "STATS", "EXIT"])

add("05_func_hiring_capacity", "functional", "Hiring changes staff, opex and baseline revenue.",
    ["INIT cash=10000000 revenue=400000 opex=200000",
     "ACT kind=HIRE amount=1",
     "REPORT",
     "ACT kind=HIRE amount=48",
     "REPORT",
     "ACT kind=HIRE amount=50",
     "REPORT",
     "QUERY kind=HIRE sort=amount limit=2",
     "STATS", "EXIT"])

add("06_func_cost_cut_chain", "functional", "Cost cutting down to zero opex and past it.",
    ["INIT cash=2000000 revenue=800000 opex=300000",
     "ACT kind=CUT amount=100000",
     "REPORT",
     "ACT kind=CUT amount=200000",
     "REPORT",
     "ACT kind=CUT amount=1",
     "ACT kind=CUT amount=0",
     "QUERY kind=CUT",
     "STATS", "EXIT"])

add("07_func_market_momentum", "functional", "Momentum spend, clamping and margin recovery.",
    ["INIT cash=9000000 revenue=700000 opex=900000",
     "REPORT",
     "ACT kind=MARKET amount=1000000",
     "REPORT",
     "ACT kind=MARKET amount=4000000",
     "REPORT",
     "STEP n=2",
     "REPORT", "STATS", "EXIT"])

add("08_func_undo_chain", "functional", "Nested rollbacks, voided ledger rows and new commits.",
    ["INIT cash=6000000 revenue=900000 opex=700000",
     "ACT kind=INVEST amount=400000",
     "ACT kind=HIRE amount=2",
     "ACT kind=PRICE amount=13000",
     "QUERY",
     "UNDO n=3",
     "REPORT",
     "ACT kind=MARKET amount=300000",
     "UNDO n=2",
     "UNDO n=1",
     "REPORT",
     "QUERY status=void",
     "STATS", "EXIT"])

add("09_func_query_sorting", "functional", "Amount ties, multi-key sort and top-K limits.",
    ["INIT cash=7000000 revenue=600000 opex=400000",
     "ACT kind=INVEST amount=100000",
     "ACT kind=INVEST amount=100000",
     "ACT kind=HIRE amount=2",
     "ACT kind=MARKET amount=50000",
     "ACT kind=INVEST amount=100000",
     "QUERY sort=amount",
     "QUERY sort=top limit=3",
     "QUERY sort=id kind=INVEST",
     "QUERY min=100000 max=100000",
     "STATS", "EXIT"])

add("10_func_stats_rollup", "functional", "Mean, median, p90 and outlier detection.",
    ["INIT cash=5000000 revenue=500000 opex=300000",
     "ACT kind=INVEST amount=10000",
     "ACT kind=INVEST amount=30000",
     "ACT kind=INVEST amount=60000",
     "ACT kind=INVEST amount=200000",
     "STATS",
     "QUERY sort=amount",
     "STATS", "EXIT"])

add("11_func_step_batches", "functional", "Default, single and maximum turn batches.",
    ["INIT cash=1000000 revenue=500000 opex=250000",
     "STEP",
     "STEP n=1",
     "STEP n=50",
     "STEP n=51",
     "REPORT", "STATS", "EXIT"])

add("12_edge_empty", "boundary", "Blank lines, uninitialised guards and an empty ledger.",
    ["", "   ",
     "REPORT", "QUERY", "STATS", "ACT kind=INVEST amount=100",
     "",
     "INIT cash=100 revenue=100 opex=100",
     "QUERY", "STATS", "REPORT", "EXIT"])

add("13_edge_thresholds", "boundary", "Exact price boundaries and the above/below sweeps.",
    ["INIT cash=1000000 revenue=1000000 opex=500000",
     "ACT kind=PRICE amount=4999",
     "ACT kind=PRICE amount=5000",
     "REPORT",
     "ACT kind=PRICE amount=12000",
     "ACT kind=PRICE amount=12001",
     "REPORT",
     "ACT kind=PRICE amount=15000",
     "ACT kind=PRICE amount=15001",
     "STEP n=1",
     "REPORT", "STATS", "EXIT"])

add("14_edge_zero_neg_extremes", "boundary", "Zero seed capital, bankruptcy and rollback recovery.",
    ["INIT cash=-5 revenue=1 opex=1",
     "INIT cash=0 revenue=0 opex=0",
     "REPORT",
     "ACT kind=INVEST amount=1",
     "REPORT",
     "STEP",
     "ACT kind=HIRE amount=1",
     "UNDO n=1",
     "REPORT",
     "STEP n=10",
     "STATS", "EXIT"])

add("15_edge_single_and_ties", "boundary", "Single-row statistics and equal-amount ties.",
    ["INIT cash=500000 revenue=200000 opex=100000",
     "ACT kind=INVEST amount=70000",
     "STATS", "QUERY",
     "ACT kind=MARKET amount=70000",
     "STATS", "QUERY sort=amount", "EXIT"])

add("16_edge_limits", "boundary", "Out-of-range turn counts, undo depth, limits and amounts.",
    ["INIT cash=1000000 revenue=500000 opex=300000",
     "STEP n=0",
     "STEP n=51",
     "UNDO n=1025",
     "QUERY limit=1001",
     "ACT kind=INVEST amount=1000000001",
     "ACT kind=INVEST amount=1000000000",
     "STEP n=50",
     "REPORT", "STATS", "EXIT"])

add("17_cf_early_exits", "control_flow", "Immediate EXIT and QUIT short-circuits.",
    ["ACT kind=INVEST amount=1",
     "EXIT",
     "INIT cash=100 revenue=100 opex=100"])

add("18_cf_loop_guard", "control_flow", "Guard clauses and bad branches alternating with recovery.",
    ["INIT cash=2000000 revenue=600000 opex=400000",
     "nonsense",
     "QUERY kind=NOPE",
     "ACT kind=MARKET amount=9999999",
     "ACT kind=INVEST amount=500000",
     "STEP n=0",
     "UNDO n=2",
     "QUERY sort=amount limit=2",
     "ACT kind=PRICE amount=abc",
     "ACT kind=PRICE amount=8000",
     "REPORT", "QUIT"])

add("19_cf_branch_alts", "control_flow", "Alternating valid/invalid branches and bankruptcy guard.",
    ["INIT cash=300000 revenue=200000 opex=150000",
     "ACT kind=HIRE amount=1",
     "ACT kind=HIRE amount=99",
     "ACT kind=MARKET amount=1000",
     "ACT kind=MARKET amount=400000",
     "STEP n=2",
     "REPORT",
     "ACT kind=CUT amount=200000",
     "ACT kind=CUT amount=200000",
     "UNDO n=1",
     "REPORT", "STATS", "EXIT"])

add("20_err_syntax_args", "error_handling", "Malformed numbers, missing args and bad modes, then recovery.",
    ["INIT cash=abc revenue=100 opex=100",
     "INIT cash=100 revenue=100",
     "INIT cash=100 revenue=100 opex=100",
     "ACT amount=100",
     "ACT kind=INVEST",
     "ACT kind=INVEST amount=12x",
     "ACT kind=BOGUS amount=1",
     "QUERY limit=-1",
     "QUERY sort=nope",
     "QUERY status=weird",
     "QUERY min=abc",
     "STEP n=abc",
     "UNDO n=abc",
     "INIT cash=100 revenue=100 opex=100",
     "ACT kind=INVEST amount=50",
     "STATS", "REPORT", "EXIT"])

add("21_err_domain_recovery", "error_handling", "Policy and fund violations each followed by a legal action.",
    ["INIT cash=500000 revenue=400000 opex=300000",
     "ACT kind=CUT amount=300001",
     "ACT kind=CUT amount=300000",
     "ACT kind=CUT amount=5",
     "ACT kind=MARKET amount=600000",
     "ACT kind=MARKET amount=100000",
     "ACT kind=HIRE amount=51",
     "ACT kind=HIRE amount=1",
     "ACT kind=PRICE amount=4999",
     "ACT kind=PRICE amount=9000",
     "QUERY", "STATS", "REPORT", "EXIT"])

add("22_err_state_guards", "error_handling", "Ordering guards: not-init, already-init, empty undo, bankrupt.",
    ["QUERY", "UNDO",
     "INIT cash=500000 revenue=300000 opex=200000",
     "INIT cash=500000 revenue=300000 opex=200000",
     "UNDO n=1", "UNDO n=2",
     "ACT kind=INVEST amount=1000000",
     "ACT kind=HIRE amount=1",
     "STEP",
     "UNDO n=1",
     "REPORT", "STATS", "QUERY", "EXIT"])

add("23_stress_scale", "stress", "560 seeded random commands plus reporting tail.",
    stress_scale())

add("24_stress_adversarial_churn", "stress", "Interleaved create/rollback/query cycles across 40 turns.",
    stress_churn())


def main():
    """Write every `.in` file plus the manifest."""
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {"schema_version": "2.0", "task_id": TASK_ID,
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case in CASES:
        path = os.path.join(CASES_DIR, case["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/%s.in" % case["id"],
            "out_file": "cases/%s.out" % case["id"],
            "expected_exit_code": 0,
            "timeout_ms": 4000 if case["tag"] == "stress" else 2000,
            "description": case["description"],
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    tags = {}
    for case in CASES:
        tags[case["tag"]] = tags.get(case["tag"], 0) + 1
    print("wrote %d cases: %s" % (len(CASES), json.dumps(tags, sort_keys=True)))


if __name__ == "__main__":
    main()
