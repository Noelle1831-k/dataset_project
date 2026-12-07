"""Deterministic generator for the Racing Showdown semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
SEED = 2026


def car(cid, klass, power, grip, weight):
    return "CAR %s %s %d %d %d" % (cid, klass, power, grip, weight)


def race(cid, track, obstacles, powerups):
    return "RACE %s %d %d %d" % (cid, track, obstacles, powerups)


def build_smoke():
    lines = [
        car("blaze", "stock", 120, 60, 210),
        car("comet", "formula", 180, 80, 150),
        "LIST",
        race("blaze", 400, 6, 5),
        race("comet", 400, 6, 5),
        "RANK 2",
        "STATS",
        "QUIT",
    ]
    return lines


def build_workflow():
    lines = [
        car("apex", "rally", 150, 70, 180),
        "UPGRADE apex 4",
        "FEAT apex drift",
        race("apex", 800, 10, 8),
        "LIST",
        "STATS",
        "UNDO",
        "UNDO",
        "LIST",
        "STATS",
        "QUIT",
    ]
    return lines


def build_register():
    lines = [
        car("s1", "stock", 1, 1, 1),
        car("r1", "rally", 500, 400, 300),
        car("f1", "formula", 999, 999, 999),
        car("s1", "stock", 2, 2, 2),
        "CAR bad-class sedan 100 100 100",
        "CAR too_long_identifier_x stock 10 10 10",
        "CAR ok! stock 10 10 10",
        "CAR missing stock 10 10",
        "LIST",
        "QUIT",
    ]
    return lines


def build_upgrade():
    lines = [
        car("u1", "stock", 100, 100, 100),
        "UPGRADE u1 5",
        "UPGRADE u1 5",
        "UPGRADE u1 5",
        "UPGRADE u1 5",
        "UPGRADE u1 1",
        "UPGRADE u1 1",
        "LIST",
        "UPGRADE u1 1",
        "UPGRADE u1 0",
        "UPGRADE u1 6",
        "UPGRADE ghost 2",
        "LIST",
        "STATS",
        "QUIT",
    ]
    return lines


def build_physics():
    lines = [
        car("p1", "stock", 200, 50, 200),
        car("p2", "rally", 90, 250, 320),
        race("p1", 100, 0, 0),
        race("p1", 100, 2, 2),
        race("p1", 100, 1, 1),
        race("p1", 2000, 40, 40),
        race("p2", 750, 13, 7),
        race("p2", 750, 7, 13),
        "RANK 5",
        "STATS",
        "QUIT",
    ]
    return lines


def build_feats():
    lines = [
        car("fx", "stock", 100, 100, 100),
        "FEAT fx nitro",
        "FEAT fx drift",
        "FEAT fx slipstream",
        "LIST",
        "FEAT fx nitro",
        "FEAT fx boost",
        "FEAT ghost nitro",
        "LIST",
        "STATS",
        "UNDO",
        "UNDO",
        "LIST",
        "QUIT",
    ]
    return lines


def build_undo_chain():
    lines = [
        car("a", "stock", 110, 90, 200),
        car("b", "rally", 130, 120, 250),
        "RACE a 300 4 4",
        "UPGRADE b 3",
        "FEAT b nitro",
        "RACE b 300 4 4",
        "LIST",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST",
        "UNDO",
        "UNDO",
        "LIST",
        "UNDO",
        "STATS",
        "QUIT",
    ]
    return lines


def build_list_filter():
    lines = [
        car("st_1", "stock", 100, 100, 200),
        car("ra_1", "rally", 120, 140, 260),
        car("fo_1", "formula", 200, 90, 140),
        car("st_2", "stock", 300, 150, 220),
        "LIST stock",
        "LIST rally",
        "LIST formula",
        "LIST truck",
        "LIST stock extra",
        "LIST",
        "QUIT",
    ]
    return lines


def build_rank_ties():
    lines = [
        car("twin_a", "stock", 150, 100, 200),
        car("twin_b", "stock", 150, 100, 200),
        car("twin_c", "stock", 150, 100, 200),
        "RACE twin_c 600 6 6",
        "RACE twin_a 600 6 6",
        "RACE twin_b 600 6 6",
        "RANK 3",
        "UPGRADE twin_b 5",
        "RACE twin_b 600 6 6",
        "RANK 3",
        "QUIT",
    ]
    return lines


def build_stats():
    lines = [
        car("s1", "stock", 120, 80, 190),
        car("s2", "rally", 140, 160, 280),
        car("s3", "formula", 240, 120, 160),
        race("s1", 250, 5, 3),
        race("s1", 900, 12, 9),
        race("s2", 400, 3, 15),
        race("s3", 1200, 20, 20),
        "STATS",
        "UPGRADE s3 5",
        race("s3", 300, 2, 2),
        "STATS",
        "UNDO",
        "STATS",
        "QUIT",
    ]
    return lines


def build_cross_state():
    lines = [
        car("x1", "stock", 100, 100, 300),
        car("x2", "rally", 100, 100, 300),
        race("x1", 500, 5, 5),
        "UPGRADE x1 5",
        race("x1", 500, 5, 5),
        "FEAT x1 slipstream",
        race("x1", 500, 5, 5),
        "RANK 2",
        "UNDO",
        "UNDO",
        "RANK 2",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST",
        "STATS",
        "QUIT",
    ]
    return lines


def build_rank_limits():
    lines = [
        car("k1", "stock", 100, 100, 100),
        car("k2", "stock", 200, 100, 200),
        "RACE k1 300 3 3",
        "RACE k2 300 3 3",
        "RANK 1",
        "RANK 2",
        "RANK 5",
        "RANK 50",
        "RANK 0",
        "RANK 51",
        "RANK -3",
        "RANK x",
        "RANK 1 2",
        "RANK 2",
        "QUIT",
    ]
    return lines


def build_empty():
    lines = ["", "   ", "\t", "", "   \t  ", ""]
    return lines


def build_thresholds():
    lines = [
        car("th", "stock", 1, 1, 999),
        "UPGRADE th 5",
        "UPGRADE th 5",
        "UPGRADE th 5",
        "UPGRADE th 5",
        "LIST",
        race("th", 100, 0, 0),
        race("th", 100, 2, 2),
        race("th", 100, 40, 40),
        race("th", 2000, 0, 0),
        race("th", 2000, 2, 2),
        race("th", 99, 2, 2),
        race("th", 2001, 2, 2),
        race("th", 100, 41, 2),
        race("th", 100, 2, 41),
        race("th", 100, -1, 2),
        "RANK 10",
        "QUIT",
    ]
    return lines


def build_extremes():
    lines = [
        car("min", "stock", 1, 1, 1),
        car("max", "formula", 999, 999, 999),
        "LIST",
        "UPGRADE min -1",
        "UPGRADE min 0",
        "UPGRADE min 6",
        "UPGRADE max 5",
        "UPGRADE max 5",
        "UPGRADE max 5",
        "UPGRADE max 5",
        "UPGRADE max 5",
        "LIST",
        "FEAT max nitro",
        "FEAT min drift",
        "LIST",
        race("min", 100, 0, 40),
        race("max", 100, 40, 0),
        "RANK 2",
        "STATS",
        "QUIT",
    ]
    return lines


def build_single_ties():
    lines = [
        car("solo", "rally", 300, 300, 300),
        "LIST",
        "RANK 3",
        "STATS",
        "RACE solo 1000 0 0",
        "RACE solo 1000 0 0",
        "RANK 1",
        "RANK 2",
        "RANK 3",
        "STATS",
        "UNDO",
        "RANK 3",
        "STATS",
        "QUIT",
    ]
    return lines


def build_early_exits():
    lines = [
        car("e1", "stock", 100, 100, 100),
        race("e1", 200, 2, 2),
        "RANK 1",
        "QUIT",
        car("e2", "stock", 200, 200, 200),
        "LIST",
        "STATS",
    ]
    return lines


def build_loop_break():
    lines = []
    for i in range(1, 13):
        lines.append("BOGUS%d" % i)
        lines.append(race("missing_%d" % i, 300, 2, 2))
        if i % 3 == 0:
            lines.append(car("c%d" % i, "rally", 100 + i * 7, 100, 200))
        if i % 4 == 0:
            lines.append("LIST")
        if i % 5 == 0:
            lines.append("STATS")
    lines.append(race("c3", 400, 4, 4))
    lines.append("RANK 5")
    lines.append("QUIT")
    return lines


def build_err_syntax():
    lines = [
        "CAR",
        "CAR only_id",
        "CAR a stock 10 10 10 10",
        "UPGRADE",
        "UPGRADE x",
        "UPGRADE x 1 2",
        "RACE",
        "RACE a 100",
        "RACE a 100 1",
        "RACE a 100 1 1 1",
        "FEAT",
        "FEAT a",
        "LIST a b",
        "RANK",
        "RANK 1 2",
        "STATS extra",
        "UNDO extra",
        "NOSUCH a b c",
        "",
        "LIST",
        "STATS",
        "QUIT",
    ]
    return lines


def build_err_recovery():
    lines = [
        car("rec", "stock", 140, 90, 210),
        race("ghost", 400, 2, 2),
        race("rec", 400, 999, 2),
        race("rec", 400, 2, -5),
        "UPGRADE rec 6",
        "UPGRADE ghost 2",
        "FEAT rec warp",
        "FEAT ghost nitro",
        "FEAT rec nitro",
        "FEAT rec drift",
        "FEAT rec slipstream",
        "FEAT rec nitro",
        "LIST",
        race("rec", 650, 6, 6),
        "RANK 2",
        "STATS",
        "UNDO",
        "UNDO",
        "LIST",
        "STATS",
        "QUIT",
    ]
    return lines


def build_stress():
    rng = random.Random(SEED)
    lines = []
    kinds = ("stock", "rally", "formula")
    ids = []
    for i in range(40):
        cid = "c%02d" % i
        ids.append(cid)
        lines.append(car(cid, kinds[i % 3], rng.randint(40, 320), rng.randint(30, 260), rng.randint(120, 320)))
    for step in range(560):
        pick = rng.randrange(12)
        cid = ids[rng.randrange(len(ids))]
        if pick < 5:
            lines.append(race(cid, rng.randint(200, 900), rng.randint(0, 14), rng.randint(0, 14)))
        elif pick < 8:
            lines.append("UPGRADE %s %d" % (cid, rng.randint(1, 5)))
        elif pick < 10:
            feat = ("nitro", "drift", "slipstream")[rng.randrange(3)]
            lines.append("FEAT %s %s" % (cid, feat))
        elif pick == 10:
            lines.append(("LIST", "RANK 8", "STATS")[rng.randrange(3)])
        else:
            lines.append("UNDO")
    lines.append("STATS")
    lines.append("RANK 12")
    lines.append("QUIT")
    return lines


def build_churn():
    rng = random.Random(SEED + 7)
    lines = []
    kinds = ("stock", "rally", "formula")
    ids = []
    live = []
    for step in range(520):
        pick = rng.randrange(14)
        if pick < 3 or not live:
            cid = "z%03d" % step
            ids.append(cid)
            live.append(cid)
            lines.append(car(cid, kinds[step % 3], rng.randint(20, 400), rng.randint(20, 400), rng.randint(100, 400)))
        elif pick < 7:
            lines.append(race(live[rng.randrange(len(live))], rng.randint(150, 1100), rng.randint(0, 18), rng.randint(0, 18)))
        elif pick < 9:
            lines.append("UPGRADE %s %d" % (live[rng.randrange(len(live))], rng.randint(1, 5)))
        elif pick < 11:
            feat = ("nitro", "drift", "slipstream")[rng.randrange(3)]
            lines.append("FEAT %s %s" % (live[rng.randrange(len(live))], feat))
        elif pick < 13:
            lines.append(("LIST", "RANK 6", "STATS")[rng.randrange(3)])
        else:
            lines.append("UNDO")
            if ids:
                lines.append("UNDO")
    lines.append("LIST")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


SPECS = [
    ("01_smoke_basic", "smoke", "register two cars, list, race, rank and stats", build_smoke, 2000),
    ("02_smoke_workflow", "smoke", "full lifecycle with upgrade, feat, race and undo", build_workflow, 2000),
    ("03_func_car_register", "functional", "registration of all classes plus duplicate and bad ids", build_register, 2000),
    ("04_func_upgrade_cap", "functional", "cumulative upgrade levels and cap boundary errors", build_upgrade, 2000),
    ("05_func_race_physics", "functional", "tick simulation across obstacle and powerup regimes", build_physics, 2000),
    ("06_func_feats", "functional", "three feat kinds, slot cap and undo of feats", build_feats, 2000),
    ("07_func_undo_chain", "functional", "layered undo across car, upgrade, feat and race", build_undo_chain, 2000),
    ("08_func_list_filter", "functional", "class filtering plus listing errors", build_list_filter, 2000),
    ("09_func_rank_ties", "functional", "identical cars exercise score/time/id tie-breaks", build_rank_ties, 2000),
    ("10_func_stats_aggregate", "functional", "aggregate best/worst/mean after mutations", build_stats, 2000),
    ("21_func_cross_state", "functional", "upgrades and feats shift later race outcomes", build_cross_state, 2000),
    ("22_func_rank_limits", "functional", "k clamping and rank argument validation", build_rank_limits, 2000),
    ("11_edge_empty", "boundary", "empty and whitespace-only stdin", build_empty, 2000),
    ("12_edge_thresholds", "boundary", "exact track, obstacle, powerup and level bounds", build_thresholds, 2000),
    ("13_edge_zero_neg_extremes", "boundary", "attribute extremes and negative numeric arguments", build_extremes, 2000),
    ("14_edge_single_and_ties", "boundary", "single car repeated races and rank limits", build_single_ties, 2000),
    ("15_cf_early_exits", "control_flow", "QUIT stops processing before trailing commands", build_early_exits, 2000),
    ("16_cf_loop_continue_break", "control_flow", "error interleaving with valid recovery commands", build_loop_break, 2000),
    ("17_err_syntax_args", "error_handling", "arity and syntax errors for every command", build_err_syntax, 2000),
    ("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery commands", build_err_recovery, 2000),
    ("19_stress_scale", "stress", "600+ deterministic commands over a 40 car garage", build_stress, 6000),
    ("20_stress_adversarial_churn", "stress", "interleaved add/race/upgrade/feat/undo/query churn", build_churn, 6000),
]


def write_case(cid, lines):
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        text = "\n".join(lines)
        if text:
            text += "\n"
        handle.write(text)


def main():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    entries = []
    for cid, tag, desc, builder, timeout in SPECS:
        lines = builder()
        write_case(cid, lines)
        entries.append(
            {
                "id": cid,
                "tag": tag,
                "in_file": "cases/" + cid + ".in",
                "out_file": "cases/" + cid + ".out",
                "expected_exit_code": 0,
                "timeout_ms": timeout,
                "description": desc,
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p046_racing_showdown",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
