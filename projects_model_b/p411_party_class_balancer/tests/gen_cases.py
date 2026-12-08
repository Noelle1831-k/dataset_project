"""Deterministic case generator for the party class balancer."""

import json
import random
from pathlib import Path

SEED = 7777
ROOT = Path(__file__).resolve().parent.parent
CASES = ROOT / "tests" / "cases"


def write_case(case_id, tag, description, lines):
    """Write one input file and return its manifest record."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines) + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def main():
    """Generate all cases and a versioned manifest."""
    rng = random.Random(SEED)
    records = []

    records.append(write_case(
        "01_smoke_basic", "smoke", "Register, inspect, filter and report a small roster.",
        ["", "REGISTER bram TANK 62 44 90", "REGISTER lira HEAL 48 70 75",
         "  ", "FILTER ALL 0 100", "LEADERBOARD 2", "REPORT", "EXIT"]))

    records.append(write_case(
        "02_smoke_workflow", "smoke", "Four-role composition plus an update and rollback.",
        ["REGISTER vane DPS 72 51 110", "REGISTER orla HEAL 54 66 95",
         "REGISTER thrum TANK 65 40 120", "REGISTER pip SUPPORT 43 80 70",
         "RECOMMEND 400", "UPDATE vane power 85", "RECOMMEND 400",
         "ROLLBACK 1", "REPORT", "QUIT"]))

    records.append(write_case(
        "03_func_register_update", "functional", "Every update field and normalized echo.",
        ["REGISTER nyx DPS 35 20 45", "UPDATE nyx role SUPPORT",
         "UPDATE nyx power 71", "UPDATE nyx synergy 68", "UPDATE nyx cost 88",
         "FILTER SUPPORT 60 90", "UPDATE nyx cost 90", "FILTER SUPPORT 60 89",
         "REPORT", "EXIT"]))

    records.append(write_case(
        "04_func_filter_roles", "functional", "Role-specific and ALL predicate filtering.",
        ["REGISTER a1 TANK 40 40 50", "REGISTER a2 HEAL 60 30 80",
         "REGISTER a3 DPS 80 20 120", "REGISTER a4 SUPPORT 30 90 40",
         "REGISTER a5 TANK 90 10 150", "FILTER TANK 45 999", "FILTER HEAL 0 79",
         "FILTER ALL 40 100", "FILTER DPS 0 999", "FILTER SUPPORT 0 999", "EXIT"]))

    records.append(write_case(
        "05_func_leaderboard_ties", "functional", "Score ties resolve by identifier.",
        ["REGISTER zed DPS 50 50 100", "REGISTER able TANK 40 70 80",
         "REGISTER mid HEAL 60 30 90", "REGISTER beta SUPPORT 20 110 70",
         "LEADERBOARD 4", "LEADERBOARD 2", "UPDATE zed power 60",
         "UPDATE mid cost 20", "LEADERBOARD 10", "EXIT"]))

    records.append(write_case(
        "06_func_recommend_budget", "functional", "Budget forces a smaller party before upgrades.",
        ["REGISTER tanka TANK 80 20 200", "REGISTER heala HEAL 90 50 150",
         "REGISTER dpsa DPS 70 10 120", "REGISTER suppa SUPPORT 40 90 60",
         "RECOMMEND 210", "RECOMMEND 500", "UPDATE heala cost 40",
         "RECOMMEND 210", "RECOMMEND 230", "RECOMMEND 232", "EXIT"]))

    records.append(write_case(
        "07_func_recommend_balance", "functional", "Four-role bonus competes with raw scores.",
        ["REGISTER solo DPS 100 100 100", "REGISTER t TANK 1 1 1",
         "REGISTER h HEAL 1 1 1", "REGISTER s SUPPORT 1 1 1",
         "RECOMMEND 103", "RECOMMEND 104", "RECOMMEND 105",
         "UPDATE solo cost 50", "RECOMMEND 53", "EXIT"]))

    records.append(write_case(
        "08_func_rollback_chains", "functional", "Cumulative snapshots and oversized rollback.",
        ["REGISTER r1 DPS 10 10 10", "REGISTER r2 HEAL 20 20 20",
         "UPDATE r1 power 55", "REMOVE r2", "REGISTER r3 TANK 30 30 30",
         "ROLLBACK 2", "FILTER ALL 0 999", "ROLLBACK 1",
         "REGISTER r2 HEAL 21 22 23", "ROLLBACK 10", "REPORT", "EXIT"]))

    records.append(write_case(
        "09_func_remove_readd", "functional", "Removal invalidates lookups and permits re-registration.",
        ["REGISTER q DPS 44 55 66", "REMOVE q", "UPDATE q power 90",
         "FILTER ALL 0 999", "REGISTER q HEAL 12 34 56",
         "REGISTER q DPS 1 2 3", "ROLLBACK 1", "REPORT", "EXIT"]))

    records.append(write_case(
        "10_func_report_stats", "functional", "Floor basis-point averages and best-class rollup.",
        ["REGISTER p1 TANK 33 10 5", "REGISTER p2 HEAL 34 11 6",
         "REGISTER p3 DPS 33 12 7", "REGISTER p4 SUPPORT 0 0 8",
         "UPDATE p4 synergy 100", "REPORT", "REMOVE p2", "REPORT", "EXIT"]))

    records.append(write_case(
        "11_edge_empty", "boundary", "All query commands on an empty registry.",
        ["FILTER ALL 0 999", "FILTER TANK 100 0", "LEADERBOARD 7",
         "RECOMMEND 1", "REPORT", "ROLLBACK 2", "EXIT"]))

    records.append(write_case(
        "12_edge_thresholds", "boundary", "Exact 0, 1, 999 and 100 predicate boundaries.",
        ["REGISTER e0 TANK 0 0 1", "REGISTER e1 HEAL 100 100 999",
         "REGISTER e2 DPS 49 49 50", "FILTER ALL 0 0",
         "FILTER ALL 0 1", "FILTER ALL 100 999", "FILTER ALL 0 999",
         "UPDATE e1 power 99", "UPDATE e1 power 100", "UPDATE e0 cost 999",
         "UPDATE e0 cost 1000", "REPORT", "EXIT"]))

    records.append(write_case(
        "13_edge_zero_neg_extremes", "boundary", "Negative tokens, bounds and large integers.",
        ["REGISTER z0 TANK 0 100 1", "REGISTER z1 HEAL 100 0 999",
         "REGISTER n1 DPS -1 5 5", "REGISTER n2 SUPPORT 5 -1 5",
         "REGISTER n3 DPS 5 5 0", "REGISTER n4 HEAL 5 5 1000",
         "REGISTER big TANK 0005 0007 0009", "UPDATE big power 000",
         "LEADERBOARD 99999999999", "FILTER ALL -1 999", "EXIT"]))

    records.append(write_case(
        "14_edge_single_and_ties", "boundary", "One entity, zero score, and repeated ties.",
        ["REGISTER only TANK 0 0 1", "LEADERBOARD 1", "LEADERBOARD 5",
         "RECOMMEND 1", "RECOMMEND 2", "REGISTER tie1 DPS 10 0 5",
         "REGISTER tie2 HEAL 10 0 6", "LEADERBOARD 3", "FILTER ALL 0 6",
         "REPORT", "EXIT"]))

    records.append(write_case(
        "15_cf_early_exits", "control_flow", "Guard-clause errors alternate with recovery, then exit.",
        ["REGISTER x DPS 10 10 10", "EXIT now", "FILTER ALL 0 10",
         "UPDATE x cost 0", "UPDATE x cost 11", "EXIT now again", "QUIT"]))

    records.append(write_case(
        "16_cf_loop_continue_break", "control_flow", "Blank lines and mixed valid/invalid loop iterations.",
        ["", "REGISTER loop1 SUPPORT 50 40 30", "", "FILTER ALL 0 30",
         "UPDATE loop1 power 101", "UPDATE loop1 power 51",
         "BADCOMMAND alpha beta", "LEADERBOARD 0", "LEADERBOARD 1",
         "REGISTER loop2 TANK 51 41 31", "REPORT", "", "EXIT"]))

    records.append(write_case(
        "17_err_syntax_args", "error_handling", "Malformed arity, tokens, fields and numeric types.",
        ["REGISTER", "REGISTER onlyid", "REGISTER bad!id DPS 1 2 3",
         "REGISTER ok DPS 1 2", "REGISTER ok DPS 1 2 3 4",
         "REGISTER ok MAGE 1 2 3", "REGISTER ok DPS x 2 3",
         "UPDATE ghost power 1", "UPDATE ok morale 1", "REMOVE ghost",
         "ROLLBACK nope", "LEADERBOARD -1", "FILTER ALL one 4",
         "FILTER WIZARD 0 10", "RECOMMEND 0", "UNKNOWN COMMAND", "EXIT"]))

    records.append(write_case(
        "18_err_domain_recovery", "error_handling", "Domain rejections followed by successful recovery.",
        ["REGISTER live TANK 20 20 20", "REGISTER live HEAL 30 30 30",
         "REGISTER temp DPS 40 40 40", "REMOVE temp", "REMOVE temp",
         "UPDATE live role MAGE", "ROLLBACK 99", "REGISTER temp SUPPORT 50 50 50",
         "ROLLBACK 1", "REGISTER temp SUPPORT 50 50 50",
         "RECOMMEND 999", "FILTER ALL 0 999", "REPORT", "EXIT"]))

    scale = []
    roles = ("TANK", "HEAL", "DPS", "SUPPORT")
    for i in range(150):
        scale.append("REGISTER c%03d %s %d %d %d" % (
            i, roles[i % 4], rng.randint(0, 100), rng.randint(0, 100), rng.randint(1, 300)))
    for i in range(150):
        field = ("power", "synergy", "cost")[i % 3]
        value = rng.randint(0, 100) if field != "cost" else rng.randint(1, 300)
        scale.append("UPDATE c%03d %s %d" % (i % 150, field, value))
    for i in range(120):
        role = "ALL" if i % 4 == 0 else roles[i % 4]
        scale.append("FILTER %s %d %d" % (role, rng.randint(0, 80), rng.randint(1, 300)))
    for i in range(80):
        scale.append("LEADERBOARD %d" % rng.randint(1, 20))
    for i in range(50):
        scale.append("RECOMMEND %d" % rng.randint(100, 900))
    for _ in range(40):
        scale.append("REPORT")
    for i in range(30):
        scale.append("ROLLBACK %d" % (1 + i % 3))
    scale.append("REPORT")
    scale.append("EXIT")
    records.append(write_case("19_stress_scale", "stress",
                              "620-command deterministic registry scale test.", scale))

    churn = []
    for i in range(24):
        ident = "x%02d" % i
        churn.append("REGISTER %s %s %d %d %d" % (
            ident, roles[i % 4], rng.randint(10, 90), rng.randint(10, 90), rng.randint(10, 90)))
    for cycle in range(30):
        ident = "x%02d" % (cycle % 24)
        churn.append("UPDATE %s power %d" % (ident, rng.randint(0, 100)))
        churn.append("REMOVE %s" % ident)
        churn.append("REGISTER %s %s %d %d %d" % (
            ident, roles[(cycle + 1) % 4], rng.randint(0, 100),
            rng.randint(0, 100), rng.randint(1, 100)))
        churn.append("ROLLBACK %d" % (1 + cycle % 3))
        churn.append("FILTER %s 0 200" % roles[cycle % 4])
        churn.append("RECOMMEND %d" % (150 + cycle * 7))
        churn.append("LEADERBOARD 5")
        churn.append("REPORT")
    churn.append("EXIT")
    records.append(write_case("20_stress_adversarial_churn", "stress",
                              "Interleaved create/update/remove/rollback/query churn.", churn))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p411_party_class_balancer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    (ROOT / "tests" / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(records))


if __name__ == "__main__":
    main()
