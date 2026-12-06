#!/usr/bin/env python3
"""Deterministic generator for the Survival Showdown semantic test suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
FLOAT_TOL = None


def add(cases, cid, tag, body, description):
    """Write one .in file and append its manifest entry."""
    text = body.strip("\n") + "\n" if body.strip() else body
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    cases.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def build_manual(cases):
    add(
        cases,
        "01_smoke_basic",
        "smoke",
        """
INIT 30 5 4 50
SPAWN alpha GRUNT 12 15 6 2
SPAWN bravo BRUTE 45 40 10 3
LIST ALL 0
STATS
""",
        "Initialize, spawn two units, list and summarize.",
    )
    add(
        cases,
        "02_smoke_workflow",
        "smoke",
        """
INIT 25 4 5 40
SPAWN s1 SWARM 6 8 3 1
SPAWN s2 GRUNT 14 12 4 2
SPAWN s3 ELITE 30 25 12 5
ATTACK s1 PISTOL
ATTACK s2 RIFLE
ATTACK s2 RIFLE
TICK 3
LIST ALL 0
STATS
UNDO
STATS
""",
        "Full loop: kills, ticks, listing, stats and one undo.",
    )
    add(
        cases,
        "03_func_kill_chain",
        "functional",
        """
INIT 40 20 5 80
SPAWN e1 GRUNT 7 10 4 1
SPAWN e2 SWARM 8 10 3 1
SPAWN e3 ELITE 10 10 2 1
SPAWN e4 BRUTE 80 40 4 1
ATTACK e1 PISTOL
ATTACK e2 PISTOL
ATTACK e3 PISTOL
ATTACK e4 RIFLE
ATTACK e4 RIFLE
ATTACK e4 RIFLE
STATS
""",
        "Combo damage scaling and score bonus chaining.",
    )
    add(
        cases,
        "04_func_shrink_sweep",
        "functional",
        """
INIT 12 2 3 30
SPAWN far SWARM 9 9 12 1
SPAWN near GRUNT 9 9 10 1
SPAWN fast ELITE 9 9 12 9
TICK 2
STATS
LIST ALL 0
TICK 2
STATS
""",
        "Zone shrink between interval boundaries and sweep removal.",
    )
    add(
        cases,
        "05_func_filter_kinds",
        "functional",
        """
INIT 50 10 2 60
SPAWN g1 GRUNT 20 10 5 1
SPAWN g2 GRUNT 25 10 9 1
SPAWN b1 BRUTE 60 30 7 2
SPAWN s1 SWARM 8 5 4 1
SPAWN e1 ELITE 35 25 11 3
LIST GRUNT 0
LIST BRUTE 1
LIST SWARM 5
LIST ELITE 0
LIST ALL 2
""",
        "Kind predicate filtering with limit truncation.",
    )
    add(
        cases,
        "06_func_ranking_ties",
        "functional",
        """
INIT 20 10 2 50
SPAWN t2 GRUNT 20 50 7 1
SPAWN t1 GRUNT 20 50 8 1
SPAWN t3 BRUTE 30 50 8 1
SPAWN t4 SWARM 20 60 6 1
LIST ALL 0
LIST ALL 3
STATS
""",
        "Multi-key ordering: bounty desc, hp desc, id asc.",
    )
    add(
        cases,
        "07_func_undo_stack",
        "functional",
        """
INIT 40 10 2 60
SPAWN u1 GRUNT 10 10 5 1
SPAWN u2 GRUNT 10 10 5 1
SPAWN u3 GRUNT 10 10 5 1
SPAWN u4 GRUNT 10 10 5 1
SPAWN u5 GRUNT 10 10 5 1
SPAWN u6 GRUNT 10 10 5 1
LIST ALL 0
UNDO
UNDO
UNDO
LIST ALL 0
STATS
UNDO
UNDO
UNDO
UNDO
STATS
""",
        "Repeated rollback of spawn mutations down to the empty roster.",
    )
    add(
        cases,
        "08_func_tick_death",
        "functional",
        """
INIT 40 1000 1 20
SPAWN b1 BRUTE 20 30 1 10
TICK 5
TICK 1
ATTACK b1 PISTOL
STATS
LIST ALL 0
""",
        "Contact damage kills the player and DEAD guards engage.",
    )
    add(
        cases,
        "09_func_cross_command_state",
        "functional",
        """
