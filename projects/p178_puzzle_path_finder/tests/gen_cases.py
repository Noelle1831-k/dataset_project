"""Generate deterministic semantic-preservation cases for Puzzle Path Finder."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
CASES = []


def add(case_id, tag, description, text):
    """Register one case and keep its protocol text exactly as supplied."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "text": text if text.endswith("\n") else text + "\n",
    })


add("01_smoke_basic", "smoke", "Initialize, place a straight arrow chain, win, and evaluate.",
"""INIT 5 3 1 2 5 2
PLACE 1 2 R
PLACE 2 2 R
PLACE 3 2 R
PLACE 4 2 R
EVAL
STEP
STEP
STEP
STEP
EVAL
STATS
QUIT
""")

add("02_smoke_workflow", "smoke", "Rotate an arrow, win, undo the winning step, and replay it.",
"""INIT 4 4 1 1 1 4
PLACE 1 1 R
ROTATE 1 1
PLACE 1 2 D
PLACE 1 3 D
STEP
STEP
STEP
EVAL
UNDO
EVAL
STEP
STATS
""")

add("03_func_walls_optimal", "functional", "Wall detour, BFS optimal distance, and an incomplete chain.",
"""INIT 6 5 1 1 6 1 3 1 3 2 3 3 3 4
EVAL
PLACE 1 1 D
PLACE 1 2 D
PLACE 1 3 D
PLACE 1 4 D
PLACE 1 5 D
EVAL
STATS
""")

add("04_func_rotate_chain", "functional", "A broken arrow chain repaired by four clockwise rotations.",
"""INIT 5 2 1 1 5 1
PLACE 1 1 R
PLACE 2 1 R
PLACE 3 1 R
PLACE 4 1 R
EVAL
ROTATE 2 1
EVAL
ROTATE 2 1
ROTATE 2 1
ROTATE 2 1
EVAL
UNDO
EVAL
""")

add("05_func_step_score", "functional", "A three-step winning run with the exact integer score.",
"""INIT 4 1 1 1 4 1
PLACE 1 1 R
PLACE 2 1 R
PLACE 3 1 R
STEP
STEP
STEP
EVAL
STATS
""")

add("06_func_undo_crud", "functional", "Undo removes rotations and placements, then the cell is reusable.",
"""INIT 5 5 2 2 4 4
PLACE 2 2 R
ROTATE 2 2
PLACE 2 3 D
UNDO
PLACE 2 2 U
UNDO
UNDO
UNDO
EVAL
PLACE 2 2 D
STEP
EVAL
STATS
""")

add("07_func_undo_step", "functional", "Step undo restores cursor, move count, and unfinished status.",
"""INIT 1 5 1 1 1 5
PLACE 1 1 D
PLACE 1 2 D
PLACE 1 3 D
PLACE 1 4 D
STEP
STEP
EVAL
UNDO
EVAL
STEP
STEP
STEP
EVAL
STATS
""")

add("08_func_cycle_detection", "functional", "Cycle detection followed by repairs into a valid six-arrow chain.",
"""INIT 5 3 1 1 5 3
PLACE 1 1 R
PLACE 2 1 L
PLACE 3 1 D
PLACE 3 2 D
EVAL
ROTATE 2 1
EVAL
ROTATE 2 1
ROTATE 3 1
ROTATE 3 1
ROTATE 3 1
PLACE 4 1 R
PLACE 5 1 D
PLACE 5 2 D
EVAL
""")

add("09_func_multilevel_session", "functional", "INIT clears level history but preserves session counters and wins.",
"""INIT 3 1 1 1 3 1
PLACE 1 1 R
PLACE 2 1 R
STEP
STEP
EVAL
STATS
INIT 2 2 1 1 2 2
UNDO
EVAL
PLACE 1 1 R
PLACE 2 1 D
STEP
STEP
EVAL
STATS
""")

add("10_func_rotation_cycle", "functional", "Four rotations return an arrow to its original direction.",
"""INIT 3 3 1 2 3 2
PLACE 1 2 R
ROTATE 1 2
ROTATE 1 2
ROTATE 1 2
ROTATE 1 2
EVAL
STATS
""")

add("11_edge_empty", "boundary", "Whitespace-only input reaches EOF without producing output.",
"""
   
	


""")

add("12_edge_thresholds", "boundary", "Maximum dimensions, edge coordinates, boundary blocks, and exact wins.",
"""INIT 40 40 1 1 40 40
EVAL
STEP
PLACE 1 1 R
PLACE 40 40 R
PLACE 0 1 R
PLACE 41 1 R
PLACE 40 1 R
STEP
EVAL
UNDO
INIT 1 2 1 1 1 2
PLACE 1 1 D
STEP
UNDO
EVAL
INIT 1 1 1 1 1 1
STATS
""")

add("13_edge_zero_neg_extremes", "boundary", "Zero, negative, signed, and out-of-range integers stay controlled.",
"""INIT 0 5 1 1 5 5
INIT -1 5 1 1 5 5
INIT 5 5 0 1 5 5
INIT 5 5 1 1 6 5
INIT 2147483648 5 1 1 5 5
INIT 5 5 -2147483649 1 5 5
INIT 5 5 +1 +1 5 5
PLACE -1 1 R
PLACE 1 1 +
ROTATE 1 1
PLACE 1 1 R
ROTATE 1 1
STEP
PLACE 1 1 U
STEP
STATS
""")

add("14_edge_single_and_ties", "boundary", "A one-column board, repeated rotations, blocked exits, and a one-cell rejection.",
"""INIT 1 2 1 1 1 2
EVAL
PLACE 1 1 D
EVAL
STEP
EVAL
UNDO
ROTATE 1 1
STEP
ROTATE 1 1
STEP
ROTATE 1 1
STEP
ROTATE 1 1
STEP
INIT 1 1 1 1 1 1
STATS
""")

