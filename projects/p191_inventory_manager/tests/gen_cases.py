"""Deterministic semantic-preservation case generator (20 cases)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")


def gen_stress_scale(rng):
    skus = ["SKU%02d" % i for i in range(24)]
    lines = ["INIT 500000 8000"]
    for _ in range(690):
        roll = rng.random()
        sku = rng.choice(skus)
        if roll < 0.45:
            lines.append("BUY %s %d %d" % (sku, rng.randint(1, 30), rng.randint(50, 900)))
        elif roll < 0.85:
            lines.append("SELL %s %d %d" % (sku, rng.randint(1, 35), rng.randint(100, 900)))
        elif roll < 0.90:
            lines.append("UNDO")
        elif roll < 0.94:
            lines.append("QUERY %s" % sku)
        elif roll < 0.97:
            lines.append("RANK %d" % rng.randint(1, 30))
        elif roll < 0.99:
            lines.append("STATS")
        else:
            lines.append(rng.choice(["BUY %s 0 5" % sku, "SELL %s -1 5" % sku, "BOGUS 1 2"]))
    lines.append("STATS")
    return "\n".join(lines)


def gen_stress_churn(rng):
    skus = ["CH1", "CH2", "CH3", "CH4", "CH5"]
    lines = ["INIT 20000 600"]
    for _ in range(590):
        roll = rng.random()
        sku = rng.choice(skus)
        if roll < 0.28:
            lines.append("BUY %s %d %d" % (sku, rng.randint(1, 50), rng.randint(1, 200)))
        elif roll < 0.60:
            lines.append("SELL %s %d %d" % (sku, rng.randint(1, 60), rng.randint(1, 400)))
        elif roll < 0.78:
            lines.append("UNDO")
        elif roll < 0.84:
            lines.append("QUERY %s" % sku)
        elif roll < 0.90:
            lines.append("RANK %d" % rng.randint(1, 6))
        elif roll < 0.96:
            lines.append("STATS")
        else:
            lines.append(rng.choice(["BUY %s 1.5 4" % sku, "SELL %s 3 x" % sku,
                                     "INIT 900 40", "NOPE %s" % sku]))
    lines.append("QUIT")
    return "\n".join(lines)


STATIC = [
    ("01_smoke_basic", "smoke", "Basic init, buy, sell, query and stats flow",
     "INIT 100000 500\nBUY WIDGET 20 300\nSELL WIDGET 5 600\nQUERY WIDGET\nSTATS\nQUIT\n"),
    ("02_smoke_workflow", "smoke", "Two-SKU workflow with ranking and repeated undo",
     "INIT 200000 1000\nBUY A 50 200\nBUY B 30 400\nSELL A 20 350\nSELL B 40 700\n"
     "RANK 5\nSTATS\nUNDO\nQUERY B\nUNDO\nUNDO\nQUERY A\nSTATS\n"),
    ("03_func_weighted_avg", "functional", "Weighted average cost with floor division",
     "INIT 900000 2000\nBUY P1 10 100\nBUY P1 30 200\nQUERY P1\nBUY P1 60 300\n"
     "QUERY P1\nBUY P1 1 0\nQUERY P1\nSELL P1 50 400\nQUERY P1\nSTATS\n"),
    ("04_func_sell_stockout", "functional", "Partial, full and complete stockouts",
     "INIT 50000 1000\nBUY S1 10 100\nSELL S1 4 300\nSELL S1 8 300\nSELL S1 1 200\n"
     "QUERY S1\nSELL S2 5 900\nQUERY S2\nSTATS\n"),
    ("05_func_rank_tiebreak", "functional", "Revenue ties resolved by ascending SKU name",
     "INIT 400000 3000\nBUY ZED 10 100\nBUY ALPHA 10 100\nBUY BETA 10 100\n"
     "SELL ZED 5 200\nSELL ALPHA 5 200\nSELL BETA 4 250\nRANK 2\nRANK 10\nSTATS\n"
     "SELL BETA 1 0\nRANK 3\n"),
    ("06_func_undo_chain", "functional", "Chained undo restoring snapshots and history",
     "INIT 300000 800\nBUY U1 10 100\nBUY U1 10 300\nSELL U1 5 500\nUNDO\nQUERY U1\n"
     "UNDO\nQUERY U1\nBUY U2 4 700\nUNDO\nUNDO\nQUERY U1\nSTATS\nUNDO\n"),
    ("07_func_query_limits", "functional", "Query misses, malformed names and undo removal",
     "INIT 10000 100\nQUERY MISS\nBUY K 1 100\nQUERY K\nQUERY k\nQUERY AND_1\n"
     "QUERY toolongskuname\nQUERY BAD!\nQUERY\nRANK 1\nSTATS\nUNDO\nQUERY K\n"),
    ("08_func_guards", "functional", "Cash and capacity guards at exact limits",
     "INIT 10000 100\nBUY G 100 100\nQUERY G\nBUY G 1 0\nSELL G 100 150\n"
     "BUY G 101 1\nBUY G 99 1\nSTATS\nBUY G 2 2\nQUERY G\n"),
    ("09_func_stats_ratios", "functional", "Median cost parity and turnover basis points",
     "INIT 1000000 5000\nBUY M1 20 100\nBUY M2 40 300\nBUY M3 60 500\n"
     "SELL M1 15 250\nSELL M2 30 350\nSELL M3 10 600\nSTATS\nBUY M4 10 400\n"
     "STATS\nSELL M3 50 600\nSTATS\n"),
    ("10_func_cross_state", "functional", "INIT resets state, history and held stock",
     "INIT 1000 50\nBUY X 2 100\nSTATS\nINIT 5000 500\nQUERY X\nUNDO\nBUY X 5 200\n"
     "SELL X 2 400\nSTATS\nINIT 0 0\nSTATS\nQUERY X\nBUY Q 1 0\nUNDO\n"),
    ("11_edge_empty", "boundary", "Blank and whitespace-only stdin produces no output",
     "   \n\n\t\n \n"),
    ("12_edge_thresholds", "boundary", "Exact equality sweeps for cash and capacity",
     "INIT 0 0\nBUY Z 1 0\nQUERY Z\nSTATS\nINIT 100 1\nBUY T 1 0\nQUERY T\n"
     "SELL T 1 0\nSTATS\nINIT 5 5\nBUY T 1 5\nBUY T 4 0\nBUY T 1 0\nRANK 1\nSTATS\n"),
    ("13_edge_zero_neg_extremes", "boundary", "Zero, negative and 1e9 magnitude arguments",
     "INIT 0 0\nINIT -1 5\nINIT 5 -1\nINIT 1000000000 1000000000\nBUY S 1 1000000000\n"
     "QUERY S\nSELL S 1 1000000000\nSTATS\nBUY S 1000000 1000\nSELL S 999999 1\nSTATS\n"
     "UNDO\nQUERY S\nBUY S -5 10\nBUY S 5 -10\nRANK 0\nRANK -2\n"),
    ("14_edge_single_and_ties", "boundary", "Single SKU and zero-revenue name ordering",
     "INIT 100 10\nBUY ONE 1 5\nSELL ONE 1 9\nRANK 1\nSTATS\nINIT 9000 900\n"
     "BUY A1 1 1\nBUY A2 1 1\nBUY A_1 1 1\nBUY AA 1 1\nBUY a1 1 1\nRANK 5\nSTATS\n"
     "SELL a1 1 100\nRANK 2\nUNDO\nRANK 2\n"),
    ("15_cf_early_exits", "control_flow", "State guards, unknown verb then QUIT short-circuit",
     "QUERY X\nBUY X 1 1\nSTATS\nRANK 1\nUNDO\nQUITX\nINIT 900 90\nBUY X 3 10\nQUIT\n"
     "BUY X 2 2\nSTATS\nNOT_A_COMMAND\n"),
    ("16_cf_loop_continue_break", "control_flow", "Repeated drain loops and undo exhaustion",
     "INIT 100000 400\nBUY L1 10 100\nBUY L2 20 200\nBUY L3 5 300\n"
     "SELL L1 12 400\nSELL L2 5 500\nSELL L3 9 600\nUNDO\nUNDO\nQUERY L3\n"
     "SELL L3 5 600\nSELL L3 5 600\nQUERY L3\nRANK 9\nUNDO\nUNDO\nUNDO\nUNDO\nUNDO\n"
     "UNDO\nSTATS\n"),
    ("17_err_syntax_args", "error_handling", "Unknown verbs, arity and integer literal errors",
     "FOO BAR\ninit 100 10\nINIT\nINIT 100\nINIT 100 20 30\nINIT abc 10\nINIT 1e3 10\n"
     "INIT 10.5 10\nINIT +100 10\nBUY\nBUY S\nBUY S 2\nBUY S 2 3 4\nBUY S x 3\n"
     "BUY S 2 3.5\nBUY S! 2 3\nBUY THISISWAYTOOLONG 2 3\nSELL s 1 2\nQUERY s\n"
     "RANK\nRANK 1 2\nRANK q\nUNDO 1\nSTATS 1\n"),
    ("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery",
     "INIT 1000 50\nBUY A 10 200\nBUY A 60 10\nBUY A 0 5\nBUY A -3 5\n"
     "BUY A 3 1000000001\nQUERY ZZ\nUNDO\nBUY A 5 100\nSELL A 10 300\nQUERY A\n"
     "UNDO\nQUERY A\nSELL A 5 0\nSTATS\nRANK 2\nQUIT\n"),
]


def main():
    rng = random.Random(2026)
    cases = list(STATIC)
    cases.append(("19_stress_scale", "stress", "700 deterministic mixed operations",
                  gen_stress_scale(rng)))
    cases.append(("20_stress_adversarial_churn", "stress", "600 interleaved churn/undo/reset ops",
                  gen_stress_churn(rng)))
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for cid, tag, desc, text in cases:
        path = os.path.join(CASES, cid + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text if text.endswith("\n") else text + "\n")
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p191_inventory_manager",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
