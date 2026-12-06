import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
TYPES = ("HAB", "LAB", "MINE", "REACTOR", "FARM")


def add(case_id, tag, body, description):
    text = body.strip("\n")
    if text:
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def basic_cases():
    return [
        add("01_smoke_basic", "smoke", """
INIT MARS 200 100

BUILD HAB
BUILD MINE
REPORT

STEP 2
REPORT
QUIT
""", "Initialize, build two structures, advance and report."),
        add("02_smoke_workflow", "smoke", """
INIT EUROPA 300 120
BUILD LAB
UPGRADE 1
BUILD REACTOR
BUILD FARM
STEP 3
REPORT
UNDO
REPORT
QUIT
""", "Full build-upgrade-step-report-rollback smoke workflow."),
    ]


def functional_cases():
    return [
        add("03_func_all_types", "functional", """
INIT TITAN 500 250
BUILD HAB
BUILD LAB
BUILD MINE
BUILD REACTOR
BUILD FARM
REPORT
STEP 4
REPORT FARM
""", "Every structure type participates in production."),
        add("04_func_upgrade_limit", "functional", """
INIT MARS 600 300
BUILD HAB
UPGRADE 1
UPGRADE 1
UPGRADE 1
UPGRADE 1
UPGRADE 1
REPORT HAB
QUIT
""", "Upgrade costs scale and level five is the hard limit."),
        add("05_func_demolish_salvage", "functional", """
INIT EUROPA 300 150
BUILD MINE
UPGRADE 1
DEMOLISH 1
REPORT
DEMOLISH 1
DEMOLISH 99
""", "Demolition returns floored salvage and frees an id."),
        add("06_func_step_economy", "functional", """
INIT MARS 250 120
BUILD REACTOR
BUILD FARM
BUILD HAB
STEP 5
REPORT
STEP 3
REPORT REACTOR
""", "Population, food, energy and credit economy across ticks."),
        add("07_func_undo_chain", "functional", """
INIT TITAN 260 130
BUILD HAB
UPGRADE 1
STEP 2
BUILD FARM
UNDO
UNDO
UNDO
UNDO
UNDO
REPORT
""", "Four successful mutations and one failed undo are replayed."),
        add("08_func_report_filter", "functional", """
INIT EUROPA 420 180
BUILD LAB
BUILD LAB
BUILD HAB
BUILD MINE
BUILD FARM
UPGRADE 2
REPORT LAB
REPORT HAB
REPORT FARM
REPORT
""", "Type filtering and aggregate reports cover empty matches."),
        add("09_func_ranking_ties", "functional", """
INIT MARS 500 260
BUILD MINE
BUILD MINE
BUILD MINE
UPGRADE 2
UPGRADE 3
UPGRADE 1
REPORT
REPORT MINE
""", "Equal level/output pairs break ties by ascending id."),
        add("10_func_planet_modifiers", "functional", """
INIT MARS 150 80
BUILD MINE
STEP 1
REPORT
INIT EUROPA 150 80
BUILD LAB
STEP 1
REPORT
INIT TITAN 150 80
BUILD REACTOR
STEP 1
REPORT
""", "Planet-specific per-level output bonuses differ from base."),
        add("11_func_cross_state", "functional", """
INIT TITAN 240 120
BUILD REACTOR
STEP 2
BUILD HAB
STEP 3
DEMOLISH 1
STEP 1
UNDO
UNDO
UNDO
REPORT
""", "History snapshots span builds, ticks, demolitions and rollbacks."),
    ]


def boundary_cases():
    return [
        add("12_edge_empty", "boundary", """

   
REPORT
UNDO
QUIT
""", "Whitespace and blank lines do nothing; empty state errors."),
        add("13_edge_thresholds", "boundary", """
INIT MARS 30 10
BUILD HAB
STEP 0
STEP 51
STEP -1
BUILD HAB
INIT MARS 29 10
BUILD HAB
STEP 1
STEP 50
""", "Exact funds, tick bounds and upper simulation limit."),
        add("14_edge_zero_neg_extremes", "boundary", """
INIT MARS 0 0
BUILD FARM
UPGRADE 1
DEMOLISH 1
STEP 50
REPORT
INIT TITAN 100000000 100000000
BUILD REACTOR
STEP 50
REPORT
""", "Zero resources, starving colony and maximum safe integers."),
        add("15_edge_single_and_ties", "boundary", """
INIT MARS 200 100
BUILD MINE
REPORT
UPGRADE 1
REPORT
BUILD MINE
BUILD MINE
REPORT MINE
""", "Single structure, repeated equal structures and id tie-breaks."),
    ]


