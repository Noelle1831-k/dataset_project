#!/usr/bin/env python3
"""Generate deterministic ScheduleFlex protocol cases and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
SEED = 7777


def register(task_id, name, prio, dur, deadline):
    return f"REGISTER id={task_id} name={name} prio={prio} dur={dur} deadline={deadline}"


def schedule(task_id, start):
    return f"SCHEDULE id={task_id} start={start}"


def update(task_id, field, value):
    return f"UPDATE id={task_id} field={field} value={value}"


def filter_line(*parts):
    return "FILTER" + (" " + " ".join(parts) if parts else "")


def functional_cases():
    cases = []
    cases.append(("03_func_register_update", "functional", [
        register("t1", "draft", 40, 50, 300),
        register("t2", "review", 70, 25, 240),
        update("t1", "prio", 90),
        update("t2", "name", "audit"),
        update("t1", "dur", 80),
        update("t1", "deadline", 500),
        register("t3", "publish", 20, 15, 120),
        filter_line("sort=id"),
        "REPORT",
    ]))
    cases.append(("04_func_remove", "functional", [
        register("keep", "alpha", 55, 40, 700),
        register("drop", "beta", 35, 25, 400),
        register("keep", "dup", 10, 10, 20),
        "REMOVE id=drop",
        "REMOVE id=drop",
        filter_line("sort=id"),
        "REPORT",
    ]))
    cases.append(("05_func_window", "functional", [
        register("a", "long", 60, 100, 500),
        schedule("a", 100),
        "WINDOW begin=70 end=500",
        "WINDOW begin=250 end=500",
        "ROLLBACK steps=1",
        filter_line("id=a"),
        "WINDOW begin=300 end=900",
        schedule("a", 0),
        filter_line(),
    ]))
    cases.append(("06_func_schedule", "functional", [
        register("a", "first", 50, 60, 1000),
        register("b", "second", 60, 30, 900),
        register("c", "third", 70, 45, 800),
        register("d", "early", 80, 100, 200),
        schedule("a", 100),
        schedule("b", 200),
        schedule("c", 130),
        schedule("c", 160),
        schedule("a", 0),
        schedule("d", 150),
        schedule("d", 0),
        filter_line("sort=start"),
    ]))
    cases.append(("07_func_rollback", "functional", [
        register("a", "alpha", 30, 40, 500),
        register("b", "beta", 50, 20, 400),
        "WINDOW begin=20 end=500",
        schedule("a", 100),
        update("b", "prio", 88),
        "ROLLBACK steps=2",
        filter_line(),
        "REPORT",
        "ROLLBACK steps=3",
        filter_line(),
        "REPORT",
        "ROLLBACK steps=1",
    ]))
    cases.append(("08_func_filter", "functional", [
        register("f1", "one", 10, 15, 90),
        register("f2", "two", 20, 30, 180),
        register("f3", "three", 20, 45, 270),
        register("f4", "four", 40, 60, 360),
        register("f5", "five", 60, 90, 450),
        schedule("f2", 100),
        schedule("f4", 220),
        filter_line("field=prio", "op=lte", "value=20", "sort=prio", "order=desc"),
        filter_line("field=dur", "op=gt", "value=30"),
        filter_line("field=deadline", "op=eq", "value=270"),
        filter_line("field=start", "op=eq", "value=-1"),
        filter_line("field=start", "op=gte", "value=0", "sort=start", "order=asc"),
        filter_line("status=UNSCHEDULED", "sort=id", "limit=2"),
        filter_line("field=prio", "op=gte", "value=5", "status=SCHEDULED"),
        filter_line("field=dur", "op=gte", "value=90", "sort=prio", "order=desc"),
        filter_line("field=prio", "op=gte", "value=99"),
    ]))
    cases.append(("09_func_leaderboard", "functional", [
        register("p1", "one", 50, 40, 300),
        register("p2", "two", 50, 30, 300),
        register("p3", "three", 50, 20, 300),
        register("p4", "four", 90, 10, 300),
        register("p5", "five", 10, 50, 300),
        schedule("p3", 0),
        schedule("p5", 30),
        filter_line("sort=prio", "order=desc", "limit=3"),
        filter_line("sort=prio", "order=desc"),
        filter_line("sort=dur", "order=desc", "limit=2"),
        filter_line("sort=start", "order=asc", "status=SCHEDULED"),
        filter_line("sort=id", "order=desc", "limit=2"),
        filter_line("sort=deadline", "order=asc", "limit=1"),
    ]))
    cases.append(("10_func_report", "functional", [
        register("r1", "a", 12, 30, 900),
        register("r2", "b", 25, 20, 800),
        register("r3", "c", 25, 60, 700),
        register("r4", "d", 40, 10, 600),
        register("r5", "e", 55, 70, 500),
        register("r6", "f", 80, 40, 400),
        register("r7", "g", 96, 50, 300),
        "WINDOW begin=10 end=610",
        schedule("r1", 20),
        schedule("r3", 100),
        schedule("r6", 300),
        "REPORT",
        "REMOVE id=r5",
        "REPORT",
        filter_line("status=SCHEDULED", "sort=id"),
    ]))
    return cases


def boundary_cases():
    cases = []
    cases.append(("11_edge_empty", "boundary", [
        filter_line(),
        "REPORT",
        "ROLLBACK steps=1",
        "ROLLBACK",
        filter_line("status=SCHEDULED"),
        "WINDOW begin=0 end=10080",
        "REPORT",
    ]))
    cases.append(("12_edge_thresholds", "boundary", [
        register("lo", "low", 0, 1, 0),
        register("hi", "high", 100, 480, 10080),
        register("m1", "mid1", 1, 479, 10080),
        register("m2", "mid2", 99, 479, 10080),
        schedule("hi", 9600),
        schedule("m1", 9601),
        register("m3", "mid3", 50, 479, 10080),
        schedule("m3", 9602),
        register("z", "zero", 50, 1, 10080),
        schedule("z", 0),
        "WINDOW begin=1 end=10080",
        update("lo", "prio", 101),
        update("hi", "dur", 481),
        update("lo", "deadline", -1),
        "WINDOW begin=100 end=100",
        "WINDOW begin=0 end=10081",
        filter_line("sort=start", "order=asc"),
    ]))
    cases.append(("13_edge_zero_neg_extremes", "boundary", [
        register("neg", "bad", -1, 10, 50),
        register("zero", "bad", 0, 0, 50),
        register("late", "bad", 10, 1, -5),
        register("huge", "bad", 999999999, 1, 10),
        register("big", "bad", 50, 999999999, 20),
        register("ok", "tiny", 0, 1, 1),
        schedule("ok", 0),
        schedule("ok", -1),
        schedule("ok", 1),
        "WINDOW begin=-1 end=1440",
        "WINDOW begin=0 end=999999999",
        filter_line("field=start", "op=eq", "value=-1"),
        filter_line("field=deadline", "op=lt", "value=0"),
        "REPORT",
    ]))
    cases.append(("14_edge_single_and_ties", "boundary", [
        register("solo", "only", 77, 33, 500),
        "REPORT",
        schedule("solo", 0),
        "REPORT",
        register("t1", "tie", 33, 20, 400),
        register("t2", "tie", 33, 20, 400),
        register("t3", "tie", 33, 30, 300),
        register("t4", "tie", 33, 30, 300),
        register("t5", "tie", 33, 40, 200),
        filter_line("sort=prio", "order=desc"),
        filter_line("sort=dur", "order=desc", "limit=3"),
        filter_line("sort=deadline", "order=asc", "limit=2"),
        "REPORT",
    ]))
    return cases


def control_cases():
    return [
        ("15_cf_early_exits", "control_flow", [
            "NOPE",
            "REGISTER id=x name=n prio=10 dur=5",
            "UPDATE id=x field=prio",
            filter_line("status=PAST"),
            "REGISTER id=ok name=good prio=20 dur=10 deadline=100",
            "SCHEDULE id=ok start=0",
            "REPORT",
            "EXIT",
            "REPORT",
            "FILTER",
            "REMOVE id=ok",
        ]),
        ("16_cf_loop_continue_break", "control_flow", [
            "   ",
            register("a", "alpha", 10, 10, 100),
            "",
            register("b", "beta", 20, 20, 200),
            filter_line("field=prio", "op=gte", "value=15"),
            update("a", "prio", 15),
            filter_line("field=prio", "op=lte", "value=15"),
            "ROLLBACK steps=1",
            filter_line("field=prio", "op=lt", "value=15"),
            "ROLLBACK steps=9",
            filter_line(),
            "REPORT",
            "QUIT",
            "REMOVE id=a",
        ]),
    ]


def error_cases():
    return [
        ("17_err_syntax_args", "error_handling", [
            "BOGUS",
            "REGISTER id=x name=n prio=1 dur=2",
            "REGISTER id=x name=n prio=1 dur=2 deadline=3 extra=4",
            "REGISTER id=X name=n prio=1 dur=2 deadline=3",
            "REGISTER id=x name=n prio=one dur=2 deadline=3",
            "REGISTER id=x name=n prio=1 dur=2 deadline=3 id=y",
            "FILTER field=prio value=5",
            "FILTER sort=bogus",
            "FILTER limit=0",
            "REPORT extra=1",
            "ROLLBACK steps=abc",
            "UPDATE id=missing field=prio value=2",
            register("x", "xray", 1, 2, 3),
            filter_line("sort=id"),
        ]),
        ("18_err_domain_recovery", "error_handling", [
            "ROLLBACK",
            register("a", "alpha", 10, 20, 100),
            register("a", "again", 20, 30, 200),
            update("ghost", "prio", 30),
            update("a", "prio", 101),
            update("a", "field", 1),
            schedule("a", 90),
            schedule("ghost", 0),
            "WINDOW begin=50 end=100",
            register("b", "beta", 40, 30, 200),
            schedule("b", 50),
            schedule("b", 0),
            "WINDOW begin=0 end=100",
            "REMOVE id=ghost",
            "REMOVE id=b",
            schedule("a", 10),
            "ROLLBACK steps=1000",
            "REPORT",
            filter_line(),
        ]),
    ]


def stress_cases():
    rng = random.Random(SEED)
    lines = []
    for i in range(180):
        task_id = f"s{i:03d}"
        lines.append(register(task_id, f"job{i}", rng.randrange(0, 101),
                             rng.randrange(1, 121), rng.randrange(0, 10081)))
    for _ in range(519):
        task_id = f"s{rng.randrange(0, 180):03d}"
        action = rng.randrange(0, 10)
        if action <= 2:
            lines.append(schedule(task_id, rng.randrange(0, 10081)))
        elif action <= 5:
            field = rng.choice(["prio", "dur", "deadline"])
            if field == "prio":
                value = rng.randrange(0, 101)
            elif field == "dur":
                value = rng.randrange(1, 481)
            else:
                value = rng.randrange(0, 10081)
            lines.append(update(task_id, field, value))
        elif action == 6:
            lines.append(f"REMOVE id={task_id}")
        elif action == 7:
            lines.append(filter_line("status=UNSCHEDULED", "sort=prio",
                                     "order=desc", "limit=8"))
        elif action == 8:
            lines.append("REPORT")
        else:
            lines.append(f"ROLLBACK steps={rng.randrange(1, 6)}")
    lines.append("EXIT")
    first = ("19_stress_scale", "stress", lines)

    rng = random.Random(SEED + 1)
    lines = []
    ids = []
    for i in range(100):
        task_id = f"x{i:03d}"
        ids.append(task_id)
        lines.append(register(task_id, f"node{i}", rng.randrange(0, 101),
                             rng.randrange(1, 96), rng.randrange(50, 10081)))
    new_index = 0
    for _ in range(499):
        action = rng.randrange(0, 10)
        task_id = rng.choice(ids)
        if action == 0:
            task_id = f"n{new_index:03d}"
            new_index += 1
            ids.append(task_id)
            lines.append(register(task_id, f"new{new_index}", rng.randrange(0, 101),
                                 rng.randrange(1, 96), rng.randrange(50, 10081)))
        elif action <= 2:
            field = rng.choice(["prio", "dur", "deadline"])
            value = (rng.randrange(0, 101) if field == "prio" else
                     rng.randrange(1, 481) if field == "dur" else
                     rng.randrange(0, 10081))
            lines.append(update(task_id, field, value))
        elif action == 3:
            lines.append(f"REMOVE id={task_id}")
        elif action == 4:
            lines.append(schedule(task_id, rng.randrange(0, 10081)))
        elif action == 5:
            lines.append(f"ROLLBACK steps={rng.randrange(1, 5)}")
        elif action == 6:
            begin = rng.randrange(0, 5000)
            lines.append(f"WINDOW begin={begin} end={begin + rng.randrange(1, 5001)}")
        elif action == 7:
            lines.append(filter_line("status=SCHEDULED", "sort=start",
                                     "order=asc", "limit=4"))
        elif action == 8:
            lines.append(filter_line("field=prio", "op=gte", "value=50",
                                     "sort=id", "limit=3"))
        else:
            lines.append("REPORT")
    lines.append("EXIT")
    second = ("20_stress_adversarial_churn", "stress", lines)
    return [first, second]


DESCRIPTIONS = {
    "01_smoke_basic": "Two tasks, one reservation, a filtered view and report.",
    "02_smoke_workflow": "Window, registration, update, schedule and removal flow.",
    "03_func_register_update": "Field updates across all mutable task attributes.",
    "04_func_remove": "Removal, duplicate rejection and post-removal queries.",
    "05_func_window": "Availability shrink conflict followed by rollback.",
    "06_func_schedule": "Overlap, adjacency, deadline and already-scheduled branches.",
    "07_func_rollback": "Multi-step snapshot chains and full-history restoration.",
    "08_func_filter": "Predicate and status sweeps across all comparison operators.",
    "09_func_leaderboard": "Priority leaderboard with id tie-breaks and limits.",
    "10_func_report": "Mean, median, p90 and utilization after mutation.",
    "11_edge_empty": "Empty repository queries, reports and failed rollback.",
    "12_edge_thresholds": "Exact priority, duration, window and deadline boundaries.",
    "13_edge_zero_neg_extremes": "Negative and extreme values with recovery.",
    "14_edge_single_and_ties": "Single-record statistics and multi-field ties.",
    "15_cf_early_exits": "Guard clauses then EXIT short-circuits trailing input.",
    "16_cf_loop_continue_break": "Blank lines, repeated filters and QUIT termination.",
    "17_err_syntax_args": "Malformed commands, keys, ids and numeric arguments.",
    "18_err_domain_recovery": "Domain errors followed by valid recovery commands.",
    "19_stress_scale": "700 deterministic commands over 180 evolving tasks.",
    "20_stress_adversarial_churn": "600 interleaved CRUD, schedule and rollback commands.",
}


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    for stale in CASES_DIR.glob("*.out"):
        stale.unlink()
    names = ("01_smoke_basic", "02_smoke_workflow")
    cases = [
        (names[0], "smoke", [
            register("a", "alpha", 50, 60, 600),
            register("b", "beta", 80, 30, 500),
            schedule("a", 100),
            filter_line("status=SCHEDULED"),
            "REPORT",
            filter_line("sort=prio", "order=desc", "limit=1"),
        ]),
        (names[1], "smoke", [
            "WINDOW begin=60 end=600",
            register("c", "gamma", 65, 45, 500),
            update("c", "prio", 75),
            schedule("c", 120),
            "REMOVE id=c",
            "REPORT",
            filter_line(),
        ]),
    ]
    cases.extend(functional_cases())
    cases.extend(boundary_cases())
    cases.extend(control_cases())
    cases.extend(error_cases())
    cases.extend(stress_cases())
    manifest_cases = []
    for case_id, tag, lines in cases:
        in_name = f"{case_id}.in"
        out_name = f"{case_id}.out"
        (CASES_DIR / in_name).write_text("\n".join(lines) + "\n", encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{in_name}",
            "out_file": f"cases/{out_name}",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": DESCRIPTIONS[case_id],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p294_scheduleflex",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print(f"generated {len(manifest_cases)} cases")


if __name__ == "__main__":
    main()
