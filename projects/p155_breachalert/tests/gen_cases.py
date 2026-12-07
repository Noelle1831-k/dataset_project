"""Generate the deterministic BreachAlert semantic-preservation suite."""

import json
import os
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
rng = random.Random(2026)
MANIFEST = []


def case(cid, tag, lines, desc):
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / (cid + ".in")).write_text("\n".join(lines) + "\n", encoding="utf-8")
    MANIFEST.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def basic_cases():
    case("01_smoke_basic", "smoke", [
        "ADD 1 3 4500 host_a OPEN",
        "ADD 2 5 9500 host_b OPEN",
        "TOP 3",
        "STATS",
    ], "Two incidents, ranking and aggregate summary.")
    case("02_smoke_workflow", "smoke", [
        "ADD 10 2 3000 db_01 TRIAGED",
        "UPDATE 10 4 8800 OPEN",
        "ALERTS",
        "UNDO",
        "ALERTS",
        "QUERY * 8000",
        "DEL 10",
        "QUERY * 0",
    ], "Update, alert feed, undo, delete workflow.")


def functional_cases():
    case("03_func_crud_lifecycle", "functional", [
        "ADD 5 2 1200 srv_a OPEN",
        "ADD 2 4 7700 srv_b TRIAGED",
        "ADD 8 1 100 srv_c CLOSED",
        "UPDATE 2 5 9900 OPEN",
        "DEL 8",
        "QUERY * 0",
        "TOP 5",
        "UNDO",
        "QUERY * 0",
    ], "Create, update, delete and rollback one delete.")
    case("04_func_query_filters", "functional", [
        "ADD 1 1 2500 a_one OPEN",
        "ADD 2 2 5000 b_two TRIAGED",
        "ADD 3 3 7500 c_three CLOSED",
        "ADD 4 4 9000 d_four OPEN",
        "ADD 5 5 10000 e_five TRIAGED",
        "QUERY OPEN 0",
        "QUERY TRIAGED 5000",
        "QUERY CLOSED 0",
        "QUERY ANY 7500",
        "QUERY * 9001",
    ], "Every state filter and inclusive min-risk boundary.")
    case("05_func_ranking_ties", "functional", [
        "ADD 9 3 8000 tie_a OPEN",
        "ADD 4 3 8000 tie_b OPEN",
        "ADD 6 5 8000 tie_c OPEN",
        "ADD 1 2 9999 low_id OPEN",
        "ADD 7 1 8000 tie_d OPEN",
        "TOP 10",
        "TOP 0",
        "TOP 4",
        "TOP 2",
    ], "Risk, severity, id tie-breaking and clamped k.")
    case("06_func_stats_integer", "functional", [
        "ADD 1 2 101 x1 OPEN",
        "ADD 2 3 202 x2 TRIAGED",
        "ADD 3 4 303 x3 CLOSED",
        "ADD 4 5 904 x4 OPEN",
        "STATS",
        "UPDATE 1 1 10000 x1 OPEN",
        "STATS",
        "DEL 4",
        "STATS",
    ], "Floor mean, even/odd median and state counts.")
    case("07_func_scan_prefix", "functional", [
        "ADD 1 2 400 web-1 OPEN",
        "ADD 2 3 6600 web_2 OPEN",
        "ADD 3 4 8800 web-3 CLOSED",
        "ADD 4 1 9900 api_9 TRIAGED",
        "ADD 5 5 9000 db0 OPEN",
        "SCAN web 0",
        "SCAN web 5000",
        "SCAN api 10000",
        "SCAN z 0",
    ], "Asset prefix scans with risk ordering and empty hits.")
    case("08_func_undo_single", "functional", [
        "ADD 1 2 500 svc OPEN",
        "UPDATE 1 4 9100 OPEN",
        "UNDO",
        "QUERY * 0",
        "DEL 1",
        "UNDO",
        "ALERTS",
        "UNDO",
        "UNDO",
    ], "Undo update, delete, add and the empty-history error.")
    case("09_func_undo_chain", "functional", [
        "ADD 1 1 100 n1 OPEN",
        "ADD 2 2 200 n2 OPEN",
        "ADD 3 3 300 n3 OPEN",
        "UPDATE 2 5 9500 n2 OPEN",
        "DEL 3",
        "ADD 4 4 9000 n4 OPEN",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
    ], "Deep inverse replay across mixed mutation types.")
    case("10_func_cross_command", "functional", [
        "ADD 11 2 4300 host_x TRIAGED",
        "ADD 12 5 9200 host_y OPEN",
        "TOP 2",
        "ALERTS",
        "SCAN host 0",
        "UPDATE 11 4 8900 OPEN",
        "STATS",
        "QUERY OPEN 8900",
        "UNDO",
        "DEL 12",
        "SCAN host 0",
        "STATS",
    ], "Cross-command state interactions after undo and delete.")


