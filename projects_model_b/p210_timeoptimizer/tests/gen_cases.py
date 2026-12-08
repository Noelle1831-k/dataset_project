"""Deterministic case author for TimeOptimizer (fixed seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(7777)
CASES = []


def add_case(cid, tag, description, lines):
    """Register one normalized input case."""
    text = "\n".join(lines).strip("\n") + "\n"
    CASES.append({"id": cid, "tag": tag, "description": description, "text": text})


def base_tasks():
    """A small mixed fixture used by workflow cases."""
    return [
        "ADD id=a dur=30 prio=3 due=120",
        "ADD id=b dur=20 prio=5 due=60 deps=a",
        "ADD id=c dur=45 prio=2 due=200 deps=b",
    ]


add_case("01_smoke_basic", "smoke", "add, filter and report",
         ["ADD id=alpha dur=25 prio=4 due=80",
          "ADD id=beta dur=15 prio=2 due=90 deps=alpha",
          "FILTER", "REPORT", "EXIT"])
add_case("02_smoke_workflow", "smoke", "dependency schedule and update",
         base_tasks() + ["SCHEDULE", "UPDATE id=b done=1",
                         "FILTER status=pending", "REPORT", "QUIT"])
add_case("03_func_add_update", "functional", "single and batch field updates",
         ["ADD id=one dur=40 prio=1 due=300",
          "ADD id=two dur=10 prio=5 due=50",
          "UPDATE id=one prio=4", "UPDATE id=one dur=35 due=250",
          "UPDATE id=two done=1 deps=one", "FILTER sort=due", "REPORT"])
add_case("04_func_dependencies", "functional", "three-level chain scheduling",
         ["ADD id=root dur=10 prio=2 due=100",
          "ADD id=mid dur=20 prio=5 due=100 deps=root",
          "ADD id=leaf dur=5 prio=1 due=100 deps=mid",
          "ADD id=wide dur=7 prio=5 due=100", "SCHEDULE"])
add_case("05_func_priority_plan", "functional", "priority beats earlier deadline",
         ["ADD id=low dur=10 prio=1 due=10",
          "ADD id=high dur=10 prio=5 due=999",
          "ADD id=mid dur=10 prio=3 due=20", "SCHEDULE",
          "FILTER sort=prio"])
add_case("06_func_filter_sort", "functional", "all filter modes and bounds",
         base_tasks() + ["FILTER sort=dur", "FILTER sort=due limit=2",
                         "FILTER min_prio=3 max_due=80", "FILTER status=done"])
add_case("07_func_report_stats", "functional", "five durations and penny median",
         ["ADD id=d1 dur=10 prio=1 due=1", "ADD id=d2 dur=20 prio=2 due=2",
          "ADD id=d3 dur=30 prio=3 due=3", "ADD id=d4 dur=40 prio=4 due=4",
          "ADD id=d5 dur=50 prio=5 due=5", "REPORT", "FILTER sort=dur limit=3"])
add_case("08_func_rollback_chain", "functional", "nested restore points",
         base_tasks() + ["ROLLBACK version=1", "FILTER", "REPORT",
                         "ROLLBACK version=0", "SCHEDULE", "REPORT"])
add_case("09_func_remove_detach", "functional", "removal strips incoming edges",
         base_tasks() + ["REMOVE id=a", "FILTER", "SCHEDULE", "REPORT"])
add_case("10_func_tie_break", "functional", "sort and plan tie-breakers",
         ["ADD id=z dur=20 prio=3 due=50", "ADD id=a dur=20 prio=3 due=50",
          "ADD id=m dur=20 prio=3 due=50", "SCHEDULE", "FILTER sort=prio",
          "FILTER sort=dur"])
add_case("11_edge_empty", "boundary", "empty state and ignored blank lines",
         ["", "   ", "FILTER", "FILTER status=done", "SCHEDULE", "REPORT", ""])
add_case("12_edge_thresholds", "boundary", "inclusive and exclusive bounds",
         ["ADD id=min dur=1 prio=1 due=0",
          "ADD id=max dur=480 prio=5 due=100000",
          "ADD id=badprio dur=10 prio=6 due=1",
          "FILTER min_prio=5", "FILTER max_due=0", "FILTER limit=1",
          "FILTER limit=0", "REPORT"])
add_case("13_edge_zero_neg_extremes", "boundary", "zero, negative and over-limit values",
         ["ADD id=zero dur=0 prio=1 due=1",
          "ADD id=negt dur=10 prio=1 due=-1",
          "ADD id=big dur=481 prio=1 due=1",
          "ADD id=ok dur=480 prio=5 due=100000",
          "FILTER limit=1001", "FILTER min_prio=0", "FILTER max_due=100001",
          "REPORT"])
add_case("14_edge_single_and_ties", "boundary", "one task, equal keys, done filter",
         ["ADD id=solo dur=7 prio=2 due=7",
          "SCHEDULE", "UPDATE id=solo done=1", "SCHEDULE",
          "FILTER status=done", "FILTER status=pending", "REPORT"])
add_case("15_cf_early_exits", "control_flow", "guard clause then explicit termination",
         ["ADD id=q dur=5 prio=1 due=5", "EXIT extra=1", "FILTER", "EXIT",
          "ADD id=never dur=1 prio=1 due=1"])
add_case("16_cf_loop_continue_break", "control_flow", "blank-skip and zero-limit short circuit",
         ["", "", "ADD id=x dur=3 prio=1 due=1", "", "FILTER limit=0",
          "FILTER max_due=0", "REPORT", "", "QUIT"])
add_case("17_err_syntax_args", "error_handling", "syntax and argument failures",
         ["NOPE id=x", "ADD", "ADD id=ok", "ADD id=ok dur=1 prio=1 due=1",
          "ADD id=ok dur=2 prio=2 due=2", "ADD id=oops dur=1 prio=1 due=1 extra=1",
          "ADD id=foo=bar dur=1 prio=1 due=1", "UPDATE id=ok", "FILTER sort=wat",
          "ROLLBACK version=99", "ROLLBACK", "SCHEDULE extra=1", "REPORT"])
add_case("18_err_domain_recovery", "error_handling", "domain errors followed by healthy work",
         ["ADD id=a dur=10 prio=1 due=100",
          "ADD id=a dur=20 prio=2 due=200",
          "ADD id=b dur=5 prio=2 due=50 deps=ghost",
          "ADD id=b dur=5 prio=2 due=50 deps=b",
          "ADD id=b dur=5 prio=2 due=50 deps=a",
          "ADD id=c dur=5 prio=2 due=50 deps=b",
          "UPDATE id=c deps=c", "UPDATE id=ghost dur=1",
          "REMOVE id=ghost", "UPDATE id=c deps=- done=1",
          "ROLLBACK version=2", "FILTER", "ADD id=z dur=1 prio=1 due=1",
          "REPORT"])


def build_scale():
    """Build roughly six hundred access and schedule commands."""
    lines = []
    ids = ["s{:02d}".format(i) for i in range(40)]
    for idx, ident in enumerate(ids):
        dur = RNG.randint(1, 120)
        prio = RNG.randint(1, 5)
        due = idx * 45 + RNG.randint(0, 40)
        deps = "-" if idx % 4 == 0 else ids[max(0, idx - 2)]
        lines.append("ADD id={} dur={} prio={} due={} deps={} done={}".format(
            ident, dur, prio, due, deps, 1 if idx % 9 == 0 else 0))
    modes = ["id", "prio", "due", "dur"]
    for step in range(560):
        slot = step % 9
        ident = ids[RNG.randrange(len(ids))]
        if slot == 0:
            lines.append("UPDATE id={} prio={}".format(ident, RNG.randint(1, 5)))
        elif slot == 1:
            lines.append("UPDATE id={} done={}".format(ident, RNG.randint(0, 1)))
        elif slot == 2:
            lines.append("FILTER sort={} limit={}".format(
                modes[RNG.randrange(4)], RNG.randint(0, 12)))
        elif slot == 3:
            lines.append("FILTER min_prio={} max_due={}".format(
                RNG.randint(1, 5), RNG.randint(0, 1100)))
        elif slot == 4:
            lines.append("SCHEDULE")
        elif slot == 5:
            lines.append("REPORT")
        elif slot == 6:
            lines.append("UPDATE id={} due={}".format(ident, RNG.randint(0, 4000)))
        elif slot == 7:
            lines.append("FILTER status={} limit=7".format(
                RNG.choice(["pending", "done", "any"])))
        else:
            lines.append("REMOVE id={}".format(ids[(step // 9) % 3]))
    lines.extend(["ROLLBACK version=10", "FILTER sort=prio limit=8",
                  "REPORT", "SCHEDULE", "EXIT"])
    add_case("19_stress_scale", "stress", "hundreds of reads and updates at scale", lines)


def build_churn():
    """Build create-update-remove-rollback cycles with unique ids."""
    lines = ["ADD id=t00 dur=10 prio=3 due=100",
             "ADD id=t01 dur=20 prio=2 due=200",
             "ADD id=t02 dur=30 prio=1 due=300"]
    for cycle in range(80):
        ident = "x{:02d}".format(cycle)
        lines.extend([
            "ADD id={} dur={} prio={} due={}".format(
                ident, 1 + (cycle % 30), 1 + (cycle % 5), cycle * 3),
            "UPDATE id={} prio={} due={}".format(ident, 1 + ((cycle + 2) % 5), cycle * 2 + 1),
            "FILTER sort=dur limit={}".format(cycle % 5),
            "SCHEDULE",
            "REMOVE id={}".format(ident),
            "ROLLBACK version=1",
            "REPORT",
        ])
    lines.append("EXIT")
    add_case("20_stress_adversarial_churn", "stress",
             "interleaved create update remove rollback query cycles", lines)


def write_all():
    """Write cases and the exact schema-2 manifest."""
    os.makedirs(CASE_DIR, exist_ok=True)
    entries = []
    for case in CASES:
        in_name = "cases/{}.in".format(case["id"])
        path = os.path.join(HERE, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        entries.append({
            "id": case["id"], "tag": case["tag"], "in_file": in_name,
            "out_file": "cases/{}.out".format(case["id"]),
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {"schema_version": "2.0", "task_id": "p210_timeoptimizer",
                "default_timeout_ms": 2000, "float_tol": None, "cases": entries}
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


build_scale()
build_churn()
write_all()
print("generated", len(CASES), "cases")
