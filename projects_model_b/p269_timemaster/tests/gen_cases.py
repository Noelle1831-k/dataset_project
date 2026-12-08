#!/usr/bin/env python3
"""Generate deterministic TimeMaster protocol cases and the case manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def case(cid, tag, description, body):
    """Register one case while normalizing its terminal newline."""
    return {"id": cid, "tag": tag, "description": description,
            "body": body.strip("\n") + "\n"}


def make_cases():
    """Build twenty hand-shaped and randomized protocol scenarios."""
    items = []
    items.append(case("01_smoke_basic", "smoke", "Initialize, add, progress, filter, report.",
        """
INIT budget=480
ADD id=T1 duration=90 priority=5 deadline=300 name=deepwork
ADD id=T2 duration=60 priority=7 deadline=120 name=email
PROGRESS id=T1 delta=30
FILTER top=5
REPORT
EXIT
""" ))
    items.append(case("02_smoke_workflow", "smoke", "Mixed workflow with restore and done task.",
        """
INIT budget=600
ADD id=A duration=120 priority=6 deadline=240 name=plan
ADD id=B duration=60 priority=9 deadline=60 name=urgent
PROGRESS id=B delta=20
REMOVE id=A
ADD id=C duration=45 priority=4 name=review
ROLLBACK steps=2
PROGRESS id=A delta=130
FILTER sort=score top=10
REPORT
EXIT
""" ))
    items.append(case("03_func_add_progress_remove", "functional", "Lifecycle paths and a rollback restore.",
        """
INIT budget=300
ADD id=A duration=50 priority=5 deadline=100 name=alpha
ADD id=B duration=30 priority=9 deadline=500 name=beta
PROGRESS id=A delta=20
PROGRESS id=B delta=30
REMOVE id=A
ADD id=C duration=10 priority=1 deadline=0
REMOVE id=C
ROLLBACK steps=1
FILTER top=10
REPORT
EXIT
""" ))
    items.append(case("04_func_filter_predicates", "functional", "Status and minimum-priority predicates.",
        """
INIT budget=500
ADD id=P1 duration=20 priority=3 deadline=200
ADD id=A1 duration=30 priority=7 deadline=100
PROGRESS id=A1 delta=10
ADD id=D1 duration=20 priority=9 deadline=50
PROGRESS id=D1 delta=20
FILTER status=pending
FILTER status=active
FILTER status=done
FILTER min_priority=7
FILTER status=pending min_priority=5
REPORT
EXIT
""" ))
    items.append(case("05_func_filter_sorts", "functional", "All four sort modes with multi-key ties.",
        """
INIT budget=600
ADD id=A duration=60 priority=5 deadline=120
ADD id=B duration=60 priority=5 deadline=120
ADD id=C duration=60 priority=9 deadline=0
ADD id=D duration=60 priority=9 deadline=50
ADD id=E duration=60 priority=5 deadline=120
PROGRESS id=A delta=30
PROGRESS id=B delta=60
PROGRESS id=C delta=10
FILTER sort=id top=10
FILTER sort=deadline top=10
FILTER sort=priority top=10
FILTER sort=score top=3
EXIT
""" ))
    items.append(case("06_func_rollback_chain", "functional", "Rollback ordering, restoration, and range errors.",
        """
INIT budget=700
ADD id=A duration=100 priority=5
ADD id=B duration=50 priority=8
PROGRESS id=A delta=25
REMOVE id=B
ADD id=C duration=75 priority=6
ROLLBACK steps=2
FILTER top=10
ROLLBACK steps=2
PROGRESS id=A delta=10
ROLLBACK steps=1
ROLLBACK steps=3
ROLLBACK steps=1
REPORT
EXIT
""" ))
    items.append(case("07_func_capacity_policy", "functional", "Planned and used budget boundaries.",
        """
INIT budget=100
ADD id=A duration=60 priority=5
ADD id=B duration=40 priority=6
ADD id=C duration=1 priority=9
PROGRESS id=A delta=40
PROGRESS id=B delta=61
PROGRESS id=A delta=20
PROGRESS id=A delta=40
PROGRESS id=B delta=1
ROLLBACK steps=1
PROGRESS id=B delta=60
REPORT
EXIT
""" ))
    items.append(case("08_func_report_metrics", "functional", "Even median, p90, average, and score cap.",
        """
