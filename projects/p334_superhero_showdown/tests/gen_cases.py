import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
SEED = 2026


def lines(*items):
    return "\n".join(items) + "\n"


def stress_scale(rng):
    out = ["INIT"]
    used = []
    for i in range(36):
        hero_id = "h%02d" % i
        used.append(hero_id)
        out.append("ADD %s N%d %d %d" % (
            hero_id, i, rng.randint(0, 9999), rng.randint(1, 999)))
    for step in range(620):
        pick = rng.randint(0, 99)
        left = rng.choice(used)
        right = rng.choice(used)
        if pick < 42:
            out.append("FIGHT %s %s" % (left, right))
        elif pick < 70:
            out.append("TRAIN %s %d %d" % (
                left, rng.randint(-300, 300), rng.randint(-120, 120)))
        elif pick < 82:
            out.append("REPORT TOP %d" % rng.randint(0, 12))
        elif pick < 91:
            low = rng.randint(0, 5000)
            out.append("REPORT RANGE %d %d" % (low, low + rng.randint(0, 4000)))
        elif pick < 97:
            out.append("UNDO %d" % rng.randint(0, 3))
        else:
            out.append("REPORT STATS")
    out.append("QUIT")
    return lines(*out)


def stress_churn(rng):
    out = ["INIT"]
    used = []
    next_id = 0
    for step in range(650):
        choice = rng.randint(0, 99)
        if choice < 18 or not used:
            hero_id = "c%03d" % next_id
            next_id += 1
            used.append(hero_id)
            out.append("ADD %s X%d %d %d" % (
                hero_id, next_id, rng.randint(0, 9999), rng.randint(1, 400)))
        elif choice < 38:
            target = rng.choice(used)
            out.append("TRAIN %s %d %d" % (
                target, rng.randint(-500, 500), rng.randint(-200, 200)))
        elif choice < 62:
            a = rng.choice(used)
            b = rng.choice(used)
            out.append("FIGHT %s %s" % (a, b))
        elif choice < 76:
            out.append("UNDO %d" % rng.randint(1, 5))
        elif choice < 87:
            out.append("REPORT TOP %d" % rng.randint(1, 10))
        elif choice < 95:
            out.append("REPORT HERO %s" % rng.choice(used))
        else:
            out.append("REPORT STATS")
    out.append("QUIT")
    return lines(*out)


