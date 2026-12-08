#!/usr/bin/env python3
"""Deterministic case generator for Battlefield Showdown (Model B)."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(7777)


def write_case(cases, case_id, tag, body, description):
    """Persist one input stream and its manifest descriptor."""
    os.makedirs(CASES, exist_ok=True)
    name = case_id + ".in"
    with open(os.path.join(CASES, name), "w", encoding="utf-8") as handle:
        handle.write(body.strip() + "\n")
    cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def unit(cid, team, weapon, tail=""):
    return "INIT unit=%s team=%s weapon=%s%s" % (cid, team, weapon, tail)


def build_stress_scale():
    """Create 24 combatants and 600 mixed deterministic actions."""
    lines = []
    for i in range(1, 25):
        weapon = ("RIFLE", "SMG", "SNIPER", "SHOTGUN")[i % 4]
        team = "ALPHA" if i % 2 else "BETA"
        hp = 150 + (i * 37) % 751
        armor = (i * 11) % 81
        lines.append(unit("U%02d" % i, team, weapon, " hp=%d armor=%d" % (hp, armor)))
    tactics = ("ASSAULT", "COVER", "FLANK")
    zones = ("ALPHA", "BRAVO", "CHARLIE")
    for i in range(600):
        kind = i % 10
        actor = "U%02d" % ((i * 7 + 3) % 24 + 1)
        if kind < 7:
            target = "U%02d" % ((i * 13 + 5) % 24 + 1)
            lines.append("ENGAGE attacker=%s target=%s tactic=%s" %
                         (actor, target, tactics[i % 3]))
        elif kind < 9:
            lines.append("SECURE unit=%s zone=%s" % (actor, zones[i % 3]))
        elif i % 2:
            lines.append("QUERY view=UNITS team=ALPHA limit=4 sort=HP order=DESC")
        else:
            lines.append("REPORT metric=KILLS limit=3")
    lines.append("QUERY view=STATE")
    lines.append("EXIT")
    return "\n".join(lines)


def build_churn():
    """Interleave creation, combat, objective pushes, undo and reads."""
    lines = []
    for i in range(1, 11):
        lines.append(unit("C%02d" % i, "ALPHA" if i % 2 else "BETA",
                          ("RIFLE", "SMG", "SNIPER", "SHOTGUN")[i % 4]))
    zones = ("ALPHA", "BRAVO", "CHARLIE")
    for i in range(180):
        actor = "C%02d" % (i % 10 + 1)
        target = "C%02d" % ((i * 3 + 1) % 10 + 1)
        phase = i % 12
        if phase == 0:
            lines.append("ROLLBACK steps=%d" % (i % 3 + 1))
        elif phase < 5:
            lines.append("ENGAGE attacker=%s target=%s tactic=%s" %
                         (actor, target, ("ASSAULT", "FLANK", "COVER")[i % 3]))
        elif phase < 8:
            lines.append("SECURE unit=%s zone=%s" % (actor, zones[i % 3]))
        elif phase == 8:
            lines.append("QUERY view=UNITS status=ACTIVE limit=3 sort=DAMAGE")
        elif phase == 9:
            lines.append("REPORT metric=DAMAGE limit=4")
        elif phase == 10:
            if i % 37 == 0:
                lines.append("INIT unit=N%02d team=BETA weapon=SMG" % ((i % 9) + 1))
            else:
                lines.append("QUERY view=TEAM team=BETA")
        else:
            lines.append("SECURE unit=%s zone=CHARLIE" % target)
    lines.append("QUERY view=STATE")
    lines.append("QUIT")
    return "\n".join(lines)


def main():
    cases = []
    write_case(cases, "01_smoke_basic", "smoke",
               """
INIT unit=RAPTOR team=ALPHA weapon=RIFLE
INIT unit=VIPER team=BETA weapon=SNIPER
ENGAGE attacker=RAPTOR target=VIPER
QUERY view=STATE
EXIT
""", "Two combatants and one basic attack")

    write_case(cases, "02_smoke_workflow", "smoke",
               """
INIT unit=RAVEN team=ALPHA weapon=SMG hp=400 armor=15
INIT unit=GHOST team=BETA weapon=SHOTGUN hp=350 armor=30
INIT unit=ONYX team=ALPHA weapon=SNIPER hp=250 armor=10
SECURE unit=RAVEN zone=BRAVO
ENGAGE attacker=GHOST target=ONYX tactic=COVER
QUERY view=ZONES
REPORT metric=HP limit=3
EXIT
""", "Objective push, skirmish and scoreboard")

    write_case(cases, "03_func_init_matrix", "functional",
               """
