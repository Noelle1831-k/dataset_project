"""Deterministic generator for the 22-case semantic preservation suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(ROOT, "tests", "cases")
MANIFEST = os.path.join(ROOT, "tests", "manifest.json")

ENTRIES = []


def add(cid, tag, description, body):
    """Write one .in file and register its manifest entry."""
    path = os.path.join(CASES_DIR, cid + ".in")
    text = body
    if not text.endswith("\n"):
        text += "\n"
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    ENTRIES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_cases():
    add("01_smoke_basic", "smoke", "Minimal init/deploy/step/query round trip.",
        "INIT 8 8 30 300\n"
        "DEPLOY A1 3 3 MK2\n"
        "QUERY A1\n"
        "STEP 3\n"
        "QUERY BASE\n"
        "STATS\n"
        "QUIT\n")
    add("02_smoke_workflow", "smoke", "Full workflow: deploy, upgrade, wave, undo, top.",
        "INIT 12 12 50 500\n"
        "DEPLOY north 6 0 M24\n"
        "DEPLOY south 0 6 MK2\n"
        "UPGRADE north\n"
        "QUERY north\n"
        "STEP 6\n"
        "QUERY ENEMIES\n"
        "TOP 2\n"
        "UNDO\n"
        "STATS\n"
        "QUIT\n")


def functional_cases():
    add("03_func_init_deploy", "functional", "Init resets state; deploy variants and economy.",
        "INIT 6 6 20 400\n"
        "DEPLOY a 1 1 MK1\n"
        "DEPLOY b 2 2 MK2\n"
        "DEPLOY c 3 3 M24\n"
        "QUERY BASE\n"
        "QUERY a\n"
        "QUERY c\n"
        "INIT 5 5 10 100\n"
        "STATS\n"
        "DEPLOY solo 4 4 MK2\n"
        "QUERY solo\n"
        "STATS\n"
        "QUIT\n")
    add("04_func_step_combat", "functional", "Wave spawning, nearest-target fire, kills and leaks.",
        "INIT 14 14 40 300\n"
        "DEPLOY w1 13 13 M24\n"
        "DEPLOY w2 7 7 MK2\n"
        "STEP 8\n"
        "QUERY ENEMIES\n"
        "QUERY w1\n"
        "STEP 8\n"
        "QUERY BASE\n"
        "STATS\n"
        "QUIT\n")
    add("05_func_upgrade_economy", "functional", "Upgrade levels, costs, power growth and retirement.",
        "INIT 10 10 30 900\n"
        "DEPLOY u1 1 1 MK1\n"
        "UPGRADE u1\n"
        "UPGRADE u1\n"
        "UPGRADE u1\n"
        "UPGRADE u1\n"
        "UPGRADE u1\n"
        "QUERY u1\n"
        "DEPLOY u2 2 2 MK1\n"
        "RETIRE u2\n"
        "STATS\n"
        "QUERY BASE\n"
        "QUIT\n")
    add("06_func_query_views", "functional", "BASE, TICK, ENEMIES and ARSENAL inspection views.",
        "INIT 9 9 25 600\n"
        "DEPLOY q1 4 4 MK2\n"
        "QUERY TICK\n"
        "STEP 4\n"
        "QUERY TICK\n"
        "QUERY ENEMIES\n"
        "QUERY BASE\n"
        "QUERY ARSENAL\n"
        "QUERY q1\n"
        "STEP 4\n"
        "QUERY ENEMIES\n"
        "QUIT\n")
    add("07_func_top_ranking", "functional", "Top-K truncation, kill ordering and accuracy tie-breaks.",
        "INIT 20 20 60 900\n"
        "DEPLOY r_alpha 2 2 M24\n"
        "DEPLOY r_beta 3 3 MK2\n"
        "DEPLOY r_gamma 4 4 MK1\n"
        "STEP 12\n"
        "TOP 1\n"
        "TOP 2\n"
        "TOP 3\n"
        "STEP 6\n"
        "TOP 2\n"
        "STATS\n"
        "QUIT\n")
    add("08_func_stats_median", "functional", "Integer mean and lower median across unit kills.",
        "INIT 16 16 60 900\n"
        "DEPLOY m1 15 15 M24\n"
        "DEPLOY m2 1 15 MK1\n"
        "DEPLOY m3 15 1 MK2\n"
        "STEP 10\n"
        "STATS\n"
        "STEP 10\n"
        "STATS\n"
        "DEPLOY m4 8 8 MK1\n"
        "STATS\n"
        "UNDO\n"
        "STATS\n"
        "QUIT\n")
    add("09_func_undo_replay", "functional", "Snapshot depth, inverse replay and history exhaustion.",
        "INIT 10 10 20 300\n"
        "DEPLOY z1 1 1 MK1\n"
        "STEP 4\n"
        "QUERY z1\n"
        "UNDO\n"
        "QUERY z1\n"
        "UNDO\n"
        "STATS\n"
        "UNDO\n"
        "UNDO\n"
        "STATS\n"
        "QUIT\n")
    add("10_func_arsenal_mix", "functional", "Rifle catalog driven deployments across all three rifles.",
        "INIT 12 12 45 400\n"
        "QUERY ARSENAL\n"
        "DEPLOY k1 0 5 MK1\n"
        "DEPLOY k2 1 5 MK2\n"
        "DEPLOY k3 2 5 M24\n"
        "DEPLOY k4 3 5 nope\n"
        "STEP 5\n"
        "TOP 3\n"
        "QUERY BASE\n"
        "STATS\n"
        "QUIT\n")
    add("21_func_cross_command", "functional", "Chained state across deploy, retire, upgrade and rollback.",
        "INIT 7 7 15 500\n"
        "DEPLOY x 6 0 M24\n"
        "STEP 2\n"
        "UPGRADE x\n"
        "STEP 3\n"
        "QUERY x\n"
        "RETIRE x\n"
        "TOP 1\n"
        "UNDO\n"
        "TOP 1\n"
        "UNDO\n"
        "QUERY x\n"
        "STEP 1\n"
        "STATS\n"
        "QUIT\n")


def boundary_cases():
    add("11_edge_empty", "boundary", "Whitespace and blank-line only stdin produces no output.",
        "\n"
        "   \n"
        "\t\n"
        " \t \n")
    add("12_edge_thresholds", "boundary", "Exact credit, level, count, base and step-limit boundaries.",
        "INIT 4 4 1 40\n"
        "DEPLOY t1 3 3 MK1\n"
        "DEPLOY t2 0 1 MK1\n"
        "UPGRADE t1\n"
        "TOP 0\n"
        "TOP 1\n"
        "TOP 2\n"
        "STEP 0\n"
        "STEP 51\n"
        "STEP 50\n"
        "STEP 1\n"
        "INIT 40 40 2 90\n"
        "DEPLOY t3 39 39 MK1\n"
        "UPGRADE t3\n"
        "STEP 1\n"
        "QUERY BASE\n"
        "QUIT\n")
    add("13_edge_zero_neg_extremes", "boundary", "Zero credits, base hp 0, negative args and 1x1 grids.",
        "INIT 1 1 1 0\n"
        "DEPLOY z 0 0 MK1\n"
        "STEP 1\n"
        "QUERY BASE\n"
        "STEP 1\n"
        "TOP 0\n"
        "INIT 2 2 5 +7\n"
        "DEPLOY n1 -1 0 MK1\n"
        "DEPLOY n2 0 -1 M24\n"
        "DEPLOY n3 0 0 MK1\n"
        "STEP -1\n"
        "INIT 40 40 5 1000000\n"
        "DEPLOY 12345678901234567 0 0 MK1\n"
        "QUERY BASE\n"
        "QUIT\n")
    add("14_edge_single_and_ties", "boundary", "Single-tile grid plus complete ranking ties broken by id.",
        "INIT 1 1 3 400\n"
        "DEPLOY only 0 0 M24\n"
        "QUERY only\n"
        "STEP 1\n"
        "QUERY BASE\n"
        "STEP 2\n"
        "INIT 6 6 20 400\n"
        "DEPLOY bb 1 1 MK1\n"
        "DEPLOY aa 2 2 MK1\n"
        "DEPLOY cc 3 3 MK1\n"
        "TOP 3\n"
        "STEP 1\n"
        "TOP 3\n"
        "QUIT\n")
    add("22_edge_capacity_limits", "boundary", "Unit capacity, duplicate ids and occupied tiles.",
        "INIT 10 10 30 900\n"
        "DEPLOY c1 0 1 MK1\n"
        "DEPLOY c2 1 1 MK1\n"
        "DEPLOY c3 2 1 MK1\n"
        "DEPLOY c4 3 1 MK1\n"
        "DEPLOY c5 4 1 MK1\n"
        "DEPLOY c6 5 1 MK1\n"
        "DEPLOY c7 6 1 MK1\n"
        "DEPLOY c8 7 1 MK1\n"
        "DEPLOY c9 8 1 MK1\n"
        "DEPLOY c1 9 9 MK1\n"
        "DEPLOY c10 0 1 MK2\n"
        "STATS\n"
        "QUERY c8\n"
        "QUIT\n")


def control_flow_cases():
    add("15_cf_early_exits", "control_flow", "Guard clauses fire before deeper validation and state changes.",
        "STEP 1\n"
        "QUERY BASE\n"
        "TOP 1\n"
        "STATS\n"
        "DEPLOY x 0 0 MK1\n"
        "UNDO\n"
        "INIT 5 5 10 300\n"
        "DEPLOY bad-id! 0 0 MK1\n"
        "DEPLOY 0 99 99 BAD\n"
        "DEPLOY ok 99 99 MK1\n"
        "DEPLOY ok 0 0 MK1\n"
        "STEP 1\n"
        "UNDO\n"
        "UNDO\n"
        "QUIT\n")
    add("16_cf_loop_continue_break", "control_flow", "Step loop break on base loss and skipped out-of-range targets.",
        "INIT 30 30 6 300\n"
        "DEPLOY far 29 29 MK1\n"
        "STEP 40\n"
        "QUERY BASE\n"
        "STEP 5\n"
        "QUERY ENEMIES\n"
        "INIT 30 30 400 900\n"
        "DEPLOY wide 15 0 M24\n"
        "STEP 50\n"
        "STATS\n"
        "STEP 50\n"
        "STATS\n"
        "QUIT\n")


def error_cases():
    add("17_err_syntax_args", "error_handling", "Malformed token counts, numbers and identifiers recover cleanly.",
        "INIT\n"
        "INIT 5 5\n"
        "INIT 5 5 5 5 5\n"
        "INIT a 5 5 5\n"
        "INIT 5 b 5 5\n"
        "INIT 5 5 c 5\n"
        "DEPLOY\n"
        "DEPLOY a 1 1\n"
        "DEPLOY a x 1 MK1\n"
        "DEPLOY a 1 y MK1\n"
        "UPGRADE\n"
        "UPGRADE a b\n"
        "RETIRE\n"
        "STEP\n"
        "STEP x\n"
        "QUERY\n"
        "TOP\n"
        "STATS extra\n"
        "FLY 1 2 3\n"
        "INIT 5 5 10 200\n"
        "STATS\n"
        "QUIT\n")
    add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.",
        "INIT 5 5 10 100\n"
        "DEPLOY a 0 0 MK1\n"
        "DEPLOY a 1 1 MK2\n"
        "DEPLOY b 0 0 MK2\n"
        "DEPLOY c 9 9 MK1\n"
        "UPGRADE a\n"
        "UPGRADE ghost\n"
        "QUERY ghost\n"
        "RETIRE ghost\n"
        "UPGRADE a\n"
        "QUERY a\n"
        "STEP 3\n"
        "QUERY BASE\n"
        "STATS\n"
        "QUIT\n")


def build_stress_scale():
    lines = ["INIT 20 20 1000 900"]
    tiles = [(19, 3), (18, 6), (17, 9), (16, 12), (15, 15), (14, 18), (13, 2), (12, 5)]
    names = ["fa", "fb", "fc", "fd", "fe", "ff", "fg", "fh"]
    for i in range(8):
        x, y = tiles[i]
        lines.append("DEPLOY %s %d %d M24" % (names[i], x, y))
    for cycle in range(150):
        lines.append("STEP 2")
        lines.append("QUERY BASE")
        lines.append("TOP 2")
        if cycle % 5 == 0:
            lines.append("UNDO")
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines)


def build_stress_churn():
    rng = random.Random(2026)
    lines = ["INIT 15 15 200 600"]
    live = []
    counter = 0
    for i in range(110):
        counter += 1
        name = "ch%d" % counter
        x = rng.randrange(0, 15)
        y = rng.randrange(0, 15)
        action = rng.randrange(0, 100)
        if action < 35:
            lines.append("DEPLOY %s %d %d MK2" % (name, x, y))
            live.append((name, x, y))
        elif action < 55 and len(live) > 0:
            victim = live.pop(rng.randrange(0, len(live)))
            lines.append("RETIRE " + victim[0])
        elif action < 75:
            if len(live) > 0:
                pick = live[rng.randrange(0, len(live))]
                lines.append("UPGRADE " + pick[0])
            else:
                lines.append("UPGRADE nobody")
        elif action < 90:
            lines.append("STEP %d" % (1 + i % 4))
        else:
            lines.append("QUERY ENEMIES")
        if i % 6 == 0:
            lines.append("UNDO")
        if i % 7 == 0:
            lines.append("QUERY BASE")
    lines.append("TOP 3")
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines)


def stress_cases():
    add("19_stress_scale", "stress", "609-command sustained wave with periodic rollback.",
        build_stress_scale())
    add("20_stress_adversarial_churn", "stress", "Interleaved deploy/retire/upgrade/step/undo churn.",
        build_stress_churn())


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p464_sharpshooter_defense",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(ENTRIES))


if __name__ == "__main__":
    main()