add("15_edge_wall_packing", "boundary", "Duplicate and occupied walls, an enclosed start, and blocked movement.",
"""INIT 3 3 1 1 3 3 1 2 2 1 2 2
INIT 3 3 1 1 3 3 1 1
INIT 3 3 1 1 3 3 2 1 2 2 2 3 1 2 3 2
EVAL
PLACE 1 1 R
STEP
PLACE 3 3 R
STATS
""")

add("16_cf_early_exits", "control_flow", "Pre-init guards, unknown commands, missing arrows, winning, and already-won guards.",
"""STEP
EVAL
STATS
PLACE 1 1 R
INIT 3 1 1 1 3 1
BOGUS
STEP
PLACE 1 1 R
STEP
PLACE 2 1 R
STEP
STEP
UNDO
STEP
EVAL
STATS
QUIT
""")

add("17_cf_loop_continue_break", "control_flow", "Long chains, break at the goal, undo replay, and repeated drain guards.",
"""INIT 6 2 1 1 6 1
PLACE 1 1 R
PLACE 2 1 R
PLACE 3 1 R
PLACE 4 1 R
PLACE 5 1 R
STEP
STEP
STEP
STEP
STEP
EVAL
UNDO
EVAL
STEP
UNDO
UNDO
EVAL
STEP
STEP
PLACE 1 1 U
ROTATE 1 1
ROTATE 1 1
ROTATE 1 1
ROTATE 1 1
EVAL
STATS
""")

add("18_cf_state_recovery", "control_flow", "Alternating guard failures and valid actions preserve coherent state.",
"""INIT 4 3 1 1 4 1
ROTATE 9 9
ROTATE 1 1
PLACE 4 1 R
PLACE 2 2 D
STEP
PLACE 2 1 R
PLACE 3 1 R
PLACE 1 1 R
STEP
STEP
STEP
UNDO
PLACE 4 1 R
UNDO
EVAL
STEP
STEP
INIT 2 1 1 1 2 1
PLACE 1 1 R
STEP
STATS
""")

add("19_err_syntax_args", "error_handling", "Bad arity, bad numbers, bad directions, extra arguments, and recovery.",
"""INIT
INIT 3 3 1 1 3
INIT 3 x 1 1 3 3
INIT 3 3 1 1 3 3 2
INIT 3 3 1 1 3 1
PLACE
PLACE 1
PLACE 1 1 Q
PLACE 1 1 R extra
ROTATE
ROTATE 1
ROTATE 1 1 extra
STEP extra
UNDO extra
EVAL extra
STATS extra
QUIT now
QUIT
""")

add("20_err_domain_recovery", "error_handling", "Occupied cells, absent arrows, empty history, blocked exits, and valid recovery.",
"""INIT 4 3 1 1 4 1 2 2
PLACE 2 2 R
PLACE 4 1 R
ROTATE 1 1
STEP
UNDO
PLACE 1 1 R
PLACE 2 1 R
PLACE 3 1 R
STEP
STEP
STEP
STEP
UNDO
ROTATE 2 1
EVAL
UNDO
EVAL
STEP
INIT 3 3 2 2 3 2
PLACE 2 2 R
STEP
STATS
""")

add("21_stress_scale", "stress", "Forty-eight repeated solved levels with placements, steps, EVAL, and periodic STATS.",
"")

add("22_stress_adversarial_churn", "stress", "Six hundred forty interleaved placements, rotations, steps, undos, evaluations, and resets.",
"")


def stress_scale_text():
    """Build a large but deterministic repeated-level workload."""
    lines = []
    for level in range(48):
        lines.append("INIT 8 8 1 1 7 1")
        for x in range(1, 7):
            lines.append("PLACE %d 1 R" % x)
        for _ in range(6):
            lines.append("STEP")
        lines.append("EVAL")
        if level % 8 == 0:
            lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines)


def adversarial_text():
    """Build seeded mixed operations with frequent failures and resets."""
    rng = random.Random(2026)
    lines = ["INIT 8 8 1 1 8 8"]
    directions = ["U", "D", "L", "R"]
    for index in range(640):
        pick = rng.randrange(100)
        if index % 97 == 0:
            lines.append("INIT 8 8 1 1 8 8")
        elif pick < 44:
            x = rng.randint(1, 8)
            y = rng.randint(1, 8)
            d = directions[rng.randrange(4)]
            lines.append("PLACE %d %d %s" % (x, y, d))
        elif pick < 65:
            lines.append("ROTATE %d %d" % (rng.randint(1, 8), rng.randint(1, 8)))
        elif pick < 80:
            lines.append("STEP")
        elif pick < 90:
            lines.append("UNDO")
        elif pick < 97:
            lines.append("EVAL")
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines)


CASES[-2]["text"] = stress_scale_text() + "\n"
CASES[-1]["text"] = adversarial_text() + "\n"


def build_manifest():
    """Write the manifest describing every registered input case."""
    entries = []
    for case in CASES:
        entries.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/%s.in" % case["id"],
            "out_file": "cases/%s.out" % case["id"],
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p178_puzzle_path_finder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


def main():
    """Create all case files and the manifest without touching oracle outputs."""
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    for old in CASE_DIR.glob("*.in"):
        old.unlink()
    for case in CASES:
        path = CASE_DIR / (case["id"] + ".in")
        path.write_text(case["text"], encoding="utf-8")
    build_manifest()


if __name__ == "__main__":
    main()
