"""Deterministic generator for the p450 street brawler case suite (22 cases)."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")


def join(lines):
    return "\n".join(lines) + "\n"


def build_cases():
    cases = []

    def add(cid, tag, desc, lines):
        cases.append((cid, tag, desc, lines))

    add("01_smoke_basic", "smoke", "INIT, spawn one foe, strike it, read stats",
        ["INIT 2 100 40", "SPAWN a1 bruiser 60 12 2", "STRIKE a1 3",
         "STATS", "QUERY alive", "QUIT"])

    add("02_smoke_workflow", "smoke", "full opening workflow across all commands",
        ["INIT 3 150 60", "SPAWN b1 thug 40 8 1", "SPAWN b2 brute 90 16 3",
         "GUARD b2 12", "STRIKE b1 2", "STRIKE b2 4", "SPECIAL b1 flurry",
         "QUERY all", "RANK 2", "STATS", "UNDO 1", "STATS", "QUIT"])

    add("03_func_spawn_inventory", "functional", "spawn create/read, duplicate and capacity ids",
        ["INIT 1 80 30", "SPAWN z1 ninja 30 10 1", "SPAWN z2 boxer 55 14 2",
         "SPAWN z1 clone 20 5 1", "SPAWN z3 tank 120 20 3",
         "QUERY all", "QUERY tier 2", "QUERY name z", "STATS", "QUIT"])

    add("04_func_strike_combos", "functional", "combo damage scaling 1..8 across tiers",
        ["INIT 3 140 50", "SPAWN c1 rook 500 10 1", "SPAWN c2 rook 500 10 2",
         "SPAWN c3 rook 500 10 3"]
        + ["STRIKE c1 %d" % c for c in range(1, 9)]
        + ["STRIKE c2 %d" % c for c in (2, 5, 8)]
        + ["STRIKE c3 8", "STATS", "QUIT"])

    add("05_func_special_arsenal", "functional", "flurry/heavy/sweep with guards and energy",
        ["INIT 4 120 120", "SPAWN s1 guard 200 12 2", "SPAWN s2 monk 160 10 3",
         "GUARD s1 20", "SPECIAL s1 flurry", "SPECIAL s1 heavy",
         "SPECIAL s1 sweep", "GUARD s2 8", "SPECIAL s2 heavy",
         "SPECIAL s2 flurry", "QUERY alive", "STATS", "QUIT"])

    add("06_func_undo_chain", "functional", "deep undo restores hp, guard, energy and score",
        ["INIT 3 120 90", "SPAWN u1 brawler 90 15 2", "SPAWN u2 skirm 50 9 1",
         "STRIKE u1 4", "GUARD u1 18", "SPECIAL u1 heavy", "STRIKE u2 2",
         "UNDO 1", "STATS", "UNDO 3", "QUERY all", "STATS", "UNDO 10",
         "QUERY all", "QUIT"])

    add("07_func_query_filters", "functional", "all/alive/tier/hp/name predicate combinations",
        ["INIT 2 100 50", "SPAWN q1 alpha 20 4 1", "SPAWN q2 beta 80 12 2",
         "SPAWN q3 gamma 150 20 3", "SPAWN q4 delta 45 7 1", "STRIKE q1 8",
         "STRIKE q3 5", "QUERY all", "QUERY alive", "QUERY tier 1",
         "QUERY tier 3", "QUERY hp 60", "QUERY hp 0", "QUERY name be",
         "QUERY name q", "QUERY name zz", "STATS", "QUIT"])

    add("08_func_rank_ties", "functional", "threat ordering with id tie-break ties",
        ["INIT 2 100 40", "SPAWN r1 twin 50 10 2", "SPAWN r2 twin 50 10 2",
         "SPAWN r3 twin 50 10 2", "SPAWN r4 solo 30 6 1",
         "RANK 4", "GUARD r2 5", "RANK 4", "RANK 2", "STRIKE r1 6",
         "RANK 4", "QUERY alive", "QUIT"])

    add("09_func_defeat_rewards", "functional", "defeat scoring, dead targets and respawn",
        ["INIT 4 160 60", "SPAWN d1 weak 10 5 1", "STRIKE d1 8",
         "STRIKE d1 2", "SPAWN d2 boss 12 40 3", "SPECIAL d2 heavy",
         "SPECIAL d2 sweep", "STATS", "RANK 5", "SPAWN d3 late 70 11 2",
         "QUERY all", "QUIT"])

    add("10_func_cross_command", "functional", "interleaved mutations, undo, rank and stats",
        ["INIT 5 200 120", "SPAWN x1 viper 120 18 3", "SPAWN x2 viper 120 18 3",
         "GUARD x1 30", "STRIKE x1 7", "SPECIAL x1 heavy", "SPECIAL x2 sweep",
         "UNDO 2", "QUERY alive", "STRIKE x2 3", "RANK 2", "UNDO 1",
         "RANK 2", "STATS", "QUIT"])

    add("11_edge_empty", "boundary", "empty and whitespace-only stdin",
        ["", "   ", "\t\t", "", "QUIT", ""])

    add("12_edge_thresholds", "boundary", "exact min/max acceptance and just-out-of-range rejects",
        ["INIT 1 50 0", "SPAWN t1 a 1 1 1", "GUARD t1 40", "STRIKE t1 1",
         "QUERY hp 0", "RANK 48", "SPECIAL t1 flurry",
         "INIT 5 200 120", "SPAWN t2 b 500 80 3", "GUARD t2 0",
         "STRIKE t2 8", "RANK 1", "STATS",
         "INIT 0 100 40", "INIT 6 100 40", "INIT 1 49 40", "INIT 1 201 40",
         "INIT 1 100 121", "STRIKE t2 9", "STRIKE t2 0", "GUARD t2 41",
         "SPAWN t3 c 0 10 1", "SPAWN t4 d 501 10 1", "SPAWN t5 e 10 81 1",
         "SPAWN t6 f 10 10 4", "RANK 49", "UNDO 65", "QUIT"])

    add("13_edge_zero_neg_extremes", "boundary", "zero energy, negative integers and minimal damage",
        ["INIT 1 50 0", "SPAWN n1 runt 1 1 1", "STRIKE n1 1", "STRIKE n1 8",
         "GUARD n1 0", "SPECIAL n1 sweep", "SPECIAL n1 flurry",
         "SPAWN n2 tiny 1 80 3", "STRIKE n2 1", "STATS",
         "INIT -1 100 40", "INIT 1 -100 40", "INIT 1 100 -5",
         "SPAWN n3 neg -5 10 1", "STRIKE n3 -2", "GUARD n3 -1",
         "UNDO -3", "QUIT"])

    add("14_edge_single_ties", "boundary", "single entity world and equal-threat ties",
        ["INIT 2 100 40", "SPAWN e1 only 40 8 2", "RANK 5", "QUERY all",
         "STRIKE e1 1", "RANK 1", "UNDO 1", "RANK 1",
         "SPAWN e2 pair 40 8 2", "RANK 2", "GUARD e2 1", "RANK 2", "QUIT"])

    add("15_cf_early_exits", "control_flow", "guard clauses, early quits and unknown commands",
        ["INIT 2 100 40", "SPAWN f1 early 30 6 1", "STRIKE f1 8",
         "STRIKE f1 8", "STATS", "QUIT", "SPAWN f2 never 10 1 1"])

    add("16_cf_loop_continue_break", "control_flow", "partial undo, filtered loops and alternating guards",
        ["INIT 3 140 100", "SPAWN g1 a 60 10 1", "SPAWN g2 b 70 10 2",
         "SPAWN g3 c 80 10 3", "SPAWN g4 d 200 10 1",
         "STRIKE g1 1", "GUARD g2 4", "STRIKE g3 3", "GUARD g4 40",
         "UNDO 2", "UNDO 5", "QUERY hp 0", "QUERY hp 300", "RANK 48",
         "STRIKE g4 8", "STRIKE g4 8", "STRIKE g4 8", "STATS", "QUIT"])

    add("17_err_syntax_args", "error_handling", "bad syntax, bad types, bad names, extra tokens",
        ["INIT 2 100 40", "BOGUS", "INIT", "INIT 1 2", "INIT a b c",
         "SPAWN", "SPAWN h1", "SPAWN H1 name 30 10 1", "SPAWN h2 9name 30 10 1",
         "SPAWN h3 bad-name 30 10 1", "SPAWN h4 name 30 10",
         "STRIKE", "STRIKE h1", "GUARD h1", "SPECIAL h1", "SPECIAL h1 punch",
         "UNDO", "QUERY", "QUERY tier", "QUERY tier x", "QUERY hp 1 2",
         "RANK", "STATS extra", "SPAWN h5 name 30 10 1 extra", "QUIT"])

    add("18_err_domain_recovery", "error_handling", "domain errors then valid recovery commands",
        ["INIT 2 100 40", "SPAWN k1 ghost 50 10 2", "STRIKE k1 8",
         "STRIKE k1 8", "GUARD k1 10", "SPECIAL k1 flurry",
         "UNDO 0", "SPAWN k1 clone 10 1 1", "SPAWN k2 real 60 12 2",
         "STRIKE k2 2", "UNDO 99", "STATS", "QUERY all",
         "INIT 1 60 20", "SPAWN k3 fresh 20 5 1", "STRIKE k3 1", "STATS", "QUIT"])

    add("21_edge_capacity", "boundary", "48 slot capacity, overflow reject, slot reuse after undo",
        ["INIT 2 100 40"]
        + ["SPAWN cap%02d foe%d 20 5 1" % (i, i) for i in range(48)]
        + ["STATS", "QUERY alive", "SPAWN over full 20 5 1", "UNDO 1",
           "SPAWN cap48 again 20 5 1", "QUERY name cap4", "QUIT"])

    add("22_func_energy_economy", "functional", "energy regeneration cap and special costs",
        ["INIT 2 100 0", "SPAWN m1 dummy 300 8 1", "STRIKE m1 1", "STRIKE m1 1",
         "STRIKE m1 1", "SPECIAL m1 sweep", "STRIKE m1 1", "STRIKE m1 1",
         "STRIKE m1 1", "STRIKE m1 1", "SPECIAL m1 heavy", "SPECIAL m1 flurry",
         "STRIKE m1 1", "STRIKE m1 1", "STATS", "QUIT"])

    rng = random.Random(2026)
    keys = [2, 3, 5, 6, 8, 9, 10, 12, 14, 16, 18, 20]
    lines = ["INIT 3 160 80"]
    for i in range(80):
        ident = "s%02d" % i
        lines.append("SPAWN %s foe%d %d %d %d" % (ident, i, 20 + (i * 37) % 300,
                                                  keys[i % len(keys)], 1 + i % 3))
    for i in range(520):
        r = rng.randint(0, 99)
        ident = "s%02d" % rng.randint(0, 79)
        if r < 46:
            lines.append("STRIKE %s %d" % (ident, 1 + rng.randint(0, 7)))
        elif r < 58:
            lines.append("GUARD %s %d" % (ident, rng.randint(0, 40)))
        elif r < 70:
            lines.append("SPECIAL %s %s" % (ident, ["flurry", "heavy", "sweep"][rng.randint(0, 2)]))
        elif r < 78:
            lines.append("QUERY %s" % ["all", "alive", "tier 2", "hp 60", "name foe"][rng.randint(0, 4)])
        elif r < 85:
            lines.append("RANK %d" % (1 + rng.randint(0, 12)))
        elif r < 93:
            lines.append("UNDO %d" % (1 + rng.randint(0, 6)))
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("QUIT")
    add("19_stress_scale", "stress", "600 command deterministic scale run", lines)

    lines = ["INIT 4 200 120"]
    for i in range(60):
        lines.append("SPAWN w%02d churn%d %d %d %d" % (i, i, 40 + (i * 29) % 200,
                                                       5 + i % 60, 1 + i % 3))
    for i in range(490):
        r = rng.randint(0, 99)
        ident = "w%02d" % rng.randint(0, 72)
        if r < 26:
            lines.append("SPAWN w%02d churn%d %d %d %d" % (rng.randint(0, 59), i,
                                                           30 + i % 250, 4 + i % 40, 1 + i % 3))
        elif r < 52:
            lines.append("STRIKE %s %d" % (ident, 1 + rng.randint(0, 7)))
        elif r < 64:
            lines.append("GUARD %s %d" % (ident, rng.randint(0, 40)))
        elif r < 74:
            lines.append("SPECIAL %s %s" % (ident, ["flurry", "heavy", "sweep"][rng.randint(0, 2)]))
        elif r < 82:
            lines.append("UNDO %d" % (1 + rng.randint(0, 9)))
        elif r < 90:
            lines.append("QUERY %s" % ["all", "alive", "tier 1", "hp 100", "name churn"][rng.randint(0, 4)])
        elif r < 96:
            lines.append("RANK %d" % (1 + rng.randint(0, 20)))
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("QUERY alive")
    lines.append("QUIT")
    add("20_stress_adversarial_churn", "stress", "interleaved add/update/undo/query churn", lines)

    return cases


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = build_cases()
    entries = []
    for cid, tag, desc, lines in cases:
        path = os.path.join(CASES, cid + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(join(lines))
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p450_street_brawler",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
