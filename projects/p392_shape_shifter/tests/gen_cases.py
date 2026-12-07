#!/usr/bin/env python3
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
TASK_ID = "p392_shape_shifter"


def mask(width, height, rule):
    chars = []
    for y in range(height):
        for x in range(width):
            chars.append("1" if rule(x, y) else "0")
    return "".join(chars)


def write_case(cases, case_id, tag, text, description):
    CASES.mkdir(parents=True, exist_ok=True)
    if not text.endswith("\n"):
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def stress_lines(seed, target_steps, churn):
    rng = random.Random(seed)
    width = 8
    height = 6
    pattern = mask(width, height, lambda x, y: (x + 2 * y) % 3 != 1)
    lines = ["INIT %d %d %s" % (width, height, pattern)]
    ids = list(range(1, 31))
    state = {}
    next_id = 1
    steps = 0
    while steps < target_steps:
        action = rng.randrange(10)
        if action <= 2 and next_id <= 40 and len(state) < 30:
            pid = next_id
            next_id += 1
            kind = rng.choice(["S", "T", "C"])
            size = rng.randrange(1, 4)
            lines.append("ADD %d %s %d" % (pid, kind, size))
            state[pid] = False
        elif action == 3 and state:
            pid = rng.choice(sorted(state))
            x = rng.randrange(-1, width + 1)
            y = rng.randrange(-1, height + 1)
            lines.append("PLACE %d %d %d" % (pid, x, y))
        elif action == 4 and state:
            pid = rng.choice(sorted(state))
            lines.append("ROTATE %d" % pid)
        elif action == 5 and state:
            pid = rng.choice(sorted(state))
            lines.append("REMOVE %d" % pid)
            del state[pid]
        elif action == 6:
            lines.append("UNDO" if rng.randrange(3) else "UNDO 3")
        elif action == 7:
            lines.append("STATS")
        elif action == 8 and churn:
            lines.append("STATE")
        else:
            pid = rng.randrange(1, 12)
            lines.append("ADD %d S 1" % pid)
            if pid not in state:
                state[pid] = False
        steps += 1
        if steps % 50 == 0 and churn:
            lines.append("STATS")
            steps += 1
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines)


