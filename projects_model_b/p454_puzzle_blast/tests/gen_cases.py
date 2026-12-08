"""Generate deterministic Puzzle Blast conformance cases and manifest."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(7777)
CASES_LIST = []


def add(case_id, tag, body, description):
    """Persist one input case and append its manifest entry."""
    lines = body.strip("\n").splitlines()
    text = "\n".join(lines) + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    CASES_LIST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", """
INIT 4 4 4 42
STATE
QUERY CELL 0 0
QUERY FILTER 1
QUERY RANK 2
REPORT
EXIT
""", "Initialization, state rendering, cell lookup, filter and rank basics.")

add("02_smoke_workflow", "smoke", """
INIT 5 5 4 9
SWAP 2 0 2 1
REPORT
UNDO
REPORT
EXIT
""", "A scoring swap followed by a rollback and report refresh.")

add("03_func_commands", "functional", """
INIT 5 5 4 7
STATE
QUERY CELL 4 4
QUERY FILTER 2
QUERY FILTER 4
QUERY RANK 3
QUERY RANK 1
REPORT
""", "Exercises every read command on one initialized board.")

add("04_func_swap_clear", "functional", """
INIT 4 4 4 42
SWAP 0 0 0 1
STATE
QUERY FILTER 1
REPORT
EXIT
""", "A simple adjacent swap clears a run and advances score.")

add("05_func_cascade", "functional", """
INIT 4 4 4 7
SWAP 0 0 1 0
STATE
REPORT
QUERY RANK 4
EXIT
""", "A seeded swap triggers a multi-cascade reaction and rank update.")

add("06_func_undo_chain", "functional", """
INIT 4 4 4 42
SWAP 0 0 1 0
SWAP 0 1 0 2
REPORT
UNDO
UNDO
UNDO
STATE
QUERY RANK 3
EXIT
""", "Two saved moves, a deep double rollback, then an empty-history error.")

add("07_func_rank_ties", "functional", """
INIT 4 4 4 42
QUERY RANK 4
QUERY RANK 1
SWAP 0 0 0 1
QUERY RANK 2
REPORT
EXIT
""", "Leaderboard ordering covers all-zero ties and post-clear ties.")

add("08_func_filter_cell", "functional", """
INIT 5 5 4 77
QUERY CELL 0 0
QUERY CELL 4 4
QUERY FILTER 1
QUERY FILTER 2
QUERY FILTER 3
QUERY FILTER 4
SWAP 1 0 2 0
QUERY FILTER 1
REPORT
""", "Cell and color filter paths before and after a resolution.")

add("09_func_report_median", "functional", """
INIT 4 4 4 7
SWAP 0 0 1 0
SWAP 2 0 3 0
SWAP 2 0 3 0
REPORT
QUERY RANK 2
EXIT
""", "Three gains produce an exact integer average and median report.")

add("10_func_reinit", "functional", """
INIT 4 4 4 42
SWAP 0 0 0 1
REPORT
INIT 5 5 3 0
STATE
UNDO
QUERY RANK 1
REPORT
EXIT
""", "Reinitialization replaces state and clears the undo journal.")

add("11_edge_empty", "boundary", """


INIT 4 4 4 0


STATE


EXIT
INIT 9 9 5 1
SWAP 0 0 1 0
""", "Blank lines are ignored and trailing input after EXIT is not processed.")

add("12_edge_thresholds", "boundary", """
INIT 4 4 3 0
INIT 4 4 5 2147483647
INIT 4 4 3 2147483648
INIT 10 10 5 2147483647
QUERY RANK 1
QUERY RANK 5
QUERY FILTER 5
QUERY FILTER 6
QUERY CELL 9 9
QUERY CELL 10 0
""", "Exact minimum, maximum and one-past threshold sweeps.")

add("13_edge_zero_neg_extremes", "boundary", """
INIT 4 4 4 0
INIT -1 4 4 0
INIT 4 11 4 0
INIT 4 4 2 0
SWAP 0 0 0 4
SWAP 3 3 4 3
SWAP 0 0 0 0
SWAP 0 0 2 0
UNDO
SWAP 0 0 0 1
""", "Negative, zero, oversized and edge coordinates are rejected safely.")

add("14_edge_single_ties", "boundary", """
INIT 4 4 4 42
QUERY RANK 1
QUERY RANK 4
QUERY FILTER 1
QUERY CELL 0 3
INIT 4 4 3 0
QUERY RANK 3
REPORT
""", "Single-entry and complete tie leaderboards across two palettes.")

add("15_cf_early_exits", "control_flow", """
INIT 4 4 4 42
STATE
QUIT
SWAP 0 0 0 1
INIT 5 5 4 1
REPORT
""", "QUIT stops immediately and all later commands remain unread.")

add("16_cf_loop_continue_break", "control_flow", """
INIT 5 5 4 9

