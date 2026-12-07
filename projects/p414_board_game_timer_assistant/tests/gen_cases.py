import json
import os
import random

BASE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(BASE, "tests", "cases")
MANIFEST = os.path.join(BASE, "tests", "manifest.json")

CASES = []


def add_case(case_id, tag, lines, description):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "lines": lines,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", [
    "INIT 2 60000 0 10000",
    "TICK 5000",
    "STATUS",
    "RANK",
    "STATS",
    "QUIT",
], "Initialize two clocks, tick, inspect status, order and aggregates.")

add_case("02_smoke_workflow", "smoke", [
    "INIT 3 120000 10000 15000",
    "NAME 2 Alice",
    "NAME 3 Bob",
    "TICK 45000",
    "NEXT",
    "TICK 20000",
    "PAUSE",
    "STATUS",
    "RESUME",
    "NEXT",
    "RANK",
    "STATS",
], "Renaming, ticking, turn rotation and pause/resume in one session.")

add_case("03_func_names_status", "functional", [
    "INIT 3 90000 0 5000",
    "NAME 1 Red",
    "NAME 2 Blue",
    "NAME 3 Green",
    "STATUS",
    "NAME 4 Cara",
    "NAME 0 Zed",
    "NAME 1 bad!",
    "NAME abc Zed",
    "NAME 2 A_1",
    "STATUS",
], "Player naming and player-id validation with recoveries.")

add_case("04_func_tick_clamp", "functional", [
    "INIT 2 5000 0 1000",
    "TICK 3",
    "TICK 999999",
    "TICK 1",
    "STATUS",
    "NEXT",
    "TICK 5000",
    "TICK 0",
    "TICK 100",
    "STATUS",
    "RANK",
], "Oversized ticks clamp at zero and exhausted clocks reject ticks.")

add_case("05_func_increment_rotation", "functional", [
    "INIT 4 10000 2000 1000",
    "TICK 2000",
    "NEXT",
    "TICK 3000",
    "NEXT",
    "TICK 4000",
    "NEXT",
    "TICK 1000",
    "NEXT",
    "STATUS",
    "RANK",
    "STATS",
], "Increments are added on turn exit and active rotates four ways.")

add_case("06_func_pause_resume", "functional", [
    "INIT 2 20000 0 1000",
    "PAUSE",
    "PAUSE",
    "TICK 4000",
    "STATUS",
    "RESUME",
    "TICK 4000",
    "RESUME",
    "PAUSE",
    "TICK 0",
    "STATUS",
], "Pause blocks ticks and duplicate resume/pause transitions error.")

add_case("07_func_undo_chain", "functional", [
    "INIT 2 8000 0 1000",
    "TICK 2000",
    "NAME 1 A",
    "NEXT",
    "UNDO",
    "UNDO",
    "STATUS",
    "RANK",
    "UNDO",
    "UNDO",
    "UNDO",
], "Nested undo walks backward through next, name and tick snapshots.")

add_case("08_func_rank_tiebreak", "functional", [
    "INIT 4 10000 0 500",
    "TICK 1000",
    "NEXT",
    "TICK 3000",
    "NEXT",
    "TICK 3000",
    "NEXT",
    "TICK 1000",
    "NEXT",
    "RANK",
    "STATS",
], "Ranking orders by remaining descending, then used ascending, then id.")

add_case("09_func_stats_even", "functional", [
    "INIT 4 10000 0 1000",
    "TICK 1000",
    "NEXT",
    "TICK 1500",
    "NEXT",
    "TICK 3000",
    "NEXT",
    "TICK 5000",
    "NEXT",
    "STATS",
    "RANK",
], "Even-count median uses integer floor of the two middle remainders.")

add_case("10_func_alert_crossing", "functional", [
    "INIT 2 5000 0 1000",
    "TICK 4000",
    "TICK 1",
    "TICK 100",
    "STATUS",
    "NEXT",
    "TICK 4000",
    "STATS",
    "TICK 1000",
    "STATUS",
], "Alerts fire only when crossing the threshold from above.")

add_case("11_edge_empty", "boundary", [
    "",
    "   ",
    "\t",
    "QUIT",
], "Empty and whitespace-only input produces no output.")

add_case("12_edge_thresholds", "boundary", [
    "INIT 1 5000 0 1000",
    "TICK 3999",
    "TICK 1",
    "TICK 0",
    "TICK 1",
    "STATUS",
    "STATS",
    "NEXT",
    "STATS",
], "Exact threshold equality, one millisecond above and below.")

