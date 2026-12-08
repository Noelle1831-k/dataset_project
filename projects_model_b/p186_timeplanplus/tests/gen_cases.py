"""Generate the deterministic Model-B conformance corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
SPECS = []


def add(case_id, tag, description, lines):
    SPECS.append((case_id, tag, description, lines))


def task(i, priority=3, estimate=60, deadline=20):
    return "TASK mode=add id=t%02d title=Job%d priority=%d estimate=%d deadline=%d" % (
        i, i, priority, estimate, deadline)


add("01_smoke_basic", "smoke", "Create a task, reserve time, report progress.",
    ["TASK mode=add id=alpha title=Write priority=4 estimate=60 deadline=10",
     "SLOT id=alpha start=540 minutes=30", "PROGRESS id=alpha minutes=20",
     "QUERY state=all sort=deadline limit=0", "REPORT", "EXIT"])
add("02_smoke_workflow", "smoke", "Habit and task workflow with one undo.",
    [task(1, 2, 90, 14), "HABIT id=read target=5 action=check",
     "SLOT id=t01 start=600 minutes=45", "PROGRESS id=t01 minutes=90",
     "HABIT id=read target=5 action=check", "REPORT", "ROLLBACK steps=1",
     "REPORT", "QUIT"])
add("03_func_task_crud", "functional", "Create, duplicate, remove and undo task lifecycle.",
    [task(1), task(1), task(2, 5, 15, 3), "TASK mode=remove id=t02",
     "QUERY state=all sort=id limit=0", "ROLLBACK steps=1",
     "QUERY state=all sort=id limit=0", "TASK mode=remove id=t01",
     "QUERY state=all sort=id limit=0", "REPORT"])
add("04_func_update_fields", "functional", "Update each mutable task field plus recovery.",
    [task(1, 1, 30, 5), "TASK mode=update id=t01 title=Polish",
     "TASK mode=update id=t01 priority=5",
     "TASK mode=update id=t01 estimate=120",
     "TASK mode=update id=t01 deadline=40",
     "TASK mode=update id=t01 priority=9", "PROGRESS id=t01 minutes=30",
     "QUERY state=all sort=priority limit=5", "REPORT"])
add("05_func_slots", "functional", "Adjacent and separated reservations with cleanup.",
    [task(1), task(2), "SLOT id=t01 start=0 minutes=60",
     "SLOT id=t01 start=60 minutes=30", "SLOT id=t02 start=120 minutes=45",
     "REPORT", "TASK mode=remove id=t01", "REPORT",
     "QUERY state=all sort=id limit=0"])
add("06_func_conflicts", "functional", "Half-open overlap checks and slot capacity.",
    [task(1), task(2), "SLOT id=t01 start=100 minutes=50",
     "SLOT id=t01 start=150 minutes=10", "SLOT id=t01 start=120 minutes=5",
     "SLOT id=t02 start=149 minutes=2", "SLOT id=t01 start=160 minutes=10"]
    + [("SLOT id=t02 start=%d minutes=1" % (200 + i)) for i in range(30)]
    + ["SLOT id=t01 start=300 minutes=1", "REPORT"])
add("07_func_progress_state", "functional", "Progress boundary, DONE lock and estimate update.",
    [task(1, 2, 10, 9), "PROGRESS id=t01 minutes=5",
     "PROGRESS id=t01 minutes=5", "PROGRESS id=t01 minutes=1",
     "TASK mode=update id=t01 estimate=20", "PROGRESS id=t01 minutes=5",
     "QUERY state=done sort=id limit=10", "QUERY state=open sort=ratio limit=10"])
add("08_func_habits", "functional", "Streak growth, best retention and skip reset.",
    ["HABIT id=h1 target=4 action=check",
     "HABIT id=h1 target=4 action=check",
     "HABIT id=h1 target=4 action=check",
     "HABIT id=h1 target=6 action=skip",
     "HABIT id=h1 target=6 action=check", "REPORT",
     "HABIT id=h1 target=6 action=check"])
add("09_func_query_sorts", "functional", "Every sort key, state filter and limit branch.",
    [task(1, 3, 80, 20), task(2, 1, 40, 30), task(3, 5, 100, 10),
     task(4, 3, 20, 20), "PROGRESS id=t02 minutes=40",
     "PROGRESS id=t03 minutes=25",
     "QUERY state=all sort=deadline limit=0",
     "QUERY state=all sort=priority limit=2",
     "QUERY state=done sort=ratio limit=10",
     "QUERY state=open sort=id limit=100",
     "QUERY state=done sort=id limit=1"])
add("10_func_rollback", "functional", "Rollback depth, history accounting and replay.",
    [task(1), "HABIT id=h1 target=3 action=check",
     "SLOT id=t01 start=10 minutes=10", "PROGRESS id=t01 minutes=20",
     "ROLLBACK steps=2", "REPORT", "ROLLBACK steps=1",
     "PROGRESS id=t01 minutes=5", "ROLLBACK steps=2", "REPORT",
     "QUERY state=all sort=id limit=0"])
add("11_edge_empty", "boundary", "Empty and whitespace-only input with read-only commands.",
    ["", "   ", "REPORT", "QUERY state=all sort=id limit=0",
     "QUERY state=open sort=ratio limit=100", "ROLLBACK steps=1", "EXIT"])
add("12_edge_thresholds", "boundary", "Inclusive bounds and ratio saturation at 100 percent.",
    ["TASK mode=add id=a title=A priority=1 estimate=1 deadline=1",
     "PROGRESS id=a minutes=1",
     "TASK mode=add id=b title=B priority=5 estimate=480 deadline=365",
     "SLOT id=a start=0 minutes=240", "SLOT id=b start=1200 minutes=240",
     "SLOT id=b start=1440 minutes=1", "SLOT id=b start=1 minutes=0",
     "HABIT id=h target=1 action=check", "HABIT id=h target=30 action=check",
     "HABIT id=h target=0 action=check", "QUERY state=all sort=ratio limit=100",
     "QUERY state=all sort=ratio limit=101", "ROLLBACK steps=51",
     "ROLLBACK steps=50", "REPORT", "QUIT"])
add("13_edge_zero_neg_extremes", "boundary", "Zero, negative and oversized numeric inputs.",
    ["TASK mode=add id=a title=A priority=0 estimate=0 deadline=0",
     "TASK mode=add id=a title=A priority=-1 estimate=-5 deadline=-9",
     "TASK mode=add id=a title=A priority=+2 estimate=999999999999 deadline=3",
     "TASK mode=remove id=none", "PROGRESS id=none minutes=-1",
     "SLOT id=none start=-1 minutes=0", "HABIT id=h target=-1 action=check",
     "TASK mode=add id=ok title=Good priority=02 estimate=0003 deadline=0004",
     "PROGRESS id=ok minutes=1", "REPORT", "EXIT"])
add("14_edge_single_and_ties", "boundary", "Single entity and multi-key tie resolution.",
    [task(3, 2, 100, 7), task(1, 2, 60, 7), task(2, 2, 80, 7),
     "PROGRESS id=t01 minutes=30", "PROGRESS id=t02 minutes=40",
     "QUERY state=all sort=deadline limit=0",
     "QUERY state=all sort=priority limit=0",
     "QUERY state=all sort=ratio limit=0",
     "QUERY state=all sort=id limit=0", "REPORT"])
add("15_cf_early_exits", "control_flow", "EXIT stops immediately; earlier errors do not.",
    ["TASK mode=add id=a title=A priority=2 estimate=5 deadline=2",
     "TASK mode=add id=a title=B priority=2 estimate=5 deadline=2",
     "REPORT", "EXIT", "TASK mode=add id=ignored title=Never priority=1 estimate=1 deadline=1"])
add("16_cf_loop_continue_break", "control_flow", "Blank and bad lines are skipped while state continues.",
    ["", "TASK mode=add id=a title=A priority=3 estimate=10 deadline=8",
     "BADPAIR", "PROGRESS id=a minutes=5", "   ",
     "TASK mode=update id=a priority=4", "NOPE", "PROGRESS id=a minutes=5",
     "PROGRESS id=a minutes=1", "QUERY state=done sort=id limit=0",
     "REPORT", "QUIT"])
add("17_err_syntax_args", "error_handling", "Malformed grammar, keys, duplicates and commands.",
    ["TASK", "TASK mode=add id=x", "TASK mode=add id=x title=X priority=3",
     "TASK mode=add id=x title=X priority=3 estimate=10 deadline=2 extra=1",
     "TASK mode=add id=x title=X priority=3 priority=4 estimate=10 deadline=2",
     "REPORT junk=1", "QUERY state=all sort=id",
     "TASK mode=add id=x title=X priority=3 estimate=10 deadline=2",
     "PROGRESS id=x minutes=2", "REPORT", "QUERY state=all sort=id limit=0"])
add("18_err_domain_recovery", "error_handling", "Domain errors followed by successful recovery.",
    [task(1), task(1), "SLOT id=none start=1 minutes=2",
     "TASK mode=update id=none priority=2", "TASK mode=update id=t01",
     "PROGRESS id=t01 minutes=0", "HABIT id=h target=4 action=dance",
     "ROLLBACK steps=1", "SLOT id=t01 start=0 minutes=10",
     "SLOT id=t01 start=5 minutes=10", "PROGRESS id=t01 minutes=10",
     "PROGRESS id=t01 minutes=10", "REPORT", "QUERY state=done sort=id limit=0"])
add("19_stress_scale", "stress", "Generated scale workload with many indexed mutations.",
    [])
add("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/slot/rollback cycles.",
    [])

stress = SPECS[-2][3]
for i in range(24):
    stress.append(task(i, RNG.randint(1, 5), RNG.randint(5, 240), RNG.randint(1, 90)))
for i in range(576):
    kind = RNG.randint(0, 6)
    n = RNG.randint(0, 23)
    if kind == 0:
        stress.append("PROGRESS id=t%02d minutes=%d" % (n, RNG.randint(1, 40)))
    elif kind == 1:
        stress.append("SLOT id=t%02d start=%d minutes=%d" % (n, RNG.randint(0, 1439), 1))
    elif kind == 2:
        stress.append("TASK mode=update id=t%02d priority=%d" % (n, RNG.randint(1, 5)))
    elif kind == 3:
        stress.append("QUERY state=%s sort=%s limit=%d" % (
            RNG.choice(("all", "open", "done")),
            RNG.choice(("deadline", "priority", "ratio", "id")), RNG.randint(0, 5)))
    elif kind == 4:
        stress.append("HABIT id=h%02d target=%d action=%s" % (
            RNG.randint(0, 7), RNG.randint(1, 30), RNG.choice(("check", "skip"))))
    elif kind == 5:
        stress.append("REPORT")
    else:
        stress.append("ROLLBACK steps=%d" % RNG.randint(1, 3))
stress.append("REPORT")

churn = SPECS[-1][3]
for cycle in range(580):
    n = RNG.randint(0, 11)
    op = cycle % 10
    if op == 0:
        churn.append(task(n, RNG.randint(1, 5), RNG.randint(5, 120), RNG.randint(1, 60)))
    elif op == 1:
        churn.append("TASK mode=update id=t%02d title=Edit%d" % (n, cycle))
    elif op == 2:
        churn.append("PROGRESS id=t%02d minutes=%d" % (n, RNG.randint(1, 30)))
    elif op == 3:
        churn.append("SLOT id=t%02d start=%d minutes=%d" % (n, RNG.randint(0, 1000), 1))
    elif op == 4:
        churn.append("TASK mode=remove id=t%02d" % n)
    elif op == 5:
        churn.append("HABIT id=h%02d target=5 action=check" % n)
    elif op == 6:
        churn.append("ROLLBACK steps=1")
    elif op == 7:
        churn.append("QUERY state=all sort=%s limit=%d" % (
            RNG.choice(("deadline", "priority", "ratio", "id")), RNG.randint(0, 3)))
    elif op == 8:
        churn.append("TASK mode=add id=x%02d title=X priority=9 estimate=0 deadline=0" % n)
    else:
        churn.append("REPORT")
churn.append("EXIT")

CASES.mkdir(parents=True, exist_ok=True)
entries = []
for case_id, tag, description, lines in SPECS:
    (CASES / (case_id + ".in")).write_text("\n".join(lines) + "\n", encoding="utf-8")
    entries.append({"id": case_id, "tag": tag,
                    "in_file": "cases/" + case_id + ".in",
                    "out_file": "cases/" + case_id + ".out",
                    "expected_exit_code": 0, "timeout_ms": 2000,
                    "description": description})
manifest = {"schema_version": "2.0", "task_id": "p186_timeplanplus",
            "default_timeout_ms": 2000, "float_tol": None, "cases": entries}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(entries), "cases")
