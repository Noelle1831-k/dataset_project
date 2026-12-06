"""Deterministic semantic-preservation case generator for Battle Kingdoms."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK = "p021_battle_kingdoms"
TERRAINS = ["PLAIN", "FOREST", "HILL", "SWAMP", "MOUNTAIN"]


def block(text):
    return [line for line in text.strip().splitlines() if line.strip()]


def case_list():
    items = []

    items.append(("01_smoke_basic", "smoke", "Register two kingdoms and inspect state plus stats.", block("""
ADD k1 Aldoria PLAIN 120 80 60 40
ADD k2 Bruma HILL 90 70 50 30
STATE
STATE k1
STATS
QUIT
""")))

    items.append(("02_smoke_workflow", "smoke", "Build, train, advance turns, rank and undo once.", block("""
ADD a1 Riverhold PLAIN 200 150 140 30
BUILD a1 FARM 2
BUILD a1 MINE 1
TRAIN a1 ARCH 4
TICK 2
STATE a1
RANK 2
UNDO
STATE a1
STATS
QUIT
""")))

    items.append(("03_func_build_economy", "functional", "Every building type is constructed and taxed by a tick.", block("""
ADD b1 Stonegate HILL 400 300 400 20
BUILD b1 FARM 3
BUILD b1 MINE 2
BUILD b1 MILL 4
BUILD b1 BARRACKS 1
STATE b1
TICK 4
STATE b1
STATS
QUIT
""")))

    items.append(("04_func_training_units", "functional", "Train infantry, archers and cavalry with exact bookkeeping.", block("""
ADD t1 Vanguard PLAIN 300 300 300 10
TRAIN t1 INF 5
STATE t1
TRAIN t1 ARCH 3
STATE t1
TRAIN t1 CAV 2
STATE t1
RANK 1
QUIT
""")))

    items.append(("05_func_battle_win", "functional", "Overwhelming attack loots and conquers a weak defender.", block("""
ADD w1 Ironclad PLAIN 100 100 100 120
ADD w2 Mossford SWAMP 200 180 160 10
BATTLE w1 w2 100
STATE w2
STATE w1
STATS
QUIT
""")))

    items.append(("06_func_battle_lose", "functional", "Underpowered attack on hill fort is repelled.", block("""
ADD l1 Ashfield PLAIN 80 80 80 30
ADD l2 Highkeep HILL 150 150 150 40
BUILD l2 BARRACKS 2
BATTLE l1 l2 30
STATE l1
STATE l2
STATS
QUIT
""")))

    items.append(("07_func_undo_stack", "functional", "Multi-step undo restores economy and battle state.", block("""
ADD u1 Northwatch FOREST 200 200 200 50
BUILD u1 MILL 3
TRAIN u1 CAV 4
TICK 3
STATE u1
UNDO 2
STATE u1
ADD u2 Southfen SWAMP 50 50 50 10
BATTLE u1 u2 20
UNDO 1
STATE u2
UNDO 3
STATE u1
STATS
QUIT
""")))

    items.append(("08_func_tick_production", "functional", "Terrain modifiers drive differentiated production.", block("""
ADD p1 Plainmark PLAIN 100 100 100 10
ADD p2 Woodmere FOREST 100 100 100 10
ADD p3 Cragrock MOUNTAIN 100 100 100 10
BUILD p1 FARM 2
BUILD p2 MILL 3
BUILD p3 MINE 2
TICK 5
STATE p1
STATE p2
STATE p3
RANK 3
STATS
QUIT
""")))

    items.append(("09_func_ranking_ties", "functional", "Equal scores break ties by army then ascending id.", block("""
ADD z9 Zebra PLAIN 100 100 100 20
ADD a1 Alpaca PLAIN 100 100 100 20
ADD m5 Marmot PLAIN 100 100 100 40
ADD b2 Bison PLAIN 100 100 100 40
RANK 4
STATE z9
STATE m5
QUIT
""")))

    items.append(("10_func_cross_state", "functional", "Battle, undo, re-fight and verify replay parity.", block("""