INIT unit=ALPHA1 team=ALPHA weapon=RIFLE
INIT unit=BETA1 team=BETA weapon=SMG hp=450 armor=5
INIT unit=ALPHA2 team=ALPHA weapon=SNIPER hp=800 armor=60
INIT unit=BETA2 team=BETA weapon=SHOTGUN hp=100 armor=80
QUERY view=UNITS sort=ID
QUERY view=TEAM team=ALPHA
QUERY view=ZONES
EXIT
""", "All weapons plus explicit hp and armor bounds")

    write_case(cases, "04_func_engage_tactics", "functional",
               """
INIT unit=A1 team=ALPHA weapon=RIFLE hp=300 armor=20
INIT unit=A2 team=ALPHA weapon=SNIPER hp=500 armor=40
INIT unit=B1 team=BETA weapon=SMG hp=300 armor=20
INIT unit=B2 team=BETA weapon=SHOTGUN hp=200 armor=0
ENGAGE attacker=A1 target=B1 tactic=ASSAULT
ENGAGE attacker=A2 target=B2 tactic=COVER
ENGAGE attacker=B1 target=A1 tactic=FLANK
ENGAGE attacker=A1 target=B1 tactic=FLANK
QUERY view=UNITS sort=DAMAGE order=DESC
QUERY view=STATE
EXIT
""", "Tactic multipliers and elimination bookkeeping")

    write_case(cases, "05_func_secure_control", "functional",
               """
INIT unit=CAP1 team=ALPHA weapon=RIFLE hp=300 armor=20
INIT unit=CAP2 team=BETA weapon=SMG hp=300 armor=20
SECURE unit=CAP1 zone=ALPHA
SECURE unit=CAP1 zone=ALPHA
SECURE unit=CAP1 zone=ALPHA
SECURE unit=CAP1 zone=ALPHA
QUERY view=ZONES
SECURE unit=CAP2 zone=ALPHA
SECURE unit=CAP2 zone=ALPHA
SECURE unit=CAP2 zone=ALPHA
SECURE unit=CAP2 zone=ALPHA
QUERY view=ZONES
SECURE unit=CAP2 zone=ALPHA
SECURE unit=CAP2 zone=ALPHA
QUERY view=STATE
EXIT
""", "Pressure threshold, holder and contested flip")

    write_case(cases, "06_func_query_filters", "functional",
               """
INIT unit=F01 team=ALPHA weapon=RIFLE hp=500 armor=10
INIT unit=F02 team=ALPHA weapon=SMG hp=250 armor=20
INIT unit=F03 team=BETA weapon=SNIPER hp=100 armor=40
INIT unit=F04 team=BETA weapon=SHOTGUN hp=700 armor=0
INIT unit=F05 team=ALPHA weapon=SMG hp=300 armor=60
ENGAGE attacker=F01 target=F03 tactic=ASSAULT
QUERY view=UNITS team=ALPHA
QUERY view=UNITS status=DOWN
QUERY view=UNITS weapon=SMG min_hp=260 limit=2 sort=HP order=DESC
QUERY view=UNITS team=BETA sort=DAMAGE order=DESC
EXIT
""", "Team, status, weapon and minimum-hp predicates")

    write_case(cases, "07_func_report_rank", "functional",
               """
INIT unit=R01 team=ALPHA weapon=RIFLE hp=300 armor=0
INIT unit=R02 team=BETA weapon=SMG hp=300 armor=0
INIT unit=R03 team=ALPHA weapon=SNIPER hp=300 armor=20
INIT unit=R04 team=BETA weapon=SHOTGUN hp=300 armor=10
ENGAGE attacker=R01 target=R02 tactic=ASSAULT
ENGAGE attacker=R03 target=R04 tactic=ASSAULT
ENGAGE attacker=R02 target=R01 tactic=FLANK
ENGAGE attacker=R04 target=R01 tactic=ASSAULT
REPORT metric=DAMAGE limit=3
REPORT metric=KILLS limit=2
REPORT metric=SCORE limit=4
EXIT
""", "Leaderboard metrics with deterministic ranking")

    write_case(cases, "08_func_rollback_chain", "functional",
               """
INIT unit=H1 team=ALPHA weapon=RIFLE
INIT unit=H2 team=BETA weapon=SNIPER
INIT unit=H3 team=ALPHA weapon=SMG
ENGAGE attacker=H1 target=H2
SECURE unit=H3 zone=CHARLIE
QUERY view=STATE
ROLLBACK steps=1
QUERY view=STATE
ROLLBACK steps=2
QUERY view=STATE
ROLLBACK steps=9
REPORT metric=HP limit=2
EXIT
""", "Single and chained snapshots plus an out-of-range rollback")

    write_case(cases, "09_func_sort_ties", "functional",
               """
