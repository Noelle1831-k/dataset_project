"""Deterministic generator for the Business Tycoon semantic-preservation suite.

Writes tests/cases/*.in plus tests/manifest.json. Oracle output is produced
separately by `smoke_runner.py --record-oracle`, so only inputs live here.
"""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
SEED = 2026
TASK_ID = "p268_business_tycoon"


def smoke_basic():
    """Minimal happy path touching every core state field."""
    return [
        "INIT 1000000 100",
        "HIRE 1 alice 90 50000",
        "HIRE 2 bob 75 20000",
        "BUY WIDGET 10 3000",
        "PRICE WIDGET 5000",
        "SELL WIDGET 4",
        "STATE",
        "QUERY INV",
    ]


def smoke_workflow():
    """One full business cycle: staffing, ads, ticks, ranking, undo."""
    return [
        "INIT 2000000 200",
        "HIRE 11 dana 95 70000",
        "HIRE 12 erik 60 25000",
        "BUY GIZMO 30 2000",
        "BUY GADGET 20 1500",
        "PRICE GIZMO 4200",
        "PRICE GADGET 2600",
        "SELL GIZMO 5",
        "MARKET 25000",
        "STEP 3",
        "QUERY EMP",
        "QUERY INV",
        "TOP 2",
        "STATS",
        "UNDO",
        "STATE",
        "QUIT",
    ]


def func_staffing():
    """Hiring, raises, firing and duplicate-id handling."""
    return [
        "INIT 500000 50",
        "HIRE 7 carla 88 64000",
        "HIRE 3 amy 88 64000",
        "HIRE 5 bruno 88 64000",
        "RAISE 3 25",
        "RAISE 5 0",
        "RAISE 7 100",
        "FIRE 5",
        "QUERY EMP",
        "TOP 10",
        "HIRE 3 clone 88 64000",
        "FIRE 99",
        "QUERY EMPMIN 88",
        "STATS",
    ]


def func_inventory():
    """Weighted cost basis, proportional basis removal and oversell guards."""
    return [
        "INIT 2000000 200",
        "BUY A1 10 1000",
        "BUY A1 10 2000",
        "BUY B2 5 4000",
        "PRICE A1 3000",
        "PRICE B2 5000",
        "SELL A1 7",
        "SELL B2 1",
        "QUERY INV",
        "QUERY SKU A1",
        "BUY A1 100 10",
        "SELL A1 13",
        "SELL A1 1",
        "QUERY SKU A1",
        "STATS",
    ]


def func_marketing_step():
    """Marketing tiers, ad decay and demand-driven auto sales across ticks."""
    return [
        "INIT 900000 300",
        "HIRE 1 dave 60 30000",
        "BUY GADGET 40 1500",
        "PRICE GADGET 2500",
        "MARKET 0",
        "MARKET 4999",
        "STEP 1",
        "MARKET 30000",
        "STEP 3",
        "STATE",
        "QUERY INV",
        "STATS",
        "STEP 2",
        "QUERY LOWSTOCK 20",
    ]


def func_undo_chain():
    """Repeated rollbacks across mixed commands, then an exhausted stack."""
    return [
        "INIT 100000 20",
        "HIRE 1 eve 70 10000",
        "BUY X9 5 2000",
        "PRICE X9 4000",
        "SELL X9 2",
        "STATE",
        "UNDO",
        "UNDO",
        "STATE",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATE",
        "STATS",
    ]


def func_ranking_ties():
    """Score ties resolved by skill, then salary, then ascending id."""
    return [
        "INIT 3000000 10",
        "HIRE 9 zoe 50 2499",
        "HIRE 4 ken 100 9999",
        "HIRE 2 mia 50 2499",
        "HIRE 6 leo 71 5040",
        "TOP 2",
        "TOP 5",
        "TOP 100",
        "RAISE 4 0",
        "TOP 4",
        "QUERY EMPMIN 71",
    ]


def func_filters():
    """Skill predicates and low-stock range scans over several entities."""
    return [
        "INIT 1500000 120",
        "HIRE 1 ivy 55 12000",
        "HIRE 2 jon 91 45000",
        "HIRE 3 kim 55 13000",
        "HIRE 4 lu 78 22000",
        "BUY ALPHA 40 500",
        "BUY BETA 3 900",
        "BUY GAMMA 0 100",
        "BUY DELTA 12 700",
        "QUERY EMPMIN 0",
        "QUERY EMPMIN 55",
        "QUERY EMPMIN 78",
        "QUERY LOWSTOCK 0",
        "QUERY LOWSTOCK 5",
        "QUERY LOWSTOCK 50",
        "QUERY SKU DELTA",
        "SELL DELTA 9",
        "QUERY LOWSTOCK 5",
    ]


