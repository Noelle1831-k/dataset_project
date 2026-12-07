"""Deterministic case generator for the Sales Performance Analyzer.

Writes tests/cases/*.in and tests/manifest.json. Every case is expressible with
exact integer arithmetic so all four language ports must agree bit for bit.
"""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
TASK_ID = "p225_sales_performance_analyzer"
SEED = 7777

CASES = []


def case(cid, tag, lines, description):
    """Register one case body for later emission."""
    CASES.append({
        "id": cid,
        "tag": tag,
        "body": lines,
        "description": description,
    })


def emit(prefix, rep, region, amount, units):
    """Single REGISTER command line."""
    return "REGISTER id=%s rep=%s region=%s amount=%d units=%d" % (prefix, rep, region, amount, units)


def seed_deals(count, amount_base=10000):
    """A small deterministic ladder of deals used by several cases."""
    regions = ("NORTH", "SOUTH", "EAST", "WEST")
    reps = ("ann", "bob", "cy", "dee")
    out = []
    for index in range(count):
        out.append(emit("D%02d" % index, reps[index % 4], regions[index % 4],
                        amount_base * (index + 1), index + 1))
    return out


# --- smoke -----------------------------------------------------------------
case("01_smoke_basic", "smoke", [
    "REGISTER id=D1 rep=ann region=NORTH amount=150000 units=3",
    "INSPECT id=D1",
    "CLOSE id=D1",
    "REPORT",
    "EXIT",
], "Register, inspect, close and report a single deal.")

case("02_smoke_workflow", "smoke", [
    "",
    *seed_deals(4),
    "CLOSE id=D00",
    "CLOSE id=D01",
    "FILTER status=CLOSED",
    "LEADERBOARD k=2",
    "REPORT",
    "QUIT",
    "REGISTER id=LATE rep=zed region=WEST amount=1 units=1",
], "End-to-end happy path terminated by QUIT; trailing command ignored.")

# --- functional ------------------------------------------------------------
case("03_func_register_inspect", "functional", [
    "",
    *seed_deals(5),
    "INSPECT id=D00",
    "INSPECT id=D02",
    "INSPECT id=D04",
    "REPORT",
    "",
    "EXIT",
], "Registration ordering and INSPECT rendering for every region.")

case("04_func_lifecycle_close_refund", "functional", [
    *seed_deals(4),
    "CLOSE id=D00",
    "CLOSE id=D01",
    "REFUND id=D00",
    "REFUND id=D01",
    "REPORT",
    "FILTER status=REFUNDED",
    "FILTER status=CLOSED",
    "EXIT",
], "Both deals closed then refunded; revenue must fall back to zero.")

case("05_func_filter_predicates", "functional", [
    *seed_deals(8),
    "CLOSE id=D00",
    "CLOSE id=D03",
    "CLOSE id=D04",
    "FILTER region=SOUTH",
    "FILTER status=OPEN min=30000 max=60000",
    "FILTER region=EAST status=OPEN",
    "FILTER min=0 max=0",
    "FILTER status=CLOSED sort=amount desc=1",
    "EXIT",
], "Predicate combinations over region, status and amount windows.")

case("06_func_sort_tiebreak", "functional", [
    "REGISTER id=B2 rep=zoe region=EAST amount=50000 units=4",
    "REGISTER id=B1 rep=amy region=EAST amount=50000 units=4",
    "REGISTER id=A9 rep=amy region=WEST amount=50000 units=2",
    "REGISTER id=C3 rep=kim region=SOUTH amount=90000 units=4",
    "REGISTER id=A1 rep=kim region=NORTH amount=10000 units=9",
    "FILTER sort=amount",
    "FILTER sort=amount desc=1",
    "FILTER sort=units desc=1",
    "FILTER sort=rep",
    "FILTER sort=id desc=1",
    "EXIT",
], "Equal primary keys must fall back to ascending id ordering.")

case("07_func_leaderboard_ranking", "functional", [
    *seed_deals(6),
    "CLOSE id=D00",
    "CLOSE id=D01",
    "CLOSE id=D02",
    "CLOSE id=D03",
    "CLOSE id=D04",
    "REFUND id=D04",
    "LEADERBOARD k=4",
    "LEADERBOARD k=1",
    "EXIT",
], "Revenue ties broken by closed-deal count then rep name.")

case("08_func_report_metrics", "functional", [
    "REGISTER id=M1 rep=ann region=NORTH amount=10000 units=1",
    "REGISTER id=M2 rep=ann region=NORTH amount=20000 units=1",
    "REGISTER id=M3 rep=ann region=NORTH amount=90000 units=1",
    "REGISTER id=M4 rep=ann region=NORTH amount=60000 units=1",
    "REGISTER id=M5 rep=ann region=NORTH amount=30000 units=1",
    "CLOSE id=M1",
    "CLOSE id=M2",
    "CLOSE id=M3",
    "CLOSE id=M4",
    "CLOSE id=M5",
    "REPORT",
    "REGISTER id=M6 rep=bo region=NORTH amount=500000 units=3",
    "CLOSE id=M6",
    "REPORT",
    "REFUND id=M3",
    "REPORT",
    "EXIT",
], "Median with odd then even count plus the 3x mean outlier rule.")

