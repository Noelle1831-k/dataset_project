"""Deterministic semantic-preservation case generator for Battle Strategy."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
MANIFEST_PATH = os.path.join(ROOT, "manifest.json")

CASES = []


def add(case_id, tag, description, lines):
    text = "\n".join(lines) + "\n"
    CASES.append((case_id, tag, description, text))


def deploy(lines, uid, name, power, sector, cost):
    lines.append("DEPLOY %d %s %d %d %d" % (uid, name, power, sector, cost))


def build_scale(rng, steps):
    lines = ["INIT 20 100000"]
    next_id = 1
    live = []
    pairs = []
    i = 0
    while i < steps:
        pick = rng.randrange(100)
        if pick < 18 or len(live) < 2:
            sector = rng.randint(1, 20)
            count = 2 if rng.randrange(100) < 35 else 1
            first = next_id
            for _ in range(count):
                deploy(lines, next_id, "S%d" % next_id, rng.randint(1, 1000),
                       sector, rng.randint(0, 40))
                live.append(next_id)
                next_id += 1
            if count == 2:
                pairs.append((first, first + 1))
            i += count
        elif pick < 34:
            uid = rng.choice(live)
            lines.append("MOVE %d %d" % (uid, rng.randint(1, 20)))
            i += 1
        elif pick < 52:
            pair = rng.choice(pairs)
            lines.append("ACT %d %d" % (pair[0], pair[1]))
            i += 1
        elif pick < 64:
            lines.append("RANK %d" % rng.randint(1, 12))
            i += 1
        elif pick < 76:
            lines.append("QUERY sector %d" % rng.randint(1, 20))
            i += 1
        elif pick < 88:
            lines.append("QUERY status ACTIVE")
            i += 1
        else:
            lines.append("STATS")
            i += 1
    lines.append("QUIT")
    return lines


def build_churn(rng, steps):
    lines = ["INIT 8 5000"]
    next_id = 1
    live = []
    i = 0
    while i < steps:
        pick = rng.randrange(100)
        if pick < 24 or len(live) < 3:
            deploy(lines, next_id, "C%d" % next_id, rng.randint(1, 400),
                   rng.randint(1, 8), rng.randint(0, 30))
            live.append(next_id)
            next_id += 1
            i += 1
        elif pick < 40:
            lines.append("MOVE %d %d" % (rng.choice(live), rng.randint(1, 8)))
            i += 1
        elif pick < 56:
            a = rng.choice(live)
            b = rng.choice(live)
            if a != b:
                lines.append("ACT %d %d" % (a, b))
            else:
                lines.append("STATS")
            i += 1
        elif pick < 72:
            lines.append("UNDO")
            i += 1
        elif pick < 84:
            lines.append("RANK %d" % rng.randint(1, 6))
            i += 1
        else:
            lines.append("QUERY name C1")
            i += 1
    lines.append("QUIT")
    return lines


def build_cases():
    add("01_smoke_basic", "smoke", "Initialize a field, deploy two units and read state.",
        ["INIT 3 50",
         "DEPLOY 1 Alpha 20 1 5",
         "DEPLOY 2 Bravo 30 2 5",
         "STATE",
         "STATS",
         "QUIT"])

    add("02_smoke_workflow", "smoke", "Deploy, move, fight and roll back a skirmish.",
        ["INIT 4 120",
         "DEPLOY 1 Vanguard 60 1 10",
         "DEPLOY 2 Scout 25 2 4",
         "DEPLOY 3 Raider 45 1 6",
         "MOVE 2 1",
         "ACT 1 3",
         "ACT 1 2",
         "STATE",
         "RANK 3",
         "UNDO",
         "STATE",
         "STATS",
         "QUIT"])

    add("03_func_deploy_state", "functional", "Deploy out of id order and inspect the full roster.",
        ["INIT 5 200",
         "DEPLOY 7 Golf 33 3 12",
         "DEPLOY 2 Bravo 44 1 8",
         "DEPLOY 9 India 55 5 20",
         "DEPLOY 4 Delta-7 66 2 0",
         "STATE",
         "QUERY status ACTIVE",
         "STATS",
         "QUIT"])

    add("04_func_move", "functional", "Movement, same-sector rejection and out-of-range sectors.",
        ["INIT 4 100",
         "DEPLOY 1 Alpha 50 1 10",
         "DEPLOY 2 Bravo 55 2 10",
         "MOVE 1 2",
         "MOVE 1 2",
         "MOVE 1 9",
         "MOVE 9 1",
         "MOVE 2 3",
         "STATE",
         "QUERY sector 2",
         "QUERY status ACTIVE",
         "STATS",
         "QUIT"])

    add("05_func_combat_win", "functional", "Chained winning assaults retire targets and drain power.",
        ["INIT 6 150",
         "DEPLOY 1 Alpha 80 3 10",
         "DEPLOY 2 Bravo 40 3 5",
         "DEPLOY 3 Cedar 30 3 5",
         "ACT 1 2",
         "ACT 1 3",
         "STATE",
         "QUERY status DEFEATED",
         "STATS",
         "RANK 5",
         "QUIT"])

    add("06_func_combat_draw", "functional", "Power ties inside the draw band damage both sides.",
        ["INIT 3 80",
         "DEPLOY 1 Alpha 40 1 5",
         "DEPLOY 2 Bravo 42 1 5",
         "DEPLOY 3 Cedar 38 2 5",
         "ACT 1 2",
         "ACT 2 1",
         "STATE",
         "QUERY status ACTIVE",
         "STATS",
         "QUIT"])

    add("07_func_combat_lose", "functional", "A weaker attacker loses power and defeated units cannot strike.",
        ["INIT 4 90",
         "DEPLOY 1 Alpha 20 2 5",
         "DEPLOY 2 Bravo 60 2 8",
         "ACT 2 1",
         "ACT 1 2",
         "ACT 1 2",
         "STATE",
         "QUERY status DEFEATED",
         "STATS",
         "QUIT"])

    add("08_func_undo", "functional", "Repeated undo unwinds combat, redeploys and finally the empty stack.",
        ["INIT 3 60",
         "DEPLOY 1 Alpha 50 1 10",
         "DEPLOY 2 Bravo 45 1 5",
         "ACT 1 2",
         "STATE",
         "UNDO",
         "UNDO",
         "STATE",
         "UNDO",
         "UNDO",
         "UNDO",
         "STATE",
         "STATS",
         "QUIT"])

    add("09_func_query_modes", "functional", "Sector, name-prefix and status filters with bad modes.",
        ["INIT 8 100",
         "DEPLOY 5 Echo 30 2 4",
         "DEPLOY 3 Charlie 55 2 6",
         "DEPLOY 8 Hotel 30 2 4",
         "DEPLOY 1 Alpha 20 7 3",
         "QUERY sector 2",
         "QUERY name C",
         "QUERY name Z",
         "QUERY name",
         "QUERY status ACTIVE",
         "QUERY status defeated",
         "QUERY mode 5",
         "QUERY sector 0",
         "QUERY sector 9",
         "QUIT"])

    add("10_func_rank_ties", "functional", "Top-K ranking resolves power ties by sector then id.",
        ["INIT 10 200",
         "DEPLOY 4 Delta 60 3 9",
         "DEPLOY 9 India 60 1 9",
         "DEPLOY 2 Bravo 60 5 9",
         "DEPLOY 7 Golf 80 2 9",
         "DEPLOY 1 Alpha 20 2 9",
         "RANK 3",
         "RANK 10",
         "RANK 0",
         "RANK 99",
         "QUERY status ACTIVE",
         "STATS",
         "QUIT"])

    add("11_edge_empty", "boundary", "Whitespace-only input must produce no output.",
        ["   ", "", "\t", ""])

    add("12_edge_thresholds", "boundary", "Exact combat bands at diff -2, 0, +2 and outside them.",
        ["INIT 2 100",
         "DEPLOY 1 Alpha 100 1 0",
         "DEPLOY 2 Bravo 102 1 0",
         "DEPLOY 3 Cedar 103 1 0",
         "DEPLOY 4 Delta 98 1 0",
         "DEPLOY 5 Echo 103 1 1",
         "ACT 1 2",
         "ACT 1 3",
         "ACT 3 5",
         "ACT 2 4",
         "ACT 4 1",
         "STATE",
         "STATS",
         "QUIT"])

    add("13_edge_zero_neg_extremes", "boundary", "Zero supply, max power, negative numbers and long names.",
        ["INIT 1 0",
         "DEPLOY 1 Zero 1 1 0",
         "DEPLOY 2 Max 1000 1 0",
         "DEPLOY 0 Bad 5 1 0",
         "DEPLOY -3 Neg 5 1 0",
         "DEPLOY 3 NegCost 5 1 -5",
         "DEPLOY 4 ABCDEFGHIJKLMNOPQRSTUVWXYZ01234 1000 1 0",
         "DEPLOY 5 Over 1001 1 0",
         "MOVE 1 0",
         "MOVE 1 -1",
         "ACT 1 1",
         "ACT 1 999999",
         "STATS",
         "STATE",
         "QUIT"])

    add("14_edge_single_and_ties", "boundary", "Single-unit roster, empty medians and an undo without effects.",
        ["INIT 1 10",
         "DEPLOY 1 Solo 7 1 10",
         "STATE",
         "STATS",
         "RANK 1",
         "RANK 2",
         "QUERY sector 1",
         "QUERY name S",
         "QUERY name So",
         "ACT 1 1",
         "UNDO",
         "STATE",
         "QUIT"])

    add("15_cf_early_exits", "control_flow", "Guards before INIT and QUIT stopping the remaining stream.",
        ["STATE",
         "STATS",
         "RANK 1",
         "UNDO",
         "INIT 2 10",
         "DEPLOY 1 A 5 1 0",
         "QUIT",
         "DEPLOY 2 B 6 2 1",
         "STATE"])

    add("16_cf_loop_continue_break", "control_flow", "Wide roster drives sorting loops, median and top-sector ties.",
        ["INIT 6 500",
         "DEPLOY 1 A1 10 1 10",
         "DEPLOY 2 A2 20 2 10",
         "DEPLOY 3 A3 30 3 10",
         "DEPLOY 4 A4 40 4 10",
         "DEPLOY 5 A5 50 5 10",
         "DEPLOY 6 A6 60 6 10",
         "DEPLOY 7 A7 70 1 10",
         "DEPLOY 8 A8 80 2 10",
         "STATS",
         "QUERY sector 1",
         "QUERY sector 2",
         "RANK 8",
         "MOVE 1 2",
         "MOVE 3 1",
         "ACT 2 1",
         "STATS",
         "QUERY status DEFEATED",
         "RANK 4",
         "QUIT"])

    add("17_err_syntax_args", "error_handling", "Bad arity, bad numerals and unknown commands recover afterwards.",
        ["INIT",
         "INIT 0 10",
         "INIT 65 10",
         "INIT 3 -5",
         "INIT 3 x",
         "INIT 3 50 extra",
         "INIT 3 100001",
         "INIT 3 50",
         "FOO bar",
         "STATS extra",
         "STATE extra",
         "RANK",
         "UNDO extra",
         "DEPLOY 1 A 5 1",
         "DEPLOY 1 A 5 1 0 9",
         "DEPLOY 1 A! 5 1 0",
         "DEPLOY 1 A 0 1 0",
         "DEPLOY 1 A 5 0 0",
         "DEPLOY 1 A 5 1 -1",
         "DEPLOY 1 A 1001 1 0",
         "DEPLOY 1 A 5 1 x",
         "DEPLOY 1 A 5 1 0",
         "STATE"])

    add("18_err_domain_recovery", "error_handling", "Duplicates, exhausted supply and combat misuse followed by valid play.",
        ["INIT 4 30",
         "DEPLOY 1 Alpha 50 1 10",
         "DEPLOY 2 Bravo 55 1 10",
         "DEPLOY 3 Cedar 40 2 10",
         "DEPLOY 1 Again 20 3 5",
         "DEPLOY 4 Delta 30 3 15",
         "DEPLOY 5 Echo 30 3 5",
         "MOVE 1 1",
         "MOVE 9 2",
         "ACT 1 1",
         "ACT 1 3",
         "ACT 2 1",
         "ACT 1 1",
         "MOVE 2 3",
         "ACT 2 3",
         "STATE",
         "QUERY status DEFEATED",
         "UNDO",
         "STATE",
         "STATS",
         "QUIT"])

    add("21_func_cross_command", "functional", "Interleaved combat, undo and a re-INIT that clears history.",
        ["INIT 5 200",
         "DEPLOY 1 Alpha 60 1 20",
         "DEPLOY 2 Bravo 25 2 10",
         "DEPLOY 3 Cedar 70 3 30",
         "MOVE 2 3",
         "ACT 2 3",
         "ACT 3 1",
         "QUERY sector 1",
         "RANK 3",
         "STATS",
         "STATE",
         "UNDO",
         "UNDO",
         "STATE",
         "INIT 2 50",
         "STATE",
         "DEPLOY 4 Delta 15 2 5",
         "MOVE 4 1",
         "UNDO",
         "STATE",
         "STATS",
         "QUIT"])

    add("22_edge_supply_exhaustion", "boundary", "Supply drains exactly to zero and undo refunds it.",
        ["INIT 3 25",
         "DEPLOY 1 A 10 1 5",
         "DEPLOY 2 B 10 2 20",
         "DEPLOY 3 C 10 3 0",
         "DEPLOY 4 D 10 1 1",
         "STATS",
         "UNDO",
         "STATS",
         "STATE",
         "QUIT"])

    rng = random.Random(2026)
    scale = build_scale(rng, 640)
    churn = build_churn(rng, 520)
    add("19_stress_scale", "stress", "Six hundred deterministic deployment, movement and combat steps.", scale)
    add("20_stress_adversarial_churn", "stress", "Five hundred churn steps mixing combat, undo and filters.", churn)


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p110_battle_strategy",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, description, text in CASES:
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(MANIFEST_PATH, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
