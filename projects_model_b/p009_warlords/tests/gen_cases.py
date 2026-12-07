"""Deterministic case generator for the Warlords Model-B cohort."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def write_case(case_id, tag, body, description):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(body).strip() + "\n"
    path = CASES / f"{case_id}.in"
    path.write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def fixed_cases():
    specs = []
    specs.append(write_case(
        "01_smoke_basic", "smoke",
        ["REGISTER 1 AURELIA PLAINS 100 50",
         "REGISTER 2 BORIN FOREST 50 25",
         "FILTER PLAINS 0",
         "LEADERBOARD 2",
         "EXIT"],
        "Register two rulers, filter one terrain and rank them."))
    specs.append(write_case(
        "02_smoke_workflow", "smoke",
        ["REGISTER 1 ALPHA PLAINS 500 100",
         "REGISTER 2 BETA HILLS 300 80",
         "RECRUIT 1 50", "UPGRADE 1", "MARCH 1 2 80",
         "ROLLBACK 1", "FILTER HILLS 0", "LEADERBOARD 2", "QUIT"],
        "Economy, march and single-step rollback across commands."))
    specs.append(write_case(
        "03_func_registry_lifecycle", "functional",
        ["REGISTER 10 LION PLAINS 200 100",
         "REGISTER 11 WOLF FOREST 100 60",
         "FILTER FOREST 0",
         "REGISTER 12 BEAR HILLS 0 0",
         "FILTER HILLS 0",
         "LEADERBOARD 10", "EXIT"],
        "Repository insertion and repeated filtered scans."))
    specs.append(write_case(
        "04_func_recruit_upgrade", "functional",
        ["REGISTER 20 ECON COAST 3000 100",
         "RECRUIT 20 100", "RECRUIT 20 100",
         "UPGRADE 20", "UPGRADE 20", "UPGRADE 20", "UPGRADE 20",
         "UPGRADE 20", "FILTER COAST 0", "EXIT"],
        "Repeated recruitment and the complete upgrade cost ladder."))
    specs.append(write_case(
        "05_func_march_victory", "functional",
        ["REGISTER 30 SPEAR PLAINS 100 200",
         "REGISTER 31 WALL FOREST 200 50",
         "MARCH 30 31 200",
         "FILTER PLAINS 0", "FILTER FOREST 0", "LEADERBOARD 5", "EXIT"],
        "Terrain-modified conquest, spoils and ruined-target filtering."))
    specs.append(write_case(
        "06_func_march_repel_tie", "functional",
        ["REGISTER 40 BLADE PLAINS 0 100",
         "REGISTER 41 SHIELD PLAINS 0 120",
         "MARCH 40 41 100",
         "MARCH 41 40 20",
         "FILTER PLAINS 0", "LEADERBOARD 2", "EXIT"],
        "Exact attack/defense tie is repelled, followed by a counter-march."))
    specs.append(write_case(
        "07_func_rollback_single", "functional",
        ["REGISTER 50 KEEP HILLS 2000 100",
         "RECRUIT 50 200", "UPGRADE 50",
         "ROLLBACK 2", "FILTER HILLS 0",
         "RECRUIT 50 50", "LEADERBOARD 1", "EXIT"],
        "Two snapshot reversals restore troops, gold and level."))
    specs.append(write_case(
        "08_func_rollback_chain", "functional",
        ["REGISTER 60 ONE PLAINS 100 100",
         "REGISTER 61 TWO HILLS 100 100",
         "REGISTER 62 THREE COAST 100 100",
         "RECRUIT 60 20", "UPGRADE 61", "MARCH 60 61 30",
         "ROLLBACK 3", "FILTER HILLS 0", "MARCH 60 61 30",
         "ROLLBACK 1", "LEADERBOARD 3", "EXIT"],
        "A three-entry LIFO replay crossing recruit, upgrade and battle."))
    specs.append(write_case(
        "09_func_filter_scan", "functional",
        ["REGISTER 70 A PLAINS 0 0",
         "REGISTER 71 B PLAINS 100 50",
         "REGISTER 72 C FOREST 200 40",
         "REGISTER 73 D DESERT 1000 100",
         "REGISTER 74 E HILLS 400 80",
         "FILTER PLAINS 0", "FILTER PLAINS 300",
         "FILTER FOREST 140", "FILTER COAST 0", "EXIT"],
        "Inclusive power thresholds and empty predicate results."))
    specs.append(write_case(
        "10_func_leaderboard_metrics", "functional",
        ["REGISTER 80 A PLAINS 0 100",
         "REGISTER 81 B FOREST 200 0",
         "REGISTER 82 C HILLS 100 50",
         "REGISTER 83 D DESERT 300 20",
         "REGISTER 84 E COAST 0 80",
         "LEADERBOARD 3", "LEADERBOARD 10",
         "ROLLBACK 1", "LEADERBOARD 2", "EXIT"],
        "Power ties, top-K truncation and integer mean/median summary."))
    specs.append(write_case(
        "11_edge_empty", "boundary",
        ["", "   ", "FILTER PLAINS 0", "LEADERBOARD 5",
         "ROLLBACK 1", "MARCH 1 2 1", "EXIT"],
        "Empty registry queries, blank-line skipping and empty journal."))
    specs.append(write_case(
        "12_edge_thresholds", "boundary",
        ["REGISTER 90 CAP PLAINS 5000 100",
         "RECRUIT 90 900", "RECRUIT 90 1", "UPGRADE 90",
         "RECRUIT 90 1", "RECRUIT 90 999", "RECRUIT 90 1",
         "REGISTER 91 COIN PLAINS 200 0", "UPGRADE 91",
         "UPGRADE 91",
         "REGISTER 92 WALL PLAINS 0 120",
         "REGISTER 93 RAM PLAINS 0 100",
         "MARCH 93 92 100", "EXIT"],
        "Exact capacity, exact gold cost and equal-score battle boundaries."))
    specs.append(write_case(
        "13_edge_zero_neg_extremes", "boundary",
        ["REGISTER 100 ZERO DESERT 0 0", "RECRUIT 100 1",
         "REGISTER 101 RICH COAST 99999 1000", "RECRUIT 101 1",
         "REGISTER 102 NEG PLAINS -1 50", "RECRUIT 102 -5",
         "UPGRADE 9999", "FILTER DESERT 0", "FILTER DESERT -1",
         "LEADERBOARD 11", "EXIT"],
        "Zero resources, maximum resources, negative numbers and missing IDs."))
    specs.append(write_case(
        "14_edge_single_and_ties", "boundary",
        ["REGISTER 110 SOLO HILLS 0 40",
         "FILTER HILLS 140", "FILTER HILLS 139",
         "REGISTER 111 TIE1 PLAINS 0 0",
         "REGISTER 112 TIE2 FOREST 200 0",
         "REGISTER 113 TIE3 DESERT 0 100",
         "LEADERBOARD 10", "ROLLBACK 1", "LEADERBOARD 10", "EXIT"],
        "Single-row scans, exact ties and deterministic ID ordering."))
    specs.append(write_case(
        "15_edge_capacity", "boundary",
        ["REGISTER 120 MAX PLAINS 10000 1000",
         "RECRUIT 120 1", "UPGRADE 120", "RECRUIT 120 1",
         "RECRUIT 120 999", "RECRUIT 120 1",
         "FILTER PLAINS 0", "LEADERBOARD 1", "EXIT"],
        "Capacity is checked before and after a level upgrade."))
    specs.append(write_case(
        "16_cf_early_exits", "control_flow",
        ["REGISTER 130 FIRST COAST 100 10",
         "EXIT", "REGISTER broken", "LEADERBOARD 0"],
        "EXIT short-circuits the input loop before trailing garbage."))
    specs.append(write_case(
        "17_cf_loop_continue_break", "control_flow",
        ["", "REGISTER 140 LOOP PLAINS 100 10", "",
         "BOGUS", "RECRUIT 140 5", "   ",
         "FILTER PLAINS 0", "UNKNOWN extra",
         "ROLLBACK 1", "QUIT", "MARCH bad"],
        "Blank and error lines are skipped while valid state continues."))
    specs.append(write_case(
        "18_cf_guarded_alternation", "control_flow",
        ["LEADERBOARD 0", "REGISTER 150 OK HILLS 100 10",
         "FILTER DESERT 999999", "FILTER HILLS 0",
         "UPGRADE 151", "RECRUIT 150 -1", "RECRUIT 150 1",
         "ROLLBACK 99", "ROLLBACK 1", "LEADERBOARD 1", "EXIT"],
        "Alternating guard failures and stateful recovery branches."))
    specs.append(write_case(
        "19_err_syntax_args", "error_handling",
        ["REGISTER", "REGISTER abc NAME PLAINS 1 1",
         "REGISTER 160 bad-name PLAINS 1 1",
         "REGISTER 161 GOOD WRONG 1 1",
         "REGISTER 162 GOOD PLAINS 1x 1",
         "REGISTER 163 GOOD PLAINS 1.5 1",
         "REGISTER 164 GOOD PLAINS 1 1001",
         "FILTER PLAINS", "FILTER PLAINS abc",
         "LEADERBOARD", "leaderboard 2", "WAT", "EXIT"],
        "Malformed arity, identifiers, names, terrains, floats and case."))
    specs.append(write_case(
        "20_err_domain_recovery", "error_handling",
        ["REGISTER 170 HOLD PLAINS 100 50",
         "REGISTER 170 DUP PLAINS 1 1",
         "RECRUIT 171 1", "UPGRADE 172",
         "RECRUIT 170 1000", "FILTER PLAINS 0",
         "REGISTER 173 FOE DESERT 20 10",
         "MARCH 170 173 100", "MARCH 170 173 10",
         "FILTER DESERT 0", "ROLLBACK 2", "FILTER PLAINS 0",
         "LEADERBOARD 5", "EXIT"],
        "Domain failures are followed by valid recovery and rollback."))
    return specs


def stress_scale():
    lines = []
    terrains = ["PLAINS", "FOREST", "HILLS", "DESERT", "COAST"]
    for ident in range(1, 13):
        terrain = terrains[(ident - 1) % len(terrains)]
        lines.append(f"REGISTER {ident} F{ident} {terrain} {1000 + ident * 73} {40 + ident * 5}")
    for step in range(560):
        action = RNG.randrange(6)
        ident = RNG.randint(1, 12)
        if action == 0:
            lines.append(f"RECRUIT {ident} {RNG.randint(1, 260)}")
        elif action == 1:
            lines.append(f"UPGRADE {ident}")
        elif action == 2:
            target = RNG.randint(1, 12)
            if target == ident:
                target = 1 if ident != 1 else 2
            lines.append(f"MARCH {ident} {target} {RNG.randint(1, 120)}")
        elif action == 3:
            lines.append(f"FILTER {terrains[RNG.randrange(5)]} {RNG.choice([0, 120, 250, 500])}")
        elif action == 4:
            lines.append(f"LEADERBOARD {RNG.randint(1, 10)}")
        else:
            lines.append(f"ROLLBACK {RNG.randint(1, 4)}")
        if step % 47 == 46:
            lines.append(f"LEADERBOARD {RNG.randint(1, 5)}")
    lines.extend(["FILTER PLAINS 0", "LEADERBOARD 10", "EXIT"])
    return write_case("21_stress_scale", "stress", lines,
                      "Hundreds of interleaved economy, battle and query commands.")


def stress_churn():
    lines = []
    terrains = ["PLAINS", "FOREST", "HILLS", "DESERT", "COAST"]
    for ident in range(200, 208):
        lines.append(f"REGISTER {ident} C{ident} {terrains[ident % 5]} 900 20")
    for cycle in range(42):
        ident = 300 + cycle
        terrain = terrains[cycle % 5]
        lines.append(f"REGISTER {ident} X{cycle} {terrain} {200 + cycle * 11} {10 + cycle}")
        lines.append(f"RECRUIT {ident} {1 + cycle % 19}")
        lines.append(f"UPGRADE {ident}")
        target = 200 + (cycle % 8)
        lines.append(f"MARCH {ident} {target} {5 + cycle % 13}")
        lines.append(f"FILTER {terrain} {cycle * 17}")
        lines.append(f"ROLLBACK {1 + cycle % 4}")
        lines.append(f"LEADERBOARD {1 + cycle % 6}")
        if cycle % 5 == 4:
            spare = 500 + cycle
            lines.append(f"REGISTER {spare} S{cycle} {terrain} 400 15")
            lines.append(f"ROLLBACK 1")
    lines.extend(["FILTER HILLS 0", "LEADERBOARD 10", "EXIT"])
    return write_case("22_stress_adversarial_churn", "stress", lines,
                      "Create, mutate, conquer, rollback and query churn cycles.")


def main():
    cases = fixed_cases()
    cases.append(stress_scale())
    cases.append(stress_churn())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p009_warlords",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} cases")


if __name__ == "__main__":
    main()
