"""Deterministic case generator for Battle Royale Blitz (20 cases)."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
PROJECT = os.path.dirname(HERE)
CASES = os.path.join(HERE, "cases")

CASES_LIST = []


def add(name, tag, desc, lines, timeout=2000):
    body = "\n".join(lines)
    if body:
        body += "\n"
    path = os.path.join(CASES, name + ".in")
    with open(path, "w", encoding="utf-8") as fh:
        fh.write(body)
    CASES_LIST.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": desc,
    })


def smoke_cases():
    add("01_smoke_basic", "smoke", "init, spawn, state, rank, stats",
        ["INIT 10", "SPAWN a1 0 0 100 solo", "SPAWN b2 5 5 80 solo",
         "STATE", "RANK", "STATS"])
    add("02_smoke_workflow", "smoke", "loot, move, attack, zone, undo round trip",
        ["INIT 12", "SPAWN p1 1 1 100 alpha", "SPAWN p2 2 2 100 alpha",
         "SPAWN p3 3 3 90 beta", "LOOT p1 weapon 3", "LOOT p2 vest 2",
         "MOVE p1 1 1", "ATTACK p1 p2", "ZONE", "RANK 3", "STATS",
         "UNDO 2", "STATE"])


def functional_cases():
    add("03_func_spawn_loot", "functional", "spawn errors and monotonic loot tiers",
        ["INIT 8", "SPAWN u1 0 0 100 rook", "SPAWN u1 1 1 50 rook",
         "SPAWN u2 7 7 60 rook", "SPAWN u3 3 3 100 solo",
         "LOOT u1 weapon 2", "LOOT u1 weapon 3", "LOOT u1 weapon 1",
         "LOOT u2 vest 1", "LOOT u2 vest 2", "LOOT u2 vest 2",
         "LOOT u2 weapon 0", "LOOT u3 vest 0", "RANK 5", "STATE"])
    add("04_func_move_clamp", "functional", "clamped moves plus zone tick damage",
        ["INIT 10", "SPAWN m1 5 5 40 solo", "SPAWN m2 9 9 20 solo",
         "MOVE m1 100 100", "MOVE m2 -50 -50", "ZONE", "ZONE",
         "MOVE m1 3 0", "MOVE m2 9 9", "STATE", "RANK 4"])
    add("05_func_zone_shrink", "functional", "successive halving of the safe box floor",
        ["INIT 16", "SPAWN z1 0 0 100 a", "SPAWN z2 7 7 100 b",
         "SPAWN z3 15 15 100 c", "ZONE", "STATE", "ZONE", "STATE",
         "ZONE", "ZONE", "ZONE", "STATE", "STATS"])
    add("06_func_attack_kill", "functional", "damage formula, vest reduction, kill counter",
        ["INIT 6", "SPAWN k1 2 2 100 red", "SPAWN k2 3 3 60 blue",
         "LOOT k1 weapon 3", "LOOT k2 vest 2", "ATTACK k1 k2", "ATTACK k1 k2",
         "ATTACK k2 k1", "STATE", "RANK 5", "STATS"])
    add("07_func_undo", "functional", "undo counts, over-undo and stack depth",
        ["INIT 9", "SPAWN a 1 1 100 s1", "SPAWN b 2 2 90 s2", "LOOT a weapon 2",
         "MOVE a 2 2", "ATTACK a b", "STATE", "UNDO 1", "STATE",
         "UNDO 3", "STATE", "UNDO 99", "STATE"])
    add("08_func_rank_ties", "functional", "multi-key ordering with lexicographic ids",
        ["INIT 20", "SPAWN b9 0 0 50 t", "SPAWN a1 1 1 50 t", "SPAWN c3 2 2 50 t",
         "SPAWN a2 3 3 50 t", "SPAWN d4 4 4 80 t", "SPAWN e5 5 5 80 t",
         "LOOT d4 weapon 1", "LOOT e5 weapon 2", "LOOT b9 vest 1",
         "RANK", "RANK 2", "RANK 0", "RANK 99"])
    add("09_func_stats_squads", "functional", "floor mean and distinct squad counting",
        ["INIT 15", "SPAWN s1 0 0 50 alpha", "SPAWN s2 1 1 51 alpha",
         "SPAWN s3 2 2 53 beta", "SPAWN s4 3 3 75 gamma",
         "LOOT s4 weapon 3", "STATS", "SQUAD s2 gamma", "STATS",
         "SQUAD s3 alpha", "STATS", "STATE"])
    add("10_func_multi_tick", "functional", "cross command state accumulated over ticks",
        ["INIT 24", "SPAWN t1 1 1 100 aa", "SPAWN t2 2 1 100 bb",
         "SPAWN t3 3 1 100 cc", "LOOT t1 weapon 1", "LOOT t2 vest 1",
         "ATTACK t1 t2", "ATTACK t2 t1", "ATTACK t3 t1", "ZONE",
         "MOVE t3 10 10", "MOVE t1 10 9", "ATTACK t1 t2", "RANK 3",
         "STATS", "UNDO 4", "STATE"])


def boundary_cases():
    add("11_edge_empty", "boundary", "whitespace only stdin yields no output",
        ["", "   ", "\t", ""])
    add("12_edge_thresholds", "boundary", "hp 1/100, out of range hp, zone floor at 2",
        ["INIT 4", "SPAWN lo 0 0 1 z", "SPAWN hi 3 3 100 z",
         "SPAWN lo 0 0 1 z", "SPAWN bad1 0 0 0 z", "SPAWN bad2 0 0 101 z",
         "SPAWN edge 4 0 50 z", "ZONE", "MOVE lo 3 3", "MOVE hi 0 0",
         "ZONE", "ZONE", "STATE", "RANK 5"])
    add("13_edge_zero_neg_extremes", "boundary", "tier zero, negative deltas, floor damage one",
        ["INIT 5", "SPAWN n1 0 0 40 x", "SPAWN n2 1 1 40 y",
         "LOOT n1 weapon -1", "LOOT n1 weapon 0", "LOOT n1 vest 3",
         "LOOT n2 vest 2", "MOVE n1 -9 -9", "ATTACK n1 n2", "ATTACK n1 n2",
         "UNDO 0", "UNDO -3", "STATE", "STATS"])
    add("14_edge_single_and_ties", "boundary", "single survivor and identical stat ties",
        ["INIT 3", "SPAWN only 0 0 1 lone", "RANK 10", "RANK 1", "STATS",
         "SPAWN twin 1 1 100 lone", "RANK 5", "UNDO 1", "RANK 5"])


def control_flow_cases():
    add("15_cf_early_exits", "control_flow", "lowercase commands, blank lines and QUIT stop",
        ["init 7", "", "spawn q1 0 0 100 solo", "   ", "rank 2",
         "QUIT", "SPAWN q2 1 1 100 solo", "STATE"])
    add("16_cf_loop_continue_break", "control_flow", "alternating guards with invalid lines interleaved",
        ["INIT 11", "SPAWN c1 0 0 100 a", "BOGUS 1", "SPAWN c2 1 1 100 a",
         "ATTACK c1 c2", "ATTACK c1 c1", "ATTACK c1 c9", "MOVE c1 1 1",
         "MOVE c2 0 0", "ATTACK c1 c2", "LOOT c1 weapon 2", "LOOT c1 weapon 9",
         "ZONE", "ZONE", "UNDO 2", "STATE", "RANK 4", "STATS"])
def error_cases():
    add("17_err_syntax_args", "error_handling", "malformed syntax, floats, unknown verbs",
        ["NOTACMD", "INIT", "INIT a", "INIT 2 3", "SPAWN x 1 1", "SPAWN x 1.5 1 50 s",
         "SPAWN x +1 1 50 s", "SPAWN x 1 1 50", "LOOT", "LOOT x weapon",
         "LOOT x gun 1", "MOVE x 1", "ZONE now", "ATTACK x", "UNDO 1 2",
         "RANK -2", "RANK x", "STATE extra", "STATS extra", "QUIT"])
    add("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery ops",
        ["INIT 20", "SPAWN r1 0 0 100 g", "SPAWN r2 19 19 100 g",
         "ATTACK r1 r2", "MOVE r1 5 5", "SPAWN r1 1 1 30 g", "SPAWN r3 25 0 30 g",
         "LOOT r9 weapon 1", "LOOT r2 weapon 4", "UNDO 1", "SPAWN r3 1 2 30 g",
         "MOVE r3 0 0", "ATTACK r3 r1", "RANK 5", "STATS", "STATE"])


def build_stress():
    rnd = random.Random(2026)
    lines = ["INIT 30"]
    for i in range(40):
        pid = "p%02d" % i
        x = i % 30
        y = (i * 7) % 30
        hp = 40 + (i * 3) % 61
        squad = "s%d" % (i % 5)
        lines.append("SPAWN %s %d %d %d %s" % (pid, x, y, hp, squad))
    for step in range(560):
        pid = "p%02d" % rnd.randrange(40)
        other = "p%02d" % rnd.randrange(40)
        kind = step % 7
        if kind == 0:
            lines.append("MOVE %s %d %d" % (pid, rnd.randrange(-5, 6), rnd.randrange(-5, 6)))
        elif kind == 1:
            lines.append("ATTACK %s %s" % (pid, other))
        elif kind == 2:
            lines.append("LOOT %s weapon %d" % (pid, rnd.randrange(1, 4)))
        elif kind == 3:
            lines.append("LOOT %s vest %d" % (pid, rnd.randrange(1, 3)))
        elif kind == 4:
            lines.append("ZONE")
        elif kind == 5:
            lines.append("RANK %d" % rnd.randrange(1, 6))
        else:
            lines.append("UNDO 1" if step % 2 == 0 else "STATS")
    lines.append("STATE")
    return lines


def build_churn():
    rnd = random.Random(777)
    lines = ["INIT 12"]
    ids = ["a", "b", "c", "d", "e", "f"]
    for i in range(6):
        lines.append("SPAWN %s %d %d 100 %s" % (ids[i], i, i, "k%d" % (i % 2)))
    for step in range(240):
        pid = ids[rnd.randrange(len(ids))]
        kind = step % 9
        if kind == 0:
            lines.append("LOOT %s weapon %d" % (pid, rnd.randrange(0, 4)))
        elif kind == 1:
            lines.append("MOVE %s %d %d" % (pid, rnd.randrange(-4, 5), rnd.randrange(-4, 5)))
        elif kind == 2:
            lines.append("ATTACK %s %s" % (pid, ids[rnd.randrange(len(ids))]))
        elif kind == 3:
            lines.append("UNDO %d" % rnd.randrange(0, 4))
        elif kind == 4:
            lines.append("ZONE")
        elif kind == 5:
            lines.append("SPAWN %s %d %d %d %s" % (pid, rnd.randrange(12),
                         rnd.randrange(12), rnd.randrange(1, 101), "z"))
        elif kind == 6:
            lines.append("SQUAD %s t%d" % (pid, step % 3))
        elif kind == 7:
            lines.append("RANK 3")
        else:
            lines.append("BADVERB %s" % pid)
    lines.append("STATE")
    return lines


def main():
    os.makedirs(CASES, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    add("19_stress_scale", "stress", "600 deterministic mixed commands", build_stress(), 4000)
    add("20_stress_adversarial_churn", "stress", "interleaved add/update/del/undo/query", build_churn(), 4000)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p041_battle_royale_blitz",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated", len(CASES_LIST), "cases")


if __name__ == "__main__":
    main()
