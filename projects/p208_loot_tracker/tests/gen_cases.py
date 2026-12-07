"""Deterministic generator for the p208_loot_tracker semantic test suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
TASK_ID = "p208_loot_tracker"

CASES = []


def add_case(case_id, tag, description, lines):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": lines,
    })


def record(case_id, tag, description, lines):
    text = "\n".join(lines)
    if len(text) > 0:
        text += "\n"
    add_case(case_id, tag, description, text)


def smoke_cases():
    record("01_smoke_basic", "smoke", "Add two stacks, list and read statistics.",
           ["ADD 1 sword WEAPON 2 1500 5",
            "ADD 2 potion POTION 3 120 9",
            "LIST ALL id 10 -",
            "STATS",
            "QUIT"])
    record("02_smoke_workflow", "smoke", "Full CRUD plus tick, undo and exit code 0.",
           ["ADD 7 torch MISC 4 25 6",
            "UPDATE 7 5 30 2",
            "TICK 1",
            "LIST ALL value 5 -",
            "UNDO",
            "REMOVE 7",
            "STATS",
            "QUIT"])


def functional_cases():
    record("03_func_crud_lifecycle", "functional",
           "Create, update, delete and re-create the same identifier.",
           ["ADD 10 blade WEAPON 1 900 8",
            "UPDATE 10 3 1200 6",
            "ADD 11 shield ARMOR 2 450 4",
            "REMOVE 11",
            "ADD 11 shield ARMOR 1 500 4",
            "LIST ALL id 10 -",
            "STATS"])
    record("04_func_sort_orders", "functional",
           "Exercise every sort key with a five item inventory.",
           ["ADD 5 axe WEAPON 2 700 3",
            "ADD 2 bow WEAPON 1 1500 7",
            "ADD 9 cloak ARMOR 4 200 1",
            "ADD 1 ring MISC 6 90 9",
            "ADD 4 staff WEAPON 1 1500 5",
            "LIST ALL id 10 -",
            "LIST ALL name 10 -",
            "LIST ALL value 10 -",
            "LIST ALL qty 10 -",
            "LIST ALL expires 10 -"])
    record("05_func_category_filter", "functional",
           "Category predicates combined with limits and statistics.",
           ["ADD 1 a WEAPON 1 100 4",
            "ADD 2 b WEAPON 2 200 4",
            "ADD 3 c ARMOR 3 300 4",
            "ADD 4 d MISC 4 400 4",
            "LIST WEAPON value 10 -",
            "LIST ARMOR value 10 -",
            "LIST MISC id 2 -",
            "STATS"])
    record("06_func_search_filter", "functional",
           "Case-insensitive substring search with empty result and limit.",
           ["ADD 1 IronSword WEAPON 1 800 6",
            "ADD 2 ironhelm ARMOR 1 300 6",
            "ADD 3 goldcoin MISC 9 5 6",
            "LIST ALL id 10 iron",
            "LIST ALL id 10 IRON",
            "LIST ALL id 1 iron",
            "LIST ALL id 10 zzz",
            "STATS"])
    record("07_func_undo_chain", "functional",
           "Nested undo of add, update and remove restores exact fields.",
           ["ADD 1 gem MISC 2 500 5",
            "ADD 2 ore MISC 5 40 5",
            "UPDATE 1 9 600 4",
            "ADD 3 rune MISC 1 999 5",
            "UNDO",
            "UNDO",
            "LIST ALL id 10 -",
            "UNDO",
            "LIST ALL id 10 -",
            "UNDO",
            "STATS"])
    record("08_func_tick_expiry_alerts", "functional",
           "Tick notifications for imminent and newly expired stacks.",
           ["ADD 1 a MISC 1 10 1",
            "ADD 2 b MISC 1 10 2",
            "ADD 3 c MISC 1 10 3",
            "ADD 4 d MISC 1 10 4",
            "TICK 1",
            "TICK 1",
            "TICK 5",
            "LIST ALL expires 10 -",
            "STATS"])
    record("09_func_stats_aggregates", "functional",
           "Mean, median and top ranking on mixed integer totals.",
           ["ADD 1 a CAT 1 101 5",
            "ADD 2 b CAT 2 202 5",
            "ADD 3 c DOG 3 303 5",
            "ADD 4 d DOG 4 404 5",
            "ADD 5 e CAT 5 505 5",
            "STATS",
            "REMOVE 5",
            "STATS"])
    record("10_func_cross_command_state", "functional",
           "Interleaved updates, ticks and undos keep the index consistent.",
           ["ADD 1 a CAT 1 100 10",
            "ADD 2 b CAT 2 200 10",
            "UPDATE 2 4 250 3",
            "TICK 3",
            "UPDATE 1 2 150 7",
            "UNDO",
            "LIST ALL value 10 -",
            "UNDO",
            "LIST ALL expires 10 -",
            "REMOVE 2",
            "STATS"])


def boundary_cases():
    record("11_edge_empty", "boundary",
           "Empty and whitespace-only transcript must print nothing.",
           ["", "   ", "\t", ""])
    record("12_edge_thresholds", "boundary",
           "Exact comparisons: expires 3 vs 4, limit 1, qty 0, top limits.",
           ["ADD 1 a CAT 0 100 3",
            "ADD 2 b CAT 1 100 4",
            "ADD 3 c CAT 2 100 0",
            "TICK 1",
            "TICK 3",
            "LIST ALL expires 1 -",
            "LIST ALL value 2 -",
            "LIST ALL value 999 -",
            "STATS"])
    record("13_edge_zero_neg_extremes", "boundary",
           "Zero totals, negative literals, oversized literals and recovery.",
           ["ADD 1 zero CAT 0 0 0",
            "STATS",
            "ADD -2 neg CAT 1 1 1",
            "ADD 2 two CAT 1 -5 1",
            "ADD 3 three CAT 1 1 -1",
            "ADD 4 big CAT 9999 999999 99999",
            "ADD 1234567890123 huge CAT 1 1 1",
            "LIST ALL value 10 -",
            "STATS"])
    record("14_edge_single_and_ties", "boundary",
           "Single stack listing plus equal totals resolved by ascending id.",
           ["ADD 42 solo MISC 1 777 1",
            "LIST ALL id 1 -",
            "STATS",
            "ADD 7 t1 TIE 1 500 5",
            "ADD 3 t2 TIE 1 500 5",
            "ADD 5 t3 TIE 2 250 5",
            "LIST ALL value 3 -",
            "STATS"])


def control_cases():
    record("15_cf_early_exits", "control_flow",
           "QUIT stops the stream early; invalid guards fall through to valid work.",
           ["ADD 1 a CAT 1 10 3",
            "LIST ALL id 10 -",
            "LIST ALL bad 10 -",
            "ADD 2 b CAT 2 20 3",
            "QUIT",
            "ADD 3 c CAT 3 30 3",
            "STATS"])
    record("16_cf_loop_continue_break", "control_flow",
           "Tick loop skips already expired stacks and limit truncates early.",
           ["ADD 1 a MISC 1 10 0",
            "ADD 2 b MISC 1 20 1",
            "ADD 3 c MISC 1 30 6",
            "TICK 1",
            "TICK 100",
            "LIST ALL expires 1 -",
            "LIST ALL expires 2 -",
            "LIST ALL expires 100 -",
            "STATS"])


def error_cases():
    record("17_err_syntax_args", "error_handling",
           "Arity, type and unknown-command faults never abort the engine.",
           ["ADD",
            "ADD 1 onlyname",
            "ADD x y CAT 1 1 1",
            "UPDATE 1",
            "UPDATE 77 1 1 1",
            "REMOVE",
            "TICK zero",
            "TICK 0",
            "LIST ALL value",
            "LIST ALL value 0 -",
            "LIST ALL bogus 1 -",
            "LIST ALL value 1 !bad",
            "STATS extra",
            "UNDO",
            "BOGUS 1 2",
            "STATS"])
    record("18_err_domain_recovery", "error_handling",
           "Domain violations followed by a valid recovery sequence.",
           ["ADD 1 a CAT 10000 10 5",
            "ADD 1 a CAT 1 1000000 5",
            "ADD 1 a CAT 1 10 100000",
            "ADD 1 a VERYLONGCATEGORYNAMEEXCEEDING24 1 10 5",
            "ADD 1 a CAT 1 10 5",
            "UPDATE 1 99999999 1 1",
            "TICK 10001",
            "REMOVE 99",
            "UNDO",
            "LIST ALL value 10 -",
            "STATS"])


def churn_lines(rng, count):
    lines = []
    live = 0
    for step in range(count):
        pick = rng.randrange(100)
        if pick < 46 or live < 4:
            item_id = rng.randrange(1, 40)
            name = "it" + str(item_id)
            cat = rng.choice(["WEAPON", "ARMOR", "MISC", "POTION"])
            qty = rng.randrange(0, 12)
            value = rng.randrange(0, 500)
            expires = rng.randrange(0, 9)
            lines.append("ADD %d %s %s %d %d %d" % (item_id, name, cat, qty, value, expires))
            live += 1
        elif pick < 66:
            item_id = rng.randrange(1, 40)
            lines.append("UPDATE %d %d %d %d" % (item_id, rng.randrange(0, 12),
                                                 rng.randrange(0, 500), rng.randrange(0, 9)))
        elif pick < 78:
            lines.append("REMOVE %d" % rng.randrange(1, 40))
        elif pick < 84:
            lines.append("UNDO")
        elif pick < 90:
            lines.append("TICK %d" % rng.randrange(1, 6))
        elif pick < 96:
            lines.append("LIST %s %s %d %s" % (rng.choice(["ALL", "WEAPON", "MISC"]),
                                               rng.choice(["id", "name", "value", "qty", "expires"]),
                                               rng.randrange(1, 8), "-"))
        else:
            lines.append("STATS")
    return lines


def stress_cases():
    rng = random.Random(2026)
    body = churn_lines(rng, 620)
    body.append("QUIT")
    record("19_stress_scale", "stress", "620 mixed commands over a churning inventory.", body)
    rng2 = random.Random(2026)
    churn = churn_lines(rng2, 320)
    extra = []
    for step in range(60):
        extra.append("LIST ALL value 5 -")
        extra.append("UNDO")
        extra.append("STATS")
        extra.append("TICK 2")
    record("20_stress_adversarial_churn", "stress",
           "Adversarial interleaving of churn, undo, statistics and expiry.",
           churn + extra + ["QUIT"])


def build():
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()


def write_all():
    build()
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        in_name = case["id"] + ".in"
        out_name = case["id"] + ".out"
        path = os.path.join(CASE_DIR, in_name)
        handle = open(path, "w", encoding="utf-8")
        handle.write(case["lines"])
        handle.close()
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000 if case["tag"] != "stress" else 4000,
            "description": case["description"],
        })
    target = os.path.join(HERE, "manifest.json")
    handle = open(target, "w", encoding="utf-8")
    handle.write(json.dumps(manifest, indent=2) + "\n")
    handle.close()
    return len(manifest["cases"])


if __name__ == "__main__":
    print("cases=%d" % write_all())
