import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
STANCES = ["wind", "water", "fire", "shadow"]


def wr(name, tag, desc, lines):
    path = os.path.join(CASES_DIR, name + ".in")
    with open(path, "w", encoding="utf-8") as fh:
        fh.write("\n".join(lines))
        if lines:
            fh.write("\n")
    return {
        "id": name,
        "tag": tag,
        "in_file": "cases/%s.in" % name,
        "out_file": "cases/%s.out" % name,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    }


def spawn(nid, duel, hp, stam, atk, stance):
    return "SPAWN %s d%d %d %d %d %s" % (nid, duel, hp, stam, atk, stance)


def build_smoke():
    basic = ["INIT 2", spawn("kage", 0, 100, 60, 30, "fire"),
             spawn("mizu", 0, 90, 50, 20, "water"), "STATE kage", "STATE mizu",
             "STATS", "TOP d0 2", "QUIT"]
    flow = ["INIT 3", spawn("a", 0, 80, 40, 12, "wind"),
            spawn("b", 0, 80, 40, 12, "wind"), "STRIKE a b 4", "STATE b",
            "MOVE b 2 0", "TOP d0 3", "UNDO", "UNDO", "STATE b", "STATS", "QUIT"]
    return basic, flow


def build_functional():
    c3 = ["INIT 4"]
    for i in range(6):
        c3.append(spawn("n%d" % i, i % 4, 20 + i * 7, 10 + i * 5,
                        6 + i * 3, STANCES[i % 4]))
    for i in range(6):
        c3.append("STATE n%d" % i)
    c3 += [spawn("n0", 0, 50, 50, 10, "wind"),
           "SPAWN ghost d9 10 10 10 wind", "SPAWN bad d0 10 10 10 air", "STATS"]

    c4 = ["INIT 1", spawn("runner", 0, 70, 60, 11, "wind"),
          "MOVE runner 1 0", "MOVE runner 1 1", "MOVE runner 0 -1",
          "MOVE runner 5 5", "MOVE runner -9 0", "MOVE runner 0 0",
          "MOVE runner 1 1", "MOVE runner 1 1"]
    for _ in range(9):
        c4.append("MOVE runner 1 1")
    c4 += ["MOVE runner 0 1", "MOVE runner 1 0", "STATE runner", "STATS"]

    c5 = ["INIT 2", spawn("atk", 0, 100, 60, 25, "fire"),
          spawn("def", 0, 90, 40, 10, "water"), "STRIKE atk def 1",
          "STRIKE atk def 20", "STATE def", "STRIKE atk def 20",
          "MOVE def 2 0", "STRIKE atk def 5", "STATE def",
          "STRIKE atk def 5", "STRIKE atk def 5", "STATE def", "STATS"]

    c6 = ["INIT 2", spawn("p", 0, 100, 60, 20, "shadow"),
          spawn("q", 0, 100, 60, 20, "wind"), "STRIKE p q 6", "MOVE q 2 2",
          "STRIKE p q 6", "UNDO", "UNDO", "STATE q", "UNDO", "STATE p",
          "UNDO", "UNDO", "UNDO", "UNDO", "STATS", "TOP d0 2"]

    c7 = ["INIT 3"]
    for i, st in enumerate(["wind", "water", "fire", "shadow", "wind", "wind"]):
        c7.append(spawn("t%d" % i, 0, 50, 30, 10, st))
    c7 += ["TOP d0 8", "TOP d0 3", "TOP d0 1", "TOP d0 0", "TOP d2 4",
           "SPAWN t6 d0 50 30 10 fire", "TOP d0 4", "STATE t0", "STATE t3"]

    c8 = ["INIT 2", spawn("x", 0, 60, 40, 15, "wind"),
          spawn("y", 0, 80, 20, 30, "fire"), spawn("z", 1, 40, 60, 5, "water"),
          "STRIKE x y 3", "STRIKE y x 4", "MOVE z 1 0", "STATS",
          "UNDO", "STATS", "STRIKE z x 2", "STATS", "TOP d0 5", "TOP d1 1"]

    c9 = ["INIT 2", spawn("r1", 0, 90, 50, 10, "water"),
          spawn("r2", 1, 70, 30, 20, "shadow"), "STATS", "RESET", "STATS",
          "UNDO", "STATS", "STATE r1", "TOP d0 2", "RESET", "UNDO", "UNDO",
          "STATE r2", "INIT 1", "STATS", "SPAWN r1 d0 50 50 10 wind", "STATE r1"]

    c10 = ["INIT 3", spawn("u", 0, 100, 60, 18, "fire"),
           spawn("v", 0, 60, 30, 12, "wind"), spawn("w", 1, 60, 30, 12, "wind"),
           "STRIKE u v 8", "STRIKE v w 4", "STRIKE w v 4", "STRIKE v u 4",
           "STATE v", "MOVE v 1 1", "STRIKE v u 1", "STRIKE u v 1",
           "STATE u", "STATE v", "UNDO", "UNDO", "UNDO", "STATE v",
           "UNDO", "STATE v", "UNDO", "MOVE v 2 1", "STRIKE v u 2", "REST"]

    start, flow = build_smoke()
    return [
        (start, "smoke", "spawn two ninjas and inspect state/stats/ranking"),
        (flow, "smoke", "strike, move, top, then double undo restores state"),
        (c3, "functional", "spawn matrix across duels, duplicate and stance errors"),
        (c4, "functional", "grid movement, bounds rejection and stamina drain"),
        (c5, "functional", "strike damage formula with range doubling and hp floor"),
        (c6, "functional", "undo journal replays spawn/move/strike snapshots"),
        (c7, "functional", "top-k ranking with k clamp and sequence tie-break"),
        (c8, "functional", "stats totals after strikes and undo restoration"),
        (c9, "functional", "reset clears roster, undo brings it back, init resets"),
        (c10, "functional", "multi-duel cross-command state and duel mismatch guard"),
    ]


