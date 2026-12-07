"""Deterministic generator for the Model-B vacation manager suite."""

from __future__ import annotations

import json
import random
from datetime import date, timedelta
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def date_text(offset: int) -> str:
    """Return a stable 2026 civil date offset by a day count."""
    return (date(2026, 1, 1) + timedelta(days=offset)).strftime("%Y%m%d")


def write_case(case_id: str, description: str, lines):
    """Write one input file and return its manifest metadata."""
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / f"{case_id}.in").write_text("\n".join(lines) + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def static_cases():
    """Build the non-stress cases with explicit state transitions."""
    specs = []
    specs.append(("01_smoke_basic", "smoke", "Register, request, approve, inspect, and summarize.", [
        "REGISTER emp=E100 name=Alice dept=ENG balance=20",
        "REGISTER emp=E200 name=Bob dept=OPS balance=12",
        "REQUEST req=R1 emp=E100 start=20260301 days=3 reason=family",
        "DECIDE req=R1 decision=approve manager=M100",
        "FILTER req=R1",
        "REPORT",
        "EXIT",
    ]))
    specs.append(("02_smoke_workflow", "smoke", "Mixed decisions, cancellation, rollback, and leaderboard.", [
        "REGISTER emp=E100 name=Alice dept=ENG balance=18",
        "REGISTER emp=E200 name=Bob dept=OPS balance=15",
        "REGISTER emp=E300 name=Cara dept=SLS balance=10",
        "REQUEST req=R1 emp=E100 start=20260401 days=4 reason=family",
        "REQUEST req=R2 emp=E200 start=20260406 days=3 reason=travel",
        "REQUEST req=R3 emp=E300 start=20260413 days=2 reason=personal",
        "DECIDE req=R1 decision=approve manager=M100 note=covered",
        "DECIDE req=R2 decision=reject manager=M200 note=coverage",
        "CANCEL req=R3 actor=E300",
        "FILTER",
        "REPORT mode=leaderboard top=3",
        "ROLLBACK steps=2",
        "FILTER status=approved",
        "REPORT",
        "QUIT",
    ]))
    specs.append(("03_func_register", "functional", "Registration uniqueness, empty tables, and employee report.", [
        "REGISTER emp=E100 name=Alice dept=ENG balance=20",
        "REGISTER emp=E200 name=Bob dept=OPS balance=10",
        "REGISTER emp=E100 name=Duplicate dept=ENG balance=5",
        "FILTER",
        "REPORT mode=leaderboard top=2",
    ]))
    specs.append(("04_func_request_overlap", "functional", "Request creation, duplicate detection, and inclusive overlap checks.", [
        "REGISTER emp=E100 name=Alice dept=ENG balance=20",
        "REGISTER emp=E200 name=Bob dept=OPS balance=10",
        "REQUEST req=R1 emp=E100 start=20260301 days=3 reason=family",
        "REQUEST req=R2 emp=E100 start=20260304 days=2 reason=travel",
        "REQUEST req=R3 emp=E100 start=20260303 days=1 reason=short",
        "REQUEST req=R4 emp=E200 start=20260303 days=2 reason=team",
        "REQUEST req=R1 emp=E100 start=20260310 days=2 reason=duplicate",
        "REQUEST req=R9 emp=E999 start=20260301 days=2 reason=ghost",
        "FILTER emp=E100 sort=start",
        "REPORT mode=leaderboard top=2",
    ]))
    specs.append(("05_func_approval_balance", "functional", "Exact balance consumption and insufficient-balance rejection.", [
        "REGISTER emp=E100 name=Alice dept=ENG balance=10",
        "REQUEST req=R1 emp=E100 start=20260301 days=4",
        "DECIDE req=R1 decision=approve manager=M1",
        "REQUEST req=R2 emp=E100 start=20260310 days=6",
        "DECIDE req=R2 decision=approve manager=M1",
        "REQUEST req=R3 emp=E100 start=20260401 days=1",
        "DECIDE req=R3 decision=approve manager=M1",
        "DECIDE req=R3 decision=reject manager=M1 note=no_balance",
        "REPORT",
        "FILTER status=approved sort=days",
    ]))
    specs.append(("06_func_reject_cancel", "functional", "Rejection, owner cancellation, refunds, and state guards.", [
        "REGISTER emp=E300 name=Cara dept=SLS balance=12",
        "REGISTER emp=E400 name=Dan dept=SLS balance=6",
        "REQUEST req=R1 emp=E300 start=20260302 days=5",
        "DECIDE req=R1 decision=approve manager=M3",
        "CANCEL req=R1 actor=E300",
        "CANCEL req=R1 actor=E300",
        "REQUEST req=R2 emp=E300 start=20260401 days=4",
        "DECIDE req=R2 decision=reject manager=M3 note=scheduling",
        "DECIDE req=R2 decision=approve manager=M3",
        "REQUEST req=R3 emp=E300 start=20260501 days=2",
        "CANCEL req=R3 actor=E400",
        "CANCEL req=R3 actor=E300",
        "REPORT",
    ]))
    specs.append(("07_func_filter_scope", "functional", "Department, employee, request, and status predicates.", [
        "REGISTER emp=E100 name=Alice dept=ENG balance=12",
        "REGISTER emp=E200 name=Bob dept=OPS balance=9",
        "REGISTER emp=E300 name=Cara dept=ENG balance=7",
        "REQUEST req=R1 emp=E100 start=20260401 days=2",
        "REQUEST req=R2 emp=E100 start=20260406 days=3",
        "DECIDE req=R2 decision=approve manager=M1",
        "REQUEST req=R3 emp=E200 start=20260401 days=2",
        "DECIDE req=R3 decision=approve manager=M2",
        "REQUEST req=R4 emp=E300 start=20260410 days=1",
        "REQUEST req=R5 emp=E200 start=20260415 days=2",
        "DECIDE req=R5 decision=reject manager=M2",
        "FILTER dept=ENG",
        "FILTER status=approved",
        "FILTER emp=E200",
        "FILTER req=R4",
        "FILTER dept=OPS status=approved",
    ]))
    specs.append(("08_func_sorting", "functional", "Multi-key sorting, descending days, and tie-breaking.", [
        "REGISTER emp=E100 name=Alice dept=ENG balance=15",
        "REGISTER emp=E200 name=Bob dept=OPS balance=15",
        "REGISTER emp=E300 name=Cara dept=SLS balance=15",
        "REQUEST req=R9 emp=E200 start=20260501 days=4",
        "REQUEST req=R1 emp=E100 start=20260501 days=2",
        "REQUEST req=R7 emp=E300 start=20260502 days=1",
        "FILTER sort=start",
        "FILTER sort=req",
        "FILTER sort=days",
        "FILTER sort=emp",
    ]))
    specs.append(("09_func_rollback_chain", "functional", "Nested rollback restores request and balance history.", [
        "REGISTER emp=E500 name=Eve dept=HR balance=14",
        "REQUEST req=R1 emp=E500 start=20260601 days=4",
        "DECIDE req=R1 decision=approve manager=M5",
        "REQUEST req=R2 emp=E500 start=20260608 days=3",
        "DECIDE req=R2 decision=reject manager=M5",
        "REPORT",
        "ROLLBACK steps=2",
        "FILTER",
        "ROLLBACK steps=2",
        "REPORT",
        "REQUEST req=R3 emp=E500 start=20260701 days=2",
        "DECIDE req=R3 decision=approve manager=M5",
    ]))
    specs.append(("10_func_report_metrics", "functional", "Department utilization, approval totals, and top-K ranking.", [
        "REGISTER emp=E100 name=Alice dept=ENG balance=20",
        "REGISTER emp=E200 name=Bob dept=ENG balance=15",
        "REGISTER emp=E300 name=Cara dept=OPS balance=10",
        "REGISTER emp=E400 name=Dan dept=SLS balance=8",
        "REQUEST req=R1 emp=E100 start=20260401 days=5",
        "DECIDE req=R1 decision=approve manager=M1",
        "REQUEST req=R2 emp=E100 start=20260410 days=3",
        "DECIDE req=R2 decision=reject manager=M1",
        "REQUEST req=R3 emp=E200 start=20260401 days=4",
        "DECIDE req=R3 decision=approve manager=M1",
        "REQUEST req=R4 emp=E300 start=20260401 days=2",
        "DECIDE req=R4 decision=approve manager=M3",
        "CANCEL req=R4 actor=E300",
        "REQUEST req=R5 emp=E400 start=20260401 days=1",
        "DECIDE req=R5 decision=approve manager=M4",
        "REPORT mode=leaderboard top=4",
        "REPORT",
        "CANCEL req=R1 actor=E100",
        "REPORT mode=leaderboard top=2",
    ]))
    specs.append(("11_edge_empty", "boundary", "Empty protocol, empty tables, and absent rollback history.", [
        "",
        "   ",
        "FILTER",
        "REPORT",
        "REPORT mode=leaderboard top=3",
        "ROLLBACK",
        "ROLLBACK steps=0",
        "REGISTER emp=E1 name=Zero dept=OPS balance=0",
        "FILTER",
        "REPORT",
        "ROLLBACK steps=1",
        "REPORT",
    ]))
    specs.append(("12_edge_thresholds", "boundary", "Exact balance, zero capacity, max tenure, and top bounds.", [
        "REGISTER emp=E1 name=Edge dept=ENG balance=5",
        "REGISTER emp=E2 name=Zero dept=OPS balance=0",
        "REGISTER emp=E3 name=Max dept=SLS balance=365",
        "REQUEST req=R1 emp=E1 start=20260201 days=5",
        "DECIDE req=R1 decision=approve manager=M1",
        "REQUEST req=R2 emp=E1 start=20260210 days=5",
        "DECIDE req=R2 decision=approve manager=M1",
        "DECIDE req=R2 decision=reject manager=M1",
        "REQUEST req=R3 emp=E2 start=20260201 days=1",
        "DECIDE req=R3 decision=approve manager=M2",
        "REQUEST req=R4 emp=E3 start=20260201 days=60",
        "DECIDE req=R4 decision=approve manager=M3",
        "REPORT mode=leaderboard top=0",
        "REPORT mode=leaderboard top=20",
        "FILTER sort=days",
    ]))
    specs.append(("13_edge_zero_extremes", "boundary", "Zero, negative, maximum, and leap-date validation.", [
        "REGISTER emp=E1 name=Zero dept=OPS balance=0",
        "REGISTER emp=E2 name=Neg dept=ENG balance=-1",
        "REGISTER emp=E3 name=Over dept=SLS balance=366",
        "REGISTER emp=E4 name=Max dept=HR balance=365",
        "REQUEST req=R1 emp=E1 start=20260201 days=0",
        "REQUEST req=R2 emp=E1 start=20260201 days=61",
        "REQUEST req=R3 emp=E4 start=20260230 days=1",
        "REQUEST req=R4 emp=E4 start=20240229 days=1",
        "REQUEST req=R5 emp=E4 start=19990101 days=1",
        "FILTER status=pending",
        "REPORT",
    ]))
    specs.append(("14_edge_single_ties", "boundary", "Single record, equal usage, deterministic top-K ties.", [
        "REGISTER emp=E100 name=Alice dept=ENG balance=10",
        "REGISTER emp=E200 name=Bob dept=OPS balance=10",
        "REGISTER emp=E300 name=Cara dept=SLS balance=10",
        "REQUEST req=RA emp=E200 start=20260601 days=3",
        "DECIDE req=RA decision=approve manager=M2",
        "REQUEST req=RB emp=E100 start=20260601 days=3",
        "DECIDE req=RB decision=approve manager=M1",
        "REQUEST req=RC emp=E300 start=20260601 days=1",
        "DECIDE req=RC decision=approve manager=M3",
        "REPORT mode=leaderboard top=1",
        "REPORT mode=leaderboard top=3",
        "FILTER sort=start",
    ]))
    specs.append(("15_cf_early_exits", "control_flow", "EXIT short-circuits the remaining command stream.", [
        "REGISTER emp=E100 name=Alice dept=ENG balance=20",
        "REQUEST req=R1 emp=E100 start=20260301 days=3",
        "DECIDE req=R1 decision=approve manager=M1",
        "REPORT mode=leaderboard top=2",
        "EXIT",
        "REGISTER emp=E999 name=Ghost dept=OPS balance=9",
        "REQUEST req=R9 emp=E999 start=20260301 days=2",
        "REPORT",
    ]))
    specs.append(("16_cf_conditional_flow", "control_flow", "Blank lines, guards, predicate short-circuit, and error continuation.", [
        "",
        "REGISTER emp=E1 name=Alice dept=ENG balance=8",
        "BOGUS",
        "FILTER emp=E1 dept=ENG status=pending",
        "REGISTER emp=E2 name=Bob dept=OPS balance=5",
        "REQUEST req=R1 emp=E2 start=20260401 days=2",
        "FILTER status=pending dept=OPS",
        "FILTER sort=bogus",
        "FILTER sort=start",
        "ROLLBACK steps=1",
        "FILTER",
        "DECIDE req=R1 decision=approve manager=M2",
        "REQUEST req=R1 emp=E2 start=20260401 days=2",
        "DECIDE req=R1 decision=approve manager=M2",
        "QUIT",
        "REPORT",
    ]))
    specs.append(("17_err_syntax_args", "error_handling", "Malformed tokens, key sets, types, and command recovery.", [
        "NOPE",
        "REGISTER",
        "REGISTER emp=E1 name=Alice dept=ENG balance=10 extra=1",
        "REGISTER emp=E2 name=Bob dept=OPS balance=ten",
        "REGISTER emp=E3 name=Cara dept=SLS balance=-1",
        "REGISTER emp=E4 name=Dan dept=ENG balance=5 balance=6",
        "REGISTER emp=E5 name=Dan Smith dept=ENG balance=5",
        "FILTER sort=nope",
        "REPORT mode=nope",
        "DECIDE req=X decision=maybe manager=M1",
        "EXIT now",
        "REGISTER emp=E6 name=Rita dept=HR balance=7",
        "FILTER",
    ]))
    specs.append(("18_err_domain_recovery", "error_handling", "Domain failures each followed by a valid recovery path.", [
        "REGISTER emp=E1 name=Alice dept=ENG balance=5",
        "REQUEST req=R1 emp=E999 start=20260101 days=3",
        "REQUEST req=R1 emp=E1 start=20260101 days=3",
        "REQUEST req=R1 emp=E1 start=20260101 days=3",
        "REQUEST req=R2 emp=E1 start=20260102 days=2",
        "REQUEST req=R3 emp=E1 start=20260104 days=3",
        "DECIDE req=R404 decision=approve manager=M1",
        "DECIDE req=R1 decision=approve manager=M1",
        "DECIDE req=R1 decision=approve manager=M1",
        "REQUEST req=R4 emp=E1 start=20260110 days=5",
        "DECIDE req=R4 decision=approve manager=M1",
        "CANCEL req=R1 actor=E2",
        "ROLLBACK steps=6",
        "ROLLBACK steps=2",
        "DECIDE req=R1 decision=approve manager=M1",
        "CANCEL req=R1 actor=E1",
        "REPORT",
    ]))
    return specs


def stress_scale():
    """Build a 500-plus command scale workload with deterministic requests."""
    lines = []
    for index in range(12):
        lines.append(f"REGISTER emp=E{index:03d} name=User{index} dept=D{index % 4} "
                     f"balance={RNG.randint(18, 30)}")
    for index in range(200):
        lines.append(f"REQUEST req=S{index:04d} emp=E{index % 12:03d} "
                     f"start={date_text(index)} days=1 reason=peak")
    for index in range(200):
        action = "approve" if RNG.random() < 0.58 else "reject"
        note = "review" if action == "reject" else "ok"
        lines.append(f"DECIDE req=S{index:04d} decision={action} manager=M{index % 3} note={note}")
    for index in range(40):
        lines.append(f"CANCEL req=S{index * 5:04d} actor=E{index * 5 % 12:03d}")
    for index in range(60):
        if index % 6 == 0:
            lines.append("REPORT")
        elif index % 6 == 1:
            lines.append("REPORT mode=leaderboard top=5")
        elif index % 6 == 2:
            lines.append("FILTER status=approved sort=days")
        elif index % 6 == 3:
            lines.append("FILTER dept=D2 sort=start")
        elif index % 6 == 4:
            lines.append("FILTER status=pending sort=req")
        else:
            lines.append("ROLLBACK steps=2")
    return [("19_stress_scale", "stress", "Five-hundred-plus scale commands with broad status mix.", lines)]


def stress_churn():
    """Build an interleaved create/decide/cancel/rollback reproduction cycle."""
    lines = []
    for index in range(10):
        lines.append(f"REGISTER emp=E{index:02d} name=Churn{index} dept=D{index % 3} "
                     f"balance={RNG.randint(20, 30)}")
    for index in range(98):
        emp = index % 10
        action = "approve" if index % 3 else "reject"
        lines.append(f"REQUEST req=C{index:04d} emp=E{emp:02d} "
                     f"start={date_text(index)} days=1 reason=churn")
        lines.append(f"DECIDE req=C{index:04d} decision={action} manager=M{index % 2}")
        lines.append(f"CANCEL req=C{index:04d} actor=E{emp:02d}")
        lines.append(f"FILTER req=C{index:04d}")
        if index % 12 == 11:
            lines.append("ROLLBACK steps=3")
        else:
            lines.append("ROLLBACK steps=1")
        lines.append("REPORT mode=leaderboard top=2")
    lines.extend(["FILTER status=approved", "REPORT", "EXIT"])
    return [("20_stress_adversarial_churn", "stress", "Interleaved mutation, cancellation, rollback, and query churn.", lines)]


def main() -> int:
    """Generate all inputs and the exact Model-B manifest."""
    entries = []
    for case_id, tag, description, lines in static_cases() + stress_scale() + stress_churn():
        item = write_case(case_id, description, lines)
        item["tag"] = tag
        entries.append(item)
    entries.sort(key=lambda item: item["id"])
    ordered = [
        {key: item[key] for key in (
            "id", "tag", "in_file", "out_file", "expected_exit_code",
            "timeout_ms", "description",
        )}
        for item in entries
    ]
    manifest = {
        "schema_version": "2.0",
        "task_id": "p326_office_vacation_request_manager",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ordered,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print(json.dumps({"ok": True, "cases": len(ordered)}))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
