"""Deterministic semantic-preservation case generator for Gunner Strike."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)
CASES = []


def emit(case_id, tag, lines, description):
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    text = "\n".join(lines) + "\n"
    path = os.path.join(CASES_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_cases():
    emit("01_smoke_basic", "smoke", [
        "INIT 120 30",
        "SPAWN grunt1 40 2 30",
        "FIRE grunt1 pistol",
        "FIRE grunt1 pistol",
        "FIRE grunt1 smg",
        "STATE",
        "STATS",
        "RANK all",
        "QUIT",
    ], "basic spawn, three shots, state and stats")
    emit("02_smoke_workflow", "smoke", [
        "INIT 200 40",
        "SPAWN alpha 30 0 80",
        "SPAWN bravo 60 4 90",
        "FIRE alpha cannon",
        "FIRE bravo smg",
        "UNDO",
        "STATE",
        "UPGRADE power",
        "FIRE bravo cannon",
        "RANK alive",
        "STATS",
        "QUIT",
    ], "spawn, kill, undo, upgrade, rank")


def functional_cases():
    emit("03_func_state_flow", "functional", [
        "INIT 100 20",
        "",
        "MOVE 5",
        "MOVE 5",
        "MOVE -12",
        "STATE",
        "MOVE 0",
        "MOVE 51",
        "STATE",
        "STATS",
    ], "movement ledger and rejected deltas")
    emit("04_func_spawn_fire", "functional", [
        "INIT 150 40",
        "SPAWN scout 100 10 40",
        "FIRE scout pistol",
        "FIRE scout pistol",
        "FIRE scout smg",
        "FIRE scout cannon",
        "STATE",
        "STATS",
        "RANK all",
        "FIRE scout pistol",
    ], "chip damage, retaliation, kill payout and dead target")
    emit("05_func_weapons", "functional", [
        "INIT 90 12",
        "SPAWN a 500 0 10",
        "FIRE a pistol",
        "STATE",
        "FIRE a smg",
        "STATE",
        "FIRE a cannon",
        "FIRE a smg",
        "FIRE a pistol",
        "FIRE a cannon",
        "FIRE a railgun",
        "STATE",
    ], "ammo cost sweep across all three weapons")
    emit("06_func_upgrade", "functional", [
        "INIT 100 5",
        "SPAWN cash 20 0 300",
        "SPAWN bank 20 0 300",
        "FIRE cash cannon",
        "FIRE bank cannon",
        "STATE",
        "UPGRADE power",
        "UPGRADE power",
        "UPGRADE armor",
        "UPGRADE ammo",
        "STATE",
        "STATS",
    ], "score funded upgrades with rank effects")
    emit("07_func_undo", "functional", [
        "INIT 180 30",
        "SPAWN ghost 50 0 60",
        "FIRE ghost cannon",
        "MOVE 9",
        "UPGRADE ammo",
        "UNDO",
        "STATE",
        "UNDO",
        "STATE",
        "UNDO",
        "UNDO",
        "STATE",
        "UNDO",
        "UNDO",
    ], "history replay and empty stack recovery")
    emit("08_func_rank", "functional", [
        "INIT 120 20",
        "SPAWN zulu 50 0 70",
        "SPAWN yankee 50 0 70",
        "SPAWN xray 90 5 70",
        "SPAWN whiskey 10 0 20",
        "FIRE whiskey pistol",
        "RANK all",
        "RANK alive",
        "RANK dead",
        "RANK top 2",
        "RANK top 9",
        "RANK nope",
    ], "multi-key ordering with reward and id ties")
    emit("09_func_stats", "functional", [
        "INIT 100 10",
        "SPAWN one 7 0 5",
        "SPAWN two 70 0 15",
        "SPAWN three 23 2 25",
        "FIRE one pistol",
        "STATS",
        "RANK dead",
        "FIRE two smg",
        "STATS",
        "UPGRADE armor",
        "STATE",
        "STATS",
    ], "aggregate means and health percentages")
    emit("10_func_cross_state", "functional", [
        "INIT 130 25",
        "SPAWN t1 80 8 120",
        "MOVE 10",
        "FIRE t1 cannon",
        "UPGRADE power",
        "FIRE t1 smg",
        "MOVE -30",
        "RANK all",
        "STATE",
        "STATS",
        "UNDO",
        "STATE",
        "RANK top 1",
    ], "cross command state drift with undo")


def boundary_cases():
    emit("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        " ",
    ], "blank and whitespace only stdin")
    emit("12_edge_thresholds", "boundary", [
        "INIT 1 0",
        "STATE",
        "INIT 1000 500",
        "STATE",
        "INIT 0 10",
        "INIT 1001 10",
        "INIT 10 501",
        "INIT 10 -1",
        "SPAWN e1 1 0 0",
        "SPAWN e2 9999 999 9999",
        "SPAWN e3 10000 0 0",
        "SPAWN e4 1 1000 0",
        "SPAWN e5 1 0 10000",
        "SPAWN e6 0 0 0",
        "MOVE 50",
        "MOVE 50",
        "MOVE -50",
        "MOVE 51",
        "MOVE -51",
        "STATE",
    ], "exact inclusive and exclusive bounds")
    emit("13_edge_zero_neg_extremes", "boundary", [
        "INIT 1 0",
        "SPAWN tank 9999 999 0",
        "FIRE tank cannon",
        "FIRE tank cannon",
        "STATE",
        "MOVE -50",
        "MOVE -50",
        "MOVE -50",
        "MOVE -50",
        "MOVE -50",
        "MOVE -50",
        "MOVE -50",
        "MOVE -50",
        "MOVE -50",
        "MOVE -50",
        "MOVE -1",
        "MOVE -1",
        "STATE",
        "SPAWN zero 1 0 0",
        "FIRE zero pistol",
        "STATS",
    ], "zero rewards, negative drift, chip damage floor")
    emit("14_edge_single_and_ties", "boundary", [
        "INIT 60 6",
        "SPAWN solo 5 0 9",
        "RANK all",
        "RANK top 1",
        "FIRE solo pistol",
        "RANK all",
        "RANK dead",
        "RANK alive",
        "STATS",
        "SPAWN b 40 0 9",
        "SPAWN a 40 0 9",
        "SPAWN c 40 0 9",
        "RANK all",
        "RANK top 3",
    ], "single entity and lexicographic tie breaks")


def control_flow_cases():
    emit("15_cf_early_exits", "control_flow", [
        "STATE",
        "STATS",
        "RANK all",
        "UNDO",
        "FIRE ghost pistol",
        "MOVE 3",
        "UPGRADE power",
        "SPAWN q 5 0 1",
        "INIT 40 9",
        "STATE",
        "QUIT",
        "STATE",
        "FIRE q pistol",
    ], "guard clauses before initialization and QUIT")
    emit("16_cf_loop_continue_break", "control_flow", [
        "INIT 200 60",
        "SPAWN m1 30 0 100",
        "SPAWN m2 30 0 100",
        "SPAWN m3 120 10 300",
        "FIRE m1 cannon",
        "FIRE m2 cannon",
        "FIRE m3 smg",
        "RANK top 4",
        "RANK top 12",
        "FIRE m3 smg",
        "FIRE m3 cannon",
        "STATE",
        "UPGRADE power",
        "UPGRADE power",
        "UPGRADE power",
        "UPGRADE power",
        "STATE",
        "RANK all",
        "STATS",
    ], "loop drains, continues on skip and break on exhaustion")


def error_cases():
    emit("17_err_syntax_args", "error_handling", [
        "INIT",
        "INIT 12",
        "INIT 12 3 4",
        "INIT abc 5",
        "INIT 12 five",
        "SPAWN",
        "SPAWN bad-id 10 0 0",
        "SPAWN ok 10 0 x",
        "FIRE",
        "FIRE a b c",
        "MOVE",
        "MOVE 1.5",
        "MOVE +",
        "UPGRADE",
        "UPGRADE speed",
        "UNDO extra",
        "STATE extra",
        "STATS extra",
        "RANK",
        "RANK top",
        "RANK top zero",
        "RANK top 13",
        "BOGUS 1 2",
        "quit",
    ], "syntax and arity failures across every command")
    emit("18_err_domain_recovery", "error_handling", [
        "INIT 50 6",
        "SPAWN dup 20 0 40",
        "SPAWN dup 20 0 40",
        "FIRE ghost cannon",
        "FIRE dup pistol",
        "FIRE dup pistol",
        "FIRE dup pistol",
        "SPAWN dup 20 0 40",
        "FIRE dup smg",
        "MOVE 700",
        "MOVE -700",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATE",
        "RANK all",
        "STATS",
        "INIT 30 2",
        "SPAWN fresh 9 0 4",
        "FIRE fresh pistol",
        "FIRE fresh pistol",
        "UPGRADE ammo",
        "STATE",
    ], "domain errors followed by valid recovery commands")


def stress_cases():
    lines = ["INIT 240 180"]
    ids = []
    for index in range(620):
        roll = RNG.randrange(100)
        if roll < 20 or len(ids) == 0:
            eid = "e{0}".format(RNG.randrange(0, 40))
            lines.append("SPAWN {0} {1} {2} {3}".format(
                eid, RNG.randrange(1, 400), RNG.randrange(0, 80),
                RNG.randrange(0, 300)))
            ids.append(eid)
        elif roll < 52:
            lines.append("FIRE {0} {1}".format(
                RNG.choice(ids), RNG.choice(["pistol", "smg", "cannon"])))
        elif roll < 66:
            lines.append("MOVE {0}".format(RNG.choice([-50, -17, -3, 0, 4, 19, 50, 90])))
        elif roll < 78:
            lines.append("UPGRADE {0}".format(
                RNG.choice(["power", "armor", "ammo", "shield"])))
        elif roll < 88:
            lines.append("UNDO")
        elif roll < 94:
            lines.append("RANK {0}".format(
                RNG.choice(["all", "alive", "dead", "top 3", "top 0"])))
        else:
            lines.append("STATS")
    lines.append("STATE")
    lines.append("RANK all")
    lines.append("STATS")
    lines.append("QUIT")
    emit("19_stress_scale", "stress", lines, "620 mixed operations at scale")

    churn = ["INIT 150 80"]
    names = []
    for index in range(560):
        roll = RNG.randrange(100)
        if roll < 24:
            eid = "c{0}".format(index % 17)
            churn.append("SPAWN {0} {1} {2} {3}".format(
                eid, RNG.randrange(1, 200), RNG.randrange(0, 40),
                RNG.randrange(0, 150)))
            names.append(eid)
        elif roll < 50:
            target = RNG.choice(names) if names else "ghost"
            churn.append("FIRE {0} {1}".format(
                target, RNG.choice(["pistol", "smg", "cannon"])))
        elif roll < 60:
            churn.append("UNDO")
        elif roll < 70:
            churn.append("UNDO")
        elif roll < 80:
            churn.append("STATE")
        elif roll < 88:
            churn.append("UPGRADE {0}".format(RNG.choice(["power", "armor", "ammo"])))
        elif roll < 94:
            churn.append("RANK {0}".format(RNG.choice(["alive", "dead", "all", "top 5"])))
        elif roll < 97:
            churn.append("MOVE {0}".format(RNG.choice([-9, 9, 51, 0])))
        else:
            churn.append(MOVE_JUNK[RNG.randrange(len(MOVE_JUNK))])
    churn.append("INIT 99 33")
    churn.append("SPAWN final 45 5 70")
    churn.append("FIRE final cannon")
    churn.append("STATE")
    churn.append("STATS")
    emit("20_stress_adversarial_churn", "stress", churn,
         "interleaved churn with undo storms and junk input")


MOVE_JUNK = ["FIRE ghost pistol", "MOVE 900", "UPGRADE shield", "NOPE", "SPAWN bad!id 5 0 1"]


def main():
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p426_gunner_strike",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote {0} cases".format(len(CASES)))


if __name__ == "__main__":
    main()
