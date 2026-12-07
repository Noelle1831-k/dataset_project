"""Deterministic 20-case semantic-preservation suite for Warzone Sniper."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
TASK_ID = "p397_warzone_sniper"

cases = []


def add_case(case_id, tag, lines, description):
    text = "\n".join(lines)
    if text:
        text += "\n"
    cases.append({
        "id": case_id, "tag": tag, "text": text,
        "description": description,
    })


def base_commands():
    return ["INIT 4 55", "ADD BRAVO 40 850 1500", "ADD ALPHA 70 400 3000"]


add_case("01_smoke_basic", "smoke", [
    "INIT -5 40", "ADD A1 50 600 2000", "QUERY 3 1000 20",
    "SHOT A1", "STATS", "QUIT",
], "Initialize, add one target, query it, shoot and summarize.")

add_case("02_smoke_workflow", "smoke", base_commands() + [
    "UPDATE BRAVO 60 700 2500", "QUERY 2 900 40", "SHOT ALPHA",
    "UNDO 1", "SHOT BRAVO", "STATS", "QUIT",
], "Full command workflow with update, ranking, shot and rollback.")

add_case("03_func_lifecycle", "functional", [
    "INIT 0 80", "ADD Z9 30 1000 900", "SHOT Z9", "ADD Z9 10 200 100",
    "UPDATE Z9 20 300 200", "ADD Z8 45 750 1200", "SHOT Z8",
    "QUERY 4 1500 1", "STATS", "QUIT",
], "Exercise add, hit, duplicate rejection, state rejection and a second add.")

add_case("04_func_ranking_ties", "functional", [
    "INIT 0 100", "ADD T1 50 500 1000", "ADD T2 50 500 1000",
    "ADD T3 50 500 1000", "ADD T4 40 500 1000", "ADD T0 60 900 500",
    "QUERY 10 1500 1", "QUERY 2 600 1", "QUERY 2 1500 55", "QUIT",
], "Verify score ordering and identifier tie-breaking across repeated keys.")

add_case("05_func_ballistics", "functional", [
    "INIT 10 80", "ADD HIT 50 800 2000", "ADD EDGE 50 920 1500",
    "ADD MISS 50 950 1200", "ADD LONG 50 1200 1000",
    "SHOT HIT", "SHOT EDGE", "SHOT MISS", "SHOT LONG", "STATS", "QUIT",
], "Exercise wind drift, visibility bonus, hit threshold and miss penalty.")

add_case("06_func_query_filters", "functional", [
    "INIT -8 60", "ADD A 10 100 500", "ADD B 90 100 500",
    "ADD C 50 400 2000", "ADD D 50 1499 2000", "ADD E 50 900 2000",
    "SHOT C", "QUERY 3 500 1", "QUERY 5 1500 1", "QUERY 1 1499 50",
    "QUERY 4 1000 50", "STATS", "QUIT",
], "Check distance, priority and active-status predicates with top-k limits.")

add_case("07_func_undo_replay", "functional", [
    "INIT 2 90", "ADD A 20 100 100", "ADD B 70 200 300",
    "UPDATE A 80 150 900", "SHOT A", "SHOT B", "UNDO 3",
    "QUERY 2 2000 1", "UNDO 2", "STATS", "QUIT",
], "Replay several snapshots and confirm state is restored exactly.")

add_case("08_func_stats_aggregates", "functional", [
    "INIT 0 100", "ADD ONE 10 100 100", "ADD TWO 20 200 200",
    "ADD THREE 30 300 300", "ADD FOUR 40 400 400", "SHOT THREE",
    "STATS", "QUERY 2 500 1", "STATS", "QUIT",
], "Validate totals, integer means, median distance and best-active reporting.")

add_case("09_func_init_reset", "functional", [
    "INIT -12 3", "ADD OLD 99 1500 9999", "SHOT OLD", "ADD OLD2 20 500 800",
    "INIT 15 50", "QUERY 2 1500 1", "STATS", "UNDO 1", "STATS", "QUIT",
], "A new INIT clears targets, counters and the undo stack.")

add_case("10_func_update_domain", "functional", [
    "INIT -3 77", "ADD K 1 1500 0", "UPDATE K 100 1 10000",
    "UPDATE K 100 1 10000", "SHOT K", "UPDATE K 2 2 2",
    "QUERY 1 10 100", "STATS", "QUIT",
], "Update extreme valid fields, neutralization and post-shot guards.")

# Boundary coverage
add_case("11_edge_empty", "boundary", ["", "   ", "\t", "  \t  "],
         "Empty and whitespace-only input must produce no output.")

add_case("12_edge_thresholds", "boundary", [
    "INIT 0 100", "ADD A 1 1000 0", "ADD B 1 1025 0",
    "ADD C 1 1026 0", "ADD D 1 1200 0", "ADD E 1 1201 0",
    "SHOT A", "SHOT B", "SHOT C", "SHOT D", "SHOT E",
    "QUERY 1 1025 1", "QUERY 1 1026 1", "QUIT",
], "Sweep the exact effective-range and distance boundaries.")

add_case("13_edge_zero_neg_extremes", "boundary", [
    "INIT -20 1", "ADD A 1 1500 0", "ADD B 100 1 0",
    "ADD C 50 2 10000", "QUERY 1 1 100", "SHOT B", "STATS",
    "SHOT A", "SHOT C", "STATS", "QUIT",
], "Negative wind, minimum visibility, zero values and extreme scores.")

add_case("14_edge_single_and_ties", "boundary", [
    "INIT 20 100", "ADD SOLO 50 500 1000", "QUERY 1 500 50",
    "QUERY 2 500 50", "UPDATE SOLO 50 500 1000", "SHOT SOLO",
    "QUERY 3 1500 1", "STATS", "QUIT",
], "Single target, duplicate ranking keys and an empty result after a hit.")

add_case("15_cf_early_exits", "control_flow", [
    "", "STATS", "ADD X 1 1 1", "INIT 0 100", "QUIT",
    "ADD NEVER 1 1 1", "SHOT NEVER", "STATS",
], "Guard clauses reject pre-init commands and QUIT exits before later input.")

add_case("16_cf_loop_continue_break", "control_flow", [
    "INIT -7 35", "ADD A 5 100 10", "ADD B 25 200 20",
    "ADD C 45 300 30", "ADD D 65 400 40", "ADD E 85 500 50",
    "QUERY 9 450 1", "QUERY 2 450 25", "QUERY 3 250 1",
    "UPDATE B 75 250 90", "QUERY 2 350 20", "SHOT E", "UNDO 1",
    "SHOT E", "STATS", "QUIT",
], "Filter loops with continue paths, alternating predicates and undo.")

add_case("17_err_syntax_args", "error_handling", [
    "BOGUS", "INIT", "INIT one two", "INIT -99 0", "INIT 0 100",
    "ADD", "ADD A 1 2", "ADD bad!id 1 2 3", "ADD A x 2 3",
    "ADD A 1 2 99999", "ADD GOOD 10 300 500", "QUERY",
    "QUERY 0 10 1", "QUERY 1 0 1", "QUERY 1 10 101",
    "QUERY 1 500 1", "STATS", "QUIT",
], "Malformed command forms followed by valid recovery commands.")

add_case("18_err_domain_recovery", "error_handling", [
    "QUERY 1 1500 1", "INIT 20 1", "ADD FAR1 1 1500 0",
    "ADD FAR2 2 1500 0", "ADD FAR3 3 1500 0", "ADD FAR4 4 1500 0",
    "ADD FAR5 5 1500 0", "SHOT FAR1", "SHOT FAR2", "SHOT FAR3",
    "SHOT FAR4", "SHOT FAR5", "SHOT FAR1", "ADD NEW 9 9 9",
    "STATS", "UNDO 1", "ADD NEW 9 9 9", "SHOT NEW", "STATS", "QUIT",
], "Miss until mission failure, then prove UNDO restores a usable state.")

# Deterministic stress coverage
rng = random.Random(2026)
scale = ["INIT 5 50"]
ids = ["T%03d" % i for i in range(60)]
for i, target_id in enumerate(ids):
    priority = (i * 7) % 100 + 1
    distance = (i * 29) % 1400 + 50
    value = (i * 113) % 9000
    scale.append("ADD %s %d %d %d" % (target_id, priority, distance, value))
for step in range(450):
    target_id = ids[(step * 17 + 3) % 60]
    if step % 11 == 0:
        scale.append("SHOT %s" % target_id)
    elif step % 11 == 1:
        scale.append("UNDO 1")
    elif step % 11 in (2, 3):
        scale.append("QUERY %d %d %d" %
                     (rng.randint(1, 8), rng.randint(100, 1500),
                      rng.randint(1, 80)))
    elif step % 11 in (4, 5, 6):
        scale.append("UPDATE %s %d %d %d" %
                     (target_id, rng.randint(1, 100), rng.randint(1, 1500),
                      rng.randint(0, 10000)))
    elif step % 11 in (7, 8):
        scale.append("STATS")
    else:
        scale.append("QUERY 4 1500 1")
scale.append("STATS")
scale.append("QUIT")
add_case("19_stress_scale", "stress", scale,
         "Sixty targets and hundreds of interleaved ranked queries and reports.")

churn = ["INIT -9 42"]
for i in range(35):
    churn.append("ADD C%02d %d %d %d" %
                 (i, rng.randint(1, 100), rng.randint(10, 1300),
                  rng.randint(0, 8000)))
for step in range(330):
    ident = "C%02d" % rng.randint(0, 34)
    action = rng.randint(0, 9)
    if action <= 2:
        churn.append("UPDATE %s %d %d %d" %
                     (ident, rng.randint(1, 100), rng.randint(1, 1400),
                      rng.randint(0, 10000)))
    elif action <= 5:
        churn.append("SHOT %s" % ident)
    elif action == 6:
        churn.append("UNDO %d" % rng.randint(1, 3))
    elif action == 7:
        churn.append("QUERY %d %d %d" %
                     (rng.randint(1, 6), rng.randint(50, 1500),
                      rng.randint(1, 80)))
    elif action == 8:
        churn.append("STATS")
    else:
        churn.append("ADD D%02d %d %d %d" %
                     (step % 35, rng.randint(1, 100), rng.randint(1, 1400),
                      rng.randint(0, 9000)))
churn.append("QUERY 5 1500 1")
churn.append("STATS")
churn.append("QUIT")
add_case("20_stress_adversarial_churn", "stress", churn,
         "Long mixed add/update/shot/undo/query churn with overlapping identifiers.")


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for case in cases:
        in_name = case["id"] + ".in"
        in_path = os.path.join(CASES_DIR, in_name)
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest_cases.append({
            "id": case["id"], "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0, "timeout_ms": 2500,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0", "task_id": TASK_ID,
        "default_timeout_ms": 2500, "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    main()
