#!/usr/bin/env python3
"""Generate deterministic semantic-preservation cases for the skill analyzer."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
MANIFEST = os.path.join(BASE, "manifest.json")


def write_case(cases, case_id, tag, description, lines):
    """Write one input file and append its manifest entry."""
    name = case_id + ".in"
    path = os.path.join(CASES_DIR, name)
    text = "\n".join(lines) + "\n"
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def add(skill_id, name, attr, complexity, progression):
    """Build a canonical ADD command."""
    return "ADD %d %s %d %d %d" % (skill_id, name, attr, complexity, progression)


def main():
    """Create 20 cases spanning all required protocol tags."""
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = []

    write_case(cases, "01_smoke_basic", "smoke", "Single add, evaluation, state and statistics.", [
        "INIT",
        add(1, "Blade", 30, 50, 40),
        "EVAL 1",
        "STATE 1",
        "STATS",
        "QUIT",
    ])

    write_case(cases, "02_smoke_workflow", "smoke", "Add, update, rank, query, undo and delete workflow.", [
        "INIT",
        add(2, "Shield", 20, 70, 10),
        add(7, "Fireball", 80, 90, 60),
        "UPDATE 2 40 60 30",
        "RANK 3",
        "QUERY NOVICE",
        "STATS",
        "UNDO",
        "DEL 7",
        "STATS",
        "QUIT",
    ])

    write_case(cases, "03_func_add_eval", "functional", "Every tier boundary is reached through scoring.", [
        "INIT",
        add(5, "Spark", 5, 5, 5),
        add(20, "Ward", 20, 20, 20),
        add(40, "Focus", 40, 40, 40),
        add(60, "Rune", 60, 60, 60),
        add(80, "Dragon", 80, 80, 80),
        "EVAL 5",
        "EVAL 20",
        "EVAL 40",
        "EVAL 60",
        "EVAL 80",
        "STATE 40",
        "QUIT",
    ])

    write_case(cases, "04_func_update_delete", "functional", "Mutation paths and post-delete lookups.", [
        "INIT",
        add(11, "Leather", 10, 20, 30),
        add(12, "Chain", 30, 40, 50),
        "UPDATE 11 90 90 90",
        "EVAL 11",
        "DEL 12",
        "EVAL 12",
        "QUERY ALL",
        "RANK 5",
        "STATS",
        "QUIT",
    ])

    write_case(cases, "05_func_rank_ties", "functional", "Equal scores must resolve by ascending id.", [
        "INIT",
        add(9, "Zebra", 40, 40, 40),
        add(3, "Alpha", 40, 40, 40),
        add(6, "Mid", 40, 40, 40),
        "RANK 2",
        "STATS",
        "UPDATE 6 80 80 80",
        "RANK 4",
        "EVAL 3",
        "QUIT",
    ])

    write_case(cases, "06_func_query_filter", "functional", "Tier filtering including ALL and lowercase input.", [
        "INIT",
        add(1, "N1", 10, 10, 10),
        add(2, "N2", 19, 19, 19),
        add(3, "I1", 20, 20, 20),
        add(4, "I2", 39, 39, 39),
        add(5, "A1", 40, 40, 40),
        add(6, "A2", 59, 59, 59),
        add(7, "E1", 60, 60, 60),
        add(8, "E2", 79, 79, 79),
        add(9, "M1", 80, 80, 80),
        add(10, "M2", 100, 100, 100),
        "QUERY NOVICE",
        "QUERY intermediate",
        "QUERY ADVANCED",
        "QUERY expert",
        "QUERY MASTER",
        "QUERY ALL",
        "QUIT",
    ])

    write_case(cases, "07_func_stats_median", "functional", "Even median, odd median and tier histogram counts.", [
        "INIT",
        add(1, "A", 10, 10, 10),
        add(2, "B", 20, 20, 20),
        add(3, "C", 40, 40, 40),
        add(4, "D", 80, 80, 80),
        "STATS",
        add(5, "E", 60, 60, 60),
        "STATS",
        "UPDATE 1 100 100 100",
        "STATS",
        "QUIT",
    ])

    write_case(cases, "08_func_undo_chain", "functional", "LIFO undo of add, update and delete actions.", [
        "INIT",
        add(1, "Blade", 10, 20, 30),
        "UPDATE 1 80 80 80",
        "DEL 1",
        "UNDO",
        "EVAL 1",
        "UNDO",
        "STATE 1",
        "UNDO",
        "EVAL 1",
        "UNDO",
        "STATS",
        "INIT",
        "UNDO",
        "QUIT",
    ])

    write_case(cases, "09_func_cross_state", "functional", "Commands share store and history across turns.", [
        "ADD 4 Oak 20 30 40",
        "ADD 8 Ash 60 50 70",
        "RANK 2",
        "UPDATE 4 90 10 50",
        "EVAL 4",
        "UNDO",
        "STATE 4",
        "QUERY ALL",
        "DEL 8",
        "UNDO",
        "STATS",
        "QUIT",
    ])

    write_case(cases, "10_func_identity_reuse", "functional", "Duplicate ids fail while ids are reusable after delete.", [
        "INIT",
        add(12, "Old", 1, 1, 1),
        add(12, "New", 50, 50, 50),
        "DEL 12",
        add(12, "Again", 70, 70, 70),
        "STATE 12",
        add(13, "SameName", 5, 5, 5),
        add(14, "SameName", 95, 95, 95),
        "QUERY ALL",
        "QUIT",
    ])

    write_case(cases, "11_edge_empty", "boundary", "Empty input state, blank lines and empty undo.", [
        "",
        "   ",
        "STATS",
        "QUERY ALL",
        "RANK 1",
        "UNDO",
        "\t",
        "QUIT",
    ])

    write_case(cases, "12_edge_thresholds", "boundary", "Exact comparisons at 19/20, 39/40, 59/60, 79/80.", [
        "INIT",
        add(1, "T19", 19, 19, 19),
        add(2, "T20", 20, 20, 20),
        add(3, "T39", 39, 39, 39),
        add(4, "T40", 40, 40, 40),
        add(5, "T59", 59, 59, 59),
        add(6, "T60", 60, 60, 60),
        add(7, "T79", 79, 79, 79),
        add(8, "T80", 80, 80, 80),
        add(9, "T100", 100, 100, 100),
        "EVAL 1",
        "EVAL 2",
        "EVAL 3",
        "EVAL 4",
        "EVAL 5",
        "EVAL 6",
        "EVAL 7",
        "EVAL 8",
        "EVAL 9",
        "QUERY INTERMEDIATE",
        "QUERY EXPERT",
        "QUIT",
    ])

    write_case(cases, "13_edge_zero_neg_extremes", "boundary", "Zero, negative, overflow and long-name guards.", [
        "INIT",
        add(0, "Zero", 10, 10, 10),
        add(-5, "Negative", 10, 10, 10),
        add(1, "Good", 0, 50, 50),
        add(2, "Good", 101, 50, 50),
        add(3, "Good", -1, 50, 50),
        add(4, "ABCDEFGHIJKLMNOPQRSTUVWXYZ123456", 10, 10, 10),
        add(2000000001, "Huge", 10, 10, 10),
        add(5, "Last", 100, 100, 100),
        "UPDATE 5 0 0 0",
        "UPDATE 5 101 101 101",
        "QUERY ALL",
        "STATS",
        "QUIT",
    ])

    write_case(cases, "14_edge_single_ties", "boundary", "Single record, oversized rank request and a tie group.", [
        "INIT",
        add(1, "Only", 50, 50, 50),
        "RANK 5",
        "UPDATE 1 50 50 50",
        "STATS",
        add(2, "TieA", 30, 30, 30),
        add(3, "TieB", 30, 30, 30),
        add(4, "TieC", 30, 30, 30),
        "RANK 10",
        "QUIT",
    ])

    write_case(cases, "15_cf_early_exits", "control_flow", "Guard clauses reject work before later branches.", [
        "INIT",
        "EVAL 9",
        "STATE 9",
        "ADD 1 TooShort 10 20",
        "ADD 2 Guarded 10 20 30 extra",
        "ADD 3 Valid 10 20 30",
        "DEL 9",
        "EVAL 3",
        "QUERY UNKNOWN",
        "QUERY ALL",
        "UNDO",
        "QUIT",
    ])

    write_case(cases, "16_cf_loop_continue_break", "control_flow", "Scans skip non-matching entries and drain many rows.", [
        "INIT",
    ] + [add(i, "M%d" % i, (i * 7) % 100 + 1, (i * 11) % 100 + 1, (i * 13) % 100 + 1) for i in range(1, 41)] + [
        "QUERY NOVICE",
        "QUERY MASTER",
        "RANK 7",
        "STATS",
        "DEL 999",
        "DEL 1",
        "UNDO",
        "QUERY ADVANCED",
        "QUIT",
    ])

    write_case(cases, "17_err_syntax_args", "error_handling", "Bad arity, tokens and commands are recoverable.", [
        "INIT",
        "ADD",
        "ADD 1",
        "ADD 1 Name 10 20 30 40",
        "UPDATE 1 10",
        "DEL",
        "BOGUS 1",
        "INIT extra",
        "quuit",
        add(1, "Fine", 10, 20, 30),
        "EVAL 1",
        "QUIT",
    ])

    write_case(cases, "18_err_domain_recovery", "error_handling", "Range, duplicate, missing and empty domains recover.", [
        "INIT",
        add(1, "Base", 1, 1, 1),
        add(1, "Dup", 2, 2, 2),
        add(2, "Bad", 0, 5, 5),
        add(3, "Bad", 5, 101, 5),
        "UPDATE 1 0 50 50",
        "UPDATE 99 50 50 50",
        "DEL 99",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY ALL",
        "STATS",
        "QUIT",
    ])

    rng = random.Random(2026)
    stress = ["INIT"]
    ids = []
    for index in range(420):
        skill_id = 1000 + index
        attr = rng.randint(1, 100)
        complexity = rng.randint(1, 100)
        progression = rng.randint(1, 100)
        stress.append(add(skill_id, "S%d" % index, attr, complexity, progression))
        ids.append(skill_id)
    for _ in range(120):
        skill_id = rng.choice(ids)
        stress.append("UPDATE %d %d %d %d" % (skill_id, rng.randint(1, 100), rng.randint(1, 100), rng.randint(1, 100)))
    for _ in range(30):
        stress.append("QUERY %s" % rng.choice(["NOVICE", "INTERMEDIATE", "ADVANCED", "EXPERT", "MASTER", "ALL"]))
    for _ in range(30):
        stress.append("RANK %d" % rng.randint(1, 40))
    for _ in range(20):
        stress.append("STATS")
    for _ in range(20):
        stress.append("EVAL %d" % rng.choice(ids))
    for _ in range(20):
        stress.append("UNDO")
    stress.append("QUIT")
    write_case(cases, "19_stress_scale", "stress", "Hundreds of adds, updates, scans, stats and undos.", stress)

    churn_rng = random.Random(2026)
    churn = ["INIT"]
    known = set()
    next_id = 5000
    for index in range(60):
        skill_id = next_id + index
        known.add(skill_id)
        churn.append(add(skill_id, "C%d" % index, churn_rng.randint(1, 100), churn_rng.randint(1, 100), churn_rng.randint(1, 100)))
    for step in range(520):
        choice = churn_rng.randint(0, 99)
        if choice < 24:
            skill_id = next_id
            next_id += 1
            known.add(skill_id)
            churn.append(add(skill_id, "N%d" % step, churn_rng.randint(1, 100), churn_rng.randint(1, 100), churn_rng.randint(1, 100)))
        elif choice < 49:
            skill_id = churn_rng.choice(list(known)) if known else 1
            churn.append("UPDATE %d %d %d %d" % (skill_id, churn_rng.randint(1, 100), churn_rng.randint(1, 100), churn_rng.randint(1, 100)))
        elif choice < 66:
            skill_id = churn_rng.choice(list(known)) if known else 1
            if skill_id in known:
                known.remove(skill_id)
            churn.append("DEL %d" % skill_id)
        elif choice < 84:
            churn.append("UNDO")
        elif choice < 94:
            churn.append("QUERY %s" % churn_rng.choice(["NOVICE", "ADVANCED", "MASTER", "ALL"]))
        else:
            churn.append("RANK %d" % churn_rng.randint(1, 30))
    churn.append("STATS")
    churn.append("QUIT")
    write_case(cases, "20_stress_adversarial_churn", "stress", "Interleaved add/update/delete/undo/filter churn.", churn)

    manifest = {
        "schema_version": "2.0",
        "task_id": "p230_skill_level_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
