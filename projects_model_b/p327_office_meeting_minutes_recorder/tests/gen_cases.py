"""Generate deterministic Model-B cases for the minutes recorder."""

import json
import random
from datetime import date, timedelta
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 7777


def register(mid, title, dept, day, duration, attendees, owner="na", actions=0, decisions=0):
    """Build one canonical registration line."""
    return (
        f"REGISTER id={mid} title={title} dept={dept} date={day} duration={duration} "
        f"attendees={attendees} owner={owner} actions={actions} decisions={decisions}"
    )


def emit(case_id, tag, lines, description, timeout=2000):
    """Write one input placeholder and its manifest entry."""
    text = "\n".join(lines) + "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    (CASES / f"{case_id}.out").write_text("", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    }


def build_manual_cases():
    """Create the curated smoke, functional, boundary and control cases."""
    cases = []

    cases.append(emit("01_smoke_basic", "smoke", [
        "",
        register("m001", "Weekly", "Ops", 20240105, 30, 6, "ann", 2, 1),
        "FILTER id=m001",
        "INSPECT id=m001",
        "EXIT",
    ], "Basic registration, filtered retrieval and inspection."))

    cases.append(emit("02_smoke_workflow", "smoke", [
        register("m001", "Kickoff", "Ops", 20240108, 45, 8, "ann", 3, 2),
        register("m002", "Review", "Fin", 20240109, 60, 5, "bo", 1, 1),
        "UPDATE id=m001 status=held actions=4",
        "UPDATE id=m002 decisions=3",
        "LEADERBOARD metric=score k=2",
        "REPORT dept=Ops",
        "ROLLBACK id=m001",
        "FILTER status=draft",
        "EXIT",
    ], "Multi-command workflow with amendment, ranking and rollback."))

    cases.append(emit("03_func_registration", "functional", [
        register("m010", "Alpha", "Eng", 20240103, 60, 4, "bo"),
        register("m011", "Beta", "Sales", 20240102, 30, 7, "cy", 5, 2),
        register("m012", "Gamma", "Eng", 20240102, 90, 3, "bo", 2, 1),
        "INSPECT id=m010",
        "INSPECT id=m011",
        "FILTER dept=Eng",
        "FILTER owner=bo",
        "EXIT",
    ], "Registration defaults, ownership and inspection paths."))

    cases.append(emit("04_func_filter_order", "functional", [
        register("m020", "Zulu", "Ops", 20240110, 50, 9, "bo", 4, 1),
        register("m021", "Alpha", "Sales", 20240110, 25, 4, "ann", 1, 0),
        register("m022", "Mid", "Ops", 20240102, 70, 6, "cy", 8, 4),
        register("m023", "Beta", "Sales", 20240115, 40, 5, "bo", 3, 2),
        "FILTER dept=Ops",
        "FILTER min_actions=3",
        "FILTER date_from=20240105 date_to=20240112",
        "FILTER owner=bo status=draft",
        "FILTER dept=Ops min_duration=30 max_duration=70",
        "EXIT",
    ], "Filter combinations, inclusive ranges and date/id ordering."))

    cases.append(emit("05_func_leaderboard", "functional", [
        register("l1", "One", "Ops", 20240101, 60, 6, "ann", 3, 1),
        register("l2", "Two", "Ops", 20240102, 60, 6, "bo", 3, 1),
        register("l3", "Three", "Sales", 20240103, 30, 10, "cy", 5, 3),
        register("l4", "Four", "Sales", 20240104, 120, 4, "dee", 1, 0),
        "LEADERBOARD metric=score k=4",
        "LEADERBOARD metric=attendance k=4",
        "LEADERBOARD metric=density k=3",
        "LEADERBOARD metric=duration k=2",
        "LEADERBOARD metric=score k=2 dept=Sales",
        "EXIT",
    ], "All ranking metrics, top-K clipping, department scope and ties."))

    cases.append(emit("06_func_rollback_chain", "functional", [
        register("r1", "Chain", "Ops", 20240106, 40, 5, "ann", 1, 0),
        "UPDATE id=r1 actions=2",
        "UPDATE id=r1 actions=3 decisions=1",
        "UPDATE id=r1 status=held actions=4",
        "INSPECT id=r1",
        "ROLLBACK id=r1 steps=3",
        "INSPECT id=r1",
        "LEADERBOARD metric=score k=1",
        "ROLLBACK id=r1",
        "INSPECT id=r1",
        "FILTER id=r1",
        register("r1", "Rebuilt", "Ops", 20240107, 20, 3, "bo", 1, 1),
        "UPDATE id=r1 status=held",
        "ROLLBACK id=r1",
        "EXIT",
    ], "Chained replay, absent restoration, re-registration and inspection."))

    cases.append(emit("07_func_report_stats", "functional", [
        register("q01", "R01", "Ops", 20240101, 10, 2, "ann", 1, 0),
        register("q02", "R02", "Ops", 20240102, 20, 4, "ann", 2, 1),
        register("q03", "R03", "Fin", 20240103, 30, 6, "bo", 3, 1),
        register("q04", "R04", "Fin", 20240104, 40, 8, "bo", 4, 2),
        register("q05", "R05", "Ops", 20240105, 50, 10, "ann", 5, 2),
        register("q06", "R06", "Ops", 20240106, 60, 12, "ann", 6, 3),
        register("q07", "R07", "Fin", 20240107, 70, 14, "bo", 7, 3),
        register("q08", "R08", "Fin", 20240108, 80, 16, "bo", 8, 4),
        register("q09", "R09", "Ops", 20240109, 90, 18, "ann", 9, 4),
        register("q10", "R10", "Ops", 20240110, 100, 20, "ann", 10, 5),
        "REPORT",
        "REPORT dept=Ops",
        "REPORT min_duration=55",
        "REPORT status=closed",
        "UPDATE id=q05 status=held",
        "UPDATE id=q05 status=closed",
        "REPORT status=closed",
        "EXIT",
    ], "Mean, median, nearest-rank p90 and filtered statistical reports."))

    cases.append(emit("08_func_lifecycle", "functional", [
        register("v1", "Lifecycle", "Legal", 20240111, 35, 4, "eve", 2, 1),
        "UPDATE id=v1 status=held",
        "INSPECT id=v1",
        "UPDATE id=v1 status=closed",
        "UPDATE id=v1 actions=9",
        "ROLLBACK id=v1",
        "UPDATE id=v1 status=draft",
        "UPDATE id=v1 status=closed",
        "INSPECT id=v1",
        "ROLLBACK id=v1 steps=2",
        "EXIT",
    ], "Forward-only lifecycle, closed locking and policy rollback."))

    cases.append(emit("09_func_remove_reuse", "functional", [
        register("x1", "Disposable", "Ops", 20240112, 25, 3, "ann", 1, 0),
        "REMOVE id=x1",
        "INSPECT id=x1",
        "FILTER",
        "ROLLBACK id=x1",
        "FILTER id=x1",
        "REMOVE id=x1",
        register("x1", "Fresh", "Fin", 20240113, 15, 2, "bo"),
        "INSPECT id=x1",
        "ROLLBACK id=x1",
        "INSPECT id=x1",
        "EXIT",
    ], "Removal tombstones, restoration and identifier reuse after rollback."))

    cases.append(emit("10_func_cross_state", "functional", [
        register("a1", "Plan", "Ops", 20240114, 55, 7, "ann", 2, 1),
        register("a2", "Audit", "Fin", 20240115, 65, 4, "bo", 6, 3),
        "UPDATE id=a1 duration=75 actions=5",
        "FILTER min_duration=60",
        "REMOVE id=a2",
        "REPORT",
        "LEADERBOARD metric=density k=5",
        "ROLLBACK id=a2",
        "UPDATE id=a2 status=held",
        "FILTER status=held",
        "INSPECT id=a2",
        "EXIT",
    ], "Cross-command state after amendments, removal and restoration."))

    cases.append(emit("11_edge_empty", "boundary", [
        "",
        "FILTER",
        "FILTER dept=Ops",
        "REPORT",
        "LEADERBOARD metric=score k=1",
        "ROLLBACK id=none",
        "INSPECT id=none",
        "EXIT",
    ], "Empty-state queries and empty rollback handling."))

    cases.append(emit("12_edge_thresholds", "boundary", [
        register("t0", "Tiny", "Ops", 20000101, 1, 1, "x", 0, 0),
        register("t1", "Huge", "Fin", 20991231, 1440, 500, "y", 100000, 100000),
        register("t2", "Leap", "Ops", 20000229, 60, 5, "x", 1, 0),
        "REGISTER id=t3 title=Bad dept=Ops date=20000230 duration=1 attendees=1",
        "FILTER min_duration=1 max_duration=1",
        "FILTER min_duration=1440 max_duration=1440",
        "FILTER min_actions=100000",
        "FILTER date_from=20000101 date_to=20000101",
        "LEADERBOARD metric=score k=1",
        "LEADERBOARD metric=score k=20",
        "UPDATE id=t0 duration=2",
        "ROLLBACK id=t0",
        "UPDATE id=t0 duration=1441",
        "EXIT",
    ], "Exact minima/maxima, leap dates, K clipping and threshold recovery."))

    cases.append(emit("13_edge_zero_neg_extremes", "boundary", [
        "register id=z1 title=Zero dept=Ops date=20000229 duration=10 attendees=1 actions=0 decisions=0 owner=na",
        "REGISTER id=z2 title=Neg dept=Ops date=20240101 duration=-1 attendees=1",
        "REGISTER id=z3 title=ZeroDur dept=Ops date=20240101 duration=0 attendees=1",
        "REGISTER id=z4 title=NegAct dept=Ops date=20240101 duration=10 attendees=1 actions=-1",
        "REGISTER id=z5 title=Old dept=Ops date=19991231 duration=10 attendees=1",
        "REGISTER id=z6 title=Huge dept=Ops date=20240101 duration=99999999999999999999 attendees=1",
        "FILTER date_from=20991231 date_to=20000101",
        "FILTER min_duration=10 max_duration=1",
        "ROLLBACK id=z1 steps=0",
        "ROLLBACK id=z1 steps=11",
        "UPDATE id=z1 actions=0 decisions=0",
        "FILTER id=z1",
        "EXIT",
    ], "Zero, negative, huge and reversed-bound inputs with valid recovery."))

    cases.append(emit("14_edge_single_ties", "boundary", [
        register("u1", "Solo", "Ops", 20240120, 42, 5, "ann", 2, 1),
        "REPORT",
        "LEADERBOARD metric=score k=20",
        "FILTER date_from=20240120 date_to=20240120",
        register("u2", "TieA", "Ops", 20240120, 42, 5, "ann", 2, 1),
        register("u3", "TieB", "Ops", 20240120, 42, 5, "ann", 2, 1),
        "FILTER date_from=20240120",
        "LEADERBOARD metric=score k=4",
        register("u0", "Early", "Fin", 20240119, 42, 5, "bo", 2, 1),
        "FILTER date_from=20240120 date_to=20240120",
        "UPDATE id=u1 status=held",
        "EXIT",
    ], "Single-record statistics, equal scores and deterministic id ties."))

    cases.append(emit("15_cf_early_exits", "control_flow", [
        register("e1", "ExitCase", "Ops", 20240121, 30, 3, "ann", 1, 0),
        "FILTER id=e1",
        "",
        "QUIT trailing ignored tokens",
        "REGISTER id=e2 title=Never dept=Ops date=20240122 duration=30 attendees=3",
        "THIS WOULD ERROR",
    ], "Trailing tokens on QUIT must stop the loop immediately."))

    cases.append(emit("16_cf_loop_continue", "control_flow", [
        "",
        "BADCOMMAND x=1",
        register("c1", "LoopOne", "Ops", 20240122, 30, 2, "ann", 1, 0),
        "",
        "UPDATE id=c1 status=held",
        "FILTER status=draft",
        "UPDATE id=missing actions=2",
        register("c2", "LoopTwo", "Fin", 20240123, 20, 3, "bo", 1, 1),
        "FILTER dept=Fin",
        "",
        "ROLLBACK id=c1",
        "INSPECT id=c1",
        "REPORT",
        "EXIT",
    ], "Blank lines and bad commands continue rather than terminate the loop."))

    cases.append(emit("17_err_syntax_args", "error_handling", [
        "REGISTER",
        "REGISTER id=s1 title",
        "REGISTER id=s1 id=s2 title=X dept=Ops date=20240101 duration=10 attendees=1",
        "NOPE x=1",
        "FILTER id==s1",
        "UPDATE id=s1 id=s2",
        "REGISTER id=s1 title=Good dept=Ops date=20240101 duration=10 attendees=1 actions=2",
        "FILTER id=s1",
        "EXIT",
    ], "Syntax, duplicate-key, unknown-command and recovery coverage."))

    cases.append(emit("18_err_domain_recovery", "error_handling", [
        register("d1", "Recover", "Ops", 20240124, 40, 4, "ann", 1, 0),
        register("d1", "Again", "Fin", 20240125, 20, 2),
        "UPDATE id=none actions=1",
        "REMOVE id=none",
        "UPDATE id=d1 status=closed",
        "UPDATE id=d1 duration=0",
        "UPDATE id=d1 date=20010229",
        "UPDATE id=d1 actions=-1",
        "ROLLBACK id=d1 steps=2",
        "UPDATE id=d1 status=held actions=9",
        "UPDATE id=d1 status=closed",
        "UPDATE id=d1 actions=1",
        "ROLLBACK id=d1",
        "FILTER id=d1",
        "REMOVE id=d1",
        "ROLLBACK id=d1",
        "REPORT",
        "EXIT",
    ], "Duplicate, missing, locked, transition, range and empty recovery."))
    return cases


