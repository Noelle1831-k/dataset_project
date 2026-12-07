#!/usr/bin/env python3
"""Generate the deterministic semantic-preservation case corpus."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
CASE_ROWS = []
CONDS = ["POOR", "PLAYED", "GOOD", "EXCELLENT", "NEAR_MINT", "MINT"]


def add_case(case_id, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = os.path.join(CASES_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASE_ROWS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def functional_cases():
    add_case("01_smoke_basic", "smoke", "Basic add, search, and stats.", [
        "ADD 1 Black_Lotus 2 MINT Shelf_A rare",
        "SEARCH * * * 1",
        "STATS",
        "QUIT",
    ])
    add_case("02_smoke_workflow", "smoke", "Update, availability search, rank, undo.", [
        "ADD 7 Ember_Knight 1 EXCELLENT Deck_A fire",
        "UPDATE 7 QTY 3",
        "SEARCH * fire * 2",
        "RANK 2 VALUE",
        "UNDO",
        "STATS",
        "QUIT",
    ])
    add_case("03_func_crud_undo", "functional", "CRUD transitions and rollback.", [
        "ADD 2 Frost_Spirit 4 NEAR_MINT Box_B ice,rare",
        "ADD 5 Iron_Golem 1 GOOD Box_C heavy",
        "UPDATE 2 COND MINT",
        "UPDATE 5 FOLDER Box_A",
        "REMOVE 2",
        "SEARCH * * * 0",
        "UNDO",
        "UNDO",
        "SEARCH * * MINT 0",
        "STATS",
    ])
    add_case("04_func_search_filters", "functional", "All search predicates and wildcards.", [
        "ADD 3 Sun_Sigil 5 EXCELLENT Tray_A light,rare",
        "ADD 8 Moon_Sigil 1 GOOD Tray_B light",
        "UPDATE 8 QTY 0",
        "ADD 9 Void_Walker 2 POOR Tray_A dark,rare",
        "ADD 12 Star_Map 1 MINT Tray_C map",
        "SEARCH Tray_A * * 0",
        "SEARCH * light * 1",
        "SEARCH * rare GOOD 0",
        "SEARCH * * EXCELLENT 2",
        "SEARCH Tray_B * * 0",
        "SEARCH * * * 5",
    ])
    add_case("05_func_rank_value", "functional", "Value ranking and descending tie-breaks.", [
        "ADD 4 Ruby_Drake 2 GOOD Nest_A fire",
        "ADD 6 Sapphire_Drake 3 POOR Nest_B ice",
        "ADD 10 Topaz_Drake 1 MINT Nest_A earth",
        "ADD 15 Amber_Drake 2 EXCELLENT Nest_C fire",
        "RANK 4 VALUE",
        "RANK 2 VALUE",
        "SEARCH * * * 0",
    ])
    add_case("06_func_rank_keys", "functional", "QTY, condition, and name ranking keys.", [
        "ADD 11 Alpha 4 PLAYED Case_A one",
        "ADD 13 Beta 4 MINT Case_B two",
        "ADD 14 Gamma 2 MINT Case_B three",
        "ADD 16 Alpha 1 GOOD Case_C four",
        "RANK 3 QTY",
        "RANK 4 COND",
        "RANK 3 NAME",
        "RANK 10 QTY",
    ])
    add_case("07_func_tags_folders", "functional", "Tag add/remove and folder moves.", [
        "ADD 20 Copper_Coin 3 GOOD Pouch coins,metal",
        "UPDATE 20 TAG +trade",
        "UPDATE 20 TAG -coins",
        "UPDATE 20 FOLDER Vault",
        "UPDATE 20 TAG +shiny",
        "UPDATE 20 TAG +trade",
        "SEARCH Vault shiny * 0",
        "SEARCH * trade * 0",
        "UNDO",
        "STATS",
    ])
    add_case("08_func_undo_chain", "functional", "Long inverse replay across kinds.", [
        "ADD 21 A_Card 2 GOOD F1 x",
        "ADD 22 B_Card 1 POOR F2 y",
        "UPDATE 21 QTY 7",
        "UPDATE 22 COND MINT",
        "REMOVE 21",
        "ADD 23 C_Card 3 EXCELLENT F2 x,z",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "SEARCH * * * 0",
        "STATS",
    ])
    add_case("09_func_stats_aggregation", "functional", "Integer average, median, folders.", [
        "ADD 30 Quartz 4 GOOD Alpha t1,t2",
        "ADD 31 Basalt 1 POOR Beta t2",
        "ADD 32 Granite 6 EXCELLENT Alpha t3",
        "ADD 33 Slate 0 MINT Gamma t1",
        "STATS",
        "UPDATE 33 QTY 9",
        "STATS",
        "RANK 3 VALUE",
        "SEARCH Alpha * * 0",
    ])
    add_case("10_func_cross_state", "functional", "Cross-command state interactions.", [
        "ADD 40 Oak_Shield 2 GOOD Armory wood,rare",
        "ADD 41 Ash_Bow 1 EXCELLENT Armory wood",
        "ADD 42 Pine_Staff 3 MINT Armory wood,rare",
        "UPDATE 40 TAG +quest",
        "UPDATE 41 QTY 4",
        "UPDATE 42 FOLDER Vault",
        "SEARCH * rare * 0",
        "RANK 3 VALUE",
        "STATS",
        "UNDO",
        "SEARCH Vault * * 0",
    ])
    add_case("11_func_remove_restore", "functional", "Remove then restore via nested undo.", [
        "ADD 50 Solo 5 MINT Only one",
        "REMOVE 50",
        "SEARCH * * * 0",
        "UNDO",
        "UPDATE 50 TAG +copy2",
        "REMOVE 50",
        "UNDO",
        "REMOVE 50",
        "UNDO",
        "STATS",
    ])


def boundary_cases():
    add_case("12_edge_empty", "boundary", "Empty and whitespace-only input.", [
        "",
        "   ",
        "\t",
    ])
    add_case("13_edge_thresholds", "boundary", "Inclusive floors and exact thresholds.", [
        "ADD 1 Poor_One 2 POOR Box_A tag",
        "ADD 2 Good_One 1 GOOD Box_A tag",
        "ADD 3 Good_Two 2 GOOD Box_B tag",
        "ADD 4 Excellent_One 1 EXCELLENT Box_B tag",
        "ADD 5 Mint_One 1 MINT Box_C tag",
        "UPDATE 5 QTY 0",
        "SEARCH * * POOR 0",
        "SEARCH * * GOOD 1",
        "SEARCH * * EXCELLENT 1",
        "SEARCH * * MINT 2",
        "RANK 2 QTY",
        "RANK 9 QTY",
    ])
    add_case("14_edge_zero_neg_extremes", "boundary", "Zero quantities and invalid negatives.", [
        "ADD 6 Zero_Card 1 GOOD Box_A t",
        "UPDATE 6 QTY 0",
        "SEARCH * * * 0",
        "SEARCH * * * 1",
        "ADD 0 Bad_Id 1 GOOD Box_A t",
        "ADD 7 Bad_Qty 0 GOOD Box_A t",
        "UPDATE 6 QTY -1",
        "ADD 9999 Edge 99 MINT Box_Z t",
        "RANK 1 QTY",
        "STATS",
    ])
    add_case("15_edge_single_and_ties", "boundary", "Single-card and lexical tie behavior.", [
        "ADD 60 Duplicate 2 EXCELLENT A t",
        "ADD 61 Duplicate 2 EXCELLENT B t",
        "ADD 62 Duplicate 1 EXCELLENT A t",
        "RANK 3 NAME",
        "RANK 3 VALUE",
        "STATS",
        "SEARCH * * * 0",
        "SEARCH * * * 99",
    ])
    cap_lines = []
    for cid in range(1, 65):
        cap_lines.append("ADD {} Card_{} 1 GOOD Cap t".format(cid, cid))
    cap_lines.extend([
        "ADD 65 Overflow 1 MINT Cap t",
        "STATS",
        "REMOVE 1",
        "ADD 65 Overflow 1 MINT Cap t",
        "SEARCH * * * 1",
    ])
    add_case("16_edge_capacity_limit", "boundary", "64-card capacity, rejection, recovery.", cap_lines)


def control_cases():
    add_case("17_cf_early_exits", "control_flow", "QUIT and EOF cut off later commands.", [
        "ADD 70 First 2 GOOD Flow t",
        "BOGUS command",
        "STATS",
        "QUIT",
        "ADD 71 After_Quit 1 MINT Flow t",
        "STATS",
    ])
    add_case("18_cf_loop_filters", "control_flow", "Interleaved filters, tags, and guarded updates.", [
        "ADD 80 A 3 MINT F1 red,blue",
        "ADD 81 B 2 GOOD F1 red",
        "ADD 82 C 1 POOR F2 blue",
        "ADD 83 D 4 EXCELLENT F2 red,blue",
        "SEARCH F1 red GOOD 1",
        "SEARCH * blue * 2",
        "UPDATE 81 TAG +red",
        "UPDATE 82 FOLDER F1",
        "SEARCH F1 * * 1",
        "RANK 2 NAME",
        "SEARCH * * * 9",
        "STATS",
    ])


def error_cases():
    add_case("19_err_syntax_args", "error_handling", "Malformed arity/types followed by recovery.", [
        "WIBBLE",
        "ADD",
        "ADD 1 Only_Name",
        "ADD x Bad 1 GOOD F t",
        "ADD 1 Bad 1 GOOD F a,b,c,d",
        "UPDATE 1 QTY",
        "REMOVE",
        "SEARCH * * *",
        "RANK 1",
        "STATS extra",
        "ADD 1 Good_Card 2 GOOD F t",
        "STATS",
    ])
    add_case("20_err_domain_recovery", "error_handling", "Unknown domains then valid retries.", [
        "ADD 2 Domain 1 MINTY F t",
        "ADD 2 Domain 1 MINT F t",
        "UPDATE 2 COND SHINY",
        "UPDATE 2 FIELD nope",
        "UPDATE 2 TAG red",
        "UPDATE 2 TAG +red",
        "UPDATE 2 TAG ++red",
        "RANK 1 SPEED",
        "RANK 1 VALUE",
        "STATS",
    ])
    add_case("21_err_notfound_recovery", "error_handling", "Missing ids/tags and recovery.", [
        "UPDATE 99 QTY 2",
        "REMOVE 99",
        "UNDO",
        "ADD 3 Missing 1 GOOD F t",
        "UPDATE 3 TAG -absent",
        "UPDATE 3 TAG +present",
        "UPDATE 3 TAG -present",
        "UNDO",
        "SEARCH * present * 0",
        "UNDO",
        "STATS",
    ])


def stress_scale():
    rng = random.Random(2026)
    conds = CONDS
    folders = ["F0", "F1", "F2", "F3", "F4"]
    tags = ["alpha", "beta", "gamma", "delta", "edge"]
    lines = []
    for cid in range(1, 41):
        cond = conds[cid % len(conds)]
        folder = folders[cid % len(folders)]
        tag1 = tags[cid % len(tags)]
        tag2 = tags[(cid + 2) % len(tags)]
        lines.append("ADD {} Card_{} {} {} {} {},{}".format(
            cid, cid, 1 + cid % 6, cond, folder, tag1, tag2
        ))
    while len(lines) < 600:
        choice = rng.randrange(100)
        cid = rng.randint(1, 44)
        if choice < 8:
            new_id = rng.randint(41, 64)
            lines.append("ADD {} New_{} {} {} {} tag{}".format(
                new_id, new_id, rng.randint(1, 5),
                rng.choice(conds), rng.choice(folders), rng.randint(0, 4)
            ))
        elif choice < 30:
            field = rng.choice(["QTY", "COND", "FOLDER", "NAME", "TAG"])
            if field == "QTY":
                value = str(rng.randint(0, 9))
            elif field == "COND":
                value = rng.choice(conds)
            elif field == "FOLDER":
                value = rng.choice(folders)
            elif field == "NAME":
                value = "Ren_{}".format(rng.randint(0, 9))
            else:
                value = rng.choice(["+", "-"]) + rng.choice(tags)
            lines.append("UPDATE {} {} {}".format(cid, field, value))
        elif choice < 41:
            lines.append("REMOVE {}".format(cid))
        elif choice < 55:
            lines.append("UNDO")
        elif choice < 77:
            folder = rng.choice(folders + ["*"])
            tag = rng.choice(tags + ["*"])
            cond = rng.choice(conds + ["*"])
            lines.append("SEARCH {} {} {} {}".format(
                folder, tag, cond, rng.randint(0, 4)
            ))
        elif choice < 91:
            lines.append("RANK {} {}".format(
                rng.randint(1, 8), rng.choice(["VALUE", "QTY", "COND", "NAME"])
            ))
        else:
            lines.append("STATS")
    lines.append("QUIT")
    add_case("22_stress_scale", "stress", "600-command deterministic scale workload.", lines)


def stress_churn():
    rng = random.Random(777)
    conds = CONDS
    folders = ["Shelf", "Vault", "Tray"]
    tags = ["fire", "ice", "rare", "trade"]
    lines = []
    for cid in range(1, 13):
        lines.append("ADD {} Churn_{} {} {} {} {},{}".format(
            cid, cid, 1 + cid % 5, conds[(cid * 2) % 6], folders[cid % 3],
            tags[cid % 4], tags[(cid + 1) % 4]
        ))
    while len(lines) < 300:
        choice = rng.randrange(100)
        cid = rng.randint(1, 28)
        if choice < 18:
            lines.append("ADD {} Churn_{} {} {} {} {}".format(
                cid, cid, rng.randint(1, 6), rng.choice(conds),
                rng.choice(folders), rng.choice(tags)
            ))
        elif choice < 45:
            lines.append("UPDATE {} {} {}".format(
                cid, rng.choice(["QTY", "COND", "FOLDER", "TAG"]),
                rng.choice(["0", "1", "2", "5", "MINT", "POOR", "Shelf", "Vault",
                            "+rare", "-fire"])
            ))
        elif choice < 62:
            lines.append("REMOVE {}".format(cid))
        elif choice < 75:
            lines.append("UNDO")
        elif choice < 88:
            lines.append("SEARCH {} {} * {}".format(
                rng.choice(folders + ["*"]), rng.choice(tags + ["*"]),
                rng.randint(0, 3)
            ))
        elif choice < 96:
            lines.append("RANK {} {}".format(
                rng.randint(1, 6), rng.choice(["VALUE", "COND", "QTY"])
            ))
        else:
            lines.append("STATS")
    lines.append("STATS")
    add_case("23_stress_adversarial_churn", "stress",
             "Interleaved add/update/remove/undo/query churn.", lines)


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_scale()
    stress_churn()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p373_board_game_card_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASE_ROWS,
    }
    path = os.path.join(ROOT, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated {} cases".format(len(CASE_ROWS)))


if __name__ == "__main__":
    main()