INIT budget=1000
ADD id=T1 duration=100 priority=1 deadline=0
ADD id=T2 duration=80 priority=9 deadline=50
ADD id=T3 duration=60 priority=5 deadline=500
ADD id=T4 duration=40 priority=3 deadline=100
ADD id=T5 duration=20 priority=7 deadline=0
PROGRESS id=T1 delta=25
PROGRESS id=T2 delta=80
PROGRESS id=T3 delta=30
PROGRESS id=T4 delta=40
REPORT
PROGRESS id=T5 delta=10
REPORT
EXIT
""" ))
    items.append(case("09_func_progress_overrun", "functional", "Effort overshoot, score saturation, and done guard.",
        """
INIT budget=500
ADD id=A duration=10 priority=5
PROGRESS id=A delta=3
PROGRESS id=A delta=9
PROGRESS id=A delta=1
FILTER sort=score top=10
REPORT
EXIT
""" ))
    items.append(case("10_func_cross_command", "functional", "Init reset followed by fresh state.",
        """
INIT budget=100
ADD id=OLD duration=20 priority=4
PROGRESS id=OLD delta=5
REPORT
INIT budget=50
REPORT
ADD id=NEW duration=12 priority=8 deadline=25
FILTER top=10
REPORT
EXIT
""" ))
    items.append(case("11_edge_empty", "boundary", "Empty registry, default filter, and empty rollback.",
        """
INIT budget=10
REPORT
FILTER
ROLLBACK steps=1
FILTER status=done
EXIT
""" ))
    items.append(case("12_edge_thresholds", "boundary", "Exact capacity, priority, deadline, and top sweeps.",
        """
INIT budget=16
ADD id=T1 duration=8 priority=1 deadline=10000
ADD id=T2 duration=8 priority=9 deadline=0
FILTER min_priority=1 top=1
FILTER min_priority=9 top=2
PROGRESS id=T1 delta=7
PROGRESS id=T1 delta=1
PROGRESS id=T2 delta=8
PROGRESS id=T2 delta=0
FILTER top=1000
REPORT
ROLLBACK steps=200
EXIT
""" ))
    items.append(case("13_edge_zero_neg_extremes", "boundary", "Zero, negative, huge, and maximal scalar inputs.",
        """
INIT budget=1
ADD id=Z duration=1 priority=9 deadline=0 name=x
ADD id=Y duration=0 priority=1
ADD id=1bad duration=1 priority=1
ADD id=TOOLONGIDENTIFIER duration=1 priority=1
PROGRESS id=Z delta=600
PROGRESS id=Z delta=1
PROGRESS id=Z delta=-1
INIT budget=0
INIT budget=10000
ADD id=N duration=600 priority=9 deadline=10000
ADD id=M duration=600 priority=1
PROGRESS id=N delta=600
FILTER min_priority=-1
FILTER min_priority=9 top=1000
REPORT
EXIT
""" ))
    items.append(case("14_edge_single_and_ties", "boundary", "Single top selection and equal-key ordering.",
        """
INIT budget=400
ADD id=A duration=100 priority=5 deadline=100
ADD id=B duration=100 priority=5 deadline=100
ADD id=C duration=100 priority=5 deadline=0
ADD id=D duration=100 priority=9 deadline=100
PROGRESS id=A delta=50
PROGRESS id=B delta=50
PROGRESS id=C delta=50
FILTER sort=score top=10
FILTER sort=id top=10
FILTER sort=deadline top=1
FILTER top=1
EXIT
""" ))
    items.append(case("15_cf_early_exits", "control_flow", "Argument guard, explicit quit, and ignored trailing lines.",
        """