def boundary_cases():
    case("11_edge_empty", "boundary", ["", "   ", "\t", "    \t   "],
         "Whitespace-only input produces no output.")
    case("12_edge_thresholds", "boundary", [
        "ADD 1 1 0 edge_0 OPEN",
        "ADD 2 5 8999 edge_88 OPEN",
        "ADD 3 1 9000 edge_90 OPEN",
        "ADD 4 5 10000 edge_100 OPEN",
        "ADD 1000000 3 500 edge_max OPEN",
        "QUERY OPEN 8999",
        "QUERY OPEN 9000",
        "QUERY OPEN 10000",
        "ALERTS",
        "TOP 2",
        "QUERY open 0",
    ], "Exact risk thresholds, id bound and lowercase state.")
    case("13_edge_zero_neg_extremes", "boundary", [
        "ADD 0 3 100 bad_id OPEN",
        "ADD -1 3 100 bad_id OPEN",
        "ADD 1 0 0 sev_zero OPEN",
        "ADD 2 6 10000 sev_six OPEN",
        "ADD 3 1 -1 neg_risk OPEN",
        "ADD 4 1 10001 over_risk OPEN",
        "ADD 5 1 0 min_ok CLOSED",
        "TOP 0",
        "STATS",
        "UNDO",
        "QUERY * 0",
    ], "Zero, negative and out-of-range numeric boundaries.")
    case("14_edge_single_and_ties", "boundary", [
        "ADD 42 3 777 only OPEN",
        "TOP 1",
        "STATS",
        "ADD 43 3 777 tie OPEN",
        "ADD 44 2 777 tie OPEN",
        "TOP 3",
        "STATS",
        "QUERY OPEN 777",
        "QUERY OPEN 778",
    ], "Single-incident median and complete ranking ties.")


def control_cases():
    case("15_cf_early_exits", "control_flow", [
        "ADD 1 2 300 aa OPEN",
        "QUERY OPEN 0",
        "BOGUS 1 2",
        "ADD 2 nope 100 bb OPEN",
        "UPDATE 99 3 100 OPEN",
        "ADD 2 3 100 bb OPEN",
        "TOP 1",
        "QUIT",
        "ADD 3 5 9999 cc OPEN",
        "STATS",
    ], "Guard clauses, invalid arity and QUIT early exit.")
    case("16_cf_loop_continue_break", "control_flow", [
        "ADD 1 1 10 app_a OPEN",
        "ADD 2 2 20 app_b OPEN",
        "ADD 3 3 30 web_a OPEN",
        "ADD 4 4 40 web_b OPEN",
        "ADD 5 5 50 db_a OPEN",
        "ADD 6 1 60 db_b TRIAGED",
        "QUERY OPEN 30",
        "SCAN app 15",
        "SCAN app 35",
        "SCAN db 1",
        "TOP 3",
        "STATS",
        "ALERTS",
    ], "Filter continues, prefix mismatches and bounded loops.")
    case("21_cf_guard_alternation", "control_flow", [
        "ADD 1 4 9000 flip OPEN",
        "ADD 2 4 9100 stay OPEN",
        "UPDATE 1 4 9000 CLOSED",
        "ALERTS",
        "QUERY CLOSED 0",
        "UPDATE 1 5 10000 OPEN",
        "ALERTS",
        "UPDATE 2 5 10000 TRIAGED",
        "ALERTS",
        "QUERY OPEN 9999",
        "UNDO",
        "ALERTS",
    ], "Alternating compound guards on state and risk.")


