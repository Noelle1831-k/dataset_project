#!/usr/bin/env python3
"""Generate deterministic semantic-preservation cases for the CLI."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)
MANIFEST = []

BOARD_A = [
    [0, 1, 2, 0],
    [1, 0, 0, 2],
    [2, 0, 1, 1],
    [0, 2, 1, 0],
]

BOARD_TIE = [
    [0, 1, 2],
    [1, 2, 0],
    [2, 0, 1],
]

BOARD_3 = [
    [0, 1, 2],
    [1, 0, 0],
    [2, 2, 1],
]

BOARD_CHURN = [
    [0, 1, 2, 3, 0],
    [1, 2, 3, 0, 1],
    [2, 3, 0, 1, 2],
    [3, 0, 1, 2, 3],
    [0, 1, 2, 3, 0],
]


def paint(board):
    lines = []
    for r, row in enumerate(board):
        for c, value in enumerate(row):
            lines.append("SET %d %d %d" % (r, c, value))
    return lines


def add_case(case_id, tag, lines, description):
    CASES.mkdir(parents=True, exist_ok=True)
    in_file = "cases/%s.in" % case_id
    out_file = "cases/%s.out" % case_id
    text = "\n".join(lines)
    if text:
        text += "\n"
    (ROOT / in_file).write_text(text, encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": in_file,
        "out_file": out_file,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", [
    "INIT 4 4 4 7 8 20",
    "STATE",
    "STATS",
    "QUIT",
], "Initialize a board, read it, and summarize it.")

add_case("02_smoke_workflow", "smoke", [
    "INIT 4 4 3 11 6 12",
] + paint(BOARD_A) + [
    "SCAN",
    "SWAP 0 0 1 0",
    "STATE",
    "STATS",
    "QUIT",
], "Complete scan, authored board, valid swap, and report workflow.")

add_case("03_func_init_state", "functional", [
    "INIT 3 3 3 0 5 9",
    "STATE",
    "STATS",
    "INIT 4 4 6 999999 2 1000",
    "STATE",
    "QUIT",
], "Reinitialize state and exercise extreme valid dimensions.")

add_case("04_func_swap_clear", "functional", [
    "INIT 4 4 3 5 7 50",
] + paint(BOARD_A) + [
    "SWAP 0 0 1 0",
    "STATE",
    "STATS",
    "QUIT",
], "A valid swap creates a horizontal triple and scores it.")

add_case("05_func_invalid_swap", "functional", [
    "INIT 4 4 3 5 7 50",
] + paint(BOARD_A) + [
    "SWAP 0 0 0 1",
    "SWAP 0 0 2 2",
    "SWAP 0 3 1 3",
    "STATE",
    "STATS",
    "QUIT",
], "Rejected swaps preserve score, moves and the board.")

add_case("06_func_undo", "functional", [
    "INIT 4 4 3 5 7 50",
] + paint(BOARD_A) + [
    "SWAP 0 0 1 0",
    "UNDO",
    "STATE",
    "UNDO",
    "STATE",
    "QUIT",
], "Undo rolls back a swap and then the preceding paint operation.")

add_case("07_func_scan", "functional", [
    "INIT 4 4 3 5 7 50",
] + paint(BOARD_A) + [
    "SCAN",
    "SET 0 1 0",
    "SCAN",
    "SCAN",
    "QUIT",
], "Scan ranks legal swaps before and after an authored edit.")

add_case("08_func_stats", "functional", [
    "INIT 4 4 3 5 7 50",
] + paint(BOARD_A) + [
    "SWAP 0 0 1 0",
    "STATS",
    "STATE",
    "STATS",
    "QUIT",
], "Statistics reflect cascades, moves and color frequencies.")

add_case("09_func_cascade_combo", "functional", [
    "INIT 5 5 3 21 20 900",
] + paint([
    [0, 1, 2, 0, 1],
    [1, 0, 0, 2, 2],
    [2, 0, 1, 1, 0],
    [0, 2, 1, 0, 2],
    [1, 1, 2, 0, 1],
]) + [
    "SWAP 0 0 1 0",
    "SWAP 0 1 1 1",
    "SWAP 0 2 1 2",
    "STATE",
    "STATS",
    "QUIT",
], "Several accepted swaps exercise refill and combo accumulation.")

add_case("10_func_target_win", "functional", [
    "INIT 4 4 3 5 5 3",
] + paint(BOARD_A) + [
    "SWAP 0 0 1 0",
    "STATE",
    "SWAP 1 0 1 1",
    "UNDO",
    "STATE",
    "STATS",
    "QUIT",
], "Reaching the target locks the game until undo restores READY.")

add_case("11_edge_empty", "boundary", [
    "",
    "   ",
    "\t",
    "",
    "QUIT",
], "Whitespace-only input is ignored and exits cleanly.")

add_case("12_edge_thresholds", "boundary", [
    "INIT 3 3 3 0 1 4",
] + paint(BOARD_3) + [
    "SWAP 0 0 1 0",
    "STATE",
    "INIT 3 3 3 0 3 1",
] + paint(BOARD_3) + [
    "SWAP 0 0 1 0",
    "STATE",
    "SWAP 0 0 1 0",
    "UNDO",
    "QUIT",
], "Target and move thresholds are tested exactly around equality.")

add_case("13_edge_zero_neg_extremes", "boundary", [
    "INIT 0 4 3 0 1 1",
    "INIT 4 4 3 -1 1 1",
    "INIT 10 10 6 999999 100 1000",
    "SWAP -1 0 0 0",
    "SET 0 0 -1",
    "SET 999999 0 0",
    "SWAP 0 0 10 10",
    "STATE",
    "QUIT",
], "Zero, negative, and extreme coordinates are rejected.")

add_case("14_edge_single_and_ties", "boundary", [
    "INIT 3 3 3 8 1 9",
] + paint(BOARD_TIE) + [
    "STATS",
    "SCAN",
    "SWAP 0 0 0 1",
    "UNDO",
    "QUIT",
], "Equal color frequencies exercise deterministic tie ordering.")

add_case("15_cf_early_exits", "control_flow", [
    "STATE",
    "SWAP 0 0 1 0",
    "UNDO",
    "SCAN",
    "STATS",
    "INIT 4 4 3 5 4 25",
    "SWAP 0 0 1 0",
    "SWAP 0 0 0 1",
    "SWAP 0 0 1 1",
    "QUIT",
], "Pre-init guards and invalid early returns avoid state mutation.")

add_case("16_cf_loop_continue_break", "control_flow", [
    "INIT 5 5 4 33 9 40",
] + paint([
    [0, 1, 2, 3, 0],
    [1, 2, 3, 0, 1],
    [2, 0, 0, 1, 3],
    [3, 0, 1, 2, 0],
    [0, 3, 2, 1, 3],
]) + [
    "SCAN",
    "SWAP 2 1 2 2",
    "UNDO",
    "SCAN",
    "SWAP 0 0 1 0",
    "UNDO",
    "SWAP 3 1 3 2",
    "STATE",
    "QUIT",
], "Scan loops over candidates while swaps and undo alternate paths.")

add_case("17_err_syntax_args", "error_handling", [
    "INIT",
    "INIT 4 4 3 1 5",
    "INIT 4 4 x 1 5 10",
    "SWAP 1 2 3",
    "SWAP a b c d",
    "UNDO 1 2",
    "STATE extra",
    "SCAN extra",
    "STATS extra",
    "BOGUS 1 2 3",
    "INIT 4 4 3 1 5 10",
    "STATE",
    "QUIT",
], "Malformed command shapes recover into a valid initialized state.")

add_case("18_err_domain_recovery", "error_handling", [
    "INIT 4 4 3 5 5 20",
] + paint(BOARD_A) + [
    "SWAP 0 0 0 0",
    "SWAP 0 0 1 1",
    "SET 0 0 9",
    "SWAP 0 0 0 1",
    "SWAP 0 0 1 0",
    "UNDO",
    "SET 2 2 1",
    "UNDO",
    "STATE",
    "STATS",
    "QUIT",
], "Domain errors are followed by valid recovery and rollback commands.")

stress = ["INIT 6 6 5 4242 45 90"]
for i in range(570):
    mode = i % 12
    if mode < 4:
        stress.append("SET %d %d %d" % (
            RNG.randrange(6), RNG.randrange(6), RNG.randrange(5)))
    elif mode < 8:
        r = RNG.randrange(6)
        c = RNG.randrange(5)
        if RNG.randrange(2) == 0:
            stress.append("SWAP %d %d %d %d" % (r, c, r, c + 1))
        else:
            stress.append("SWAP %d %d %d %d" % (r, c, r + 1, c))
    elif mode == 8:
        stress.append("UNDO")
    elif mode == 9:
        stress.append("SCAN")
    elif mode == 10:
        stress.append("STATS")
    else:
        stress.append("STATE")
stress.append("QUIT")
add_case("19_stress_scale", "stress", stress,
         "Hundreds of interleaved edits, swaps, scans and reports.")

churn = ["INIT 5 5 4 9 30 25"] + paint(BOARD_CHURN)
for i in range(560):
    mode = i % 9
    if mode in (0, 1, 2):
        r = RNG.randrange(5)
        c = RNG.randrange(5)
        if RNG.randrange(2) == 0:
            churn.append("SWAP %d %d %d %d" % (r, c, r, c))
        else:
            churn.append("SWAP 1 1 1 2")
    elif mode == 3:
        churn.append("UNDO")
    elif mode == 4:
        churn.append("SCAN")
    elif mode == 5:
        churn.append("SET %d %d %d" % (
            RNG.randrange(5), RNG.randrange(5), RNG.randrange(4)))
    elif mode == 6:
        churn.append("UNDO")
    elif mode == 7:
        churn.append("STATS")
    else:
        churn.append("STATE")
churn.append("QUIT")
add_case("20_stress_adversarial_churn", "stress", churn,
         "Interleaved add, paint, delete-like undo, scans and queries.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p432_color_swap_challenge",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(MANIFEST))