ADD c1 Redcliff FOREST 200 200 200 60
ADD c2 Greywatch HILL 200 200 200 50
BATTLE c1 c2 50
STATE c1
STATE c2
UNDO
STATE c2
BATTLE c1 c2 60
STATE c2
TICK 2
RANK 1
STATS
QUIT
""")))

    items.append(("11_edge_empty", "boundary", "Blank whitespace only input terminates cleanly.", block("""


QUIT
""")))

    items.append(("12_edge_thresholds", "boundary", "Exact affordability and strict attack/defense comparison.", block("""
ADD e1 Exact PLAIN 10 2 20 20
BUILD e1 FARM 1
STATE e1
BUILD e1 FARM 1
ADD e2 Wall PLAIN 0 0 0 20
BATTLE e1 e2 20
STATE e2
ADD e3 Wall2 PLAIN 0 0 0 20
BATTLE e1 e3 21
STATE e3
STATE e1
QUIT
""")))

    items.append(("13_edge_zero_neg_extremes", "boundary", "Zero armies, negatives, overflow and huge values.", block("""
ADD n1 Void PLAIN 0 0 0 0
STATE n1
RANK 1
ADD n2 Neg PLAIN -5 0 0 0
ADD n3 Huge PLAIN 2147483647 2147483647 2147483647 2147483647
STATE n3
TICK 1
BUILD n1 FARM 1
TRAIN n1 INF 0
UNDO
STATE n1
STATS
QUIT
""")))

    items.append(("14_edge_single_and_ties", "boundary", "Single kingdom, k larger than pool and k=0 rejection.", block("""
ADD s1 Lone PLAIN 50 50 50 5
RANK 1
RANK 9
RANK 0
RANK -3
STATE s1
STATS
QUIT
""")))

    items.append(("15_cf_early_exits", "control_flow", "QUIT short-circuits the stream before later commands.", block("""
ADD f1 Early PLAIN 10 10 10 1
STATE f1
QUIT
ADD f2 Late PLAIN 10 10 10 1
RANK 3
""")))

    items.append(("16_cf_loop_continue_break", "control_flow", "Repeated loops, starvation skips and dead-kingdom guards.", block("""
ADD g1 Grind PLAIN 500 20 500 300
BUILD g1 BARRACKS 4
TICK 1
STATE g1
TICK 2
STATE g1
ADD g2 Weak SWAMP 0 0 0 3
ADD g3 Fort HILL 100 100 100 10
BATTLE g1 g2 5
STATE g2
BATTLE g1 g2 5
BATTLE g1 g3 20
STATE g3
TICK 3
STATS
QUIT
""")))

    items.append(("17_err_syntax_args", "error_handling", "Bad arity, unknown verbs, bad terrain and bad integers.", block("""
ADD
ADD x1 Only PLAIN 1 1 1
ADD x2 BadName! PLAIN 10 10 10 1
ADD x3 Ghost VOLCANO 10 10 10 1
ADD x4 Hex PLAIN 12x 10 10 1
FROBNICATE x1
STATE x1 extra
RANK
RANK two
TICK 0
TICK 100
STATS now
UNDO now
QUIT
""")))

    items.append(("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.", block("""
