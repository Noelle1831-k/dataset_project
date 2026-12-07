"""Generate deterministic semantic-preservation cases for the note trainer."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
CASES = []


def add_case(name, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = os.path.join(CASES_DIR, name + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", "Add two exercises, answer, and print stats", [
    "ADD 1 0 7 1", "ADD 2 3 4 2", "ANSWER 1 7", "ANSWER 2 9",
    "STATS", "QUIT",
])
add_case("02_smoke_workflow", "smoke", "Update an exercise, rank, undo and replay", [
    "ADD 10 2 5 3", "ADD 11 9 3 4", "ANSWER 10 7", "UPDATE 10 4 6 2",
    "ANSWER 10 10", "RANK 1 5 2", "UNDO", "ANSWER 10 10", "STATS", "QUIT",
])

add_case("03_func_add_answer", "functional", "Create several exercises and submit correct and wrong pitches", [
    "ADD 1 0 1 1", "ADD 2 11 1 2", "ADD 3 5 7 3",
    "ANSWER 1 1", "ANSWER 1 0", "ANSWER 2 0", "ANSWER 3 0",
    "ANSWER 3 12", "STATS", "RANK 1 5 3", "QUIT",
])
add_case("04_func_update", "functional", "Updates replace content but preserve attempt counters", [
    "ADD 4 0 3 2", "ANSWER 4 3", "UPDATE 4 2 4 4", "ANSWER 4 6",
    "UPDATE 4 7 2 1", "RANK 1 5 0", "UNDO", "ANSWER 4 6", "STATS", "QUIT",
])
add_case("05_func_delete", "functional", "Delete removes ranking entries and undo restores them", [
    "ADD 5 1 2 1", "ADD 6 2 3 2", "ANSWER 5 3", "DELETE 5",
    "STATS", "RANK 1 5 0", "DELETE 5", "UNDO", "STATS", "QUIT",
])
add_case("06_func_undo", "functional", "Long inverse-history chain across all mutation kinds", [
    "ADD 7 0 5 1", "ADD 8 1 5 2", "UNDO", "ADD 8 1 5 2",
    "ANSWER 8 6", "UNDO", "UPDATE 8 3 4 3", "UNDO",
    "DELETE 8", "UNDO", "ANSWER 8 6", "RANK 1 5 2",
    "UNDO", "UNDO", "UNDO", "STATS", "QUIT",
])
add_case("07_func_rank", "functional", "Accuracy, attempts and id tie-breaking in top-k ranking", [
    "ADD 1 0 2 2", "ADD 2 1 2 3", "ADD 3 2 2 1",
    "ADD 4 3 2 2", "ADD 5 4 2 3",
    "ANSWER 1 2", "ANSWER 1 2", "ANSWER 1 9", "ANSWER 1 2",
    "ANSWER 2 3", "ANSWER 2 3", "ANSWER 2 9",
    "ANSWER 3 4", "ANSWER 3 9", "ANSWER 4 5", "ANSWER 4 5", "ANSWER 4 5",
    "ANSWER 5 6", "RANK 1 5 3", "RANK 2 4 0", "RANK 3 3 1",
    "RANK 1 5 9", "QUIT",
])
add_case("08_func_stats", "functional", "Aggregate totals, integer accuracy and average difficulty", [
    "STATS", "ADD 20 5 4 1", "ADD 21 7 5 5",
    "ANSWER 20 9", "ANSWER 20 9", "ANSWER 20 0",
    "ANSWER 21 0", "ANSWER 21 0", "UPDATE 20 1 1 2",
    "STATS", "RANK 1 2 0", "DELETE 21", "STATS", "QUIT",
])
add_case("09_func_cross_state", "functional", "Interleaved mutations and reports preserve invariants", [
    "ADD 30 0 12 1", "ADD 31 1 11 5", "ANSWER 30 0", "ANSWER 31 0",
    "UPDATE 30 11 1 3", "ANSWER 30 0", "RANK 1 5 2",
    "DELETE 31", "UNDO", "ANSWER 31 0", "STATS",
    "UPDATE 30 0 12 1", "ANSWER 30 0", "RANK 3 5 0", "QUIT",
])
add_case("10_func_batch_recovery", "functional", "A batch of valid work mixed with recoverable mistakes", [
    "ADD 40 2 3 4", "ADD 41 4 5 4", "ANSWER 40 5", "ANSWER 40 5",
    "ANSWER 41 9", "UPDATE 41 4 1 2", "ANSWER 41 5",
    "DELETE 40", "UNDO", "UNDO", "ANSWER 40 5",
    "RANK 2 4 2", "STATS", "ADD 40 2 3 4", "DELETE 40", "STATS", "QUIT",
])

add_case("11_edge_empty", "boundary", "Whitespace-only input produces no output", ["", "   ", "\t", ""])
add_case("12_edge_thresholds", "boundary", "Exact lower and upper bounds and immediate out-of-range values", [
    "ADD 1 0 1 1", "ADD 999999 11 12 5",
    "ADD 0 0 1 1", "ADD 1 12 1 1", "ADD 1 0 0 1", "ADD 1 0 1 0",
    "ADD 1 0 1 6", "ADD 1 0 13 1", "ADD 1000000 0 1 1",
    "ANSWER 1 1", "ANSWER 1 11", "ANSWER 1 12", "ANSWER 1 -1",
    "RANK 1 5 2", "RANK 0 5 2", "RANK 1 6 2", "RANK 2 1 2",
    "RANK 1 5 100001", "RANK 1 5 0", "STATS", "QUIT",
])
add_case("13_edge_zero_neg_extremes", "boundary", "Signed and oversized integers are rejected without crashing", [
    "ADD -1 0 1 1", "ADD 2 -1 1 1", "ADD 2 0 -1 1", "ADD 2 0 1 -1",
    "ADD 999999999999999999999 0 1 1", "ADD 3 +0 +1 +2",
    "ANSWER 3 +2", "ANSWER -3 2", "ANSWER 3 999999999999999999",
    "RANK -1 5 0", "RANK 1 5 -1", "UNDO", "ADD 4 1 1 1",
    "UNDO", "STATS", "QUIT",
])
add_case("14_edge_single_and_ties", "boundary", "Single-record rankings and duplicate-key tie ordering", [
    "ADD 9 0 5 4", "RANK 1 5 0", "RANK 4 4 1", "RANK 1 3 0",
    "ADD 8 1 4 4", "ADD 7 2 3 4", "ANSWER 9 5", "ANSWER 8 5",
    "ANSWER 7 5", "RANK 4 4 3", "RANK 4 4 1", "STATS", "QUIT",
])

add_case("15_cf_early_exits", "control_flow", "QUIT terminates before trailing lines are evaluated", [
    "ADD 50 4 2 2", "ANSWER 50 6", "QUIT",
    "ADD 51 0 1 1", "DELETE 50", "STATS", "NOPE",
])
add_case("16_cf_loop_continue_break", "control_flow", "Invalid lines are skipped while the loop continues", [
    "BOGUS", "", "ADD 60 3 5 1", "add 61 1 1 1",
    "ANSWER 60", "ANSWER 60 8", "RANK 1 5 1",
    "ADD 60 0 0 0", "ADD 62 8 4 5", "ANSWER 62 0",
    "UNDO", "STATS", "QUIT", "ADD 63 0 1 1",
])

add_case("17_err_syntax_args", "error_handling", "Bad arity, unknown names, lowercase and non-numeric arguments", [
    "HELLO", "ADD", "ADD 1 2 3", "ADD 1 2 3 4 5", "add 1 2 3 4",
    "ANSWER 1", "ANSWER 1 2 3", "UPDATE", "DELETE", "UNDO now",
    "RANK", "RANK 1 2", "RANK 1 2 3 4", "STATS now",
    "ADD one 0 1 1", "ADD 2 0 x 1", "ANSWER 2 z",
    "ADD 2 0 1 1", "ANSWER 2 1", "STATS", "QUIT",
])
add_case("18_err_domain_recovery", "error_handling", "Domain errors followed by clean recovery commands", [
    "UNDO", "ADD 1 0 1 1", "ADD 1 2 2 2", "ANSWER 1 0",
    "UPDATE 1 12 1 1", "DELETE 99", "RANK 5 1 0",
    "ADD 2 11 12 5", "ANSWER 2 11", "UPDATE 2 5 7 3",
    "ANSWER 2 0", "ANSWER 99 4", "RANK 1 5 2",
    "UNDO", "UNDO", "STATS", "QUIT",
])


def stress_scale():
    rng = random.Random(2026)
    lines = []
    for exercise_id in range(1, 251):
        note = rng.randint(0, 11)
        interval = rng.randint(1, 12)
        difficulty = rng.randint(1, 5)
        lines.append("ADD %d %d %d %d" % (exercise_id, note, interval, difficulty))
    for _ in range(300):
        exercise_id = rng.randint(1, 250)
        pitch = rng.randint(0, 11)
        lines.append("ANSWER %d %d" % (exercise_id, pitch))
    for _ in range(50):
        exercise_id = rng.randint(1, 250)
        lines.append("UPDATE %d %d %d %d" % (exercise_id, rng.randint(0, 11),
                     rng.randint(1, 12), rng.randint(1, 5)))
    for _ in range(30):
        lines.append("DELETE %d" % rng.randint(1, 250))
    for _ in range(20):
        low = rng.randint(1, 5)
        high = rng.randint(low, 5)
        lines.append("RANK %d %d %d" % (low, high, rng.randint(0, 30)))
    for _ in range(20):
        lines.append("STATS")
    for _ in range(10):
        lines.append("UNDO")
    for _ in range(20):
        lines.append("ANSWER %d 12" % rng.randint(1, 250))
    lines.append("QUIT")
    return lines


def stress_churn():
    rng = random.Random(9917)
    lines = []
    for exercise_id in range(1, 81):
        lines.append("ADD %d %d %d %d" % (exercise_id, rng.randint(0, 11),
                     rng.randint(1, 12), rng.randint(1, 5)))
    for _ in range(600):
        choice = rng.randint(0, 9)
        exercise_id = rng.randint(1, 120)
        if choice < 3:
            lines.append("ADD %d %d %d %d" % (exercise_id, rng.randint(0, 11),
                         rng.randint(1, 12), rng.randint(1, 5)))
        elif choice < 5:
            lines.append("ANSWER %d %d" % (exercise_id, rng.randint(0, 11)))
        elif choice < 7:
            lines.append("UPDATE %d %d %d %d" % (exercise_id, rng.randint(0, 11),
                         rng.randint(1, 12), rng.randint(1, 5)))
        elif choice == 7:
            lines.append("DELETE %d" % exercise_id)
        elif choice == 8:
            lines.append("UNDO")
        else:
            low = rng.randint(1, 5)
            lines.append("RANK %d 5 %d" % (low, rng.randint(0, 20)))
    for _ in range(15):
        lines.append("STATS")
    lines.append("QUIT")
    return lines


add_case("19_stress_scale", "stress", "Seven hundred deterministic mutations and reports", stress_scale())
add_case("20_stress_adversarial_churn", "stress", "Six hundred interleaved churn operations with undo", stress_churn())

os.makedirs(CASES_DIR, exist_ok=True)
manifest = {
    "schema_version": "2.0",
    "task_id": "p318_music_note_trainer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated %d cases" % len(CASES))
