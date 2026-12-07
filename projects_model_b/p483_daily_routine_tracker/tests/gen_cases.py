#!/usr/bin/env python3
"""Deterministic case and manifest generator for the Model-B tracker."""
import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
RNG = random.Random(7777)
CASES = []
WEEKDAYS = ("MON", "TUE", "WED", "THU", "FRI", "SAT", "SUN")


def add_case(case_id, tag, lines, description):
    """Write one input file and register its manifest entry."""
    os.makedirs(CASES_DIR, exist_ok=True)
    name = case_id + ".in"
    with open(os.path.join(CASES_DIR, name), "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines).rstrip("\n") + "\n")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def reg(rid, name, target, priority, days):
    """Build a canonical registration line."""
    return "REGISTER id={} name={} target={} priority={} days={}".format(
        rid, name, target, priority, days)


def log(rid, slot, minutes):
    """Build a canonical log line."""
    return "LOG id={} slot={} minutes={}".format(rid, slot, minutes)


def report(rid):
    """Build a report line."""
    return "REPORT id={}".format(rid)


def board(metric, limit, extra=""):
    """Build a leaderboard line with optional filters."""
    suffix = (" " + extra) if extra else ""
    return "LEADERBOARD metric={} limit={}{}".format(metric, limit, suffix)


# 01-02 smoke
add_case("01_smoke_basic", "smoke", [
    reg("FOCUS", "DEEPWORK", 50, 4, "MON,TUE,WED,THU,FRI"),
    report("FOCUS"), board("score", 3), "EXIT",
], "Register one routine and run both read queries.")
add_case("02_smoke_workflow", "smoke", [
    reg("R1", "MORNING", 30, 3, "MON,TUE,WED,THU,FRI"),
    log("R1", 0, 45), log("R1", 1, 25), report("R1"),
    "UPDATE id=R1 target=35 priority=4", "ROLLBACK", report("R1"),
    "EXIT",
], "Mutation, report, update, rollback, and report recovery.")


# 03-10 functional
add_case("03_func_register_log", "functional", [
    reg("RW", "WRITING", 25, 2, "MON,WED,FRI"),
    log("RW", 0, 30), log("RW", 2, 25), log("RW", 4, 20), log("RW", 7, 40),
    report("RW"), board("minutes", 3), "EXIT",
], "Register, spread logs across weekdays, report, and rank by minutes.")
add_case("04_func_update_remove", "functional", [
    reg("A", "ALPHA", 20, 5, "MON,TUE,WED,THU,FRI"),
    reg("B", "BETA", 15, 2, "SAT,SUN"),
    log("A", 0, 20), log("A", 1, 22), log("B", 5, 15),
    "UPDATE id=A target=18 priority=4 days=MON,WED,FRI",
    report("A"), "REMOVE id=B", report("B"), board("adherence", 4), "EXIT",
], "Update several fields, remove an entity, and query the survivor.")
add_case("05_func_rollback_chain", "functional", [
    reg("U", "UNDO", 20, 3, "MON,TUE,WED,THU,FRI"),
    log("U", 0, 25), "UPDATE id=U target=40 priority=5",
    report("U"), "ROLLBACK", report("U"), "ROLLBACK", report("U"),
    "ROLLBACK", report("U"), "ROLLBACK", "EXIT",
], "Three nested undo snapshots followed by an empty-journal error.")
add_case("06_func_metrics", "functional", [
    reg("M1", "MIXED", 30, 4, "MON,TUE,WED,THU,FRI"),
    log("M1", 0, 40), log("M1", 1, 0), log("M1", 2, 30),
    log("M1", 3, 60), log("M1", 4, 25), log("M1", 7, 35),
    report("M1"), reg("M2", "SHORT", 10, 1, "SAT,SUN"),
    log("M2", 5, 11), log("M2", 6, 9), report("M2"),
    board("score", 2), "EXIT",
], "Mean, lower median, met counts, and mixed routine metrics.")
add_case("07_func_leaderboard_sort", "functional", [
    reg("A", "ALPHA", 20, 5, "MON"),
    log("A", 0, 20), log("A", 7, 20), log("A", 14, 20), log("A", 21, 20),
    reg("B", "BETA", 10, 4, "MON,TUE"),
    *[log("B", slot, 10) for slot in (0, 1, 7, 8, 14, 15)],
    reg("C", "GAMMA", 50, 2, "WED"),
    log("C", 2, 70), log("C", 9, 10), report("A"), report("B"), report("C"),
    board("score", 3), board("adherence", 3), board("streak", 3),
    "EXIT",
], "Leaderboard ordering under score, adherence, and streak metrics.")
add_case("08_func_ties_priority", "functional", [
    reg("T1", "TIEONE", 25, 4, "MON,TUE"),
    reg("T2", "TIETWO", 25, 2, "MON,TUE"),
    reg("T3", "TIETHREE", 25, 4, "MON,TUE"),
    *[log(rid, slot, 25) for rid in ("T1", "T2", "T3")
      for slot in (0, 1, 7, 8)],
    report("T1"), board("score", 3), board("score", 2, "priority=4"), "EXIT",
], "Equal primary values resolve by priority then identifier.")
add_case("09_func_cross_state", "functional", [
    reg("X1", "CROSS", 20, 3, "MON,WED,FRI"),
    reg("X2", "SECOND", 15, 1, "TUE,THU"),
    log("X1", 0, 25), log("X2", 1, 15), "UPDATE id=X1 days=MON,TUE,WED",
    "REMOVE id=X2", report("X1"), board("score", 2),
    "ROLLBACK", report("X2"), board("score", 2), "EXIT",
], "Remove followed by rollback restoring the cross-command state.")
add_case("10_func_days_schedule", "functional", [
    reg("D1", "MONDAY", 20, 1, "MON"),
    *[log("D1", slot, 20) for slot in (0, 7, 14, 21)],
    report("D1"), "UPDATE id=D1 days=SAT,SUN",
    log("D1", 5, 30), log("D1", 6, 30), report("D1"),
    board("score", 2), "EXIT",
], "Schedule changes alter the denominator and streak calculation.")


# 11-14 boundary
add_case("11_edge_empty", "boundary", [
    "", "   ", board("score", 1), report("NONE"), "ROLLBACK", "EXIT",
], "Empty state, blank lines, empty leaderboard, and missing report.")
add_case("12_edge_thresholds", "boundary", [
    reg("R40", "EXACT40", 30, 3, "MON,TUE,WED,THU,FRI"),
    reg("R70", "EXACT70", 30, 2, "MON,TUE,WED,THU,FRI"),
    *[log("R40", slot, 30) for slot in (0, 1, 2, 3, 4, 7, 8, 9)],
    *[log("R70", slot, 30) for slot in
      (0, 1, 2, 3, 4, 7, 8, 9, 10, 11, 14, 15, 16, 17)],
    report("R40"), report("R70"), board("score", 3, "min=4000"), "EXIT",
], "Exact 4000 and 7000 adherence boundaries and inclusive range filter.")
add_case("13_edge_zero_neg_extremes", "boundary", [
    reg("Z", "ZERO", 0, 1, "MON"), reg("N", "NEG", 30, 1, "MON"),
    "LOG id=Z slot=-1 minutes=5", "LOG id=Z slot=0 minutes=-5",
    reg("MAX", "MAXED", 1440, 5, "SUN"), log("MAX", 6, 1440),
    log("MAX", 13, 0), report("MAX"), board("score", 2, "min=100000"),
    "EXIT",
], "Zero/negative extremes rejected while 0-minute logs and max target work.")
add_case("14_edge_single_and_ties", "boundary", [
    reg("T1", "TIEONE", 100, 4, "MON,TUE"),
    reg("T2", "TIETWO", 100, 2, "MON,TUE"),
    reg("T3", "TIETHREE", 100, 4, "MON,TUE"),
    log("T1", 0, 100), log("T1", 1, 99), log("T2", 0, 100),
    log("T2", 1, 99), log("T3", 0, 100), log("T3", 1, 99),
    "LOG id=T1 slot=0 minutes=100", board("score", 1),
    board("score", 3), report("T1"), "EXIT",
], "Single-record top-K, repeated slot overwrite, and full tie ordering.")


# 15-16 control flow
add_case("15_cf_early_exits", "control_flow", [
    reg("E1", "EARLY", 10, 1, "MON"), report("E1"), "EXIT",
    reg("BAD", "NEVER", 0, 1, "MON"), report("BAD"),
], "EXIT short-circuits the remaining input and preserves exit code zero.")
add_case("16_cf_loop_continue_break", "control_flow", [
    "NOPE", "REGISTER id=R1", "REPORT id=R1", "ROLLBACK", "LOG id=R1 slot=0",
    reg("R1", "LOOP", 12, 2, "MON,TUE"), log("R1", 0, 12), report("R1"),
    "QUIT", "REMOVE id=R1",
], "Unknown and incomplete commands route through the continuing loop until QUIT.")


# 17-18 error handling
add_case("17_err_syntax_args", "error_handling", [
    "REGISTER id=R1 name=A target=10 priority=1 days=MON extra=1",
    reg("R2", "DUP", 10, 1, "MON") + " id=R3",
    "REGISTER id=R3 target=10 priority=1 days=MON",
    "LOG id= slot=0 minutes=10", "REPORT id=R1 extra=yes",
    "ROLLBACK x=1", "LEADERBOARD metric=nope limit=2",
    "LEADERBOARD metric=score", "EXIT extra", "EXIT",
], "Bad key, duplicate/missing arguments, bad values, and invalid exit syntax.")
add_case("18_err_domain_recovery", "error_handling", [
    "ROLLBACK", reg("R1", "RECOVER", 20, 3, "MON,TUE"),
    reg("R1", "AGAIN", 20, 2, "MON"), "LOG id=MISSING slot=0 minutes=10",
    "UPDATE id=R1", "REMOVE id=MISSING", log("R1", 0, 20), report("R1"),
    "REMOVE id=R1", report("R1"), "ROLLBACK", report("R1"), "EXIT",
], "Domain errors followed by valid recovery and undo of a delete.")


# 19 stress scale
scale = []
for index in range(12):
    days = "MON,TUE,WED,THU,FRI" if index % 3 == 0 else (
        "MON,WED,FRI" if index % 3 == 1 else "TUE,THU,SAT")
    scale.append(reg("S{}".format(index), "NAME{}".format(index),
                     20 + index * 5, 1 + index % 5, days))
for index in range(12):
    for step in range(24):
        slot = (index + step) % 28
        minutes = (index * 7 + step * 11) % 90
        scale.append(log("S{}".format(index), slot, minutes))
for index in range(12):
    scale.append(report("S{}".format(index)))
for index in range(12):
    scale.append("UPDATE id=S{} target={} priority={}".format(
        index, 25 + index, 1 + (index + 2) % 5))
for index in range(12):
    scale.append("ROLLBACK")
for _ in range(100):
    index = RNG.randrange(12)
    scale.append(log("S{}".format(index), RNG.randrange(28), RNG.randrange(120)))
for _ in range(40):
    scale.append(board(RNG.choice(("score", "minutes", "adherence", "streak")),
                       RNG.randrange(1, 6), "priority={}".format(RNG.randrange(1, 6))))
for _ in range(40):
    scale.append(report("S{}".format(RNG.randrange(12))))
for _ in range(20):
    index = RNG.randrange(12)
    scale.append("UPDATE id=S{} target={} priority={}".format(
        index, RNG.randrange(1, 121), RNG.randrange(1, 6)))
for _ in range(20):
    scale.append("ROLLBACK")
for _ in range(20):
    scale.append(board("score", 3))
for index in range(10):
    scale.append("REMOVE id=S{}".format(index))
scale.append("EXIT")
assert 500 <= len(scale) <= 800
add_case("19_stress_scale", "stress", scale,
         "587-command scale sweep with CRUD, metrics, ranking, and undo.")


# 20 stress adversarial churn
churn = []
for index in range(60):
    rid = "C{}".format(index)
    churn.append(reg(rid, "CHURN{}".format(index), 15 + index % 40,
                     1 + index % 5, "MON,TUE,WED,THU,FRI"))
    churn.append(log(rid, (index * 3) % 28, (index * 17) % 100))
    churn.append(report(rid))
    churn.append(board("score", 1 + index % 3))
    churn.append("UPDATE id={} target={} priority={}".format(
        rid, 20 + index % 30, 1 + index % 5))
    churn.append("ROLLBACK")
    churn.append("ROLLBACK")
    churn.append("REMOVE id={}".format(rid))
    churn.append("ROLLBACK")
churn.extend((board("score", 5), "REPORT id=C0", "EXIT"))
assert 500 <= len(churn) <= 800
add_case("20_stress_adversarial_churn", "stress", churn,
         "60 create/log/report/update/undo/delete/undo churn cycles.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p483_daily_routine_tracker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated", len(CASES), "cases")
