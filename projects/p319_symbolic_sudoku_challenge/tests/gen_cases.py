"""Deterministic generator for the 20-case semantic preservation suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SOLVED = "534678912672195348198342567859761423426853791713924856961537284287419635345286179"
EASY = "530070000600195000098000060800060003400803001700020006060000280000419005000080079"
EMPTY = "." * 81


def value_at(row, col):
    """Return the canonical solved symbol at a one-based coordinate."""
    return SOLVED[(row - 1) * 9 + col - 1]


def holes(positions):
    """Blank selected coordinates in the otherwise solved board."""
    chars = list(SOLVED)
    for row, col in positions:
        chars[(row - 1) * 9 + col - 1] = "."
    return "".join(chars)


def set_line(row, col):
    return "SET %d %d %s" % (row, col, value_at(row, col))


cases = []


def add(case_id, tag, lines, description):
    """Write one input file and remember its manifest entry."""
    body = "\n".join(lines)
    if body and not body.endswith("\n"):
        body += "\n"
    path = CASES / (case_id + ".in")
    path.write_text(body, encoding="utf-8")
    cases.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def main():
    """Generate all cases and the exact manifest consumed by the runner."""
    CASES.mkdir(parents=True, exist_ok=True)
    rng = random.Random(2026)

    add(
        "01_smoke_basic",
        "smoke",
        ["INIT " + EASY, "CHECK", "HINT", "STATS", "QUIT"],
        "Initialize a classic puzzle and exercise check, hint and stats.",
    )
    spot = [(1, 1), (1, 3), (2, 4), (3, 9), (4, 5), (9, 9)]
    add(
        "02_smoke_workflow",
        "smoke",
        ["INIT " + holes(spot)]
        + [set_line(row, col) for row, col in spot]
        + ["CHECK", "UNDO 2", "CHECK", "STATS", "QUIT"],
        "Fill a sparse valid grid, undo two moves and inspect progress.",
    )
    add(
        "03_func_init_set_clear",
        "functional",
        [
            "INIT " + EMPTY,
            "SET 1 1 1",
            "SET 1 2 2",
            "SET 2 1 3",
            "CHECK",
            "CLEAR 1 1",
            "UNDO 1",
            "CHECK",
            "STATS",
        ],
        "Basic create, delete and inverse replay transitions.",
    )
    add(
        "04_func_check_complete",
        "functional",
        ["INIT " + SOLVED, "CHECK", "STATS", "HINT", "SET 1 1 4", "CLEAR 1 1", "QUIT"],
        "Fully solved board plus COMPLETE and GIVEN rejection paths.",
    )
    add(
        "05_func_hint",
        "functional",
        ["INIT " + EASY, "HINT", "HINT", "HINT", "HINT", "CHECK", "UNDO 2", "CHECK", "STATS"],
        "Repeated ranked hints followed by multi-step rollback.",
    )
    add(
        "06_func_undo_chain",
        "functional",
        ["INIT " + EMPTY]
        + [set_line(r, c) for r, c in [(1, 1), (1, 2), (1, 3), (2, 1), (2, 2), (3, 1)]]
        + ["UNDO 3", "STATS", "SET 1 4 4", "UNDO 10", "CHECK", "STATS"],
        "Long undo chains drain history beyond the available depth.",
    )
    add(
        "07_func_conflict_recovery",
        "functional",
        [
            "INIT " + EMPTY,
            "SET 1 1 5",
            "SET 1 2 5",
            "SET 1 2 6",
            "SET 2 1 6",
            "SET 2 1 7",
            "SET 1 3 7",
            "STATS",
            "CHECK",
        ],
        "Row and column conflicts are rejected without corrupting state.",
    )
    add(
        "08_func_clear_reinsert",
        "functional",
        ["INIT " + holes(spot)]
        + [set_line(row, col) for row, col in spot]
        + ["CLEAR 1 1", "CHECK", "SET 1 1 5", "STATS", "SET 1 1 6", "UNDO 1", "CHECK"],
        "Clear, reinsert and replace a user cell with undo coverage.",
    )
    add(
        "09_func_stats_progress",
        "functional",
        ["INIT " + EMPTY]
        + [set_line(r, c) for r, c in [(1, 1), (1, 2), (1, 3), (2, 4), (2, 5), (3, 7), (4, 1), (4, 9)]]
        + ["STATS", "UNDO 5", "STATS", "CHECK"],
        "Metrics respond to accepted moves, invalid attempts and rollback.",
    )
    add(
        "10_func_sort_hint_ties",
        "functional",
        ["INIT " + EMPTY, "STATS", "HINT", "HINT", "HINT", "HINT", "HINT", "HINT", "CHECK", "STATS"],
        "MRV ranking and row-major tie-breaks drive deterministic hints.",
    )

    add(
        "11_edge_empty",
        "boundary",
        ["   ", ""],
        "Whitespace-only stdin reaches EOF without any output.",
    )
    add(
        "12_edge_thresholds",
        "boundary",
        [
            "INIT " + EMPTY,
            "SET 1 1 1",
            "SET 1 9 9",
            "SET 9 1 9",
            "SET 0 1 5",
            "SET 1 0 5",
            "SET 1 1 0",
            "SET 1 1 10",
            "UNDO 0",
            "UNDO 1",
            "UNDO 9",
            "CHECK",
            "STATS",
        ],
        "Exact one/nine coordinates, zero/ten symbols and undo bounds.",
    )
    add(
        "13_edge_zero_neg_extremes",
        "boundary",
        [
            "INIT " + EMPTY,
            "SET -1 1 1",
            "SET 1 -1 1",
            "SET 1 1 -1",
            "SET +1 1 +1",
            "UNDO -1",
            "UNDO 2147483648",
            "CLEAR 0 0",
            "CHECK",
            "STATS",
            "QUIT",
        ],
        "Signed zero/negative and overflow-shaped arguments recover cleanly.",
    )
    add(
        "14_edge_single_and_ties",
        "boundary",
        [
            "INIT " + holes([(9, 9)]),
            "CHECK",
            "HINT",
            "CHECK",
            "INIT " + holes([(9, 8), (9, 9)]),
            "STATS",
            "HINT",
            "HINT",
            "CHECK",
        ],
        "One-hole completion and two single-candidate cells in row-major order.",
    )

    add(
        "15_cf_early_exits",
        "control_flow",
        ["CHECK", "INIT " + EMPTY, "SET 1 1 1", "QUIT", "SET 1 2 2", "STATS"],
        "NO_INIT guard recovery and immediate QUIT short-circuit.",
    )
    add(
        "16_cf_loop_continue_break",
        "control_flow",
        [
            "",
            "INIT " + EMPTY,
            "SET 1 1 1",
            "SET 1 2 2",
            "SET 1 3 3",
            "UNDO 20",
            "SET 1 3 3",
            "CLEAR 1 2",
            "UNDO 4",
            "STATS",
            "HINT 1 2",
            "BADCOMMAND",
            "CHECK",
            "",
            "SET 1 4 4",
            "UNDO 1",
            "STATS",
        ],
        "Alternating accepted/rejected operations and bounded history drains.",
    )
    add(
        "17_err_syntax_args",
        "error_handling",
        [
            "BOGUS",
            "INIT",
            "INIT " + EMPTY + " extra",
            "SET 1 1",
            "SET 1 1 1 1",
            "CLEAR",
            "CLEAR 1",
            "UNDO x",
            "HINT 1",
            "CHECK extra",
            "STATS extra",
            "SET 1 x 1",
            "INIT " + EASY,
            "CHECK",
        ],
        "Malformed arity and token types followed by a valid recovery.",
    )
    add(
        "18_err_domain_recovery",
        "error_handling",
        [
            "INIT " + ("." * 80),
            "INIT " + ("11" + "." * 79),
            "INIT " + ("1" * 81),
            "INIT " + EASY,
            "SET 1 1 5",
            "SET 5 5 5",
            "CLEAR 1 1",
            "CLEAR 5 5",
            "SET 1 1 6",
            "STATS",
            "CHECK",
        ],
        "Bad lengths, duplicate givens, givens and empty clears recover.",
    )

    stress = ["INIT " + EMPTY]
    for row in range(1, 10):
        for col in range(1, 10):
            stress.append(set_line(row, col))
    for cycle in range(3):
        for row in range(1, 10):
            for col in range(1, 10):
                stress.append("CLEAR %d %d" % (row, col))
                stress.append(set_line(row, col))
                if (cycle * 81 + (row - 1) * 9 + col) % 67 == 0:
                    stress.append("CHECK")
                    stress.append("STATS")
    stress.append("UNDO 40")
    stress.append("CHECK")
    add(
        "19_stress_scale",
        "stress",
        stress,
        "Hundreds of fill, clear, check and stats operations at scale.",
    )

    churn = ["INIT " + EMPTY]
    for idx in range(81):
        churn.append("SET %d %d %s" % (idx // 9 + 1, idx % 9 + 1, SOLVED[idx]))
    for step in range(520):
        idx = rng.randint(0, 80)
        row = idx // 9 + 1
        col = idx % 9 + 1
        if step % 5 == 0:
            churn.append("CLEAR %d %d" % (row, col))
        elif step % 7 == 0:
            churn.append("UNDO %d" % rng.randint(1, 4))
        elif step % 11 == 0:
            churn.append("CHECK")
        elif step % 13 == 0:
            churn.append("STATS")
        elif step % 17 == 0:
            churn.append("HINT")
        else:
            churn.append("SET %d %d %s" % (row, col, SOLVED[idx]))
    churn.extend(["CHECK", "STATS", "UNDO 81", "CHECK"])
    add(
        "20_stress_adversarial_churn",
        "stress",
        churn,
        "Interleaved writes, deletes, hints, undos and queries over 600 operations.",
    )

    manifest = {
        "schema_version": "2.0",
        "task_id": "p319_symbolic_sudoku_challenge",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
