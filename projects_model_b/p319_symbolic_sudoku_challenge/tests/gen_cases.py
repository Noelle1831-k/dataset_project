#!/usr/bin/env python3
"""Deterministically generate the Symbolic Sudoku conformance cases."""

import json
import random
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES = ROOT / "tests" / "cases"
ORACLE = ROOT / "py" / "src" / "main.py"
SOLUTION = ("534678912", "672195348", "198342567", "859761423",
            "426853791", "713924856", "961537284", "287419635", "345286179")
EASY = ("530070000", "600195000", "098000060", "800060003",
        "400803001", "700020006", "060000280", "000419005", "000080079")


def solved_case():
    lines = ["INIT difficulty=easy"]
    for row in range(9):
        for col in range(9):
            if EASY[row][col] == "0":
                lines.append(f"PLACE r={row + 1} c={col + 1} v={SOLUTION[row][col]}")
    lines.extend(["CHECK", "STATS", "QUIT"])
    return "\n".join(lines) + "\n"


def stress_case():
    rng = random.Random(7777)
    lines = ["INIT difficulty=hard"]
    for step in range(650):
        roll = rng.randrange(100)
        if roll < 34:
            lines.append(f"PLACE r={rng.randint(1, 9)} c={rng.randint(1, 9)} v={rng.randint(1, 9)}")
        elif roll < 50:
            lines.append(f"REMOVE r={rng.randint(1, 9)} c={rng.randint(1, 9)}")
        elif roll < 65:
            lines.append("HINT")
        elif roll < 78:
            lines.append(f"UNDO n={rng.randint(1, 4)}")
        elif roll < 91:
            lines.append("CHECK")
        else:
            lines.append("STATS")
        if step % 90 == 89:
            lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def churn_case():
    cycle = ["PLACE r=1 c=3 v=4", "CHECK", "REMOVE r=1 c=3", "UNDO n=2",
             "HINT", "REMOVE r=1 c=3", "UNDO n=1", "CHECK", "STATS"]
    lines = ["INIT difficulty=easy"]
    for _ in range(22):
        lines.extend(cycle)
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