def date_after(offset):
    """Stable calendar date in 2024 as YYYYMMDD."""
    value = date(2024, 1, 1) + timedelta(days=offset)
    return int(value.strftime("%Y%m%d"))


def stress_scale():
    """A 700-command scale case with only deterministic arithmetic."""
    rng = random.Random(SEED)
    depts = ("Ops", "Fin", "Eng", "Sales", "Legal", "HR", "IT")
    lines = []
    for i in range(160):
        dept = rng.choice(depts)
        owner = f"o{i % 11:02d}"
        lines.append(register(
            f"s{i:04d}", f"T{i:04d}", dept, date_after(i % 300),
            15 + (i % 120), 2 + (i % 30), owner, i % 11, i % 7,
        ))
    for i in range(160):
        lines.append(
            f"UPDATE id=s{i:04d} actions={(i * 3) % 50} decisions={(i * 2) % 20} owner=u{i % 13:02d}"
        )
    metrics = ("score", "density", "attendance", "duration")
    for i in range(80):
        lines.append(f"FILTER id=s{i * 2:04d}")
    for i in range(80):
        lines.append(f"LEADERBOARD metric={metrics[i % 4]} k=5")
    for i in range(80):
        if i % 3 == 0:
            lines.append(f"REPORT dept={depts[i % len(depts)]}")
        elif i % 3 == 1:
            lines.append("REPORT status=draft")
        else:
            lines.append(f"REPORT min_duration={30 + (i % 40)}")
    for i in range(80):
        lines.append(f"INSPECT id=s{i * 2 + 1:04d}")
    for i in range(60):
        lines.append(f"ROLLBACK id=s{i:04d}")
    lines.append("EXIT")
    return emit(
        "19_stress_scale", "stress", lines,
        "Seven hundred deterministic mixed commands over one hundred sixty records.",
        timeout=4000,
    )


