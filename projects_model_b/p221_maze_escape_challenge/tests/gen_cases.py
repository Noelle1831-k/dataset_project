"""Deterministic test-case generator for the Maze Escape Challenge."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES = os.path.join(ROOT, "tests", "cases")
RNG = random.Random(7777)


def level_size(level):
    """Mirror the level-to-maze dimensions contract."""
    return 7 + (level - 1) % 3, 8 + (level - 1) % 4


def corridor_steps(level):
    """Return (direction,row,col) steps along the guaranteed corridor."""
    height, width = level_size(level)
    steps = [("E", 0, col) for col in range(1, width - 1)]
    steps += [("S", row, width - 2) for row in range(1, height)]
    steps.append(("E", height - 1, width - 1))
    return steps


def is_trap(level, row, col):
    """Mirror the deterministic corridor trap predicate."""
    if (row, col) in ((0, 0), (level_size(level)[0] - 1, level_size(level)[1] - 1)):
        return False
    return (row * 31 + col * 17 + level * 19) % 23 == 0


def move_lines(run_id, level, limit=None):
    """Build MOVE lines for the full corridor, optionally truncated."""
    steps = corridor_steps(level)
    if limit is not None:
        steps = steps[:limit]
    return ["MOVE run=%d dir=%s" % (run_id, item[0]) for item in steps]


def bounce_lines(run_id, count):
    """Build an east/west loop that drains one energy per step."""
    return ["MOVE run=%d dir=%s" % (run_id, "E" if index % 2 == 0 else "W")
            for index in range(count)]


def make_cases():
    """Yield the complete ordered case catalogue."""
    cases = []
    cases.append(("01_smoke_basic", "smoke", [
        "INIT level=1 budget=120",
        "MOVE run=1 dir=E",
        "MOVE run=1 dir=E",
        "INSPECT run=1",
        "SCORE run=1",
        "STATS",
        "EXIT",
    ], "Basic initialization, movement, inspection, score and stats."))
    cases.append(("02_smoke_workflow", "smoke", [
        "INIT level=2 budget=160",
        "MOVE run=1 dir=E",
        "MOVE run=1 dir=E",
        "MOVE run=1 dir=E",
        "MOVE run=1 dir=E",
        "UNDO run=1 count=2",
        "INSPECT run=1 cell=0,0",
        "SCORE run=1",
        "STATS",
        "EXIT",
    ], "Short workflow with a two-step rollback."))
    cases.append(("03_func_escape_path", "functional", [
        "INIT level=1 budget=200",
    ] + move_lines(1, 1) + [
        "INSPECT run=1",
        "SCORE run=1",
        "STATS",
        "EXIT",
    ], "Walk the entire guaranteed corridor and escape."))

    trap_level = next(level for level in range(1, 21)
                      if sum(1 for step in corridor_steps(level)
                             if is_trap(level, step[1], step[2])) >= 2)
    trap_steps = corridor_steps(trap_level)
    second_trap = [index for index, step in enumerate(trap_steps)
                   if is_trap(trap_level, step[1], step[2])][1]
    cases.append(("04_func_trap_costs", "functional", [
        "INIT level=%d budget=400" % trap_level,
    ] + move_lines(1, trap_level, second_trap + 1) + [
        "INSPECT run=1",
        "SCORE run=1",
    ] + move_lines(1, trap_level)[second_trap + 1:] + [
        "SCORE run=1",
        "EXIT",
    ], "Cross two deterministic traps and verify costs plus escape."))
    cases.append(("05_func_undo_chain", "functional", [
        "INIT level=3 budget=150",
    ] + move_lines(1, 3, 9) + [
        "UNDO run=1 count=3",
        "INSPECT run=1",
        "UNDO run=1 count=100",
        "MOVE run=1 dir=E",
        "SCORE run=1",
        "EXIT",
    ], "Chained rollback, impossible rollback and recovery move."))
    cases.append(("06_func_inspect_tiles", "functional", [
        "INIT level=5 budget=100",
        "INSPECT run=1",
        "INSPECT run=1 cell=0,0",
        "INSPECT run=1 cell=%d,%d" % (level_size(5)[0] - 1, level_size(5)[1] - 1),
        "INSPECT run=1 cell=1,0",
        "MOVE run=1 dir=E",
        "MOVE run=1 dir=S",
        "INSPECT run=1",
        "EXIT",
    ], "Inspect start, exit, border wall and current tile."))
    cases.append(("07_func_score_states", "functional", [
        "INIT level=1 budget=60",
    ] + move_lines(1, 1, 2) + [
        "INIT level=2 budget=100",
    ] + move_lines(2, 2, 4) + [
        "INIT level=3 budget=40",
    ] + bounce_lines(3, 40) + [
        "SCORE run=1",
        "SCORE run=2",
        "SCORE run=3",
        "STATS",
        "EXIT",
    ], "Compare active, escaped and exhausted scores."))
    cases.append(("08_func_stats_rollup", "functional", [
        "INIT level=1 budget=90",
    ] + move_lines(1, 1, 3) + [
        "INIT level=2 budget=110",
    ] + move_lines(2, 2, 6) + [
        "INIT level=4 budget=130",
    ] + move_lines(3, 4) + [
        "INIT level=6 budget=180",
    ] + move_lines(4, 6, 8) + [
        "INIT level=8 budget=200",
    ] + move_lines(5, 8) + [
        "STATS",
        "SCORE run=4",
        "INSPECT run=5",
        "EXIT",
    ], "Five-run aggregate with mixed completion states."))
    tie_lines = []
    for run_id in range(1, 11):
        tie_lines.append("INIT level=2 budget=80")
        tie_lines.append("MOVE run=%d dir=E" % run_id)
    cases.append(("09_func_rank_ties", "functional", tie_lines + [
        "STATS",
        "STATS",
        "SCORE run=10",
        "EXIT",
    ], "Ten equal runs force numeric-id tie-breaking in the top three."))
    cases.append(("10_func_exhaustion_undo", "functional", [
        "INIT level=1 budget=40",
    ] + bounce_lines(1, 40) + [
        "SCORE run=1",
        "INSPECT run=1",
        "UNDO run=1 count=10",
        "MOVE run=1 dir=E",
        "SCORE run=1",
        "STATS",
        "EXIT",
    ], "Exhaust energy, score it, then revive state through UNDO."))
    cases.append(("11_edge_empty", "boundary", [
        "",
        "   ",
        "STATS",
        "INSPECT run=1",
        "SCORE run=1",
        "UNDO run=1 count=1",
        "",
        "EXIT",
    ], "Empty session, blank lines and missing-run boundaries."))
    cases.append(("12_edge_thresholds", "boundary", [
        "INIT level=1 budget=40",
    ] + bounce_lines(1, 39) + [
        "INSPECT run=1",
        "MOVE run=1 dir=E",
        "SCORE run=1",
        "INIT level=20 budget=2000",
        "INSPECT run=2",
        "STATS",
        "EXIT",
    ], "Exact energy-one and energy-zero transition boundaries."))
    cases.append(("13_edge_extremes", "boundary", [
        "INIT level=0 budget=100",
        "INIT level=21 budget=100",
        "INIT level=1 budget=39",
        "INIT level=1 budget=2001",
        "INIT level=-1 budget=-5",
        "INIT level=1 budget=2000",
        "MOVE run=1 dir=W",
        "MOVE run=999 dir=N",
        "INSPECT run=1 cell=-1,0",
        "INSPECT run=1 cell=0,-1",
        "UNDO run=1 count=101",
        "UNDO run=1 count=0",
        "MOVE run=1 dir=X",
        "SCORE run=1",
        "STATS",
        "EXIT",
    ], "Zero, negative and out-of-range numeric extremes."))
    single = ["INIT level=4 budget=100"] + move_lines(1, 4, 2) + [
        "INIT level=4 budget=100", "MOVE run=2 dir=E",
        "INIT level=4 budget=100",
        "STATS", "SCORE run=1", "INSPECT run=3", "EXIT"]
    cases.append(("14_edge_single_ties", "boundary", single,
                  "Single-run statistics plus a two-run score tie."))
    cases.append(("15_cf_early_exits", "control_flow", [
        "INIT level=1 budget=100",
        "EXIT",
        "MOVE run=1 dir=E",
        "STATS",
        "UNDO run=1 count=1",
    ], "EXIT stops immediately and ignores trailing commands."))
    cases.append(("16_cf_loop_continue", "control_flow", [
        "INIT level=2 budget=100",
        "",
        "NOTACOMMAND",
        "INIT level=2",
        "MOVE run=1 dir=Z",
        "MOVE run=1 dir=E",
        "MOVE run=1 dir=E",
        "MOVE run=1 dir=N",
        "MOVE run=1 dir=S",
        "INSPECT run=1",
        "STATS",
    ], "Invalid lines are skipped while the loop continues to EOF."))
    cases.append(("17_cf_state_guards", "control_flow", [
        "INIT level=1 budget=120",
    ] + move_lines(1, 1) + [
        "MOVE run=1 dir=E",
        "SCORE run=1",
        "UNDO run=1 count=1",
        "MOVE run=1 dir=E",
        "MOVE run=1 dir=W",
        "UNDO run=1 count=99",
        "SCORE run=1",
        "STATS",
        "EXIT",
    ], "Terminal guards, rollback re-activation and guarded retries."))
    cases.append(("18_err_syntax_args", "error_handling", [
        "INIT",
        "INIT level=1",
        "INIT level=1 budget=40 extra=1",
        "INIT level=abc budget=40",
        "INIT level=1 budget=40 level=2",
        "MOVE run=1 dir=N extra=1",
        "STATS x=1",
        "WHAT run=1",
        "INSPECT run=1 cell=9",
        "INIT level=1 budget=40",
        "MOVE run=1 dir=E",
        "SCORE run=1",
        "EXIT",
    ], "Syntax, duplicate-key, unknown-command and shape errors."))
    cases.append(("19_err_domain_recovery", "error_handling", [
        "INIT level=1 budget=100",
        "MOVE run=1 dir=W",
        "MOVE run=1 dir=S",
        "UNDO run=1 count=1",
        "INIT level=1 budget=100",
        "MOVE run=2 dir=E",
        "UNDO run=2 count=1",
        "MOVE run=2 dir=E",
        "SCORE run=2",
        "INIT level=2 budget=120",
        "MOVE run=3 dir=S",
        "INSPECT run=3",
        "STATS",
        "EXIT",
    ], "Bounds, wall, empty-journal errors followed by valid recovery."))

    stress = []
    active_ids = []
    while len(stress) < 650:
        choice = RNG.randrange(100)
        if not active_ids or choice < 22:
            level = RNG.randint(1, 20)
            budget = RNG.randint(40, 400)
            stress.append("INIT level=%d budget=%d" % (level, budget))
            active_ids.append(len(active_ids) + 1)
        elif choice < 63:
            run_id = RNG.choice(active_ids)
            stress.append("MOVE run=%d dir=%s" % (run_id, RNG.choice("NESW")))
        elif choice < 73:
            stress.append("UNDO run=%d count=%d" %
                          (RNG.choice(active_ids), RNG.randint(1, 12)))
        elif choice < 81:
            stress.append("INSPECT run=%d cell=%d,%d" %
                          (RNG.choice(active_ids), RNG.randint(0, 9),
                           RNG.randint(0, 11)))
        elif choice < 89:
            stress.append("SCORE run=%d" % RNG.choice(active_ids))
        else:
            stress.append("STATS")
    stress.append("EXIT")
    cases.append(("20_stress_scale", "stress", stress,
                  "650 deterministic mixed commands over many runs."))

    churn = []
    for cycle in range(14):
        run_id = cycle + 1
        churn.append("INIT level=%d budget=%d" % (1 + cycle % 12, 150))
        churn += bounce_lines(run_id, 20)
        churn.append("UNDO run=%d count=5" % run_id)
        churn.append("INSPECT run=%d" % run_id)
        churn += bounce_lines(run_id, 10)
        churn.append("UNDO run=%d count=8" % run_id)
        churn.append("SCORE run=%d" % run_id)
        churn.append("STATS")
    churn.append("EXIT")
    cases.append(("21_stress_adversarial_churn", "stress", churn,
                  "Interleaved create, move, rollback, inspect and stats cycles."))
    return cases


def main():
    """Write every input file and the schema-v2 manifest atomically."""
    os.makedirs(CASES, exist_ok=True)
    cases = make_cases()
    if not 20 <= len(cases) <= 24:
        raise SystemExit("case count outside required range")
    manifest = {
        "schema_version": "2.0",
        "task_id": "p221_maze_escape_challenge",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    seen = set()
    for case_id, tag, lines, description in cases:
        if case_id in seen:
            raise SystemExit("duplicate case id: " + case_id)
        seen.add(case_id)
        path = os.path.join(CASES, case_id + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(ROOT, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=True)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
