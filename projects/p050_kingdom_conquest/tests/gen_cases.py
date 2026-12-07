"""Deterministic generator for the Kingdom Conquest semantic test suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
DEFAULT_TIMEOUT = 2000
STRESS_TIMEOUT = 4000


def emit_case(cases, name, tag, lines, description, timeout=DEFAULT_TIMEOUT):
    path = os.path.join(CASES, name + ".in")
    body = "\n".join(lines)
    if body:
        body += "\n"
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    cases.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    })


def stress_scale(rng):
    lines = ["INIT 5000 5000 5000"]
    kinds = ["farm", "mine", "barracks", "wall"]
    units = ["infantry", "archer", "cavalry"]
    queries = ["QUERY STATE", "QUERY ARMY", "QUERY RES", "QUERY BUILD", "STATS"]
    for _ in range(700):
        pick = rng.randint(0, 9)
        if pick <= 2:
            lines.append("BUILD %s %d" % (rng.choice(kinds), rng.randint(1, 5)))
        elif pick <= 4:
            lines.append("TRAIN %s %d" % (rng.choice(units), rng.randint(1, 8)))
        elif pick == 5:
            lines.append("TICK %d" % rng.randint(1, 12))
        elif pick == 6:
            lines.append("RAID %d" % rng.randint(1, 8))
        elif pick == 7:
            lines.append("UNDO %d" % rng.randint(1, 6))
        elif pick == 8:
            lines.append("RANK %d" % rng.randint(1, 8))
        else:
            lines.append(rng.choice(queries))
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def stress_churn(rng):
    lines = ["INIT 3000 3000 3000"]
    kinds = ["farm", "mine", "barracks", "wall"]
    units = ["infantry", "archer", "cavalry"]
    queries = ["QUERY STATE", "QUERY ARMY", "QUERY BUILD", "STATS", "QUERY TARGET 4"]
    for index in range(400):
        roll = index % 6
        if roll == 0:
            lines.append("BUILD %s %d" % (rng.choice(kinds), rng.randint(1, 4)))
        elif roll == 1:
            lines.append("TRAIN %s %d" % (rng.choice(units), rng.randint(1, 6)))
        elif roll == 2:
            lines.append("TICK %d" % rng.randint(1, 5))
        elif roll == 3:
            lines.append("RAID %d" % rng.randint(1, 8))
        elif roll == 4:
            lines.append("UNDO %d" % rng.randint(1, 3))
        else:
            lines.append(rng.choice(queries))
    lines.append("QUERY STATE")
    lines.append("QUIT")
    return lines


def build_cases():
    cases = []
    emit_case(cases, "01_smoke_basic", "smoke", [
        "INIT 300 300 300",
        "BUILD farm 2",
        "BUILD mine 2",
        "TRAIN infantry 3",
        "QUERY RES",
        "QUERY ARMY",
        "QUERY BUILD",
        "STATS",
        "QUIT",
    ], "basic initialization, construction, training and projections")

    emit_case(cases, "02_smoke_workflow", "smoke", [
        "INIT 400 300 400",
        "BUILD barracks 1",
        "BUILD farm 2",
        "TRAIN archer 4",
        "TICK 3",
        "RAID 1",
        "QUERY TARGET 1",
        "RANK 3",
        "STATS",
        "QUIT",
    ], "single campaign: train, tick, raid and rank")

    emit_case(cases, "03_func_economy", "functional", [
        "INIT 120 40 90",
        "BUILD farm 2",
        "BUILD mine 1",
        "BUILD wall 1",
        "TRAIN infantry 2",
        "TICK 5",
        "QUERY RES",
        "TICK 10",
        "QUERY BUILD",
        "QUERY ARMY",
        "STATS",
        "QUIT",
    ], "per-tick production, upkeep and building totals")

    emit_case(cases, "04_func_training_cap", "functional", [
        "INIT 800 600 400",
        "BUILD barracks 2",
        "TRAIN infantry 10",
        "TRAIN archer 5",
        "TRAIN cavalry 4",
        "QUERY ARMY",
        "BUILD barracks 1",
        "TRAIN cavalry 3",
        "QUERY ARMY",
        "STATS",
        "QUIT",
    ], "army cap growth from barracks and mixed unit power")

    emit_case(cases, "05_func_raid_win_chain", "functional", [
        "INIT 900 700 500",
        "BUILD barracks 2",
        "TRAIN cavalry 20",
        "RAID 1",
        "QUERY TARGET 1",
        "RAID 2",
        "RAID 8",
        "QUERY TARGET 8",
        "RAID 3",
        "RANK 8",
        "STATS",
        "QUIT",
    ], "three conquests with loot, casualties and army exhaustion")

    emit_case(cases, "06_func_raid_loss", "functional", [
        "INIT 300 300 300",
        "BUILD barracks 1",
        "TRAIN infantry 5",
        "RAID 3",
        "QUERY ARMY",
        "TRAIN infantry 3",
        "RAID 2",
        "TRAIN cavalry 6",
        "RAID 2",
        "STATS",
        "QUIT",
    ], "defeat casualties, recovery training and a later win")

    emit_case(cases, "07_func_undo_chain", "functional", [
        "INIT 400 400 400",
        "BUILD farm 3",
        "BUILD mine 2",
        "TRAIN infantry 6",
        "TICK 4",
        "RAID 1",
        "QUERY STATE",
        "UNDO",
        "QUERY STATE",
        "UNDO 3",
        "QUERY STATE",
        "UNDO 10",
        "QUERY STATE",
        "UNDO",
        "BUILD wall 1",
        "STATS",
        "QUIT",
    ], "snapshot undo of one, several and all actions then replay")

    emit_case(cases, "08_func_rank_ties", "functional", [
        "INIT 500 500 500",
        "BUILD barracks 1",
        "TRAIN cavalry 8",
        "RANK",
        "RAID 1",
        "RAID 2",
        "QUERY TARGET 2",
        "RANK 3",
        "RANK 8",
        "STATS",
        "QUIT",
    ], "score ties by id and conquered targets leaving the ranking")

    emit_case(cases, "09_func_query_matrix", "functional", [
        "INIT 100 50 100",
        "QUERY RES",
        "QUERY ARMY",
        "QUERY BUILD",
        "QUERY STATE",
        "QUERY TARGET 1",
        "QUERY TARGET 7",
        "BUILD wall 2",
        "TRAIN archer 1",
        "QUERY BUILD",
        "QUERY ARMY",
        "QUERY TARGET 99",
        "QUIT",
    ], "every query projection before and after mutations")

    emit_case(cases, "10_func_conquest_payout", "functional", [
        "INIT 200 150 200",
        "BUILD barracks 1",
        "TRAIN infantry 6",
        "QUERY RES",
        "RAID 1",
        "QUERY RES",
        "QUERY TARGET 1",
        "RAID 1",
        "STATS",
        "QUIT",
    ], "exact loot and food payout for a minimal winning raid")

    emit_case(cases, "11_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        "STATS",
        "INIT 0 0 0",
        "STATS",
        "TICK 1",
        "QUERY RES",
        "RANK 1",
        "QUIT",
    ], "blank lines and an all-zero kingdom")

    emit_case(cases, "12_edge_thresholds", "boundary", [
        "INIT 30 0 20",
        "BUILD farm 1",
        "BUILD farm 1",
        "TICK 1",
        "QUERY RES",
        "INIT 300 200 100",
        "BUILD barracks 1",
        "TRAIN infantry 20",
        "TRAIN infantry 1",
        "INIT 200 100 200",
        "BUILD barracks 1",
        "TRAIN infantry 6",
        "QUERY ARMY",
        "RAID 1",
        "STATS",
        "QUIT",
    ], "exact resource, cap and power equality boundaries")

    emit_case(cases, "13_edge_zero_neg_extremes", "boundary", [
        "INIT -1 5 5",
        "INIT 5 -1 5",
        "INIT 2000000 0 0",
        "INIT 0 0 0",
        "BUILD farm 0",
        "TRAIN infantry 0",
        "TICK 0",
        "TICK 501",
        "RANK 0",
        "UNDO 0",
        "RAID 0",
        "RAID 9",
        "BUILD wall 1",
        "TRAIN infantry 1",
        "STATS",
        "QUERY STATE",
        "QUIT",
    ], "negative, zero, oversized and out-of-range arguments")

    emit_case(cases, "14_edge_single_and_ties", "boundary", [
        "INIT 1000000 1000000 1000000",
        "BUILD barracks 20",
        "TRAIN cavalry 50",
        "RAID 7",
        "QUERY ARMY",
        "RAID 6",
        "RAID 5",
        "BUILD farm 1",
        "TICK 1",
        "RANK 1",
        "STATS",
        "QUIT",
    ], "maximum stockpile, huge army and a single ranking row")

    emit_case(cases, "15_cf_early_exits", "control_flow", [
        "BUILD farm 1",
        "TRAIN infantry 1",
        "QUERY RES",
        "TICK 1",
        "INIT 100 100 100",
        "BUILD farm 99",
        "BUILD dragon 1",
        "TRAIN navy 1",
        "TICK abc",
        "UNDO 1",
        "RAID 1",
        "QUIT extra",
        "RANK",
        "QUERY TARGET 1",
        "QUIT",
    ], "guard clauses returning before any state change")

    emit_case(cases, "16_cf_loop_continue_break", "control_flow", [
        "INIT 500 100 300",
        "BUILD barracks 1",
        "TRAIN infantry 20",
        "TICK 1",
        "QUERY ARMY",
        "TICK 3",
        "QUERY ARMY",
        "BUILD farm 2",
        "TICK 5",
        "QUERY ARMY",
        "RAID 1",
        "RAID 3",
        "RAID 3",
        "QUERY ARMY",
        "STATS",
        "QUIT",
    ], "famine unit removal loops and raid casualty break")

    emit_case(cases, "17_err_syntax_args", "error_handling", [
        "INIT 100 100 100",
        "INIT",
        "INIT 1 2",
        "INIT a b c",
        "BUILD farm",
        "BUILD farm 1 2",
        "TRAIN infantry",
        "TICK",
        "RAID",
        "UNDO 1 2 3",
        "QUERY",
        "QUERY TARGET",
        "QUERY TARGET x",
        "QUERY FOO",
        "RANK 1 2",
        "STATS extra",
        "FOO",
        "QUIT extra",
        "INIT 100 100 100",
        "TICK 1",
        "STATS",
        "QUIT",
    ], "syntax and arity failures followed by a valid recovery")

    emit_case(cases, "18_err_domain_recovery", "error_handling", [
        "INIT 500 500 500",
        "BUILD barracks 1",
        "TRAIN cavalry 5",
        "TRAIN infantry 20",
        "TRAIN infantry 8",
        "BUILD farm 1",
        "TICK 1",
        "RAID 99",
        "RAID 3",
        "RAID 3",
        "RAID 7",
        "RAID 1",
        "TRAIN infantry 1",
        "RAID 1",
        "QUERY TARGET 3",
        "STATS",
        "QUIT",
    ], "resource, cap, id, conquered and empty-army errors with recovery")

    emit_case(cases, "19_stress_scale", "stress", stress_scale(random.Random(2026)),
             "700 deterministic mixed commands at scale", STRESS_TIMEOUT)

    emit_case(cases, "20_stress_adversarial_churn", "stress", stress_churn(random.Random(2026)),
             "400 interleaved build/train/tick/raid/undo/query commands", STRESS_TIMEOUT)

    manifest = {
        "schema_version": "2.0",
        "task_id": "p050_kingdom_conquest",
        "default_timeout_ms": DEFAULT_TIMEOUT,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    build_cases()
    print("generated 20 cases")