def func_stats_aggregates():
    """Mean, lower median, extremes, stars and capacity utilization."""
    return [
        "INIT 400000 40",
        "HIRE 1 a 100 90000",
        "HIRE 2 b 0 1000",
        "HIRE 3 c 90 80000",
        "HIRE 4 d 85 60000",
        "HIRE 5 e 60 30000",
        "HIRE 6 f 15 5000",
        "BUY P 15 400",
        "BUY Q 24 100",
        "STATS",
        "SELL P 15",
        "STATS",
        "FIRE 2",
        "STATS",
    ]


def func_capacity_funds():
    """Exact cash/capacity equality and the first step past each limit."""
    return [
        "INIT 10000 10",
        "BUY A 5 2000",
        "BUY A 1 1",
        "BUY B 5 0",
        "BUY C 1 0",
        "SELL A 5",
        "SELL A 1",
        "BUY C 5 0",
        "STATE",
        "PRICE B 700",
        "STEP 2",
        "QUERY INV",
    ]


def edge_empty():
    """Whitespace-only stdin: no command ever executes."""
    return ["   ", "", "\t\t", "   ", "QUIT"]


def edge_thresholds():
    """Exact <= vs < vs == sweeps on cash, capacity, skill and percentages."""
    return [
        "INIT 10000 8",
        "HIRE 1 edge 0 100",
        "HIRE 2 top 100 100",
        "BUY S 8 1250",
        "BUY T 1 0",
        "STATE",
        "SELL S 8",
        "BUY T 1 0",
        "RAISE 1 0",
        "RAISE 2 100",
        "STEP 1",
        "TOP 1",
        "TOP 2",
        "TOP 3",
        "QUERY EMPMIN 100",
        "QUERY EMPMIN 0",
        "QUERY LOWSTOCK 0",
        "STATS",
    ]


def edge_zero_neg():
    """Zero-capacity company, signed tokens and integer overflow guards."""
    return [
        "INIT 0 0",
        "HIRE 1 zero 0 0",
        "BUY A 1 0",
        "BUY B 0 0",
        "SELL A 1",
        "PRICE A 0",
        "MARKET 0",
        "STEP 1",
        "STATS",
        "INIT 100 5",
        "HIRE 2 +5 007 100",
        "BUY A -0 0",
        "BUY A 1 -5",
        "BUY A 1 999999999999999",
        "PRICE A +3",
        "STEP 1000",
        "SELL A 1",
        "STATE",
        "UNDO",
        "TOP 1",
    ]


def edge_single_and_ties():
    """One SKU and three identical employees: stable ordering by id."""
    return [
        "INIT 50000 3",
        "HIRE 3 sam 50 1000",
        "HIRE 1 sam 50 1000",
        "HIRE 2 sam 50 1000",
        "BUY ONE 3 100",
        "PRICE ONE 200",
        "TOP 2",
        "TOP 3",
        "QUERY EMPMIN 50",
        "QUERY LOWSTOCK 3",
        "QUERY LOWSTOCK 2",
        "SELL ONE 3",
        "QUERY SKU ONE",
        "STATS",
    ]


def cf_early_exits():
    """Pre-init guards, repeated INIT resets and QUIT stopping the stream."""
    return [
        "QUERY EMP",
        "STATS",
        "TOP 2",
        "UNDO",
        "INIT 100000 10",
        "HIRE 1 a 10 100",
        "STATS",
        "INIT 90000 20",
        "STATE",
        "HIRE 2 b 20 200",
        "QUIT",
        "HIRE 3 c 30 300",
        "STATE",
    ]


def cf_loop_continue_break():
    """Tick loop with continue on zero price, break on k > population."""
    return [
        "INIT 700000 120",
        "HIRE 1 p 40 25000",
        "HIRE 2 q 55 15000",
        "BUY AAA 10 100",
        "PRICE AAA 0",
        "BUY BBB 10 200",
        "PRICE BBB 900",
        "BUY CCC 4 500",
        "PRICE CCC 700",
        "BUY DDD 2 900",
        "PRICE DDD 1500",
        "MARKET 10000",
        "STEP 3",
        "QUERY INV",
        "TOP 9",
        "STEP 1",
        "STATS",
        "UNDO",
        "STATE",
    ]


