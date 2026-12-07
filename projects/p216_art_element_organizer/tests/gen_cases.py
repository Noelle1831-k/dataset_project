"""Generate the deterministic semantic-preservation corpus for the organizer."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
TASK_ID = "p216_art_element_organizer"

CATEGORIES = ["icons", "photos", "textures", "vectors", "ui"]
TAGS = ["warm", "cool", "nature", "urban", "flat", "bold", "dark", "light"]


def compact(name, tag, description, lines):
    return {
        "id": name,
        "tag": tag,
        "lines": lines,
        "description": description,
    }


def build_cases():
    cases = []
    cases.append(compact(
        "01_smoke_basic", "smoke", "Core create, list, rank, stats, tag, remove, undo.",
        [
            "ADD leaf_svg icons 450 green,nature",
            "ADD hero_jpg photos 900 people,banner",
            "LIST",
            "RANK 2",
            "STATS",
            "TAG leaf_svg vector",
            "REMOVE hero_jpg",
            "UNDO",
            "QUIT",
        ],
    ))
    cases.append(compact(
        "02_smoke_workflow", "smoke", "Stateful workflow with update and rollback.",
        [
            "ADD a1 icons 100 flat",
            "ADD a2 textures 250 warm,flat",
            "TAG a1 warm",
            "UPDATE a2 400 textures warm,cool",
            "LIST * warm",
            "STATS textures",
            "UNDO",
            "LIST",
        ],
    ))
    cases.append(compact(
        "03_func_lifecycle", "functional", "Duplicate add, remove, restore, update lifecycle.",
        [
            "ADD logo ui 300 brand,flat",
            "ADD logo ui 300 brand,flat",
            "REMOVE logo",
            "LIST",
            "UNDO",
            "ADD logo ui 300 brand,flat",
            "UPDATE logo 650 ui brand,bold",
            "STATS ui",
            "REMOVE logo",
            "UNDO",
        ],
    ))
    cases.append(compact(
        "04_func_filter", "functional", "Category and tag intersection filters.",
        [
            "ADD i1 icons 120 warm",
            "ADD i2 icons 240 warm,flat",
            "ADD p1 photos 800 cool",
            "ADD t1 textures 360 warm,nature",
            "LIST icons",
            "LIST * warm",
            "LIST icons warm",
            "LIST ui warm",
            "LIST * missing",
        ],
    ))
    cases.append(compact(
        "05_func_rank_ties", "functional", "Weight descending and identifier tie-break.",
        [
            "ADD z9 icons 700 red",
            "ADD a2 icons 700 red",
            "ADD m4 photos 700 red",
            "ADD b1 textures 900 red",
            "RANK 10",
            "RANK 2 red",
            "RANK 3",
            "TAG z9 rare",
            "RANK 1 rare",
        ],
    ))
    cases.append(compact(
        "06_func_update_tag", "functional", "Tag duplication, capacity, and update clearing.",
        [
            "ADD panel ui 500 a,b,c",
            "TAG panel d",
            "TAG panel d",
            "TAG panel e",
            "TAG panel f",
            "TAG panel g",
            "TAG panel h",
            "TAG panel i",
            "UPDATE panel 750 ui clean",
            "LIST * clean",
        ],
    ))
    cases.append(compact(
        "07_func_undo_chain", "functional", "Stack rollback across several successful edits.",
        [
            "ADD base icons 10 alpha",
            "UPDATE base 20 icons beta",
            "TAG base gamma",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "LIST",
            "ADD after icons 30 delta",
            "UNDO",
        ],
    ))
    cases.append(compact(
        "08_func_stats", "functional", "Floor mean, extremes, and empty category report.",
        [
            "ADD s1 icons 1 a",
            "ADD s2 icons 2 b",
            "ADD s3 icons 4 c",
            "STATS icons",
            "STATS photos",
            "REMOVE s3",
            "STATS icons",
            "UPDATE s2 100 b",
            "STATS *",
        ],
    ))
    cases.append(compact(
        "09_func_tag_histogram", "functional", "Histogram ordering by count then tag.",
        [
            "ADD x1 icons 10 red,blue",
            "ADD x2 icons 20 red,green",
            "ADD x3 photos 30 red",
            "ADD x4 photos 40 green",
            "STATS",
            "STATS icons",
        ],
    ))
    cases.append(compact(
        "10_func_cross_state", "functional", "Queries after deletion and restoration.",
        [
            "ADD c1 icons 25 one",
            "ADD c2 icons 50 two",
            "ADD c3 photos 75 three",
            "REMOVE c2",
            "LIST",
            "RANK 5",
            "STATS *",
            "UNDO",
            "STATS icons",
        ],
    ))
    cases.append(compact(
        "11_func_bulk_ops", "functional", "Repeated insertions and filtered reports.",
        [
            "ADD bulk01 icons 11 a",
            "ADD bulk02 icons 22 b",
            "ADD bulk03 icons 33 a,b",
            "ADD bulk04 photos 44 c",
            "ADD bulk05 photos 55 a,c",
            "TAG bulk01 z",
            "UPDATE bulk04 99 c,d",
            "LIST * a",
            "RANK 3 a",
            "STATS photos",
        ],
    ))
    cases.append(compact(
        "12_edge_empty", "boundary", "Whitespace-only input produces no output.",
        ["", "   ", "\t", "  \t  "],
    ))
    cases.append(compact(
        "13_edge_thresholds", "boundary", "Weight and limit comparisons at exact bounds.",
        [
            "ADD lo icons -1 bad",
            "ADD zero icons 0 zero",
            "ADD hi icons 10000 max",
            "ADD over icons 10001 max",
            "RANK 0",
            "RANK 10001",
            "LIST",
            "STATS",
        ],
    ))
    cases.append(compact(
        "14_edge_zero_neg_extremes", "boundary", "Signed zeros, negatives, and malformed numbers.",
        [
            "ADD neg icons -50 x",
            "ADD plus icons +0 p",
            "ADD minus icons -0 m",
            "ADD big textures 999999999 x",
            "ADD word textures ten x",
            "UPDATE zero 10000 icons x",
            "STATS",
        ],
    ))
    cases.append(compact(
        "15_edge_single_and_ties", "boundary", "One record with all query shapes.",
        [
            "ADD solo icons 0 -",
            "RANK 1",
            "RANK 0",
            "LIST *",
            "LIST icons *",
            "STATS",
            "TAG solo only",
            "RANK 1 only",
            "STATS icons",
        ],
    ))
    cases.append(compact(
        "16_edge_filter_star", "boundary", "Wildcard and empty-argument distinctions.",
        [
            "ADD f1 icons 10 alpha",
            "ADD f2 photos 20 beta",
            "LIST",
            "LIST *",
            "LIST * *",
            "LIST icons",
            "LIST unknown *",
            "LIST * alpha",
            "LIST * unknown",
        ],
    ))
    cases.append(compact(
        "17_cf_early_exits", "control_flow", "Guard clauses and QUIT short-circuit.",
        [
            "BOGUS",
            "ADD",
            "ADD good icons 5 guard",
            "LIST * guard",
            "QUIT",
            "ADD ignored icons 1 later",
            "LIST",
        ],
    ))
    cases.append(compact(
        "18_cf_loop_continue_break", "control_flow", "Repeated duplicate checks and filtered scans.",
        [
            "ADD r1 icons 10 a",
            "TAG r1 a",
            "TAG r1 b",
            "TAG r1 b",
            "ADD r2 icons 20 b",
            "ADD r3 photos 30 a,b",
            "ADD r4 photos 40 c",
            "LIST * a",
            "RANK 2 b",
            "STATS icons",
            "REMOVE r2",
            "UNDO",
        ],
    ))
    cases.append(compact(
        "19_err_syntax_args", "error_handling", "Unknown commands, arity, and type errors.",
        [
            "NOPE",
            "ADD only",
            "ADD a1",
            "ADD a1 icons xx tag",
            "ADD a1 icons 10 a,b,c,d,e,f,g,h,i",
            "ADD a1 icons 10 a,a",
            "UPDATE ghost 10 x",
            "TAG a1",
            "REMOVE",
            "LIST a b c",
            "RANK -1",
            "RANK nope",
            "STATS a b",
            "UNDO now",
        ],
    ))
    cases.append(compact(
        "20_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery.",
        [
            "ADD ok icons 10 good",
            "ADD ok icons 20 duplicate",
            "TAG ok good",
            "TAG missing x",
            "REMOVE absent",
            "UPDATE ok 20000 icons high",
            "UPDATE ok -1 icons low",
            "LIST ok",
            "UPDATE ok 500 icons fixed",
            "TAG ok extra",
            "STATS icons",
            "UNDO",
            "STATS icons",
        ],
    ))

    rng = random.Random(2026)
    scale = []
    for index in range(300):
        asset_id = "e%03d" % index
        category = CATEGORIES[index % len(CATEGORIES)]
        weight = (index * 37 + 11) % 10001
        first = TAGS[(index * 3) % len(TAGS)]
        second = TAGS[(index * 5 + 2) % len(TAGS)]
        scale.append("ADD %s %s %d %s,%s" % (asset_id, category, weight, first, second))
    for index in range(100):
        asset_id = "e%03d" % (index * 3)
        weight = (index * 101 + 7) % 10001
        category = CATEGORIES[(index + 2) % len(CATEGORIES)]
        scale.append("UPDATE %s %d %s %s" % (asset_id, weight, category, TAGS[index % len(TAGS)]))
    for index in range(60):
        asset_id = "e%03d" % (index * 5)
        scale.append("TAG %s %s" % (asset_id, TAGS[(index + 3) % len(TAGS)]))
    for index in range(20):
        scale.append("LIST %s" % CATEGORIES[index % len(CATEGORIES)])
    for index in range(10):
        scale.append("RANK %d" % (index + 1))
    for index in range(10):
        scale.append("STATS %s" % CATEGORIES[index % len(CATEGORIES)])
    for index in range(20):
        scale.append("REMOVE e%03d" % (index * 2 + 1))
    for index in range(10):
        scale.append("UNDO")
    scale.append("QUIT")
    cases.append(compact(
        "21_stress_scale", "stress", "Five hundred plus mixed operations at scale.", scale,
    ))

    churn = []
    for index in range(60):
        asset_id = "c%02d" % index
        category = CATEGORIES[(index + rng.randrange(5)) % len(CATEGORIES)]
        weight = rng.randrange(0, 10001)
        tag = TAGS[(index + 1) % len(TAGS)]
        churn.append("ADD %s %s %d %s" % (asset_id, category, weight, tag))
        churn.append("UPDATE %s %d %s %s" % (asset_id, rng.randrange(0, 10001), category, TAGS[index % len(TAGS)]))
        if index % 4 == 0:
            churn.append("REMOVE %s" % asset_id)
        if index % 3 == 0:
            churn.append("UNDO")
        if index % 7 == 0:
            churn.append("LIST * %s" % tag)
        if index % 11 == 0:
            churn.append("RANK 3 %s" % tag)
    churn.append("STATS")
    churn.append("RANK 12")
    churn.append("QUIT")
    cases.append(compact(
        "22_stress_adversarial_churn", "stress", "Interleaved add, update, remove, undo, and queries.", churn,
    ))
    return cases


def write_corpus():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = build_cases()
    manifest_cases = []
    for case in cases:
        input_name = case["id"] + ".in"
        input_path = os.path.join(CASES_DIR, input_name)
        text = "\n".join(case["lines"])
        if text:
            text += "\n"
        with open(input_path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + input_name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(manifest_cases)


if __name__ == "__main__":
    print("generated %d cases" % write_corpus())
