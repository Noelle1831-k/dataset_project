#!/usr/bin/env python3
"""Deterministic semantic-preservation case generator for Alien Invasion."""

import json
import random
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)

CASES_DATA = []


def add(case_id, tag, text, description):
    CASES_DATA.append({
        "id": case_id,
        "tag": tag,
        "text": text.strip("\n") + "\n",
        "description": description,
    })


def make_stress_scale():
    rng = random.Random(2026)
    lines = ["INIT 6000 240 32"]
    active = []
    ident = 0
    while len(lines) < 620:
        roll = rng.randrange(100)
        if roll < 42 or len(active) < 3:
            if len(active) < 32:
                name = "u%d" % ident
                ident += 1
                lane = rng.randrange(8)
                distance = rng.randint(3, 100)
                hp = rng.randint(5, 220)
                threat = rng.randint(1, 100)
                lines.append("DEPLOY %s %d %d %d %d" %
                             (name, lane, distance, hp, threat))
                active.append(name)
            else:
                lines.append("QUERY TOP %d" % rng.randint(1, 12))
        elif roll < 70 and active:
            target = rng.choice(active)
            power = rng.randint(1, 300)
            lines.append("FIRE %s %d" % (target, power))
            if rng.randrange(3) == 0 and target in active:
                active.remove(target)
        elif roll < 82:
            lines.append("ADVANCE %d" % rng.randint(1, 5))
        elif roll < 90 and active:
            lines.append("UNDO")
        elif roll < 96:
            mode = rng.randrange(4)
            if mode == 0:
                lines.append("QUERY ALL")
            elif mode == 1:
                lines.append("QUERY LANE %d" % rng.randrange(8))
            elif mode == 2:
                low = rng.randint(0, 60)
                high = rng.randint(40, 100)
                if low > high:
                    low, high = high, low
                lines.append("QUERY RANGE %d %d" % (low, high))
            else:
                lines.append("QUERY TOP %d" % rng.randint(1, 10))
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines)


def make_stress_churn():
    rng = random.Random(2026)
    lines = ["INIT 800 60 8"]
    known = []
    unique = 0
    while len(lines) < 700:
        roll = rng.randrange(100)
        if roll < 34:
            if len(known) < 8 and rng.randrange(4) != 0:
                name = "x%d" % unique
                unique += 1
                lines.append("DEPLOY %s %d %d %d %d" % (
                    name, rng.randrange(8), rng.randint(1, 70),
                    rng.randint(1, 120), rng.randint(1, 100)))
                known.append(name)
            else:
                target = rng.choice(known) if known else "ghost"
                lines.append("DEPLOY %s 0 5 3 9" % target)
        elif roll < 64 and known:
            target = rng.choice(known)
            lines.append("FIRE %s %d" % (target, rng.randint(1, 180)))
            if rng.randrange(4) == 0 and target in known:
                known.remove(target)
        elif roll < 74:
            lines.append("ADVANCE %d" % rng.randint(1, 4))
        elif roll < 84:
            lines.append("UNDO")
        elif roll < 91:
            lines.append("QUERY %s" % rng.choice(
                ["ALL", "TOP 3", "LANE 2", "RANGE 10 60", "ID x0"]))
        elif roll < 96:
            lines.append("STATS")
        else:
            lines.append(rng.choice(
                ["FIRE ghost 5", "DEPLOY ! 0 1 1 1", "QUERY TOP 0",
                 "ADVANCE 0", "UNDO extra", "HELLO"]))
    lines.append("QUIT")
    return "\n".join(lines)


add("01_smoke_basic", "smoke", """
INIT 100 10 5
DEPLOY A1 0 50 20 30
QUERY ALL
STATS
QUIT
""", "Basic initialization, deployment and inspection.")

add("02_smoke_workflow", "smoke", """
INIT 60 4 6
DEPLOY scout 2 40 10 20
FIRE scout 4
FIRE scout 8
ADVANCE 2
STATS
QUIT
""", "Short fire-and-advance workflow.")

add("03_func_deploy_query", "functional", """
INIT 120 8 6
DEPLOY alpha 0 80 30 20
DEPLOY beta 3 40 50 60
DEPLOY gamma 0 15 10 90
QUERY ALL
QUERY LANE 0
QUERY RANGE 20 50
QUERY ID beta
QUERY ID missing
STATS
""", "Deployment plus all-side filter modes.")

add("04_func_fire_score", "functional", """
INIT 50 3 4
DEPLOY A1 1 20 30 40
FIRE A1 10
FIRE A1 25
FIRE A1 5
STATS
QUERY ID A1
FIRE ghost 1
""", "Damage, overkill, scoring and missing-target paths.")

add("05_func_advance", "functional", """
INIT 80 4 6
DEPLOY crawler 0 12 40 25
DEPLOY brute 1 30 100 80
ADVANCE 3
STATS
QUERY ALL
ADVANCE 3
STATS
""", "Multi-tick movement, breach damage and defeat.")

add("06_func_undo_chain", "functional", """
INIT 90 6 4
DEPLOY A 0 30 50 30
FIRE A 10
DEPLOY B 1 60 20 50
ADVANCE 10
UNDO
STATS
UNDO
STATS
UNDO
UNDO
UNDO
STATS
""", "Deep undo chain restoring energy, aliens and counters.")