CASES_SPEC = [
    ("01_smoke_basic", "smoke", "INIT difficulty=easy\nSTATS\nCHECK\nQUIT\nPLACE r=1 c=3 v=4\n", "Basic initialization and read-only reports."),
    ("02_smoke_workflow", "smoke", "INIT difficulty=easy\nHINT\nPLACE r=1 c=3 v=4\nCHECK\nUNDO n=1\nSTATS\nEXIT\n", "Hint, place, check, rollback workflow."),
    ("03_func_init_difficulties", "functional", "INIT difficulty=hard\nSTATS\nCHECK\nHINT\nUNDO\nSTATS\nQUIT\n", "Difficulty preset, hint journal and restore."),
    ("04_func_place_remove", "functional", "INIT difficulty=easy\nPLACE r=1 c=3 v=4\nREMOVE r=1 c=3\nREMOVE r=1 c=3\nSTATS\nQUIT\n", "Placement and removal mutate the indexed grid."),
    ("05_func_fixed_occupied", "functional", "INIT difficulty=easy\nPLACE r=1 c=1 v=5\nPLACE r=1 c=3 v=4\nPLACE r=1 c=3 v=4\nREMOVE r=1 c=1\nPLACE r=1 c=3 v=5\nPLACE r=1 c=3 v=4\nCHECK\nQUIT\n", "Immutable clues, occupied cells, conflicts and recovery."),
    ("06_func_hint_policy", "functional", "INIT difficulty=medium\nHINT\nCHECK\nHINT\nSTATS\nQUIT\n", "Deterministic fewest-candidate hint policy."),
    ("07_func_undo_chain", "functional", "INIT difficulty=easy\nPLACE r=1 c=3 v=4\nPLACE r=1 c=4 v=6\nUNDO\nUNDO n=5\nCHECK\nSTATS\nQUIT\n", "Multi-step rollback stops cleanly at empty history."),
    ("08_func_remove_replace", "functional", "INIT difficulty=easy\nPLACE r=1 c=3 v=4\nPLACE r=2 c=3 v=7\nREMOVE r=1 c=3\nPLACE r=1 c=3 v=4\nUNDO n=2\nCHECK\nQUIT\n", "Remove then replace and roll back two transactions."),
    ("09_func_solved_boundary", "functional", solved_case(), "Complete solution reaches solved status and bonus score."),
    ("10_func_state_crosscheck", "functional", "INIT difficulty=medium\nPLACE r=2 c=1 v=0\nSTATS\nHINT\nREMOVE r=1 c=1\nCHECK\nQUIT\n", "Cross-command state and invalid value rejection."),
    ("11_edge_empty", "boundary", "\n\n   \nQUIT\n\n", "Blank input lines produce no output."),
    ("12_edge_thresholds", "boundary", "INIT\nPLACE r=0 c=1 v=5\nPLACE r=10 c=1 v=5\nPLACE r=1 c=1 v=0\nPLACE r=1 c=1 v=10\nPLACE r=1 c=3 v=4\nUNDO n=0\nUNDO n=2\nCHECK\nSTATS\nQUIT\n", "Exact coordinate and symbol boundary sweeps."),
    ("13_edge_negative_values", "boundary", "INIT difficulty=easy\nPLACE R=-1 C=1 V=5\nPLACE R=1 C=-1 V=5\nPLACE R=1 C=3 V=-4\nINIT difficulty=easy EXTRA=1\nPLACE R=1 C=3 V=4\nCHECK\nQUIT\n", "Signed negatives and surplus arguments are rejected."),
    ("14_edge_single_ties", "boundary", "INIT difficulty=hard\nHINT\nHINT\nHINT\nHINT\nCHECK\nQUIT\n", "Single-candidate ranking and row-major tie stability."),
    ("15_cf_early_exit", "control_flow", "INIT difficulty=easy\nCHECK\nQUIT\nPLACE r=1 c=3 v=4\nBOGUS\n", "QUIT short-circuits remaining input."),
    ("16_cf_guards_loops", "control_flow", "\nHINT\n\nUNKNOWN\nCHECK\n\nSTATS\nEXIT\nHINT\n", "Blank-line continue, error recovery and EXIT break."),
    ("17_err_syntax_args", "error_handling", "PLACE R=1 C=2\nPLACE R=1 C=2 V=x\nPLACE R=1 C=2 V=3 EXTRA=1\nINIT DIFFICULTY=insane\nBOGUS\nHINT N=2\nUNDO N=-2\nCHECK\nQUIT\n", "Malformed syntax and argument types each emit one error."),
    ("18_err_domain_recovery", "error_handling", "INIT\nREMOVE R=1 C=1\nPLACE R=1 C=1 V=5\nPLACE R=1 C=3 V=5\nREMOVE R=1 C=3\nUNDO\nPLACE R=1 C=3 V=4\nCHECK\nPLACE R=1 C=3 V=4\nSTATS\nQUIT\n", "Domain errors recover and preserve usable state."),
    ("19_stress_scale", "stress", stress_case(), "650 seeded mixed operations with periodic reports."),
    ("20_stress_adversarial_churn", "stress", churn_case(), "Repeated create/update/remove/undo/query churn."),
]


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest = {"schema_version": "2.0", "task_id": "p319_symbolic_sudoku_challenge",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case_id, tag, text, description in CASES_SPEC:
        in_path = CASES / f"{case_id}.in"
        out_path = CASES / f"{case_id}.out"
        in_path.write_text(text, encoding="utf-8")
        proc = subprocess.run([sys.executable, str(ORACLE)], input=text,
                              text=True, capture_output=True, check=True)
        out_path.write_text(proc.stdout, encoding="utf-8")
        manifest["cases"].append({
            "id": case_id, "tag": tag, "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out", "expected_exit_code": 0,
            "timeout_ms": 2000, "description": description,
        })
    manifest_path = ROOT / "tests" / "manifest.json"
    manifest_path.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(manifest['cases'])} cases")


if __name__ == "__main__":
    main()