def build_boundary():
    empty = ["", "   ", "\t", "", "  \t  "]
    thr = ["INIT 2",
           spawn("h1", 0, 1, 1, 1, "wind"), spawn("h100", 0, 100, 60, 50, "fire"),
           spawn("h101", 0, 101, 60, 50, "fire"),
           spawn("h0", 0, 0, 60, 50, "fire"),
           spawn("s61", 0, 50, 61, 10, "water"),
           spawn("s0", 0, 50, 0, 10, "water"),
           spawn("a51", 0, 50, 10, 51, "shadow"),
           spawn("a0", 0, 50, 10, 0, "shadow"),
           "STRIKE h100 h1 0", "STRIKE h100 h1 21",
           "STRIKE h100 h1 1", "STRIKE h100 h1 20",
           "STATE h1", "MOVE h100 8 0", "MOVE h100 -8 0",
           "MOVE h100 0 8", "MOVE h100 0 -8", "STATE h100",
           "INIT 9", "INIT 0", "INIT 1", "STATS"]
    neg = ["INIT 1", spawn("zero", 0, 1, 1, 1, "shadow"),
           spawn("neg", 0, -1, 10, 10, "wind"),
           "SPAWN neg2 d0 -5 -5 -5 water", "SPAWN zs d0 10 10 10 -0",
           "SPAWN big d0 999999999 10 10 wind", "SPAWN huge d0 10000000000 10 10 wind",
           "MOVE zero -0 -0", "MOVE zero -1 -1", "MOVE zero -8 -8",
           "STRIKE zero zero 1", "STRIKE zero ghost 1", "STRIKE ghost zero 1",
           "STRIKE zero neg 1", "STATS", "STATE zero", "UNDO", "STATE zero"]
    ties = ["INIT 2", spawn("solo", 0, 10, 10, 10, "water"), "TOP d0 3",
            "TOP d1 3", spawn("twin1", 0, 50, 20, 20, "fire"),
            spawn("twin2", 0, 50, 20, 20, "fire"),
            spawn("twin3", 0, 50, 20, 20, "fire"), "TOP d0 3", "TOP d0 1",
            "TOP d0 2", "STRIKE twin3 twin1 5", "TOP d0 2", "TOP d0 9",
            "UNDO", "TOP d0 9", "STATS", "STATE solo"]
    return [
        (empty, "boundary", "empty and whitespace-only stdin yields no output"),
        (thr, "boundary", "min/max threshold sweeps for hp, stamina, atk, power, grid"),
        (neg, "boundary", "zero, negative, overflow and -0 numeric extremes"),
        (ties, "boundary", "single ninja, equal-score ties resolved by sequence"),
    ]


