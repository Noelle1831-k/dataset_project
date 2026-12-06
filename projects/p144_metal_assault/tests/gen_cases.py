"""Deterministic generator for the Metal Assault semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(2026)

MANIFEST = {
    "schema_version": "2.0",
    "task_id": "p144_metal_assault",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [],
}


def emit(cid, tag, description, lines):
    text = "\n".join(lines)
    if not text.endswith("\n"):
        text += "\n"
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    MANIFEST["cases"].append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_smoke():
    emit("01_smoke_basic", "smoke", "Init, spawn one contact, fire, report state.", [
        "INIT 2 300",
        "SPAWN 1 80 6 2",
        "ENGAGE 1 1 3",
        "QUERY STATE",
        "STATS",
        "QUIT",
    ])
    emit("02_smoke_workflow", "smoke", "Two contacts, kill, reload, upgrade, rank.", [
        "INIT 3 900",
        "SPAWN 10 50 8 0",
        "SPAWN 11 120 4 6",
        "ENGAGE 1 10 5",
        "RELOAD 1 4",
        "UPGRADE 2",
        "QUERY LIST",
        "QUERY RANK 2",
        "QUERY STATE",
    ])


def build_functional():
    emit("03_func_init_reset", "functional", "Repeated INIT rebuilds squad and drops history.", [
        "INIT 3 400",
        "SPAWN 1 40 5 0",
        "ENGAGE 1 1 2",
        "INIT 2 100",
        "QUERY STATE",
        "UNDO",
        "QUERY RANK 5",
        "STATS",
    ])
    emit("04_func_spawn_validation", "functional", "Spawn success, duplicate id and range rejects.", [
        "INIT 2 500",
        "SPAWN 7 200 40 10",
        "SPAWN 7 200 40 10",
        "SPAWN 8 0 10 0",
        "SPAWN 9 501 10 0",
        "SPAWN 10 100 101 0",
        "SPAWN 11 100 10 51",
        "SPAWN 12 100 10 50",
        "QUERY LIST",
        "QUERY ENEMY 7",
        "QUERY ENEMY 12",
    ])
    emit("05_func_engage_damage", "functional", "Armor clamp, overkill cap and kill bonus points.", [
        "INIT 2 0",
        "SPAWN 1 7 9 40",
        "SPAWN 2 200 3 0",
        "ENGAGE 1 1 30",
        "QUERY SOLDIER 1",
        "QUERY ENEMY 1",
        "ENGAGE 2 2 30",
        "QUERY SOLDIER 2",
        "STATS",
    ])
    emit("06_func_reload_funds", "functional", "Reload pricing, ammo cap and insufficient funds.", [
        "INIT 2 100",
        "RELOAD 1 5",
        "RELOAD 1 5",
        "RELOAD 1 30",
        "RELOAD 2 30",
        "RELOAD 2 1",
        "QUERY SOLDIER 1",
        "QUERY SOLDIER 2",
        "RELOAD 9 3",
        "QUERY STATE",
    ])
    emit("07_func_upgrade_tiers", "functional", "Four upgrades reach the tier cap then MAX_TIER.", [
        "INIT 2 5000",
        "UPGRADE 1",
        "UPGRADE 1",
        "UPGRADE 1",
        "UPGRADE 1",
        "UPGRADE 1",
        "QUERY SOLDIER 1",
        "UPGRADE 2",
        "QUERY SOLDIER 2",
        "STATS",
    ])
    emit("08_func_undo_chain", "functional", "Stack of mutations undone one snapshot at a time.", [
        "INIT 2 400",
        "SPAWN 1 90 7 1",
        "ENGAGE 1 1 4",
        "UNDO",
        "QUERY ENEMY 1",
        "UNDO",
        "QUERY LIST",
        "SPAWN 2 60 5 2",
        "RELOAD 2 6",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY STATE",
    ])
    emit("09_func_query_reports", "functional", "Every read-only report shape on a small world.", [
        "INIT 3 250",
        "SPAWN 4 90 12 3",
        "SPAWN 5 40 12 0",
        "SPAWN 6 30 2 8",
        "ENGAGE 3 4 4",
        "QUERY SOLDIER 3",
        "QUERY ENEMY 4",
        "QUERY ENEMY 6",
        "QUERY LIST",
        "QUERY RANK 3",
        "QUERY STATE",
        "STATS",
    ])
    emit("10_func_cross_command", "functional", "Funds, ammo and score interact across commands.", [
        "INIT 4 620",
        "SPAWN 1 150 20 5",
        "SPAWN 2 150 10 0",
        "ENGAGE 1 1 6",
        "RELOAD 1 6",
        "UPGRADE 1",
        "ENGAGE 1 1 6",
        "RELOAD 2 10",
        "UPGRADE 2",
        "UPGRADE 2",
        "ENGAGE 2 2 5",
        "QUERY RANK 4",
        "STATS",
        "QUERY LIST",
    ])
    emit("21_func_armor_penetration", "functional", "Tier versus armor floor of one damage per shot.", [
        "INIT 2 4000",
        "SPAWN 1 300 50 50",
        "SPAWN 2 300 50 12",
        "ENGAGE 1 1 10",
        "UPGRADE 1",
        "UPGRADE 1",
        "UPGRADE 1",
        "UPGRADE 1",
        "ENGAGE 1 1 10",
        "ENGAGE 2 2 3",
        "QUERY ENEMY 1",
        "QUERY ENEMY 2",
    ])
    emit("22_edge_undo_after_init", "functional", "INIT clears the undo stack and bounded history.", [
        "INIT 1 50",
        "UNDO",
        "SPAWN 1 10 1 0",
        "UNDO",
        "UNDO",
        "UNDO",
        "INIT 2 0",
        "UNDO",
        "QUERY STATE",
    ])


def build_boundary():
    emit("11_edge_empty", "boundary", "Whitespace-only input with no commands.", [
        "",
        "   ",
        "\t",
        "",
    ])
    emit("12_edge_thresholds", "boundary", "Exact inclusive bounds for every numeric argument.", [
        "INIT 20 100000",
        "SPAWN 999 500 100 50",
        "SPAWN 1 1 1 0",
        "ENGAGE 1 999 30",
        "RELOAD 20 30",
        "RELOAD 20 1",
        "QUERY RANK 20",
        "QUERY RANK 1",
        "SPAWN 1000 500 100 50",
        "INIT 21 0",
        "INIT 0 0",
        "STATS",
    ])
    emit("13_edge_zero_neg_extremes", "boundary", "Zero and negative values rejected by range checks.", [
        "INIT 0 0",
        "INIT -1 10",
        "INIT 2 -1",
        "INIT 2 0",
        "SPAWN -5 10 1 0",
        "SPAWN 1 -5 1 0",
        "SPAWN 2 10 -1 0",
        "SPAWN 3 10 1 -1",
        "ENGAGE 1 1 0",
        "ENGAGE 1 1 -3",
        "RELOAD 1 0",
        "UPGRADE 0",
        "QUERY RANK 0",
        "QUERY RANK -2",
        "QUERY STATE",
        "STATS",
    ])
    emit("14_edge_single_and_ties", "boundary", "One soldier, equal scores and id tie-breaking.", [
        "INIT 1 0",
        "SPAWN 2 100 4 0",
        "ENGAGE 1 2 1",
        "QUERY SOLDIER 1",
        "STATS",
        "INIT 3 0",
        "SPAWN 5 10 3 0",
        "SPAWN 6 10 3 0",
        "SPAWN 7 10 3 0",
        "ENGAGE 2 5 1",
        "ENGAGE 3 6 1",
        "QUERY RANK 3",
        "QUERY LIST",
        "STATS",
    ])


def build_control_flow():
    emit("15_cf_early_exits", "control_flow", "Arity guards, unknown commands and bad subcommands.", [
        "INIT 2 200",
        "UNDO 1",
        "STATS 1",
        "QUERY",
        "QUERY SOLDIER",
        "QUERY STATE 1",
        "QUERY RANK",
        "SPAWN 1 10 1",
        "SPAWN 1 10 1 0 0",
        "ENGAGE 1 1",
        "RELOAD 1",
        "UPGRADE",
        "INIT",
        "BOGUS 1 2 3",
        "STATS",
    ])
    emit("16_cf_loop_continue_break", "control_flow", "Shot loops break on kill, blank lines skipped.", [
        "INIT 3 700",
        "SPAWN 1 3 9 0",
        "SPAWN 2 3 9 0",
        "SPAWN 3 250 15 9",
        "ENGAGE 1 1 30",
        "QUERY SOLDIER 1",
        "",
        "   ",
        "ENGAGE 2 2 30",
        "ENGAGE 3 3 2",
        "UNDO",
        "\t",
        "ENGAGE 3 3 30",
        "QUERY SOLDIER 3",
        "QUERY LIST",
        "STATS",
    ])


def build_errors():
    emit("17_err_syntax_args", "error_handling", "Non-numeric and malformed argument tokens.", [
        "INIT 2 300",
        "INIT two 300",
        "INIT 2 three",
        "SPAWN x 10 1 0",
        "SPAWN 1 y 1 0",
        "SPAWN 1 10 z 0",
        "SPAWN 1 10 1 w",
        "ENGAGE a 1 2",
        "ENGAGE 1 b 2",
        "ENGAGE 1 1 c",
        "ENGAGE 1.5 1 2",
        "RELOAD 1 +",
        "UPGRADE -",
        "QUERY SOLDIER x1",
        "QUERY RANK 2x",
        "QUERY WHAT",
        "SPAWN 2 +10 +2 +1",
        "QUERY ENEMY 2",
    ])
    emit("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.", [
        "INIT 2 60",
        "ENGAGE 1 4 3",
        "SPAWN 4 20 5 0",
        "ENGAGE 1 4 10",
        "RELOAD 1 25",
        "ENGAGE 1 4 5",
        "ENGAGE 1 4 5",
        "ENGAGE 1 4 1",
        "SPAWN 4 20 5 0",
        "UNDO",
        "QUERY STATE",
        "RELOAD 1 2",
        "UPGRADE 1",
        "UPGRADE 1",
        "QUERY SOLDIER 1",
        "STATS",
    ])


def build_stress():
    lines = ["INIT 6 8000"]
    eid = 1
    for i in range(640):
        roll = RNG.randint(0, 99)
        if roll < 30:
            lines.append("SPAWN %d %d %d %d" % (
                eid, RNG.randint(5, 200), RNG.randint(1, 100), RNG.randint(0, 50)))
            eid += 1
        elif roll < 56:
            lines.append("ENGAGE %d %d %d" % (
                RNG.randint(1, 6), RNG.randint(1, eid), RNG.randint(1, 12)))
        elif roll < 66:
            lines.append("RELOAD %d %d" % (RNG.randint(1, 6), RNG.randint(1, 10)))
        elif roll < 76:
            lines.append("UPGRADE %d" % RNG.randint(1, 6))
        elif roll < 84:
            mode = RNG.randint(0, 3)
            if mode == 0:
                lines.append("QUERY SOLDIER %d" % RNG.randint(1, 6))
            elif mode == 1:
                lines.append("QUERY ENEMY %d" % RNG.randint(1, eid))
            elif mode == 2:
                lines.append("QUERY RANK %d" % RNG.randint(1, 6))
            else:
                lines.append("QUERY LIST")
        elif roll < 92:
            lines.append("STATS")
        else:
            lines.append("UNDO")
    lines.append("QUERY STATE")
    emit("19_stress_scale", "stress", "640 deterministic mixed commands at squad scale.", lines)

    churn = ["INIT 4 3000"]
    eid = 1
    pattern = ["SPAWN", "ENGAGE", "RELOAD", "QUERY", "UNDO",
               "SPAWN", "ENGAGE", "UPGRADE", "QUERY", "UNDO"]
    for i in range(440):
        step = pattern[i % len(pattern)]
        if step == "SPAWN":
            churn.append("SPAWN %d %d %d %d" % (
                eid, RNG.randint(10, 120), RNG.randint(1, 60), RNG.randint(0, 20)))
            eid += 1
        elif step == "ENGAGE":
            churn.append("ENGAGE %d %d %d" % (
                RNG.randint(1, 4), RNG.randint(1, eid), RNG.randint(1, 8)))
        elif step == "RELOAD":
            churn.append("RELOAD %d %d" % (RNG.randint(1, 4), RNG.randint(1, 6)))
        elif step == "UPGRADE":
            churn.append("UPGRADE %d" % RNG.randint(1, 4))
        elif step == "QUERY":
            pick = RNG.randint(0, 2)
            if pick == 0:
                churn.append("QUERY LIST")
            elif pick == 1:
                churn.append("QUERY RANK %d" % RNG.randint(1, 4))
            else:
                churn.append("QUERY STATE")
        else:
            churn.append("UNDO")
    churn.append("STATS")
    emit("20_stress_adversarial_churn", "stress", "440 interleaved add/update/delete/undo commands.", churn)


def main():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    path = os.path.join(BASE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(MANIFEST, handle, indent=2)
        handle.write("\n")
    print("cases=%d" % len(MANIFEST["cases"]))


if __name__ == "__main__":
    main()
