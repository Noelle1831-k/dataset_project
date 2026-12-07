#!/usr/bin/env python3
"""Generate the deterministic Model-B semantic case suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(7777)


def deploy(uid, faction, x, y, power, supply):
    """Format one valid deployment command."""
    return (f"DEPLOY id={uid} faction={faction} x={x} y={y} "
            f"power={power} supply={supply}")


def build_cases():
    """Return all case dictionaries in manifest order."""
    cases = []

    def add(case_id, tag, lines, description):
        cases.append({
            "id": case_id,
            "tag": tag,
            "lines": list(lines),
            "description": description,
        })

    add("01_smoke_basic", "smoke", [
        "INIT name=frontier target=100",
        deploy("a1", "A", 10, 10, 220, 80),
        deploy("b1", "B", 80, 90, 180, 60),
        "FILTER faction=A sort=power limit=3",
        "REPORT faction=ANY",
        "EXIT",
        "BOGUS should_be_ignored=1",
    ], "Minimal initialize, deploy, query, report, and exit.")

    add("02_smoke_workflow", "smoke", [
        "INIT name=orchard target=180",
        deploy("a1", "A", 5, 5, 260, 90),
        deploy("a2", "A", 90, 10, 180, 60),
        deploy("b1", "B", 20, 20, 240, 70),
        deploy("b2", "B", 95, 95, 120, 50),
        "MOVE id=a1 dx=15 dy=10 cost=10",
        "FILTER faction=A sort=x limit=2",
        "ENGAGE attacker=a1 defender=b1",
        "FILTER faction=B status=ROUTED sort=power",
        "REPORT faction=A focus=a2",
        "ROLLBACK steps=1",
        "REPORT faction=A focus=a2",
        "QUIT",
        "INIT name=ignored target=1",
    ], "End-to-end deployment, movement, combat, query, undo, quit.")

    add("03_func_deploy_move_filter", "functional", [
        "INIT name=quadrant target=250",
        deploy("a1", "A", 0, 0, 300, 100),
        deploy("a2", "A", 100, 100, 300, 100),
        deploy("a3", "A", 50, 50, 200, 75),
        "MOVE id=a1 dx=50 dy=50 cost=10",
        "MOVE id=a2 dx=-50 dy=-50 cost=0",
        "MOVE id=a3 dx=10 dy=-20 cost=25",
        "FILTER faction=A sort=x limit=2",
        "FILTER faction=A sort=y limit=2",
        "FILTER faction=A sort=supply limit=10",
        "REPORT faction=A",
        "EXIT",
    ], "Exercise exact board-edge moves and every filter ordering.")

    add("04_func_combat_sequence", "functional", [
        "INIT name=clash target=300",
        deploy("a1", "A", 0, 0, 400, 100),
        deploy("a2", "A", 50, 50, 300, 80),
        deploy("b1", "B", 10, 0, 500, 60),
        deploy("b2", "B", 90, 90, 200, 40),
        "ENGAGE attacker=a1 defender=b1",
        "ENGAGE attacker=a1 defender=b1",
        "ENGAGE attacker=a2 defender=b2",
        "FILTER faction=B status=ACTIVE sort=power",
        "FILTER faction=B status=ROUTED sort=power",
        "REPORT faction=B",
        "ROLLBACK steps=1",
        "REPORT faction=B",
        "EXIT",
    ], "Cover damage arithmetic, routing, alerts, and one-step replay.")

    add("05_func_rollback_chain", "functional", [
        "INIT name=relay target=400",
        deploy("a1", "A", 10, 10, 200, 100),
        deploy("b1", "B", 20, 20, 300, 100),
        deploy("c1", "A", 70, 70, 150, 50),
        "MOVE id=a1 dx=5 dy=5 cost=20",
        "ENGAGE attacker=a1 defender=b1",
        "REPORT faction=ANY",
        "ROLLBACK steps=2",
        "REPORT faction=ANY",
        "MOVE id=b1 dx=-5 dy=-5 cost=5",
        "ENGAGE attacker=b1 defender=a1",
        "ROLLBACK steps=1",
        "FILTER faction=A status=ANY sort=id",
        "ROLLBACK steps=3",
        "REPORT faction=ANY",
        "EXIT",
    ], "Replay several nested undo suffixes and verify restored counts.")

    add("06_func_report_advice", "functional", [
        "INIT name=council target=500",
        deploy("f1", "A", 30, 30, 250, 5),
        deploy("f2", "A", 20, 20, 300, 100),
        deploy("e1", "B", 15, 15, 900, 100),
        deploy("w1", "A", 100, 100, 1, 30),
        "REPORT faction=A focus=f1",
        "REPORT faction=A focus=f2",
        "ENGAGE attacker=e1 defender=w1",
        "REPORT faction=A focus=w1",
        "INIT name=solo target=50",
        deploy("s1", "A", 50, 50, 100, 20),
        "REPORT faction=A focus=s1",
        "EXIT",
    ], "Exercise resupply, engage, recover, hold advice, and reset.")

    add("07_func_filter_ties", "functional", [
        "INIT name=ties target=150",
        deploy("a1", "A", 40, 10, 100, 50),
        deploy("a2", "A", 10, 40, 100, 50),
        deploy("a3", "A", 10, 10, 100, 80),
        deploy("a4", "A", 10, 10, 100, 80),
        deploy("a5", "A", 90, 5, 100, 20),
        deploy("b1", "B", 50, 50, 100, 50),
        "FILTER faction=A sort=id limit=6",
        "FILTER faction=A sort=power limit=6",
        "FILTER faction=A sort=supply limit=6",
        "FILTER faction=A sort=x limit=6",
        "FILTER faction=A sort=y limit=6",
        "FILTER faction=A min_power=100 sort=power limit=2",
        "FILTER faction=A min_power=101 sort=power",
        "EXIT",
    ], "Verify deterministic tie-breaks for every supported sort key.")

    add("08_func_move_alerts", "functional", [
        "INIT name=march target=220",
        deploy("a1", "A", 0, 0, 100, 10),
        "MOVE id=a1 dx=1 dy=1 cost=0",
        "MOVE id=a1 dx=1 dy=1 cost=1",
        deploy("b1", "B", 20, 20, 100, 11),
        "MOVE id=b1 dx=2 dy=2 cost=1",
        "MOVE id=b1 dx=2 dy=2 cost=1",
        deploy("c1", "A", 0, 100, 50, 0),
        "MOVE id=c1 dx=50 dy=-50 cost=0",
        "MOVE id=c1 dx=50 dy=-50 cost=0",
        "MOVE id=c1 dx=1 dy=0 cost=0",
        "REPORT faction=ANY",
        "EXIT",
    ], "Check low-supply alert at exactly ten and board limits.")

    add("09_func_scope_reports", "functional", [
        "INIT name=scopes target=600",
        deploy("a1", "A", 10, 20, 120, 60),
        deploy("a2", "A", 70, 80, 240, 30),
        deploy("b1", "B", 50, 50, 360, 90),
        "REPORT faction=A",
        "REPORT faction=B",
        "REPORT faction=ANY",
        "REPORT faction=ANY focus=a1",
        "REPORT faction=ANY focus=b1",
        "ROLLBACK steps=1",
        "REPORT faction=ANY",
        "EXIT",
    ], "Compare faction-scoped and global rollups plus focus advice.")

    add("10_func_cross_state", "functional", [
        "INIT name=replace target=350",
        deploy("a1", "A", 10, 10, 150, 50),
        deploy("b1", "B", 20, 20, 200, 50),
        "ROLLBACK steps=1",
        "DEPLOY id=b1 faction=B x=80 y=80 power=500 supply=100",
        "MOVE id=b1 dx=-10 dy=-10 cost=20",
        "FILTER faction=B sort=power",
        "ENGAGE attacker=b1 defender=a1",
        "ROLLBACK steps=1",
        "REPORT faction=ANY",
        "DEPLOY id=c1 faction=A x=30 y=30 power=90 supply=10",
        "REPORT faction=A focus=c1",
        "EXIT",
    ], "Combine rollback with redeployment and cross-command state.")

    add("11_edge_empty", "boundary", [
        "INIT name=empty target=1",
        "FILTER faction=A sort=power",
        "FILTER faction=B status=ANY min_power=1000",
        "REPORT faction=A",
        "REPORT faction=B",
        "REPORT faction=ANY",
        "EXIT",
    ], "Empty-board queries and zero-safe report rollups.")

    add("12_edge_thresholds", "boundary", [
        "INIT name=limits target=1",
        deploy("low", "A", 0, 0, 1, 0),
        deploy("high", "A", 100, 100, 1000, 1000),
        deploy("mid", "B", 50, 50, 999, 999),
        "FILTER faction=A min_power=1 sort=power",
        "FILTER faction=A min_power=2 sort=power",
        "FILTER faction=A min_power=1000 sort=power",
        "FILTER faction=A min_power=999 sort=power limit=1",
        "FILTER faction=B status=ANY min_power=999 limit=50",
        "REPORT faction=A",
        "INIT name=limits2 target=10000",
        deploy("cap", "A", 100, 0, 1000, 0),
        "REPORT faction=A",
        "EXIT",
    ], "Sweep inclusive bounds, min-power equality, and filter limits.")

    add("13_edge_zero_extremes", "boundary", [
        "INIT name=zeros target=75",
        deploy("a1", "A", 100, 100, 1, 0),
        "MOVE id=a1 dx=-50 dy=-50 cost=0",
        deploy("b1", "B", 0, 0, 1, 1),
        "MOVE id=b1 dx=50 dy=50 cost=1",
        "ENGAGE attacker=a1 defender=b1",
        "REPORT faction=ANY",
        deploy("c1", "A", 100, 0, 1000, 1000),
        "MOVE id=c1 dx=-50 dy=50 cost=1000",
        "REPORT faction=A",
        "EXIT",
    ], "Drive zero supply, minimum power, edge coordinates, and max cost.")

    add("14_edge_single_ties", "boundary", [
        "INIT name=single target=25",
        deploy("s1", "A", 50, 50, 1, 20),
        "FILTER faction=A limit=50",
        "REPORT faction=A focus=s1",
        deploy("a1", "A", 10, 10, 100, 40),
        deploy("a2", "A", 90, 90, 100, 40),
        deploy("b1", "B", 20, 20, 100, 40),
        deploy("b2", "B", 80, 80, 100, 40),
        "REPORT faction=ANY",
        "FILTER faction=A sort=power limit=1",
        "EXIT",
    ], "Single-unit hold advice, even medians, and exact tie ranking.")

    add("15_cf_early_exits", "control_flow", [
        "INIT name=exitcase target=80",
        deploy("a1", "A", 1, 2, 30, 40),
        "FILTER faction=A",
        "REPORT faction=ANY focus=a1",
        "EXIT",
        "MOVE id=a1 dx=1 dy=1 cost=0",
        "INIT name=must_not_run target=1",
        "EXIT",
    ], "Verify EXIT stops the stream and trailing lines are ignored.")

    add("16_cf_loop_continue", "control_flow", [
        "",
        "INIT name=loopcase target=140",
        deploy("a1", "A", 0, 0, 80, 10),
        deploy("b1", "B", 10, 0, 90, 10),
        "",
        "MOVE id=a1 dx=1 dy=1 cost=1",
        "MOVE id=a1 dx=1 dy=1",
        "FILTER faction=A status=ACTIVE",
        "",
        "REPORT faction=A focus=a1",
        "ENGAGE attacker=a1 defender=b1",
        "REPORT faction=B focus=b1",
        "FILTER faction=B status=ANY sort=supply limit=4",
        "MOVE id=a1 dx=2 dy=0 cost=1",
        "MOVE id=a1 dx=2 dy=0 cost=1",
        "ROLLBACK steps=1",
        "REPORT faction=ANY",
        "QUIT",
        "FILTER faction=A",
    ], "Blank lines, guarded errors, repeats, and QUIT termination.")

    add("17_err_syntax_args", "error_handling", [
        "BOGUS",
        "INIT name=front target=abc",
        "INIT name=front",
        "INIT name=front target=100 target=200",
        "INIT name=front target=100",
        "DEPLOY id=bad-id faction=A x=1 y=1 power=10 supply=5",
        "DEPLOY id=a1 faction=A x=1 y=one power=10 supply=5",
        deploy("a1", "A", 1, 1, 10, 5),
        "MOVE id=a1 dx=1 dy=1",
        "MOVE id=a1 dx=1 dy=1 cost=x",
        "FILTER faction=C",
        "FILTER faction=A sort=bogus",
        "REPORT faction=Z",
        "REPORT focus=missing",
        "FILTER faction=A",
        "EXIT",
    ], "Syntax/type/option errors followed by valid recovery queries.")

    add("18_err_domain_recovery", "error_handling", [
        deploy("early", "A", 1, 1, 10, 5),
        "INIT name=recover target=90",
        "DEPLOY id=x1 faction=C x=1 y=1 power=10 supply=5",
        "DEPLOY id=x2 faction=A x=-1 y=1 power=10 supply=5",
        "DEPLOY id=x3 faction=A x=1 y=1 power=0 supply=5",
        "DEPLOY id=a1 faction=A x=1 y=1 power=10 supply=5",
        "DEPLOY id=a1 faction=A x=2 y=2 power=20 supply=20",
        "MOVE id=none dx=1 dy=1 cost=0",
        "MOVE id=a1 dx=50 dy=50 cost=0",
        "MOVE id=a1 dx=1 dy=1 cost=99",
        "ROLLBACK steps=0",
        "ROLLBACK steps=9",
        "ENGAGE attacker=a1 defender=a1",
        deploy("b1", "B", 2, 1, 5, 0),
        "ENGAGE attacker=a1 defender=b1",
        "ENGAGE attacker=a1 defender=b1",
        "DEPLOY id=a2 faction=A x=5 y=5 power=50 supply=50",
        "MOVE id=a2 dx=1 dy=1 cost=5",
        "FILTER faction=A status=ANY sort=power",
        "REPORT faction=ANY focus=a2",
        "EXIT",
    ], "Domain and capacity errors interrupted by successful commands.")

    deploy_lines = [
        "INIT name=scale target=1000",
    ]
    for index in range(24):
        faction = "A" if index % 2 == 0 else "B"
        deploy_lines.append(deploy(
            f"u{index:02d}", faction,
            RNG.randint(0, 100), RNG.randint(0, 100),
            RNG.randint(100, 900), RNG.randint(30, 300),
        ))
    sorts = ["power", "supply", "x", "y", "id"]
    statuses = ["ANY", "ACTIVE", "ROUTED"]
    for _ in range(575):
        choice = RNG.random()
        if choice < 0.55:
            deploy_lines.append(
                f"FILTER faction={RNG.choice(['A', 'B'])} "
                f"min_power={RNG.randint(0, 500)} "
                f"status={RNG.choice(statuses)} "
                f"sort={RNG.choice(sorts)} limit={RNG.randint(1, 10)}"
            )
        elif choice < 0.70:
            scope = RNG.choice(["A", "B", "ANY"])
            focus = f"u{RNG.randint(0, 23):02d}" if RNG.random() < 0.4 else None
            line = f"REPORT faction={scope}"
            if focus is not None:
                line += f" focus={focus}"
            deploy_lines.append(line)
        elif choice < 0.85:
            uid = f"u{RNG.randint(0, 23):02d}"
            deploy_lines.append(
                f"MOVE id={uid} dx={RNG.randint(-10, 10)} "
                f"dy={RNG.randint(-10, 10)} cost={RNG.randint(0, 30)}"
            )
        elif choice < 0.95:
            attacker = f"u{RNG.randrange(0, 24, 2):02d}"
            defender = f"u{RNG.randrange(1, 24, 2):02d}"
            deploy_lines.append(
                f"ENGAGE attacker={attacker} defender={defender}"
            )
        else:
            deploy_lines.append(f"ROLLBACK steps={RNG.randint(1, 3)}")
    deploy_lines.append("EXIT")
    assert 500 <= len(deploy_lines) <= 800
    add("19_stress_scale", "stress", deploy_lines,
        "Fresh deterministic 600-command campaign with mixed queries.")

    churn = []
    for cycle in range(60):
        churn.extend([
            f"INIT name=churn{cycle:02d} target={50 + cycle}",
            deploy("a1", "A", cycle % 90, (cycle * 7) % 100,
                   100 + cycle, 40 + cycle % 50),
            deploy("b1", "B", (cycle * 11) % 100, cycle % 80,
                   150 + cycle, 60 + cycle % 40),
            "MOVE id=a1 dx=1 dy=1 cost=5",
            "ENGAGE attacker=a1 defender=b1",
            "FILTER faction=A status=ANY sort=power",
            "REPORT faction=ANY focus=b1",
            "ROLLBACK steps=2",
            "REPORT faction=ANY",
        ])
    churn.append("EXIT")
    assert 500 <= len(churn) <= 800
    add("20_stress_adversarial_churn", "stress", churn,
        "Sixty reset/deploy/fight/undo/report churn cycles.")

    return cases


def write_suite(cases):
    """Write inputs and the required manifest, returning case count."""
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest_cases = []
    for item in cases:
        filename = item["id"] + ".in"
        path = os.path.join(CASE_DIR, filename)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(item["lines"]) + "\n")
        manifest_cases.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + filename,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p258_board_game_strategy_assistant",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    manifest_path = os.path.join(HERE, "manifest.json")
    with open(manifest_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(manifest_cases)


if __name__ == "__main__":
    total = write_suite(build_cases())
    print(f"generated {total} cases")
