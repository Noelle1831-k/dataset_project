"""Deterministic 20-case protocol corpus (seed 7777)."""
import json
import os
import random

CASE_DIR = os.path.join(os.path.dirname(__file__), "cases")
rng = random.Random(7777)
cases = []

def add(case_id, tag, lines, description):
    path = os.path.join(CASE_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines).rstrip() + "\n")
    cases.append({"id": case_id, "tag": tag, "in_file": f"cases/{case_id}.in",
                  "out_file": f"cases/{case_id}.out", "expected_exit_code": 0,
                  "timeout_ms": 2000, "description": description})

def reg(tid, sev, conf, src="net", cat="malware", status=None):
    fields = f"REGISTER id={tid} severity={sev} confidence={conf} source={src} category={cat}"
    return fields + (f" status={status}" if status else "")

add("01_smoke_basic", "smoke", [
    reg("T001", 8, 90, "net", "malware"), reg("T002", 3, 40, "log", "anomaly"),
    "FILTER sort=risk", "REPORT", "EXIT"], "register, inspect and summarize two threats")
add("02_smoke_workflow", "smoke", [
    reg("T001", 8, 85), "UPDATE id=T001 severity=9", "UPDATE id=T001 status=triage",
    "UPDATE id=T001 status=closed", "UPDATE id=T001 severity=10", "ROLLBACK steps=1",
    "UPDATE id=T001 severity=10", "REPORT", "EXIT"], "policy lock, rollback and recovery workflow")

add("03_func_register", "functional", [
    reg("T001", 4, 20, "user", "phish"), reg("T002", 9, 95, "host", "intrusion"),
    reg("T001", 2, 10), reg("T003", 6, 70, "net", "exfil", "triage"),
    "FILTER source=host", "LEADERBOARD metric=severity top=2", "EXIT"],
    "registration variants, duplicate rejection and lookup")
add("04_func_update", "functional", [
    reg("T001", 3, 30, "log", "anomaly"), reg("T002", 5, 50, "net", "malware"),
    "UPDATE id=T001 severity=8 confidence=80 status=triage",
    "UPDATE id=T002 source=host category=intrusion confidence=65",
    "UPDATE id=T001 status=closed", reg("T003", 1, 0, "user", "phish"),
    "REPORT", "EXIT"], "multi-field updates, status changes and aggregate refresh")
add("05_func_remove", "functional", [
    reg("T001", 7, 60), reg("T002", 2, 10, "log", "phish"), reg("T003", 9, 99, "host", "exfil"),
    "REMOVE id=T002", reg("T002", 5, 55, "user", "anomaly"), "REMOVE id=T003",
    "FILTER sort=id", "LEADERBOARD metric=confidence top=2", "EXIT"],
    "remove, reinsertion, index consistency and rankings")
add("06_func_filter", "functional", [
    reg("T001", 9, 70, "net", "malware"), reg("T002", 7, 88, "log", "phish"),
    reg("T003", 4, 30, "user", "anomaly"), reg("T004", 8, 90, "host", "intrusion"),
    "FILTER severity>=7 sort=confidence order=desc",
    "FILTER severity<8 status=open sort=risk order=asc limit=2",
    "FILTER source=log category=phish", "FILTER confidence<=70 sort=id order=desc",
    "EXIT"], "numeric comparisons, text predicates, ordering and limits")
add("07_func_leaderboard", "functional", [
    reg("T001", 8, 10), reg("T002", 7, 90), reg("T003", 9, 0),
    reg("T010", 6, 99), "LEADERBOARD metric=risk top=3",
    "LEADERBOARD metric=confidence top=4", "LEADERBOARD metric=severity top=1", "EXIT"],
    "three ranking metrics with deterministic tie-breaking")
add("08_func_rollback", "functional", [
    reg("T001", 6, 60), reg("T002", 5, 50), "UPDATE id=T001 severity=9",
    "REMOVE id=T002", "ROLLBACK steps=2", "REPORT", "ROLLBACK steps=1",
    reg("T003", 7, 77, "host", "intrusion"), "FILTER sort=id", "EXIT"],
    "multi-step undo, restored snapshots and post-rollback mutation")
add("09_func_report", "functional", [
    reg("T001", 2, 10, "net", "malware"), reg("T002", 9, 95, "log", "exfil", "triage"),
    reg("T003", 10, 0, "user", "intrusion"), reg("T004", 1, 20, "host", "phish", "closed"),
    "UPDATE id=T002 status=closed", "REPORT", "ROLLBACK steps=2", "REPORT", "EXIT"],
    "status counts, alert boundary and changing statistics")
add("10_func_cross_state", "functional", [
    reg("T001", 8, 88, "net", "malware"), reg("T002", 3, 40, "log", "anomaly"),
    "UPDATE id=T001 status=triage", "REMOVE id=T002", "FILTER status=open sort=risk",
    "ROLLBACK steps=2", "FILTER severity>=8 sort=confidence order=desc",
    "REMOVE id=T001", "LEADERBOARD metric=severity top=2", "REPORT", "EXIT"],
    "cross-command state, rollback restoration and empty ranking")

add("11_edge_empty", "boundary", [
    "", "   ", "REPORT", "FILTER", "LEADERBOARD metric=risk top=5", "",
    "REMOVE id=T999", "ROLLBACK steps=1", "REPORT", "EXIT"], "empty state, blank lines and empty errors")