def build_control():
    early = ["INIT 1", spawn("s1", 0, 100, 60, 20, "fire"),
             "STRIKE s1 s1 5", "STRIKE s1 missing 5", "STRIKE missing s1 5",
             "MOVE missing 1 1", "STATE missing", "UNDO extra",
             "SPAWN s1 d0 50 50 10 wind", "STRIKE s1 ghost 0",
             "STRIKE s1 ghost 99", "MOVE s1 1 1 1", "STATE s1", "TOP d0 -1",
             "TOP d5 2", "STATS", "QUIT", "SPAWN late d0 10 10 10 wind", "STATS"]
    loop = ["INIT 2"]
    for i in range(4):
        loop.append(spawn("c%d" % i, i % 2, 90 - i * 10, 60, 14, STANCES[i]))
    for r in range(6):
        loop.append("STRIKE c0 c1 %d" % (2 + r))
        loop.append("MOVE c1 %d %d" % (1 - r % 2, r % 2))
        loop.append("STRIKE c2 c3 %d" % (2 + r))
        if r % 2 == 0:
            loop.append("UNDO")
        loop.append("TOP d0 2")
        loop.append("TOP d1 2")
    loop += ["STATS", "UNDO", "UNDO", "UNDO", "STATS", "STATE c1", "STATE c3"]
    return [
        (early, "control_flow", "guard clauses short-circuit, QUIT stops later lines"),
        (loop, "control_flow", "alternating loops, continue-style skips and undo gates"),
    ]


def build_errors():
    syn = ["INIT", "INIT 2 3", "INIT abc", "INIT -3", "INIT 1",
           "SPAWN", "SPAWN onlyid", "SPAWN bad! d0 10 10 10 wind",
           "SPAWN q d0 ten 10 10 wind", "SPAWN q d0 10 10 10",
           "MOVE", "MOVE q", "MOVE q x 1", "MOVE q 1", "STRIKE q",
           "STRIKE q r", "STRIKE q r x", "STATE", "STATE q r",
           "TOP", "TOP d0", "TOP d0 k", "STATS extra", "UNDO extra",
           "RESET extra", "BOGUS a b", "", "   ", "STATS"]
    rec = ["INIT 2", spawn("good", 0, 80, 40, 16, "fire"),
           spawn("good", 0, 80, 40, 16, "fire"),
           "SPAWN g2 d0 80 40 16 wind", "SPAWN g2 d0 80 40 16 wind",
           "SPAWN g3 d0 0 40 16 wind", "SPAWN g4 d0 80 40 16 flame",
           "SPAWN g5 d5 80 40 16 water", "MOVE g2 9 9", "STRIKE good g2 21",
           "STRIKE good g2 0", "MOVE g2 1 0", "MOVE g2 1 0",
           "STRIKE good g2 3", "UNDO", "STATE g2", "UNDO",
           "STATE g2", "STRIKE g2 good 3", "STATS", "TOP d0 3", "UNDO",
           "UNDO", "STATE good", "STATS", "QUIT"]
    return [
        (syn, "error_handling", "syntax, arity, type and range errors with recovery"),
        (rec, "error_handling", "domain errors (dup/range/stance/duel) then valid recovery"),
    ]