def err_syntax():
    """Wrong arity for every family followed by valid recovery commands."""
    return [
        "INIT 1000 10",
        "INIT 1000",
        "HIRE",
        "HIRE 1 a 5",
        "HIRE 1 a 5 100 extra",
        "BUY X 1",
        "PRICE",
        "SELL 2",
        "MARKET",
        "STEP",
        "TOP",
        "QUERY",
        "QUERY XYZ",
        "UNDO 1",
        "STATE",
        "HIRE 2 good 10 100",
        "HIRE 2 good 10 100",
        "BUY S1 1 100",
        "SELL S1 1",
        "STATS",
    ]


def err_domain_recovery():
    """Out-of-range values and missing ids, each followed by a valid command."""
    return [
        "INIT 100000 10",
        "HIRE 0 zero 50 100",
        "HIRE 1 a 101 100",
        "HIRE 2 b 50 10000001",
        "BUY X 0 100",
        "BUY X 100001 100",
        "BUY X 1 100000001",
        "MARKET 200000000",
        "STEP 0",
        "STEP 1001",
        "TOP 0",
        "QUERY EMPMIN 101",
        "QUERY LOWSTOCK -1",
        "RAISE 99 10",
        "FIRE 99",
        "SELL NOPE 1",
        "PRICE NOPE 5",
        "BUY OK1 5 1000",
        "PRICE OK1 2000",
        "SELL OK1 3",
        "STATE",
        "HIRE 1 a 60 5000",
        "FIRE 1",
        "RAISE 1 5",
        "UNDO",
        "STATE",
        "STATS",
    ]


def stress_scale():
    """600 deterministic commands over 20 employees and 12 SKUs."""
    rng = random.Random(SEED)
    out = ["INIT 5000000 400"]
    employees = []
    for i in range(1, 21):
        salary = 1000 + rng.randrange(0, 90000)
        out.append("HIRE %d emp%d %d %d" % (i, i, rng.randrange(0, 101), salary))
        employees.append(i)
    skus = []
    for i in range(1, 13):
        sku = "SKU%02d" % i
        out.append("BUY %s %d %d" % (sku, 5 + rng.randrange(0, 40), 100 + rng.randrange(0, 2900)))
        out.append("PRICE %s %d" % (sku, 400 + rng.randrange(0, 5600)))
        skus.append(sku)
    next_id = 21
    while len(out) < 600:
        roll = rng.randrange(0, 100)
        if roll < 10:
            out.append("MARKET %d" % rng.randrange(0, 50000))
        elif roll < 22:
            out.append("STEP %d" % (1 + rng.randrange(0, 5)))
        elif roll < 34:
            out.append("SELL %s %d" % (rng.choice(skus), 1 + rng.randrange(0, 9)))
        elif roll < 46:
            out.append(
                "BUY %s %d %d"
                % (rng.choice(skus), 1 + rng.randrange(0, 15), 100 + rng.randrange(0, 2000))
            )
        elif roll < 56:
            out.append("PRICE %s %d" % (rng.choice(skus), rng.randrange(0, 6000)))
        elif roll < 64:
            out.append("RAISE %d %d" % (rng.choice(employees), rng.randrange(0, 50)))
        elif roll < 72:
            out.append("HIRE %d new%d %d %d" % (next_id, next_id, rng.randrange(0, 101), rng.randrange(0, 50000)))
            employees.append(next_id)
            next_id += 1
        elif roll < 80:
            victim = rng.choice(employees)
            out.append("FIRE %d" % victim)
        elif roll < 90:
            out.append(
                rng.choice(
                    [
                        "QUERY EMP",
                        "QUERY INV",
                        "QUERY LOWSTOCK %d" % rng.randrange(0, 30),
                        "QUERY EMPMIN %d" % rng.randrange(0, 90),
                        "QUERY SKU %s" % rng.choice(skus),
                    ]
                )
            )
        else:
            out.append(
                rng.choice(
                    [
                        "STATE",
                        "STATS",
                        "TOP %d" % (1 + rng.randrange(0, 8)),
                        "UNDO",
                    ]
                )
            )
    out.append("STATS")
    out.append("QUERY INV")
    return out


