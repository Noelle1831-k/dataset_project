#!/usr/bin/env python3
"""Deterministic case generator for the Gunner Strike protocol suite."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)
MANIFEST = []


def add(case_id, tag, lines, description):
    """Write one stdin case and register its manifest entry."""
    body = "\n".join(lines) + "\n"
    path = CASES / f"{case_id}.in"
    path.write_text(body, encoding="utf-8")
    MANIFEST.append({
        "id": case_id, "tag": tag, "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


def init(level=1, hp=100, ammo=100, score=500):
    """Canonical INIT line for readable fixtures."""
    return f"INIT level={level} hp={hp} ammo={ammo} score={score}"


add("01_smoke_basic", "smoke", [
    init(2, 120, 40, 100), "QUERY filter=alive sort=id", "REPORT", "EXIT",
], "Initialize level 2, list enemies and report counters.")

add("02_smoke_workflow", "smoke", [
    init(4, 150, 30, 600), "MOVE dir=east steps=2", "ENGAGE target=2 weapon=rifle",
    "UPGRADE ability=damage", "REPORT", "ROLLBACK", "REPORT", "QUIT",
], "Move, engage, upgrade, report and undo a complete opening turn.")

add("03_func_move_bounds", "functional", [
    init(3), "MOVE dir=north steps=3", "MOVE dir=east steps=2", "MOVE dir=west steps=3",
    "MOVE dir=south steps=3", "MOVE dir=north steps=1", "QUERY sort=id limit=2",
    "REPORT", "EXIT",
], "Exercise arena clamping in all four directions and move counters.")

add("04_func_engage_weapons", "functional", [
    init(2, 100, 40, 0), "ENGAGE target=1 weapon=rifle", "ENGAGE target=1 weapon=rifle",
    "ENGAGE target=1 weapon=rifle", "ENGAGE target=1 weapon=rifle",
    "ENGAGE target=2 weapon=pistol", "ENGAGE target=3 weapon=cannon",
    "QUERY filter=dead", "REPORT", "EXIT",
], "Compare rifle, pistol and cannon damage, ammo and bounty paths.")

add("05_func_upgrade_tracks", "functional", [
    init(3, 200, 20, 1000), "UPGRADE ability=damage", "UPGRADE ability=damage",
    "UPGRADE ability=armor", "UPGRADE ability=armor", "UPGRADE ability=magazine",
    "UPGRADE ability=magazine", "UPGRADE ability=magazine", "QUERY sort=id limit=1",
    "REPORT", "EXIT",
], "Raise all three upgrade tracks and expose escalating integer prices.")

add("06_func_rollback_chain", "functional", [
    init(1, 100, 20, 200), "MOVE dir=east", "ENGAGE target=1 weapon=rifle",
    "UPGRADE ability=armor", "ROLLBACK", "ROLLBACK", "ROLLBACK", "ROLLBACK",
    "REPORT", "EXIT",
], "Pop a three-deep snapshot stack, then report the empty-history error.")

add("07_func_query_filter_sort", "functional", [
    init(5, 200, 100, 100), "QUERY filter=boss", "QUERY filter=elite sort=hp order=desc limit=2",
    "ENGAGE target=2 weapon=rifle", "ENGAGE target=2 weapon=rifle", "QUERY filter=dead",
    "QUERY sort=bounty order=desc limit=3", "QUERY filter=grunt sort=id order=desc",
    "EXIT",
], "Cover every filter family plus ascending, descending and top-K sorts.")

add("08_func_report_metrics", "functional", [
    init(4, 180, 80, 300), "ENGAGE target=1 weapon=rifle", "ENGAGE target=1 weapon=rifle",
    "ENGAGE target=2 weapon=cannon", "ENGAGE target=2 weapon=cannon",
    "ENGAGE target=3 weapon=rifle", "ENGAGE target=3 weapon=rifle", "REPORT",
    "QUERY filter=dead sort=hp", "EXIT",
], "Kill the level roster and check mean, median, percentile and bounty rollups.")

add("09_func_cross_state", "functional", [
    init(2, 130, 60, 400), "MOVE dir=south steps=2", "ENGAGE target=1 weapon=cannon",
    "UPGRADE ability=magazine", "QUERY filter=alive sort=hp order=desc limit=1",
    "ROLLBACK", "QUERY filter=alive sort=hp order=desc limit=1", "REPORT",
    "ROLLBACK", "REPORT", "EXIT",
], "Interleave movement, combat, upgrade, query and rollback state transitions.")

add("10_func_level_boss", "functional", [
    init(5, 300, 999, 999999), "ENGAGE target=4 weapon=cannon", "ENGAGE target=4 weapon=cannon",
    "ENGAGE target=4 weapon=cannon", "ENGAGE target=4 weapon=cannon",
    "ENGAGE target=4 weapon=cannon", "QUERY filter=boss sort=hp", "REPORT",
    "UPGRADE ability=damage", "EXIT",
], "Defeat the level-five boss with exact cannon ammunition accounting.")

add("11_edge_empty", "boundary", [
    "", "   ", "# empty roster comment", "QUERY", "REPORT", "", "EXIT", "",
], "Blank and comment lines are ignored; query and report fail before INIT.")

add("12_edge_thresholds", "boundary", [
    init(1, 100, 5, 49), "UPGRADE ability=damage", "ENGAGE target=1 weapon=rifle",
    "ENGAGE target=1 weapon=rifle", "ENGAGE target=1 weapon=cannon", "UPGRADE ability=damage",
    "MOVE dir=east steps=3", "ROLLBACK", "REPORT", "EXIT",
], "Sweep exact score, damage, ammo-cost and movement-step thresholds.")

add("13_edge_zero_neg_extremes", "boundary", [
    "INIT level=20 hp=500 ammo=1 score=0", "MOVE dir=north steps=3", "MOVE dir=north steps=3",
    "MOVE dir=north steps=3", "MOVE dir=west steps=3", "ENGAGE target=1 weapon=cannon",
    "ENGAGE target=5 weapon=pistol", "QUERY limit=0", "REPORT", "EXIT",
], "Drive maximum level and bounds while using the minimum ammo budget.")

add("14_edge_single_and_ties", "boundary", [
    init(1, 10, 1, 0), "QUERY sort=hp order=desc limit=1", "QUERY sort=bounty order=desc limit=2",
    "ENGAGE target=2 weapon=pistol", "QUERY filter=alive sort=hp limit=1",
    "ROLLBACK", "ROLLBACK", "QUERY filter=all sort=id", "EXIT",
], "Equal-stat tie breaking, limit one, single ammo and a lone rollback point.")

add("15_cf_early_exits", "control_flow", [
    init(1, 50, 10, 0), "MOVE dir=east", "ROLLBACK", "EXIT", "BOGUS", "ENGAGE target=9 weapon=rifle",
], "EXIT short-circuits the loop so trailing invalid commands never execute.")

add("16_cf_loop_continue_break", "control_flow", [
    "", init(2, 90, 30, 100), "", "QUERY limit=0", "MOVE dir=east",
    "", "QUERY filter=alive sort=hp", "ROLLBACK", "", "REPORT", "EXIT", "MOVE dir=north",
], "Ignore blanks between alternating query and mutate branches before exit.")

add("17_err_syntax_args", "error_handling", [
    "BOGUS arg=1", "INIT level=x hp=abc ammo=1 score=0", "MOVE dir=north steps=4",
    "MOVE dir=north extra=1", "ENGAGE target=1", "HELLO", "REPORT extra=1",
    init(1, 80, 9, 0), "MOVE north", "MOVE dir=east", "QUERY sort=id", "EXIT bad=1",
], "Malformed commands report errors, then a valid INIT and move recover the run.")

add("18_err_domain_recovery", "error_handling", [
    init(1, 100, 3, 10), "ENGAGE target=99 weapon=pistol", "ENGAGE target=1 weapon=cannon",
    "UPGRADE ability=damage", "ENGAGE target=1 weapon=rifle", "MOVE dir=north",
    "ROLLBACK", "ENGAGE target=2 weapon=rifle", "QUERY filter=alive", "REPORT", "EXIT",
], "Unknown id, insufficient ammo and low score errors are followed by recovery.")

scale = [init(12, 500, 999, 999999)]
for index in range(1, 581):
    branch = index % 10
    if branch == 0:
        scale.append(f"MOVE dir={RNG.choice(('north','south','east','west'))} steps={RNG.randint(1,3)}")
    elif branch == 1:
        scale.append(f"ENGAGE target={RNG.randint(1,5)} weapon={RNG.choice(('pistol','rifle','cannon'))}")
    elif branch == 2:
        scale.append(f"UPGRADE ability={RNG.choice(('damage','armor','magazine'))}")
    elif branch == 3:
        scale.append(f"QUERY filter={RNG.choice(('all','alive','dead','elite','boss','grunt'))} limit={RNG.randint(0,4)}")
    elif branch == 4:
        scale.append("REPORT")
    elif branch == 5:
        scale.append("ROLLBACK")
    elif branch == 6:
        scale.append(f"QUERY sort={RNG.choice(('id','hp','bounty'))} order={RNG.choice(('asc','desc'))} limit=5")
    elif branch == 7:
        scale.append(f"MOVE dir={RNG.choice(('north','south','east','west'))} steps={RNG.randint(1,3)}")
    elif branch == 8:
        scale.append(f"ENGAGE target={RNG.randint(1,5)} weapon={RNG.choice(('pistol','rifle','cannon'))}")
    else:
        scale.append("REPORT")
scale.append("EXIT")
add("19_stress_scale", "stress", scale, "Six hundred mixed commands stress query, combat and report throughput.")

churn = [init(10, 400, 500, 800000)]
for index in range(1, 641):
    branch = index % 12
    if branch in (0, 1):
        churn.append(f"MOVE dir={RNG.choice(('north','south','east','west'))} steps={RNG.randint(1,3)}")
    elif branch in (2, 3):
        churn.append(f"ENGAGE target={RNG.randint(1,5)} weapon={RNG.choice(('pistol','rifle','cannon'))}")
    elif branch == 4:
        churn.append(f"UPGRADE ability={RNG.choice(('damage','armor','magazine'))}")
    elif branch == 5:
        churn.append("ROLLBACK")
    elif branch == 6:
        churn.append(f"QUERY filter={RNG.choice(('all','alive','dead','elite','boss','grunt'))} sort={RNG.choice(('id','hp','bounty'))}")
    elif branch == 7:
        churn.append("REPORT")
    elif branch == 8:
        churn.append(f"ENGAGE target={RNG.randint(1,7)} weapon={RNG.choice(('pistol','rifle','cannon'))}")
    elif branch == 9:
        churn.append("ROLLBACK")
    elif branch == 10:
        churn.append(f"MOVE dir={RNG.choice(('north','south','east','west'))} steps=2")
    else:
        churn.append(f"QUERY filter={RNG.choice(('alive','dead'))} sort=bounty order=desc limit={RNG.randint(1,5)}")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", churn, "Seven hundred create, upgrade, undo and query cycles probe rollback churn.")

manifest = {
    "schema_version": "2.0", "task_id": "p426_gunner_strike",
    "default_timeout_ms": 2000, "float_tol": None, "cases": MANIFEST,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(MANIFEST)} cases")