add("07_func_ranking", "functional", """
INIT 200 10 10
DEPLOY zeta 2 70 40 60
DEPLOY alpha 1 70 40 60
DEPLOY kappa 0 30 40 90
DEPLOY beta 2 50 40 60
QUERY TOP 3
QUERY ALL
QUERY RANGE 50 70
QUERY LANE 2
QUERY TOP 10
""", "Multi-key TOP ranking, tie-breaks and scans.")

add("08_func_stats", "functional", """
INIT 300 12 8
DEPLOY a 0 10 10 10
DEPLOY b 1 20 10 20
DEPLOY c 2 35 10 30
DEPLOY d 3 90 10 40
STATS
FIRE a 10
STATS
ADVANCE 2
STATS
""", "Integer mean and median aggregation across mutations.")

add("09_func_wave_capacity", "functional", """
INIT 10 2 3
DEPLOY a 0 5 100 40
DEPLOY b 1 6 100 50
DEPLOY c 2 7 100 60
DEPLOY d 3 8 100 70
FIRE a 5
FIRE a 5
ADVANCE 2
STATS
UNDO
UNDO
STATS
""", "Capacity rejection, partial damage and wave breach.")

add("10_func_cross_state", "functional", """
INIT 30 5 2
DEPLOY A 0 10 20 10
DEPLOY B 1 20 20 90
DEPLOY C 2 30 20 10
FIRE A 5
FIRE A 5
FIRE A 10
FIRE B 1
UNDO
QUERY ALL
UNDO
FIRE A 10
STATS
""", "Cross-command state restoration with a two-slot defense.")

add("11_edge_empty", "boundary", """
     
\t
""", "Whitespace-only stdin produces no output and exits zero.")

add("12_edge_thresholds", "boundary", """
INIT 2000 5 3
DEPLOY z 7 1 1 100
DEPLOY a 0 100 20 19
DEPLOY m 3 21 20 20
QUERY TOP 3
FIRE z 1
FIRE a 1000
FIRE a 20
QUERY RANGE 21 21
QUERY RANGE 0 0
QUERY RANGE 10 5
ADVANCE 1
STATS
""", "Exact range, id, power, distance and capacity boundaries.")

add("13_edge_zero_extremes", "boundary", """
INIT 0 0 2
DEPLOY A 0 100 500 1
QUERY ALL
STATS
FIRE A 1
ADVANCE 10
STATS
UNDO
STATS
INIT 10000 2 50
DEPLOY boss 7 1 500 100
FIRE boss 500
ADVANCE 10
STATS
DEPLOY late 0 5 1 1
UNDO
STATS
""", "Zero resources, maximum bounds and defeat recovery.")

add("14_edge_single_ties", "boundary", """
INIT 50 5 10
DEPLOY solo 4 50 10 40
QUERY ALL
QUERY TOP 1
QUERY TOP 5
STATS
DEPLOY one 0 20 10 50
DEPLOY two 0 20 10 50
QUERY TOP 2
QUERY TOP 3
FIRE solo 9
STATS
""", "Single-entity medians and identical threat tie-breaks.")

add("15_cf_early_exits", "control_flow", """
INIT 20 2 3

QUERY ALL
QUIT
STATS
BOGUS
""", "QUIT stops the stream before later commands execute.")

add("16_cf_loop_break", "control_flow", """
INIT 100 4 6
DEPLOY a 0 5 40 20
DEPLOY b 1 6 40 40
DEPLOY c 2 7 40 60
DEPLOY d 3 8 40 80
ADVANCE 2
STATS
QUERY RANGE 1 100
ADVANCE 1
STATS
QUERY ID b
""", "Tick loop breaks on defeat and rejected later mutation.")

add("17_err_syntax_args", "error_handling", """
BOGUS
INIT 1 2
INIT 1 2 3 4
INIT 100 5 3
DEPLOY
DEPLOY bad! 0 10 10 10
DEPLOY ok 8 10 10 10
DEPLOY ok2 0 0 10 10
DEPLOY ok2 0 10 501 10
FIRE A
FIRE A abc
FIRE A 0
QUERY
QUERY ZZZ
QUERY TOP 0
QUERY RANGE 10 5
QUERY LANE -1
UNDO now
STATS now
QUIT now
""", "Malformed syntax and every argument validation family.")

add("18_err_domain_recovery", "error_handling", """
INIT 5 1 1
DEPLOY A 0 50 10 20
FIRE A 6
FIRE A 5
FIRE A 1
UNDO
STATS
DEPLOY B 1 70 10 30
DEPLOY C 2 80 10 40
DEPLOY A 0 10 10 10
QUERY ALL
FIRE B 999
UNDO
FIRE A 5
FIRE A 5
UNDO
FIRE A 5
DEPLOY B 1 70 10 30
FIRE B 5
STATS
""", "Domain errors followed by valid recovery transitions.")

add("19_stress_scale", "stress", make_stress_scale(),
    "620+ deterministic commands at full population.")

add("20_stress_adversarial_churn", "stress", make_stress_churn(),
    "700 interleaved mutations, undos, queries and invalid probes.")

MANIFEST_CASES = []


def main():
    if CASES.exists():
        shutil.rmtree(CASES)
    CASES.mkdir(parents=True)
    for item in CASES_DATA:
        in_name = item["id"] + ".in"
        (CASES / in_name).write_text(item["text"], encoding="utf-8")
        MANIFEST_CASES.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p331_alien_invasion",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST_CASES,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(MANIFEST_CASES))


if __name__ == "__main__":
    main()