INIT budget=50
ADD id=A duration=10 priority=1
EXIT extra=1
QUIT
ADD id=B duration=10 priority=1
REPORT
""" ))
    lines = ["INIT budget=1000"]
    for index in range(8):
        lines.append("ADD id=L%d duration=%d priority=%d deadline=%d" % (
            index, 10 + index, index % 9 + 1, index * 10))
    lines.append("PROGRESS id=L0 delta=5")
    for index in range(8):
        lines.append("FILTER status=pending top=%d" % (index + 1))
        if index % 2 == 0:
            lines.append("FILTER status=done min_priority=%d" % (index % 10))
    lines.append("PROGRESS id=L1 delta=11")
    lines.append("FILTER sort=deadline top=4")
    lines.append("REPORT")
    items.append(case("16_cf_loop_continue_break", "control_flow",
                      "Repeated predicate branches and alternating guards.", "\n".join(lines) + "\nEXIT"))
    items.append(case("17_err_syntax_args", "error_handling", "Syntax, type, duplicate-key, and arity errors then recovery.",
        """
BADCOMMAND
add id=x duration=1 priority=1
ADD id=T1 duration=abc priority=5
ADD id=T1 duration=10 priority=5 junk=1
ADD id=T1 duration=10 duration=20 priority=5
REPORT extra=1
INIT budget=10 budget=20
PROGRESS id=T1 delta=2
INIT budget=100
ADD id=T1 duration=10 priority=5
PROGRESS id=T1 delta=2
FILTER top=2
EXIT
""" ))
    items.append(case("18_err_domain_recovery", "error_handling", "Duplicate, capacity, missing, state, and replay errors.",
        """
INIT budget=100
ADD id=A duration=50 priority=5
ADD id=A duration=10 priority=1
ADD id=B duration=51 priority=9
PROGRESS id=MISSING delta=2
PROGRESS id=A delta=0
ADD id=C duration=10 priority=4
REMOVE id=C
ADD id=C duration=10 priority=4
ADD id=D duration=20 priority=7
PROGRESS id=D delta=1
REMOVE id=D
REMOVE id=NOPE
ROLLBACK steps=200
REPORT
FILTER top=2
ROLLBACK steps=1
REPORT
EXIT
""" ))
    lines = ["INIT budget=10000"]
    for index in range(500):
        duration = RNG.randint(1, 12)
        priority = RNG.randint(1, 9)
        deadline = RNG.choice([0, RNG.randint(1, 1000)])
        lines.append("ADD id=K%03d duration=%d priority=%d deadline=%d" % (
            index, duration, priority, deadline))
    for index in range(250):
        lines.append("PROGRESS id=K%03d delta=%d" % (index, RNG.randint(1, 12)))
    for index in range(12):
        lines.append("FILTER status=%s sort=%s top=20" % (
            ["pending", "active", "done"][index % 3],
            ["score", "deadline", "priority", "id"][index % 4]))
    lines.append("REPORT")
    lines.append("EXIT")
    items.append(case("19_stress_scale", "stress", "Seven-hundred-plus mutation and query operations.", "\n".join(lines) + "\n"))
    lines = ["INIT budget=9000"]
    for index in range(320):
        lines.append("ADD id=CH%03d duration=%d priority=%d deadline=%d" % (
            index, index % 8 + 2, index % 9 + 1, index % 300))
        if index % 2 == 0:
            lines.append("PROGRESS id=CH%03d delta=1" % index)
        if index % 4 == 0:
            lines.append("ROLLBACK steps=1")
        if index % 7 == 0:
            lines.append("REMOVE id=CH%03d" % index)
        if index % 9 == 0:
            lines.append("FILTER status=pending sort=score top=5")
        if index % 15 == 0:
            lines.append("REPORT")
    lines.append("EXIT")
    items.append(case("20_stress_adversarial_churn", "stress", "Interleaved creation, progress, removal, rollback, queries.", "\n".join(lines) + "\n"))
    return items


def main():
    """Write all .in files and the deterministic manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    items = make_cases()
    manifest = {
        "schema_version": "2.0", "task_id": "p269_timemaster",
        "default_timeout_ms": 2000, "float_tol": None, "cases": [],
    }
    for item in items:
        source = CASES / (item["id"] + ".in")
        source.write_text(item["body"], encoding="utf-8")
        manifest["cases"].append({
            "id": item["id"], "tag": item["tag"],
            "in_file": "cases/" + item["id"] + ".in",
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 4000 if item["tag"] == "stress" else 2000,
            "description": item["description"],
        })
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(items))


if __name__ == "__main__":
    main()