BOGUS
REPORT extra
QUERY RANK 0
SWAP 1 1 1 1
SWAP 1 1 1 2
STATE
QUERY FILTER 99
QUERY CELL -1 0
REPORT
EXIT
""", "Blank/error continue paths reach valid commands before EXIT break.")

add("17_err_syntax_args", "error_handling", """
BOGUS
INIT
INIT 4 4 4
INIT a 4 4 1
INIT 4 4 4 1
QUERY
QUERY BOGUS
QUERY CELL 1
QUERY RANK x
STATE extra
REPORT extra
SWAP 0 0 0
QUERY FILTER 2
REPORT
""", "Bad token counts and non-integers are followed by valid recovery.")

add("18_err_domain_recovery", "error_handling", """
SWAP 0 0 0 1
REPORT
INIT 4 4 4 42
SWAP 0 0 0 3
UNDO
SWAP 0 0 1 0
UNDO
SWAP 0 1 0 2
QUERY CELL 0 1
REPORT
""", "State, no-match and no-history errors recover into valid operations.")

stress = ["INIT 8 8 5 12345"]
for _ in range(600):
    roll = RNG.randint(0, 29)
    x = RNG.randint(0, 7)
    y = RNG.randint(0, 7)
    if roll == 0:
        stress.append("UNDO")
    elif roll == 1:
        stress.append("STATE")
    elif roll == 2:
        stress.append("REPORT")
    elif roll == 3:
        stress.append("QUERY RANK {}".format(RNG.randint(1, 5)))
    elif roll == 4:
        stress.append("QUERY FILTER {}".format(RNG.randint(1, 5)))
    else:
        nx = x + 1 if x < 7 else x - 1
        stress.append("SWAP {} {} {} {}".format(x, y, nx, y))
stress.append("REPORT")
stress.append("EXIT")
add("19_stress_scale", "stress", "\n".join(stress),
    "Six hundred mixed queries, swaps, reports and rollbacks at scale.")

churn = ["INIT 6 6 4 2024"]
for cycle in range(25):
    x = RNG.randint(0, 5)
    y = RNG.randint(0, 5)
    nx = x + 1 if x < 5 else x - 1
    churn.extend([
        "SWAP {} {} {} {}".format(x, y, nx, y),
        "QUERY FILTER {}".format(RNG.randint(1, 4)),
        "REPORT",
        "UNDO",
        "QUERY RANK {}".format(RNG.randint(1, 4)),
        "SWAP {} {} {} {}".format(x, y, nx, y),
        "STATE",
        "QUERY CELL {} {}".format(x, y),
        "UNDO",
        "UNDO",
        "QUERY RANK 1",
        "REPORT",
        "SWAP {} {} {} {}".format(x, y, x, min(5, y + 1)),
        "QUERY FILTER 1",
        "UNDO",
        "QUERY CELL 0 0",
        "REPORT",
        "SWAP 0 0 0 1",
        "QUERY RANK 2",
        "REPORT",
    ])
churn.extend(["REPORT", "EXIT"])
add("20_stress_adversarial_churn", "stress", "\n".join(churn),
    "Twenty-five interleaved create/update/rollback/query/report cycles.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p454_puzzle_blast",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES_LIST,
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                    encoding="utf-8")
print("generated", len(CASES_LIST), "cases")
