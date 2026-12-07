"""Generate the deterministic Model-B case corpus and manifest."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
SEED = 7777


def emit(cases, ident, tag, description, lines):
    """Write one .in file and append its manifest descriptor."""
    path = os.path.join(CASES_DIR, ident + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines).rstrip() + "\n")
    cases.append(
        {
            "id": ident,
            "tag": tag,
            "in_file": "cases/" + ident + ".in",
            "out_file": "cases/" + ident + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def base_cases(cases):
    """Cover smoke paths, commands, branches and rollback behavior."""
    emit(
        cases, "01_smoke_basic", "smoke", "Init, add two clues, transform and report.",
        ["INIT level=1 mode=asc", "ADD value=400", "ADD value=-7", "STEP n=2",
         "REPORT", "EXIT"],
    )
    emit(
        cases, "02_smoke_workflow", "smoke", "Complete small workflow with filter and undo.",
        ["INIT level=2 mode=desc", "ADD value=620", "ADD value=318", "ADD value=604",
         "STEP n=3", "FILTER order=desc top=2", "UNDO n=1", "REPORT detail=1", "EXIT"],
    )
    emit(
        cases, "03_func_init_add", "functional", "Repeated INIT resets ids and state.",
        ["INIT level=5 mode=desc", "ADD value=1", "ADD value=2", "INIT level=1 mode=asc",
         "ADD value=42", "ADD value=43", "REPORT detail=1", "EXIT"],
    )
    emit(
        cases, "04_func_step", "functional", "Default and explicit STEP counts in both modes.",
        ["INIT level=4 mode=asc", "ADD value=10", "ADD value=20", "STEP", "STEP n=8",
         "INIT level=2 mode=desc", "ADD value=100", "STEP n=5", "REPORT detail=1", "EXIT"],
    )
    emit(
        cases, "05_func_undo", "functional", "UNDO default and multi-snapshot chains.",
        ["INIT level=3 mode=asc", "ADD value=7", "ADD value=8", "STEP n=2", "STEP n=3",
         "UNDO", "UNDO n=2", "REPORT detail=1", "ADD value=11", "STEP", "EXIT"],
    )
    emit(
        cases, "06_func_filter", "functional", "Range, parity, ordering and top-K branches.",
        ["INIT level=2 mode=asc", "ADD value=-9", "ADD value=-4", "ADD value=0",
         "ADD value=3", "ADD value=10", "ADD value=11", "ADD value=12",
         "FILTER min=-4 max=11 parity=even order=asc", "FILTER parity=odd order=desc top=2",
         "FILTER min=50 max=60", "EXIT"],
    )
    emit(
        cases, "07_func_report", "functional", "Statistics with IQR fences and hot alert.",
        ["INIT level=1 mode=asc", "ADD value=-100", "ADD value=-2", "ADD value=-1",
         "ADD value=0", "ADD value=1", "ADD value=2", "ADD value=100", "REPORT",
         "REPORT detail=1", "EXIT"],
    )
    emit(
        cases, "08_func_sort_ties", "functional", "Descending values keep ascending id ties.",
        ["INIT level=1 mode=asc", "ADD value=5", "ADD value=5", "ADD value=5",
         "ADD value=-5", "ADD value=0", "FILTER order=desc", "FILTER order=asc top=4",
         "EXIT"],
    )
    emit(
        cases, "09_func_rollback_chain", "functional", "Undo across step and add boundaries.",
        ["INIT level=3 mode=asc", "ADD value=10", "ADD value=20", "ADD value=30",
         "STEP n=2", "UNDO n=1", "FILTER order=asc", "UNDO n=2", "ADD value=99",
         "STEP", "REPORT detail=1", "EXIT"],
    )
    emit(
        cases, "10_func_cross_command", "functional", "State carries across all command families.",
        ["INIT level=4 mode=desc", "ADD value=500", "ADD value=450", "ADD value=400",
         "STEP n=3", "FILTER min=380 max=500 parity=even order=desc top=2", "UNDO n=1",
         "REPORT", "ADD value=499", "STEP n=2", "FILTER order=desc", "REPORT detail=1", "EXIT"],
    )


def boundary_cases(cases):
    """Exercise empty, exact thresholds, signs and tie-only registries."""
    emit(
        cases, "11_edge_empty", "boundary", "Empty, missing and late state errors.",
        ["REPORT", "FILTER order=asc", "INIT level=1 mode=asc", "REPORT", "FILTER",
         "STEP", "UNDO", "ADD value=0", "REPORT", "FILTER min=0 max=0", "EXIT"],
    )
    emit(
        cases, "12_edge_thresholds", "boundary", "Exact target-1, target and target+1 sweeps.",
        ["INIT level=1 mode=asc", "ADD value=399", "ADD value=400", "ADD value=401",
         "STEP", "FILTER min=400 max=400", "REPORT", "STEP n=4",
         "FILTER min=404 max=404 top=3", "REPORT", "EXIT"],
    )
    emit(
        cases, "13_edge_zero_neg_extremes", "boundary", "Extreme signed values and floor division.",
        ["INIT level=5 mode=desc", "ADD value=-9999", "ADD value=9999", "ADD value=0",
         "ADD value=-1", "ADD value=-2", "ADD value=1", "FILTER min=-9999 max=9999 order=asc",
         "REPORT", "STEP n=8", "REPORT", "EXIT"],
    )
    emit(
        cases, "14_edge_single_and_ties", "boundary", "Single clue then equal-value ties.",
        ["INIT level=2 mode=desc", "ADD value=7", "REPORT", "FILTER top=1", "STEP n=4",
         "ADD value=7", "ADD value=7", "REPORT", "FILTER order=desc top=2",
         "FILTER order=asc top=2", "EXIT"],
    )


def control_cases(cases):
    """Cover early termination, blank-line skipping and guarded undo loops."""
    emit(
        cases, "15_cf_early_exits", "control_flow", "EXIT and QUIT short-circuit later input.",
        ["INIT level=2 mode=asc", "ADD value=1", "STEP", "REPORT", "EXIT",
         "ADD value=999", "STEP n=8", "REPORT"],
    )
    emit(
        cases, "16_cf_loop_continue_break", "control_flow", "Blank lines and repeated guarded undo until empty.",
        ["", "INIT level=3 mode=desc", "ADD value=10", "ADD value=20", "",
         "STEP n=2", "UNDO n=1", "UNDO n=1", "UNDO n=1", "UNDO n=8",
         "FILTER order=asc", "REPORT", "", "QUIT", "ADD value=30"],
    )


def error_cases(cases):
    """Bad syntax and domain failures must be followed by valid recovery."""
    emit(
        cases, "17_err_syntax_args", "error_handling", "Malformed tokens, keys and bounds followed by recovery.",
        ["ADD value=1", "INIT level=1", "INIT level=abc mode=asc", "INIT level=0 mode=asc",
         "INIT level=6 mode=asc", "INIT level=1 mode=sideways", "INIT level=1 mode=asc",
         "ADD", "ADD value=1.5", "ADD value=10000", "ADD value=-10000",
         "ADD value=3 extra=1", "STEP n=0", "STEP n=9", "UNDO n=9",
         "FILTER bogus=1", "FILTER top=0", "REPORT detail=2", "WHAT value=1",
         "ADD value=1", "STEP n=2", "REPORT", "EXIT"],
    )
    emit(
        cases, "18_err_domain_recovery", "error_handling", "Empty operations, inverted ranges and good recovery.",
        ["INIT level=2 mode=asc", "UNDO", "STEP", "ADD value=301", "FILTER min=5 max=-5",
         "FILTER min=abc", "STEP n=-1", "FOO", "ADD value=302", "STEP n=3",
         "FILTER order=desc", "REPORT", "UNDO", "ADD value=9", "STEP", "REPORT detail=1", "EXIT"],
    )


def stress_cases(cases):
    """Generate reproducible high-volume and churn workloads."""
    rng = random.Random(SEED)
    lines = ["INIT level=3 mode=asc"]
    for value in [rng.randint(-500, 700) for _ in range(60)]:
        lines.append("ADD value=" + str(value))
    while len(lines) < 620:
        action = rng.randint(0, 5)
        if action == 0:
            lines.append("STEP n=" + str(rng.randint(1, 8)))
        elif action == 1:
            lines.append(
                "FILTER min=" + str(rng.randint(-900, 0)) + " max="
                + str(rng.randint(1, 900)) + " parity="
                + rng.choice(["any", "even", "odd"]) + " order="
                + rng.choice(["asc", "desc"]) + " top=" + str(rng.randint(1, 20))
            )
        elif action == 2:
            lines.append("REPORT")
        elif action == 3:
            lines.append("UNDO n=1")
        elif action == 4:
            lines.append("ADD value=" + str(rng.randint(-9999, 9999)))
        else:
            lines.append("STEP")
    lines.append("REPORT detail=1")
    lines.append("EXIT")
    emit(cases, "19_stress_scale", "stress", "620+ deterministic mixed commands at scale.", lines)

    rng = random.Random(SEED + 1)
    lines = ["INIT level=2 mode=desc"]
    for cycle in range(80):
        value = rng.randint(-800, 900)
        lines.append("ADD value=" + str(value))
        lines.append("STEP n=" + str(1 + cycle % 8))
        lines.append("FILTER min=" + str(-50 - cycle) + " max=" + str(700 + cycle)
                     + " parity=" + ("even" if cycle % 3 == 0 else "any")
                     + " order=" + ("desc" if cycle % 2 else "asc") + " top=5")
        lines.append("REPORT")
        lines.append("UNDO n=1")
        if cycle % 7 == 0:
            lines.append("ADD value=" + str(rng.randint(-20, 20)))
            lines.append("STEP n=2")
            lines.append("REPORT detail=1")
    lines.append("REPORT detail=1")
    lines.append("EXIT")
    emit(cases, "20_stress_adversarial_churn", "stress",
         "Interleaved create, transform, filter, report and rollback cycles.", lines)


def main():
    """Create cases and the schema-2 manifest from scratch."""
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = []
    base_cases(cases)
    boundary_cases(cases)
    control_cases(cases)
    error_cases(cases)
    stress_cases(cases)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p200_number_mystery",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
