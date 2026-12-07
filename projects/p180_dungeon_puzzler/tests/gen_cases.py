"""Deterministic generator for the Dungeon Puzzler preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
KINDS = ["LOGIC", "RIDDLE", "TRAP", "MAZE"]

CASES = []


def emit(case_id, tag, description, lines):
    """Register one case and its command lines."""
    text = "\n".join(lines)
    if text != "":
        text += "\n"
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "text": text,
    })


def base(rooms, gold):
    """Frequent INIT prefix."""
    return ["INIT " + str(rooms) + " " + str(gold)]


def build_smoke():
    emit("01_smoke_basic", "smoke", "Initialize a dungeon, add puzzles and inspect state.",
         base(6, 400) + [
             "ADD 1 LOGIC 25 120",
             "ADD 2 RIDDLE 55 400",
             "ADD 4 MAZE 80 900",
             "QUERY ALL ALL",
             "STATE",
             "QUIT",
         ])
    emit("02_smoke_workflow", "smoke", "Move, hint, solve and undo across two rooms.",
         base(8, 900) + [
             "ADD 2 TRAP 40 350",
             "ADD 2 LOGIC 60 800",
             "MOVE 2",
             "HINT 1",
             "HINT 1",
             "SOLVE 1",
             "SOLVE 2",
             "STATS",
             "UNDO",
             "STATE",
             "QUIT",
         ])


def build_functional():
    emit("03_func_add_query", "functional", "Query filters by room, kind and minimum difficulty.",
         base(10, 1200) + [
             "ADD 1 LOGIC 30 200",
             "ADD 2 LOGIC 75 900",
             "ADD 2 TRAP 50 500",
             "ADD 3 RIDDLE 90 1500",
             "ADD 3 MAZE 10 50",
             "QUERY 2 ALL",
             "QUERY ALL TRAP",
             "QUERY ALL ALL 60",
             "QUERY 3 MAZE 0",
             "QUERY 9 ALL",
             "QUIT",
         ])
    emit("04_func_hint_budget", "functional", "Hint counter stops exactly at three reveals.",
         base(4, 100) + [
             "ADD 1 RIDDLE 45 300",
             "HINT 1",
             "HINT 1",
             "HINT 1",
             "HINT 1",
             "STATE",
             "SOLVE 1",
             "STATS",
             "QUIT",
         ])
    emit("05_func_solve_scoring", "functional", "Solve scoring varies with difficulty, reward and hints.",
         base(6, 2500) + [
             "ADD 1 LOGIC 10 40",
             "SOLVE 1",
             "ADD 1 LOGIC 99 4999",
             "HINT 2",
             "SOLVE 2",
             "ADD 2 MAZE 50 777",
             "HINT 3",
             "HINT 3",
             "SOLVE 3",
             "STATS",
             "QUIT",
         ])
    emit("06_func_move_costs", "functional", "Travel cost scales with the absolute room distance.",
         base(12, 300) + [
             "MOVE 5",
             "STATE",
             "MOVE 1",
             "MOVE 12",
             "MOVE 6",
             "STATE",
             "MOVE 6",
             "QUIT",
         ])
    emit("07_func_undo_replay", "functional", "Nested undo replays snapshots in reverse order.",
         base(5, 600) + [
             "ADD 1 LOGIC 20 100",
             "ADD 2 TRAP 30 200",
             "MOVE 2",
             "SOLVE 2",
             "UNDO",
             "UNDO",
             "UNDO",
             "STATE",
             "UNDO",
             "UNDO",
             "UNDO",
             "STATE",
             "QUIT",
         ])
    emit("08_func_rank_tiebreak", "functional", "Ranking orders by density then difficulty then id.",
         base(5, 900) + [
             "ADD 1 LOGIC 40 200",
             "ADD 2 LOGIC 40 200",
             "ADD 3 LOGIC 20 100",
             "ADD 4 MAZE 80 400",
             "ADD 5 TRAP 10 25",
             "RANK 5",
             "HINT 1",
             "RANK 3",
             "QUIT",
         ])
    emit("09_func_stats_aggregate", "functional", "Stats aggregate mean, median, max and hard counts.",
         base(7, 1500) + [
             "ADD 1 LOGIC 10 50",
             "ADD 1 LOGIC 55 300",
             "ADD 2 RIDDLE 95 1200",
             "ADD 3 TRAP 70 900",
             "ADD 4 MAZE 33 90",
             "MOVE 3",
             "SOLVE 3",
             "STATS",
             "STATE",
             "QUIT",
         ])
    emit("10_func_cross_state", "functional", "Long chain keeps room, gold, score and history consistent.",
         base(9, 700) + [
             "ADD 1 LOGIC 20 120",
             "ADD 1 RIDDLE 35 260",
             "SOLVE 1",
             "HINT 2",
             "SOLVE 2",
             "MOVE 7",
             "ADD 7 TRAP 65 1000",
             "HINT 3",
             "SOLVE 3",
             "RANK 4",
             "STATS",
             "UNDO",
             "STATS",
             "STATE",
             "QUIT",
         ])


def build_boundary():
    emit("11_edge_empty", "boundary", "Whitespace-only input terminates quietly at EOF.",
         ["   ", "\t", "", "# only a comment"])
    emit("12_edge_thresholds", "boundary", "Exact inclusive bounds for rooms, gold and difficulty.",
         base(40, 100000) + [
             "ADD 40 LOGIC 1 0",
             "ADD 40 LOGIC 100 5000",
             "ADD 1 MAZE 100 5000",
             "QUERY 40 ALL 100",
             "QUERY ALL ALL 1",
             "SOLVE 1",
             "STATS",
             "QUIT",
         ])
    emit("13_edge_zero_neg_extremes", "boundary", "Zero and negative tokens are rejected without mutation.",
         base(3, 0) + [
             "ADD 0 LOGIC 10 10",
             "ADD 4 LOGIC 10 10",
             "ADD 1 LOGIC 0 10",
             "ADD 1 LOGIC 101 10",
             "ADD 1 LOGIC 10 -1",
             "ADD 1 LOGIC 10 5001",
             "ADD 1 LOGIC 1 0",
             "SOLVE 1",
             "HINT 1",
             "MOVE -2",
             "QUERY ALL ALL -5",
             "STATE",
             "QUIT",
         ])
    emit("14_edge_single_ties", "boundary", "One puzzle ties exactly with a second identical one.",
         base(2, 50) + [
             "ADD 1 TRAP 50 500",
             "RANK 1",
             "RANK 2",
             "ADD 2 TRAP 50 500",
             "RANK 2",
             "QUERY ALL ALL 50",
             "UNDO",
             "RANK 5",
             "QUIT",
         ])


def build_control_flow():
    emit("15_cf_early_exits", "control_flow", "Guards reject pre-init commands and QUIT stops the stream.",
         ["ADD 1 LOGIC 10 10", "STATS", "SOLVE 1", "RANK 2", "INIT 4 200",
          "ADD 1 LOGIC 10 10", "QUIT", "ADD 1 LOGIC 10 10", "STATE"])
    emit("16_cf_loop_continue_break", "control_flow", "Blank lines and comments are skipped while rank breaks at k.",
         ["# comment before init", "INIT 5 800", "", "ADD 1 LOGIC 10 100", "   ",
          "ADD 2 RIDDLE 20 100", "# comment", "ADD 3 TRAP 90 900", "ADD 4 MAZE 55 400",
          "RANK 2", "QUERY ALL ALL 15", "", "SOLVE 1", "STATE", "QUIT", "STATE"])


def build_errors():
    emit("17_err_syntax_args", "error_handling", "Every malformed arity and type yields ERR without state change.",
         base(4, 100) + [
             "ADD", "ADD 1", "ADD 1 LOGIC", "ADD 1 LOGIC 20", "ADD 1 LOGIC 20 100 7",
             "HINT", "HINT a", "HINT 1 2", "SOLVE", "MOVE", "MOVE x",
             "QUERY", "QUERY 1", "QUERY 1 BOGUS", "RANK", "RANK x", "RANK 0",
             "STATS 1", "UNDO 1", "STATE 1", "FROBNICATE 2",
             "STATE",
             "QUIT",
         ])
    emit("18_err_domain_recovery", "error_handling", "Domain errors are followed by successful recovery commands.",
         base(3, 20) + [
             "ADD 1 LOGIC 40 300",
             "ADD 1 RIDDLE 30 200",
             "SOLVE 1",
             "SOLVE 1",
             "SOLVE 99",
             "HINT 99",
             "HINT 1",
             "MOVE 2",
             "SOLVE 2",
             "MOVE 3",
             "SOLVE 2",
             "HINT 2",
             "MOVE 1",
             "SOLVE 2",
             "STATS",
             "QUIT",
         ])
    emit("19_err_mixed_recovery", "error_handling", "Mixed syntax and budget failures still allow clean recovery.",
         base(2, 9) + [
             "ADD 1 TRAP 10 100",
             "HINT 1",
             "HINT 1",
             "SOLVE 1",
             "HINT 1",
             "ADD 1 TRAP 10 100",
             "HINT 2",
             "HINT 2",
             "HINT 2",
             "SOLVE 2",
             "UNDO",
             "RANK 2",
             "QUERY ALL ALL",
             "STATE",
             "QUIT",
         ])


def build_stress():
    rng = random.Random(2026)
    lines = base(15, 5000)
    pid = 0
    room = 1
    for step in range(220):
        action = rng.randrange(100)
        if action < 45:
            target = rng.randint(1, 15)
            kind = KINDS[rng.randrange(4)]
            diff = rng.randint(1, 100)
            reward = rng.randint(0, 5000)
            lines.append("ADD %d %s %d %d" % (target, kind, diff, reward))
            pid += 1
        elif action < 60 and pid > 0:
            lines.append("HINT %d" % rng.randint(1, pid))
        elif action < 72 and pid > 0:
            lines.append("MOVE %d" % rng.randint(1, 15))
            room = rng.randint(1, 15)
        elif action < 84 and pid > 0:
            lines.append("SOLVE %d" % rng.randint(1, pid))
        elif action < 90:
            lines.append("QUERY %d ALL" % rng.randint(1, 15))
        elif action < 95:
            lines.append("RANK %d" % rng.randint(1, 20))
        elif action < 98:
            lines.append("UNDO")
        else:
            lines.append("STATS")
    lines.append("STATE")
    lines.append("QUIT")
    emit("20_stress_scale", "stress", "Hundreds of chained commands exercise bounded state growth.", lines)

    rng = random.Random(2027)
    lines = base(6, 2500)
    pid = 0
    for step in range(170):
        action = rng.randrange(100)
        if action < 35:
            lines.append("ADD %d %s %d %d" % (rng.randint(1, 6), KINDS[rng.randrange(4)],
                                              rng.randint(1, 100), rng.randint(0, 2000)))
            pid += 1
        elif action < 55 and pid > 0:
            lines.append("HINT %d" % rng.randint(1, pid))
        elif action < 70 and pid > 0:
            lines.append("SOLVE %d" % rng.randint(1, pid))
        elif action < 80:
            lines.append("MOVE %d" % rng.randint(1, 6))
        elif action < 88:
            lines.append("UNDO")
        elif action < 94:
            lines.append("QUERY ALL ALL %d" % rng.choice([0, 25, 50, 75, 100]))
        else:
            lines.append("RANK %d" % rng.randint(1, 20))
    lines.append("STATS")
    lines.append("STATE")
    lines.append("QUIT")
    emit("21_stress_adversarial_churn", "stress", "Interleaved add, hint, solve, move and undo churn.", lines)


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    entries = []
    for case in CASES:
        in_name = case["id"] + ".in"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        entries.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p180_dungeon_puzzler",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated " + str(len(entries)) + " cases")


if __name__ == "__main__":
    main()
