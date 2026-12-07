"""Deterministic case builder for the SportGame progress tracker."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, description, lines):
    """Register one input case."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/{}.in".format(case_id),
        "out_file": "cases/{}.out".format(case_id),
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "lines": lines,
    })


def build_manual_cases():
    """Add hand-shaped cases covering every protocol branch."""
    add("01_smoke_basic", "smoke", "Register, log, report, and rank",
        ["REGISTER athlete=ada sport=running",
         "LOG athlete=ada game=g1 score=750 minutes=30",
         "REPORT athlete=ada",
         "RANK sport=running limit=2",
         "EXIT"])
    add("02_smoke_workflow", "smoke", "Two-athlete update/remove workflow",
        ["REGISTER athlete=bea sport=cycling", "REGISTER athlete=cal sport=cycling",
         "LOG athlete=bea game=g1 score=640 minutes=45",
         "LOG athlete=bea game=g2 score=720 minutes=50",
         "LOG athlete=cal game=g1 score=810 minutes=40",
         "RANK sport=cycling", "UPDATE athlete=bea game=g1 score=700 minutes=47",
         "REPORT athlete=bea", "REMOVE athlete=cal game=g1",
         "ROLLBACK steps=1", "RANK sport=cycling limit=1", "QUIT"])
    add("03_func_register_guardrails", "functional", "Duplicate, invalid id/sport, empty reports",
        ["REGISTER athlete=ada sport=running", "REGISTER athlete=ada sport=cycling",
         "REGISTER athlete=bad! sport=running", "REGISTER athlete=bo sport=chess",
         "REGISTER athlete=cy sport=swimming", "REPORT athlete=cy",
         "RANK sport=swimming", "EXIT"])
    add("04_func_log_update_remove", "functional", "Record lifecycle with full rollback",
        ["REGISTER athlete=ana sport=running", "LOG athlete=ana game=g1 score=500 minutes=20",
         "LOG athlete=ana game=g1 score=700 minutes=25",
         "UPDATE athlete=ana game=g2 score=600 minutes=21",
         "UPDATE athlete=ana game=g1 score=600 minutes=21",
         "REMOVE athlete=ana game=g1", "REPORT athlete=ana",
         "ROLLBACK steps=1", "REPORT athlete=ana",
         "ROLLBACK steps=3", "REPORT athlete=ana", "EXIT"])
    add("05_func_report_statistics", "functional", "Median, mean, outlier and delta math",
        ["REGISTER athlete=stat sport=lifting",
         "LOG athlete=stat game=g1 score=100 minutes=10",
         "LOG athlete=stat game=g2 score=400 minutes=20",
         "LOG athlete=stat game=g3 score=900 minutes=30",
         "LOG athlete=stat game=g4 score=800 minutes=40",
         "REPORT athlete=stat",
         "REGISTER athlete=odd sport=swimming",
         "LOG athlete=odd game=g1 score=0 minutes=1",
         "LOG athlete=odd game=g2 score=1000 minutes=60",
         "LOG athlete=odd game=g3 score=0 minutes=2",
         "REPORT athlete=odd", "EXIT"])
    add("06_func_rank_ties", "functional", "Deterministic best/total/id tie-breaks",
        ["REGISTER athlete=r1 sport=running", "REGISTER athlete=r2 sport=running",
         "REGISTER athlete=r3 sport=running", "REGISTER athlete=r4 sport=running",
         "LOG athlete=r1 game=g1 score=900 minutes=20",
         "LOG athlete=r1 game=g2 score=800 minutes=20",
         "LOG athlete=r2 game=g1 score=900 minutes=20",
         "LOG athlete=r2 game=g2 score=900 minutes=20",
         "LOG athlete=r3 game=g1 score=900 minutes=20",
         "LOG athlete=r3 game=g2 score=900 minutes=20",
         "LOG athlete=r4 game=g1 score=800 minutes=20",
         "RANK sport=running limit=3", "RANK sport=running limit=2",
         "RANK sport=cycling", "EXIT"])
    add("07_func_rollback_chain", "functional", "Two-step reverse through update/remove",
        ["REGISTER athlete=r1 sport=cycling", "LOG athlete=r1 game=g1 score=400 minutes=20",
         "REGISTER athlete=r2 sport=cycling", "LOG athlete=r2 game=g1 score=500 minutes=25",
         "UPDATE athlete=r1 game=g1 score=600 minutes=30",
         "REMOVE athlete=r2 game=g1", "ROLLBACK steps=2",
         "REPORT athlete=r2", "REPORT athlete=r1", "ROLLBACK steps=2",
         "REPORT athlete=r2", "RANK sport=cycling", "EXIT"])
    add("08_func_update_snapshot", "functional", "Repeated update snapshots restore in order",
        ["REGISTER athlete=up sport=running", "LOG athlete=up game=g1 score=100 minutes=10",
         "UPDATE athlete=up game=g1 score=200 minutes=20",
         "UPDATE athlete=up game=g1 score=300 minutes=30",
         "UPDATE athlete=up game=g1 score=400 minutes=40",
         "ROLLBACK steps=2", "REPORT athlete=up", "ROLLBACK steps=1",
         "REPORT athlete=up", "EXIT"])
    add("09_func_remove_restore_order", "functional", "Restored record keeps original sequence",
        ["REGISTER athlete=seq sport=swimming",
         "LOG athlete=seq game=g1 score=300 minutes=10",
         "LOG athlete=seq game=g2 score=700 minutes=20",
         "LOG athlete=seq game=g3 score=500 minutes=30",
         "REMOVE athlete=seq game=g2", "REPORT athlete=seq",
         "ROLLBACK steps=1", "REPORT athlete=seq", "EXIT"])
    add("10_func_cross_command_state", "functional", "Mixed sports plus mutation and ranking",
        ["REGISTER athlete=a sport=running", "REGISTER athlete=b sport=running",
         "REGISTER athlete=c sport=cycling",
         "LOG athlete=a game=x score=420 minutes=15",
         "LOG athlete=a game=y score=910 minutes=25",
         "LOG athlete=b game=x score=910 minutes=30",
         "LOG athlete=c game=x score=650 minutes=40",
         "UPDATE athlete=b game=x score=500 minutes=31",
         "RANK sport=running limit=2", "RANK sport=cycling limit=2",
         "ROLLBACK steps=2", "REPORT athlete=b", "EXIT"])
    add("11_edge_empty", "boundary", "Empty input, empty history and missing profile",
        ["", "   ", "REPORT athlete=none", "RANK sport=running",
         "ROLLBACK steps=1", "", "EXIT"])
    add("12_edge_thresholds", "boundary", "Inclusive limits and just-outside arguments",
        ["REGISTER athlete=abcdefghijklmnop sport=running",
         "REGISTER athlete=abcdefghijklmnopq sport=running",
         "LOG athlete=abcdefghijklmnop game=lo score=0 minutes=1",
         "LOG athlete=abcdefghijklmnop game=hi score=1000 minutes=600",
         "LOG athlete=abcdefghijklmnop game=bad1 score=-1 minutes=10",
         "LOG athlete=abcdefghijklmnop game=bad2 score=1001 minutes=10",
         "LOG athlete=abcdefghijklmnop game=bad3 score=10 minutes=0",
         "LOG athlete=abcdefghijklmnop game=bad4 score=10 minutes=601",
         "REPORT athlete=abcdefghijklmnop", "ROLLBACK steps=0",
         "ROLLBACK steps=101", "RANK sport=running limit=0",
         "RANK sport=running limit=21", "RANK sport=running limit=1",
         "RANK sport=running limit=20", "EXIT"])
    add("13_edge_zero_neg_extremes", "boundary", "Zero scores, negative arguments and empty mean",
        ["REGISTER athlete=zero sport=lifting",
         "LOG athlete=zero game=z1 score=0 minutes=1",
         "LOG athlete=zero game=z2 score=0 minutes=600",
         "LOG athlete=zero game=z3 score=1000 minutes=5",
         "REPORT athlete=zero", "LOG athlete=zero game=x score=-5 minutes=10",
         "LOG athlete=zero game=y score=5 minutes=-10",
         "ROLlback steps=-1", "RANK sport=lifting limit=-1",
         "RANK sport=lifting", "ROLLBACK steps=1", "REPORT athlete=zero", "EXIT"])
    add("14_edge_single_and_ties", "boundary", "Single-record metrics and total score ties",
        ["REGISTER athlete=solo sport=swimming",
         "LOG athlete=solo game=only score=500 minutes=60",
         "REPORT athlete=solo",
         "REGISTER athlete=t1 sport=swimming", "REGISTER athlete=t2 sport=swimming",
         "REGISTER athlete=t3 sport=swimming",
         "LOG athlete=t1 game=g score=500 minutes=60",
         "LOG athlete=t2 game=g score=500 minutes=60",
         "LOG athlete=t3 game=g score=500 minutes=60",
         "RANK sport=swimming limit=4", "EXIT"])
    add("15_cf_early_exits", "control_flow", "EXIT short-circuit ignores trailing commands",
        ["REGISTER athlete=fast sport=running", "LOG athlete=fast game=g score=700 minutes=30",
         "REPORT athlete=fast", "EXIT", "REGISTER athlete=late sport=running",
         "THIS SHOULD NOT RUN"])
    add("16_cf_loop_continue_break", "control_flow", "Parser keeps looping after rejected lines",
        ["BROKEN", "REGISTER athlete=loop sport=running", "",
         "LOG athlete=loop game=g1 score=100 minutes=10",
         "LOG athlete=loop game=g1 score=200 minutes=20",
         "REPORT athlete=loop", "RANK sport=running limit=1",
         "REMOVE athlete=loop game=g1", "ROLLBACK steps=1",
         "REPORT athlete=loop", "QUIT", "LOG athlete=loop game=g2 score=300 minutes=30"])
    add("17_err_syntax_args", "error_handling", "Malformed tokens, keys and numeric values",
        ["BOGUS x=1", "REGISTER athlete=x", "REGISTER athlete=x sport=running extra=1",
         "REGISTER athlete=x sport=running athlete=y", "REGISTER athlete==x sport=running",
         "REGISTER athlete=x sport", "LOG athlete=x game=g score=abc minutes=10",
         "LOG athlete=x game=g score=1.5 minutes=10", "ROLLBACK steps=",
         "RANK sport=running junk=1", "EXIT"])
    add("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery",
        ["REGISTER athlete=rec sport=running", "LOG athlete=ghost game=g score=5 minutes=5",
         "LOG athlete=rec game=g score=5 minutes=5", "LOG athlete=rec game=g score=6 minutes=6",
         "UPDATE athlete=rec game=missing score=5 minutes=5",
         "REMOVE athlete=rec game=missing", "REGISTER athlete=rec sport=chess",
         "ROLLBACK steps=99", "UPDATE athlete=rec game=g score=800 minutes=20",
         "REPORT athlete=rec", "ROLLBACK steps=2", "REPORT athlete=rec",
         "RANK sport=running", "EXIT"])
    add("21_func_full_undo", "functional", "Rollback every mutation kind in one chain",
        ["REGISTER athlete=all sport=cycling", "LOG athlete=all game=g1 score=100 minutes=10",
         "LOG athlete=all game=g2 score=200 minutes=20",
         "UPDATE athlete=all game=g1 score=300 minutes=30",
         "REMOVE athlete=all game=g1", "ROLLBACK steps=4",
         "REPORT athlete=all", "ROLLBACK steps=1", "EXIT"])
    add("22_func_multi_sport", "functional", "Independent sport leaderboards and counts",
        ["REGISTER athlete=x1 sport=running", "REGISTER athlete=x2 sport=running",
         "REGISTER athlete=y1 sport=cycling", "REGISTER athlete=y2 sport=cycling",
         "REGISTER athlete=z1 sport=lifting",
         "LOG athlete=x1 game=a score=880 minutes=20",
         "LOG athlete=x2 game=a score=880 minutes=25",
         "LOG athlete=x2 game=b score=500 minutes=25",
         "LOG athlete=y1 game=a score=300 minutes=60",
         "LOG athlete=y2 game=a score=900 minutes=50",
         "LOG athlete=z1 game=a score=600 minutes=10",
         "RANK sport=running", "RANK sport=cycling", "RANK sport=lifting",
         "RANK sport=swimming", "EXIT"])


