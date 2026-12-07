"""Deterministic generator for the War Front semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
TASK_ID = "p135_war_front"

CASES = []


def add(cid, tag, text, desc):
    if not text.endswith("\n"):
        text = text + "\n"
    path = os.path.join(CASE_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def block(lines):
    return "\n".join(lines) + "\n"


def build_basic():
    add("01_smoke_basic", "smoke", block([
        "INIT 1000 500 4",
        "STATE",
        "STATS",
        "QUIT",
    ]), "Initialize the front and dump state plus statistics")

    add("02_smoke_workflow", "smoke", block([
        "INIT 1200 600 6",
        "RECRUIT 100",
        "DEPLOY 1 60",
        "STEP",
        "STATE",
        "QUERY SECTOR 1",
        "QUERY TOP 3",
        "STATS",
    ]), "Recruit, deploy, tick and inspect the resulting front")


def build_functional():
    add("03_func_init_reset", "functional", block([
        "INIT 900 400 5",
        "RECRUIT 20",
        "STEP",
        "INIT 50 10 2",
        "STATE",
        "STATS",
        "UNDO",
        "STATE",
    ]), "A second INIT must wipe troops, history and turn counter")

    add("04_func_recruit_deploy", "functional", block([
        "INIT 500 300 5",
        "RECRUIT 1",
        "RECRUIT 30",
        "RECRUIT 9",
        "DEPLOY 1 10",
        "DEPLOY 3 15",
        "DEPLOY 2 5",
        "QUERY SECTOR 3",
        "QUERY SECTOR 1",
        "STATE",
    ]), "Repeated recruitment and deployment accounting across sectors")

    add("05_func_step_combat", "functional", block([
        "INIT 4000 3000 6",
        "RECRUIT 300",
        "DEPLOY 1 140",
        "STEP",
        "STATE",
        "DEPLOY 2 60",
        "STEP",
        "STATE",
        "STATS",
    ]), "Attrition formula, capture of sector 1 and enemy reinforcement")

    add("06_func_undo_replay", "functional", block([
        "INIT 800 400 6",
        "RECRUIT 40",
        "UNDO",
        "STATE",
        "RECRUIT 20",
        "DEPLOY 1 20",
        "UNDO",
        "QUERY SECTOR 1",
        "STEP",
        "UNDO",
        "STEP",
        "UNDO",
        "UNDO",
        "STATE",
    ]), "Nested undo of recruit, deploy and step snapshots")

    add("07_func_rank_ties", "functional", block([
        "INIT 100 100 3",
        "RECRUIT 10",
        "DEPLOY 2 10",
        "QUERY TOP 5",
        "RECRUIT 6",
        "DEPLOY 1 3",
        "QUERY TOP 2",
        "QUERY TOP 1",
    ]), "Power ties resolve by ascending sector id")

    add("08_func_stats_aggregates", "functional", block([
        "INIT 2500 1200 8",
        "RECRUIT 120",
        "DEPLOY 5 50",
        "DEPLOY 4 40",
        "DEPLOY 3 30",
        "STEP",
        "STATS",
        "QUERY TOP 4",
        "STEP",
        "STATS",
    ]), "Totals, integer mean, median, max/min and battle score")

    add("09_func_turn_limit", "functional", block([
        "INIT 300 100 2",
        "RECRUIT 10",
        "DEPLOY 1 10",
        "STEP",
        "STEP",
        "STEP",
        "UNDO",
        "STEP",
        "STATS",
    ]), "Turn limit exhaustion, rejected tick and undo recovery")

    add("10_func_cross_command", "functional", block([
        "INIT 600 250 5",
        "RECRUIT 24",
        "DEPLOY 1 12",
        "DEPLOY 2 12",
        "STEP",
        "STATE",
        "UNDO",
        "RECRUIT 4",
        "DEPLOY 3 4",
        "QUERY SECTOR 2",
        "STATS",
        "STATE",
    ]), "Interleaved mutations, queries and rollback across commands")


def build_boundary():
    add("11_edge_empty", "boundary", "\n   \n\t\n\n", "Whitespace-only stdin exits cleanly with no output")

    add("12_edge_thresholds", "boundary", block([
        "INIT 100 20 1",
        "RECRUIT 10",
        "DEPLOY 1 10",
        "STEP",
        "STEP",
        "INIT 0 0 1",
        "RECRUIT 1",
        "RECRUIT 0",
        "DEPLOY 1 1",
        "DEPLOY 5 1",
        "QUERY TOP 5",
        "QUERY SECTOR 5",
    ]), "Exact resource boundaries and one-tick turn limit")

    add("13_edge_zero_neg_extremes", "boundary", block([
        "INIT 0 0 1",
        "INIT -1 5 2",
        "INIT 1000001 5 2",
        "INIT 10 20 0",
        "INIT 10 20 1001",
        "INIT +10 +20 3",
        "RECRUIT +2",
        "QUERY TOP 0",
        "QUERY TOP 6",
        "QUERY SECTOR 0",
        "QUERY SECTOR 6",
        "DEPLOY 1 -1",
        "STATE",
    ]), "Zero and negative domains, signed tokens and sector bounds")

    add("14_edge_single_ties", "boundary", block([
        "INIT 1000 1000 3",
        "RECRUIT 1",
        "DEPLOY 1 1",
        "QUERY SECTOR 1",
        "QUERY TOP 5",
        "UNDO",
        "RECRUIT 10",
        "DEPLOY 2 10",
        "QUERY TOP 5",
        "QUERY TOP 4",
    ]), "Single-troop deployment and equal-power ranking tie-break")


def build_control_flow():
    add("15_cf_early_exits", "control_flow", block([
        "RECRUIT 5",
        "STEP",
        "STATE",
        "INIT 300 120 4",
        "",
        "  ",
        "RECRUIT 6",
        "QUIT",
        "RECRUIT 99",
        "STATS",
    ]), "ERR STATE guards, blank-line skips and QUIT short circuit")

    step_lines = ["INIT 500 200 25", "RECRUIT 100", "DEPLOY 1 100"]
    for _ in range(24):
        step_lines.append("STEP")
    step_lines.extend(["STATE", "STATS", "QUERY SECTOR 1", "QUERY TOP 5"])
    add("16_cf_loop_continue_break", "control_flow", block(step_lines),
        "Supply depletion, per-tick desertion loop and top-k clamp")


def build_errors():
    add("17_err_syntax_args", "error_handling", block([
        "INIT 1000 500 3",
        "RECRUIT",
        "RECRUIT 5 6",
        "DEPLOY 1",
        "DEPLOY 1 2 3",
        "QUERY",
        "QUERY SECTOR",
        "QUERY SECTOR abc",
        "QUERY BOGUS 1",
        "STEP extra",
        "STATE extra",
        "STATS extra",
        "RECRUIT five",
        "RECRUIT 5x",
        "FRONTIER 1",
        "RECRUIT 5",
        "STATE",
    ]), "Arity, token type and unknown-command errors followed by recovery")

    add("18_err_domain_recovery", "error_handling", block([
        "INIT 1000 500 3",
        "RECRUIT 0",
        "RECRUIT 10001",
        "RECRUIT 300",
        "DEPLOY 9 5",
        "DEPLOY 0 5",
        "DEPLOY 1 10001",
        "DEPLOY 2 999",
        "RECRUIT 10",
        "DEPLOY 4 5",
        "UNDO",
        "UNDO",
        "UNDO",
        "INIT 0 0 2",
        "RECRUIT 1",
        "RECRUIT 1",
        "QUERY TOP 3",
        "STATS",
    ]), "Domain, sector, reserve, gold and empty-undo errors with recovery")


def build_stress():
    rng = random.Random(2026)
    lines = ["INIT 100000 5000 400"]
    for _ in range(680):
        pick = rng.randint(0, 100)
        if pick < 30:
            lines.append("RECRUIT %d" % rng.randint(1, 60))
        elif pick < 58:
            lines.append("DEPLOY %d %d" % (rng.randint(1, 5), rng.randint(1, 40)))
        elif pick < 74:
            lines.append("STEP")
        elif pick < 84:
            lines.append("UNDO")
        elif pick < 90:
            lines.append("QUERY TOP %d" % rng.randint(1, 5))
        elif pick < 94:
            lines.append("QUERY SECTOR %d" % rng.randint(1, 5))
        elif pick < 97:
            lines.append("STATE")
        elif pick < 99:
            lines.append("STATS")
        else:
            lines.append("RECRUIT %d" % rng.randint(0, 20000))
    lines.append("STATS")
    add("19_stress_scale", "stress", block(lines),
        "680 deterministic mixed commands over a long campaign")

    churn = ["INIT 50000 4000 600"]
    for idx in range(700):
        cycle = idx % 7
        if cycle == 0:
            churn.append("RECRUIT %d" % (3 + idx % 17))
        elif cycle == 1:
            churn.append("DEPLOY %d %d" % (1 + idx % 5, 2 + idx % 11))
        elif cycle == 2:
            churn.append("STEP")
        elif cycle == 3:
            churn.append("UNDO")
        elif cycle == 4:
            churn.append("QUERY TOP %d" % (1 + idx % 5))
        elif cycle == 5:
            churn.append("STATE")
        else:
            churn.append("QUERY SECTOR %d" % (1 + (idx * 3) % 5))
    churn.extend(["UNDO", "UNDO", "UNDO", "STATS", "STATE"])
    add("20_stress_adversarial_churn", "stress", block(churn),
        "700 interleaved add/deploy/step/undo/query cycles")


def write_manifest():
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    path = os.path.join(BASE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    build_basic()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    write_manifest()
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
