"""Deterministic generator for the character builder semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RACES = ["human", "elf", "dwarf", "orc"]
CLASSES = ["warrior", "mage", "rogue", "cleric"]
ATTRS = ["str", "dex", "int", "vit"]
ITEMS = ["sword", "shield", "bow", "staff", "mail", "ring", "cloak", "orb"]


def build_stress_scale(rng):
    """Large but valid workload exercising every command repeatedly."""
    lines = ["INIT 100000"]
    ids = []
    for i in range(60):
        cid = "u" + str(i)
        ids.append(cid)
        lines.append("CREATE " + cid + " N" + str(i) + " "
                     + RACES[i % 4] + " " + CLASSES[i % 4])
    for i in range(60):
        cid = ids[i]
        for j in range(4):
            lines.append("SET " + cid + " " + ATTRS[(i + j) % 4] + " "
                         + str(8 + (i * 3 + j * 7) % 40))
        for j in range(4):
            lines.append("EQUIP " + cid + " " + ITEMS[(i + j) % 8])
        for j in range(3):
            lines.append("LEVELUP " + cid + " " + str(1 + (i + j) % 5))
        if i % 7 == 0:
            lines.append("GET " + cid)
        if i % 11 == 0:
            lines.append("LIST " + RACES[i % 4])
    lines.append("LIST")
    lines.append("LIST elf mage")
    lines.append("TOP 40")
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def build_stress_churn(rng):
    """Interleaved create/update/delete/undo traffic with recovery queries."""
    lines = ["INIT 50000"]
    ids = []
    for i in range(30):
        cid = "k" + str(i)
        ids.append(cid)
        lines.append("CREATE " + cid + " M" + str(i) + " "
                     + RACES[i % 4] + " " + CLASSES[(i + 2) % 4])
    undo_depth = 0
    for step in range(600):
        pick = rng.randrange(10)
        cid = ids[rng.randrange(len(ids))]
        if pick < 3:
            lines.append("SET " + cid + " " + ATTRS[pick] + " "
                         + str(1 + rng.randrange(999)))
            undo_depth += 1
        elif pick < 5:
            lines.append("EQUIP " + cid + " " + ITEMS[rng.randrange(8)])
            undo_depth += 1
        elif pick < 6:
            lines.append("LEVELUP " + cid + " " + str(1 + rng.randrange(4)))
            undo_depth += 1
        elif pick < 7:
            lines.append("DEL " + cid)
            undo_depth += 1
        elif pick < 9 and undo_depth > 0:
            lines.append("UNDO")
            undo_depth -= 1
        elif pick < 9:
            lines.append("TOP " + str(1 + rng.randrange(20)))
        else:
            lines.append("GET " + cid)
        if step % 37 == 0:
            lines.append("LIST")
        if step % 53 == 0:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("TOP 10")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def static_cases():
    """Return the fixed hand-authored case bodies with ids, tags, notes."""
    cases = []
    cases.append(("01_smoke_basic", "smoke", "Single creation, GET and STATS.",
                  "INIT 50\nCREATE c1 Ann human warrior\nGET c1\nSTATS\nQUIT\n"))
    cases.append(("02_smoke_workflow", "smoke", "Two characters, ranking and one undo.",
                  "INIT 40\nCREATE c1 Ann human warrior\nCREATE c2 Bo elf mage\n"
                  "SET c1 str 16\nEQUIP c1 axe\nLEVELUP c2 3\nLIST\nTOP 5\n"
                  "STATS\nUNDO\nLIST\nQUIT\n"))
    cases.append(("03_func_create_validation", "functional", "Races, classes and duplicate ids.",
                  "INIT 20\nCREATE a human warrior\nCREATE a Ann human warrior\n"
                  "CREATE b Bob HUMAN warrior\nCREATE c Cy human wizard\n"
                  "CREATE d Dee elf rogue\nCREATE e Eve orc cleric\n"
                  "CREATE f Fay dwarf mage\nCREATE bad! X human warrior\n"
                  "CREATE g G_dwarf dwarf warrior\nCREATE h H__9 elf mage\n"
                  "LIST\nQUIT\n"))
    cases.append(("04_func_set_attrs", "functional", "Every allocatable attribute plus level.",
                  "CREATE c1 Ann human warrior\nSET c1 str 18\nSET c1 dex 7\n"
                  "SET c1 int 12\nSET c1 vit 20\nSET c1 level 9\nGET c1\n"
                  "SET c1 str 18\nSTATS\nQUIT\n"))
    cases.append(("05_func_equip_capacity", "functional", "Capacity limit and duplicate items.",
                  "CREATE c1 Ann human warrior\nEQUIP c1 sword\nEQUIP c1 shield\n"
                  "EQUIP c1 bow\nEQUIP c1 staff\nEQUIP c1 orb\nEQUIP c1 sword\n"
                  "GET c1\nCREATE c2 Bo elf mage\nEQUIP c2 orb\nEQUIP c2 orb\n"
                  "GET c2\nLIST\nQUIT\n"))
    cases.append(("06_func_levelup_points", "functional", "Point budget depletion boundary.",
                  "INIT 9\nCREATE c1 Ann human warrior\nLEVELUP c1 3\n"
                  "LEVELUP c1 1\nLEVELUP c1 1\nLEVELUP c1 2\nGET c1\n"
                  "STATS\nQUIT\n"))
    cases.append(("07_func_del_lookup", "functional", "Deletion, missing lookup and re-creation.",
                  "CREATE c1 Ann human warrior\nCREATE c2 Bo elf mage\nDEL c1\n"
                  "GET c1\nLIST\nCREATE c1 Ann2 dwarf rogue\nLIST\n"
                  "SET c1 str 15\nTOP 3\nSTATS\nQUIT\n"))
    cases.append(("08_func_undo_chain", "functional", "Five distinct mutations rolled back in order.",
                  "INIT 20\nCREATE c1 Ann human warrior\nSET c1 str 17\n"
                  "EQUIP c1 sword\nLEVELUP c1 2\nDEL c1\nUNDO\nGET c1\n"
                  "UNDO\nGET c1\nUNDO\nGET c1\nUNDO\nGET c1\nUNDO\nGET c1\n"
                  "UNDO\nQUIT\n"))
    cases.append(("09_func_list_filters", "functional", "Race-only, class-only and combined filters.",
                  "CREATE a1 A human warrior\nCREATE a2 B elf mage\n"
                  "CREATE a3 C human mage\nCREATE a4 D orc rogue\n"
                  "CREATE a5 E elf warrior\nLIST human\nLIST mage\n"
                  "LIST human mage\nLIST dwarf\nLIST dwarf cleric\n"
                  "LIST human warrior\nQUIT\n"))
    cases.append(("10_func_top_ties", "functional", "Tie-break by level then ascending id.",
                  "INIT 60\nCREATE t3 Same human warrior\nCREATE t1 Same human warrior\n"
                  "CREATE t2 Same human warrior\nLEVELUP t2 2\nLEVELUP t3 2\n"
                  "SET t1 str 12\nTOP 4\nTOP 2\nTOP 10\nSTATS\nQUIT\n"))
    cases.append(("11_edge_empty", "boundary", "Blank and whitespace lines around empty-state queries.",
                  "\n   \n\t\n\nINIT 15\n\n   \nLIST\nTOP 3\nSTATS\nGET ghost\n"
                  "\n\nQUIT\n"))
    cases.append(("12_edge_thresholds", "boundary", "Exact inclusive bounds on every range check.",
                  "INIT 1\nCREATE c1 Ann human warrior\nSET c1 str 1\nSET c1 dex 999\n"
                  "SET c1 int 0\nSET c1 vit 1000\nSET c1 level 999\nSET c1 level 1000\n"
                  "LEVELUP c1 1\nLEVELUP c1 20\nLEVELUP c1 0\nLEVELUP c1 21\n"
                  "TOP 1\nTOP 100\nTOP 0\nTOP 101\nSTATS\nINIT 100000\nINIT 0\n"
                  "INIT 100001\nSTATS\nQUIT\n"))
    cases.append(("13_edge_zero_neg_extremes", "boundary", "Signed tokens, zeros and huge magnitudes.",
                  "INIT 10\nCREATE c1 Ann human warrior\nSET c1 str -5\nSET c1 dex +7\n"
                  "SET c1 int -0\nSET c1 vit 999999999\nSET c1 level -3\n"
                  "LEVELUP c1 +2\nLEVELUP c1 -2\nCREATE c2 Bo elf mage\n"
                  "SET c2 str 1\nSET c2 dex 1\nSET c2 int 1\nSET c2 vit 1\n"
                  "GET c2\nSTATS\nQUIT\n"))
    cases.append(("14_edge_single_and_ties", "boundary", "One character, oversized k and empty top.",
                  "CREATE only Solo elf cleric\nTOP 1\nTOP 99\nGET only\n"
                  "DEL only\nTOP 1\nTOP 5\nLIST\nSTATS\nUNDO\nTOP 2\nSTATS\nQUIT\n"))
    cases.append(("15_cf_early_exits", "control_flow", "QUIT terminates before trailing junk.",
                  "INIT 12\nCREATE c1 Ann human warrior\nQUIT\nCREATE c2 Bo elf mage\n"
                  "BOGUS\nTOP 5\nSTATS\n"))
    cases.append(("16_cf_loop_continue_break", "control_flow", "Filtered scans skipping many rows.",
                  "CREATE a1 A human warrior\nCREATE a2 B elf mage\n"
                  "CREATE a3 C human mage\nCREATE a4 D orc rogue\n"
                  "CREATE a5 E elf warrior\nCREATE a6 F dwarf cleric\n"
                  "LIST orc\nLIST cleric\nLIST elf warrior\nLIST dwarf mage\n"
                  "TOP 3\nDEL a2\nLIST\nTOP 4\nQUIT\n"))
    cases.append(("21_cf_undo_drain", "control_flow", "Undo drained until the stack reports empty.",
                  "INIT 30\nCREATE c1 Ann human warrior\nSET c1 str 14\n"
                  "EQUIP c1 sword\nEQUIP c1 shield\nLEVELUP c1 2\n"
                  "UNDO\nUNDO\nUNDO\nUNDO\nUNDO\nUNDO\nGET c1\nSTATS\nQUIT\n"))
    cases.append(("17_err_syntax_args", "error_handling", "Missing, extra and unknown arguments.",
                  "CREATE\nCREATE a\nCREATE a Ann human\nCREATE a Ann human warrior extra\n"
                  "SET\nSET a str\nSET a str 10 extra\nEQUIP a\nEQUIP a sword extra\n"
                  "LEVELUP\nLEVELUP a\nLEVELUP a 2 extra\nDEL\nDEL a b\nGET\n"
                  "GET a b\nLIST human mage orc\nTOP\nTOP 2 3\nSTATS extra\n"
                  "UNDO extra\nINIT\nINIT 5 extra\nNOPE\nnope 1 2\nQUIT\n"))
    cases.append(("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery.",
                  "INIT 0\nINIT 8\nCREATE c1 Ann dragon warrior\nCREATE c1 Ann human paladin\n"
                  "CREATE c1 Ann human warrior\nSET c1 str 0\nSET c1 mana 5\nSET c1 str 11\n"
                  "EQUIP c1 bad!item\nEQUIP c1 sword\nLEVELUP c1 9\nLEVELUP c1 2\n"
                  "GET c1\nDEL c9\nSTATS\nQUIT\n"))
    cases.append(("22_err_interleaved", "error_handling", "Failures do not corrupt later state.",
                  "INIT 25\nCREATE c1 Ann human warrior\nBOGUS\nGET c1\nSET c1 str 0\n"
                  "GET c1\nCREATE c1 Ann2 elf mage\nCREATE c2 Bo elf mage\n"
                  "EQUIP c2 sword\nEQUIP c2 sword\nGET c2\nTOP 0\nTOP 2\n"
                  "STATS\nUNDO\nUNDO\nSTATS\nQUIT\n"))
    return cases


def main():
    """Write all .in files plus the manifest consumed by the smoke runner."""
    rng = random.Random(2026)
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for cid, tag, desc, body in static_cases():
        entries.append((cid, tag, desc, body))
    entries.append(("19_stress_scale", "stress",
                    "Sixty characters with full attribute, equipment and level churn.",
                    build_stress_scale(rng)))
    entries.append(("20_stress_adversarial_churn", "stress",
                    "Seeded interleaving of create, update, delete and undo operations.",
                    build_stress_churn(rng)))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p369_character_builder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, body in entries:
        in_name = cid + ".in"
        out_name = cid + ".out"
        path = os.path.join(CASES, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(body)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    mpath = os.path.join(BASE, "manifest.json")
    with open(mpath, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=" + str(len(entries)))


if __name__ == "__main__":
    main()
