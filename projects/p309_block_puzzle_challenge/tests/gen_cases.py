"""Deterministic generator for the Block Puzzle Challenge case suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")

CASES = []


def add(case_id, tag, description, body):
    lines = body.strip("\n").split("\n") if body else []
    path = os.path.join(CASES_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        if lines:
            handle.write("\n".join(lines) + "\n")
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def smoke_cases():
    add(
        "01_smoke_basic",
        "smoke",
        "Initialize a 6x6 board, inspect offers, grid and empty stats.",
        """
INIT 6
OFFER
STATE
CELL 0 0
CELL 5 5
STATS
""",
    )
    add(
        "02_smoke_workflow",
        "smoke",
        "Place two pieces, clear the first column, then inspect ranking.",
        """
INIT 6
OFFER
PLACE 1 0 0
STATE
PLACE 0 3 0
STATE
CELL 5 0
SCORES
STATS
""",
    )


def functional_cases():
    add(
        "03_func_init_offer",
        "functional",
        "Offer rotation after a placement and after an undo rollback.",
        """
INIT 6
OFFER
PLACE 0 0 0
OFFER
PLACE 1 2 2
OFFER
STATE
UNDO
OFFER
""",
    )
    add(
        "04_func_place_grid",
        "functional",
        "Several placements on an 8x8 board with cell probes afterwards.",
        """
INIT 8
PLACE 0 0 0
PLACE 0 0 4
PLACE 2 0 5
STATE
CELL 0 7
CELL 2 5
CELL 7 7
""",
    )
    add(
        "05_func_double_clear_undo",
        "functional",
        "One row and one column clear together, then undo replays the grid.",
        """
INIT 6
PLACE 0 0 0
PLACE 0 0 3
PLACE 1 3 3
STATE
PLACE 2 0 4
STATE
SCORES
UNDO
STATE
CELL 0 0
CELL 0 4
""",
    )
    add(
        "06_func_overlap_range",
        "functional",
        "Reject overlapping and out-of-board placements while keeping state.",
        """
INIT 6
PLACE 0 0 0
PLACE 0 0 0
PLACE 0 4 4
PLACE 3 0 0
PLACE 0 0 0
STATE
STATS
""",
    )
    add(
        "07_func_undo_chain",
        "functional",
        "Nested undo chain walks the puzzle back to the empty board.",
        """
INIT 6
PLACE 1 0 0
PLACE 0 3 0
PLACE 0 0 0
STATE
UNDO
UNDO
STATE
UNDO
STATE
UNDO
STATS
""",
    )
    add(
        "08_func_leaderboard",
        "functional",
        "Three finished games ranked by score, steps and game id.",
        """
INIT 6
PLACE 0 0 0
INIT 6
PLACE 0 0 0
PLACE 0 2 2
INIT 6
PLACE 0 0 0
INIT 6
SCORES
SCORES 2
STATS
""",
    )
    add(
        "09_func_scores_slice",
        "functional",
        "Leaderboard windows of different sizes plus argument validation.",
        """
INIT 6
PLACE 0 0 0
INIT 6
PLACE 0 0 0
PLACE 0 2 2
INIT 6
PLACE 0 0 0
PLACE 0 2 2
PLACE 0 4 4
INIT 6
SCORES 1
SCORES 2
SCORES 20
SCORES 0
SCORES 21
SCORES 5 6
""",
    )
    add(
        "10_func_stats_mean",
        "functional",
        "Aggregate totals, integer mean and lower median across four games.",
        """
INIT 6
PLACE 0 0 0
INIT 6
PLACE 0 0 0
PLACE 0 2 2
INIT 6
PLACE 0 0 0
PLACE 0 2 2
PLACE 1 4 0
INIT 6
PLACE 0 0 0
INIT 6
STATS
SCORES
""",
    )


def boundary_cases():
    add(
        "11_edge_empty",
        "boundary",
        "Whitespace-only lines are ignored and QUIT terminates with status 0.",
        """

   
	
QUIT
""",
    )
    add(
        "12_edge_thresholds",
        "boundary",
        "Exact size and count thresholds around the accepted ranges.",
        """