def build_scale_case():
    """Construct a deterministic 550ish-line scale workload."""
    lines = []
    for index in range(1, 16):
        athlete = "a{:02d}".format(index)
        lines.append("REGISTER athlete={} sport=cycling".format(athlete))
        for game in range(1, 33):
            lines.append("LOG athlete={} game=gm{:02d} score={} minutes={}".format(
                athlete, game, RNG.randint(300, 1000), RNG.randint(20, 120)))
    for index in range(1, 16):
        athlete = "a{:02d}".format(index)
        lines.append("UPDATE athlete={} game=gm01 score={} minutes={}".format(
            athlete, RNG.randint(0, 1000), RNG.randint(20, 120)))
        lines.append("REPORT athlete={}".format(athlete))
    for limit in (1, 3, 5, 15):
        lines.append("RANK sport=cycling limit={}".format(limit))
    for index in range(1, 8):
        athlete = "a{:02d}".format(index)
        lines.append("REMOVE athlete={} game=gm32".format(athlete))
        lines.append("ROLLBACK steps=1")
    lines.extend(["REPORT athlete=a01", "RANK sport=running", "RANK sport=cycling limit=20"])
    return lines


def build_churn_case():
    """Construct interleaved register/log/update/rollback/query cycles."""
    lines = []
    for index in range(1, 51):
        athlete = "c{:02d}".format(index)
        lines.append("REGISTER athlete={} sport=cycling".format(athlete))
        lines.append("LOG athlete={} game=g0 score={} minutes={}".format(
            athlete, RNG.randint(200, 900), RNG.randint(15, 90)))
        lines.append("LOG athlete={} game=g1 score={} minutes={}".format(
            athlete, RNG.randint(200, 900), RNG.randint(15, 90)))
        lines.append("UPDATE athlete={} game=g0 score={} minutes={}".format(
            athlete, RNG.randint(200, 1000), RNG.randint(15, 90)))
        lines.append("REPORT athlete={}".format(athlete))
        lines.append("ROLLBACK steps=2")
        lines.append("LOG athlete={} game=g2 score={} minutes={}".format(
            athlete, RNG.randint(0, 1000), RNG.randint(1, 100)))
        lines.append("REMOVE athlete={} game=g0".format(athlete))
        lines.append("ROLLBACK steps=1")
        lines.append("RANK sport=cycling limit=1")
    lines.extend(["REPORT athlete=c01", "RANK sport=cycling limit=5",
                  "ROLLBACK steps=3", "REPORT athlete=c50", "QUIT"])
    return lines


def main():
    """Write all input files and the manifest."""
    build_manual_cases()
    add("19_stress_scale", "stress", "550-command scale workload", build_scale_case())
    add("20_stress_adversarial_churn", "stress", "505-command mutation churn", build_churn_case())
    cases = sorted(CASES, key=lambda item: item["id"])
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case in cases:
        path = CASES_DIR / "{}.in".format(case["id"])
        path.write_text("\n".join(case["lines"]) + "\n", encoding="utf-8")
        manifest_cases.append({key: value for key, value in case.items() if key != "lines"})
    manifest = {
        "schema_version": "2.0",
        "task_id": "p187_sportgame_progress_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2, sort_keys=True) + "\n", encoding="utf-8"
    )


if __name__ == "__main__":
    main()