case("09_func_rollback_chain", "functional", [
    *seed_deals(3),
    "CLOSE id=D00",
    "CLOSE id=D01",
    "REPORT",
    "ROLLBACK n=1",
    "REPORT",
    "ROLLBACK n=2",
    "REPORT",
    "LEADERBOARD k=3",
    "EXIT",
], "Chained rollbacks restore progressively older snapshots.")

case("10_func_cross_state", "functional", [
    "REGISTER id=X1 rep=nina region=WEST amount=250000 units=5",
    "CLOSE id=X1",
    "REGISTER id=X2 rep=nina region=WEST amount=250000 units=5",
    "CLOSE id=X2",
    "LEADERBOARD k=2",
    "ROLLBACK n=1",
    "CLOSE id=X2",
    "REFUND id=X1",
    "REPORT",
    "FILTER region=WEST",
    "EXIT",
], "Rollback then replay with an opposite life-cycle decision.")

# --- boundary --------------------------------------------------------------
case("11_edge_empty", "boundary", [
    "",
    "",
    "REPORT",
    "FILTER",
    "LEADERBOARD k=5",
    "ROLLBACK n=1",
    "EXIT",
], "Empty registry: zeroed report, COUNT 0, empty board, EMPTY rollback.")

case("12_edge_thresholds", "boundary", [
    "REGISTER id=T1 rep=ann region=NORTH amount=0 units=1",
    "REGISTER id=T2 rep=bob region=NORTH amount=100 units=1",
    "REGISTER id=T3 rep=cy region=NORTH amount=100 units=1",
    "REGISTER id=T4 rep=dee region=NORTH amount=200 units=1",
    "FILTER min=100 max=100",
    "FILTER min=101 max=199",
    "FILTER max=99",
    "FILTER min=0 max=0",
    "FILTER limit=1",
    "FILTER limit=50",
    "CLOSE id=T1",
    "CLOSE id=T2",
    "CLOSE id=T3",
    "REPORT",
    "EXIT",
], "Exact equality at min/max bounds and limit endpoints.")

case("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER id=N1 rep=ann region=NORTH amount=9999999 units=9999",
    "CLOSE id=N1",
    "REPORT",
    "FILTER min=-1",
    "REGISTER id=N2 rep=bob region=NORTH amount=-1 units=1",
    "REGISTER id=N3 rep=bob region=NORTH amount=10000000 units=1",
    "REGISTER id=N4 rep=bob region=NORTH amount=10 units=0",
    "REGISTER id=N5 rep=bob region=NORTH amount=10 units=10000",
    "REGISTER id=N6 rep=bob region=NORTH amount=00010 units=1",
    "REGISTER id=N7 rep=bob region=NORTH amount=0010 units=1",
    "ROLLBACK n=0",
    "ROLLBACK n=51",
    "FILTER sort=bogus",
    "FILTER desc=2",
    "REPORT",
    "EXIT",
], "Leading-zero padding, negative and just-over-limit arguments are rejected.")

case("14_edge_single_and_ties", "boundary", [
    "REGISTER id=S1 rep=ann region=SOUTH amount=5000 units=1",
    "CLOSE id=S1",
    "REPORT",
    "LEADERBOARD k=20",
    "FILTER",
    "FILTER sort=rep desc=1",
    "REGISTER id=S2 rep=ann region=SOUTH amount=5000 units=1",
    "REGISTER id=S0 rep=ann region=SOUTH amount=5000 units=1",
    "CLOSE id=S2",
    "CLOSE id=S0",
    "REPORT",
    "LEADERBOARD k=3",
    "EXIT",
], "Single-deal board then three identical deals under one rep.")

# --- control flow ----------------------------------------------------------
case("15_cf_early_exits", "control_flow", [
    "REGISTER id=E1 rep=ann region=NORTH amount=7000 units=2",
    "EXIT",
    "REGISTER id=E2 rep=bob region=NORTH amount=7000 units=2",
], "EXIT stops the loop immediately and later input is never parsed.")

case("16_cf_loop_continue_break", "control_flow", [
    "REGISTER id=C1 rep=ann region=NORTH amount=10 units=1",
    "   ",
    "CLOSE id=C1",
    "FILTER status=OPEN",
    "CLOSE id=C1",
    "FILTER status=CLOSED",
    "REFUND id=C1",
    "REFUND id=C1",
    "REPORT",
    "QUIT",
    "REPORT",
], "Blank lines skipped and state errors short-circuit each command.")

