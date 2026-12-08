"""Deterministic 20-case conformance corpus for TaskArranger (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"


def record(case_id, tag, description, lines):
    return {"id": case_id, "tag": tag, "description": description,
            "lines": list(lines)}


def corpus():
    rows = []
    rows.append(record("01_smoke_basic", "smoke", "Register two tasks and inspect rollups", [
        "REGISTER id=1 title=standup cat=WORK priority=70 duration=30 deadline=540",
        "REGISTER id=2 title=walk cat=HEALTH priority=40 duration=45 deadline=900",
        "REPORT",
        "FILTER",
        "EXIT",
    ]))
    rows.append(record("02_smoke_workflow", "smoke", "Plan, report, rollback, then query", [
        "REGISTER id=1 title=alpha cat=WORK priority=80 duration=60 deadline=200",
        "REGISTER id=2 title=beta cat=PERSONAL priority=30 duration=15 deadline=80",
        "REGISTER id=3 title=gamma cat=WORK priority=60 duration=45 deadline=100",
        "FILTER category=WORK",
        "SCHEDULE capacity=120",
        "REPORT",
        "ROLLBACK steps=1",
        "FILTER status=PENDING",
        "EXIT",
    ]))
    rows.append(record("03_func_register", "functional", "Category variety and registration counters", [
        "REGISTER id=10 title=plan_doc cat=WORK priority=100 duration=480 deadline=1440",
        "REGISTER id=11 title=stretch cat=HEALTH priority=0 duration=1 deadline=0",
        "REGISTER id=12 title=read_book cat=STUDY priority=55 duration=25 deadline=720",
        "REGISTER id=13 title=call_home cat=PERSONAL priority=55 duration=25 deadline=300",
        "FILTER category=PERSONAL",
        "REMOVE id=11",
        "REPORT",
        "EXIT",
    ]))
    rows.append(record("04_func_update", "functional", "Every mutable update key changes state", [
        "REGISTER id=7 title=old_name cat=WORK priority=10 duration=10 deadline=50",
        "UPDATE id=7 key=title value=new_name",
        "UPDATE id=7 key=cat value=STUDY",
        "UPDATE id=7 key=priority value=99",
        "UPDATE id=7 key=duration value=90",
        "UPDATE id=7 key=deadline value=1440",
        "UPDATE id=7 key=status value=PLANNED",
        "FILTER id=7",
        "FILTER category=STUDY",
        "REPORT",
        "UPDATE id=7 key=status value=PENDING",
        "FILTER status=PENDING",
        "EXIT",
    ]))
    rows.append(record("05_func_remove_rollback", "functional", "Deletion, absent lookup, and restoration", [
        "REGISTER id=1 title=one cat=WORK priority=20 duration=20 deadline=20",
        "REGISTER id=2 title=two cat=WORK priority=30 duration=30 deadline=30",
        "REMOVE id=1",
        "REMOVE id=1",
        "FILTER",
        "ROLLBACK steps=1",
        "FILTER",
        "REPORT",
        "EXIT",
    ]))
    rows.append(record("06_func_schedule", "functional", "Category scheduling and exact capacity packing", [
        "REGISTER id=1 title=a cat=WORK priority=90 duration=40 deadline=600",
        "REGISTER id=2 title=b cat=WORK priority=80 duration=30 deadline=200",
        "REGISTER id=3 title=c cat=WORK priority=80 duration=20 deadline=100",
        "REGISTER id=4 title=d cat=PERSONAL priority=95 duration=50 deadline=700",
        "REGISTER id=5 title=e cat=WORK priority=50 duration=10 deadline=900",
        "SCHEDULE capacity=90 category=WORK",
        "SCHEDULE capacity=200",
        "FILTER status=PLANNED",
        "REPORT",
        "EXIT",
    ]))
    rows.append(record("07_func_filter_sort", "functional", "Predicates and stable tie ordering", [
        "REGISTER id=4 title=d cat=WORK priority=70 duration=15 deadline=300",
        "REGISTER id=2 title=b cat=WORK priority=70 duration=15 deadline=200",
        "REGISTER id=3 title=c cat=PERSONAL priority=70 duration=15 deadline=200",
        "REGISTER id=1 title=a cat=WORK priority=95 duration=60 deadline=500",
        "REGISTER id=5 title=e cat=HEALTH priority=0 duration=5 deadline=0",
        "FILTER",
        "FILTER category=WORK",
        "FILTER minprio=70",
        "FILTER category=WORK minprio=70",
        "FILTER status=PLANNED",
        "EXIT",
    ]))
    rows.append(record("08_func_report", "functional", "Median and nearest-rank p90 on odd and even sets", [
        "REGISTER id=1 title=a cat=WORK priority=10 duration=10 deadline=10",
        "REGISTER id=2 title=b cat=WORK priority=20 duration=20 deadline=20",
        "REPORT",
        "REGISTER id=3 title=c cat=STUDY priority=90 duration=30 deadline=30",
        "UPDATE id=1 key=status value=PLANNED",
        "REPORT",
        "EXIT",
    ]))
    rows.append(record("09_func_rollback_chain", "functional", "Multi-step snapshot replay and history exhaustion", [
        "REGISTER id=1 title=a cat=WORK priority=10 duration=10 deadline=100",
        "REGISTER id=2 title=b cat=PERSONAL priority=20 duration=20 deadline=200",
        "REGISTER id=3 title=c cat=STUDY priority=30 duration=30 deadline=300",
        "UPDATE id=1 key=priority value=99",
        "REMOVE id=2",
        "SCHEDULE capacity=50",
        "REPORT",
        "ROLLBACK steps=2",
        "REPORT",
        "ROLLBACK steps=1",
        "REPORT",
        "ROLLBACK steps=9",
        "FILTER",
        "EXIT",
    ]))
    rows.append(record("10_func_tie_policy", "functional", "Priority, deadline, duration, id tie-break and skip", [
        "REGISTER id=6 title=f cat=WORK priority=80 duration=80 deadline=100",
        "REGISTER id=5 title=e cat=WORK priority=80 duration=20 deadline=100",
        "REGISTER id=4 title=d cat=WORK priority=80 duration=20 deadline=100",
        "REGISTER id=3 title=c cat=WORK priority=80 duration=50 deadline=50",
        "REGISTER id=2 title=b cat=WORK priority=80 duration=40 deadline=50",
        "REGISTER id=1 title=a cat=WORK priority=100 duration=70 deadline=80",
        "SCHEDULE capacity=100 category=WORK",
        "SCHEDULE capacity=30 category=WORK",
        "FILTER status=PENDING category=WORK",
        "REPORT",
        "EXIT",
    ]))
    rows.append(record("11_edge_empty", "boundary", "Blank lines and immediate exit produce no output", [
        "", "   ", "EXIT",
    ]))
    rows.append(record("12_edge_thresholds", "boundary", "Exact bounds and one-past rejections", [
        "REGISTER id=1 title=min cat=WORK priority=0 duration=1 deadline=0",
        "REGISTER id=2 title=max cat=PERSONAL priority=100 duration=480 deadline=1440",
        "REGISTER id=3 title=bad cat=WORK priority=101 duration=1 deadline=0",
        "REGISTER id=4 title=bad cat=WORK priority=0 duration=0 deadline=0",
        "REGISTER id=5 title=bad cat=WORK priority=0 duration=1 deadline=1441",
        "SCHEDULE capacity=0",
        "SCHEDULE capacity=1 category=WORK",
        "FILTER minprio=0",
        "FILTER minprio=100",
        "REPORT",
        "EXIT",
    ]))
    rows.append(record("13_edge_zero_neg_extremes", "boundary", "Negative, signed, and oversized integers", [
        "REGISTER id=-1 title=bad cat=WORK priority=10 duration=10 deadline=10",
        "REGISTER id=1 title=bad cat=WORK priority=-1 duration=10 deadline=10",
        "REGISTER id=1 title=bad cat=WORK priority=10 duration=-5 deadline=10",
        "REGISTER id=1 title=bad cat=WORK priority=10 duration=10 deadline=-1",
        "REGISTER id=+1 title=bad cat=WORK priority=10 duration=10 deadline=10",
        "REGISTER id=9999999999 title=bad cat=WORK priority=10 duration=10 deadline=10",
        "REGISTER id=999999 title=edge cat=STUDY priority=50 duration=480 deadline=1440",
        "FILTER minprio=50",
        "REPORT",
        "EXIT",
    ]))
    rows.append(record("14_edge_single_ties", "boundary", "Single-element metrics and equal-key ties", [
        "REGISTER id=1 title=solo cat=HEALTH priority=37 duration=7 deadline=77",
        "REPORT",
        "REGISTER id=2 title=tie2 cat=WORK priority=37 duration=7 deadline=77",
        "REGISTER id=3 title=tie3 cat=WORK priority=37 duration=7 deadline=77",
        "FILTER category=WORK",
        "SCHEDULE capacity=14 category=WORK",
        "FILTER status=PLANNED",
        "REPORT",
        "EXIT",
    ]))
    rows.append(record("15_cf_early_exits", "control_flow", "Commands after EXIT are never interpreted", [
        "REGISTER id=1 title=first cat=WORK priority=10 duration=10 deadline=10",
        "REPORT",
        "EXIT",
        "REGISTER id=2 title=ignored cat=WORK priority=99 duration=99 deadline=9",
        "REPORT",
        "QUIT",
    ]))
    rows.append(record("16_cf_loop_continue_break", "control_flow", "Greedy skip-continue and alternating guards", [
        "REGISTER id=1 title=huge cat=WORK priority=100 duration=480 deadline=1",
        "REGISTER id=2 title=fit cat=WORK priority=90 duration=40 deadline=2",
        "REGISTER id=3 title=small cat=WORK priority=80 duration=10 deadline=3",
        "REGISTER id=4 title=other cat=PERSONAL priority=70 duration=20 deadline=4",
        "SCHEDULE capacity=50 category=WORK",
        "SCHEDULE capacity=10",
        "FILTER status=PENDING",
        "UPDATE id=1 key=status value=PLANNED",
        "UPDATE id=2 key=priority value=0",
        "FILTER minprio=0",
        "EXIT",
    ]))
    rows.append(record("17_err_syntax_args", "error_handling", "Malformed tokens, arity, duplicates, unknown command", [
        "REGISTER id=1 title=a",
        "REGISTER id=1 id=2 title=a cat=WORK priority=5 duration=5 deadline=5",
        "BOGUS x=1",
        "REGISTER id=1 title=a cat=WORK priority=5 duration=5 deadline=5 extra=1",
        "register id=1 title=a cat=WORK priority=5 duration=5 deadline=5",
        "FILTER nope=1",
        "REPORT extra=1",
        "ROLLBACK",
        "EXIT trailing=1",
        "REGISTER id=8 title=recovered cat=WORK priority=5 duration=5 deadline=5",
        "REPORT",
        "EXIT",
    ]))
    rows.append(record("18_err_domain_recovery", "error_handling", "Domain failures followed by successful recovery", [
        "ROLLBACK steps=1",
        "REGISTER id=1 title=a cat=WORK priority=10 duration=10 deadline=10",
        "REGISTER id=1 title=dup cat=WORK priority=10 duration=10 deadline=10",
        "UPDATE id=9 key=priority value=5",
        "UPDATE id=1 key=bogus value=5",
        "UPDATE id=1 key=cat value=NOPE",
        "UPDATE id=1 key=status value=DONE",
        "REGISTER id=2 title=b cat=HEALTH priority=0 duration=1 deadline=0",
        "FILTER",
        "REPORT",
        "ROLLBACK steps=1",
        "REPORT",
        "EXIT",
    ]))
    rows.append(stress_scale())
    rows.append(stress_churn())
    return rows


def stress_scale():
    rng = random.Random(7777)
    cmds = []
    next_id = 1
    for _ in range(210):
        cmds.append("REGISTER id=%d title=t%d cat=%s priority=%d duration=%d deadline=%d" % (
            next_id, next_id, rng.choice(["WORK", "PERSONAL", "HEALTH", "STUDY"]),
            rng.randint(0, 100), rng.randint(1, 480), rng.randint(0, 1440)))
        next_id += 1
    while len(cmds) < 680:
        pick = rng.randrange(100)
        if pick < 35:
            cmds.append("UPDATE id=%d key=%s value=%s" % (
                rng.randint(1, next_id - 1), rng.choice(["priority", "duration", "deadline", "cat", "status"]),
                rng.choice(["0", "1", "100", "480", "1440", "WORK", "PERSONAL", "PENDING", "PLANNED"])))
        elif pick < 55:
            cmds.append("FILTER category=%s minprio=%d" % (
                rng.choice(["WORK", "PERSONAL", "HEALTH", "STUDY"]), rng.randint(0, 100)))
        elif pick < 75:
            cmds.append("SCHEDULE capacity=%d category=%s" % (
                rng.choice([1, 20, 90, 240, 1440, 10080]), rng.choice(["WORK", "PERSONAL", "HEALTH", "STUDY"])))
        elif pick < 95:
            cmds.append("REPORT")
        else:
            cmds.append("REMOVE id=%d" % rng.randint(1, next_id - 1))
    cmds.append("ROLLBACK steps=3")
    cmds.append("FILTER status=PENDING")
    cmds.append("REPORT")
    cmds.append("EXIT")
    return record("19_stress_scale", "stress", "650+ deterministic mixed operations at scale", cmds)


def stress_churn():
    rng = random.Random(7777)
    cmds = []
    next_id = 1
    for _ in range(120):
        cmds.append("REGISTER id=%d title=c%d cat=%s priority=%d duration=%d deadline=%d" % (
            next_id, next_id, rng.choice(["WORK", "PERSONAL", "HEALTH", "STUDY"]),
            rng.randint(0, 100), rng.randint(1, 120), rng.randint(0, 1440)))
        next_id += 1
    for _ in range(480):
        pick = rng.randrange(100)
        if pick < 20:
            cmds.append("REGISTER id=%d title=c%d cat=%s priority=%d duration=%d deadline=%d" % (
                next_id, next_id, rng.choice(["WORK", "PERSONAL", "STUDY"]),
                rng.randint(0, 100), rng.randint(1, 90), rng.randint(0, 1200)))
            next_id += 1
        elif pick < 42:
            cmds.append("UPDATE id=%d key=%s value=%s" % (
                rng.randint(1, next_id - 1), rng.choice(["priority", "duration", "deadline", "status", "title"]),
                rng.choice(["0", "15", "100", "480", "PENDING", "PLANNED", "renamed"])))
        elif pick < 55:
            cmds.append("REMOVE id=%d" % rng.randint(1, next_id - 1))
        elif pick < 68:
            cmds.append("ROLLBACK steps=%d" % rng.randint(1, 4))
        elif pick < 82:
            cmds.append("FILTER status=%s minprio=%d" % (
                rng.choice(["PENDING", "PLANNED"]), rng.randint(0, 100)))
        elif pick < 92:
            cmds.append("SCHEDULE capacity=%d" % rng.choice([30, 120, 360, 1440]))
        else:
            cmds.append("REPORT")
    cmds.append("FILTER")
    cmds.append("REPORT")
    cmds.append("EXIT")
    return record("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback/query churn", cmds)


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    rows = corpus()
    manifest = {"schema_version": "2.0", "task_id": "p261_taskarranger",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for row in rows:
        in_file = "cases/%s.in" % row["id"]
        out_file = "cases/%s.out" % row["id"]
        with (ROOT / in_file).open("w", encoding="utf-8") as handle:
            for line in row["lines"]:
                handle.write(line + "\n")
        manifest["cases"].append({
            "id": row["id"], "tag": row["tag"], "in_file": in_file,
            "out_file": out_file, "expected_exit_code": 0,
            "timeout_ms": 2000, "description": row["description"]})
    with (ROOT / "manifest.json").open("w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(rows))


if __name__ == "__main__":
    main()
