"""Deterministic generator for the semantic-preservation case suite (23 cases)."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
SEED = 2026
CASES = []


def add(case_id, tag, description, body):
    CASES.append({"id": case_id, "tag": tag, "description": description, "body": body})


def joined(*parts):
    return "\n".join(parts) + "\n"


add("01_smoke_basic", "smoke", "INIT, two ADDs, STATE, LIST, STATS, TOP and QUIT.",
    joined(
        "INIT alice running 300",
        "ADD squat 3 10 20",
        "ADD bench 4 8 40",
        "STATE",
        "LIST",
        "STATS",
        "TOP 2",
        "QUIT",
    ))

add("02_smoke_workflow", "smoke", "Full create/update/delete/undo cycle with ranking refresh.",
    joined(
        "INIT bob cycling 500",
        "ADD sprint 2 15 0",
        "ADD hillclimb 2 10 30",
        "ADD tempo 3 12 10",
        "UPDATE 1 2 20 0",
        "DEL 2",
        "UNDO",
        "LIST 0",
        "TOP 3",
        "STATS",
        "STATE",
        "QUIT",
    ))

add("03_func_init_add", "functional", "Stateful commands before INIT fail, INIT resets ids and plan.",
    joined(
        "ADD squat 1 1 0",
        "STATE",
        "INIT zed rowing 1000",
        "ADD pull 5 10 50",
        "ADD row 4 12 30",
        "ADD dip 3 8 0",
        "STATE",
        "LIST",
        "INIT zed2 rowing 50",
        "ADD tiny 1 1 100",
        "STATE",
        "TOP 2",
        "QUIT",
    ))

add("04_func_update_delete", "functional", "Sequential updates reshape costs, delete removes mid-list item.",
    joined(
        "INIT kim boxing 600",
        "ADD jab 4 10 5",
        "ADD cross 4 12 8",
        "ADD hook 3 9 14",
        "ADD uppercut 2 8 22",
        "UPDATE 2 5 10 8",
        "UPDATE 3 4 11 10",
        "STATE",
        "LIST",
        "DEL 2",
        "LIST",
        "TOP 3",
        "STATS",
        "QUIT",
    ))

add("05_func_undo_chain", "functional", "Drain the undo stack then observe ERR NO_UNDO recovery.",
    joined(
        "INIT ana swim 400",
        "ADD freestyle 3 20 5",
        "ADD backstroke 2 15 5",
        "UPDATE 1 4 25 5",
        "DEL 2",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATE",
        "LIST",
        "QUIT",
    ))

add("06_func_list_filter", "functional", "LIST threshold scans including an exact-equality boundary.",
    joined(
        "INIT lee crossfit 900",
        "ADD thruster 5 10 40",
        "ADD clean 3 5 80",
        "ADD snatch 2 3 100",
        "ADD rower 10 20 0",
        "LIST",
        "LIST 30",
        "LIST 60",
        "LIST 100",
        "LIST 1000",
        "QUIT",
    ))

add("07_func_rank_ties", "functional", "Equal tonnage forces cost tie-break then ascending id tie-break.",
    joined(
        "INIT tom lifting 500",
        "ADD alpha 2 10 60",
        "ADD beta 3 5 80",
        "ADD gamma 4 3 100",
        "ADD delta 1 30 40",
        "ADD eps 5 2 120",
        "ADD zeta 2 10 60",
        "TOP 6",
        "TOP 2",
        "STATS",
        "QUIT",
    ))

add("08_func_stats_median", "functional", "Odd and even median branches plus empty aggregate reset.",
    joined(
        "INIT nia track 700",
        "ADD a 2 10 10",
        "ADD b 3 10 20",
        "ADD c 1 10 40",
        "STATS",
        "ADD d 4 5 50",
        "STATS",
        "DEL 2",
        "STATS",
        "INIT nia track 700",
        "STATS",
        "QUIT",
    ))

add("09_func_state_transitions", "functional", "STATE accounting stays consistent across update/del/undo.",
    joined(
        "INIT ron tennis 300",
        "ADD serve 5 20 10",
        "ADD volley 3 15 15",
        "ADD smash 2 10 30",
        "STATE",
        "UPDATE 1 6 25 10",
        "STATE",
        "DEL 3",
        "STATE",
        "UNDO",
        "STATE",
        "TOP 3",
        "QUIT",
    ))

add("10_func_undo_after_delete", "functional", "Undo of DEL restores identifier ordering without rewinding next id.",
    joined(
        "INIT pam climbing 800",
        "ADD crimp 2 6 30",
        "ADD jug 3 4 10",
        "ADD sloper 2 5 20",
        "DEL 2",
        "LIST",
        "UNDO",
        "LIST",
        "ADD mantle 1 8 25",
        "LIST",
        "STATE",
        "TOP 4",
        "QUIT",
    ))

add("11_func_mixed_session", "functional", "Long mixed session exercising every command in one stream.",
    joined(
        "INIT moe triathlon 950",
        "ADD swim 3 20 10",
        "ADD bike 2 30 40",
        "ADD run 4 15 20",
        "STATS",
        "TOP 3",
        "UPDATE 2 3 25 45",
        "DEL 1",
        "UNDO",
        "LIST 60",
        "ADD core 3 12 5",
        "UPDATE 4 5 10 30",
        "TOP 5",
        "STATE",
        "STATS",
        "UNDO",
        "STATE",
        "LIST 0",
        "QUIT",
    ))

add("12_func_capacity_recovery", "functional", "Budget rejection followed by a lighter plan and re-add.",
    joined(
        "INIT ugo gym 120",
        "ADD a 4 10 20",
        "ADD b 4 10 25",
        "ADD c 4 10 30",
        "ADD d 4 10 40",
        "STATE",
        "UPDATE 2 1 10 25",
        "ADD d 4 10 40",
        "STATE",
        "LIST 0",
        "TOP 3",
        "STATS",
        "QUIT",
    ))

add("13_edge_empty", "boundary", "Whitespace-only stdin terminates on EOF with no output.",
    "\n   \n\t\n\n \t \n")

add("14_edge_thresholds", "boundary", "Minimum and maximum field values plus capacity 1 exhaustion.",
    joined(
        "INIT edge sport 1",
        "ADD min 1 1 0",
        "STATE",
        "ADD max 20 100 500",
        "LIST 0",
        "LIST 1000",
        "TOP 1",
        "INIT edge sport 100000",
        "ADD min 1 1 0",
        "ADD max 20 100 500",
        "ADD mid 10 10 50",
        "STATE",
        "STATS",
        "TOP 3",
        "QUIT",
    ))

add("15_edge_zero_neg_extremes", "boundary", "Zero loads, negative arguments and oversized integers are rejected.",
    joined(
        "INIT neg sport 10",
        "ADD zero 2 5 0",
        "UPDATE 1 2 5 -1",
        "UPDATE 1 -3 5 0",
        "UPDATE 1 20 100 500",
        "UPDATE 1 20 100 501",
        "ADD huge 999999999 1 1",
        "DEL 0",
        "DEL -5",
        "DEL 999999",
        "TOP 0",
        "TOP 1001",
        "LIST 999999",
        "LIST 0",
        "QUIT",
    ))

add("16_edge_single_and_ties", "boundary", "Single item, over-large TOP k, duplicate metrics and EOF exit.",
    joined(
        "INIT solo solo 50",
        "ADD only 1 1 0",
        "STATE",
        "LIST",
        "TOP 1",
        "TOP 10",
        "STATS",
        "DEL 1",
        "LIST",
        "STATS",
        "TOP 1",
        "ADD pair 2 5 10",
        "ADD pair2 2 5 10",
        "TOP 2",
        "STATS",
    ))

add("17_edge_capacity_exact", "boundary", "Capacity exactly met succeeds, one more equal-cost block fails.",
    joined(
        "INIT exact sport 27",
        "ADD a 2 5 40",
        "ADD b 2 5 40",
        "ADD c 2 5 40",
        "STATE",
        "ADD d 2 5 40",
        "STATE",
        "DEL 1",
        "ADD e 2 5 40",
        "STATE",
        "STATS",
        "QUIT",
    ))

add("18_cf_early_exits", "control_flow", "QUIT short-circuits the remaining stream immediately.",
    joined(
        "INIT q sport 100",
        "ADD a 2 5 10",
        "STATE",
        "QUIT",
        "ADD b 2 5 10",
        "STATE",
        "DEL 1",
    ))

add("19_cf_loop_continue_break", "control_flow", "Blank lines are skipped, unknown verbs do not break the loop.",
    joined(
        "INIT cf sport 700",
        "ADD one 3 10 20",
        "",
        "ADD two 4 8 30",
        "   ",
        "LIST",
        "badcmd",
        "ADD three 2 12 40",
        "LIST 20",
        "TOP 3",
        "\t",
        "STATE",
        "LIST 500",
        "STATS",
        "QUIT",
    ))

add("20_err_syntax_args", "error_handling", "Arity, type and range violations each report ERR SYNTAX or ERR ARG.",
    joined(
        "FOO bar",
        "INIT",
        "INIT onlyname",
        "INIT a b",
        "INIT a b 0",
        "INIT a b -3",
        "INIT a bad!sport 5",
        "INIT ok sport 400",
        "ADD",
        "ADD x",
        "ADD x 1",
        "ADD x 1 2",
        "ADD x 0 5 10",
        "ADD x 21 5 10",
        "ADD x 5 0 10",
        "ADD x 5 101 10",
        "ADD x 5 10 -1",
        "ADD x 5 10 600",
        "ADD good 5 10 20",
        "ADD bad_name!! 5 10 20",
        "UPDATE",
        "UPDATE 1",
        "UPDATE zz 5 10 20",
        "DEL",
        "DEL x",
        "TOP",
        "TOP x",
        "LIST -1",
        "LIST 200000",
        "LIST 0 extra",
        "STATE extra",
        "STATS extra",
        "UNDO extra",
        "LIST 0",
        "QUIT",
    ))

add("21_err_domain_recovery", "error_handling", "NOTFOUND, NO_UNDO and CAPACITY errors are followed by valid recovery.",
    joined(
        "INIT rec sport 60",
        "UPDATE 5 2 5 10",
        "DEL 9",
        "UNDO",
        "LIST",
        "ADD a 2 5 10",
        "UPDATE 99 1 1 0",
        "ADD b 1 1 0",
        "DEL 1",
        "DEL 1",
        "UNDO",
        "LIST",
        "STATE",
        "TOP 0",
        "TOP 2",
        "STATS",
        "INIT rec sport 60",
        "UNDO",
        "QUIT",
    ))

NAMES = ["squat", "bench", "row", "press", "curl", "lunge", "plank", "raise", "dip", "pull"]


def gen_scale(rng):
    lines = ["INIT stress athlete 100000"]
    live = []
    next_id = 1
    steps = 0
    while steps < 620:
        pick = rng.randint(0, 99)
        if pick < 55 or not live:
            lines.append("ADD %s %d %d %d" % (
                NAMES[rng.randrange(len(NAMES))],
                rng.randint(1, 6), rng.randint(1, 20), rng.randint(0, 120)))
            live.append(next_id)
            next_id += 1
        elif pick < 75:
            lines.append("UPDATE %d %d %d %d" % (
                live[rng.randrange(len(live))],
                rng.randint(1, 6), rng.randint(1, 20), rng.randint(0, 120)))
        elif pick < 88:
            lines.append("DEL %d" % live.pop(rng.randrange(len(live))))
        elif pick < 95:
            lines.append("UNDO")
        elif pick < 98:
            lines.append("LIST %d" % (0 if rng.randint(0, 3) == 0 else rng.randint(20, 200)))
        else:
            lines.append("STATS")
        steps += 1
    lines.append("STATE")
    lines.append("TOP 10")
    lines.append("QUIT")
    return lines


def gen_churn(rng):
    lines = ["INIT churn athlete 100000"]
    live = []
    next_id = 1
    steps = 0
    while steps < 600:
        pick = rng.randint(0, 9)
        if pick <= 3 or not live:
            lines.append("ADD %s %d %d %d" % (
                NAMES[rng.randrange(len(NAMES))],
                rng.randint(1, 5), rng.randint(1, 18), rng.randint(0, 110)))
            live.append(next_id)
            next_id += 1
        elif pick == 4:
            lines.append("UPDATE %d %d %d %d" % (
                live[rng.randrange(len(live))],
                rng.randint(1, 5), rng.randint(1, 18), rng.randint(0, 110)))
        elif pick == 5:
            lines.append("DEL %d" % live.pop(rng.randrange(len(live))))
        elif pick == 6:
            lines.append("UNDO")
        elif pick == 7:
            lines.append("LIST %d" % rng.randint(0, 90))
        elif pick == 8:
            lines.append("TOP %d" % rng.randint(1, 8))
        else:
            lines.append("STATE" if steps % 2 == 0 else "STATS")
        steps += 1
    lines.append("TOP 5")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


add("22_stress_scale", "stress", "620 deterministic mixed operations at plan scale.",
    "\n".join(gen_scale(random.Random(SEED))) + "\n")

add("23_stress_adversarial_churn", "stress", "600 interleaved add/update/del/undo/query operations.",
    "\n".join(gen_churn(random.Random(SEED + 1))) + "\n")


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p400_sportgame_training_planner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        in_name = case["id"] + ".in"
        out_name = case["id"] + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(case["body"])
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
