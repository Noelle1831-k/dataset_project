"""Deterministic TimePlan case generator (seed 7777) for the Model-B cohort."""
import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
SEED = 7777
CASES_LIST = []


def emit(case_id, tag, lines, description, timeout=2000):
    """Write one .in file and register its manifest entry."""
    os.makedirs(CASES, exist_ok=True)
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASES_LIST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    })


def reg(task_id, title, priority, est, deadline):
    return "REGISTER id=%s title=%s priority=%d est=%d deadline=%d" % (
        task_id, title, priority, est, deadline)


emit("01_smoke_basic", "smoke", [
    reg("t1", "alpha", 3, 60, 2),
    reg("t2", "beta", 5, 30, 1),
    "FILTER sort=id order=asc",
    "REPORT",
    "EXIT",
], "Create two tasks, list them and report.")

emit("02_smoke_workflow", "smoke", [
    reg("plan", "roadmap", 4, 120, 5),
    reg("docs", "manual", 2, 45, 3),
    "PLAN id=plan start=600 len=120",
    "PLAN id=docs start=720 len=45",
    "LOG id=plan minutes=60",
    "LOG id=docs minutes=45",
    "REPORT",
    "FILTER status=done",
    "QUIT",
], "Plan, advance and complete tasks in one workflow.")

emit("03_func_register_update", "functional", [
    reg("a1", "design", 2, 90, 4),
    reg("a2", "build", 4, 120, 5),
    reg("a3", "ship", 5, 30, 6),
    "REGISTER id=a1 title=clone priority=1 est=10 deadline=1",
    "UPDATE id=a2 field=title value=release",
    "UPDATE id=a2 field=priority value=5",
    "UPDATE id=a3 field=est value=60",
    "UPDATE id=a3 field=deadline value=9",
    "UPDATE id=a1 field=priority value=0",
    "UPDATE id=missing field=title value=nope",
    "FILTER sort=priority order=desc",
], "CRUD updates, duplicate rejection and missing-id recovery.")

emit("04_func_plan_conflict", "functional", [
    reg("p1", "first", 3, 60, 2),
    reg("p2", "second", 4, 90, 2),
    "PLAN id=p1 start=100 len=60",
    "PLAN id=p2 start=150 len=30",
    "PLAN id=p2 start=160 len=30",
    "PLAN id=p1 start=100 len=30",
    "PLAN id=p2 start=160 len=90",
    "FILTER status=planned sort=start",
], "Half-open overlap rules, replacement and adjacent slots.")

emit("05_func_log_status", "functional", [
    reg("l1", "focus", 5, 50, 1),
    "PLAN id=l1 start=0 len=25",
    "LOG id=l1 minutes=10",
    "LOG id=l1 minutes=15",
    "LOG id=l1 minutes=20",
    "LOG id=l1 minutes=5",
    "LOG id=l1 minutes=1",
    "FILTER status=done",
    "REPORT",
], "Status transitions from planned through partial to done.")

emit("06_func_remove", "functional", [
    reg("r1", "slot", 2, 40, 1),
    "PLAN id=r1 start=0 len=40",
    reg("r2", "blocker", 3, 40, 1),
    "REMOVE id=r1",
    "PLAN id=r2 start=0 len=40",
    "REMOVE id=missing",
    "REMOVE id=r2",
    reg("r1", "again", 1, 20, 2),
    "FILTER",
], "Removal releases slots and allows re-registration.")

emit("07_func_filter_sort", "functional", [
    reg("s1", "one", 3, 60, 3),
    reg("s2", "two", 1, 30, 1),
    reg("s3", "three", 5, 90, 2),
    "PLAN id=s1 start=100 len=60",
    "LOG id=s1 minutes=20",
    "PLAN id=s3 start=200 len=30",
    "LOG id=s3 minutes=30",
    "FILTER sort=priority order=asc",
    "FILTER sort=est order=desc",
    "FILTER sort=deadline order=asc",
    "FILTER sort=spent order=desc",
    "FILTER sort=id order=desc",
], "Every sort key in both deterministic directions.")

