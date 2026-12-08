#!/usr/bin/env python3
"""Generate deterministic protocol cases (seed 7777) and tests/manifest.json."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def add(tid, prio, est, due, title=None):
    return "ADD id=%s title=%s prio=%d est=%d due=%d" % (
        tid, title or tid.capitalize(), prio, est, due)


def case_01():
    return [add("alpha", 5, 10, 50, "Kickoff"), add("beta", 8, 20, 120, "Build"),
            "INSPECT id=alpha", "FILTER", "REPORT", "EXIT"]


def case_02():
    return [add("plan", 4, 6, 20, "Plan"), add("dev", 9, 30, 80, "Dev"),
            "MOVE id=plan to=DOING", "MOVE id=dev to=DOING", "MOVE id=plan to=DONE",
            "FILTER status=DONE", "LEADERBOARD k=2", "REPORT", "TICK n=100",
            "REPORT", "EXIT"]


def case_03():
    lines = [add("a1", 1, 2, 3), add("a2", 4, 8, 30), add("a3", 6, 5, 12)]
    lines += ["INSPECT id=a1", "INSPECT id=a2", "INSPECT id=a3",
              add("a1", 2, 3, 4), "INSPECT id=a1", "FILTER", "EXIT"]
    return lines


def case_04():
    return [add("u1", 3, 9, 44, "Draft"), "UPDATE id=u1 prio=7",
            "UPDATE id=u1 est=2", "UPDATE id=u1 due=9", "UPDATE id=u1 title=Final",
            "UPDATE id=u1", "UPDATE id=u1 extra=1", "UPDATE id=missing prio=2",
            "UPDATE id=u1 prio=11", "INSPECT id=u1", "REPORT", "EXIT"]


def case_05():
    return [add("m1", 5, 5, 10), "MOVE id=m1 to=DONE", "MOVE id=m1 to=BLOCKED",
            "MOVE id=m1 to=DOING", "MOVE id=m1 to=DOING", "MOVE id=m1 to=TODO",
            "MOVE id=m1 to=DOING", "MOVE id=m1 to=DONE", "MOVE id=m1 to=TODO",
            "MOVE id=m1 to=BLOCKED", "MOVE id=m1 to=DOING", "MOVE id=m1 to=BLOCKED",
            "MOVE id=m1 to=TODO", "MOVE id=ghost to=TODO", "MOVE id=m1 to=NOPE",
            "INSPECT id=m1", "EXIT"]


def case_06():
    return [add("r1", 2, 4, 20), add("r2", 9, 12, 90),
            "REMOVE id=r1", "REMOVE id=r1", "INSPECT id=r1",
            "FILTER", "REMOVE id=r2", "REPORT",
            add("r1", 8, 3, 7, "Rebuild"), "FILTER", "REPORT", "EXIT"]


def case_07():
    lines = [add("f1", 1, 5, 15), add("f2", 9, 5, 150), add("f3", 5, 5, 500),
             add("f4", 5, 5, 50)]
    lines += ["MOVE id=f2 to=DOING", "MOVE id=f3 to=BLOCKED",
              "FILTER status=DOING", "FILTER prio_min=5", "FILTER due_max=50",
              "FILTER status=TODO prio_min=5 due_max=15",
              "FILTER status=DONE", "FILTER prio_min=10", "FILTER status=BAD",
              "EXIT"]
    return lines


def case_08():
    return [add("tie_b", 6, 10, 100, "TieB"), add("low_due", 7, 10, 0, "LowDue"),
            add("hi_prio", 7, 10, 200, "HiPrio"), add("tie_a", 6, 10, 100, "TieA"),
            "LEADERBOARD k=4", "LEADERBOARD k=2", "LEADERBOARD k=100",
            "FILTER", "LEADERBOARD k=0", "EXIT"]


def case_09():
    return [add("j1", 3, 3, 30), add("j2", 6, 6, 60),
            "UPDATE id=j1 prio=9", "MOVE id=j2 to=DOING", "REMOVE id=j1",
            "REPORT", "ROLLBACK n=2", "REPORT", "ROLLBACK n=10", "REPORT",
            "ROLLBACK n=1", "INSPECT id=j1", "EXIT"]


def case_10():
    return [add("n1", 0, 1, 10000, "Ghost"), add("n2", 10, 100, 0, "Hero"),
            add("n3", 0, 1, 9999, "Faded"), add("n4", 2, 5, 37, "Mid"),
            "MOVE id=n1 to=BLOCKED", "MOVE id=n3 to=BLOCKED",
            "REPORT", "LEADERBOARD k=4", "TICK n=5000", "REPORT", "EXIT"]


def case_11():
    return ["FILTER", "REPORT", "LEADERBOARD k=1", "REMOVE id=none",
            "ROLLBACK n=1", "INSPECT id=none", "MOVE id=none to=TODO",
            "UPDATE id=none prio=1", "EXIT", "ADD id=late title=Late prio=1 est=1 due=1"]


def case_12():
    return [add("minv", 0, 1, 0), add("maxv", 10, 100, 10000),
            "REPORT", "FILTER prio_min=0", "FILTER due_max=0",
            add("over", 11, 5, 20), add("under", 3, 0, 20),
            add("duebig", 3, 5, 10001), "TICK n=1", "TICK n=1000",
            "TICK n=0", "REPORT", "INSPECT id=minv", "EXIT"]


def case_13():
    return [add("neg1", 1, 1, 10000), "MOVE id=neg1 to=BLOCKED",
            add("z1", 0, 1, 0), "TICK n=0",
            "ADD id=nx title=Nx prio=-1 est=5 due=5",
            "ADD id=nx title=Nx prio=5 est=-5 due=5",
            "UPDATE id=neg1 prio=-2", "LEADERBOARD k=100",
            "REPORT", "ROLLBACK n=1000", "REPORT", "EXIT"]


def case_14():
    return [add("solo", 5, 5, 5), "LEADERBOARD k=1", "LEADERBOARD k=99",
            add("dup1", 4, 10, 40), add("dup2", 4, 10, 40), add("dup3", 4, 10, 40),
            "MOVE id=dup2 to=DOING", "MOVE id=dup3 to=BLOCKED",
            "FILTER", "REPORT", "INSPECT id=solo", "EXIT"]


def case_15():
    return ["", "   ", add("e1", 2, 2, 2), "", "TICK n=1",
            "EXIT", "ADD id=ignored title=Ignored prio=1 est=1 due=1",
            "REPORT", "FROBNICATE"]


def case_16():
    lines = [add("c1", 3, 4, 10), add("c2", 3, 4, 100), add("c3", 7, 4, 400),
             add("c4", 7, 4, 40)]
    lines += ["FILTER prio_min=3 due_max=100", "MOVE id=c1 to=DOING",
              "MOVE id=c2 to=DOING", "MOVE id=c3 to=BLOCKED",
              "FILTER status=DOING prio_min=3 due_max=50",
              "FILTER status=BLOCKED", "FILTER due_max=0",
              "LEADERBOARD k=1", "TICK n=41", "FILTER due_max=40", "EXIT"]
    return lines


def case_17():
    return ["ADD id=x title=Y prio=5 est=5 due=5 extra=1",
            "ADD id=x title=Y prio=5 est=5",
            "ADD id=x title=Y prio=5 est=5 due",
            "ADD id=x title=Y prio=5 est=5 due=5 due=6",
            "ADD id= title=Y prio=5 est=5 due=5",
            "FROBNICATE id=a",
            "ADD id=ok title=Fine prio=1 est=1 due=1",
            "UPDATE id=ok prio=1 prio=2", "REPORT", "EXIT"]


def case_18():
    return [add("d1", 5, 5, 50), "MOVE id=d1 to=TODO", "MOVE id=d1 to=DONE",
            "MOVE id=d1 to=PLAN", "MOVE id=d1 to=DOING", "MOVE id=d1 to=DONE",
            "UPDATE id=d1 prio=abc", "UPDATE id=d1 due=-4",
            "ADD id=d1 title=Dup prio=2 est=2 due=2",
            "REMOVE id=d1", add("d1", 3, 3, 30, "Fresh"),
            "INSPECT id=d1", "REPORT", "EXIT"]


def case_19():
    lines = []
    for i in range(10):
        lines.append(add("s%02d" % i, RNG.randrange(0, 11), RNG.randrange(1, 101),
                         RNG.randrange(0, 300)))
    for i in range(520):
        pick = RNG.randrange(10)
        if pick < 3:
            lines.append(add("n%03d" % RNG.randrange(0, 130),
                             RNG.randrange(0, 11), RNG.randrange(1, 101),
                             RNG.randrange(0, 1000)))
        elif pick < 5:
            lines.append("UPDATE id=s%02d prio=%d" % (RNG.randrange(0, 10),
                                                     RNG.randrange(0, 11)))
        elif pick < 6:
            lines.append("MOVE id=s%02d to=%s" % (
                RNG.randrange(0, 10),
                RNG.choice(["TODO", "DOING", "DONE", "BLOCKED"])))
        elif pick < 8:
            lines.append("FILTER prio_min=%d due_max=%d" % (
                RNG.randrange(0, 11), RNG.randrange(0, 1000)))
        elif pick < 9:
            lines.append("TICK n=%d" % RNG.randrange(1, 6))
        else:
            lines.append("LEADERBOARD k=%d" % RNG.randrange(1, 12))
    lines += ["REPORT", "TICK n=500", "REPORT", "FILTER status=DONE", "EXIT"]
    return lines


def case_20():
    lines = []
    for cycle in range(40):
        base = add("cy%02d" % cycle, RNG.randrange(0, 11), RNG.randrange(1, 50),
                   RNG.randrange(0, 400))
        lines.append(base)
        lines.append(add("cx%02d" % cycle, RNG.randrange(0, 11), RNG.randrange(1, 50),
                         RNG.randrange(0, 400)))
        lines.append("MOVE id=cy%02d to=DOING" % cycle)
        lines.append("UPDATE id=cx%02d est=%d" % (cycle, RNG.randrange(1, 101)))
        if cycle % 3 == 0:
            lines.append("MOVE id=cy%02d to=DONE" % cycle)
        if cycle % 4 == 0:
            lines.append("REMOVE id=cx%02d" % cycle)
        if cycle % 5 == 0:
            lines.append("ROLLBACK n=%d" % RNG.randrange(1, 4))
        if cycle % 7 == 0:
            lines.append("LEADERBOARD k=%d" % RNG.randrange(1, 20))
            lines.append("REPORT")
    lines += ["FILTER", "REPORT", "ROLLBACK n=999", "REPORT", "EXIT"]
    return lines


CASES_SPEC = [
    ("01_smoke_basic", "smoke", case_01, "basic add/inspect/filter/report"),
    ("02_smoke_workflow", "smoke", case_02, "add-move-done tick workflow"),
    ("03_func_add_inspect", "functional", case_03, "add and inspect plus duplicate add"),
    ("04_func_update_paths", "functional", case_04, "update every field and rev tracking"),
    ("05_func_move_graph", "functional", case_05, "workflow transition matrix and rejects"),
    ("06_func_remove_recovery", "functional", case_06, "remove, missing lookup, re-add"),
    ("07_func_filter_combo", "functional", case_07, "combined filter predicates"),
    ("08_func_leaderboard_ties", "functional", case_08, "ranking tie-breaks and k bounds"),
    ("09_func_rollback_chain", "functional", case_09, "multi-snapshot rollback chain"),
    ("10_func_report_math", "functional", case_10, "negative scores and even median"),
    ("11_edge_empty", "boundary", case_11, "empty state queries and EXIT early"),
    ("12_edge_thresholds", "boundary", case_12, "inclusive/exclusive field bounds"),
    ("13_edge_zero_neg_extremes", "boundary", case_13, "zero/negative extremes and big rollback"),
    ("14_edge_single_and_ties", "boundary", case_14, "single task and duplicate rank keys"),
    ("15_cf_early_exits", "control_flow", case_15, "blank lines and EXIT short-circuit"),
    ("16_cf_loop_continue_break", "control_flow", case_16, "predicate continue and tick break"),
    ("17_err_syntax_args", "error_handling", case_17, "syntax and argument errors with recovery"),
    ("18_err_domain_recovery", "error_handling", case_18, "domain errors then valid recovery"),
    ("19_stress_scale", "stress", case_19, "535+ deterministic command scale run"),
    ("20_stress_adversarial_churn", "stress", case_20, "interleaved create/update/remove/rollback"),
]


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    entries = []
    for cid, tag, builder, desc in CASES_SPEC:
        lines = builder()
        body = "\n".join(lines)
        if not body.endswith("\n"):
            body += "\n"
        (CASES / (cid + ".in")).write_text(body)
        assert 1 <= len(lines) <= 900, cid
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {"schema_version": "2.0", "task_id": "p217_project_planner_lite",
                "default_timeout_ms": 2000, "float_tol": None, "cases": entries}
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