add("12_edge_thresholds", "boundary", [
    reg("T001", 9, 0), reg("T002", 8, 99), reg("T003", 10, 0), reg("T004", 8, 100),
    "FILTER confidence>=99", "FILTER severity<=8 sort=risk order=desc",
    "FILTER severity>8", "FILTER severity>=9 confidence>=100",
    "FILTER severity=9 confidence=0", "REPORT", "EXIT"], "risk 900/899/1000 boundary and strict comparisons")
add("13_edge_zero_neg_extremes", "boundary", [
    reg("T001", 1, 0, "host", "phish"), reg("T002", 10, 100, "net", "exfil"),
    "REGISTER id=T003 severity=0 confidence=50 source=log category=anomaly",
    "REGISTER id=T004 severity=5 confidence=-1 source=log category=anomaly",
    "UPDATE id=T001 confidence=100", "UPDATE id=T002 severity=1",
    "FILTER severity>=10", "FILTER confidence<=0", "LEADERBOARD metric=risk top=2", "REPORT", "EXIT"],
    "zero and maximum values plus invalid extremes followed by recovery")
add("14_edge_single_and_ties", "boundary", [
    reg("T010", 7, 0), reg("T001", 7, 0), reg("T002", 7, 0),
    "LEADERBOARD metric=risk top=3", "FILTER sort=risk order=desc limit=2",
    "FILTER sort=id order=desc", "REMOVE id=T010", "REPORT", "ROLLBACK steps=1", "REPORT", "EXIT"],
    "singleton operations and identical-score tie ordering")

add("15_cf_early_exits", "control_flow", [
    reg("T001", 9, 95), "FILTER severity>=9", "EXIT", reg("T002", 1, 1),
    "REPORT", "BOGUS"], "EXIT short-circuit ignores trailing commands")
add("16_cf_loop_continue_break", "control_flow", [
    reg("T001", 2, 20), "", "BOGUS command", "UPDATE id=T001 confidence=40",
    reg("T002", 4, 40, "log", "phish"), "REGISTER id=T002 severity=1 confidence=1 source=net category=malware",
    "UPDATE id=T003 severity=5", "FILTER severity>=2 sort=risk order=asc limit=3",
    "ROLLBACK steps=1", "REPORT", "QUIT"], "blank lines, recoverable failures and alternating guards")

add("17_err_syntax_args", "error_handling", [
    "NOPE", "REGISTER", "REGISTER id=T001 severity=x confidence=5 source=net category=malware",
    "REGISTER id=T001 severity=5 confidence=5 source=bad category=malware",
    "FILTER severity>=11", "FILTER sort=bogus", "REPORT extra=1",
    "REGISTER id=T001 severity=5 confidence=5 source=net category=malware", "FILTER", "EXIT"],
    "unknown command, bad syntax, bad enums and recovery registration")
add("18_err_domain_recovery", "error_handling", [
    reg("T001", 8, 80), "REMOVE id=T002", "ROLLBACK steps=1", "UPDATE id=T001 status=closed",
    "UPDATE id=T001 severity=3", "ROLLBACK steps=9", "UPDATE id=T001 severity=3",
    reg("T001", 1, 1), "ROLLBACK steps=2", "FILTER sort=id", "REPORT", "EXIT"],
    "not-found, empty, locked, range and duplicate errors then recovery")

lines = []
for idx in range(1, 301):
    lines.append(reg(f"T{idx}", rng.randint(1, 10), rng.randint(0, 100),
                     rng.choice(["net", "log", "user", "host"]),
                     rng.choice(["malware", "phish", "intrusion", "anomaly", "exfil"])))
for idx in range(1, 101):
    lines.append(f"UPDATE id=T{idx} confidence={rng.randint(0, 100)}")
for _ in range(100):
    lines.append(f"FILTER severity>={rng.randint(1, 9)} sort=risk order=desc limit={rng.randint(1, 8)}")
for _ in range(50):
    lines.append(f"LEADERBOARD metric={rng.choice(['risk', 'severity', 'confidence'])} top={rng.randint(1, 10)}")
for _ in range(30):
    lines.append("REPORT")
for idx in range(1, 21):
    lines.append(f"REMOVE id=T{idx}")
lines.append("EXIT")
add("19_stress_scale", "stress", lines, "600 deterministic commands over 300 indexed threats")

lines = []
for idx in range(1, 81):
    lines.append(reg(f"T{idx}", rng.randint(1, 10), rng.randint(0, 100),
                     rng.choice(["net", "log", "host"]), rng.choice(["malware", "anomaly", "exfil"])))
for cycle in range(5):
    for idx in range(1 + cycle * 12, 13 + cycle * 12):
        lines.append(f"UPDATE id=T{idx} severity={rng.randint(1, 10)} confidence={rng.randint(0, 100)}")
    for idx in range(1 + cycle * 12, 7 + cycle * 12):
        lines.append(f"REMOVE id=T{idx}")
    lines.append("FILTER severity>=7 sort=confidence order=desc limit=5")
    lines.append(f"LEADERBOARD metric=risk top={5 + cycle}")
    lines.append(f"ROLLBACK steps={2 + cycle}")
    lines.append("REPORT")
lines += ["FILTER status=open sort=risk order=desc limit=10", "REPORT", "EXIT"]
add("20_stress_adversarial_churn", "stress", lines, "interleaved create/update/remove/rollback/query churn")