emit("08_func_filter_topk", "functional", [
    reg("k1", "low", 1, 10, 1),
    reg("k2", "high", 5, 20, 1),
    reg("k3", "mid", 3, 30, 1),
    "PLAN id=k2 start=100 len=20",
    "LOG id=k2 minutes=10",
    "FILTER sort=priority order=desc top=1",
    "FILTER sort=priority order=desc top=2",
    "FILTER priority=3",
    "FILTER status=planned top=5",
    "FILTER top=0",
], "Top-K truncation, priority filters and invalid top bounds.")

emit("09_func_rollback_chain", "functional", [
    reg("j1", "base", 2, 60, 2),
    reg("j2", "extra", 4, 30, 1),
    "PLAN id=j1 start=100 len=60",
    "LOG id=j1 minutes=30",
    "UPDATE id=j2 field=priority value=5",
    "REMOVE id=j1",
    "ROLLBACK n=1",
    "FILTER",
    "ROLLBACK n=2",
    "FILTER",
    "ROLLBACK n=9",
    "REGISTER id=j3 title=recover priority=1 est=15 deadline=3",
    "ROLLBACK n=1",
    "REPORT",
], "Chained snapshot restores, bounds and post-rollback recovery.")

emit("10_func_report_metrics", "functional", [
    reg("m1", "done", 5, 40, 1),
    reg("m2", "part", 3, 60, 2),
    reg("m3", "fresh", 3, 80, 3),
    "PLAN id=m1 start=0 len=40",
    "LOG id=m1 minutes=40",
    "PLAN id=m2 start=100 len=40",
    "LOG id=m2 minutes=20",
    "REPORT",
    "FILTER status=done",
], "Mixed statuses, even-count median and basis-point math.")

emit("11_edge_empty", "boundary", [
    "", "   ", "REPORT", "FILTER", "FILTER status=done", "REPORT", "EXIT",
], "Blank lines and empty-state reports/filters.")

emit("12_edge_thresholds", "boundary", [
    reg("e1", "min", 1, 1, 0),
    reg("e2", "max", 5, 1440, 3650),
    "PLAN id=e1 start=0 len=1",
    "PLAN id=e2 start=5257380 len=60",
    reg("e3", "late", 2, 10, 0),
    "PLAN id=e3 start=1430 len=10",
    "PLAN id=e3 start=1431 len=10",
    "LOG id=e1 minutes=1",
    "LOG id=e1 minutes=1",
    "REPORT",
], "Exact inclusive bounds for deadline, estimate and log.")

emit("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER id=z1 title=zero priority=0 est=0 deadline=0",
    reg("z2", "neg", 2, 10, 0),
    "UPDATE id=z2 field=priority value=-1",
    "UPDATE id=z2 field=est value=-5",
    "UPDATE id=z2 field=deadline value=-2",
    "LOG id=z2 minutes=0",
    "LOG id=z2 minutes=-3",
    "REGISTER id=z3 title=huge priority=999999999999 est=1 deadline=1",
    "REGISTER id=z4 title=lead priority=01 est=0060 deadline=000",
    "FILTER sort=id",
], "Zeros, negatives, oversized and zero-padded numbers.")

emit("14_edge_single_and_ties", "boundary", [
    reg("q1", "tie", 3, 30, 2),
    reg("q2", "tie", 3, 30, 2),
    reg("q3", "tie", 3, 30, 2),
    "LOG id=q3 minutes=10",
    "LOG id=q2 minutes=10",
    "FILTER sort=priority order=desc",
    "FILTER sort=spent order=desc",
    "FILTER sort=spent order=asc",
    "REPORT",
], "Stable ascending id tie-break under both orders.")

emit("15_cf_early_exits", "control_flow", [
    "REPORT",
    "EXIT trailing junk ignored",
    "REGISTER id=never title=unused priority=1 est=1 deadline=1",
], "EXIT short-circuits the loop regardless of trailing tokens.")

emit("16_cf_loop_continue_break", "control_flow", [
    reg("c1", "loop", 2, 40, 1),
    "",
    "LOG id=c1 minutes=10",
    "FILTER status=done",
    "FILTER status=planned",
    "FILTER",
    "REPORT",
    "",
    "REGISTER id=c1 title=dup priority=1 est=1 deadline=1",
    "PLAN id=c1 start=100 len=40",
    "LOG id=c1 minutes=30",
    "FILTER status=done",
    "REPORT",
], "Alternating guards, blank-line skips and status branches.")