INIT 15 3 2 60
SPAWN x1 GRUNT 20 10 5 1
SPAWN x2 ELITE 40 35 4 2
ATTACK x1 RIFLE
LIST ALL 0
TICK 3
STATS
UNDO
STATS
UNDO
STATS
UNDO
STATS
""",
        "Undo rewinds tick, attack and spawn in reverse order.",
    )
    add(
        cases,
        "10_func_ammo_economy",
        "functional",
        """
INIT 40 10 2 30
SPAWN a1 BRUTE 200 50 3 1
ATTACK a1 CANNON
ATTACK a1 CANNON
ATTACK a1 CANNON
ATTACK a1 RIFLE
ATTACK a1 PISTOL
TICK 2
ATTACK a1 CANNON
STATS
""",
        "Ammo depletion, ERR AMMO recovery and tick regeneration.",
    )


def build_boundary(cases):
    add(cases, "11_edge_empty", "boundary", "   \n\n\t\n\n", "Whitespace-only stdin produces no output.")
    add(
        cases,
        "12_edge_thresholds",
        "boundary",
        """
INIT 1 1 1000 10
SPAWN a GRUNT 1 0 1 1
TICK 1
ATTACK a PISTOL
LIST ALL 0
STATS
INIT 2 1 1 10
SPAWN b SWARM 5 5 1 1
SPAWN c SWARM 5 5 2 1
LIST ALL 1
LIST ALL 0
TICK 1001
TICK 0
INIT 0 1 1 10
""",
        "Exact radius, interval, hp and limit boundaries.",
    )
    add(
        cases,
        "13_edge_zero_neg_extremes",
        "boundary",
        """
INIT +30 4 2 50
SPAWN neg GRUNT 1 0 5 10
ATTACK neg PISTOL
STATS
SPAWN zero GRUNT 0 5 5 1
SPAWN huge BRUTE 10001 5 5 1
SPAWN far SWARM 5 5 31 1
SPAWN fast SWARM 5 5 5 11
SPAWN bad@id SWARM 5 5 5 1
INIT -30 4 2 50
INIT 30 0 2 50
SPAWN ok GRUNT 5 -1 5 1
""",
        "Signed and extreme numeric tokens with zero bounty kills.",
    )
    add(
        cases,
        "14_edge_single_and_ties",
        "boundary",
        """
INIT 10 4 2 25
SPAWN solo GRUNT 9 7 4 1
STATS
LIST ALL 0
ATTACK solo RIFLE
STATS
INIT 10 2 2 25
SPAWN k1 SWARM 5 20 3 1
SPAWN k2 SWARM 5 20 3 1
SPAWN k3 SWARM 7 20 3 1
LIST ALL 0
STATS
""",
        "Single-entity statistics and equal-key tie ordering.",
    )


def build_control(cases):
    add(
        cases,
        "15_cf_early_exits",
        "control_flow",
        """
STATS
LIST ALL 0
ATTACK ghost PISTOL
UNDO
SPAWN early GRUNT 5 5 2 1
INIT 20 3 2 30
SPAWN q1 GRUNT 10 10 4 1
ATTACK q1 PISTOL
QUIT
SPAWN ignored GRUNT 9 9 9 1
STATS
""",
        "Guard clauses before INIT, empty undo and QUIT short-circuit.",
    )
    add(
        cases,
        "16_cf_loop_continue_break",
        "control_flow",
        """
INIT 50 4 6 60
SPAWN c1 SWARM 4 5 1 3
SPAWN c2 GRUNT 30 10 20 1
SPAWN c3 BRUTE 200 80 30 2
SPAWN c4 ELITE 9 15 2 1
TICK 3
TICK 2
STATS
TICK 60
TICK 1
STATS
""",
        "Mixed per-tick bites, periodic shrink and death loop break.",
    )


def build_errors(cases):
    add(
        cases,
        "17_err_syntax_args",
        "error_handling",
        """
INIT 20
INIT 20 3 2
INIT 20 3 2 40 extra
INIT x 3 2 40
INIT 20 3 2 40
SPAWN
SPAWN i1 GRUNT 10 5 5
SPAWN i1 GRUNT 10 5 5 1 9
SPAWN i2 dragon 10 5 5 1
SPAWN i3 GRUNT ten 5 5 1
SPAWN i4 GRUNT 10 5 5 1
SPAWN i4 GRUNT 10 5 5 1
ATTACK i4
ATTACK i4 blaster
LIST
LIST ALL
LIST ALL 1001
LIST aliens 0
STATS now
stats
INIT 20 3 2 40
SPAWN ok GRUNT 5 5 5 1
QUIT
""",
        "Arity, type, kind and command-name syntax errors with recovery.",
    )
    add(
        cases,
        "18_err_domain_recovery",
        "error_handling",
        """