case("17_err_syntax_args", "error_handling", [
    "HELLO",
    "REGISTER",
    "REGISTER id=",
    "REGISTER id=R1 region=NORTH",
    "REGISTER id=R1 rep=ann region=NORTH amount=10 units=1 extra=2",
    "REGISTER id=R1 id=R2 rep=ann region=NORTH amount=10 units=1",
    "REGISTER id=R1 rep=ann region=MOON amount=10 units=1",
    "REGISTER id=R1 rep=ann region=NORTH amount=1.5 units=1",
    "REGISTER id=R1 rep=ann region=NORTH amount=10 units=",
    "CLOSE",
    "CLOSE id",
    "FILTER region",
    "FILTER min=5 max=1",
    "LEADERBOARD k=0",
    "LEADERBOARD k=21",
    "LEADERBOARD",
    "EXIT",
], "Malformed verbs, missing keys, duplicates and bad numerics.")

case("18_err_domain_recovery", "error_handling", [
    "CLOSE id=ghost",
    "REFUND id=ghost",
    "INSPECT id=ghost",
    "REGISTER id=G1 rep=ann region=NORTH amount=4000 units=4",
    "REGISTER id=G1 rep=bob region=SOUTH amount=1 units=1",
    "REFUND id=G1",
    "CLOSE id=G1",
    "REFUND id=G1",
    "INSPECT id=G1",
    "REGISTER id=G2 rep=bob region=SOUTH amount=6000 units=6",
    "CLOSE id=G2",
    "REPORT",
    "EXIT",
], "Domain errors are followed by successful recovery commands.")

case("21_func_region_sweep", "functional", [
    *seed_deals(12),
    "CLOSE id=D01",
    "CLOSE id=D05",
    "CLOSE id=D09",
    "FILTER region=NORTH",
    "FILTER region=SOUTH sort=amount desc=1",
    "FILTER region=EAST status=CLOSED",
    "FILTER region=WEST status=OPEN sort=units",
    "FILTER region=south",
    "FILTER status=refunded",
    "EXIT",
], "Region sweep across all four territories with mixed sort orders.")

case("22_edge_limit_caps", "boundary", [
    *seed_deals(10),
    "FILTER limit=1",
    "FILTER limit=50",
    "FILTER limit=0",
    "FILTER limit=51",
    "ROLLBACK n=50",
    "REPORT",
    "EXIT",
], "Documented limit and rollback-depth caps are enforced exactly.")

# --- stress ----------------------------------------------------------------
def stress_scale():
    """600 deterministic commands exercising the whole command surface."""
    rng = random.Random(SEED)
    regions = ("NORTH", "SOUTH", "EAST", "WEST")
    reps = ("ann", "bob", "cy", "dee", "eli", "fay")
    lines = []
    for step in range(600):
        slot = step % 90
        draw = rng.randint(0, 99)
        if draw < 34:
            lines.append(emit("D%03d" % slot, reps[rng.randint(0, 5)], regions[rng.randint(0, 3)],
                              rng.randint(0, 999999), rng.randint(1, 40)))
        elif draw < 72:
            lines.append("CLOSE id=D%03d" % slot)
        elif draw < 84:
            lines.append("REFUND id=D%03d" % slot)
        elif draw < 90:
            lines.append("FILTER sort=amount desc=%d limit=%d" % (rng.randint(0, 1), rng.randint(1, 8)))
        elif draw < 95:
            lines.append("REPORT")
        else:
            lines.append("LEADERBOARD k=%d" % rng.randint(1, 5))
    lines.append("ROLLBACK n=9")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def stress_churn():
    """400 commands interleaving create, update, remove, rollback and query."""
    rng = random.Random(SEED + 1)
    regions = ("NORTH", "SOUTH", "EAST", "WEST")
    reps = ("ann", "bob", "cy", "dee")
    lines = []
    for cycle in range(80):
        slot = cycle % 24
        lines.append(emit("C%02d" % slot, reps[cycle % 4], regions[cycle % 4],
                          rng.randint(0, 400000), rng.randint(1, 30)))
        lines.append("CLOSE id=C%02d" % slot)
        lines.append("INSPECT id=C%02d" % slot)
        lines.append("REFUND id=C%02d" % ((cycle + 5) % 24))
        lines.append("ROLLBACK n=%d" % (1 + cycle % 3))
        draw = rng.randint(0, 3)
        if draw == 0:
            lines.append("FILTER status=CLOSED sort=amount desc=1 limit=5")
        elif draw == 1:
            lines.append("LEADERBOARD k=4")
        elif draw == 2:
            lines.append("REPORT")
        else:
            lines.append("FILTER region=%s min=%d" % (regions[cycle % 4], rng.randint(0, 100000)))
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


case("19_stress_scale", "stress", stress_scale(),
     "600 seeded commands mixing registration, close, refund and analysis.")
case("20_stress_adversarial_churn", "stress", stress_churn(),
     "80 churn cycles interleaving rollback with live queries.")


def main():
    """Emit the input fixtures and the manifest that references them."""
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for item in CASES:
        in_name = item["id"] + ".in"
        in_path = os.path.join(CASES_DIR, in_name)
        body = "\n".join(item["body"]) + "\n"
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(body)
        entries.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 3000 if item["tag"] == "stress" else 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d" % len(entries))


if __name__ == "__main__":
    main()