emit("17_err_syntax_args", "error_handling", [
    "BOGUS",
    "REPORT extra",
    "REGISTER id=x1 title=broken priority=2 est=10",
    "REGISTER id=x2 title=bad priority=2 est=10 deadline=1 junk",
    "REGISTER id=x3 title=bad priority=2 est=10 deadline=1 deadline=2",
    "REGISTER id=x4 title=bad priority=2 est=10 deadline=",
    "FILTER status=bogus",
    "FILTER top=0",
    "FILTER sort=title",
    "FILTER order=sideways",
    "REGISTER id=x5 title=recover priority=2 est=10 deadline=1",
    "FILTER",
], "Syntax errors, repeated/empty fields and invalid filter options.")

emit("18_err_domain_recovery", "error_handling", [
    "PLAN id=ghost start=0 len=10",
    "LOG id=ghost minutes=5",
    "REMOVE id=ghost",
    "UPDATE id=ghost field=priority value=3",
    reg("g1", "guard", 3, 60, 2),
    "REGISTER id=g1 title=dupe priority=1 est=1 deadline=1",
    "PLAN id=g1 start=0 len=70",
    "PLAN id=g1 start=0 len=60",
    "LOG id=g1 minutes=61",
    "PLAN id=g1 start=0 len=10",
    reg("g2", "neighbor", 3, 30, 2),
    "PLAN id=g2 start=5 len=30",
    "ROLLBACK n=9",
    "REPORT",
], "Domain failures each followed by a valid recovery command.")

rng = random.Random(SEED)
active = []
lines = ["REPORT", ""]
for index in range(24):
    task_id = "s%02d" % index
    active.append(task_id)
    lines.append(reg(task_id, "task%s" % index, index % 5 + 1, 30 + index * 3, 30 + index % 7))
for step in range(540):
    task_id = "s%02d" % rng.randrange(24)
    mode = rng.randrange(6)
    if mode == 0:
        start = (int(task_id[1:]) % 5) * 1440 + (step % 40) * 30
        lines.append("PLAN id=%s start=%d len=20" % (task_id, start))
    elif mode == 1:
        lines.append("LOG id=%s minutes=%d" % (task_id, rng.randrange(1, 21)))
    elif mode == 2:
        lines.append("UPDATE id=%s field=priority value=%d" % (task_id, rng.randrange(1, 6)))
    elif mode == 3:
        lines.append("FILTER sort=id order=asc top=%d" % rng.randrange(1, 8))
    elif mode == 4:
        lines.append("FILTER sort=priority order=desc status=open")
    else:
        lines.append("REPORT")
lines.append("EXIT")
emit("19_stress_scale", "stress", lines, "600+ interleaved mutations, filters and reports.", 4000)

rng = random.Random(SEED + 1)
lines = []
for step in range(560):
    task_id = "a%02d" % rng.randrange(20)
    mode = rng.randrange(7)
    if mode == 0:
        lines.append(reg(task_id, "churn%s" % (step % 9), rng.randrange(1, 6), rng.randrange(5, 90), rng.randrange(0, 10)))
    elif mode == 1:
        lines.append("UPDATE id=%s field=priority value=%d" % (task_id, rng.randrange(1, 6)))
    elif mode == 2:
        lines.append("PLAN id=%s start=%d len=%d" % (task_id, rng.randrange(0, 3000), rng.randrange(1, 40)))
    elif mode == 3:
        lines.append("LOG id=%s minutes=%d" % (task_id, rng.randrange(1, 15)))
    elif mode == 4:
        lines.append("REMOVE id=%s" % task_id)
    elif mode == 5:
        lines.append("ROLLBACK n=%d" % rng.randrange(1, 4))
    else:
        lines.append("FILTER sort=spent order=desc top=5")
lines.append("REPORT")
lines.append("EXIT")
emit("20_stress_adversarial_churn", "stress", lines, "560 mixed churn cycles with rollbacks and queries.", 4000)

manifest = {
    "schema_version": "2.0",
    "task_id": "p137_timeplan",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES_LIST,
}
with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated", len(CASES_LIST), "cases")