ADD r1 Recover PLAIN 100 100 100 10
BUILD r1 TOWER 1
TRAIN r1 DRAGON 2
BATTLE r1 r1 5
BATTLE r1 r2 5
BATTLE r1 r1 5
TICK 2
STATE r1
ADD r2 Target PLAIN 20 20 20 5
BATTLE r1 r2 50
STATE r2
RANK 2
UNDO
STATE r2
QUIT
""")))

    rng = random.Random(2026)
    lines = []
    ids = ["s%02d" % i for i in range(14)]
    for index, kid in enumerate(ids):
        terrain = TERRAINS[index % len(TERRAINS)]
        gold = rng.randint(120, 400)
        food = rng.randint(80, 300)
        wood = rng.randint(80, 300)
        army = rng.randint(10, 90)
        lines.append("ADD %s Hold%s %s %d %d %d %d" % (kid, index, terrain, gold, food, wood, army))
    buildings = ["FARM", "MINE", "MILL", "BARRACKS"]
    units = ["INF", "ARCH", "CAV"]
    for step in range(620):
        roll = rng.randint(0, 99)
        kid = ids[rng.randint(0, len(ids) - 1)]
        if roll < 26:
            lines.append("BUILD %s %s %d" % (kid, buildings[rng.randint(0, 3)], rng.randint(1, 3)))
        elif roll < 48:
            lines.append("TRAIN %s %s %d" % (kid, units[rng.randint(0, 2)], rng.randint(1, 6)))
        elif roll < 62:
            other = ids[rng.randint(0, len(ids) - 1)]
            lines.append("BATTLE %s %s %d" % (kid, other, rng.randint(1, 60)))
        elif roll < 74:
            lines.append("TICK %d" % rng.randint(1, 3))
        elif roll < 83:
            lines.append("STATE %s" % kid)
        elif roll < 89:
            lines.append("RANK %d" % rng.randint(1, 6))
        elif roll < 94:
            lines.append("STATS")
        elif roll < 98:
            lines.append("UNDO")
        else:
            lines.append("STATE")
    lines.append("STATS")
    lines.append("QUIT")
    items.append(("19_stress_scale", "stress", "Large deterministic economy with 620 mixed operations.", lines))

    rng2 = random.Random(2026)
    lines = [
        "ADD ch1 ChurnA PLAIN 300 300 300 80",
        "ADD ch2 ChurnB HILL 250 250 250 60",
        "ADD ch3 ChurnC FOREST 220 220 220 40",
        "ADD ch4 ChurnD SWAMP 180 180 180 30",
    ]
    for i in range(300):
        pick = rng2.randint(0, 7)
        a = "ch%d" % (rng2.randint(1, 4))
        b = "ch%d" % (rng2.randint(1, 4))
        if pick == 0:
            lines.append("BUILD %s %s %d" % (a, buildings[rng2.randint(0, 3)], rng2.randint(1, 2)))
        elif pick == 1:
            lines.append("TRAIN %s %s %d" % (a, units[rng2.randint(0, 2)], rng2.randint(1, 5)))
        elif pick == 2:
            lines.append("BATTLE %s %s %d" % (a, b, rng2.randint(1, 40)))
        elif pick == 3:
            lines.append("TICK %d" % rng2.randint(1, 2))
        elif pick == 4:
            lines.append("UNDO")
        elif pick == 5:
            lines.append("STATE %s" % a)
        elif pick == 6:
            lines.append("RANK %d" % rng2.randint(1, 4))
        else:
            lines.append("STATS")
    lines.append("UNDO 3")
    lines.append("STATE")
    lines.append("STATS")
    lines.append("QUIT")
    items.append(("20_stress_adversarial_churn", "stress", "Add/battle/undo churn across four kingdoms.", lines))

    items.append(("21_func_stats_median", "functional", "Even-count median, mean floor and strongest army.", block("""
ADD q1 One PLAIN 100 100 100 5
ADD q2 Two PLAIN 100 100 100 10
ADD q3 Three PLAIN 100 100 100 20
ADD q4 Four PLAIN 100 100 100 35
STATS
BUILD q3 BARRACKS 1
TICK 2
STATS
BATTLE q4 q1 30
STATS
STATE q1
QUIT
""")))

    items.append(("22_edge_history_overflow", "boundary", "History cap of 64 frames survives deep undo sweeps.", block("""
ADD h1 Deep PLAIN 2000 2000 2000 50
BUILD h1 FARM 1
BUILD h1 MINE 1
BUILD h1 MILL 1
BUILD h1 BARRACKS 1
TRAIN h1 INF 1
TRAIN h1 ARCH 1
TRAIN h1 CAV 1
TICK 1
BUILD h1 FARM 1
TRAIN h1 INF 2
TICK 2
UNDO 5
STATE h1
UNDO 60
STATE h1
STATS
QUIT
""")))

    return items


def main():
    os.makedirs(CASES, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    items = case_list()
    for cid, tag, desc, lines in items:
        in_path = os.path.join(CASES, cid + ".in")
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases_written", len(items))


if __name__ == "__main__":
    main()
