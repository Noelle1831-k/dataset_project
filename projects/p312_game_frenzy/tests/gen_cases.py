"""Deterministic generator for the Game_Frenzy semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p312_game_frenzy"


def case(cid, tag, lines, description):
    return {"id": cid, "tag": tag, "lines": lines, "description": description}


def basic_cases():
    return [
        case("01_smoke_basic", "smoke", [
            "init 42 2",
            "",
            "state p1",
            "state e1",
            "query alive",
            "act p1 e1 blade",
            "rank 5",
            "stats",
            "quit",
        ], "init, inspect two fighters, one attack, rank and stats"),
        case("02_smoke_workflow", "smoke", [
            "init 7 3",
            "unlock spear",
            "act p1 e2 spear",
            "act e1 p1 blade",
            "step 1",
            "state p1",
            "query hp 0 100",
            "stats",
            "undo 2",
            "stats",
            "quit",
        ], "unlock, cross attacks, tick advance, rollback and re-inspect"),
        case("03_func_init_state", "functional", [
            "init 0 1",
            "state e1",
            "init 1000003 4",
            "state p1",
            "state e4",
            "query all",
            "init 999 12",
            "query alive",
            "stats",
            "rank 3",
            "quit",
        ], "repeated re-initialization with distinct seeds and counts"),
        case("04_func_act_damage", "functional", [
            "init 5 2",
            "unlock spear",
            "act p1 e1 spear",
            "act p1 e2 axe",
            "unlock axe",
            "add tank 500 12 9",
            "act p1 tank blade",
            "act p1 tank spear",
            "act e1 tank blade",
            "state tank",
            "stats",
            "undo 2",
            "state tank",
            "quit",
        ], "damage formula across weapons, defense soak and rollback"),
        case("05_func_step_regen", "functional", [
            "init 11 2",
            "step 1",
            "state e1",
            "step 3",
            "state p1",
            "query alive",
            "step 10",
            "query dead",
            "stats",
            "quit",
        ], "tick regeneration, enemy retaliation and death sweep"),
        case("06_func_undo_chain", "functional", [
            "init 3 2",
            "add hero 60 20 2",
            "act p1 e1 blade",
            "undo 1",
            "state e1",
            "undo 1",
            "state hero",
            "step 1",
            "undo 1",
            "query dead",
            "undo 5",
            "state p1",
            "quit",
        ], "incremental undo replay restores hp, ids and energy"),
        case("07_func_query_modes", "functional", [
            "init 8 3",
            "add alpha 30 9 1",
            "add beta 90 14 3",
            "act p1 e1 blade",
            "act p1 e1 blade",
            "act p1 e1 blade",
            "act p1 e1 blade",
            "act p1 e1 axe",
            "query all",
            "query alive",
            "query dead",
            "query hp 0 0",
            "query hp 30 90",
            "query hp 200 500",
            "quit",
        ], "every query predicate including empty range results"),
        case("08_func_rank_ties", "functional", [
            "init 21 3",
            "add b2 50 10 0",
            "add b1 50 10 0",
            "rank 1",
            "rank 2",
            "rank 10",
            "rank 1000",
            "act p1 e1 blade",
            "rank 3",
            "stats",
            "quit",
        ], "zero-score ties ordered by ascending id, k larger than roster"),
        case("09_func_unlock_points", "functional", [
            "init 2 3",
            "add killme 1 1 0",
            "act p1 killme blade",
            "unlock spear",
            "unlock axe",
            "unlock cannon",
            "unlock axe",
            "unlock blade",
            "stats",
            "undo 2",
            "stats",
            "quit",
        ], "kill bounty, unlock economy, already-owned and shortfall"),
        case("10_func_stats_median", "functional", [
            "init 13 1",
            "add m1 10 5 0",
            "add m2 20 5 0",
            "add m3 30 5 0",
            "add m4 40 5 0",
            "stats",
            "act p1 e1 blade",
            "stats",
            "step 1",
            "stats",
            "query dead",
            "quit",
        ], "even and odd median sweeps plus integer mean"),
    ]


def boundary_cases():
    return [
        case("11_edge_empty", "boundary", ["", "   ", "", "\t", "", ""],
             "whitespace-only stdin produces no output"),
        case("12_edge_thresholds", "boundary", [
            "init 5 1",
            "step 1",
            "add tank 100000 1 0",
            "act p1 tank blade", "act p1 tank blade", "act p1 tank blade",
            "act p1 tank blade", "act p1 tank blade", "act p1 tank blade",
            "act p1 tank blade", "act p1 tank blade", "act p1 tank blade",
            "act p1 tank blade",
            "act p1 tank blade",
            "act tank p1 blade",
            "query hp 1 1",
            "rank 1",
            "step 200",
            "stats",
            "undo 0",
            "quit",
        ], "energy exactly at cost, minimum damage clamp and sweep limits"),
        case("13_edge_zero_neg_extremes", "boundary", [
            "init 5 1",
            "add z0 0 5 0",
            "add neg -5 5 0",
            "add negdef 5 5 -1",
            "add big 100000 100000 100000",
            "act p1 p1 blade",
            "init -1 4",
            "init 5 0",
            "init 5 65",
            "step 0",
            "step 201",
            "step -3",
            "rank 0",
            "rank 1001",
            "rank -2",
            "query hp 5 1",
            "query hp -5 10",
            "undo -1",
            "undo 1000",
            "act p1 big blade",
            "state big",
            "stats",
            "quit",
        ], "zero, negative and oversized numeric arguments on every guard"),
        case("14_edge_single_and_ties", "boundary", [
            "init 77 1",
            "rank 1",
            "query all",
            "state e1",
            "act e1 p1 blade",
            "rank 3",
            "stats",
            "undo 1",
            "rank 3",
            "quit",
        ], "single fighter roster with symmetric zero-score ties"),
    ]


def control_cases():
    return [
        case("15_cf_early_exits", "control_flow", [
            "init 9 3",
            "act p1 e1 blade",
            "quit",
            "stats",
            "rank 3",
            "state p1",
        ], "quit terminates the loop before trailing commands"),
        case("16_cf_loop_continue_break", "control_flow", [
            "init 123 20",
            "step 1",
            "state p1",
            "query dead",
            "act e1 p1 blade",
            "undo 1",
            "state p1",
            "step 3",
            "query alive",
            "stats",
            "quit",
        ], "player death breaks the retaliation loop inside a tick"),
    ]


def error_cases():
    return [
        case("17_err_syntax_args", "error_handling", [
            "",
            "act p1 e1",
            "act p1 e1 blade extra",
            "add x 5 5",
            "add 9x 5 5 1",
            "add x 5a 5 1",
            "state",
            "state missing",
            "query",
            "query bogus",
            "query hp 1",
            "rank abc",
            "stats extra",
            "init 5",
            "step -1",
            "unlock nope",
            "INIT 3 2",
            "state P1",
            "act p1 e1 BLADE",
            "stats",
            "quit",
        ], "arity, type, identifier and case-sensitivity diagnostics"),
        case("18_err_domain_recovery", "error_handling", [
            "init 4 2",
            "add dup 10 5 1",
            "add dup 20 5 1",
            "act e9 p1 blade",
            "act p1 e1 cannon",
            "unlock axe",
            "unlock spear",
            "unlock axe",
            "step 400",
            "act p1 e1 blade",
            "state p1",
            "query dead",
            "rank 4",
            "stats",
            "quit",
        ], "domain failures interleaved with successful recovery commands"),
    ]


def stress_scale(rng):
    lines = ["init 11 6"]
    ids = []
    for index in range(1, 111):
        fid = "u%03d" % index
        ids.append(fid)
        lines.append("add %s %d %d %d" % (fid, 40 + rng.randrange(90), 6 + rng.randrange(14), rng.randrange(6)))
    for index in range(180):
        attacker = ids[index % len(ids)]
        target = ids[(index * 7 + 3) % len(ids)]
        weapon = ["blade", "spear", "axe", "cannon"][index % 4]
        lines.append("act %s %s %s" % (attacker, target, weapon))
        if index % 30 == 0:
            lines.append("unlock spear")
            lines.append("step 1")
    for index in range(60):
        lines.append("query hp %d %d" % (index, 200 - index))
        lines.append("rank %d" % (1 + index % 9))
        lines.append("stats")
    for index in range(40):
        lines.append("state %s" % ids[(index * 11) % len(ids)])
        lines.append("undo 1")
    lines.append("quit")
    return lines


def stress_churn(rng):
    lines = ["init 2026 5"]
    pool = ["p1"] + ["e%d" % index for index in range(1, 6)]
    counter = 0
    for index in range(300):
        pick = rng.randrange(100)
        if pick < 30:
            counter += 1
            fid = "c%02d" % (counter % 40)
            lines.append("add %s %d %d %d" % (fid, 10 + rng.randrange(80), 3 + rng.randrange(12), rng.randrange(4)))
            if fid not in pool:
                pool.append(fid)
        elif pick < 62:
            attacker = pool[rng.randrange(len(pool))]
            target = pool[rng.randrange(len(pool))]
            weapon = ["blade", "spear", "axe", "cannon"][rng.randrange(4)]
            lines.append("act %s %s %s" % (attacker, target, weapon))
        elif pick < 74:
            lines.append("step %d" % (1 + rng.randrange(3)))
        elif pick < 84:
            lines.append("undo %d" % (1 + rng.randrange(3)))
        elif pick < 90:
            lines.append("unlock %s" % ["spear", "axe", "cannon", "blade"][rng.randrange(4)])
        elif pick < 95:
            lines.append("query %s" % ["all", "alive", "dead"][rng.randrange(3)])
        elif pick < 98:
            lines.append("rank %d" % (1 + rng.randrange(6)))
        else:
            lines.append("state %s" % pool[rng.randrange(len(pool))])
    lines.append("rank 8")
    lines.append("stats")
    lines.append("quit")
    return lines


def build_cases():
    rng = random.Random(2026)
    cases = []
    cases.extend(basic_cases())
    cases.extend(boundary_cases())
    cases.extend(control_cases())
    cases.extend(error_cases())
    cases.append(case("19_stress_scale", "stress", stress_scale(rng),
                      "large roster with hundreds of interleaved commands"))
    cases.append(case("20_stress_adversarial_churn", "stress", stress_churn(rng),
                      "adversarial churn of add, act, undo, step and queries"))
    return cases


def write_outputs(cases):
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for item in cases:
        name = item["id"] + ".in"
        path = os.path.join(CASES_DIR, name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(item["lines"]) + "\n")
        entries.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(entries)


def main():
    cases = build_cases()
    total = write_outputs(cases)
    print("wrote %d cases" % total)


if __name__ == "__main__":
    main()