def build_stress():
    rng = random.Random(2026)
    lines = ["INIT 4"]
    names = []
    for i in range(14):
        nid = "s%d" % i
        names.append(nid)
        lines.append(spawn(nid, i % 4, rng.randint(20, 100), rng.randint(5, 60),
                           rng.randint(3, 50), STANCES[i % 4]))
    pool = 14
    while len(lines) < 620:
        op = rng.randint(0, 9)
        if op <= 1 and pool < 40:
            nid = "x%d" % pool
            pool += 1
            names.append(nid)
            lines.append(spawn(nid, rng.randint(0, 3), rng.randint(5, 100),
                               rng.randint(3, 60), rng.randint(2, 50),
                               STANCES[rng.randint(0, 3)]))
        elif op <= 4:
            a = names[rng.randint(0, len(names) - 1)]
            lines.append("MOVE %s %d %d" % (a, rng.randint(-2, 2), rng.randint(-2, 2)))
        elif op <= 7:
            a = names[rng.randint(0, len(names) - 1)]
            b = names[rng.randint(0, len(names) - 1)]
            lines.append("STRIKE %s %s %d" % (a, b, rng.randint(1, 8)))
        elif op == 8:
            a = names[rng.randint(0, len(names) - 1)]
            lines.append("STATE %s" % a)
        else:
            kind = rng.randint(0, 3)
            if kind == 0:
                lines.append("TOP d%d %d" % (rng.randint(0, 3), rng.randint(1, 6)))
            elif kind == 1:
                lines.append("STATS")
            elif kind == 2:
                lines.append("UNDO")
            else:
                lines.append("STATE %s" % names[rng.randint(0, len(names) - 1)])
    lines += ["STATS", "TOP d0 5", "TOP d1 5", "QUIT"]

    churn = ["INIT 2"]
    for i in range(8):
        churn.append(spawn("k%d" % i, i % 2, 50 + i * 3, 20 + i * 2, 10 + i, STANCES[i % 4]))
    for r in range(55):
        a = "k%d" % (r % 8)
        b = "k%d" % ((r + 3) % 8)
        churn.append("STRIKE %s %s %d" % (a, b, 1 + r % 5))
        churn.append("MOVE %s %d %d" % (a, r % 2, (r + 1) % 2))
        if r % 3 == 0:
            churn.append("TOP d0 4")
        if r % 4 == 0:
            churn.append("STATS")
        if r % 5 == 0:
            churn.append("UNDO")
            churn.append("UNDO")
        if r % 7 == 0:
            churn.append("UNDO")
        if r % 9 == 0:
            churn.append("RESET")
            churn.append("SPAWN k%d d0 %d %d %d %s" % (r % 8, 40 + r, 20 + r % 9, 8 + r % 7, STANCES[r % 4]))
    churn += ["STATS", "UNDO", "STATS", "UNDO", "UNDO", "TOP d0 3", "STATE k0"]
    return [
        (lines, "stress", "large deterministic mixed workload of 600+ commands"),
        (churn, "stress", "interleaved strike/move/top/undo/reset churn"),
    ]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    specs = []
    for lines, tag, desc in (build_functional() + build_boundary() +
                             build_control() + build_errors() + build_stress()):
        specs.append((lines, tag, desc))
    names = ["01_smoke_basic", "02_smoke_workflow",
             "03_func_spawn_state", "04_func_move_bounds", "05_func_strike_damage",
             "06_func_undo_replay", "07_func_top_ranking", "08_func_stats_totals",
             "09_func_reset_state", "10_func_cross_command",
             "11_edge_empty", "12_edge_thresholds", "13_edge_zero_neg_extremes",
             "14_edge_single_and_ties", "15_cf_early_exits",
             "16_cf_loop_continue_break", "17_err_syntax_args",
             "18_err_domain_recovery", "19_stress_scale", "20_stress_adversarial_churn"]
    cases = []
    for i, name in enumerate(names):
        lines, tag, desc = specs[i]
        cases.append(wr(name, tag, desc, lines))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p238_ninja_duel",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("cases=%d" % len(cases))


if __name__ == "__main__":
    main()