INIT 5
INIT 6
STATE
INIT 10
STATE
INIT 11
INIT 0
INIT 6
PLACE 0 0 0
PLACE 0 4 4
PLACE 0 5 0
CELL 5 0
CELL 5 5
SCORES 1
SCORES 20
""",
    )
    add(
        "13_edge_zero_neg",
        "boundary",
        "Zero, signed and oversized integers are parsed without crashing.",
        """
INIT +6
PLACE +0 -0 -0
PLACE 0 0 0
CELL -1 0
CELL 0 6
PLACE -1 0 0
PLACE 0 1000000000 0
PLACE 0 99999999999 0
PLACE 0 abc 0
UNDO
STATE
""",
    )
    add(
        "14_edge_single_ties",
        "boundary",
        "Single placement, undo to an empty board and identical-score ties.",
        """
INIT 6
PLACE 0 0 0
STATE
UNDO
STATE
UNDO
INIT 6
PLACE 0 0 0
INIT 6
PLACE 0 0 0
INIT 7
SCORES 5
STATS
""",
    )


def control_flow_cases():
    add(
        "15_cf_early_exits",
        "control_flow",
        "QUIT short-circuits the stream while guard clauses reject bad moves.",
        """
INIT 6
PLACE 0 0 0
PLACE 0 0 0
CELL 0 0
QUIT
STATE
PLACE 1 0 0
STATS
""",
    )
    add(
        "16_cf_loop_break",
        "control_flow",
        "Mixed valid and invalid placements drive the clearing scan loops.",
        """
INIT 6
PLACE 1 0 0
PLACE 2 0 0
PLACE 0 3 0
STATE
PLACE 0 0 0
PLACE 1 2 2
PLACE 0 4 4
PLACE 2 2 0
STATE
OFFER
SCORES
""",
    )


def error_cases():
    add(
        "17_err_syntax",
        "error_handling",
        "Unknown commands, missing arguments and junk integers followed by recovery.",
        """
INIT 6
PLACE
PLACE 0 0
PLACE a b c
CELL 1
SCORES 3 4
STATS extra
OFFER extra
NOPE 1 2 3
PLACE 0 0 0
STATE
""",
    )
    add(
        "18_err_domain",
        "error_handling",
        "Domain errors before INIT and slot errors, then valid recovery.",
        """
OFFER
STATE
CELL 0 0
PLACE 0 0 0
UNDO
INIT 6
PLACE 5 0 0
PLACE 1 0 0
PLACE 0 3 0
UNDO
UNDO
UNDO
STATE
""",
    )


def stress_cases():
    rng = random.Random(2026)
    lines = []
    for _ in range(84):
        lines.append("INIT 6")
        lines.append("PLACE 0 0 0")
        lines.append("PLACE 0 2 2")
        lines.append("CELL 1 1")
        lines.append("SCORES 3")
        lines.append("STATS")
    lines.append("STATE")
    lines.append("OFFER")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("STATE")
    add(
        "19_stress_scale",
        "stress",
        "Hundreds of games build a large tied leaderboard under aggregation.",
        "\n".join(lines),
    )
    churn = []
    for step in range(66):
        size = 6 + (step % 3)
        churn.append("INIT %d" % size)
        churn.append("PLACE %d %d %d" % (rng.randrange(0, 4), rng.randrange(0, 4), rng.randrange(0, 4)))
        churn.append("UNDO")
        churn.append("PLACE %d %d %d" % (rng.randrange(0, 3), rng.randrange(0, 3), rng.randrange(0, 3)))
        churn.append("CELL %d %d" % (rng.randrange(0, size), rng.randrange(0, size)))
        churn.append("OFFER")
        if step % 4 == 0:
            churn.append("STATE")
        churn.append("SCORES %d" % (1 + step % 6))
        if step % 3 == 0:
            churn.append("STATS")
    add(
        "20_stress_churn",
        "stress",
        "Adversarial interleaving of placements, undo, probes and reports.",
        "\n".join(churn),
    )


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p309_block_puzzle_challenge",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    total_lines = 0
    for entry in CASES:
        with open(os.path.join(BASE, entry["in_file"]), encoding="utf-8") as handle:
            total_lines += len(handle.read().split("\n"))
    print("generated %d cases, %d input lines" % (len(CASES), total_lines))


if __name__ == "__main__":
    main()
