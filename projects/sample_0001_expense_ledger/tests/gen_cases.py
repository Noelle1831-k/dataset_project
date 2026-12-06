#!/usr/bin/env python3
"""Deterministic generator for 22 high-difficulty semantic-preservation test cases."""

from __future__ import annotations

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"


def main() -> None:
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    # Clean old cases if re-running
    for old in CASES_DIR.glob("*.in"):
        old.unlink()
    for old in CASES_DIR.glob("*.out"):
        old.unlink()

    specs: list[tuple[str, str, str, list[str], int]] = []

    def add(cid: str, tag: str, desc: str, lines: list[str], timeout_ms: int = 2000) -> None:
        specs.append((cid, tag, desc, lines, timeout_ms))

    # --- 1. SMOKE (2 cases) ---
    add("01_smoke_basic", "smoke", "Basic add, summary, list", [
        "ADD food 1250 lunch",
        "ADD transit 300 metro",
        "SUMMARY",
        "LIST food",
        "STATS",
    ])
    add("02_smoke_budget_undo", "smoke", "Budget alert, top, and undo smoke", [
        "BUDGET food 2000",
        "ADD food 1500 dinner",
        "ADD food 600 coffee",
        "TOP 2",
        "UNDO",
        "SUMMARY",
    ])

    # --- 2. FUNCTIONAL (8 cases) ---
    add("03_func_crud_monotonic_ids", "functional", "ID monotonicity across deletes and re-adds", [
        "ADD books 2500 algo",
        "ADD books 1800 sys",
        "DEL 1",
        "ADD books 900 graph",
        "LIST books",
        "SUMMARY",
        "STATS",
    ])
    add("04_func_undo_chains", "functional", "Multi-step interleaved ADD/DEL undo chains", [
        "BUDGET food 1000",
        "ADD food 600 a",
        "ADD food 500 b",
        "DEL 1",
        "SUMMARY",
        "UNDO",
        "SUMMARY",
        "UNDO",
        "SUMMARY",
        "UNDO",
        "SUMMARY",
        "UNDO",
    ])
    add("05_func_range_filtering", "functional", "Inclusive range sum/min/max filtering", [
        "ADD a 100 x1",
        "ADD b 250 x2",
        "ADD c 500 x3",
        "ADD d 750 x4",
        "ADD e 1000 x5",
        "RANGE 250 750",
        "RANGE 100 100",
        "RANGE 1000 1000",
        "RANGE 251 749",
        "DEL 3",
        "RANGE 250 750",
    ])
    add("06_func_stats_odd_even_outliers", "functional", "Odd/even median and strict >2*mean outlier counting", [
        "ADD x 100 a",
        "STATS",
        "ADD x 100 b",
        "STATS",
        "ADD x 100 c",
        "ADD x 100 d",
        "ADD x 1000 spike",
        "STATS",
        "ADD x 100 e",
        "STATS",
        "DEL 5",
        "STATS",
    ])
    add("07_func_top_tiebreak_update", "functional", "Deterministic lexicographical tie-breaks in TOP and SUMMARY", [
        "ADD zeta 1000 z1",
        "ADD alpha 1000 a1",
        "ADD mid 1000 m1",
        "ADD topcat 2000 t1",
        "TOP 10",
        "ADD alpha 1000 a2",
        "TOP 3",
        "DEL 4",
        "TOP 3",
        "SUMMARY",
    ])
    add("08_func_budget_updates", "functional", "Updating existing budget upward/downward and alert triggering", [
        "BUDGET cloud 500",
        "ADD cloud 400 vm1",
        "BUDGET cloud 300",
        "ADD cloud 100 vm2",
        "BUDGET cloud 1000",
        "ADD cloud 200 vm3",
        "SUMMARY",
    ])
    add("09_func_multi_category_list", "functional", "LIST isolation across categories after delete and undo", [
        "ADD food 100 apple",
        "ADD rent 9000 apt",
        "ADD food 200 bread",
        "ADD food 300 cheese",
        "DEL 3",
        "LIST food",
        "LIST rent",
        "LIST missing",
        "UNDO",
        "LIST food",
    ])
    add("10_func_quit_early", "functional", "QUIT stops command processing immediately", [
        "ADD food 500 snack",
        "SUMMARY",
        "QUIT",
        "ADD food 9999 ignored",
        "SUMMARY",
    ])

    # --- 3. BOUNDARY (4 cases) ---
    add("11_edge_empty_whitespace", "boundary", "Empty and whitespace-only stdin", [
        "",
        "   ",
        "\t  \t",
    ])
    add("12_edge_exact_thresholds", "boundary", "Exact < vs <= vs == boundaries for budget, range, and outliers", [
        "BUDGET b 1000",
        "ADD b 1000 exact_eq",
        "ADD b 1 one_over",
        "DEL 2",
        "RANGE 999 999",
        "RANGE 1000 1000",
        "RANGE 1001 1001",
        "ADD b 2000 exact_double",
        "STATS",
        "ADD b 3001 strict_outlier",
        "STATS",
    ])
    add("13_edge_large_safe_ints", "boundary", "Large >32-bit integers within 53-bit safe range", [
        "BUDGET infra 5000000000",
        "ADD infra 3000000000 s1",
        "ADD infra 3000000000 s2",
        "RANGE 2999999999 3000000001",
        "STATS",
        "SUMMARY",
        "TOP 1",
    ])
    add("14_edge_empty_state_ops", "boundary", "All queries on empty state and after deleting all items", [
        "SUMMARY",
        "STATS",
        "TOP 3",
        "LIST food",
        "RANGE 1 100",
        "UNDO",
        "ADD food 42 only",
        "DEL 1",
        "SUMMARY",
        "STATS",
        "TOP 1",
        "LIST food",
        "RANGE 1 100",
    ])

    # --- 4. CONTROL FLOW (3 cases) ---
    add("15_cf_guard_shortcircuit", "control_flow", "Exercises && short-circuit, early returns, and compound range checks", [
        "RANGE 500 100",
        "RANGE 0 100",
        "RANGE -5 10",
        "ADD cat 500 item",
        "RANGE 500 499",
        "RANGE 501 600",
        "RANGE 100 499",
        "RANGE 500 500",
        "BUDGET cat 500",
        "DEL 1",
        "UNDO",
        "DEL 1",
        "DEL 1",
        "SUMMARY",
    ])
    add("16_cf_loop_continue_break", "control_flow", "Interleaved active/deleted entries stressing skip-deleted loops and top-K break", [
        *[f"ADD c{i % 4} {(i + 1) * 50} lbl_{i}" for i in range(1, 25)],
        *[f"DEL {i}" for i in range(1, 25, 2)],
        "LIST c1",
        "LIST c2",
        "TOP 2",
        "RANGE 200 900",
        "STATS",
        "SUMMARY",
    ])
    add("17_cf_alternating_undo_redo_state", "control_flow", "Alternating ADD/DEL/UNDO verifying category zeroing and budget re-checks", [
        "BUDGET g 500",
        "ADD g 500 a",
        "ADD g 1 b",
        "UNDO",
        "ADD g 1 c",
        "DEL 3",
        "DEL 1",
        "SUMMARY",
        "UNDO",
        "UNDO",
        "SUMMARY",
        "TOP 5",
    ])

    # --- 5. ERROR HANDLING (3 cases) ---
    add("18_err_syntax_and_types", "error_handling", "Unknown cmds, bad arg counts, non-numeric, zero/negative values + recovery", [
        "UNKNOWN foo",
        "ADD food 0 zero",
        "ADD food -50 neg",
        "ADD food 12.5 float_bad",
        "ADD food abc alpha",
        "ADD food 100",
        "ADD food 100 lbl extra",
        "BUDGET food 0",
        "BUDGET food -1",
        "BUDGET food",
        "TOP 0",
        "TOP -2",
        "TOP abc",
        "RANGE 10",
        "RANGE 10 5",
        "SUMMARY extra",
        "STATS extra",
        "UNDO extra",
        "QUIT extra",
        "ADD food 250 recovered",
        "SUMMARY",
        "STATS",
    ])
    add("19_err_not_found_and_double_del", "error_handling", "Deleting missing/already-deleted IDs does not pollute undo stack", [
        "DEL 1",
        "DEL 0",
        "DEL -5",
        "ADD food 400 tea",
        "DEL 1",
        "DEL 1",
        "DEL 999999",
        "UNDO",
        "LIST food",
        "UNDO",
        "UNDO",
        "SUMMARY",
    ])
    add("20_err_recovery_under_budget", "error_handling", "Errors interspersed with valid state transitions preserve exact totals", [
        "BUDGET travel 1000",
        "ADD travel -100 bad1",
        "ADD travel 600 train",
        "BOGUS_CMD 1 2 3",
        "DEL 99",
        "ADD travel 500 flight",
        "RANGE 900 100",
        "UNDO",
        "ADD travel 300 bus",
        "SUMMARY",
        "STATS",
    ])

    # --- 6. STRESS (2 cases) ---
    rng = random.Random(2026)
    cats = [f"cat_{i:02d}" for i in range(15)]
    scale_lines: list[str] = []
    for i, c in enumerate(cats[:8]):
        scale_lines.append(f"BUDGET {c} {(i + 1) * 15000}")
    next_id = 1
    active_ids: list[int] = []
    for step in range(1, 701):
        r = rng.random()
        if r < 0.62 or not active_ids:
            c = rng.choice(cats)
            amt = rng.randint(50, 5000)
            scale_lines.append(f"ADD {c} {amt} lbl_{step}")
            active_ids.append(next_id)
            next_id += 1
        elif r < 0.80:
            victim = rng.choice(active_ids)
            active_ids.remove(victim)
            scale_lines.append(f"DEL {victim}")
        elif r < 0.88:
            lo = rng.randint(50, 2500)
            hi = lo + rng.randint(0, 2500)
            scale_lines.append(f"RANGE {lo} {hi}")
        elif r < 0.94:
            scale_lines.append(f"TOP {rng.randint(1, 8)}")
        else:
            scale_lines.append("STATS")
    scale_lines.extend(["SUMMARY", "STATS", "TOP 10", "LIST cat_00"])
    add("21_stress_scale_700", "stress", "700-command deterministic mixed workload", scale_lines, timeout_ms=3000)

    rng2 = random.Random(9001)
    churn_lines: list[str] = ["BUDGET hot 5000", "BUDGET cold 8000"]
    nid = 1
    for step in range(1, 451):
        c = "hot" if step % 3 != 0 else "cold"
        amt = 100 * ((step * 37) % 90 + 1)
        churn_lines.append(f"ADD {c} {amt} c_{step}")
        nid += 1
        if step % 4 == 0:
            churn_lines.append(f"DEL {nid - 1}")
        if step % 6 == 0:
            churn_lines.append("UNDO")
        if step % 9 == 0:
            churn_lines.append("UNDO")
        if step % 45 == 0:
            lo = rng2.randint(100, 4000)
            churn_lines.append(f"RANGE {lo} {lo + 3000}")
            churn_lines.append("STATS")
            churn_lines.append("TOP 3")
    churn_lines.extend(["SUMMARY", "STATS"])
    add("22_stress_adversarial_churn", "stress", "Adversarial ADD/DEL/UNDO churn workload", churn_lines, timeout_ms=3000)

    manifest_cases = []
    for cid, tag, desc, lines, timeout_ms in specs:
        in_rel = f"cases/{cid}.in"
        out_rel = f"cases/{cid}.out"
        content = "\n".join(lines) + ("\n" if lines else "")
        (ROOT / in_rel).write_text(content, encoding="utf-8")
        manifest_cases.append({
            "id": cid,
            "tag": tag,
            "in_file": in_rel,
            "out_file": out_rel,
            "expected_exit_code": 0,
            "timeout_ms": timeout_ms,
            "description": desc,
        })

    manifest = {
        "schema_version": "2.0",
        "task_id": "sample_0001_expense_ledger",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print(f"Generated {len(manifest_cases)} test cases in {CASES_DIR}")


if __name__ == "__main__":
    main()
