#!/usr/bin/env python3
"""
Multi-Experiment Leaderboard & Regression Comparator.

Compare 2+ smoke_runner.py evaluation report directories (e.g., baseline vs exp1 vs exp2)
and emit a side-by-side Markdown leaderboard + JSON summary.
"""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path
from typing import Any


def load_run(spec: str) -> tuple[str, dict[str, Any], dict[tuple[str, str, str], dict[str, Any]]]:
    if "=" in spec:
        label, path_str = spec.split("=", 1)
    else:
        path_str = spec
        label = Path(path_str).name
    run_dir = Path(path_str)
    summary = json.loads((run_dir / "summary.json").read_text(encoding="utf-8"))
    cases: dict[tuple[str, str, str], dict[str, Any]] = {}
    case_file = run_dir / "per_case.jsonl"
    if case_file.is_file():
        for line in case_file.read_text(encoding="utf-8").splitlines():
            if not line.strip():
                continue
            row = json.loads(line)
            cases[(row["task_id"], row["lang"], row["case_id"])] = row
    return label, summary, cases


def main() -> int:
    parser = argparse.ArgumentParser(description="Compare multiple smoke-test evaluation runs.")
    parser.add_argument(
        "--runs",
        nargs="+",
        required=True,
        help="List of [label=]report_dir entries. First entry is treated as baseline.",
    )
    parser.add_argument("--out", type=Path, default=None, help="Optional Markdown output file")
    args = parser.parse_args()

    loaded = [load_run(r) for r in args.runs]
    base_label, base_sum, base_cases = loaded[0]
    pct = lambda v: f"{v * 100:.2f}%"

    lines = [
        "# Multi-Experiment Smoke-Test Comparison",
        "",
        f"Baseline run: **`{base_label}`**",
        "",
        "| Run | Micro Case Pass | Δ vs Base | Project Full-Pass | Build OK | 4-Lang Parity | Exec Mean (ms) | P→F Regressions | F→P Fixes |",
        "| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |",
    ]

    for idx, (label, sm, cases) in enumerate(loaded):
        ov = sm["overall"]
        delta = ov["micro_case_pass_rate"] - base_sum["overall"]["micro_case_pass_rate"]
        delta_s = "—" if idx == 0 else f"{delta * 100:+.2f} pp"
        reg = 0
        fix = 0
        if idx > 0 and base_cases and cases:
            for k, bc in base_cases.items():
                if k in cases:
                    if bc["passed"] and not cases[k]["passed"]:
                        reg += 1
                    elif not bc["passed"] and cases[k]["passed"]:
                        fix += 1
        lines.append(
            f"| `{label}` | {ov['cases_passed']}/{ov['cases_total']} ({pct(ov['micro_case_pass_rate'])}) | "
            f"{delta_s} | {pct(ov['project_full_pass_rate'])} | {pct(ov['build_success_rate'])} | "
            f"{pct(ov.get('cross_lang_full_parity_rate', 0.0))} | {ov['exec_ms_mean']} | "
            f"{'—' if idx == 0 else reg} | {'—' if idx == 0 else fix} |"
        )

    report = "\n".join(lines) + "\n"
    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text(report, encoding="utf-8")
    print(report)
    return 0


if __name__ == "__main__":
    sys.exit(main())
