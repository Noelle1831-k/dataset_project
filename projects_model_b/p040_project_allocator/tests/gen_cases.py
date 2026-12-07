#!/usr/bin/env python3
"""Generate the deterministic 20-case conformance suite for Project Allocator."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
SPECS = []


def add(case_id, tag, description, lines, suffix=".in"):
    text = "\n".join(lines).rstrip() + "\n"
    (CASES / (case_id + suffix)).write_text(text, encoding="utf-8")
    SPECS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + suffix,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def basic_setup(budget=180, deadline=12):
    return [
        "INIT budget=%d deadline=%d" % (budget, deadline),
        "ROLE name=alice skill=5 rate=2",
        "ROLE name=bob skill=3 rate=1",
    ]


def make_small_tasks():
    return [
        "ASSIGN id=design role=alice effort=12 priority=4 dep=-",
        "ASSIGN id=build role=bob effort=9 priority=5 dep=-",
        "ASSIGN id=review role=alice effort=6 priority=3 dep=build",
        "ASSIGN id=deploy role=bob effort=4 priority=2 dep=review",
    ]


def case_01():
    lines = basic_setup()
    lines += ["ASSIGN id=audit role=bob effort=7 priority=3",
              "FILTER", "REPORT", "EXIT"]
    add("01_smoke_basic", "smoke", "Setup, assignment, filter and report smoke", lines)


def case_02():
    lines = basic_setup()
    lines += make_small_tasks()
    lines += ["ADVANCE ticks=2", "FILTER status=active", "REPORT", "EXIT"]
    add("02_smoke_workflow", "smoke", "Short allocation workflow with tick advance", lines)


def case_03():
    lines = ["ROLE name=alice skill=4 rate=2", "INIT budget=90 deadline=8"]
    lines += ["ROLE name=bob skill=1 rate=0", "ROLE name=carol skill=20 rate=100",
              "ROLE name=alice skill=3 rate=1", "ROLE name=zoe skill=0 rate=2",
              "ROLE name=bad-name skill=2 rate=2", "REPORT", "EXIT"]
    add("03_func_init_roles", "functional", "Init ordering and role validation branches", lines)


def case_04():
    lines = basic_setup()
    lines += ["ASSIGN id=z1 role=alice effort=1 priority=5 dep=-",
              "ASSIGN id=a2 role=bob effort=8 priority=5 dep=z1",
              "ASSIGN id=m3 role=alice effort=3 priority=1 dep=a2",
              "ASSIGN id=a2 role=alice effort=3 priority=1 dep=-",
              "ASSIGN id=x4 role=ghost effort=3 priority=1 dep=-",
              "ASSIGN id=x5 role=alice effort=3 priority=1 dep=missing",
              "FILTER sort=id", "EXIT"]
    add("04_func_assign", "functional", "Task insertion, duplicate IDs and dependency guards", lines)


def case_05():
    lines = basic_setup()
    lines += ["ASSIGN id=solo role=alice effort=7 priority=5 dep=-",
              "ADVANCE ticks=1", "FILTER id=solo", "ADVANCE ticks=1",
              "FILTER id=solo", "REPORT", "EXIT"]
    add("05_func_advance_completion", "functional", "Exact capacity completion boundary", lines)


def case_06():
    lines = basic_setup()
    lines += ["ASSIGN id=foundation role=alice effort=5 priority=5 dep=-",
              "ASSIGN id=walls role=bob effort=6 priority=4 dep=foundation",
              "ASSIGN id=roof role=alice effort=5 priority=3 dep=walls",
              "ADVANCE ticks=2", "FILTER sort=priority", "REPORT",
              "ADVANCE ticks=3", "FILTER status=done", "EXIT"]
    add("06_func_dependency", "functional", "Dependency unlock happens only on the next tick", lines)


def case_07():
    lines = basic_setup()
    lines += make_small_tasks()
    lines += ["ADVANCE ticks=3", "REPORT", "UNDO steps=2", "FILTER",
              "UNDO", "REPORT", "EXIT"]
    add("07_func_rollback", "functional", "Multi-step snapshot rollback and restore", lines)


def case_08():
    lines = basic_setup()
    lines += ["ASSIGN id=p5 role=alice effort=7 priority=5 dep=-",
              "ASSIGN id=a5 role=bob effort=2 priority=5 dep=-",
              "ASSIGN id=p3 role=alice effort=9 priority=3 dep=p5",
              "ASSIGN id=p1 role=bob effort=4 priority=1 dep=-",
              "ADVANCE ticks=2",
              "FILTER sort=priority",
              "FILTER status=blocked sort=id",
              "FILTER min_priority=4 effort_min=3 effort_max=8 sort=remaining",
              "FILTER sort=status",
              "EXIT"]
    add("08_func_filter_sort", "functional", "All filter predicates and four sort modes", lines)


def case_09():
    lines = ["INIT budget=40 deadline=3"]
    lines += ["ROLE name=fast skill=6 rate=3", "ROLE name=slow skill=2 rate=1"]
    lines += ["ASSIGN id=t1 role=fast effort=8 priority=4 dep=-",
              "ASSIGN id=t2 role=slow effort=4 priority=3 dep=-",
              "ADVANCE ticks=4", "REPORT", "FILTER status=late", "EXIT"]
    add("09_func_report_score", "functional", "Budget cap and late-deadline score rollup", lines)


def case_10():
    lines = basic_setup()
    lines += ["ASSIGN id=one role=alice effort=10 priority=5 dep=-",
              "ADVANCE ticks=1", "FILTER status=active", "UNDO steps=1",
              "ASSIGN id=two role=bob effort=2 priority=5 dep=-",
              "ADVANCE ticks=2", "REPORT", "FILTER sort=id", "EXIT"]
    add("10_func_cross_state", "functional", "Rollback followed by a divergent assignment path", lines)


def case_11():
    lines = ["", "   ", "FILTER", "REPORT", "UNDO", "INIT budget=1 deadline=1",
              "FILTER", "REPORT", "EXIT"]
    add("11_edge_empty", "boundary", "Empty registries and empty stdin lines", lines)


def case_12():
    lines = ["INIT budget=100 deadline=5",
             "ROLE name=a skill=5 rate=0", "ROLE name=b skill=1 rate=100"]
    lines += ["ASSIGN id=e0 role=b effort=1 priority=5 dep=-",
              "ASSIGN id=e1 role=a effort=5 priority=4 dep=-",
              "ADVANCE ticks=1", "FILTER effort_min=1 effort_max=1 sort=id",
              "FILTER min_priority=5", "ADVANCE ticks=4",
              "FILTER status=late", "REPORT", "EXIT"]
    add("12_edge_thresholds", "boundary", "Inclusive range edges, free rate and deadline equality", lines)


def case_13():
    lines = ["INIT budget=0 deadline=0", "INIT budget=-1 deadline=2",
             "INIT budget=1000000001 deadline=1", "INIT budget=1 deadline=2",
             "ROLE name=a skill=0 rate=0", "ROLE name=a skill=20 rate=100",
             "ROLE name=b skill=1 rate=0", "ROLE name=c skill=20 rate=101",
             "ASSIGN id=z role=b effort=0 priority=1 dep=-",
             "ASSIGN id=z role=b effort=1001 priority=1 dep=-",
             "ASSIGN id=zero role=b effort=1 priority=1 dep=-",
             "ASSIGN id=top role=b effort=1 priority=5 dep=-",
             "ADVANCE ticks=100", "FILTER", "REPORT", "EXIT"]
    add("13_edge_zero_neg_extremes", "boundary", "Zero, negative and maximum-boundary rejection", lines)


def case_14():
    lines = ["INIT budget=1000 deadline=20", "ROLE name=team skill=7 rate=2"]
    lines += ["ASSIGN id=tieB role=team effort=5 priority=3 dep=-",
              "ASSIGN id=tieA role=team effort=5 priority=3 dep=-",
              "ASSIGN id=tieC role=team effort=8 priority=4 dep=-",
              "ADVANCE ticks=1", "FILTER sort=priority",
              "FILTER sort=status", "REPORT", "EXIT"]
    add("14_edge_single_and_ties", "boundary", "Shared capacity, equal priorities and median edges", lines)


def case_15():
    lines = basic_setup()
    lines += ["ASSIGN id=first role=alice effort=1 priority=1 dep=-",
              "FILTER id=first", "QUIT", "REPORT", "EXIT"]
    add("15_cf_early_exits", "control_flow", "QUIT stops immediately and EOF exits cleanly", lines)


def case_16():
    lines = ["INIT budget=75 deadline=9", "ROLE name=r1 skill=1 rate=1",
             "ROLE name=r2 skill=3 rate=2", "ROLE name=r3 skill=10 rate=0"]
    lines += ["ASSIGN id=blocked role=r1 effort=5 priority=5 dep=source",
              "ASSIGN id=source role=r1 effort=2 priority=4 dep=-",
              "ASSIGN id=free role=r3 effort=7 priority=5 dep=-",
              "ASSIGN id=later role=r1 effort=4 priority=3 dep=source",
              "ADVANCE ticks=3", "FILTER status=blocked",
              "ASSIGN id=late role=r2 effort=1 priority=1 dep=-",
              "ADVANCE ticks=6", "FILTER status=active", "REPORT", "EXIT"]
    add("16_cf_loop_continue_break", "control_flow", "Capacity exhaustion, blocked guard and loop continuation", lines)


def case_17():
    lines = ["BOGUS", "INIT", "INIT budget=x deadline=2", "INIT budget=10 deadline=2 extra=1",
             "INIT budget=10 deadline=2 budget=20", "ROLE name=a",
             "ROLE name=bad! skill=1 rate=1", "ASSIGN id=t role=nobody effort=1 priority=1",
             "FILTER status=unknown", "FILTER effort_min=9 effort_max=2",
             "ADVANCE ticks=0", "UNDO steps=0", "REPORT now=1",
             "INIT budget=50 deadline=5", "ROLE name=a skill=2 rate=1",
             "ASSIGN id=t role=a effort=4 priority=2", "ADVANCE ticks=1",
             "FILTER", "REPORT", "EXIT"]
    add("17_err_syntax_args", "error_handling", "Malformed syntax/types followed by valid recovery", lines)


def case_18():
    lines = ["ROLE name=a skill=2 rate=1", "ASSIGN id=t role=a effort=3 priority=1",
             "ADVANCE ticks=1", "FILTER", "REPORT", "UNDO",
             "INIT budget=60 deadline=6", "ROLE name=a skill=2 rate=1",
             "ROLE name=a skill=3 rate=2", "ASSIGN id=t role=a effort=3 priority=1",
             "ASSIGN id=t role=a effort=3 priority=1", "ASSIGN id=u role=z effort=3 priority=1",
             "ASSIGN id=v role=a effort=3 priority=1 dep=v",
             "UNDO steps=50", "UNDO steps=2", "FILTER role=a",
             "REPORT", "ASSIGN id=u role=a effort=2 priority=5 dep=t",
             "UNDO steps=1", "REPORT", "EXIT"]
    add("18_err_domain_recovery", "error_handling", "Domain errors and rollback recovery without state loss", lines)


def case_19():
    lines = ["INIT budget=500000 deadline=120"]
    for i in range(12):
        lines.append("ROLE name=r%d skill=%d rate=%d" % (i, 1 + i % 12, i % 7))
    for i in range(80):
        lines.append("ASSIGN id=t%03d role=r%d effort=%d priority=%d dep=-" %
                     (i, i % 12, 5 + (i * 7) % 90, 1 + i % 5))
    counter = len(lines)
    cursor = 80
    while counter < 770:
        pick = RNG.randrange(10)
        if pick < 3:
            lines.append("ADVANCE ticks=%d" % (1 + RNG.randrange(4)))
        elif pick < 5:
            lines.append("FILTER status=%s sort=%s" % (
                RNG.choice(["all", "active", "blocked", "done", "late"]),
                RNG.choice(["priority", "id", "remaining", "status"])))
        elif pick < 7 and cursor < 180:
            lines.append("ASSIGN id=t%03d role=r%d effort=%d priority=%d dep=-" %
                         (cursor, cursor % 12, 1 + RNG.randrange(100),
                          1 + RNG.randrange(5)))
            cursor += 1
        elif pick < 9:
            lines.append("UNDO")
        else:
            lines.append("REPORT")
        counter += 1
    lines += ["REPORT", "EXIT"]
    add("19_stress_scale", "stress", "Large deterministic mixed workload of 700-plus commands", lines)


def case_20():
    lines = ["INIT budget=20000 deadline=45"]
    for i in range(8):
        lines.append("ROLE name=crew%d skill=%d rate=%d" %
                     (i, 2 + i % 7, i % 5))
    for i in range(30):
        dep = "-" if i < 5 else "w%02d" % (i - 5)
        lines.append("ASSIGN id=w%02d role=crew%d effort=%d priority=%d dep=%s" %
                     (i, i % 8, 2 + (i * 11) % 60, 1 + i % 5, dep))
    counter = len(lines)
    cursor = 30
    while counter < 620:
        pick = RNG.randrange(100)
        if pick < 30:
            lines.append("ADVANCE ticks=1")
        elif pick < 45:
            lines.append("FILTER status=%s sort=%s" % (
                RNG.choice(["active", "blocked", "done", "late"]),
                RNG.choice(["priority", "id", "remaining", "status"])))
        elif pick < 65 and cursor < 120:
            dep = "w%02d" % RNG.randrange(cursor) if cursor else "-"
            lines.append("ASSIGN id=w%02d role=crew%d effort=%d priority=%d dep=%s" %
                         (cursor, cursor % 8, 1 + RNG.randrange(30),
                          1 + RNG.randrange(5), dep))
            cursor += 1
        elif pick < 84:
            lines.append("UNDO steps=%d" % (1 + RNG.randrange(3)))
        elif pick < 94:
            lines.append("REPORT")
        else:
            lines.append("FILTER id=w%02d" % RNG.randrange(cursor))
        counter += 1
    lines += ["REPORT", "EXIT"]
    add("20_stress_adversarial_churn", "stress", "Interleaved create/advance/rollback/query churn", lines)


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    case_01(); case_02(); case_03(); case_04(); case_05()
    case_06(); case_07(); case_08(); case_09(); case_10()
    case_11(); case_12(); case_13(); case_14(); case_15()
    case_16(); case_17(); case_18(); case_19(); case_20()
    manifest = {"schema_version": "2.0", "task_id": "p040_project_allocator",
                "default_timeout_ms": 2000, "float_tol": None, "cases": SPECS}
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                        encoding="utf-8")
    print("generated %d cases" % len(SPECS))


if __name__ == "__main__":
    main()