def main():
    os.makedirs(CASES, exist_ok=True)
    rng = random.Random(SEED)
    cases = []

    def add(case_id, tag, description, content):
        cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
        with open(os.path.join(ROOT, "cases", case_id + ".in"), "w",
                  encoding="utf-8") as handle:
            handle.write(content)

    add("01_smoke_basic", "smoke", "Create, inspect, and aggregate two heroes.", lines(
        "INIT",
        "ADD nova Nova 700 80",
        "ADD vex Vex 650 60",
        "REPORT HERO nova",
        "REPORT STATS",
        "QUIT"))

    add("02_smoke_workflow", "smoke", "A fight followed by ranking and rollback.", lines(
        "INIT",
        "ADD nova Nova 700 80",
        "ADD vex Vex 650 60",
        "FIGHT nova vex",
        "REPORT TOP 5",
        "UNDO 1",
        "REPORT HERO nova",
        "REPORT STATS"))

    add("03_func_create_ops", "functional", "Creation validation, duplicate IDs, and lookup.", lines(
        "INIT",
        "ADD a Alpha 120 15",
        "ADD a Again 200 20",
        "ADD b Beta 0 0",
        "ADD bad-name Hero 10 10",
        "ADD c Gamma -1 10",
        "REPORT HERO a",
        "REPORT HERO b",
        "REPORT HERO missing",
        "REPORT STATS"))

    add("04_func_training", "functional", "Signed training updates and resulting bounds.", lines(
        "INIT",
        "ADD a Alpha 500 100",
        "TRAIN a 250 -40",
        "TRAIN a -750 39",
        "TRAIN a 1 1",
        "REPORT HERO a",
        "UNDO 1",
        "REPORT HERO a",
        "REPORT STATS"))

    add("05_func_fight_scoring", "functional", "Combo strike, score growth, and energy drain.", lines(
        "INIT",
        "ADD a Atlas 900 90",
        "ADD d Doom 500 40",
        "FIGHT a d",
        "FIGHT d a",
        "FIGHT a d",
        "REPORT HERO a",
        "REPORT HERO d",
        "REPORT TOP 4"))

    add("06_func_undo_multi", "functional", "Multiple rollback steps restore older snapshots.", lines(
        "INIT",
        "ADD a Alpha 100 10",
        "TRAIN a 50 10",
        "ADD b Beta 300 30",
        "TRAIN b 100 0",
        "REPORT STATS",
        "UNDO 2",
        "REPORT HERO a",
        "REPORT HERO b",
        "UNDO 9",
        "REPORT STATS"))

    add("07_func_ranking_ties", "functional", "Tie-breaking by wins, power, then identifier.", lines(
        "INIT",
        "ADD zulu Zulu 500 50",
        "ADD alpha Alpha 500 50",
        "ADD mike Mike 500 50",
        "ADD bravo Bravo 500 50",
        "FIGHT alpha mike",
        "FIGHT bravo zulu",
        "REPORT TOP 10",
        "REPORT TOP 2"))

    add("08_func_query_search", "functional", "Inclusive range filtering and substring search.", lines(
        "INIT",
        "ADD a Alpha 0 30",
        "ADD b Beta 250 30",
        "ADD c Gamma 500 30",
        "ADD d Delta 9999 30",
        "REPORT RANGE 250 500",
        "REPORT RANGE 0 0",
        "REPORT RANGE 600 900",
        "REPORT FIND a",
        "REPORT FIND a",
        "REPORT FIND 9"))

    add("09_func_stats_aggregates", "functional", "Integer mean, totals, and best-hero selection.", lines(
        "INIT",
        "ADD a Alpha 101 10",
        "ADD b Beta 202 10",
        "ADD c Gamma 304 10",
        "TRAIN a 1 0",
        "REPORT STATS",
        "UNDO 1",
        "REPORT STATS"))

    add("10_func_knockout", "functional", "Three losses retire a hero and block later actions.", lines(
        "INIT",
        "ADD boss Boss 1000 120",
        "ADD rook Rook 10 10",
        "FIGHT boss rook",
        "FIGHT boss rook",
        "FIGHT boss rook",
        "REPORT HERO rook",
        "TRAIN rook 5 5",
        "FIGHT rook boss",
        "REPORT STATS"))

    add("11_edge_empty", "boundary", "Whitespace-only input and an empty roster report.", lines(
        "",
        "   ",
        "\t",
        "REPORT STATS",
        "REPORT TOP 0",
        "REPORT RANGE 0 9999",
        "QUIT",
        "ADD ghost Ghost 1 1"))

    add("12_edge_thresholds", "boundary", "Exact minimum and maximum values and inclusive ranges.", lines(
        "INIT",
        "ADD zero Zero 0 0",
        "ADD low Low 0 1",
        "ADD high High 9999 999",
        "REPORT RANGE 0 0",
        "REPORT RANGE 9999 9999",
        "REPORT RANGE 1 9998",
        "REPORT TOP 0",
        "REPORT TOP 3",
        "TRAIN high 0 0"))

    add("13_edge_zero_neg", "boundary", "Zero energy, negative deltas, and underflow rejection.", lines(
        "INIT",
        "ADD a Alpha 10 0",
        "FIGHT a a",
        "ADD b Beta 0 10",
        "TRAIN a 0 -1",
        "TRAIN b 0 1",
        "TRAIN b -1 0",
        "TRAIN b 9999 989",
        "REPORT HERO b",
        "REPORT STATS"))

    add("14_edge_single_ties", "boundary", "One hero, empty ranking, and a combat tie.", lines(
        "INIT",
        "ADD solo Solo 42 0",
        "REPORT TOP 4",
        "REPORT STATS",
        "ADD a Equal 0 80",
        "ADD b Mirror 0 80",
        "FIGHT a b",
        "REPORT HERO a",
        "REPORT HERO b",
        "REPORT TOP 3"))

    add("15_cf_early_exits", "control_flow", "Blank guards, QUIT short-circuit, and ignored tail.", lines(
        "",
        "INIT",
        "ADD a Alpha 20 20",
        "REPORT HERO a",
        "QUIT",
        "ADD b Beta 30 30",
        "FIGHT a b"))

    add("16_cf_loop_break", "control_flow", "Repeated combat loops, knockouts, and inactive branches.", lines(
        "INIT",
        "ADD a A 400 50",
        "ADD b B 300 40",
        "ADD c C 200 30",
        "ADD d D 100 20",
        "ADD e E 50 10",
        "FIGHT a b",
        "FIGHT a c",
        "FIGHT a d",
        "FIGHT a e",
        "FIGHT b a",
        "FIGHT c a",
        "FIGHT d a",
        "REPORT STATS",
        "REPORT TOP 5"))

    add("17_err_syntax_args", "error_handling", "Bad arity, tokens, numbers, ranges, and modes.", lines(
        "INIT",
        "ADD",
        "ADD a",
        "ADD a Alpha x 10",
        "ADD a Alpha 10 x",
        "ADD a Alpha 10000 10",
        "ADD a Alpha 10 1000",
        "ADD a.b Alpha 10 10",
        "TRAIN",
        "TRAIN a",
        "TRAIN ghost 1 1",
        "FIGHT a",
        "FIGHT ghost ghost",
        "UNDO",
        "UNDO -1",
        "REPORT",
        "REPORT TOP x",
        "REPORT TOP 999",
        "REPORT NOPE",
        "REPORT STATS extra",
        "BOGUS now",
        "INIT extra"))

    add("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery commands.", lines(
        "INIT",
        "TRAIN missing 10 10",
        "FIGHT missing other",
        "UNDO 2",
        "ADD a Alpha 10 10",
        "ADD b Beta 20 10",
        "FIGHT a b",
        "FIGHT a a",
        "TRAIN b -100 0",
        "ADD c Gamma 100 20",
        "UNDO 1",
        "REPORT HERO c",
        "REPORT STATS"))

    add("19_stress_scale", "stress", "650 deterministic mixed commands over 36 heroes.",
        stress_scale(rng))

    add("20_stress_adversarial_churn", "stress", "Interleaved creation, mutation, undo, and reports.",
        stress_churn(rng))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p334_superhero_showdown",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