add_case("13_edge_zero_neg_extremes", "boundary", [
    "INIT 2 1000 0 0",
    "TICK 0",
    "TICK -5",
    "TICK -1",
    "TICK 86400001",
    "NAME -1 Bad",
    "NAME 99 Far",
    "INIT 0 1000 0 0",
    "INIT 12 86400000 600000 86400000",
    "TICK 999999999",
    "NEXT",
], "Zero ticks, negative arguments and numeric boundary values.")

add_case("14_edge_single_and_ties", "boundary", [
    "INIT 1 7000 0 2000",
    "TICK 3000",
    "NEXT",
    "STATUS",
    "RANK",
    "STATS",
    "NEXT",
    "TICK 4000",
    "STATS",
    "INIT 2 7000 0 1000",
    "TICK 0",
    "NEXT",
    "RANK",
], "Single-player rotation and a two-player all-equal tie.")

control_lines = [
    "STATUS",
    "RANK",
    "TICK 5",
    "INIT 2 10000 0 1000",
    "STATUS",
    "QUIT",
    "STATUS",
]
add_case("15_cf_early_exits", "control_flow", control_lines,
         "Uninitialized guards and QUIT termination before later lines.")

loop_lines = ["INIT 12 20000 500 1000"]
for rnd in range(3):
    for seat in range(12):
        loop_lines.append("TICK %d" % (500 + rnd * 100 + seat * 10))
        loop_lines.append("NEXT")
        if seat % 4 == 0:
            loop_lines.append("STATUS")
loop_lines.append("RANK")
loop_lines.append("STATS")
add_case("16_cf_loop_continue_break", "control_flow", loop_lines,
         "Twelve-seat wraparound loop with alternating status checkpoints.")

add_case("17_err_syntax_args", "error_handling", [
    "INIT",
    "INIT x 10 0 0",
    "INIT 2 0 0 0",
    "INIT 3 10000 700000 100",
    "STATUS extra",
    "TICK",
    "TICK fast",
    "TICK 86400001",
    "PAUSE extra",
    "NAME",
    "NAME abc Zed",
    "UNKNOWN foo",
    "INIT 2 10000 1000 1000",
    "STATUS",
], "Malformed arity, type, range and unknown-command diagnostics.")

add_case("18_err_domain_recovery", "error_handling", [
    "INIT 3 12000 1000 2000",
    "NAME 5 X",
    "NAME 1",
    "NAME 1 ok_name",
    "TICK -1",
    "TICK 999999",
    "TICK",
    "PAUSE",
    "TICK 3000",
    "RESUME",
    "RESUME",
    "TICK 2000",
    "NEXT",
    "UNDO",
    "STATUS",
    "STATS",
], "Domain errors followed by successful recovery and rollback.")

rng = random.Random(2026)
scale_lines = ["INIT 6 90000 3000 12000"]
for index in range(615):
    pick = rng.randrange(100)
    if index % 43 == 0:
        scale_lines.append("RESUME")
    elif pick < 55:
        scale_lines.append("TICK %d" % rng.randrange(0, 4200))
    elif pick < 73:
        scale_lines.append("NEXT")
    elif pick < 79:
        scale_lines.append("PAUSE")
    elif pick < 85:
        scale_lines.append("UNDO")
    elif pick < 93:
        scale_lines.append("STATUS")
    elif pick < 98:
        scale_lines.append("RANK")
    else:
        scale_lines.append("STATS")
add_case("19_stress_scale", "stress", scale_lines,
         "Large deterministic mix of ticks, rotations and reports.")

churn_lines = ["INIT 4 50000 2500 8000"]
churn_rng = random.Random(2026)
for index in range(640):
    pick = churn_rng.randrange(100)
    if pick < 42:
        name = "N%d_%d" % (churn_rng.randrange(1, 5), index % 7)
        churn_lines.append("NAME %d %s" % (churn_rng.randrange(1, 6), name))
    elif pick < 72:
        churn_lines.append("TICK %d" % churn_rng.randrange(0, 3200))
    elif pick < 84:
        churn_lines.append("NEXT")
    elif pick < 92:
        churn_lines.append("UNDO")
    elif pick < 96:
        churn_lines.append("PAUSE")
    elif pick < 99:
        churn_lines.append("RESUME")
    else:
        churn_lines.append("STATS")
add_case("20_stress_adversarial_churn", "stress", churn_lines,
         "Interleaved renames, ticks, undo and state transitions at scale.")


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        case_id = case["id"]
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        text = "\n".join(case["lines"]) + "\n"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest_cases.append({
            "id": case_id,
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p414_board_game_timer_assistant",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
