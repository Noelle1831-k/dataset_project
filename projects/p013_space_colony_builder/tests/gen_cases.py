"""Deterministic generator for the semantic-preservation case suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(ROOT, "cases")
RNG = random.Random(2026)
CASES = []

TYPES = ["HAB", "MINE", "SOLAR", "FARM", "LAB"]
PLANETS = ["TERRA", "MARS", "EUROPA"]


def write_case(case_id, tag, description, lines):
    os.makedirs(CASE_DIR, exist_ok=True)
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    path = os.path.join(CASE_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def query_cycle():
    return ["QUERY STATE", "QUERY ALL", "QUERY TOP 4", "QUERY STATS"]


write_case("01_smoke_basic", "smoke", "Initialize Terra, build, advance and report.",
           ["INIT TERRA", "QUERY STATE", "BUILD FARM", "BUILD SOLAR",
            "STEP 4", "QUERY ALL", "QUERY TOP 3", "QUERY STATS", "QUIT"])

write_case("02_smoke_workflow", "smoke", "Mars workflow with filters and undo.",
           ["INIT MARS", "BUILD MINE", "BUILD SOLAR", "BUILD FARM",
            "STEP 6", "QUERY TYPE SOLAR", "QUERY GET 2", "QUERY TOP 5",
            "UNDO", "QUERY STATS", "QUIT"])

write_case("03_func_build_upgrade", "functional",
           "Repeated construction and upgrades across command boundaries.",
           ["INIT EUROPA", "BUILD MINE", "QUERY GET 2", "UPGRADE 2",
            "UPGRADE 2", "UPGRADE 2", "UPGRADE 2", "UPGRADE 2", "UPGRADE 2",
            "QUERY ALL", "QUERY STATS", "UNDO", "QUERY GET 2", "QUIT"])

write_case("04_func_resource_cycle", "functional",
           "Production, consumption and population growth over several ticks.",
           ["INIT TERRA", "BUILD FARM", "BUILD SOLAR", "BUILD MINE",
            "BUILD LAB", "QUERY STATE", "STEP 1", "QUERY STATE", "STEP 2",
            "QUERY STATE", "STEP 5", "QUERY STATE", "QUERY STATS", "QUIT"])

write_case("05_func_undo_replay", "functional",
           "Nested mutation history restored in reverse order.",
           ["INIT MARS", "BUILD SOLAR", "BUILD MINE", "UPGRADE 3",
            "STEP 4", "QUERY STATE", "UNDO", "QUERY GET 3", "UNDO",
            "UNDO", "QUERY STATE", "UNDO", "QUERY ALL", "UNDO", "UNDO",
            "QUERY STATE", "QUIT"])

write_case("06_func_query_filters", "functional",
           "Type filters, direct lookup and missing-id checks.",
           ["INIT TERRA", "BUILD HAB", "BUILD LAB", "BUILD LAB",
            "BUILD SOLAR", "QUERY TYPE LAB", "QUERY TYPE HAB",
            "QUERY TYPE MINE", "QUERY GET 1", "QUERY GET 6",
            "QUERY ALL", "QUERY TOP 6", "QUIT"])

write_case("07_func_ranking_ties", "functional",
           "Equal scores break by ascending id; higher levels win.",
           ["INIT TERRA", "BUILD LAB", "BUILD LAB", "BUILD SOLAR",
            "BUILD FARM", "UPGRADE 2", "UPGRADE 3", "QUERY TOP 6",
            "QUERY ALL", "QUERY STATS", "UNDO", "QUERY TOP 3", "QUIT"])

write_case("08_func_demolish_invariant", "functional",
           "Salvage removal, habitat capacity guard and rollback.",
           ["INIT TERRA", "BUILD FARM", "BUILD HAB", "DEMOLISH 2",
            "QUERY STATE", "DEMOLISH 1", "QUERY ALL", "UNDO",
            "QUERY STATE", "QUERY STATS", "QUIT"])

write_case("09_func_stats_aggregates", "functional",
           "Mean, lower median, dominant type and aggregate score.",
           ["INIT MARS", "BUILD HAB", "BUILD MINE", "BUILD MINE",
            "UPGRADE 1", "UPGRADE 3", "UPGRADE 3", "BUILD SOLAR",
            "UPGRADE 5", "QUERY STATS", "QUERY STATE", "QUERY TOP 8",
            "UNDO", "QUERY STATS", "QUIT"])

write_case("10_func_planet_hazards", "functional",
           "Mars dust storms and Europa cold snaps alter tick output.",
           ["INIT MARS", "BUILD SOLAR", "BUILD MINE", "BUILD FARM",
            "STEP 5", "QUERY STATE", "STEP 5", "QUERY STATE", "QUERY STATS",
            "INIT EUROPA", "BUILD FARM", "BUILD SOLAR", "BUILD LAB",
            "STEP 7", "QUERY STATE", "STEP 7", "QUERY STATE", "QUERY STATS",
            "QUIT"])

write_case("11_edge_empty", "boundary", "Whitespace-only input reaches EOF cleanly.",
           ["", "   ", "\t", "  \t  ", ""])

write_case("12_edge_thresholds", "boundary",
           "Exact resource affordability and one-unit-short failures.",
           ["INIT TERRA", "BUILD LAB", "BUILD LAB", "BUILD LAB",
            "BUILD LAB", "QUERY STATE", "UPGRADE 2", "BUILD FARM",
            "BUILD SOLAR", "BUILD HAB", "QUERY STATE", "QUERY STATS", "QUIT"])

write_case("13_edge_zero_neg_extremes", "boundary",
           "Zero population, depleted stocks, signed zero and negative bounds.",
           ["INIT MARS", "STEP 50", "QUERY STATE", "QUERY STATS",
            "STEP +0", "QUERY TOP -1", "UPGRADE 0", "STEP 1",
            "QUERY STATE", "QUERY ALL", "QUIT"])

write_case("14_edge_single_and_ties", "boundary",
           "One-item colony and repeated identical score candidates.",
           ["INIT EUROPA", "QUERY TOP 1", "BUILD LAB", "BUILD LAB",
            "BUILD LAB", "BUILD MINE", "QUERY TOP 2", "QUERY TOP 5",
            "QUERY TYPE LAB", "QUERY STATS", "QUIT"])

write_case("15_cf_early_exits", "control_flow",
           "Guard clauses, unknown commands and EOF without QUIT.",
           ["", "QUERY STATE", "BUILD FARM", "INIT TERRA", "BOGUS",
            "BUILD", "BUILD FARM EXTRA", "QUERY STATE", "QUERY BAD",
            "STEP 0", "STEP abc", "QUERY TYPE", "QUERY GET 1", ""])

write_case("16_cf_loop_continue_break", "control_flow",
           "Long tick loops, hazard branches and alternating recovery.",
           ["INIT EUROPA", "BUILD FARM", "BUILD SOLAR", "STEP 1",
            "STEP 2", "STEP 7", "QUERY STATE", "STEP 13", "QUERY STATE",
            "STEP 21", "QUERY STATS", "UNDO", "QUERY STATE", "STEP 50",
            "QUERY STATE", "QUIT"])

write_case("17_cf_alternating_recovery", "control_flow",
           "Failures interleaved with successful state transitions.",
           ["INIT TERRA", "NOPE", "BUILD FARM", "UPGRADE 99",
            "BUILD SOLAR", "STEP 2", "DEMOLISH 99", "STEP 1",
            "QUERY TOP 0", "BUILD MINE", "QUERY TOP 1", "UNDO",
            "UPGRADE 4", "QUERY GET 4", "UNDO", "QUERY STATE", "QUIT"])

write_case("18_err_syntax_args", "error_handling",
           "Missing, extra, nonnumeric and unknown-syntax arguments.",
           ["QUERY STATE", "INIT", "INIT TERRA EXTRA", "INIT MOON",
            "INIT TERRA", "BUILD", "BUILD FARM EXTRA", "BUILD ROCK",
            "UPGRADE", "UPGRADE x", "UPGRADE 1 x", "QUERY",
            "QUERY GET", "QUERY GET x", "QUERY TOP", "QUERY TOP x",
            "QUERY TYPE", "QUERY TYPE ROCK", "STEP", "STEP x",
            "UNDO x", "WHATEVER", "QUIT EXTRA", "QUIT"])

write_case("19_err_domain_recovery", "error_handling",
           "Resource, identity, level, capacity, range and undo failures.",
           ["INIT TERRA", "UNDO", "BUILD HAB", "UPGRADE 2", "UPGRADE 2",
            "UPGRADE 2", "UPGRADE 2", "UPGRADE 2", "UPGRADE 2",
            "DEMOLISH 1", "DEMOLISH 999", "STEP 51", "STEP -2",
            "QUERY TOP 129", "QUERY GET -1", "QUERY STATE", "BUILD SOLAR",
            "QUERY GET 3", "UNDO", "QUERY STATE", "QUIT"])

write_case("20_err_mixed_bad_then_good", "error_handling",
           "Every malformed branch is followed by a valid recovery command.",
           ["INIT MARS", "BUILD NOPE", "QUERY TYPE NOPE", "BUILD MINE",
            "QUERY STATE", "UPGRADE abc", "UPGRADE 2", "STEP nine",
            "STEP 3", "QUERY GET 77", "QUERY GET 2", "DEMOLISH 2",
            "DEMOLISH 2", "QUERY STATS", "UNDO", "QUERY ALL",
            "BOGUS", "STEP 1", "QUERY STATE", "QUIT"])

stress_lines = ["INIT TERRA"]
for _ in range(650):
    roll = RNG.randrange(100)
    if roll < 34:
        stress_lines.append("BUILD " + RNG.choice(TYPES))
    elif roll < 48:
        stress_lines.append("UPGRADE " + str(RNG.randrange(1, 40)))
    elif roll < 60:
        stress_lines.append("STEP " + str(RNG.randrange(1, 4)))
    elif roll < 68:
        stress_lines.append("DEMOLISH " + str(RNG.randrange(1, 40)))
    elif roll < 78:
        stress_lines.append("UNDO")
    elif roll < 88:
        stress_lines.append("QUERY TOP " + str(RNG.randrange(1, 9)))
    elif roll < 95:
        stress_lines.append("QUERY TYPE " + RNG.choice(TYPES))
    else:
        stress_lines.append(RNG.choice(["QUERY STATE", "QUERY STATS",
                                        "QUERY ALL"]))
stress_lines.append("QUIT")
write_case("21_stress_scale", "stress",
           "650 deterministic mixed commands at colony scale.", stress_lines)

churn_lines = ["INIT EUROPA", "BUILD SOLAR", "BUILD FARM", "BUILD LAB"]
for _ in range(700):
    roll = RNG.randrange(100)
    if roll < 30:
        churn_lines.append("BUILD " + RNG.choice(TYPES))
    elif roll < 43:
        churn_lines.append("UPGRADE " + str(RNG.randrange(1, 30)))
    elif roll < 53:
        churn_lines.append("STEP " + str(RNG.randrange(1, 6)))
    elif roll < 63:
        churn_lines.append("DEMOLISH " + str(RNG.randrange(1, 30)))
    elif roll < 77:
        churn_lines.append("UNDO")
    elif roll < 86:
        churn_lines.append("QUERY GET " + str(RNG.randrange(1, 30)))
    elif roll < 93:
        churn_lines.append("QUERY TOP " + str(RNG.randrange(1, 6)))
    else:
        churn_lines.append(RNG.choice(["QUERY STATE", "QUERY STATS",
                                        "QUERY TYPE HAB", "QUERY ALL"]))
churn_lines.append("QUIT")
write_case("22_stress_adversarial_churn", "stress",
           "700 interleaved add/update/delete/undo/query operations.", churn_lines)

manifest = {
    "schema_version": "2.0",
    "task_id": "p013_space_colony_builder",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated %d cases" % len(CASES))
