#!/usr/bin/env python3
"""Deterministic BreachAlert case generator (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CATEGORIES = ["AUTH", "NETWORK", "DATA", "MALWARE", "PRIVILEGE"]
CASES.mkdir(exist_ok=True)


def reg(ident, asset, category, severity, confidence):
    return "REGISTER {} {} {} {} {}".format(
        ident, asset, category, severity, confidence)


def case(case_id, tag, description, lines):
    CASES.joinpath(case_id + ".in").write_text("\n".join(lines) + "\n")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/{}.in".format(case_id),
        "out_file": "cases/{}.out".format(case_id),
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def build_cases():
    entries = []
    entries.append(case("01_smoke_basic", "smoke", "Three findings, filter, board, report", [
        reg("F001", "core", "AUTH", 4, 9000),
        reg("F002", "edge", "NETWORK", 2, 5000),
        reg("F003", "vault", "DATA", 5, 10000),
        "FILTER severity>=4",
        "LEADERBOARD 2",
        "REPORT",
    ]))
    entries.append(case("02_smoke_workflow", "smoke", "Lifecycle update, removal, rollback", [
        reg("W001", "alpha", "AUTH", 2, 3000),
        reg("W002", "beta", "NETWORK", 4, 8500),
        "UPDATE W001 status=TRIAGED",
        "UPDATE W002 status=TRIAGED",
        "UPDATE W002 status=RESOLVED",
        "REMOVE W002",
        "ROLLBACK 2",
        "FILTER status=OPEN",
        "REPORT",
    ]))

    entries.append(case("03_func_lifecycle", "functional", "All seven domain commands in sequence", [
        reg("L010", "host1", "MALWARE", 3, 6000),
        "UPDATE L010 status=TRIAGED",
        "UPDATE L010 severity=5 confidence=9100",
        "FILTER status=TRIAGED",
        "UPDATE L010 status=RESOLVED",
        "REMOVE L010",
        "ROLLBACK 1",
        "REPORT",
        "UPDATE L010 status=TRIAGED",
        "FILTER id=L010",
        "LEADERBOARD 3",
    ]))
    entries.append(case("04_func_scoring", "functional", "Exact score formula across confidence bands", [
        reg("S001", "a1", "AUTH", 1, 0),
        reg("S002", "a2", "AUTH", 1, 19),
        reg("S003", "a3", "AUTH", 1, 20),
        reg("S004", "a4", "NETWORK", 5, 9999),
        reg("S005", "a5", "DATA", 3, 4321),
        "FILTER score>=5000",
        "LEADERBOARD 5",
        "REPORT",
    ]))
    entries.append(case("05_func_filter_ops", "functional", "All filter operators and AND combinations", [
        reg("Q001", "srva", "NETWORK", 5, 9000),
        reg("Q002", "srvb", "AUTH", 4, 7800),
        reg("Q003", "srvc", "DATA", 3, 8000),
        reg("Q004", "srvd", "NETWORK", 2, 2000),
        "FILTER severity>=4 confidence<=9000",
        "FILTER category=NETWORK",
        "FILTER score<3000",
        "FILTER alert=0 status=OPEN",
        "FILTER severity>2 severity<5",
    ]))
    entries.append(case("06_func_leaderboard", "functional", "Score ties broken by severity then ID", [
        reg("T030", "z", "AUTH", 4, 2000),
        reg("T020", "z", "AUTH", 5, 0),
        reg("T010", "z", "DATA", 4, 2000),
        reg("T040", "z", "DATA", 2, 1000),
        "LEADERBOARD 4",
        "LEADERBOARD 2",
        "REPORT",
    ]))
    entries.append(case("07_func_update_fields", "functional", "Every update field and alert counter changes", [
        reg("U001", "oldasset", "AUTH", 2, 1000),
        "UPDATE U001 asset=newasset category=PRIVILEGE severity=4 confidence=8000",
        "UPDATE U001 status=TRIAGED",
        "UPDATE U001 confidence=7999",
        "UPDATE U001 confidence=8000",
        "UPDATE U001 severity=3 confidence=10000",
        "FILTER id=U001",
        "REPORT",
    ]))
    entries.append(case("08_func_rollback_chain", "functional", "Nested snapshots and chained rollback", [
        reg("R001", "r1", "AUTH", 1, 1000),
        reg("R002", "r2", "DATA", 2, 2000),
        "UPDATE R001 severity=4 confidence=9000",
        "UPDATE R001 status=TRIAGED",
        "UPDATE R002 status=TRIAGED",
        "UPDATE R002 status=RESOLVED",
        "ROLLBACK 2",
        "FILTER status=TRIAGED",
        "ROLLBACK 1",
        "ROLLBACK 2",
        "REPORT",
    ]))
    entries.append(case("09_func_remove_policy", "functional", "Removal rejected for live states, accepted when closed", [
        reg("D001", "d1", "AUTH", 1, 0),
        "REMOVE D001",
        "UPDATE D001 status=TRIAGED",
        "REMOVE D001",
        "UPDATE D001 status=SUPPRESSED",
        "REMOVE D001",
        "REGISTER D001 d1 AUTH 1 0",
        "UPDATE D001 status=RESOLVED",
        "REMOVE D001",
        "REPORT",
    ]))
    entries.append(case("10_func_cross_state", "functional", "Counts and statistics after mixed mutations", [
        reg("X001", "x1", "AUTH", 2, 1000),
        reg("X002", "x2", "NETWORK", 4, 8000),
        reg("X003", "x3", "DATA", 5, 9000),
        "UPDATE X001 status=TRIAGED",
        "UPDATE X001 status=RESOLVED",
        "REMOVE X001",
        "UPDATE X002 severity=5 confidence=10000",
        "UPDATE X003 status=SUPPRESSED",
        "FILTER status=OPEN",
        "REPORT",
        "LEADERBOARD 10",
    ]))

    entries.append(case("11_edge_empty", "boundary", "Queries and rollback on empty state", [
        "REPORT",
        "FILTER",
        "FILTER severity>=1",
        "LEADERBOARD",
        "ROLLBACK 0",
        "ROLLBACK 1",
        "EXIT",
    ]))
    entries.append(case("12_edge_thresholds", "boundary", "Alert and status threshold exact sweeps", [
        reg("B001", "t1", "AUTH", 3, 10000),
        reg("B002", "t2", "AUTH", 4, 7999),
        reg("B003", "t3", "AUTH", 4, 8000),
        reg("B004", "t4", "AUTH", 5, 0),
        "UPDATE B002 confidence=8000",
        "UPDATE B003 confidence=7999",
        "UPDATE B004 status=TRIAGED",
        "UPDATE B004 status=RESOLVED",
        "FILTER alert=1",
        "REPORT",
    ]))
    entries.append(case("13_edge_zero_neg_extremes", "boundary", "Signed extremes, zero score floor, recovery", [
        reg("Z001", "z1", "AUTH", -1, 0),
        reg("Z002", "z2", "AUTH", 1, -1),
        reg("Z003", "z3", "AUTH", 1, 0),
        "UPDATE Z003 confidence=-5",
        "UPDATE Z003 confidence=10000",
        "UPDATE Z003 severity=0",
        "UPDATE Z003 severity=5",
        "FILTER score=1000",
        "LEADERBOARD 100",
        "REPORT",
    ]))
    entries.append(case("14_edge_single_and_ties", "boundary", "Single record, duplicate rejection, equal ranks", [
        reg("E001", "only", "AUTH", 3, 4000),
        reg("E001", "other", "DATA", 5, 9000),
        "LEADERBOARD 1",
        "LEADERBOARD 100",
        "FILTER id=E001",
        "FILTER id=NOPE",
        "REPORT",
    ]))

    entries.append(case("15_cf_early_exits", "control_flow", "Exit short-circuits all trailing commands", [
        "REGISTER C001 c1 AUTH 1 0",
        "REPORT",
        "UPDATE MISSING status=TRIAGED",
        "EXIT",
        "REGISTER C002 c2 AUTH 4 9000",
        "REPORT",
    ]))
    entries.append(case("16_cf_loop_continue_break", "control_flow", "Blank lines, alternating guards, quit", [
        reg("K001", "k1", "AUTH", 4, 8000),
        "",
        "FILTER alert=1",
        "",
        "UPDATE K001 status=TRIAGED",
        "FILTER status=TRIAGED",
        "FILTER status=OPEN",
        "UPDATE K001 status=RESOLVED",
        "REMOVE K001",
        "REPORT",
        "",
        "QUIT",
        "REPORT",
    ]))

    entries.append(case("17_err_syntax_args", "error_handling", "Malformed command and argument forms", [
        "REGISTER",
        "REGISTER E1 e1 AUTH 1",
        "REGISTER E1 e1 AUTH one 100",
        "REGISTER E1 e1 UNKNOWN 3 5000",
        "REGISTER E1 e1 AUTH 3 5000 extra",
        "UPDATE",
        "UPDATE E1 nope",
        "UPDATE E1 bogus=1",
        "FILTER severity",
        "FILTER nope=1",
        "LEADERBOARD 0",
        "LEADERBOARD 101",
        "LEADERBOARD 2 3",
        "REPORT extra",
        "NOPE",
    ]))
    entries.append(case("18_err_domain_recovery", "error_handling", "Domain failures followed by valid repair", [
        "UPDATE G404 severity=4",
        "REMOVE G404",
        "REGISTER G001 g1 AUTH 4 8000",
        "UPDATE G001 status=OPEN",
        "UPDATE G001 status=RESOLVED",
        "UPDATE G001 status=TRIAGED",
        "REMOVE G001",
        "UPDATE G001 status=TRIAGED",
        "REMOVE G001",
        "ROLLBACK 99",
        "REGISTER G002 g2 DATA -2 1000",
        "REGISTER G002 g2 DATA 2 10001",
        "REGISTER G002 g2 DATA 2 10000",
        "FILTER score>=2000",
        "REPORT",
    ]))

    stress = []
    for index in range(180):
        ident = "S{:03d}".format(index)
        stress.append(reg(ident, "node{}".format(index % 17),
                          CATEGORIES[index % len(CATEGORIES)],
                          RNG.randint(1, 5), RNG.randrange(0, 10001)))
    for step in range(500):
        ident = "S{:03d}".format(RNG.randrange(180))
        if step % 50 == 0:
            stress.append("REPORT")
        elif step % 37 == 0:
            stress.append("LEADERBOARD 7")
        elif step % 29 == 0:
            stress.append("FILTER severity>=4")
        elif step % 23 == 0:
            stress.append("ROLLBACK 1")
        else:
            stress.append("UPDATE {} severity={} confidence={}".format(
                ident, RNG.randint(1, 5), RNG.randrange(0, 10001)))
    entries.append(case("19_stress_scale", "stress", "680 deterministic lifecycle commands",
                         stress))

    churn = [reg("A{:03d}".format(i), "asset{}".format(i % 9),
                 CATEGORIES[i % len(CATEGORIES)], (i % 5) + 1,
                 RNG.randrange(0, 10001)) for i in range(40)]
    live = 40
    for step in range(330):
        ident = "A{:03d}".format(RNG.randrange(70))
        action = RNG.randrange(6)
        if action == 0:
            churn.append(reg(ident, "asset{}".format(live % 9),
                             CATEGORIES[live % len(CATEGORIES)],
                             RNG.randint(1, 5), RNG.randrange(0, 10001)))
            live += 1
        elif action == 1:
            churn.append("UPDATE {} severity={} confidence={}".format(
                ident, RNG.randint(1, 5), RNG.randrange(0, 10001)))
        elif action == 2:
            churn.append("UPDATE {} status=TRIAGED".format(ident))
        elif action == 3:
            churn.append("UPDATE {} status=RESOLVED".format(ident))
        elif action == 4:
            churn.append("REMOVE {}".format(ident))
        else:
            churn.append("ROLLBACK {}".format(RNG.randrange(0, 3)))
        if step % 17 == 0:
            churn.append("FILTER category=NETWORK")
        if step % 41 == 0:
            churn.append("LEADERBOARD 5")
    churn.append("REPORT")
    churn.append("EXIT")
    entries.append(case("20_stress_adversarial_churn", "stress",
                       "Interleaved create, update, remove, rollback, query cycles",
                       churn))
    return entries


def main():
    manifest = {
        "schema_version": "2.0",
        "task_id": "p155_breachalert",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": build_cases(),
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print("generated {} cases".format(len(manifest["cases"])))


if __name__ == "__main__":
    main()