def build_cases():
    cases = []
    write_case(cases, "01_smoke_basic", "smoke",
               "INIT 4 4 1111111111111111\nADD 1 S 2\nPLACE 1 0 0\nSTATE\nSTATS\nQUIT",
               "Initialize, add one square, place it and print state/statistics")
    write_case(cases, "02_smoke_workflow", "smoke",
               "INIT 5 4 01110111101111001110\n\nADD 1 T 2\nPLACE 1 1 0\n"
               "ADD 2 C 3\nPLACE 2 2 1\nROTATE 1\nSTATE\nUNDO\nSTATS\nQUIT",
               "Basic multi-piece workflow with rotation and one undo")
    write_case(cases, "03_func_init_state", "functional",
               "STATE\nINIT 3 2 101011\nSTATE\nSTATS\nQUIT",
               "State before initialization and target-only board reporting")
    write_case(cases, "04_func_add_place", "functional",
               "INIT 6 5 111111111111111111111111111111\nADD 8 S 3\nADD 9 T 2\n"
               "PLACE 8 0 0\nPLACE 9 3 0\nSTATE\nSTATS\nQUIT",
               "Add multiple piece types and place them on a full target")
    write_case(cases, "05_func_rotate_shapes", "functional",
               "INIT 6 6 111111111111111111111111111111111111\n"
               "ADD 3 T 3\nPLACE 3 0 0\nROTATE 3\nROTATE 3\nROTATE 3\n"
               "ADD 4 C 3\nPLACE 4 3 1\nROTATE 4\nSTATE\nQUIT",
               "Exercise triangle orientation cycle and symmetric circle rotation")
    write_case(cases, "06_func_remove_undo", "functional",
               "INIT 5 5 1111111111111111111111111\nADD 1 S 2\nPLACE 1 0 0\n"
               "REMOVE 1\nUNDO\nUNDO\nSTATE\nSTATS\nQUIT",
               "Remove a placed piece and replay snapshots to recover it")
    write_case(cases, "07_func_stats_scoring", "functional",
               "INIT 5 4 11000110001100011000\nADD 1 S 2\nPLACE 1 0 0\n"
               "ADD 2 T 2\nPLACE 2 2 2\nADD 3 S 1\nPLACE 3 4 0\nSTATS\nSTATE\nQUIT",
               "Mixed on-target and off-target coverage with integer scoring")
    write_case(cases, "08_func_layout_match", "functional",
               "INIT 4 4 1111111111111111\nADD 1 S 2\nPLACE 1 0 0\n"
               "ADD 2 S 2\nPLACE 2 2 0\nADD 3 S 2\nPLACE 3 0 2\n"
               "ADD 4 S 2\nPLACE 4 2 2\nSTATS\nSTATE\nQUIT",
               "Four squares form a complete target layout")
    write_case(cases, "09_func_multi_undo", "functional",
               "INIT 4 4 0000000000000000\nADD 1 S 1\nPLACE 1 0 0\n"
               "ADD 2 T 2\nPLACE 2 2 2\nROTATE 2\nUNDO 3\nSTATE\nUNDO 9\nSTATS\nQUIT",
               "Batch undo beyond several actions then request too many snapshots")
    write_case(cases, "10_func_cross_command", "functional",
               "INIT 6 5 111111111111111111111111111111\nADD 5 T 2\nPLACE 5 0 0\n"
               "ADD 7 C 3\nPLACE 7 2 1\nPLACE 5 3 3\nROTATE 7\nREMOVE 5\n"
               "UNDO\nUNDO\nSTATE\nSTATS\nQUIT",
               "Cross-command transitions including move, rotate, remove and undo")
    write_case(cases, "11_edge_empty", "boundary",
               "\n   \n\t\nQUIT",
               "Whitespace-only input is ignored and exits cleanly")
    write_case(cases, "12_edge_thresholds", "boundary",
               "INIT 1 1 1\nADD 1 S 1\nPLACE 1 0 0\n"
               "INIT 4 4 1111111111111111\nADD 2 S 4\nPLACE 2 0 0\n"
               "ADD 3 S 4\nPLACE 3 1 0\nROTATE 3\nSTATS\nQUIT",
               "One-cell board, size four threshold and exact edge coordinates")
    write_case(cases, "13_edge_zero_neg_extremes", "boundary",
               "INIT 3 3 111111111\nADD 1 S 0\nADD 2 S 5\nADD 3 X 1\n"
               "ADD 4 S 1\nPLACE 4 -1 0\nPLACE 4 0 -1\nPLACE 4 2 2\n"
               "ADD 5 S 4\nPLACE 5 0 0\nSTATE\nQUIT",
               "Zero, negative and extreme numeric arguments rejected safely")
    write_case(cases, "14_edge_single_and_ties", "boundary",
               "INIT 4 3 110011000000\nADD 5 S 1\nPLACE 5 1 0\n"
               "ADD 2 S 1\nPLACE 2 0 0\nADD 7 S 1\nPLACE 7 1 1\n"
               "STATS\nSTATE\nQUIT",
               "Equal contribution scores force deterministic ascending-ID ties")
    write_case(cases, "15_cf_early_exits", "control_flow",
               "ADD 1 S 1\nSTATE\nSTATS\nINIT 2 2 1001\n"
               "ADD 1 S 1\nPLACE 1 1 0\nPLACE 1 0 0\nROTATE 1\n"
               "ADD 2 C 1\nUNDO 0\nSTATS\nQUIT",
               "Guard clauses before initialization and invalid early exits")
    write_case(cases, "16_cf_loop_continue_break", "control_flow",
               "INIT 4 3 111111111111\nADD 1 S 1\nPLACE 1 3 2\n"
               "PLACE 1 0 0\nADD 2 T 2\nPLACE 2 2 0\nROTATE 2\n"
               "REMOVE 2\nUNDO\nPLACE 2 1 1\nADD 3 C 1\nREMOVE 3\n"
               "UNDO 2\nSTATS\nQUIT",
               "Alternating successful and failing transitions exercise loop exits")
    write_case(cases, "17_err_syntax_args", "error_handling",
               "INIT 2 2 1001 extra\nADD 1 S\nPLACE\nROTATE 1 2\n"
               "WIBBLE 1\nINIT x 2 1001\nADD 2 Q 1\nADD 3 S 9\n"
               "INIT 2 2 10\nINIT 2 2 1001\nADD 4 S 1\nSTATS\nQUIT",
               "Wrong token counts, bad types and malformed masks followed by recovery")
    write_case(cases, "18_err_domain_recovery", "error_handling",
               "INIT 3 3 111111111\nADD 1 S 2\nPLACE 1 0 0\n"
               "ADD 1 T 2\nPLACE 2 0 0\nPLACE 1 2 2\nROTATE 9\n"
               "UNDO 4\nADD 3 T 2\nPLACE 3 1 1\nSTATE\nSTATS\nQUIT",
               "Duplicate, missing, bounds, collision and empty-undo recovery")
    write_case(cases, "19_stress_scale", "stress",
               stress_lines(11, 620, False),
               "Deterministic 620-command scale run with aggregate snapshots")
    write_case(cases, "20_stress_adversarial_churn", "stress",
               stress_lines(29, 700, True),
               "Long adversarial churn interleaving add, place, remove and undo")
    write_case(cases, "21_func_geometry_rotation", "functional",
               "INIT 7 7 1111111111111111111111111111111111111111111111111\n"
               "ADD 1 T 4\nPLACE 1 0 0\nROTATE 1\nSTATE\nROTATE 1\n"
               "ADD 2 C 4\nPLACE 2 3 3\nROTATE 2\nROTATE 2\nSTATE\nSTATS\nQUIT",
               "Large triangle and even-sized diamond geometry across rotations")
    write_case(cases, "22_edge_board_extremes", "boundary",
               "INIT 12 12 %s\nSTATE\nADD 1 S 4\nPLACE 1 0 0\n"
               "ADD 2 S 4\nPLACE 2 8 8\nADD 3 T 4\nPLACE 3 4 4\n"
               "STATS\nQUIT" % ("1" * 144),
               "Maximum board dimensions and corner placements")
    return cases


def main():
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
