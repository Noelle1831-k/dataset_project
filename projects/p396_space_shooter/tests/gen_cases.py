#!/usr/bin/env python3
"""Deterministic semantic-preservation case generator for p396_space_shooter."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p396_space_shooter"
REGISTRY = []


def add(cid, tag, description, lines):
    text = "\n".join(lines)
    if len(text) > 0:
        text += "\n"
    with open(os.path.join(CASES_DIR, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write(text)
    REGISTRY.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_cases():
    add("01_smoke_basic", "smoke", "Initialise a level, inspect the ship, list and summarise.",
        ["INIT 1", "STATE", "LIST ALL", "STATS", "QUIT"])
    add("02_smoke_workflow", "smoke", "Spawn, reposition, fire, upgrade and report.",
        ["INIT 2", "", "SPAWN A1 DRONE 3 4 25 9", "MOVE A1 5 -2",
         "FIRE 8 2 30", "UPGRADE WEAPON 1", "STATE", "LIST DRONE", "STATS", "QUIT"])


def functional_cases():
    add("03_func_fire_chain", "functional", "Repeated volleys wear down and destroy stacked targets.",
        ["INIT 2", "SPAWN P1 TURRET 6 6 60 20", "SPAWN P2 DRONE 6 6 18 7",
         "FIRE 6 6 5", "FIRE 6 6 12", "FIRE 6 6 400", "STATS", "LIST ALL"])
    add("04_func_kind_filters", "functional", "Kind predicates partition every listing and rank view.",
        ["INIT 5", "LIST DRONE", "LIST TURRET", "LIST BOSS", "LIST ALL", "RANK 4"])
    add("05_func_upgrade_each", "functional", "All three upgrade tracks, cost accounting and rejection.",
        ["INIT 2", "STATE", "UPGRADE WEAPON 2", "UPGRADE SHIELD 3",
         "UPGRADE ENGINE 1", "UPGRADE SHIELD 2", "STATE", "STATS"])
    add("06_func_undo_chain", "functional", "Nested undo replay walks the snapshot stack backwards.",
        ["INIT 3", "SPAWN B1 BOSS 9 -9 400 100", "MOVE B1 -4 3",
         "FIRE 5 -6 500", "UPGRADE WEAPON 2", "UNDO", "UNDO", "STATE",
         "LIST ALL", "UNDO", "STATS"])
    add("07_func_rank_tiebreak", "functional", "Threat ordering with bounty and identifier tie-breaks.",
        ["INIT 1", "SPAWN T7 TURRET 0 0 10 4", "SPAWN T3 TURRET 0 0 10 4",
         "SPAWN Z1 DRONE 0 0 30 1", "SPAWN A2 DRONE 0 0 20 5",
         "RANK 10", "RANK 2"])
    add("08_func_move_bounds", "functional", "Movement deltas, clamping guards and missing ids.",
        ["INIT 4", "SPAWN M1 DRONE 500 0 30 5", "MOVE M1 50 0", "MOVE M1 -50 0",
         "SPAWN M2 DRONE -500 0 30 5", "MOVE M2 -50 0", "MOVE M2 50 0",
         "MOVE M1 51 0", "MOVE NOPE 1 1", "STATE"])
    add("09_func_cross_state", "functional", "Damage, undo and queries share one coherent state.",
        ["INIT 2", "SPAWN C1 BOSS 0 0 90 40", "FIRE 0 0 10", "FIRE 0 0 10",
         "UNDO", "STATE", "STATS", "LIST BOSS"])
    add("10_func_stats_median", "functional", "Integer mean and median across odd and even fleets.",
        ["INIT 1", "FIRE -13 -10 5000", "FIRE 0 1 5000", "FIRE 13 12 5000",
         "FIRE 26 23 5000", "STATS", "SPAWN H1 DRONE 1 1 10 1",
         "SPAWN H2 DRONE 2 2 20 2", "SPAWN H3 DRONE 3 3 30 3", "STATS",
         "FIRE 3 3 5000", "STATS"])
    add("21_func_undo_limit", "functional", "History keeps exactly the newest 64 snapshots.",
        ["INIT 2"] + ["SPAWN U%d DRONE %d %d 12 3" % (i, i % 30, i % 30)
                      for i in range(1, 71)] + ["STATE", "UNDO", "UNDO", "UNDO",
                                                "STATE", "LIST ALL"])
    add("22_func_protocol_edges", "functional", "Blank lines, repeated init and signed literals.",
        ["", "INIT 1", "  ", "SPAWN S1 DRONE +4 -7 9 +0", "STATE",
         "INIT 7", "STATE", "LIST TURRET", "QUIT"])


def boundary_cases():
    add("11_edge_empty", "boundary", "Whitespace-only input terminates silently.",
        ["   ", "", "\t  ", ""])
    add("12_edge_thresholds", "boundary", "Exact inclusive and exclusive boundaries for every field.",
        ["INIT 0", "INIT 51", "INIT 50", "SPAWN X1 DRONE 500 500 10000 10000",
         "SPAWN X2 DRONE -500 -500 0 0", "SPAWN X3 DRONE 501 0 1 0",
         "SPAWN X4 DRONE 0 0 10001 0", "MOVE X1 50 0", "MOVE X2 -50 0",
         "MOVE X1 51 0", "FIRE -500 0 0", "FIRE -500 0 5000", "FIRE 0 0 5001",
         "UPGRADE WEAPON 0", "UPGRADE WEAPON 5", "RANK 0", "RANK 50", "RANK 51",
         "STATE", "STATS"])
    add("13_edge_zero_neg_extremes", "boundary", "Signed tokens, zero bounty and empty credit reserves.",
        ["INIT 1", "SPAWN N1 DRONE -9 -9 4 0", "SPAWN N2 TURRET -500 12 7 1",
         "MOVE N2 -50 0", "FIRE -9 -9 1", "UPGRADE WEAPON 5",
         "UPGRADE ENGINE 5", "STATE", "STATS", "RANK 50"])
    add("14_edge_single_and_ties", "boundary", "One surviving target and duplicate threat keys.",
        ["INIT 1", "FIRE 0 1 5000", "FIRE 13 12 5000", "FIRE 26 23 5000",
         "LIST ALL", "SPAWN K1 TURRET 7 7 40 10", "SPAWN K2 TURRET 7 7 40 10",
         "SPAWN K3 BOSS 7 7 40 10", "RANK 1", "RANK 3", "STATS"])


def control_flow_cases():
    add("15_cf_early_exits", "control_flow", "Guard clauses reject early and every later command still runs.",
        ["STATE", "MOVE A1 1 1", "UNDO", "INIT 2", "SPAWN Z1 WARP 0 0 1 1",
         "FIRE 0 0 1", "UPGRADE WEAPON 9", "LIST ALL", "RANK 1",
         "STATE", "SPAWN Z2 DRONE 0 0 1 0", "FIRE 0 0 5000", "STATS"])
    add("16_cf_loop_continue_break", "control_flow", "Volley loop skips distant targets then QUIT breaks input.",
        ["INIT 6", "SPAWN L1 DRONE 4 4 10 2", "SPAWN L2 TURRET 4 4 10 2",
         "SPAWN L3 BOSS 4 4 10 2", "SPAWN L4 DRONE -4 -4 10 2",
         "FIRE 4 4 1", "FIRE 4 4 2", "FIRE 4 4 300", "FIRE -4 -4 300",
         "LIST ALL", "STATS", "QUIT", "STATE"])


def error_cases():
    add("17_err_syntax_args", "error_handling", "Malformed arity, integers, identifiers and commands.",
        ["INIT 1 2", "INIT", "INIT abc", "INIT 1x", "SPAWN",
         "SPAWN A B 0 0 5 5", "SPAWN bad-id! DRONE 0 0 5 5",
         "FIRE 1", "FIRE 1 2 3 4", "LIST", "LIST DRAGON",
         "UPGRADE QUANTUM 1", "FIRE 1 -", "QUIT extra", "INIT 2", "STATE"])
    add("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery commands.",
        ["INIT 2", "SPAWN D1 DRONE 0 0 5 1", "SPAWN D1 DRONE 0 0 5 1",
         "MOVE E99 1 1", "FIRE 0 0 0", "UPGRADE SHIELD 9", "UNDO",
         "STATE", "SPAWN G1 TURRET 0 0 40 8", "FIRE 0 0 3", "STATS"])


def stress_cases():
    rng = random.Random(2026)
    lines = ["INIT 6"]
    known = []
    for i in range(1, 701):
        roll = rng.randrange(100)
        if roll < 34:
            eid = "S%d" % i
            kind = ("DRONE", "TURRET", "BOSS")[rng.randrange(3)]
            x = rng.randrange(-40, 41)
            y = rng.randrange(-30, 31)
            hp = rng.randrange(5, 400)
            bounty = rng.randrange(0, 200)
            lines.append("SPAWN %s %s %d %d %d %d" % (eid, kind, x, y, hp, bounty))
            known.append((eid, x, y))
        elif roll < 46 and known:
            eid, _, _ = known[rng.randrange(len(known))]
            lines.append("MOVE %s %d %d" % (eid, rng.randrange(-50, 51),
                                            rng.randrange(-50, 51)))
        elif roll < 72:
            if known and rng.randrange(2) == 0:
                _, x, y = known[rng.randrange(len(known))]
            else:
                x = rng.randrange(-40, 41)
                y = rng.randrange(-30, 31)
            lines.append("FIRE %d %d %d" % (x, y, rng.randrange(1, 600)))
        elif roll < 80:
            mod = ("WEAPON", "SHIELD", "ENGINE")[rng.randrange(3)]
            lines.append("UPGRADE %s %d" % (mod, rng.randrange(1, 4)))
        elif roll < 88:
            lines.append("UNDO")
        elif roll < 92:
            lines.append("RANK %d" % rng.randrange(1, 13))
        elif roll < 96:
            lines.append("STATS")
        else:
            lines.append("STATE")
        if i % 50 == 0:
            lines.append("LIST ALL")
    lines.append("QUIT")
    add("19_stress_scale", "stress", "700 deterministic operations over a growing fleet.",
        lines)

    lines = ["INIT 8"]
    known = []
    for i in range(1, 321):
        roll = rng.randrange(100)
        if roll < 30:
            eid = "C%d" % i
            kind = ("DRONE", "TURRET", "BOSS")[rng.randrange(3)]
            x = rng.randrange(-8, 9)
            y = rng.randrange(-8, 9)
            lines.append("SPAWN %s %s %d %d %d %d" % (eid, kind, x, y,
                                                      rng.randrange(5, 120),
                                                      rng.randrange(0, 60)))
            known.append((eid, x, y))
        elif roll < 48 and known:
            eid, _, _ = known[rng.randrange(len(known))]
            lines.append("MOVE %s %d %d" % (eid, rng.randrange(-9, 10),
                                            rng.randrange(-9, 10)))
        elif roll < 70:
            if known and rng.randrange(3) > 0:
                _, x, y = known[rng.randrange(len(known))]
            else:
                x = rng.randrange(-8, 9)
                y = rng.randrange(-8, 9)
            lines.append("FIRE %d %d %d" % (x, y, rng.randrange(1, 200)))
        elif roll < 78:
            lines.append("UPGRADE %s %d" % (("WEAPON", "SHIELD", "ENGINE")[
                rng.randrange(3)], rng.randrange(1, 3)))
        elif roll < 89:
            lines.append("UNDO")
        elif roll < 93:
            lines.append("RANK %d" % rng.randrange(1, 8))
        elif roll < 97:
            lines.append("LIST ALL")
        else:
            lines.append("STATS")
        if i % 40 == 0:
            lines.append("STATE")
    lines.append("QUIT")
    add("20_stress_adversarial_churn", "stress", "Interleaved spawn, move, fire, upgrade, undo and query churn.",
        lines)


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": REGISTRY,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(REGISTRY))


if __name__ == "__main__":
    main()
