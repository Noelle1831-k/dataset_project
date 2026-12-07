#!/usr/bin/env python3
"""Deterministic case generator for the Dungeon Conqueror CLI (seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
SEED = 7777

CASES = []


def add(cid, tag, description, body):
    """Register one case and materialize its .in file."""
    text = "\n".join(body) + "\n"
    path = os.path.join(CASES_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_scale():
    """600+ deterministic mixed commands exercising every subsystem."""
    rnd = random.Random(SEED)
    body = ["INIT depth=%d" % rnd.randint(5, 30)]
    heroes = 0
    for i in range(620):
        roll = rnd.random()
        if roll < 0.18 and heroes < 12:
            name = "h%d_%d" % (i, rnd.randint(0, 9))
            body.append("REGISTER name=%s class=%s"
                        % (name, rnd.choice(["WARRIOR", "ROGUE", "MAGE"])))
            heroes += 1
        elif roll < 0.40:
            body.append("EXPLORE id=%d rooms=%d"
                        % (rnd.randint(1, heroes + 2), rnd.randint(1, 20)))
        elif roll < 0.60:
            body.append("FIGHT id=%d power=%d"
                        % (rnd.randint(1, heroes + 2), rnd.randint(0, 99)))
        elif roll < 0.72:
            body.append("LOOT id=%d amount=%d"
                        % (rnd.randint(1, heroes + 2), rnd.randint(0, 500)))
        elif roll < 0.78:
            body.append("ROLLBACK to=%d" % rnd.randint(0, 12))
        elif roll < 0.94:
            mode = rnd.choice(["state", "count", "stats", "board", "filter"])
            if mode == "board":
                body.append("REPORT mode=board k=%d" % rnd.randint(1, 5))
            elif mode == "filter":
                body.append("REPORT mode=filter sort=%s limit=%d"
                            % (rnd.choice(["score", "gold", "hp", "name", "id"]),
                               rnd.randint(1, 6)))
            else:
                body.append("REPORT mode=%s" % mode)
        else:
            body.append(rnd.choice(["REPORT mode=board k=0",
                                    "EXPLORE id=999 rooms=1",
                                    "LOOT id=404 amount=500"]))
    body.append("REPORT mode=stats")
    body.append("REPORT mode=state")
    body.append("EXIT")
    return body


def build_churn():
    """Interleaved recruit / explore / fight / loot / rollback cycles."""
    rnd = random.Random(SEED)
    body = ["INIT depth=7", "REPORT mode=count"]
    names = ["ash", "bex", "cove", "dune", "ember", "flint", "grove",
             "haze", "iris", "jade", "knot", "lark"]
    cursor = 0
    for era in range(6):
        for slot in range(3):
            body.append("REGISTER name=%s class=%s"
                        % (names[cursor % len(names)],
                           ["WARRIOR", "ROGUE", "MAGE"][(era + slot) % 3]))
            cursor += 1
        body.append("EXPLORE id=1 rooms=%d" % rnd.randint(1, 8))
        body.append("EXPLORE id=2 rooms=%d" % rnd.randint(1, 8))
        body.append("FIGHT id=1 power=%d" % rnd.randint(10, 80))
        body.append("FIGHT id=2 power=%d" % rnd.randint(0, 40))
        body.append("LOOT id=1 amount=%d" % rnd.randint(0, 300))
        body.append("REPORT mode=board k=4")
        body.append("REPORT mode=stats")
        body.append("ROLLBACK to=1")
        body.append("REPORT mode=state")
        body.append("REGISTER name=%s class=ROGUE" % names[cursor % len(names)])
        cursor += 1
        body.append("EXPLORE id=1 rooms=2")
        body.append("REPORT mode=filter sort=score limit=3")
    body.append("ROLLBACK to=0")
    body.append("REPORT mode=state")
    body.append("REPORT mode=count")
    body.append("QUIT")
    return body


def main():
    """Emit all case inputs plus manifest.json."""
    os.makedirs(CASES_DIR, exist_ok=True)
    add("01_smoke_basic", "smoke", "INIT, one recruit, state and count reports",
        ["INIT depth=8",
         "REGISTER name=aria class=MAGE",
         "REPORT mode=state",
         "REPORT mode=count",
         "EXIT"])
    add("02_smoke_workflow", "smoke", "Two heroes exploring, fighting, looting and ranking",
        ["INIT depth=10",
         "REGISTER name=bran class=WARRIOR",
         "REGISTER name=vex class=ROGUE",
         "EXPLORE id=1 rooms=2",
         "FIGHT id=1 power=10",
         "LOOT id=1 amount=20",
         "EXPLORE id=2 rooms=3",
         "FIGHT id=2 power=5",
         "REPORT mode=state",
         "REPORT mode=board k=2",
         "QUIT"])
    add("03_func_recruit_roster", "functional",
        "All three classes registered, roster and class filters",
        ["INIT depth=12",
         "REGISTER name=aria class=MAGE",
         "REGISTER name=bran class=WARRIOR",
         "REGISTER name=cyra class=ROGUE",
         "REPORT mode=state",
         "REPORT mode=count",
         "REPORT mode=filter class=WARRIOR",
         "REPORT mode=filter sort=name",
         "REPORT mode=board k=4"])
    add("04_func_explore_depth_cap", "functional",
        "Room budget clamps at dungeon depth and then idles",
        ["INIT depth=5",
         "REGISTER name=dane class=WARRIOR",
         "EXPLORE id=1 rooms=20",
         "EXPLORE id=1 rooms=20",
         "EXPLORE id=1 rooms=1",
         "REPORT mode=state",
         "REPORT mode=stats"])
    add("05_func_combat_win_path", "functional",
        "High power rolls win both fights and stack gold/score",
        ["INIT depth=3",
         "REGISTER name=eris class=WARRIOR",
         "EXPLORE id=1 rooms=2",
         "FIGHT id=1 power=60",
         "FIGHT id=1 power=99",
         "REPORT mode=state",
         "REPORT mode=stats"])
    add("06_func_combat_loss_path", "functional",
        "Low rolls lose, HP drains and loot still applies",
        ["INIT depth=2",
         "REGISTER name=finn class=ROGUE",
         "FIGHT id=1 power=0",
         "FIGHT id=1 power=1",
         "LOOT id=1 amount=9",
         "REPORT mode=count"])
    add("07_func_loot_cap", "functional",
        "Chest amounts are capped by dungeon depth",
        ["INIT depth=4",
         "REGISTER name=gale class=MAGE",
         "LOOT id=1 amount=500",
         "LOOT id=1 amount=7",
         "LOOT id=1 amount=0",
         "REPORT mode=count",
         "REPORT mode=state"])
    add("08_func_rollback_chain", "functional",
        "Nested rollbacks restore snapshots then branch onward",
        ["INIT depth=9",
         "REGISTER name=hana class=MAGE",
         "EXPLORE id=1 rooms=2",
         "REGISTER name=ivar class=WARRIOR",
         "FIGHT id=2 power=20",
         "LOOT id=1 amount=30",
         "REPORT mode=state",
         "ROLLBACK to=2",
         "REPORT mode=state",
         "ROLLBACK to=1",
         "REPORT mode=count",
         "ROLLBACK to=0",
         "REPORT mode=state",
         "REGISTER name=juno class=ROGUE",
         "REPORT mode=state"])
    add("09_func_filter_sort_ties", "functional",
        "Filter/sort variants including limit and tie-breaks",
        ["INIT depth=8",
         "REGISTER name=zed class=WARRIOR",
         "REGISTER name=amy class=MAGE",
         "REGISTER name=bob class=WARRIOR",
         "REGISTER name=cara class=ROGUE",
         "EXPLORE id=1 rooms=1",
         "EXPLORE id=3 rooms=1",
         "REPORT mode=filter sort=name",
         "REPORT mode=filter sort=gold",
         "REPORT mode=filter sort=hp",
         "REPORT mode=filter sort=id limit=2",
         "REPORT mode=filter class=WARRIOR min_gold=0 sort=score",
         "REPORT mode=board k=3"])
    add("10_func_report_modes", "functional",
        "All five REPORT modes over a five-hero party",
        ["INIT depth=10",
         "REGISTER name=kai class=WARRIOR",
         "REGISTER name=luna class=MAGE",
         "REGISTER name=milo class=ROGUE",
         "EXPLORE id=1 rooms=4",
         "EXPLORE id=2 rooms=6",
         "EXPLORE id=3 rooms=2",
         "LOOT id=1 amount=40",
         "LOOT id=2 amount=5",
         "FIGHT id=1 power=30",
         "FIGHT id=2 power=70",
         "FIGHT id=3 power=0",
         "REPORT mode=stats",
         "REPORT mode=board k=3",
         "REPORT mode=filter limit=2",
         "REPORT mode=count",
         "REPORT mode=state"])
    add("11_edge_empty", "boundary",
        "Empty room: zero heroes in every report mode",
        ["",
         "INIT depth=10",
         "REPORT mode=state",
         "REPORT mode=count",
         "REPORT mode=stats",
         "REPORT mode=board k=5",
         "REPORT mode=filter limit=5",
         "EXIT"])
    add("12_edge_thresholds", "boundary",
        "Exact attack==monster and amount==cap boundaries",
        ["INIT depth=1",
         "REGISTER name=eqwin class=WARRIOR",
         "FIGHT id=1 power=3",
         "FIGHT id=1 power=4",
         "REGISTER name=rogue class=ROGUE",
         "FIGHT id=2 power=8",
         "FIGHT id=2 power=9",
         "LOOT id=1 amount=15",
         "LOOT id=1 amount=16",
         "EXPLORE id=1 rooms=20",
         "EXPLORE id=1 rooms=1",
         "REPORT mode=state"])
    add("13_edge_zero_neg_extremes", "boundary",
        "Zero, negative and out-of-range numeric probes",
        ["INIT depth=1",
         "REGISTER name=zero class=MAGE",
         "EXPLORE id=1 rooms=-1",
         "FIGHT id=1 power=-5",
         "LOOT id=1 amount=-3",
         "EXPLORE id=0 rooms=1",
         "REPORT mode=board k=0",
         "REPORT mode=board k=33",
         "INIT depth=0",
         "REPORT mode=count",
         "INIT depth=41",
         "INIT depth=40",
         "REGISTER name=huge class=WARRIOR",
         "LOOT id=1 amount=999",
         "REPORT mode=count",
         "EXIT"])
    add("14_edge_single_and_ties", "boundary",
        "Single hero then identical-class tie group",
        ["INIT depth=5",
         "REGISTER name=solo class=WARRIOR",
         "REPORT mode=stats",
         "REPORT mode=board k=1",
         "REGISTER name=duo class=WARRIOR",
         "LOOT id=1 amount=5",
         "LOOT id=2 amount=5",
         "REPORT mode=filter sort=hp",
         "REPORT mode=filter sort=gold",
         "REPORT mode=board k=2",
         "REPORT mode=stats"])
    add("15_cf_early_exits", "control_flow",
        "Lowercase quit short-circuits trailing commands",
        ["",
         "INIT depth=2",
         "quit",
         "REGISTER name=ghost class=MAGE",
         "REPORT mode=state"])
    add("16_cf_loop_continue_break", "control_flow",
        "Pre-INIT guards, HP floor loop and rollback break",
        ["REGISTER name=early class=MAGE",
         "REPORT mode=state",
         "INIT depth=3",
         "REGISTER name=loop class=WARRIOR",
         "EXPLORE id=1 rooms=5",
         "FIGHT id=1 power=0",
         "FIGHT id=1 power=1",
         "FIGHT id=1 power=2",
         "FIGHT id=1 power=3",
         "FIGHT id=1 power=4",
         "FIGHT id=1 power=5",
         "FIGHT id=1 power=6",
         "FIGHT id=1 power=7",
         "FIGHT id=1 power=8",
         "REPORT mode=state",
         "ROLLBACK to=4",
         "REGISTER name=after class=ROGUE",
         "REPORT mode=count"])
    add("17_err_syntax_args", "error_handling",
        "Bad verbs, missing '=', duplicates, bad ints and enums",
        ["BOGUS",
         "HELLO world",
         "INIT depth",
         "INIT depth=10 depth=11",
         "INIT depth=abc",
         "INIT depth=1x",
         "INIT depth=1.5",
         "REGISTER name=bad class=DRUID",
         "REGISTER name= class=MAGE",
         "REGISTER class=MAGE",
         "REGISTER name=toolongname12345678 class=MAGE",
         "EXPLORE id=1 rooms=0",
         "EXPLORE id=1 rooms=abc",
         "FIGHT id=1 power=100",
         "FIGHT id=1 power=-1",
         "LOOT id=1 amount=501",
         "REPORT mode=nope",
         "REPORT mode=board k=0",
         "REPORT mode=board extra=1",
         "REPORT",
         "INIT depth=5",
         "REGISTER name=ok class=MAGE",
         "REPORT mode=state",
         "EXIT"])
    add("18_err_domain_recovery", "error_handling",
        "Missing ids, future rollbacks and bad filters recover cleanly",
        ["INIT depth=7",
         "REGISTER name=alpha class=WARRIOR",
         "FIGHT id=9 power=10",
         "EXPLORE id=99 rooms=2",
         "LOOT id=0 amount=10",
         "ROLLBACK to=5",
         "ROLLBACK to=-1",
         "ROLLBACK to=abc",
         "REPORT mode=filter class=DRUID",
         "REPORT mode=filter min_gold=abc",
         "REPORT mode=stats extra=1",
         "ROLLBACK to=1",
         "FIGHT id=1 power=0",
         "LOOT id=1 amount=10",
         "REPORT mode=state",
         "REGISTER name=beta class=ROGUE",
         "ROLLBACK to=0",
         "REGISTER name=gamma class=MAGE",
         "EXPLORE id=1 rooms=3",
         "FIGHT id=1 power=5",
         "REPORT mode=board k=5",
         "REPORT mode=stats",
         "EXIT"])
    add("19_stress_scale", "stress",
        "620 randomized deterministic mixed commands",
        build_scale())
    add("20_stress_adversarial_churn", "stress",
        "Six eras of recruit/explore/fight/loot/rollback churn",
        build_churn())

    manifest = {
        "schema_version": "2.0",
        "task_id": "p141_dungeon_conqueror",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