def stress_churn():
    """Interleave registration, amendment, removal and replay for 600 commands."""
    lines = []
    metrics = ("score", "density", "attendance", "duration")
    for i in range(50):
        mid = f"c{i:03d}"
        dept = f"CH{i % 6}"
        lines.append(register(mid, f"Churn{i:03d}", dept, date_after(400 + i),
                              20 + (i % 90), 2 + (i % 18), f"z{i % 7}", i % 6, i % 4))
        lines.append(f"UPDATE id={mid} actions={(i % 9) + 1} decisions={(i % 5) + 1}")
        lines.append(f"FILTER id={mid}")
        lines.append(f"LEADERBOARD metric={metrics[i % 4]} k=3")
        lines.append(f"UPDATE id={mid} status=held")
        lines.append(f"REPORT dept={dept}")
        lines.append(f"ROLLBACK id={mid} steps=2")
        lines.append(f"INSPECT id={mid}")
        lines.append(f"UPDATE id={mid} actions={(i * 2) % 17}")
        lines.append(f"FILTER dept={dept}")
        lines.append(f"REMOVE id={mid}")
        lines.append(f"ROLLBACK id={mid}")
    lines.append("EXIT")
    return emit(
        "20_stress_adversarial_churn", "stress", lines,
        "Six hundred interleaved create, update, query, remove and rollback cycles.",
        timeout=4000,
    )


def main():
    """Regenerate every input and the manifest placeholder set."""
    CASES.mkdir(parents=True, exist_ok=True)
    for old in CASES.glob("*.in"):
        old.unlink()
    for old in CASES.glob("*.out"):
        old.unlink()
    cases = build_manual_cases()
    cases.append(stress_scale())
    cases.append(stress_churn())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p327_office_meeting_minutes_recorder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} cases")


if __name__ == "__main__":
    main()
