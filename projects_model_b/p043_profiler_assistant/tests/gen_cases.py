#!/usr/bin/env python3
"""Generate the deterministic profiler-assistant conformance case set."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(ROOT, "cases")
MANIFEST = os.path.join(ROOT, "manifest.json")
TASK_ID = "p043_profiler_assistant"
RNG = random.Random(7777)


def block(*lines):
    return "\n".join(lines) + "\n"


CASES = [
    ("01_smoke_basic", "smoke", block(
        "REGISTER id=alpha cpu=120 mem=240 io=18 calls=3",
        "REGISTER id=beta cpu=90 mem=400 io=7 calls=9",
        "FILTER field=mem min=100 max=500",
        "LEADERBOARD metric=cpu top=2",
        "REPORT id=beta",
        "EXIT")),
    ("02_smoke_workflow", "smoke", block(
        "REGISTER id=svc_a cpu=40 mem=12 io=5 calls=2",
        "REGISTER id=svc_b cpu=90 mem=35 io=9 calls=6",
        "UPDATE id=svc_a field=cpu value=64",
        "FILTER field=cpu min=50 max=100 sort=id",
        "REPORT",
        "ROLLBACK steps=1",
        "REPORT id=svc_a",
        "QUIT")),
    ("03_func_register_update", "functional", block(
        "REGISTER id=hot cpu=124000 mem=0 io=0 calls=1",
        "UPDATE id=hot field=cpu value=125000",
        "UPDATE id=hot field=mem value=100",
        "UPDATE id=hot field=io value=7",
        "UPDATE id=hot field=calls value=5",
        "REPORT id=hot",
        "LEADERBOARD metric=total top=1")),
    ("04_func_remove_rollback", "functional", block(
        "REGISTER id=r1 cpu=10 mem=5 io=1 calls=2",
        "REGISTER id=r2 cpu=30 mem=9 io=4 calls=3",
        "UPDATE id=r2 field=mem value=19",
        "REMOVE id=r1",
        "FILTER field=cpu min=0 max=99",
        "ROLLBACK steps=3",
        "FILTER field=cpu min=0 max=99",
        "REPORT id=r1")),
    ("05_func_filter_sort", "functional", block(
        "REGISTER id=d cpu=8 mem=40 io=2 calls=2",
        "REGISTER id=a cpu=15 mem=10 io=9 calls=1",
        "REGISTER id=c cpu=12 mem=30 io=4 calls=8",
        "REGISTER id=b cpu=20 mem=20 io=6 calls=4",
        "FILTER field=cpu min=8 max=20 sort=mem",
        "FILTER field=io min=2 max=9 sort=id top=3",
        "FILTER field=calls min=4 max=8 sort=calls")),
    ("06_func_filter_top", "functional", block(
        "REGISTER id=k1 cpu=10 mem=1 io=1 calls=1",
        "REGISTER id=k3 cpu=10 mem=3 io=3 calls=3",
        "REGISTER id=k2 cpu=10 mem=2 io=2 calls=2",
        "REGISTER id=k4 cpu=10 mem=4 io=4 calls=4",
        "FILTER field=cpu min=10 max=10 sort=id top=2",
        "FILTER field=mem min=1 max=4 sort=mem top=3",
        "LEADERBOARD metric=cpu top=2")),
    ("07_func_leaderboard_ties", "functional", block(
        "REGISTER id=z cpu=5 mem=5 io=5 calls=1",
        "REGISTER id=a cpu=5 mem=5 io=5 calls=1",
        "REGISTER id=m cpu=5 mem=5 io=5 calls=1",
        "LEADERBOARD metric=total top=3",
        "UPDATE id=z field=io value=6",
        "LEADERBOARD metric=total top=3",
        "LEADERBOARD metric=calls top=2")),
    ("08_func_report_single", "functional", block(
        "REGISTER id=fast cpu=3 mem=8 io=1 calls=20",
        "REGISTER id=slow cpu=70 mem=12 io=4 calls=2",
        "REGISTER id=balanced cpu=30 mem=30 io=2 calls=5",
        "REPORT id=slow",
        "REPORT id=fast",
        "UPDATE id=balanced field=cpu value=90",
        "REPORT id=balanced")),
    ("09_func_report_aggregate", "functional", block(
        "REGISTER id=p1 cpu=1 mem=10 io=0 calls=1",
        "REGISTER id=p2 cpu=5 mem=20 io=2 calls=2",
        "REGISTER id=p3 cpu=9 mem=30 io=4 calls=4",
        "REGISTER id=p4 cpu=17 mem=45 io=8 calls=8",
        "REGISTER id=p5 cpu=100 mem=50 io=16 calls=16",
        "REPORT",
        "REMOVE id=p4",
        "REPORT")),
    ("10_func_total_metric", "functional", block(
        "REGISTER id=tiny cpu=1 mem=2 io=3 calls=1",
        "REGISTER id=wide cpu=50 mem=50 io=50 calls=1",
        "REGISTER id=cpu_heavy cpu=90 mem=1 io=1 calls=1",
        "LEADERBOARD metric=total top=3",
        "LEADERBOARD metric=mem top=2",
        "FILTER field=io min=0 max=50 sort=io")),
    ("11_edge_empty", "boundary", block(
        "REPORT",
        "FILTER field=cpu min=0 max=1000000",
        "LEADERBOARD metric=total top=5",
        "ROLLBACK steps=1000",
        "REPORT",
        "EXIT")),
    ("12_edge_thresholds", "boundary", block(
        "REGISTER id=a cpu=10 mem=1 io=1 calls=1",
        "REGISTER id=b cpu=20 mem=2 io=2 calls=2",
        "REGISTER id=c cpu=9 mem=3 io=3 calls=3",
        "REGISTER id=d cpu=21 mem=4 io=4 calls=4",
        "FILTER field=cpu min=10 max=20",
        "FILTER field=cpu min=10 max=10",
        "UPDATE id=c field=cpu value=10",
        "FILTER field=cpu min=10 max=20 sort=id",
        "ROLLBACK",
        "FILTER field=cpu min=10 max=10")),
    ("13_edge_zero_neg_extremes", "boundary", block(
        "REGISTER id=zero cpu=0 mem=0 io=0 calls=1",
        "REGISTER id=max cpu=1000000 mem=1000000 io=1000000 calls=100000",
        "REPORT id=max",
        "FILTER field=cpu min=0 max=1000000",
        "UPDATE id=max field=cpu value=1000000",
        "ROLLBACK",
        "REPORT id=max")),
    ("14_edge_single_and_ties", "boundary", block(
        "REGISTER id=solo cpu=7 mem=7 io=7 calls=7",
        "REPORT id=solo",
        "LEADERBOARD metric=total top=1",
        "FILTER field=calls min=7 max=7 sort=calls top=1",
        "UPDATE id=solo field=calls value=8",
        "REPORT",
        "ROLLBACK")),
    ("15_cf_early_exits", "control_flow", block(
        "REGISTER id=stop cpu=1 mem=2 io=3 calls=4",
        "EXIT",
        "REGISTER id=after cpu=9 mem=9 io=9 calls=9",
        "REPORT")),
    ("16_cf_loop_continue_break", "control_flow", block(
        "",
        "   ",
        "REGISTER id=loop cpu=12 mem=4 io=1 calls=3",
        "",
        "FILTER field=mem min=4 max=4",
        "UPDATE id=loop field=mem value=8",
        "FILTER field=mem min=8 max=8",
        "REPORT",
        "EXIT")),
    ("17_err_syntax_args", "error_handling", block(
        "BOGUS id=x",
        "REGISTER id=a cpu=1 mem=2 io=3 calls=4 extra=5",
        "REGISTER id=a cpu=1 cpu=2 mem=3 io=4 calls=5",
        "REGISTER id= cpu=1 mem=2 io=3 calls=4",
        "UPDATE id=x field=cpu value=-1",
        "UPDATE id=x field=cpu",
        "FILTER field=cpu min=5 max=2",
        "FILTER field=bogus min=0 max=10",
        "LEADERBOARD metric=total top=0",
        "ROLLBACK steps=-1",
        "EXIT")),
    ("18_err_domain_recovery", "error_handling", block(
        "UPDATE id=ghost field=cpu value=1",
        "REGISTER id=ok cpu=10 mem=10 io=10 calls=10",
        "REGISTER id=ok cpu=1 mem=1 io=1 calls=1",
        "REMOVE id=ghost",
        "ROLLBACK steps=0",
        "REPORT id=ghost",
        "UPDATE id=ok field=mem value=99",
        "ROLLBACK",
        "REPORT id=ok",
        "ROllback steps=1",
        "EXIT")),
]


def stress_scale():
    lines = []
    identifiers = []
    for index in range(520):
        identifier = "scale_%03d" % index
        identifiers.append(identifier)
        lines.append("REGISTER id=%s cpu=%d mem=%d io=%d calls=%d" % (
            identifier, RNG.randrange(0, 1000001), RNG.randrange(0, 1000001),
            RNG.randrange(0, 1000001), RNG.randrange(1, 100001)))
    for index in range(50):
        target = identifiers[RNG.randrange(len(identifiers))]
        field = ("cpu", "mem", "io", "calls")[index % 4]
        high = 100000 if field == "calls" else 1000000
        low = 1 if field == "calls" else 0
        lines.append("UPDATE id=%s field=%s value=%d" % (
            target, field, RNG.randrange(low, high + 1)))
    lines.extend([
        "FILTER field=cpu min=100000 max=900000 sort=mem top=5",
        "LEADERBOARD metric=total top=10",
        "REPORT",
        "REPORT id=scale_017",
        "ROLLBACK steps=25",
        "REPORT",
        "EXIT",
    ])
    while len(lines) < 600:
        lines.insert(-1, "FILTER field=io min=0 max=1000000 top=3")
    return block(*lines)


def stress_churn():
    lines = []
    live = []
    operations = ("register", "update", "remove", "rollback", "filter", "report")
    for index in range(440):
        choice = operations[index % len(operations)]
        if choice == "register" or not live:
            identifier = "churn_%03d" % index
            lines.append("REGISTER id=%s cpu=%d mem=%d io=%d calls=%d" % (
                identifier, RNG.randrange(0, 500000), RNG.randrange(0, 500000),
                RNG.randrange(0, 500000), RNG.randrange(1, 50001)))
            live.append(identifier)
        elif choice == "update":
            target = RNG.choice(live)
            field = ("cpu", "mem", "io", "calls")[index % 4]
            high = 100000 if field == "calls" else 1000000
            low = 1 if field == "calls" else 0
            lines.append("UPDATE id=%s field=%s value=%d" % (
                target, field, RNG.randrange(low, high + 1)))
        elif choice == "remove":
            target = RNG.choice(live)
            lines.append("REMOVE id=%s" % target)
            live.remove(target)
        elif choice == "rollback":
            lines.append("ROLLBACK steps=%d" % RNG.randrange(1, 8))
        elif choice == "filter":
            metric = ("cpu", "mem", "io", "calls")[index % 4]
            lines.append("FILTER field=%s min=0 max=1000000 sort=id top=4" % metric)
        elif index % 11 == 0:
            lines.append("REPORT")
        else:
            lines.append("LEADERBOARD metric=total top=6")
    lines.append("REPORT")
    lines.append("EXIT")
    return block(*lines)


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    cases = []
    for case_id, tag, content in CASES:
        in_file = "cases/%s.in" % case_id
        out_file = "cases/%s.out" % case_id
        with open(os.path.join(ROOT, in_file), "w", encoding="utf-8") as handle:
            handle.write(content)
        open(os.path.join(ROOT, out_file), "w", encoding="utf-8").close()
        cases.append({
            "id": case_id, "tag": tag, "in_file": in_file,
            "out_file": out_file, "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": "Deterministic %s profiler protocol case." % tag,
        })
    for case_id, tag, builder in (
            ("19_stress_scale", "stress", stress_scale),
            ("20_stress_adversarial_churn", "stress", stress_churn)):
        content = builder()
        in_file = "cases/%s.in" % case_id
        out_file = "cases/%s.out" % case_id
        with open(os.path.join(ROOT, in_file), "w", encoding="utf-8") as handle:
            handle.write(content)
        open(os.path.join(ROOT, out_file), "w", encoding="utf-8").close()
        cases.append({
            "id": case_id, "tag": tag, "in_file": in_file,
            "out_file": out_file, "expected_exit_code": 0,
            "timeout_ms": 3000,
            "description": "Deterministic stress case with churn and replay.",
        })
    manifest = {
        "schema_version": "2.0", "task_id": TASK_ID,
        "default_timeout_ms": 2000, "float_tol": None, "cases": cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
