#!/usr/bin/env python3
"""Generate the deterministic semantic-preservation case set."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(2026)

MANIFEST_CASES = []


def add_case(case_id, tag, description, lines):
    body = "\n".join(lines)
    if body and not body.endswith("\n"):
        body += "\n"
    path = CASES_DIR / (case_id + ".in")
    path.write_text(body, encoding="utf-8")
    MANIFEST_CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_cases():
    add_case("01_smoke_basic", "smoke", "One building, one tick and state report.", [
        "INIT 300 200 80 50", "BUILD 1 house 1", "TICK 1", "STATS",
        "STATE", "QUIT"])
    add_case("02_smoke_workflow", "smoke", "Construction, production and rollback.", [
        "INIT 500 400 120 80", "BUILD 1 house 2", "BUILD 2 shop 4",
        "BUILD 3 tavern 6", "BUILD 4 shrine 8", "BUILD 5 park 10",
        "TICK 3", "QUERY ALL 0", "RANK 5", "STATS", "UNDO", "STATE"])


def functional_cases():
    add_case("03_func_build_validation", "functional", "Build CRUD validation and lookup.", [
        "INIT 300 200 100 40", "BUILD 1 house 1", "BUILD 1 shop 2",
        "BUILD 2 wizard 3", "BUILD 3 shop 1", "BUILD 4 shop 4",
        "QUERY shop 1", "STATE", "STATS"])
    add_case("04_func_upgrade_paths", "functional", "Repeated upgrades and level cap.", [
        "INIT 1000 800 300 40", "BUILD 1 shop 1", "UPGRADE 1", "UPGRADE 1",
        "UPGRADE 1", "BUILD 2 shrine 2", "UPGRADE 2", "QUERY shrine 2",
        "STATS", "STATE"])
    add_case("05_func_demolish_refund", "functional", "Half-cost refund and removal.", [
        "INIT 500 300 100 30", "BUILD 7 shrine 7", "UPGRADE 7", "DEMOLISH 7",
        "STATE", "DEMOLISH 7", "BUILD 8 park 8", "DEMOLISH 99", "STATS"])
    add_case("06_func_tick_economy", "functional", "Multi-type production over many ticks.", [
        "INIT 500 500 300 100", "BUILD 1 house 1", "BUILD 2 shop 2",
        "BUILD 3 tavern 3", "BUILD 4 shrine 4", "BUILD 5 park 5",
        "TICK 5", "STATE", "STATS", "TICK 10", "STATS"])
    add_case("07_func_undo_build", "functional", "Undo removes the newest build.", [
        "INIT 300 300 300 50", "BUILD 1 house 1", "BUILD 2 tavern 2",
        "UNDO", "QUERY ALL 0", "UNDO", "UNDO", "BUILD 3 park 3",
        "UPGRADE 3", "UNDO", "STATE"])
    add_case("08_func_undo_tick", "functional", "Tick commit followed by exact rollback.", [
        "INIT 100 200 50 50", "BUILD 1 house 1", "TICK 4", "STATE",
        "UNDO", "STATE", "UNDO", "STATE"])
    add_case("09_func_query_filters", "functional", "Type and minimum-level filtering.", [
        "INIT 1000 800 400 50", "BUILD 1 house 1", "BUILD 2 shop 2",
        "BUILD 3 house 3", "BUILD 4 shrine 4", "BUILD 5 park 5",
        "UPGRADE 2", "UPGRADE 2", "UPGRADE 3", "UPGRADE 4",
        "QUERY house 2", "QUERY ALL 2", "QUERY park 0", "QUERY shop 3",
        "STATE"])
    add_case("10_func_ranking_ties", "functional", "Score adjacency, ties and top-K.", [
        "INIT 1200 800 400 40", "BUILD 1 house 1", "BUILD 2 house 3",
        "BUILD 3 shop 5", "BUILD 4 park 2", "BUILD 5 shrine 7",
        "BUILD 6 park 8", "RANK 6", "QUERY ALL 0", "STATS"])


def boundary_cases():
    add_case("11_edge_empty", "boundary", "Whitespace-only stdin exits cleanly.", [
        "   ", "\t", "", "  \t  "])
    add_case("12_edge_thresholds", "boundary", "Exact affordability, slot edges and limits.", [
        "INIT 20 30 0 1", "BUILD 1 park 12", "TICK 1", "DEMOLISH 1",
        "INIT 60 40 10 3", "BUILD 2 shop 1", "TICK 1", "TICK 2",
        "INIT 0 1 0 2", "BUILD 3 house 12", "TICK 1", "TICK 1", "STATE"])
    add_case("13_edge_zero_neg_extremes", "boundary", "Zero resources, negatives and limits.", [
        "INIT 0 0 0 1", "BUILD 1 house 1", "BUILD 2 park 2", "TICK 1",
        "UNDO", "INIT -1 0 0 5", "INIT 0 0 0 0", "BUILD 4 house -1",
        "BUILD -5 park 1", "TICK 0", "TICK -2", "STATE", "QUIT"])
    add_case("14_edge_single_and_ties", "boundary", "One building, score tie and level threshold.", [
        "INIT 100 200 30 10", "BUILD 9 park 1", "RANK 5", "UPGRADE 9",
        "QUERY park 2", "UNDO", "TICK 1", "RANK 3", "STATS"])


def control_flow_cases():
    add_case("15_cf_early_exits", "control_flow", "Guard clauses, short-circuit and QUIT.", [
        "INIT 100 100 50 20", "BUILD 1 house 1 extra", "BUILD 2 shop 0",
        "BUILD 2 shop 2", "TICK 0", "TICK 5", "QUERY ALL 9",
        "QUIT", "BUILD 3 tavern 3", "TICK 20"])
    add_case("16_cf_loop_continue_break", "control_flow", "Blank lines, tabs, bad rows then recovery.", [
        "INIT 400 300 100 30", "", "  BUILD 1 house 1  ",
        "\tBUILD 2 shop\t3", "NOPE", "UPGRADE 1", "TICK 2", "UNDO",
        "QUERY ALL 0", "RANK 2", "DEMOLISH 1", "STATE"])


def error_cases():
    add_case("17_err_syntax_args", "error_handling", "Arity, numeric syntax and unknown commands.", [
        "INIT 10 10", "BUILD 1 house 1", "INIT 100 100 100 10",
        "BUILD a house 1", "BUILD 1 house x", "BUILD 1 unknown 1",
        "BUILD 1 house 0", "BUILD 1 house 13", "UPGRADE",
        "TICK 999999", "QUERY house 4", "RANK 0", "UNDO", "BOGUS", "STATE"])
    add_case("18_err_domain_recovery", "error_handling", "Domain failures followed by valid work.", [
        "INIT 80 50 20 20", "BUILD 1 house 1", "UPGRADE 1", "BUILD 2 shop 4",
        "BUILD 3 park 2", "UPGRADE 3", "DEMOLISH 3", "BUILD 9 shrine 9",
        "TICK 1", "UPGRADE 99", "STATS", "STATE", "QUIT"])


def stress_cases():
    lines = ["INIT 10000 6000 3000 100000"]
    ids = list(range(1, 41))
    for step in range(650):
        choice = RNG.randrange(10)
        if choice <= 2:
            bid = RNG.choice(ids)
            slot = RNG.randrange(1, 13)
            kind = RNG.choice(["house", "shop", "tavern", "shrine", "park"])
            lines.append("BUILD {} {} {}".format(bid, kind, slot))
        elif choice <= 3:
            lines.append("UPGRADE {}".format(RNG.choice(ids)))
        elif choice == 4:
            lines.append("DEMOLISH {}".format(RNG.choice(ids)))
        elif choice <= 6:
            lines.append("TICK {}".format(RNG.randrange(1, 5)))
        elif choice == 7:
            lines.append("QUERY {} {}".format(
                RNG.choice(["ALL", "house", "shop", "park"]), RNG.randrange(0, 4)))
        elif choice == 8:
            lines.append("RANK {}".format(RNG.randrange(1, 7)))
        else:
            if step % 17 == 0:
                lines.append("UNDO")
            else:
                lines.append(RNG.choice(["STATS", "STATE", "UNDO"]))
    lines.append("STATS")
    add_case("19_stress_scale", "stress", "650 deterministic interleaved commands.", lines)

    churn = ["INIT 2500 2200 900 5000"]
    for step in range(480):
        op = step % 12
        if op in (0, 1, 2):
            churn.append("BUILD {} {} {}".format(
                (step % 13) + 1, ["house", "shop", "tavern", "park"][step % 4],
                (step * 5) % 12 + 1))
        elif op == 3:
            churn.append("UPGRADE {}".format(step % 11 + 1))
        elif op == 4:
            churn.append("TICK {}".format(step % 4 + 1))
        elif op == 5:
            churn.append("UNDO")
        elif op == 6:
            churn.append("DEMOLISH {}".format(step % 7 + 1))
        elif op == 7:
            churn.append("QUERY ALL {}".format(step % 4))
        elif op == 8:
            churn.append("RANK 4")
        elif op == 9:
            churn.append("STATS")
        elif op == 10:
            churn.append("STATE")
        else:
            churn.append("TICK 2")
    churn.append("QUIT")
    add_case("20_stress_adversarial_churn", "stress", "480 churn operations with rollback.", churn)


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p030_fantasy_town_builder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST_CASES,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(MANIFEST_CASES), "cases")


if __name__ == "__main__":
    main()
