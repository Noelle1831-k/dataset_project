"""Deterministic generator for the p301_space_invaders case suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
SEED = 2026


def write_case(name, tag, desc, lines):
    """Persist one .in file and return its manifest record."""
    body = "\n".join(lines)
    if body:
        body += "\n"
    path = os.path.join(CASES, name + ".in")
    with open(path, "w", encoding="utf-8") as fh:
        fh.write(body)
    return {
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    }


def smoke_cases():
    """Two short happy-path transcripts."""
    basic = [
        "INIT 10 10",
        "ADD P1 player 4 1 10 0",
        "ADD A1 alien 4 4 2 30",
        "STATE",
        "QUERY A1",
        "STATS",
        "QUIT",
    ]
    flow = [
        "INIT 12 9",
        "ADD P1 player 3 2 8 0",
        "ADD A1 alien 3 6 3 25",
        "MOVE P1 2 -1",
        "SHOOT P1 3 -1",
        "STEP 2",
        "QUERY A1",
        "STATS",
        "STATE",
        "UNDO 1",
        "STATE",
        "QUIT",
    ]
    return [
        write_case("01_smoke_basic", "smoke", "init, add, state, query, stats", basic),
        write_case("02_smoke_workflow", "smoke", "move, shoot, step, undo round trip", flow),
    ]


def func_cases():
    """Eight-to-ten functional transcripts covering every verb."""
    out = []
    out.append(
        write_case(
            "03_func_init_add",
            "functional",
            "INIT resets counters and rejects duplicate identifiers",
            [
                "INIT 20 20",
                "ADD P1 player 2 3 9 0",
                "ADD A1 alien 5 5 4 40",
                "ADD A1 alien 5 5 4 40",
                "STATE",
                "INIT 8 6",
                "STATE",
                "QUERY P1",
                "ADD B1 boss 1 1 60 500",
                "STATS",
                "QUIT",
            ],
        )
    )
    out.append(
        write_case(
            "04_func_move_clamp",
            "functional",
            "move clamping at both grid edges with signed deltas",
            [
                "INIT 9 9",
                "ADD P1 player 0 0 10 0",
                "ADD A1 alien 8 8 3 10",
                "MOVE P1 -7 -7",
                "MOVE P1 20 20",
                "QUERY P1",
                "MOVE A1 5 -9",
                "QUERY A1",
                "STATE",
                "QUIT",
            ],
        )
    )
    out.append(
        write_case(
            "05_func_shoot_collision",
            "functional",
            "projectile drift, damage and kill accounting",
            [
                "INIT 12 20",
                "ADD P1 player 6 10 10 0",
                "ADD A1 alien 6 8 4 30",
                "ADD A2 alien 6 6 4 20",
                "SHOOT P1 2 -1",
                "SHOOT P1 3 -1",
                "STEP 3",
                "QUERY A1",
                "QUERY A2",
                "STATS",
                "STEP 3",
                "STATS",
                "QUIT",
            ],
        )
    )
    out.append(
        write_case(
            "06_func_step_invasion",
            "functional",
            "aliens crossing the bottom line are counted as losses",
            [
                "INIT 10 9",
                "ADD P1 player 2 1 10 0",
                "ADD A1 alien 3 7 5 15",
                "ADD A2 alien 4 6 5 25",
                "ADD U1 powerup 5 8 1 5",
                "STEP 2",
                "QUERY A1",
                "QUERY U1",
                "STATS",
                "STATE",
                "QUIT",
            ],
        )
    )
    out.append(
        write_case(
            "07_func_undo_chain",
            "functional",
            "stacked undo restores score, kills and projectile pool",
            [
                "INIT 15 15",
                "ADD P1 player 7 6 5 0",
                "ADD A1 alien 7 4 2 50",
                "SHOOT P1 2 -1",
                "STEP 2",
                "STATS",
                "UNDO 1",
                "STATS",
                "UNDO 2",
                "STATE",
                "UNDO 1",
                "STATE",
                "UNDO 9",
                "QUIT",
            ],
        )
    )
    out.append(
        write_case(
            "08_func_query_variants",
            "functional",
            "kind, range and all query shapes over mixed kinds",
            [
                "INIT 30 30",
                "ADD P1 player 5 5 9 0",
                "ADD A1 alien 5 6 3 10",
                "ADD A2 alien 18 20 3 20",
                "ADD A3 alien 5 6 1 30",
                "ADD B1 boss 25 25 40 100",
                "ADD U1 powerup 6 6 1 5",
                "QUERY kind alien",
                "QUERY range 4 4 10 10",
                "QUERY range 0 0 29 29",
                "QUERY all",
                "QUERY A3",
                "QUIT",
            ],
        )
    )
    out.append(
        write_case(
            "09_func_rank_ties",
            "functional",
            "ranking honours score, then hp, then ascending id",
            [
                "INIT 40 40",
                "ADD P1 player 1 1 5 999",
                "ADD A1 alien 2 2 3 40",
                "ADD A2 alien 3 3 5 40",
                "ADD A3 alien 4 4 5 40",
                "ADD B1 boss 5 5 9 70",
                "ADD A4 alien 6 6 1 40",
                "RANK 3",
                "RANK 5",
                "RANK 40",
                "STATS",
                "QUIT",
            ],
        )
    )
    out.append(
        write_case(
            "10_func_stats_aggregates",
            "functional",
            "mean hp floors and maxscore picks the best active row",
            [
                "INIT 25 25",
                "ADD P1 player 3 3 7 0",
                "ADD A1 alien 4 4 5 10",
                "ADD A2 alien 5 5 6 60",
                "ADD A3 alien 6 6 4 60",
                "ADD U1 powerup 7 7 3 0",
                "STATS",
                "RANK 2",
                "QUERY kind powerup",
                "STATE",
                "QUIT",
            ],
        )
    )
    return out


def boundary_cases():
    """Five boundary transcripts including whitespace-only input."""
    out = []
    out.append(write_case("11_edge_empty", "boundary", "blank lines only, EOF exits cleanly", ["", "   ", "\t", ""]))
    out.append(
        write_case(
            "12_edge_thresholds",
            "boundary",
            "exact inclusive limits for grid, hp, power and counts",
            [
                "INIT 99 99",
                "ADD P1 player 98 98 1000000 1000000",
                "ADD A1 alien 0 0 1 1",
                "MOVE P1 50 50",
                "MOVE A1 -50 -50",
                "QUERY P1",
                "SHOOT P1 1000 -10",
                "STEP 50",
                "RANK 100",
                "QUERY range 0 0 98 98",
                "INIT 1 1",
                "ADD A2 alien 0 0 1 1",
                "STEP 1",
                "STATE",
                "QUIT",
            ],
        )
    )
    out.append(
        write_case(
            "13_edge_zero_neg_extremes",
            "boundary",
            "zero hp, zero score, negative deltas and rejected zero power",
            [
                "INIT 10 10",
                "ADD Z1 alien 3 3 0 0",
                "ADD Z2 powerup 4 4 0 0",
                "ADD P1 player 0 5 9 0",
                "SHOOT P1 0 -1",
                "SHOOT P1 1 0",
                "SHOOT P1 1 -1",
                "MOVE P1 -50 -50",
                "STEP 1",
                "QUERY Z1",
                "STATS",
                "UNDO 1",
                "STATE",
                "QUIT",
            ],
        )
    )
    out.append(
        write_case(
            "14_edge_single_and_ties",
            "boundary",
            "one entity world plus fully tied ranking rows",
            [
                "INIT 5 5",
                "ADD A1 alien 2 2 3 9",
                "RANK 1",
                "STATS",
                "ADD A2 alien 1 1 3 9",
                "ADD A3 alien 3 3 3 9",
                "RANK 2",
                "QUERY range 0 0 4 4",
                "STATE",
                "QUIT",
            ],
        )
    )
    out.append(
        write_case(
            "22_boundary_grid_extremes",
            "boundary",
            "smallest grid with bottom-row invasion and 98 column clamp",
            [
                "INIT 2 2",
                "ADD A1 alien 0 1 2 10",
                "ADD A2 alien 1 0 2 20",
                "ADD P1 player 0 0 4 0",
                "STEP 1",
                "STATE",
                "QUERY range 0 0 1 1",
                "INIT 99 99",
                "ADD P2 player 98 0 4 0",
                "MOVE P2 1 0",
                "QUERY P2",
                "QUIT",
            ],
        )
    )
    return out


def control_cases():
    """Guard clauses, early exits, continue/break heavy scans."""
    early = [
        "INIT 10 10",
        "ADD P1 player 1 1 5 0",
        "QUIT",
        "ADD A1 alien 1 2 1 1",
        "STATS",
    ]
    loops = [
        "INIT 20 12",
        "ADD P1 player 3 10 9 0",
        "ADD A1 alien 3 9 2 10",
        "ADD A2 alien 3 8 2 20",
        "ADD A3 alien 3 7 5 30",
        "ADD A4 alien 3 6 2 40",
        "ADD B1 boss 3 2 30 100",
        "SHOOT P1 2 -1",
        "SHOOT P1 2 -1",
        "SHOOT P1 2 -1",
        "SHOOT P1 2 -1",
        "SHOOT P1 2 -1",
        "STEP 3",
        "STATS",
        "STEP 4",
        "QUERY all",
        "RANK 2",
        "STEP 5",
        "STATS",
        "QUIT",
    ]
    return [
        write_case("15_cf_early_exits", "control_flow", "QUIT exits before later commands run", early),
        write_case("16_cf_loop_continue_break", "control_flow", "multi-tick scans with projectile culling", loops),
    ]


def error_cases():
    """Syntax and domain failures interleaved with recovery commands."""
    syntax = [
        "INIT 10 10",
        "ADD",
        "ADD A1",
        "ADD A1 martian 1 1 1 1",
        "ADD A1 alien x 1 1 1",
        "ADD A1 alien 1 1 1 1 1",
        "MOVE A1 1",
        "MOVE A1 1 two",
        "SHOOT A1 5",
        "STEP",
        "STEP zero",
        "QUERY",
        "RANK",
        "INIT",
        "UNDO",
        "FLY A1",
        "ADD P1 player 1 1 5 0",
        "QUERY P1",
        "STATE",
        "QUIT",
    ]
    domain = [
        "INIT 12 12",
        "QUERY GHOST",
        "MOVE GHOST 1 1",
        "SHOOT GHOST 1 -1",
        "ADD A1 alien 8 4 3 10",
        "ADD A1 alien 8 4 3 10",
        "SHOOT A1 1 5",
        "MOVE A1 0 0",
        "STEP 1",
        "QUERY A1",
        "ADD P1 player 4 0 8 0",
        "ADD A2 alien 4 2 1 10",
        "ADD A3 alien 4 3 1 20",
        "ADD A4 alien 4 4 1 30",
        "SHOOT P1 2 1",
        "SHOOT P1 2 1",
        "STEP 3",
        "QUERY A2",
        "QUERY A4",
        "SHOOT A2 1 1",
        "UNDO 40",
        "STATS",
        "STATE",
        "QUIT",
    ]
    return [
        write_case("17_err_syntax_args", "error_handling", "arity, type and verb failures then recovery", syntax),
        write_case("18_err_domain_recovery", "error_handling", "missing ids, duplicates, inactive owners, undo limits", domain),
    ]


def stress_cases():
    """Two long deterministic transcripts driven by a fixed RNG seed."""
    rng = random.Random(SEED)
    scale = ["INIT 60 40"]
    for i in range(150):
        kind = ["alien", "alien", "alien", "boss", "powerup", "player"][i % 6]
        x = (i * 7 + 3) % 60
        y = (i * 11 + 5) % 34
        hp = 1 + (i % 9)
        score = (i * 13) % 500
        scale.append("ADD E%03d %s %d %d %d %d" % (i, kind, x, y, hp, score))
    for i in range(120):
        dx = (i % 5) - 2
        dy = ((i * 3) % 7) - 3
        scale.append("MOVE E%03d %d %d" % (i, dx, dy))
    for i in range(60):
        owner = (i * 6) % 150
        scale.append("SHOOT E%03d %d %d" % (owner, 1 + (i % 4), -1 - (i % 3)))
        if i % 3 == 0:
            scale.append("STEP 2")
    for i in range(90):
        pick = i % 5
        if pick == 0:
            scale.append("QUERY kind alien")
        elif pick == 1:
            scale.append("QUERY range %d %d %d %d" % (i % 20, i % 15, 40 + (i % 19), 30 + (i % 9)))
        elif pick == 2:
            scale.append("RANK %d" % (1 + (i % 6)))
        elif pick == 3:
            scale.append("STATE")
        else:
            scale.append("STATS")
    scale.append("STEP 5")
    scale.append("STATS")
    scale.append("QUIT")

    churn = ["INIT 40 30", "ADD P1 player 5 5 8 0", "ADD P2 player 20 3 8 0"]
    live = ["P1", "P2"]
    owner_next = 0
    for i in range(430):
        pick = rng.randrange(0, 100)
        if pick < 25:
            kind = ["alien", "alien", "boss", "powerup"][i % 4]
            eid = "C%03d" % i
            x = rng.randrange(0, 40)
            y = rng.randrange(0, 28)
            hp = 1 + rng.randrange(0, 6)
            score = rng.randrange(0, 300)
            churn.append("ADD %s %s %d %d %d %d" % (eid, kind, x, y, hp, score))
            live.append(eid)
        elif pick < 45:
            target = live[rng.randrange(0, len(live))]
            churn.append("MOVE %s %d %d" % (target, rng.randrange(-4, 5), rng.randrange(-4, 5)))
        elif pick < 63:
            target = live[rng.randrange(0, len(live))]
            churn.append("SHOOT %s %d %d" % (target, 1 + rng.randrange(0, 5), -1 - rng.randrange(0, 3)))
        elif pick < 75:
            churn.append("STEP %d" % (1 + rng.randrange(0, 3)))
        elif pick < 85:
            churn.append("UNDO %d" % (1 + rng.randrange(0, 3)))
        elif pick < 92:
            churn.append("QUERY kind alien")
        elif pick < 97:
            churn.append("RANK %d" % (1 + rng.randrange(0, 8)))
        else:
            churn.append("STATS")
        if owner_next + 2 < len(live) and i % 40 == 0:
            owner_next += 2
    churn.append("STATE")
    churn.append("STATS")
    churn.append("QUIT")
    return [
        write_case("19_stress_scale", "stress", "150 entities, 120 moves, 60 shots, 90 scans", scale),
        write_case("20_stress_adversarial_churn", "stress", "interleaved add/move/shoot/step/undo/query churn", churn),
    ]


def main():
    """Write every .in file plus the 2.0 manifest."""
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    recs = []
    recs.extend(smoke_cases())
    recs.extend(func_cases())
    recs.extend(boundary_cases())
    recs.extend(control_cases())
    recs.extend(error_cases())
    recs.extend(stress_cases())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p301_space_invaders",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": recs,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("cases=%d" % len(recs))


if __name__ == "__main__":
    main()