def control_flow_cases():
    return [
        add("16_cf_early_exits", "control_flow", """
QUIT extra
BOGUS
BUILD
BUILD HAB
INIT
INIT NOPE 10 10
UPGRADE
REPORT A B
INIT MARS 80 40
BUILD HAB
STEP
STEP 1
REPORT ALL
""", "Guard clauses, early errors and recovery on the same stream."),
        add("17_cf_loop_continue_break", "control_flow", """
INIT EUROPA 200 120
BUILD LAB
UPGRADE 9
UPGRADE 1
DEMOLISH 9
DEMOLISH 1
BUILD FARM
STEP 2
UPGRADE 1
STEP 3
UNDO
REPORT LAB
STEP 4
REPORT
""", "Mixed successes and failures exercise continue/break routing."),
    ]


def error_cases():
    return [
        add("18_err_syntax_args", "error_handling", """
INIT
INIT MARS
INIT MARS 1
INIT MARS 1 2 3
BUILD
BUILD HAB EXTRA
UPGRADE
UPGRADE abc
DEMOLISH
STEP
STEP abc
STEP 1.5
UNDO extra
REPORT HAB EXTRA
""", "Arity, type and malformed-integer validation."),
        add("19_err_domain_recovery", "error_handling", """
INIT JUPITER 100 50
BUILD DOME
INIT MARS 100 50
BUILD HAB
BUILD HAB
BUILD HAB
BUILD HAB
DEMOLISH 7
UPGRADE 1
UPGRADE 1
UPGRADE 1
UPGRADE 1
UPGRADE 1
UPGRADE 1
REPORT
UNDO
REPORT
""", "Domain errors followed by valid recovery and undo."),
    ]


def stress_cases():
    rng = random.Random(2026)
    parts = ["INIT MARS 100000000 100000000"]
    for step in range(650):
        choice = rng.randrange(100)
        if choice < 38:
            parts.append("BUILD " + TYPES[rng.randrange(5)])
        elif choice < 62:
            parts.append("UPGRADE " + str(rng.randrange(1, 16)))
        elif choice < 72:
            parts.append("STEP " + str(rng.randrange(1, 7)))
        elif choice < 82:
            parts.append("DEMOLISH " + str(rng.randrange(1, 16)))
        elif choice < 92:
            parts.append("UNDO")
        else:
            parts.append("REPORT " + TYPES[rng.randrange(5)])
        if step % 97 == 0:
            parts.append("")
    stress_one = "\n".join(parts)

    rng = random.Random(2027)
    parts = ["INIT TITAN 100000 100000"]
    for step in range(550):
        choice = rng.randrange(100)
        if choice < 22:
            parts.append("BUILD " + TYPES[rng.randrange(5)])
        elif choice < 42:
            parts.append("UPGRADE " + str(rng.randrange(1, 12)))
        elif choice < 58:
            parts.append("DEMOLISH " + str(rng.randrange(1, 12)))
        elif choice < 72:
            parts.append("STEP " + str(rng.randrange(1, 4)))
        elif choice < 87:
            parts.append("UNDO")
        elif choice < 95:
            parts.append("REPORT ALL")
        else:
            parts.append("REPORT " + TYPES[rng.randrange(5)])
    stress_two = "\n".join(parts)
    return [
        add("20_stress_scale", "stress", stress_one, "650 deterministic mixed operations."),
        add("21_stress_adversarial_churn", "stress", stress_two,
            "550 interleaved adds, upgrades, deletes, steps and undos."),
    ]


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = []
    cases.extend(basic_cases())
    cases.extend(functional_cases())
    cases.extend(boundary_cases())
    cases.extend(control_flow_cases())
    cases.extend(error_cases())
    cases.extend(stress_cases())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p014_space_colony_manager",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