INIT unit=T01 team=ALPHA weapon=RIFLE hp=300 armor=20
INIT unit=T02 team=BETA weapon=RIFLE hp=300 armor=20
INIT unit=T03 team=ALPHA weapon=RIFLE hp=300 armor=20
INIT unit=T04 team=BETA weapon=SMG hp=300 armor=20
INIT unit=T05 team=ALPHA weapon=SHOTGUN hp=300 armor=20
QUERY view=UNITS sort=ID order=DESC limit=3
QUERY view=UNITS sort=HP order=DESC limit=5
QUERY view=UNITS sort=ARMOR order=ASC limit=4
QUERY view=UNITS sort=KILLS order=DESC limit=2
EXIT
""", "Callsign tie-breaks across sort keys")

    write_case(cases, "10_func_cross_command", "functional",
               """
INIT unit=X1 team=ALPHA weapon=SNIPER hp=400 armor=15
INIT unit=X2 team=BETA weapon=SHOTGUN hp=250 armor=35
INIT unit=X3 team=ALPHA weapon=SMG hp=500 armor=5
INIT unit=X4 team=BETA weapon=RIFLE hp=180 armor=50
ENGAGE attacker=X1 target=X4 tactic=FLANK
SECURE unit=X3 zone=BRAVO
ENGAGE attacker=X2 target=X3 tactic=ASSAULT
QUERY view=UNITS status=ACTIVE sort=SCORE order=DESC
SECURE unit=X3 zone=BRAVO
REPORT metric=SCORE limit=4
ROLLBACK steps=3
QUERY view=UNITS
QUERY view=ZONES
EXIT
""", "Cross-command state, query and rollback interaction")

    write_case(cases, "11_edge_empty", "boundary",
               """

QUERY view=STATE
QUERY view=ZONES
QUERY view=UNITS
QUERY view=TEAM
REPORT metric=DAMAGE
EXIT
EXIT
""", "Empty repository reads and a trailing exit")

    write_case(cases, "12_edge_thresholds", "boundary",
               """
INIT unit=BND1 team=ALPHA weapon=RIFLE hp=100 armor=80
INIT unit=BND2 team=BETA weapon=SNIPER hp=100 armor=0
SECURE unit=BND1 zone=BRAVO
SECURE unit=BND1 zone=BRAVO
SECURE unit=BND1 zone=BRAVO
SECURE unit=BND1 zone=BRAVO
QUERY view=ZONES
ENGAGE attacker=BND2 target=BND1 tactic=ASSAULT
QUERY view=UNITS min_hp=100
QUERY view=UNITS min_hp=99
QUERY view=UNITS limit=1
EXIT
""", "Exact pressure, armor, hp and query limits")

    write_case(cases, "13_edge_zero_neg_extremes", "boundary",
               """
INIT unit=NEG1 team=ALPHA weapon=RIFLE hp=0 armor=0
INIT unit=NEG2 team=BETA weapon=SMG hp=-3 armor=20
INIT unit=ZERO team=ALPHA weapon=SMG hp=100 armor=0
INIT unit=EDGE team=BETA weapon=SNIPER hp=1000 armor=80
ENGAGE attacker=ZERO target=EDGE tactic=COVER
ROLLBACK steps=0
QUERY view=UNITS min_hp=0 sort=HP order=ASC
REPORT metric=HP limit=1
EXIT
""", "Zero and negative rejection followed by min/max combat")

    write_case(cases, "14_edge_single_and_ties", "boundary",
               """
INIT unit=SOLO team=ALPHA weapon=RIFLE
INIT unit=SOLO team=BETA weapon=SMG
ENGAGE attacker=SOLO target=SOLO
ENGAGE attacker=SOLO target=SOLO tactic=FLANK
SECURE unit=SOLO zone=ALPHA
QUERY view=UNITS limit=1
REPORT metric=DAMAGE limit=1
QUERY view=TEAM team=BETA
EXIT
""", "Duplicate id, self target and one-unit projections")

    write_case(cases, "15_cf_early_exits", "control_flow",
               """
INIT unit=E1 team=ALPHA weapon=SMG
ENGAGE attacker=E1 target=E1
EXIT trailing
INIT unit=E2 team=BETA weapon=RIFLE
QUERY view=STATE
""", "EXIT with an argument is rejected but still terminates")

    write_case(cases, "16_cf_loop_continue", "control_flow",
               """
