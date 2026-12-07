"""Deterministic generator for the Arena Mayhem semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
MANIFEST_PATH = os.path.join(BASE, "manifest.json")
RNG = random.Random(2026)

SPECS = []


def add_case(cid, tag, lines, description):
    text = ""
    if len(lines) > 0:
        text = "\n".join(lines) + "\n"
    SPECS.append({
        "id": cid,
        "tag": tag,
        "text": text,
        "description": description,
    })


def smoke_basic():
    return [
        "INIT 6 6",
        "ADD a1 0 0",
        "ADD b2 2 2",
        "QUERY FIGHTER a1",
        "QUERY CELL 0 0",
        "STATE",
        "QUIT",
    ]


def smoke_workflow():
    return [
        "INIT 8 8",
        "ADD a1 1 1",
        "ADD b2 4 1",
        "PICKUP a1 RIFLE",
        "ATTACK a1 b2",
        "MOVE b2 -2 2",
        "QUERY FIGHTER b2",
        "STATS",
        "QUERY TOP 2",
        "QUIT",
    ]


def func_add_query():
    return [
        "INIT 8 8",
        "ADD a1 0 0",
        "ADD b2 1 1",
        "ADD c3 7 7",
        "QUERY FIGHTER a1",
        "QUERY CELL 0 0",
        "QUERY CELL 3 4",
        "QUERY WEAPON PISTOL",
        "ADD a1 2 2",
        "ADD d4 8 0",
        "ADD 9x 0 0",
        "QUERY ALIVE",
        "STATE",
    ]


def func_move_clamp():
    return [
        "INIT 5 5",
        "ADD a1 0 0",
        "MOVE a1 -8 -8",
        "MOVE a1 8 8",
        "MOVE a1 0 0",
        "MOVE a1 -3 2",
        "MOVE a1 0 0",
        "QUERY FIGHTER a1",
        "STATE",
    ]


def func_attack_damage():
    return [
        "INIT 10 10",
        "ADD a1 0 0",
        "ADD b2 1 0",
        "ADD c3 5 5",
        "PICKUP a1 SNIPER",
        "ATTACK a1 b2",
        "ATTACK a1 b2",
        "ATTACK a1 b2",
        "ATTACK a1 c3",
        "QUERY FIGHTER b2",
        "QUERY FIGHTER a1",
        "STATS",
    ]


def func_pickup_caps():
    return [
        "INIT 6 6",
        "ADD a1 2 2",
        "ADD b2 3 2",
        "PICKUP a1 ARMOR",
        "PICKUP a1 ARMOR",
        "PICKUP a1 ARMOR",
        "PICKUP a1 RIFLE",
        "PICKUP b2 SHOTGUN",
        "ATTACK b2 a1",
        "ATTACK b2 a1",
        "ATTACK b2 a1",
        "QUERY FIGHTER a1",
        "PICKUP a1 MEDKIT",
        "PICKUP a1 MEDKIT",
        "QUERY FIGHTER a1",
    ]


def func_undo_basic():
    return [
        "INIT 6 6",
        "ADD a1 0 0",
        "ADD b2 1 0",
        "MOVE a1 2 2",
        "ATTACK a1 b2",
        "PICKUP a1 RIFLE",
        "UNDO 2",
        "QUERY FIGHTER a1",
        "UNDO 1",
        "QUERY ALIVE",
        "UNDO 1",
        "QUERY ALIVE",
        "UNDO 1",
        "STATE",
    ]


def func_ranking_ties():
    return [
        "INIT 12 12",
        "ADD a1 0 0",
        "ADD b2 1 0",
        "ADD c3 2 0",
        "ADD d4 5 5",
        "ADD e5 6 6",
        "PICKUP a1 SNIPER",
        "ATTACK a1 b2",
        "ATTACK a1 b2",
        "ATTACK a1 b2",
        "ATTACK a1 c3",
        "ATTACK a1 c3",
        "ATTACK a1 c3",
        "QUERY TOP 4",
        "QUERY TOP 2",
        "STATS",
    ]


def func_range_queries():
    return [
        "INIT 10 10",
        "ADD a1 0 0",
        "ADD b2 3 0",
        "ADD c3 1 2",
        "ADD d4 9 9",
        "QUERY RANGE 0 0 3",
        "QUERY CELL 0 0",
        "QUERY RANGE 0 0 0",
        "QUERY CELL 10 0",
        "QUERY RANGE 0 0 65",
        "QUERY CELL 3 0",
        "MOVE d4 -4 -4",
        "QUERY RANGE 2 2 6",
    ]


def func_stats_cross():
    lines = ["INIT 10 10"]
    positions = [(0, 0), (2, 0), (4, 0), (5, 5), (7, 7)]
    for idx in range(5):
        x, y = positions[idx]
        lines.append("ADD f%d %d %d" % (idx + 1, x, y))
    lines.append("PICKUP f1 SHOTGUN")
    lines.append("ATTACK f1 f2")
    lines.append("ATTACK f1 f3")
    lines.append("MOVE f5 -2 -2")
    lines.append("PICKUP f5 MEDKIT")
    lines.append("STATS")
    lines.append("STATE")
    lines.append("QUERY TOP 5")
    return lines


def edge_thresholds():
    return [
        "INIT 1 1",
        "ADD a1 0 0",
        "ADD b2 0 0",
        "ATTACK a1 b2",
        "PICKUP a1 ARMOR",
        "ATTACK b2 a1",
        "INIT 64 64",
        "ADD z9 63 63",
        "ADD y8 0 0",
        "MOVE z9 -63 -63",
        "ATTACK y8 z9",
        "QUERY RANGE 0 0 64",
        "STATE",
    ]


def edge_zero_negative():
    return [
        "INIT 3 3",
        "ADD a1 0 0",
        "MOVE a1 -8 -8",
        "MOVE a1 8 8",
        "MOVE a1 -8 0",
        "ADD b2 -1 0",
        "ADD b2 0 -1",
        "ADD b2 3 0",
        "MOVE a1 -9 0",
        "ATTACK a1 a1",
        "ATTACK a1 ghost",
        "MOVE a1 0 0",
        "QUERY TOP 0",
        "STATE",
    ]


def edge_single_ties():
    return [
        "INIT 4 4",
        "ADD solo 1 1",
        "QUERY TOP 5",
        "QUERY TOP 1",
        "STATS",
        "ADD twin 1 2",
        "QUERY TOP 5",
        "ADD zz 2 2",
        "QUERY RANGE 1 1 1",
        "CELL",
        "QUERY CELL 1 1",
    ]


def cf_early_exits():
    return [
        "ADD pre 0 0",
        "STATE",
        "INIT 5 5",
        "ATTACK a1 b2",
        "QUERY FIGHTER nope",
        "STATE",
        "QUIT",
        "INIT 9 9",
        "ADD late 0 0",
    ]


def cf_loop_continue():
    lines = ["INIT 7 7", "", "   "]
    for idx in range(4):
        lines.append("ADD g%d %d 0" % (idx + 1, idx))
    lines.append("")
    for idx in range(3):
        lines.append("ATTACK g1 g2")
    lines.append("UNDO 2")
    lines.append("QUERY CELL 1 0")
    lines.append("")
    lines.append("MOVE g3 -4 4")
    lines.append("ATTACK g3 g4")
    lines.append("STATE")
    return lines


def err_syntax_args():
    return [
        "INIT 5",
        "INIT 0 5",
        "INIT 5 x",
        "ADD",
        "ADD a1 1",
        "ADD a1 x 0",
        "MOVE a1 1",
        "PICKUP a1 BLASTER",
        "UNDO 99",
        "QUERY FIGHTER",
        "QUERY BOGUS 1",
        "STATE 1",
        "STATS x",
        "FOO bar",
        "quit",
        "QUIT 1",
        "STATE",
        "QUIT",
    ]


def err_domain_recovery():
    return [
        "INIT 6 6",
        "ADD a1 0 0",
        "ADD b2 1 0",
        "ATTACK a1 b2",
        "QUERY FIGHTER a1",
        "PICKUP a1 SHOTGUN",
        "ATTACK b2 a1",
        "QUERY FIGHTER a1",
        "MOVE b2 2 2",
        "MOVE b2 8 8",
        "UNDO 1",
        "ATTACK b2 a1",
        "QUERY FIGHTER a1",
        "ADD c3 6 6",
        "ATTACK b2 c3",
        "QUERY ALIVE",
        "STATS",
    ]


def stress_scale():
    lines = ["INIT 20 20"]
    ids = []
    for idx in range(24):
        fid = "s%d" % (idx + 1)
        ids.append(fid)
        lines.append("ADD %s %d %d" % (fid, idx % 20, (idx * 3) % 20))
    lines.append("PICKUP s1 SNIPER")
    lines.append("PICKUP s2 RIFLE")
    lines.append("PICKUP s3 SHOTGUN")
    kinds = ["ARMOR", "MEDKIT", "RIFLE", "SHOTGUN", "SNIPER", "PISTOL"]
    for step in range(650):
        roll = RNG.randrange(100)
        if roll < 30:
            fid = RNG.choice(ids)
            lines.append("MOVE %s %d %d" % (fid, RNG.randrange(-4, 5), RNG.randrange(-4, 5)))
        elif roll < 55:
            lines.append("ATTACK %s %s" % (RNG.choice(ids), RNG.choice(ids)))
        elif roll < 65:
            lines.append("PICKUP %s %s" % (RNG.choice(ids), RNG.choice(kinds)))
        elif roll < 75:
            lines.append("QUERY RANGE %d %d %d" % (RNG.randrange(20), RNG.randrange(20), RNG.randrange(0, 8)))
        elif roll < 83:
            lines.append("QUERY TOP %d" % RNG.randrange(1, 10))
        elif roll < 90:
            lines.append("STATE")
        elif roll < 96:
            lines.append("STATS")
        else:
            lines.append("UNDO %d" % RNG.randrange(1, 4))
    lines.append("QUERY ALIVE")
    lines.append("STATS")
    return lines


def stress_churn():
    lines = ["INIT 12 12"]
    ids = []
    for idx in range(132):
        fid = "c%d" % (idx + 1)
        if idx < 128:
            ids.append(fid)
        lines.append("ADD %s %d %d" % (fid, idx % 12, (idx * 5) % 12))
    lines.append("QUERY TOP 8")
    kinds = ["ARMOR", "MEDKIT", "SNIPER"]
    for idx in range(240):
        roll = RNG.randrange(100)
        fid = RNG.choice(ids)
        if roll < 25:
            lines.append("MOVE %s %d %d" % (fid, RNG.randrange(-2, 3), RNG.randrange(-2, 3)))
        elif roll < 50:
            lines.append("ATTACK %s %s" % (fid, RNG.choice(ids)))
        elif roll < 62:
            lines.append("PICKUP %s %s" % (fid, RNG.choice(kinds)))
        elif roll < 72:
            lines.append("UNDO %d" % RNG.randrange(1, 5))
        elif roll < 82:
            lines.append("ADD ghost%d 1 1" % RNG.randrange(100))
        elif roll < 90:
            lines.append("STATS")
        else:
            dead = RNG.randrange(140)
            lines.append("MOVE ghost%d 0 0" % dead)
    lines.append("QUERY ALIVE")
    lines.append("QUERY TOP 5")
    return lines


def func_kill_momentum():
    return [
        "INIT 10 10",
        "ADD k1 0 0",
        "ADD k2 1 0",
        "ADD k3 2 0",
        "ADD k4 6 6",
        "PICKUP k1 SNIPER",
        "ATTACK k1 k2",
        "ATTACK k1 k2",
        "ATTACK k1 k2",
        "ATTACK k1 k3",
        "ATTACK k1 k4",
        "ATTACK k1 k3",
        "ATTACK k1 k3",
        "QUERY FIGHTER k1",
        "ATTACK k1 k4",
        "STATS",
    ]


def func_undo_replay():
    return [
        "INIT 8 8",
        "ADD u1 0 0",
        "ADD u2 1 0",
        "PICKUP u1 RIFLE",
        "MOVE u2 3 0",
        "ATTACK u1 u2",
        "MOVE u2 -2 0",
        "ATTACK u1 u2",
        "UNDO 1",
        "ATTACK u1 u2",
        "UNDO 3",
        "QUERY FIGHTER u1",
        "UNDO 1",
        "UNDO 16",
        "STATE",
    ]


def build_specs():
    add_case("01_smoke_basic", "smoke", smoke_basic(), "init, add, inspect and quit")
    add_case("02_smoke_workflow", "smoke", smoke_workflow(), "small full combat workflow")
    add_case("03_func_add_query", "functional", func_add_query(), "add validation plus cell/weapon queries")
    add_case("04_func_move_clamp", "functional", func_move_clamp(), "movement clamps at every wall")
    add_case("05_func_attack_damage", "functional", func_attack_damage(), "weapon damage, elimination and out-of-range")
    add_case("06_func_pickup_caps", "functional", func_pickup_caps(), "pickup caps, weapon swap and healing")
    add_case("07_func_undo_basic", "functional", func_undo_basic(), "multi-step undo restores prior state")
    add_case("08_func_ranking_ties", "functional", func_ranking_ties(), "top-k ordering with kill leaders and ties")
    add_case("09_func_range_queries", "functional", func_range_queries(), "range and cell query ordering")
    add_case("10_func_stats_cross", "functional", func_stats_cross(), "aggregate stats after churn")
    add_case("21_func_kill_momentum", "functional", func_kill_momentum(), "kill streak damage bonus and sniper range")
    add_case("22_func_undo_replay", "functional", func_undo_replay(), "repeated undo replay and no-undo guard")
    add_case("11_edge_empty", "boundary", "", "empty stdin yields no output")
    add_case("12_edge_thresholds", "boundary", edge_thresholds(), "size, armor and range boundaries")
    add_case("13_edge_zero_neg_extremes", "boundary", edge_zero_negative(), "zero deltas and signed extremes")
    add_case("14_edge_single_ties", "boundary", edge_single_ties(), "single fighter and ranking ties")
    add_case("15_cf_early_exits", "control_flow", cf_early_exits(), "state guard, quit short-circuit and ignored tail")
    add_case("16_cf_loop_continue_break", "control_flow", cf_loop_continue(), "blank lines, repeats and undo replay")
    add_case("17_err_syntax_args", "error_handling", err_syntax_args(), "syntax and arity errors with recovery")
    add_case("18_err_domain_recovery", "error_handling", err_domain_recovery(), "domain errors followed by valid commands")
    add_case("19_stress_scale", "stress", stress_scale(), "650 deterministic mixed operations")
    add_case("20_stress_adversarial_churn", "stress", stress_churn(), "capacity churn with undo and error recovery")


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    build_specs()
    manifest_cases = []
    for spec in SPECS:
        cid = spec["id"]
        with open(os.path.join(CASES_DIR, cid + ".in"), "w", encoding="utf-8") as handle:
            handle.write(spec["text"])
        manifest_cases.append({
            "id": cid,
            "tag": spec["tag"],
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": spec["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p299_arena_mayhem",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(MANIFEST_PATH, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    main()
