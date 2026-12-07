"""Deterministic input generator for the Mystic Maze conformance suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
SEED = 7777
CASES = []


def add_case(case_id, tag, description, lines):
    path = os.path.join(CASE_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        for line in lines:
            handle.write(line + "\n")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", "register, move, fight, filter and score", [
    "REGISTER id=rowan hp=40 power=10 armor=3",
    "MOVE id=rowan dir=E steps=4",
    "ENGAGE id=rowan threat=12 kind=goblin",
    "FILTER kind=active min_score=0",
    "SCORE top=3",
    "EXIT",
])

add_case("02_smoke_workflow", "smoke", "two heroes with upgrade and rollback", [
    "REGISTER id=lyra hp=60 power=14 armor=4 cell=11",
    "REGISTER id=orin hp=45 power=9 armor=6 cell=88",
    "MOVE id=lyra dir=E steps=3",
    "MOVE id=orin dir=N steps=2",
    "ENGAGE id=lyra threat=18 kind=wraith",
    "ENGAGE id=orin threat=15 kind=golem",
    "UPGRADE id=lyra power=4 armor=2",
    "UPGRADE id=orin power=2 armor=0",
    "ROLLBACK steps=2",
    "FILTER kind=active min_score=0",
    "SCORE top=5",
    "EXIT",
])

add_case("03_func_register_dup", "functional", "registration validation, duplicates and id casing", [
    "REGISTER id=Rowan hp=30 power=9 armor=1",
    "REGISTER id=Rowan hp=99 power=50 armor=9",
    "REGISTER id=rowan hp=30 power=9 armor=1",
    "REGISTER id=bad-name hp=10 power=1 armor=0",
    "REGISTER id=x hp=0 power=1 armor=0",
    "REGISTER id=y hp=1000 power=1 armor=0",
    "REGISTER id=z hp=10 power=0 armor=0",
    "REGISTER id=w hp=10 power=1 armor=1000",
    "REGISTER id=v hp=10 power=1 armor=0 cell=99",
    "REGISTER id=u hp=10 power=1 armor=0 cell=100",
    "FILTER kind=all min_score=0",
    "EXIT",
])

add_case("04_func_movement_grid", "functional", "four directions, wall guards and cell arithmetic", [
    "REGISTER id=a hp=50 power=9 armor=2 cell=0",
    "MOVE id=a dir=N steps=1",
    "MOVE id=a dir=W steps=2",
    "MOVE id=a dir=S steps=9",
    "MOVE id=a dir=E steps=9",
    "MOVE id=a dir=e steps=4",
    "MOVE id=a dir=Q steps=1",
    "MOVE id=a dir=S steps=0",
    "MOVE id=a dir=S steps=10",
    "MOVE id=a dir=S",
    "MOVE id=a steps=2",
    "REGISTER id=b hp=30 power=4 armor=1 cell=55",
    "MOVE id=b dir=W steps=5",
    "MOVE id=b dir=N steps=5",
    "MOVE id=b dir=E steps=9",
    "MOVE id=b dir=S steps=9",
    "FILTER kind=active min_score=0",
    "EXIT",
])

add_case("05_func_engage_kinds", "functional", "threat kind multipliers, armor floor and fallen state", [
    "REGISTER id=gob hp=20 power=5 armor=0",
    "REGISTER id=wra hp=20 power=5 armor=0",
    "REGISTER id=gol hp=20 power=5 armor=0",
    "ENGAGE id=gob threat=7 kind=goblin",
    "ENGAGE id=wra threat=7 kind=wraith",
    "ENGAGE id=gol threat=7 kind=golem",
    "REGISTER id=tank hp=10 power=3 armor=100",
    "ENGAGE id=tank threat=5 kind=golem",
    "ENGAGE id=tank threat=9 kind=wraith",
    "ENGAGE id=tank threat=99 kind=golem",
    "REGISTER id=frag hp=3 power=1 armor=0",
    "ENGAGE id=frag threat=9 kind=golem",
    "ENGAGE id=frag threat=1 kind=goblin",
    "ENGAGE id=frag threat=1 kind=goblin",
    "FILTER kind=fallen min_score=0",
    "SCORE top=10",
    "EXIT",
])

add_case("06_func_upgrade_cost", "functional", "upgrade costs, zero deltas and score exhaustion", [
    "REGISTER id=u hp=50 power=10 armor=1",
    "ENGAGE id=u threat=10 kind=goblin",
    "UPGRADE id=u power=5 armor=0",
    "UPGRADE id=u power=0 armor=5",
    "UPGRADE id=u power=1 armor=1",
    "UPGRADE id=u power=0 armor=0",
    "UPGRADE id=u power=10 armor=10",
    "UPGRADE id=u power=10 armor=0",
    "UPGRADE id=u power=0 armor=1",
    "FILTER kind=active min_score=0",
    "EXIT",
])

add_case("07_func_filter_ordering", "functional", "filter predicates and score/kills/id ordering", [
    "REGISTER id=h1 hp=60 power=5 armor=0",
    "REGISTER id=h2 hp=60 power=5 armor=0",
    "REGISTER id=h3 hp=60 power=5 armor=0",
    "REGISTER id=h4 hp=60 power=5 armor=0",
    "ENGAGE id=h1 threat=5 kind=goblin",
    "ENGAGE id=h2 threat=5 kind=goblin",
    "ENGAGE id=h3 threat=5 kind=goblin",
    "ENGAGE id=h4 threat=5 kind=goblin",
    "ENGAGE id=h1 threat=5 kind=goblin",
    "ENGAGE id=h2 threat=5 kind=goblin",
    "ENGAGE id=h3 threat=5 kind=goblin",
    "ENGAGE id=h4 threat=5 kind=goblin",
    "ENGAGE id=h3 threat=2 kind=wraith",
    "REGISTER id=zero hp=10 power=1 armor=0",
    "REGISTER id=dead hp=1 power=1 armor=0",
    "ENGAGE id=dead threat=9 kind=golem",
    "FILTER kind=all min_score=0",
    "FILTER kind=active min_score=55",
    "FILTER kind=fallen min_score=0",
    "FILTER kind=all min_score=200",
    "EXIT",
])

add_case("08_func_score_topk", "functional", "leaderboard cut-offs and tie ordering", [
    "REGISTER id=r1 hp=40 power=7 armor=1",
    "REGISTER id=r2 hp=40 power=7 armor=1",
    "REGISTER id=r3 hp=40 power=8 armor=1",
    "REGISTER id=r4 hp=40 power=8 armor=1",
    "REGISTER id=r5 hp=40 power=9 armor=1",
    "ENGAGE id=r1 threat=9 kind=wraith",
    "ENGAGE id=r2 threat=9 kind=wraith",
    "ENGAGE id=r3 threat=9 kind=wraith",
    "ENGAGE id=r4 threat=9 kind=wraith",
    "ENGAGE id=r5 threat=9 kind=wraith",
    "SCORE top=1",
    "SCORE top=3",
    "SCORE top=10",
    "SCORE top=11",
    "EXIT",
])

add_case("09_func_rollback_chain", "functional", "nested rollback chains and history exhaustion", [
    "REGISTER id=k hp=20 power=5 armor=1",
    "MOVE id=k dir=S steps=4",
    "ENGAGE id=k threat=10 kind=goblin",
    "UPGRADE id=k power=2 armor=1",
    "ROLLBACK steps=1",
    "MOVE id=k dir=E steps=2",
    "ROLLBACK steps=2",
    "ROLLBACK steps=1",
    "ROLLBACK steps=20",
    "FILTER kind=all min_score=0",
    "EXIT",
])

add_case("10_func_cross_state", "functional", "interleaved heroes, combat and repeated queries", [
    "REGISTER id=a hp=80 power=12 armor=3",
    "REGISTER id=b hp=80 power=12 armor=3",
    "REGISTER id=c hp=80 power=12 armor=3",
    "MOVE id=a dir=E steps=2",
    "ENGAGE id=b threat=14 kind=wraith",
    "MOVE id=b dir=S steps=1",
    "ENGAGE id=c threat=14 kind=wraith",
    "UPGRADE id=c power=3 armor=0",
    "MOVE id=c dir=E steps=2",
    "ENGAGE id=a threat=6 kind=golem",
    "FILTER kind=active min_score=0",
    "SCORE top=2",
    "ROLLBACK steps=3",
    "FILTER kind=active min_score=0",
    "SCORE top=2",
    "EXIT",
])

add_case("11_edge_empty", "boundary", "blank input and empty-registry queries", [
    "",
    "   ",
    "FILTER kind=all min_score=0",
    "SCORE top=5",
    "ROLLBACK steps=1",
    "",
    "EXIT",
])

add_case("12_edge_thresholds", "boundary", "exact damage, cost and grid boundaries", [
    "REGISTER id=t1 hp=1 power=1 armor=0",
    "ENGAGE id=t1 threat=8 kind=golem",
    "REGISTER id=t2 hp=8 power=1 armor=8",
    "ENGAGE id=t2 threat=8 kind=goblin",
    "REGISTER id=t3 hp=1 power=1 armor=1",
    "ENGAGE id=t3 threat=1 kind=goblin",
    "REGISTER id=t4 hp=11 power=1 armor=0",
    "ENGAGE id=t4 threat=1 kind=goblin",
    "UPGRADE id=t4 power=3 armor=1",
    "REGISTER id=t5 hp=20 power=1 armor=0 cell=0",
    "MOVE id=t5 dir=S steps=9",
    "MOVE id=t5 dir=E steps=9",
    "MOVE id=t5 dir=S steps=1",
    "FILTER kind=all min_score=0",
    "SCORE top=10",
    "FILTER kind=all min_score=100000",
    "EXIT",
])

add_case("13_edge_zero_neg_extremes", "boundary", "zero, negative and maximum field values", [
    "REGISTER id=z0 hp=1 power=1 armor=0",
    "REGISTER id=z1 hp=999 power=999 armor=999",
    "REGISTER id=neg hp=-1 power=1 armor=0",
    "REGISTER id=neg2 hp=1 power=-1 armor=0",
    "MOVE id=z1 dir=N steps=9",
    "ENGAGE id=z0 threat=99 kind=golem",
    "ENGAGE id=z1 threat=0 kind=goblin",
    "ENGAGE id=z1 threat=99 kind=ghost",
    "UPGRADE id=z1 power=-1 armor=0",
    "FILTER kind=active min_score=0",
    "FILTER kind=all min_score=100000",
    "SCORE top=1",
    "EXIT",
])

add_case("14_edge_single_and_ties", "boundary", "single hero and fully tied multi-key ordering", [
    "REGISTER id=b hp=50 power=5 armor=1",
    "REGISTER id=a hp=50 power=5 armor=1",
    "REGISTER id=c hp=50 power=5 armor=1",
    "ENGAGE id=b threat=4 kind=goblin",
    "ENGAGE id=a threat=4 kind=goblin",
    "ENGAGE id=c threat=4 kind=goblin",
    "FILTER kind=all min_score=0",
    "SCORE top=10",
    "REGISTER id=solo hp=10 power=1 armor=0",
    "SCORE top=1",
    "FILTER kind=active min_score=44",
    "EXIT",
])

add_case("15_cf_early_exits", "control_flow", "EXIT stops the stream and trailing lines are ignored", [
    "REGISTER id=stay hp=10 power=1 armor=0",
    "SCORE top=1",
    "EXIT",
    "REGISTER id=gone hp=5 power=1 armor=0",
    "SCORE top=5",
    "FILTER kind=all min_score=0",
])

add_case("16_cf_loop_continue_break", "control_flow", "blank lines and failures do not break the loop", [
    "",
    "ENGAGE id=none threat=1 kind=goblin",
    "REGISTER id=p hp=12 power=2 armor=1",
    "junk",
    "   ",
    "MOVE id=p dir=N steps=1",
    "MOVE id=p dir=E steps=1",
    "FILTER kind=active min_score=0",
    "UPGRADE id=p power=1 armor=1",
    "FILTER kind=active min_score=0",
    "SCORE top=2",
    "QUIT",
    "SCORE top=7",
])

add_case("17_err_syntax_args", "error_handling", "missing, extra and malformed arguments", [
    "REGISTER id=a hp=10 power=1",
    "REGISTER id=a hp=10 power=1 armor=0 extra=9",
    "REGISTER id=a hp=10 power=1 armor",
    "MOVE id=a dir=N",
    "MOVE id=a dir=N steps=1 steps=2",
    "FILTER kind=all",
    "FILTER min_score=0",
    "SCORE",
    "SCORE top=3 extra=1",
    "ROLLBACK",
    "WARP id=a",
    "REGISTER id=a hp=10 power=1 armor=0",
    "register id=b hp=10 power=1 armor=0",
    "FILTER KIND=all MIN_SCORE=0",
    "SCORE top=2",
    "EXIT",
])

add_case("18_err_domain_recovery", "error_handling", "domain errors followed by successful recovery", [
    "MOVE id=ghost dir=N steps=1",
    "ENGAGE id=ghost threat=1 kind=goblin",
    "REGISTER id=a hp=2 power=1 armor=0",
    "REGISTER id=a hp=3 power=1 armor=0",
    "MOVE id=a dir=N steps=5",
    "ENGAGE id=a threat=9 kind=golem",
    "ENGAGE id=a threat=1 kind=goblin",
    "UPGRADE id=a power=5 armor=5",
    "ROLLBACK steps=1",
    "ROLLBACK steps=20",
    "FILTER kind=fallen min_score=0",
    "REGISTER id=b hp=20 power=2 armor=0",
    "ENGAGE id=b threat=4 kind=goblin",
    "MOVE id=b dir=S steps=2",
    "FILTER kind=active min_score=0",
    "SCORE top=3",
    "EXIT",
])


def stress_scale(rng):
    """Build a long deterministic crawl of routine commands."""
    lines = []
    cells = {}
    heroes = ["r%02d" % i for i in range(24)]
    for hero in heroes:
        hp = rng.randrange(300, 500)
        power = rng.randrange(5, 20)
        armor = rng.randrange(2, 9)
        cell = rng.choice([0, 10, 20, 30, 40, 50, 60, 70, 80, 90])
        cells[hero] = cell
        lines.append(f"REGISTER id={hero} hp={hp} power={power} armor={armor} cell={cell}")
    for tick in range(560):
        hero = heroes[tick % len(heroes)]
        room = cells[hero] % 10
        floor = cells[hero] // 10
        mode = rng.randrange(10)
        if mode < 4:
            if rng.randrange(2) == 0:
                if room < 9:
                    direction, room = "E", room + 1
                else:
                    direction, room = "W", room - 1
            else:
                if floor < 9:
                    direction, floor = "S", floor + 1
                else:
                    direction, floor = "N", floor - 1
            cells[hero] = floor * 10 + room
            lines.append(f"MOVE id={hero} dir={direction} steps=1")
        elif mode < 7:
            threat = rng.randrange(1, 10)
            kind = rng.choice(["goblin", "wraith", "golem"])
            lines.append(f"ENGAGE id={hero} threat={threat} kind={kind}")
        elif mode < 9:
            power = rng.randrange(0, 3)
            armor = rng.randrange(0, 2)
            lines.append(f"UPGRADE id={hero} power={power} armor={armor}")
        else:
            kind = rng.choice(["active", "all", "fallen"])
            minimum = rng.randrange(0, 400)
            lines.append(f"FILTER kind={kind} min_score={minimum}")
    lines.append("SCORE top=10")
    lines.append("EXIT")
    return lines


def stress_churn(rng):
    """Build adversarial create/update/rollback/query churn."""
    lines = []
    cells = {}
    heroes = ["c%02d" % i for i in range(36)]
    for hero in heroes:
        cells[hero] = 0
    for step in range(520):
        hero = heroes[rng.randrange(len(heroes))]
        roll = rng.randrange(100)
        if roll < 22:
            cell = rng.choice([0, 5, 10, 25, 60, 90])
            cells[hero] = cell
            lines.append(
                f"REGISTER id={hero} hp={rng.randrange(40, 120)} power={rng.randrange(4, 15)} "
                f"armor={rng.randrange(0, 6)} cell={cell}"
            )
        elif roll < 48:
            room = cells[hero] % 10
            floor = cells[hero] // 10
            if rng.randrange(2) == 0:
                direction = "E" if room < 9 else "W"
                room = room + 1 if direction == "E" else room - 1
            else:
                direction = "S" if floor < 9 else "N"
                floor = floor + 1 if direction == "S" else floor - 1
            cells[hero] = floor * 10 + room
            lines.append(f"MOVE id={hero} dir={direction} steps=1")
        elif roll < 70:
            lines.append(f"ENGAGE id={hero} threat={rng.randrange(1, 40)} kind={rng.choice(['goblin', 'wraith', 'golem'])}")
        elif roll < 82:
            lines.append(f"UPGRADE id={hero} power={rng.randrange(0, 4)} armor={rng.randrange(0, 3)}")
        elif roll < 92:
            lines.append(f"ROLLBACK steps={rng.randrange(1, 5)}")
        elif roll < 97:
            lines.append(f"FILTER kind={rng.choice(['active', 'all', 'fallen'])} min_score={rng.randrange(0, 700)}")
        else:
            lines.append(f"SCORE top={rng.randrange(1, 11)}")
    lines.append("FILTER kind=all min_score=0")
    lines.append("EXIT")
    return lines


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    rng = random.Random(SEED)
    add_case("19_stress_scale", "stress", "586-command routine crawl across 24 heroes", stress_scale(rng))
    add_case("20_stress_adversarial_churn", "stress", "interleaved churn with rollback cycles", stress_churn(rng))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p164_mystic_maze",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    path = os.path.join(BASE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