def error_cases():
    case("17_err_syntax_args", "error_handling", [
        "ADD 1 2 3",
        "ADD 1 2 700 asset OPEN extra",
        "UPDATE 1 2",
        "DEL",
        "QUERY OPEN",
        "SCAN web",
        "TOP",
        "STATS 1",
        "ALERTS now",
        "UNDO 1",
        "ADD x 2 100 a OPEN",
        "ADD 7 2 100 good OPEN",
        "TOP 1",
    ], "Every wrong-arity and malformed-token path then recovery.")
    case("18_err_domain_recovery", "error_handling", [
        "ADD 1 2 500 a OPEN",
        "ADD 1 3 600 a OPEN",
        "UPDATE 2 3 600 OPEN",
        "DEL 2",
        "ADD 2 3 600 a OPEN",
        "ADD 3 2 100 bad@asset OPEN",
        "ADD 4 2 100 good TRIAGED",
        "UPDATE 4 7 100 OPEN",
        "ADD 5 2 10001 high OPEN",
        "QUERY OPEN 0",
        "UNDO",
        "QUERY OPEN 0",
    ], "Duplicate, missing id, bad domain values and recovery.")
    case("22_err_duplicates_notfound", "error_handling", [
        "ADD 1 1 100 dup OPEN",
        "ADD 1 5 10000 dup OPEN",
        "DEL 1",
        "DEL 1",
        "UPDATE 1 2 200 OPEN",
        "ADD 1 3 300 fresh OPEN",
        "ADD 2 3 300 fresh OPEN",
        "UPDATE 2 4 400 CLOSED",
        "ADD 1 3 301 again OPEN",
        "UNDO",
        "UNDO",
        "QUERY * 0",
    ], "Duplicate ids, repeated deletion and inverse replay.")


def stress_cases():
    lines = []
    ids = list(range(1, 351))
    assets = ["web", "api", "db", "mail", "vpn", "ci"]
    states = ["OPEN", "TRIAGED", "CLOSED"]
    for pos, iid in enumerate(ids):
        sev = rng.randint(1, 5)
        risk = rng.randrange(0, 10001)
        asset = assets[pos % len(assets)] + "_" + str(pos % 9)
        state = states[rng.randrange(3)]
        lines.append("ADD %d %d %d %s %s" % (iid, sev, risk, asset, state))
    for _ in range(150):
        iid = ids[rng.randrange(len(ids))]
        sev = rng.randint(1, 5)
        risk = rng.randrange(0, 10001)
        state = states[rng.randrange(3)]
        lines.append("UPDATE %d %d %d %s" % (iid, sev, risk, state))
    for _ in range(30):
        asset = assets[rng.randrange(len(assets))]
        lines.append("SCAN %s %d" % (asset, rng.randrange(0, 10001)))
    for _ in range(40):
        state = states[rng.randrange(3)]
        lines.append("QUERY %s %d" % (state, rng.randrange(0, 10001)))
    for _ in range(20):
        lines.append("TOP %d" % rng.randrange(0, 12))
    for _ in range(20):
        lines.append("STATS")
    for _ in range(20):
        lines.append("ALERTS")
    case("19_stress_scale", "stress", lines,
         "About 630 deterministic stateful commands at scale.")

    churn = []
    pool = list(range(1, 41))
    for step in range(450):
        roll = rng.randrange(100)
        iid = pool[rng.randrange(len(pool))]
        if roll < 32:
            sev = rng.randint(1, 5)
            risk = rng.randrange(0, 10001)
            asset = assets[rng.randrange(len(assets))] + str(step % 5)
            state = states[rng.randrange(3)]
            churn.append("ADD %d %d %d %s %s" % (iid, sev, risk, asset, state))
        elif roll < 55:
            sev = rng.randint(1, 5)
            risk = rng.randrange(0, 10001)
            state = states[rng.randrange(3)]
            churn.append("UPDATE %d %d %d %s" % (iid, sev, risk, state))
        elif roll < 70:
            churn.append("DEL %d" % iid)
        elif roll < 82:
            churn.append("UNDO")
        elif roll < 92:
            churn.append("QUERY %s %d" % (states[rng.randrange(3)], rng.randrange(0, 10001)))
        else:
            churn.append("TOP %d" % rng.randrange(0, 6))
    case("20_stress_adversarial_churn", "stress", churn,
         "450 interleaved add, update, delete, undo and query commands.")


def main():
    basic_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p155_breachalert",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases into %s" % (len(MANIFEST), CASES))


if __name__ == "__main__":
    main()