def stress_churn():
    """Interleaved add/update/delete/undo churn with adversarial errors."""
    rng = random.Random(SEED + 7)
    out = ["INIT 800000 250", "HIRE 1 base 40 5000", "BUY CORE 10 1000", "PRICE CORE 2000"]
    skus = ["CORE"]
    next_id = 2
    for _ in range(330):
        roll = rng.randrange(0, 12)
        if roll == 0:
            out.append("HIRE %d h%d %d %d" % (next_id, next_id, rng.randrange(0, 101), rng.randrange(0, 40000)))
            next_id += 1
        elif roll == 1:
            out.append("FIRE %d" % rng.randrange(1, max(2, next_id)))
        elif roll == 2:
            out.append("RAISE %d %d" % (rng.randrange(1, max(2, next_id)), rng.randrange(0, 60)))
        elif roll == 3:
            sku = "S%d" % (1 + rng.randrange(0, 6))
            out.append("BUY %s %d %d" % (sku, 1 + rng.randrange(0, 20), 100 + rng.randrange(0, 2000)))
            if sku not in skus:
                skus.append(sku)
        elif roll == 4:
            out.append("PRICE %s %d" % (rng.choice(skus), rng.randrange(0, 5000)))
        elif roll == 5:
            out.append("SELL %s %d" % (rng.choice(skus), 1 + rng.randrange(0, 12)))
        elif roll == 6:
            out.append("MARKET %d" % rng.randrange(0, 30000))
        elif roll == 7:
            out.append("STEP %d" % (1 + rng.randrange(0, 3)))
        elif roll == 8:
            out.append("UNDO")
        elif roll == 9:
            out.append(
                rng.choice(
                    [
                        "QUERY EMP",
                        "QUERY INV",
                        "QUERY LOWSTOCK %d" % rng.randrange(0, 20),
                        "QUERY EMPMIN %d" % rng.randrange(0, 90),
                    ]
                )
            )
        elif roll == 10:
            out.append(rng.choice(["STATE", "STATS", "TOP %d" % (1 + rng.randrange(0, 6))]))
        else:
            out.append(
                rng.choice(
                    [
                        "BUY BAD -1 100",
                        "HIRE 0 x 5 5",
                        "SELL MISSING 3",
                        "TOP 0",
                        "STEP 0",
                        "MARKET 999999999",
                    ]
                )
            )
    out.append("STATS")
    out.append("QUERY INV")
    return out


CASES = [
    ("01_smoke_basic", "smoke", "Minimal happy path over init, hire, buy, price, sell.", smoke_basic()),
    ("02_smoke_workflow", "smoke", "Full cycle with marketing, ticks, ranking and undo.", smoke_workflow()),
    ("03_func_staffing", "functional", "Hiring, raises, firing and duplicate id rejection.", func_staffing()),
    ("04_func_inventory", "functional", "Weighted cost basis and proportional basis removal.", func_inventory()),
    ("05_func_marketing_step", "functional", "Ad tiers, decay and per-tick demand sales.", func_marketing_step()),
    ("06_func_undo_chain", "functional", "Rollback chain across mixed mutations.", func_undo_chain()),
    ("07_func_ranking_ties", "functional", "Score ties broken by skill, salary then id.", func_ranking_ties()),
    ("08_func_filters", "functional", "Skill predicates and low-stock range scans.", func_filters()),
    ("09_func_stats_aggregates", "functional", "Mean, lower median, extremes and utilization.", func_stats_aggregates()),
    ("10_func_capacity_funds", "functional", "Exact cash and capacity equality boundaries.", func_capacity_funds()),
    ("11_edge_empty", "boundary", "Whitespace-only stdin produces no output.", edge_empty()),
    ("12_edge_thresholds", "boundary", "Exact <=, < and == sweeps on every numeric limit.", edge_thresholds()),
    ("13_edge_zero_neg", "boundary", "Zero capacity, signed tokens and overflow guards.", edge_zero_neg()),
    ("14_edge_single_and_ties", "boundary", "Single SKU with fully tied employees.", edge_single_and_ties()),
    ("15_cf_early_exits", "control_flow", "Guard clauses, repeated INIT and QUIT short-circuit.", cf_early_exits()),
    ("16_cf_loop_continue_break", "control_flow", "Tick loop continue/break paths plus top-k clamp.", cf_loop_continue_break()),
    ("17_err_syntax_args", "error_handling", "Arity failures for every family then recovery.", err_syntax()),
    ("18_err_domain_recovery", "error_handling", "Range and lookup failures each followed by valid input.", err_domain_recovery()),
    ("19_stress_scale", "stress", "600 deterministic commands on 20 staff and 12 SKUs.", stress_scale()),
    ("20_stress_adversarial_churn", "stress", "330 interleaved churn commands with errors and undo.", stress_churn()),
]


def main():
    """Write every .in file and the manifest, validating the suite shape."""
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    entries = []
    tags = {}
    for case_id, tag, description, lines in CASES:
        path = os.path.join(CASES_DIR, case_id + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        tags[tag] = tags.get(tag, 0) + 1
        entries.append(
            {
                "id": case_id,
                "tag": tag,
                "in_file": "cases/" + case_id + ".in",
                "out_file": "cases/" + case_id + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": description,
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d tags=%s" % (len(entries), sorted(tags.items())))


if __name__ == "__main__":
    main()
