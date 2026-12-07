"""Deterministic case generator for the retail manager engine (20 cases)."""

import json
import os
import random

TESTS = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(TESTS, "cases")
PROJECT = os.path.dirname(TESTS)

CASES_LIST = []


def add(cid, tag, text, description):
    if not text.endswith("\n"):
        text = text + "\n"
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES_LIST.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def build():
    add(
        "01_smoke_basic",
        "smoke",
        """INIT 5000 50
STOCK apple 10 100
PRICE apple 200
REPORT QUERY apple
REPORT STATE
REPORT LIST
QUIT
""",
        "Initialize, stock one SKU, price it and read state/list/query.",
    )
    add(
        "02_smoke_workflow",
        "smoke",
        """INIT 20000 200
STOCK tea 40 50
STOCK mug 25 120
PRICE tea 100
PRICE mug 300
STAFF alice 80
STAFF bob 60
STEP 3
REPORT STATS
REPORT RANK 3
QUIT
""",
        "Two-SKU store with staff advanced three days and reported.",
    )
    add(
        "03_func_inventory",
        "functional",
        """INIT 30000 300
STOCK pen 100 20
STOCK pen 100 30
REPORT QUERY pen
STOCK pad 50 100
STOCK pad 50 200
REPORT QUERY pad
STOCK ink 100 5
REPORT QUERY ink
REPORT STATE
STOCK pen 100 25
REPORT LIST
QUIT
""",
        "Weighted-average restocking, exact capacity saturation and overflow.",
    )
    add(
        "04_func_pricing",
        "functional",
        """INIT 10000 100
STOCK a 10 100
PRICE a 150
STOCK a 10 200
REPORT QUERY a
PRICE a 400
STEP 1
REPORT QUERY a
PRICE a 100
STEP 1
REPORT QUERY a
REPORT STATS
QUIT
""",
        "Price changes before and after demand, per-unit profit recomputation.",
    )
    add(
        "05_func_staffing",
        "functional",
        """INIT 12000 50
STAFF s1 100
STAFF s2 50
STAFF s3 25
STAFF s4 25
STAFF s5 25
STAFF s6 25
STAFF s7 10
REPORT STATE
STEP 2
REPORT STATS
STAFF s1 0
STAFF s1 0
STAFF s1 200
REPORT STATE
REPORT STATS
QUIT
""",
        "Hire six, reject the seventh, fire, re-hire and check wage ledger.",
    )
    add(
        "06_func_step_demand",
        "functional",
        """INIT 50000 400
STOCK cheap 50 100
PRICE cheap 150
STOCK norm 50 100
PRICE norm 200
STOCK mid 50 100
PRICE mid 300
STOCK luxury 50 100
PRICE luxury 301
STOCK loss 50 100
PRICE loss 90
STAFF e1 40
STAFF e2 40
STEP 4
REPORT LIST
REPORT STATS
REPORT STATE
QUIT
""",
        "All four markup bands plus a below-cost price and staff demand bonus.",
    )
    add(
        "07_func_undo",
        "functional",
        """INIT 5000 20
UNDO
STOCK a 5 10
UNDO
REPORT LIST
STOCK a 5 10
PRICE a 30
UNDO
REPORT QUERY a
STAFF x 20
UNDO
REPORT STATE
STEP 2
UNDO
REPORT STATE
UNDO
UNDO
UNDO
REPORT STATE
QUIT
""",
        "Undo every mutation kind, drain the stack and verify NO_UNDO.",
    )
    add(
        "08_func_reporting",
        "functional",
        """INIT 9000 80
STOCK b 10 50
STOCK a 10 50
STOCK c 10 50
PRICE b 100
PRICE c 200
STAFF z 30
STEP 2
REPORT LIST
REPORT STATS
REPORT STATE
REPORT RANK 2
QUIT
""",
        "Id-sorted listing, unsold SKU in stats, aggregate mean and median.",
    )
    add(
        "09_func_ranking_ties",
        "functional",
        """INIT 10000 100
STOCK aa 10 10
STOCK bb 10 10
STOCK cc 10 10
PRICE aa 20
PRICE bb 20
PRICE cc 20
STEP 1
REPORT RANK 3
PRICE cc 30
STEP 1
REPORT RANK 2
REPORT RANK 20
QUIT
""",
        "Equal profit and revenue ties resolve by ascending SKU id.",
    )
    add(
        "10_func_cross_command",
        "functional",
        """INIT 20000 120
STOCK x 20 50
STOCK y 20 80
PRICE x 100
STEP 1
PRICE y 160
STEP 2
REPORT RANK 2
UNDO
STOCK x 10 70
REPORT QUERY x
STEP 1
REPORT STATS
REPORT STATE
QUIT
""",
        "Interleaved stock/price/step/undo keeps ledger and stock consistent.",
    )
    add(
        "11_edge_empty",
        "boundary",
        """
   
\t
QUIT
""",
        "Blank and whitespace-only lines are ignored before QUIT.",
    )
    add(
        "12_edge_thresholds",
        "boundary",
        """INIT 100000 1000
STOCK t1 10 100
PRICE t1 150
STOCK t2 10 100
PRICE t2 200
STOCK t3 10 100
PRICE t3 300
STOCK t4 10 100
PRICE t4 301
STAFF s 10
STEP 30
REPORT LIST
REPORT STATS
PRICE t1 100000
PRICE t2 0
PRICE t3 100001
STEP 31
STEP 0
STEP -1
REPORT STATE
QUIT
""",
        "Exact basis-point band edges and inclusive/exclusive numeric limits.",
    )
    add(
        "13_edge_zero_neg_extremes",
        "boundary",
        """INIT 0 1
REPORT STATE
STOCK x 1 5
STOCK x 1 0
STOCK x 0 10
STOCK x -1 10
PRICE x -5
STEP 0
STEP -2
INIT 1 1
STOCK y 1 1
PRICE y 100000
STEP 30
REPORT LIST
REPORT STATS
REPORT STATE
QUIT
""",
        "Zero cash, one-unit shelf, negative arguments and maximum price.",
    )
    add(
        "14_edge_single_and_ties",
        "boundary",
        """INIT 1000 5
STOCK only 5 10
PRICE only 11
STAFF a 1
STAFF b 1
STEP 1
REPORT RANK 1
REPORT RANK 2
REPORT LIST
STAFF c 1
STAFF d 1
STAFF e 1
STAFF f 1
STAFF g 1
REPORT STATE
REPORT STATS
QUIT
""",
        "Single SKU, single shelf, rank truncation and the six-staff cap.",
    )
    add(
        "15_cf_early_exits",
        "control_flow",
        """REPORT STATE
STOCK z 1 1
INIT 100 10
STEP 2
REPORT LIST
QUIT
STOCK ignored 1 1
REPORT STATE
""",
        "Guard clause before INIT and QUIT short-circuiting later commands.",
    )
    add(
        "16_cf_loop_continue_break",
        "control_flow",
        """INIT 1000 50
STOCK unpriced 10 10
STOCK empty 10 10
PRICE empty 20
STEP 1
REPORT LIST
STOCK sale 20 40
PRICE sale 100
STAFF w 300
STEP 10
REPORT STATE
STEP 1
UNDO
REPORT STATE
STAFF w 0
STEP 5
REPORT STATS
QUIT
""",
        "Skips zero-price/zero-stock SKUs, bankrupt break, undo recovery.",
    )
    add(
        "17_err_syntax_args",
        "error_handling",
        """BOGUS
INIT
INIT 100
INIT 100 10 extra
INIT abc 10
INIT 100 -5
STOCK
STOCK a
STOCK a 10
STOCK a ten 5
STOCK a 10 five
PRICE
PRICE a
REPORT
REPORT NOPE
REPORT QUERY
REPORT RANK
REPORT RANK x
UNDO extra
INIT 500 20
STOCK ok 2 5
QUIT
""",
        "Malformed verbs, arity, integer syntax and report modes recover.",
    )
    add(
        "18_err_domain_recovery",
        "error_handling",
        """INIT 1000 10
PRICE ghost 10
STAFF e1 10
STAFF e1 0
STAFF e1 0
STOCK a 20 50
INIT 500 10
STOCK a 10 20
STOCK a 10 20
STOCK a 1 20
PRICE a 0
UNDO
REPORT QUERY a
UNDO
REPORT QUERY a
STEP 1
REPORT STATS
QUIT
""",
        "NO_SKU/NO_EMP/CAPACITY/CASH/ARG errors followed by valid recovery.",
    )

    rng = random.Random(2026)
    ids = ["sku_a", "sku_b", "sku_c", "sku_d", "sku_e", "sku_f"]
    emps = ["emp_1", "emp_2", "emp_3", "emp_4"]
    lines = ["INIT 60000 500"]
    for _ in range(150):
        lines.append("STOCK %s %d %d" % (rng.choice(ids), rng.randint(1, 20), rng.randint(5, 60)))
    for sku in ids:
        lines.append("PRICE %s %d" % (sku, rng.randint(20, 140)))
    for emp in emps:
        lines.append("STAFF %s %d" % (emp, rng.randint(5, 80)))
    for step in range(330):
        pick = rng.randint(0, 9)
        if pick <= 3:
            lines.append("STEP %d" % rng.randint(1, 3))
        elif pick <= 5:
            sku = rng.choice(ids)
            lines.append("STOCK %s %d %d" % (sku, rng.randint(1, 15), rng.randint(5, 60)))
        elif pick <= 7:
            lines.append("PRICE %s %d" % (rng.choice(ids), rng.randint(10, 200)))
        elif pick == 8:
            lines.append("UNDO")
        else:
            lines.append("REPORT %s" % rng.choice(["STATE", "LIST", "STATS", "RANK 3"]))
    lines.append("REPORT STATS")
    lines.append("REPORT RANK 20")
    lines.append("REPORT STATE")
    lines.append("QUIT")
    add(
        "19_stress_scale",
        "stress",
        "\n".join(lines),
        "Deterministic 500+ command scale run with periodic undo and reports.",
    )

    churn = ["INIT 40000 300"]
    for round_index in range(120):
        sku = ids[round_index % len(ids)]
        emp = emps[round_index % len(emps)]
        choice = rng.randint(0, 7)
        if choice == 0:
            churn.append("STOCK %s %d %d" % (sku, rng.randint(1, 12), rng.randint(5, 90)))
        elif choice == 1:
            churn.append("PRICE %s %d" % (sku, rng.randint(10, 250)))
        elif choice == 2:
            churn.append("STAFF %s %d" % (emp, rng.randint(0, 70)))
        elif choice == 3:
            churn.append("STEP %d" % rng.randint(1, 4))
        elif choice == 4:
            churn.append("UNDO")
        elif choice == 5:
            churn.append("REPORT QUERY %s" % sku)
        elif choice == 6:
            churn.append("STOCK %s %d %d" % (rng.choice(ids), rng.randint(-2, 25), rng.randint(1, 120)))
        else:
            churn.append("REPORT %s" % rng.choice(["STATE", "LIST", "STATS", "RANK 4"]))
        if round_index % 15 == 0:
            churn.append("REPORT STATS")
    churn.append("REPORT RANK 20")
    churn.append("REPORT STATE")
    churn.append("QUIT")
    add(
        "20_stress_adversarial_churn",
        "stress",
        "\n".join(churn),
        "Adversarial add/price/staff/step/undo/query churn with bad args mixed in.",
    )


def main():
    os.makedirs(CASES, exist_ok=True)
    build()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p107_retail_manager",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    path = os.path.join(TESTS, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES_LIST))


if __name__ == "__main__":
    main()
