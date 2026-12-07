"""Generate deterministic SchedulePlanner protocol cases and manifest."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(ROOT, "tests", "cases")
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, description, lines):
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


def register(task_id, priority, effort, deadline, category):
    return "REGISTER id={} priority={} effort={} deadline={} category={}".format(
        task_id, priority, effort, deadline, category)


add("01_smoke_basic", "smoke", "Register one task and inspect the three read views.", [
    register("A1", 3, 45, 5, "work"), "FILTER", "REPORT",
    "LEADERBOARD k=2", "EXIT"])
add("02_smoke_workflow", "smoke", "Create, revise, delete, undo, and report.", [
    register("A2", 2, 20, 9, "home"),
    "UPDATE id=A2 priority=4 effort=50 deadline=3",
    register("B2", 5, 600, 1, "deep"),
    "FILTER category=home", "REMOVE id=A2", "REPORT",
    "ROLLBACK", "REPORT", "LEADERBOARD", "EXIT"])
add("03_func_register_scores", "functional", "Score formula across extreme field combinations.", [
    register("z9", 5, 600, 1, "deep"), register("a0", 1, 1, 30, "light"),
    register("m5", 3, 100, 15, "ops"), "REPORT",
    "FILTER sort=score order=desc", "LEADERBOARD k=3", "EXIT"])
add("04_func_update_score", "functional", "Updates replace fields and recompute scores.", [
    register("X", 1, 30, 20, "plan"),
    "UPDATE id=X priority=5 effort=120 deadline=2 category=urgent",
    "FILTER id=X", "UPDATE id=X effort=600", "FILTER id=X",
    "UPDATE id=X category=plan", "REPORT", "EXIT"])
add("05_func_remove_rollback", "functional", "Successful single and repeated rollback of deletes.", [
    register("R1", 2, 40, 10, "ops"), register("R2", 4, 80, 4, "ops"),
    "REMOVE id=R1", "FILTER", "ROLLBACK steps=1", "FILTER",
    "ROLLBACK steps=1", "FILTER", "REPORT", "EXIT"])
add("06_func_filter_sort", "functional", "Range predicates, descending sort, and truncation.", [
    register("f1", 3, 20, 18, "work"), register("f2", 2, 100, 9, "home"),
    register("f3", 5, 55, 2, "work"), register("f4", 1, 300, 25, "study"),
    "FILTER min_effort=20 max_effort=100 sort=deadline order=desc limit=2",
    "FILTER category=home sort=effort order=asc", "FILTER id=ZZ",
    "FILTER sort=priority order=asc", "EXIT"])
add("07_func_leaderboard_ties", "functional", "Equal scores resolve by ascending task id.", [
    register("k3", 3, 120, 10, "same"), register("k1", 3, 120, 10, "same"),
    register("k2", 4, 10, 2, "same"), "LEADERBOARD k=2",
    "LEADERBOARD k=20", "FILTER sort=score order=desc", "EXIT"])
add("08_func_report_stats", "functional", "Odd sample effort rollup and category winner.", [
    register("r1", 2, 10, 7, "work"), register("r2", 3, 20, 8, "home"),
    register("r3", 4, 30, 12, "work"), register("r4", 1, 40, 20, "study"),
    register("r5", 2, 100, 30, "work"), "REPORT", "EXIT"])
add("09_func_rollback_chain", "functional", "Multi-step undo, then a fresh mutation version.", [
    register("c1", 1, 10, 10, "a"), register("c2", 2, 20, 9, "b"),
    "UPDATE id=c1 priority=5", "REMOVE id=c2", "ROLLBACK steps=2",
    "FILTER", "REPORT", register("c3", 4, 60, 3, "c"),
    "REMOVE id=c3", "ROLLBACK", "FILTER", "EXIT"])
add("10_func_cross_command", "functional", "State crossed through every command family.", [
    register("q1", 5, 90, 3, "focus"), register("q2", 2, 15, 28, "admin"),
    "UPDATE id=q1 effort=200", "FILTER sort=score order=desc",
    "LEADERBOARD k=1", "REPORT", "REMOVE id=q2", "ROLLBACK steps=1",
    "FILTER category=admin", "UPDATE id=q1 deadline=20",
    "LEADERBOARD k=2", "EXIT"])
add("11_func_categories", "functional", "Top-category tie-break and category filters.", [
    register("t1", 1, 5, 5, "zeta"), register("t2", 2, 5, 5, "alpha"),
    register("t3", 3, 5, 5, "alpha"), register("t4", 4, 5, 5, "zeta"),
    "REPORT", "FILTER category=zeta sort=id", "FILTER category=alpha",
    "RM", "REPORT", "EXIT"])
add("12_func_range_ties", "functional", "Inclusive effort ranges and stable equal-key sorting.", [
    register("g4", 3, 50, 10, "mix"), register("g1", 3, 50, 20, "mix"),
    register("g3", 3, 50, 10, "mix"), register("g2", 2, 150, 5, "mix"),
    "FILTER min_effort=50 max_effort=50 sort=score order=desc",
    "FILTER min_deadline=10 max_deadline=10 sort=deadline order=asc",
    "FILTER max_effort=150 sort=effort order=desc", "EXIT"])
add("13_edge_empty", "boundary", "Read commands on an empty registry and failed undo.", [
    "", "   ", "FILTER", "LEADERBOARD k=1", "REPORT",
    "FILTER sort=score order=desc limit=1", "ROLLBACK steps=1", "EXIT"])
add("14_edge_thresholds", "boundary", "Exact inclusive boundaries and invalid undo depths.", [
    register("lo", 1, 1, 30, "edge"), register("hi", 5, 600, 1, "edge"),
    register("ur", 2, 2, 7, "edge"), register("nu", 3, 3, 8, "edge"),
    "FILTER priority=1", "FILTER min_effort=1 max_effort=1",
    "FILTER min_deadline=7 max_deadline=7", "LEADERBOARD k=20",
    "ROLLBACK steps=0", "ROLLBACK steps=101", "REPORT", "EXIT"])
add("15_edge_zero_negative", "boundary", "Zero/negative extremes rejected before recovery.", [
    register("bad", 0, -5, 0, "x"), register("bad", 6, 601, 31, "x"),
    "FILTER min_effort=-1", "LEADERBOARD k=-1", "FILTER limit=0",
    register("ok", 1, 1, 30, "x"), "UPDATE id=ok priority=0",
    "FILTER id=ok", "REPORT", "EXIT"])
add("16_edge_single_ties", "boundary", "Single record, tie ranking, and even median.", [
    register("only", 3, 45, 5, "one"), "FILTER", "LEADERBOARD k=1",
    "REPORT", register("aa", 2, 20, 10, "pair"),
    register("bb", 2, 20, 10, "pair"), "LEADERBOARD k=2", "REPORT", "EXIT"])
add("17_cf_early_exits", "control_flow", "Exit guard, recovery, and QUIT termination.", [
    "REPORT", "EXIT now", "REPORT", "REGISTER nope", "FILTER", "QUIT now",
    "REPORT", "EXIT", "REPORT"])
add("18_cf_continue", "control_flow", "Alternating failures and successes continue the loop.", [
    "BOGUS x=1", register("v1", 2, 30, 8, "work"), "UPDATE id=v1",
    "UPDATE id=v1 priority=5 effort=90", "FILTER limit=1",
    "FILTER sort=invalid", "ROLLBACK steps=99", "LEADERBOARD k=2",
    register("v2", 1, 10, 20, "home"), "REPORT", "QUIT"])
add("19_err_syntax_args", "error_handling", "Syntax, arity, type, duplicate, and conflict paths.", [
    "REGISTER", "REGISTER id=s1 priority=3 effort=30",
    "REGISTER id=s1 priority=3 effort=30 deadline=5 category=work extra=x",
    "REGISTER id=s1 id=s2 priority=2 effort=1 deadline=1 category=a",
    "register id=s3 priority=2 effort=1 deadline=1 category=a", "HELLO x",
    "REGISTER id=s1 priority=x effort=30 deadline=5 category=work",
    "REGISTER id=s! priority=2 effort=1 deadline=1 category=a",
    "FILTER sort=banana", "REPORT extra=1", "UPDATE id=s1", "REMOVE id=s1",
    register("s1", 2, 30, 5, "work"), register("s1", 3, 10, 2, "work"),
    "FILTER id=s1", "QUIT"])
add("20_err_domain_recovery", "error_handling", "Domain bounds, missing ids, and undo depth recovery.", [
    register("d1", 1, 1, 30, "ok"), register("d2", 9, 10, 10, "ok"),
    "UPDATE id=d2 priority=6", "UPDATE id=missing effort=50",
    "REMOVE id=missing", "ROLLBACK steps=999", "ROLLBACK steps=-1",
    "ROLLBACK steps=abc", "FILTER min_deadline=-2",
    register("d3", 5, 600, 1, "ok"), "REPORT", "LEADERBOARD k=3", "EXIT"])


def scale_case():
    lines = []
    ids = []
    categories = ["work", "home", "study", "ops", "health"]
    for index in range(320):
        task_id = "s{:03d}".format(index)
        ids.append(task_id)
        lines.append(register(task_id, RNG.randint(1, 5), RNG.randint(1, 600),
                              RNG.randint(1, 30), RNG.choice(categories)))
    for _ in range(80):
        task_id = RNG.choice(ids)
        lines.append("UPDATE id={} priority={} effort={} deadline={}".format(
            task_id, RNG.randint(1, 5), RNG.randint(1, 600), RNG.randint(1, 30)))
    for _ in range(40):
        lines.append("REMOVE id={}".format(RNG.choice(ids)))
    for _ in range(50):
        mode = RNG.randint(0, 2)
        if mode == 0:
            lines.append("FILTER priority={} sort=score order=desc limit={}".format(
                RNG.randint(1, 5), RNG.randint(1, 20)))
        elif mode == 1:
            lines.append("FILTER category={} sort=effort order=asc".format(
                RNG.choice(categories)))
        else:
            low = RNG.randint(1, 300)
            lines.append("FILTER min_effort={} max_effort={} sort=deadline".format(
                low, low + RNG.randint(0, 300)))
    for _ in range(30):
        lines.append("LEADERBOARD k={}".format(RNG.randint(1, 20)))
    for _ in range(20):
        lines.append("REPORT")
    for _ in range(20):
        lines.append("ROLLBACK steps={}".format(RNG.randint(1, 4)))
    lines.append("EXIT")
    return lines


add("21_stress_scale", "stress", "560 generated mutations and queries over 320 tasks.", scale_case())


def churn_case():
    lines = []
    live = []
    categories = ["a", "b", "c"]
    for cycle in range(10):
        for slot in range(2):
            task_id = "c{}_{}".format(cycle, slot)
            live.append(task_id)
            lines.append(register(task_id, RNG.randint(1, 5), RNG.randint(1, 600),
                                  RNG.randint(1, 30), RNG.choice(categories)))
        for _ in range(3):
            if live:
                lines.append("UPDATE id={} priority={} effort={}".format(
                    RNG.choice(live), RNG.randint(1, 5), RNG.randint(1, 600)))
        for _ in range(2):
            if live:
                victim = RNG.choice(live)
                lines.append("REMOVE id={}".format(victim))
                live.remove(victim)
        lines.append("ROLLBACK steps={}".format(RNG.randint(1, 2)))
        lines.append("FILTER sort=score order=desc limit=5")
        lines.append("LEADERBOARD k={}".format(RNG.randint(1, 8)))
        lines.append("REPORT")
        lines.append("FILTER min_deadline=1 max_deadline=7 category=a")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


add("22_stress_adversarial_churn", "stress", "Interleaved CRUD, rollback, and query churn cycles.", churn_case())

os.makedirs(CASES_DIR, exist_ok=True)
manifest_cases = []
for case in CASES:
    path = os.path.join(CASES_DIR, case["id"] + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(case["lines"]) + "\n")
    manifest_cases.append({key: value for key, value in case.items() if key != "lines"})

manifest = {
    "schema_version": "2.0",
    "task_id": "p185_scheduleplanner",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
with open(os.path.join(ROOT, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated {} cases".format(len(CASES)))