INIT 30 5 3 40
SPAWN d1 GRUNT 10 10 5 1
SPAWN d2 BRUTE 100 50 25 1
ATTACK d1 PISTOL
ATTACK ghost PISTOL
ATTACK d2 PISTOL
LIST ALL 0
SPAWN d1 SWARM 5 5 3 1
SPAWN far SWARM 5 5 31 1
INIT 6 100 1 40
ATTACK d1 PISTOL
SPAWN g1 GRUNT 500 5 1 1
ATTACK g1 CANNON
ATTACK g1 CANNON
ATTACK g1 CANNON
ATTACK g1 CANNON
TICK 1
ATTACK g1 PISTOL
TICK 20
INIT 10 2 1 20
SPAWN r1 SWARM 3 3 1 1
TICK 1
LIST ALL 0
STATS
""",
        "Range, duplicate, capacity-free domain errors then valid recovery.",
    )


def stress_scale():
    rng = random.Random(2026)
    kinds = ["GRUNT", "SWARM", "BRUTE", "ELITE"]
    lines = ["INIT 80 9 5 9000"]
    ids = []
    for index in range(1, 101):
        eid = "e%03d" % index
        kind = kinds[rng.randrange(0, len(kinds))]
        hp = [8, 12, 18, 25, 40, 60, 90][rng.randrange(0, 7)]
        bounty = rng.randrange(0, 121)
        dist = rng.randrange(1, 81)
        speed = rng.randrange(1, 5)
        lines.append("SPAWN %s %s %d %d %d %d" % (eid, kind, hp, bounty, dist, speed))
        ids.append(eid)
    weapons = ["PISTOL", "RIFLE", "CANNON"]
    while len(lines) < 730:
        roll = rng.randrange(0, 100)
        if roll < 38:
            lines.append("ATTACK %s %s" % (ids[rng.randrange(0, len(ids))], weapons[rng.randrange(0, 3)]))
        elif roll < 61:
            lines.append("TICK %d" % rng.randrange(1, 9))
        elif roll < 74:
            lines.append("LIST %s %d" % (rng.choice(["ALL", "GRUNT", "SWARM", "BRUTE", "ELITE"]), rng.choice([0, 1, 3, 5, 10])))
        elif roll < 88:
            lines.append("UNDO")
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines)


def stress_churn():
    rng = random.Random(2026)
    kinds = ["GRUNT", "SWARM", "BRUTE", "ELITE"]
    lines = ["INIT 40 6 4 400"]
    ids = []
    counter = 0
    while len(lines) < 620:
        roll = rng.randrange(0, 100)
        if roll < 34:
            counter += 1
            eid = "c%04d" % counter
            lines.append(
                "SPAWN %s %s %d %d %d %d"
                % (eid, kinds[rng.randrange(0, 4)], rng.randrange(1, 120), rng.randrange(0, 80), rng.randrange(1, 41), rng.randrange(1, 6))
            )
            ids.append(eid)
        elif roll < 61 and len(ids) > 0:
            lines.append("ATTACK %s %s" % (ids[rng.randrange(0, len(ids))], rng.choice(["PISTOL", "RIFLE", "CANNON"])))
        elif roll < 79:
            lines.append("TICK %d" % rng.randrange(1, 7))
        elif roll < 91:
            lines.append("UNDO")
        else:
            lines.append("LIST %s %d" % (rng.choice(["ALL", "GRUNT", "BRUTE"]), rng.choice([0, 2, 4])))
    lines.append("STATS")
    return "\n".join(lines)


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = []
    build_manual(cases)
    build_boundary(cases)
    build_control(cases)
    build_errors(cases)
    add(cases, "19_stress_scale", "stress", stress_scale(), "Seven-hundred-plus mixed scale commands.")
    add(cases, "20_stress_adversarial_churn", "stress", stress_churn(), "Interleaved spawn/attack/tick/undo churn.")
    manifest = {
        "schema_version": "2.0",
        "task_id": "p270_survival_showdown",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
