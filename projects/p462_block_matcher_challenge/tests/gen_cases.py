"""Generate the deterministic semantic-preservation test corpus."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASE_DIR = HERE / "cases"
TASK_ID = "p462_block_matcher_challenge"


def lines(*parts):
    return [part for part in parts]


def stress_scale(rng):
    out = ["INIT 10 10 999 4 314"]
    while len(out) < 690:
        action = rng.randrange(100)
        if action < 55:
            r = rng.randrange(10)
            c = rng.randrange(10)
            if rng.randrange(2) == 0:
                r2, c2 = r, min(9, c + 1)
            else:
                r2, c2 = min(9, r + 1), c
            out.append("SWAP {} {} {} {}".format(r, c, r2, c2))
        elif action < 67:
            out.append("UNDO")
        elif action < 77:
            out.append("STATE")
        elif action < 85:
            out.append("STATS")
        elif action < 92:
            out.append("CELL {} {}".format(rng.randrange(-2, 12), rng.randrange(10)))
        elif action < 97:
            out.append("RANK {}".format(rng.randrange(1, 21)))
        elif action < 99:
            out.append("SWAP {} x {} {}".format(rng.randrange(10), rng.randrange(10), rng.randrange(10)))
        else:
            out.append("")
    out.extend(["STATE", "STATS", "RANK 20", "STATE", "RANK 1", "CELL 9 9", "STATS", "STATE", "QUIT"])
    return out


def stress_churn(rng):
    out = ["INIT 12 12 999 9 2718"]
    while len(out) < 610:
        action = rng.randrange(100)
        if action < 48:
            r = rng.randrange(12)
            c = rng.randrange(12)
            if rng.randrange(2) == 0:
                r2, c2 = r, min(11, c + 1)
            else:
                r2, c2 = min(11, r + 1), c
            out.append("SWAP {} {} {} {}".format(r, c, r2, c2))
        elif action < 62:
            out.append("UNDO")
        elif action < 72:
            out.append("STATS")
        elif action < 82:
            out.append("CELL {} {}".format(rng.randrange(12), rng.randrange(12)))
        elif action < 91:
            out.append("RANK {}".format(rng.choice([1, 2, 3, 5, 10, 25])))
        elif action < 96:
            out.append("STATE")
        elif action < 98:
            out.append("INIT 9 9 40 2 55")
        else:
            out.append("SWAP 0 0 0 2")
    out.extend(["STATE", "STATS", "RANK 25", "UNDO", "UNDO", "STATE", "QUIT"])
    return out


def build_cases():
    rng = random.Random(2026)
    return [
        ("01_smoke_basic", "smoke", lines(
            "INIT 6 6 10 1 7", "STATE", "CELL 0 0", "CELL 5 5",
            "CELL 9 9", "STATS", "RANK 3", "QUIT"
        ), "Basic initialization, state, cell and empty-rank paths."),
        ("02_smoke_workflow", "smoke", lines(
            "INIT 8 8 20 1 42", "SWAP 0 3 1 3", "SWAP 0 4 0 5",
            "STATS", "RANK 5", "UNDO", "STATE", "QUIT"
        ), "Short play-query-undo workflow."),
        ("03_func_init_state", "functional", lines(
            "INIT 5 7 4 3 99", "STATE", "INIT 4 6 9 2 3",
            "STATE", "CELL 3 5", "QUIT"
        ), "Initialization reset and derived target semantics."),
        ("04_func_swap_clear", "functional", lines(
            "INIT 8 8 20 1 42", "SWAP 2 4 2 5", "STATE",
            "RANK 6", "STATS", "QUIT"
        ), "A single swap, clear count, score and rank records."),
        ("05_func_cascade", "functional", lines(
            "INIT 8 8 20 1 42", "SWAP 5 5 6 5", "STATE",
            "STATS", "RANK 10", "QUIT"
        ), "Deep cascade, exponential combo scoring and win status."),
        ("06_func_undo_restore", "functional", lines(
            "INIT 8 8 20 1 42", "SWAP 2 0 2 1", "STATE", "STATS",
            "UNDO", "STATE", "RANK 4", "UNDO", "STATS", "QUIT"
        ), "Full-state rollback including cascades and counters."),
        ("07_func_cell_grid", "functional", lines(
            "INIT 4 5 10 1 2", "CELL 0 0", "CELL 0 4", "CELL 3 0",
            "CELL 3 4", "SWAP 0 0 0 1", "CELL 0 0", "CELL 0 1", "QUIT"
        ), "Cell queries before and after a tentative swap."),
        ("08_func_stats_floor", "functional", lines(
            "INIT 8 8 20 1 42", "SWAP 0 3 1 3", "SWAP 0 4 0 5",
            "SWAP 0 7 1 7", "SWAP 1 0 1 1", "STATS", "STATE", "QUIT"
        ), "Integer floor mean over four successful swaps."),
        ("09_func_rank_order", "functional", lines(
            "INIT 8 8 20 1 42", "SWAP 0 3 1 3", "SWAP 0 4 0 5",
            "SWAP 0 7 1 7", "SWAP 1 0 1 1", "RANK 2", "RANK 4",
            "RANK 100", "QUIT"
        ), "Multi-key ranking, tied records and limit handling."),
        ("10_func_gameover_win", "functional", lines(
            "INIT 8 8 20 1 42", "SWAP 5 5 6 5", "STATE",
            "SWAP 0 0 0 1", "UNDO", "STATE", "SWAP 0 3 1 3", "QUIT"
        ), "Win latch, rejection while over, and undo reopening play."),
        ("11_func_loss", "functional", lines(
            "INIT 8 8 1 1 42", "SWAP 0 3 1 3", "STATE",
            "SWAP 0 4 0 5", "UNDO", "STATE", "QUIT"
        ), "Move exhaustion produces LOST and undo restores ACTIVE."),
        ("12_edge_empty", "boundary", lines("", "   ", "\t", ""),
         "Empty and whitespace-only input exits silently."),
        ("13_edge_thresholds", "boundary", lines(
            "INIT 3 3 1 1 0", "STATE", "CELL 0 0", "CELL 2 2",
            "CELL 3 0", "SWAP 0 0 0 1", "INIT 12 12 999 9 99999",
            "STATE", "CELL 11 11", "RANK 100", "QUIT"
        ), "Exact minimum and maximum dimensions, moves, level and seed."),
        ("14_edge_zero_neg_extremes", "boundary", lines(
            "INIT 2 3 5 1 1", "INIT 3 13 5 1 1", "INIT 3 3 0 1 1",
            "INIT 3 3 999 1 1", "INIT 3 3 10 0 1", "INIT 3 3 10 1 -1",
            "CELL 0 0", "INIT 3 3 10 1 7", "CELL -1 0",
            "SWAP -1 0 0 0", "SWAP 0 2 0 3", "RANK 0", "UNDO", "QUIT"
        ), "Zero, negative and just-outside range validation."),
        ("15_edge_single_and_ties", "boundary", lines(
            "INIT 8 8 20 1 42", "SWAP 0 3 1 3", "SWAP 0 4 0 5",
            "RANK 1", "RANK 100", "RANK 0", "UNDO", "UNDO",
            "STATS", "QUIT"
        ), "Single record, tie ordering, limit one and no-record rank."),
        ("16_cf_early_exits", "control_flow", lines(
            "INIT 8 8 20 1 42", "STATE", "QUIT",
            "SWAP 0 3 1 3", "STATS", "QUIT"
        ), "QUIT must stop the input loop before trailing commands."),
        ("17_cf_loop_break", "control_flow", lines(
            "INIT 8 8 20 1 42", "SWAP 0 0 0 1", "SWAP 1 1 0 1",
            "SWAP 2 2 3 2", "SWAP 3 3 4 3", "SWAP 4 4 5 4",
            "SWAP 5 5 6 5", "SWAP 6 6 7 6", "SWAP 7 7 6 7",
            "SWAP 0 3 1 3", "SWAP 0 4 0 5", "SWAP 0 7 1 7",
            "STATS", "RANK 8", "QUIT"
        ), "Many rejected attempts, loop exits, then successful cascades."),
        ("18_cf_branch_mix", "control_flow", lines(
            "INIT 6 6 8 3 12", "CELL 0 0", "SWAP 0 0 0 1",
            "STATE", "STATS", "UNDO", "CELL 5 5", "SWAP 1 1 2 1",
            "RANK 2", "INIT 4 4 5 2 8", "SWAP 0 0 1 0",
            "STATE", "UNDO", "UNDO", "QUIT"
        ), "Alternating guards, branches, resets and empty undo."),
        ("19_err_syntax_args", "error_handling", lines(
            "INIT 4 5 6 1 2", "INIT 4 5 6 1 x", "INIT 3 3 5 1 0 9",
            "INIT 3 3 5 1 0", "BOGUS", "STATE extra", "CELL x 0",
            "CELL 0", "SWAP 0 0 0", "SWAP 0 x 0 1", "RANK 0",
            "RANK -1", "RANK x", "UNDO extra", "STATE", "QUIT"
        ), "Wrong arity, non-integers, unknown commands and rank bounds."),
        ("20_err_domain_recovery", "error_handling", lines(
            "INIT 3 3 5 1 0", "SWAP 0 0 0 2", "SWAP -1 0 0 0",
            "SWAP 0 0 0 1", "SWAP 3 3 0 0", "UNDO", "CELL 9 9",
            "STATE", "INIT 8 8 20 1 42", "SWAP 0 3 1 3",
            "UNDO", "SWAP 0 3 1 3", "STATS", "QUIT"
        ), "Domain errors followed by valid recovery commands."),
        ("21_stress_scale", "stress", stress_scale(rng),
         "Seven hundred deterministic mixed commands at scale."),
        ("22_stress_adversarial_churn", "stress", stress_churn(rng),
         "Interleaved swaps, undo, resets, queries and malformed lines."),
    ]


def main():
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    manifest_cases = []
    for case_id, tag, content, description in cases:
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        path = CASE_DIR / in_name
        text = "\n".join(content)
        if text:
            text += "\n"
        path.write_text(text, encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated", len(manifest_cases), "cases")


if __name__ == "__main__":
    main()