INIT unit=L1 team=ALPHA weapon=RIFLE
NOPE unit=L1
INIT unit=L2 team=BETA weapon=SMG team=ALPHA
SECURE unit=L1 zone=DELTA
SECURE unit=L1 zone=ALPHA
INIT unit=L3 team=ALPHA weapon=SNIPER armor=81
ENGAGE attacker=L1 target=L2 tactic=INVALID
ENGAGE attacker=L1 target=L2
ENGAGE attacker=L2 target=L1
QUERY view=UNITS status=DOWN limit=4
REPORT metric=KILLS limit=3
QUIT
INIT unit=DEAD team=BETA weapon=SMG
""", "Interleaved rejects, recovery and QUIT short-circuit")

    write_case(cases, "17_err_syntax_args", "error_handling",
               """
INIT
INIT unit=R1 team=ALPHA weapon=LASER
INIT unit=R2 team=GAMMA weapon=RIFLE
INIT unit=R3 team=BETA weapon=SMG hp=abc
INIT unit=R4 team=BETA weapon=SMG hp=99
INIT unit=R5 team=BETA weapon=SMG armor=101
INIT unit=R6 team=BETA weapon=SMG junk
INIT unit=R7 team=BETA weapon=SMG armor=20 armor=30
ENGAGE attacker=R1
ENGAGE attacker=R1 target=R1 tactic=AMBUSH
SECURE unit=R1 zone=ZULU
ROLLBACK steps=-1
QUERY view=BAD
REPORT metric=SPEED
EXIT
""", "Malformed commands, enums, ranges and duplicate keys")

    write_case(cases, "18_err_domain_recovery", "error_handling",
               """
INIT unit=D1 team=ALPHA weapon=RIFLE
INIT unit=D2 team=BETA weapon=SNIPER
INIT unit=D3 team=ALPHA weapon=SHOTGUN
ENGAGE attacker=NOPE target=D1
ENGAGE attacker=D1 target=D2 tactic=FLANK
ENGAGE attacker=D1 target=D1
ENGAGE attacker=D1 target=D3
SECURE unit=DOWNED zone=ALPHA
ROLLBACK steps=7
ENGAGE attacker=D2 target=D1 tactic=ASSAULT
SECURE unit=D1 zone=BRAVO
QUERY view=STATE
ROLLBACK steps=2
QUERY view=STATE
INIT unit=D1 team=BETA weapon=SMG
EXIT
""", "Missing, self, same-team and range errors then recovery")

    write_case(cases, "19_stress_scale", "stress", build_stress_scale(),
               "Twenty-four units over six hundred mixed commands")

    write_case(cases, "20_stress_adversarial_churn", "stress", build_churn(),
               "Creation, combat, objectives, undo and reporting churn")

    write_case(cases, "21_func_filter_edges", "functional",
               """
INIT unit=Q1 team=ALPHA weapon=SMG hp=100 armor=0
INIT unit=Q2 team=ALPHA weapon=SMG hp=100 armor=0
INIT unit=Q3 team=BETA weapon=RIFLE hp=500 armor=50
INIT unit=Q4 team=BETA weapon=SNIPER hp=1000 armor=80
QUERY view=UNITS weapon=SMG sort=ID limit=10
QUERY view=UNITS min_hp=100 limit=2
QUERY view=UNITS team=BETA min_hp=1000
QUERY view=TEAM
REPORT metric=ARMOR limit=2
EXIT
""", "Filter combinations, limits and both team rollups")

    write_case(cases, "22_func_reserve_workflow", "functional",
               """
INIT unit=W1 team=ALPHA weapon=RIFLE hp=220 armor=25
INIT unit=W2 team=BETA weapon=SHOTGUN hp=180 armor=5
INIT unit=W3 team=ALPHA weapon=SNIPER hp=400 armor=0
INIT unit=W4 team=BETA weapon=SMG hp=600 armor=15
SECURE unit=W1 zone=CHARLIE
SECURE unit=W4 zone=CHARLIE
ENGAGE attacker=W3 target=W2 tactic=FLANK
ENGAGE attacker=W2 target=W3 tactic=COVER
QUERY view=ZONES
REPORT metric=DAMAGE limit=2
ROLLBACK steps=2
QUERY view=UNITS sort=HP
EXIT
""", "Objective contest, exchange and a two-step reserve undo")

    manifest = {
        "schema_version": "2.0",
        "task_id": "p379_battlefield_showdown",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
