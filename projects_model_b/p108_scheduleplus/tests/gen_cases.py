#!/usr/bin/env python3
"""Deterministic SchedulePlus case generator (fixed seed 7777)."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASE_DIR = os.path.join(ROOT, "tests", "cases")
SEED = 7777
TAGS = ("smoke", "functional", "boundary", "control_flow", "error_handling", "stress")


def block(text):
    """Turn a triple-quoted scenario into individual protocol lines."""
    return [line for line in text.strip("\n").split("\n")]


IDS = ["t%02d" % index for index in range(1, 41)]


def stress_scale(rng):
    """Seven hundred deterministic mixed commands over a forty-task pool."""
    lines = []
    for step in range(700):
        roll = rng.randrange(100)
        tid = rng.choice(IDS)
        if roll < 40:
            lines.append("ADD id=%s title=job%d dur=%d pri=%d start=%d tag=%s"
                         % (tid, step, rng.randrange(1, 120), rng.randrange(0, 101),
                            rng.randrange(0, 400), rng.choice(("ops", "study", "health"))))
        elif roll < 58:
            lines.append("UPDATE id=%s pri=%d progress=%d"
                         % (tid, rng.randrange(0, 101), rng.randrange(0, 101)))
        elif roll < 66:
            lines.append("UPDATE id=%s dur=%d start=%d"
                         % (tid, rng.randrange(1, 90), rng.randrange(0, 300)))
        elif roll < 74:
            lines.append("REMOVE id=%s" % tid)
        elif roll < 82:
            lines.append("INSPECT id=%s" % tid)
        elif roll < 90:
            lines.append("FILTER key=pri op=%s val=%d"
                         % (rng.choice(("eq", "ge", "lt")), rng.randrange(0, 101)))
        elif roll < 95:
            lines.append("PLAN")
        else:
            lines.append("REPORT")
    lines.append("ROLLBACK n=3")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def stress_churn(rng):
    """Interleaved create/update/remove/rollback cycles against one hot id."""
    lines = []
    for cycle in range(60):
        hot = "c%02d" % (cycle % 9)
        lines.append("ADD id=%s title=cycle%d dur=%d pri=%d start=%d"
                     % (hot, cycle, 1 + cycle % 40, 10 + cycle % 80, cycle * 3))
        lines.append("UPDATE id=%s progress=%d" % (hot, (cycle * 7) % 101))
        lines.append("FILTER key=status op=eq val=%s"
                     % rng.choice(("pending", "active", "done")))
        if cycle % 3 == 0:
            lines.append("REMOVE id=%s" % ("c%02d" % ((cycle + 4) % 9)))
        if cycle % 5 == 0:
            lines.append("ROLLBACK n=%d" % rng.randrange(1, 4))
        if cycle % 7 == 0:
            lines.append("PLAN")
            lines.append("REPORT")
    lines.append("EXIT")
    return lines


CASES = []


def add_case(name, tag, lines, description):
    """Write one .in file and queue its manifest entry."""
    path = os.path.join(CASE_DIR, name + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASES.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/%s.in" % name,
        "out_file": "cases/%s.out" % name,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_all():
    """Assemble every tagged scenario in a fixed, reproducible order."""
    rng = random.Random(SEED)
    add_case("01_smoke_basic", "smoke", block("""
ADD id=a1 title=standup dur=15 pri=70 start=0
ADD id=a2 title=review dur=30 pri=90 start=20
PLAN
INSPECT id=a1
REPORT
EXIT
"""), "Two adds, a greedy plan, one inspect and a rollup.")

    add_case("02_smoke_workflow", "smoke", block("""
ADD id=w1 title=design dur=60 pri=50 start=0
ADD id=w2 title=build dur=40 pri=78 start=30
UPDATE id=w1 progress=100
REMOVE id=w2
PLAN
REPORT
ROLLBACK n=1
INSPECT id=w2
EXIT
"""), "Complete, remove, plan and undo one step.")

    add_case("03_func_add_inspect", "functional", block("""
ADD id=t01 title=inbox dur=10 pri=20 start=0 tag=admin
ADD id=t02 title=focus dur=50 pri=95 start=30 tag=deep
ADD id=t03 title=standup dur=15 pri=60 start=75
ADD id=t04 title=review dur=25 pri=60 start=95 tag=deep
ADD id=t05 title=plan dur=5 pri=10 start=5 tag=admin
INSPECT id=t01
INSPECT id=t03
INSPECT id=t05
FILTER key=tag op=eq val=deep
EXIT
"""), "Five adds with default and explicit tags, then lookups.")

    add_case("04_func_update_fields", "functional", block("""
ADD id=u1 title=draft dur=20 pri=30 start=10 tag=ops
UPDATE id=u1 title=final dur=55
UPDATE id=u1 pri=88 tag=deep
UPDATE id=u1 start=140
UPDATE id=u1 progress=55
INSPECT id=u1
UPDATE id=u1 progress=100
INSPECT id=u1
UPDATE id=u1 progress=0
INSPECT id=u1
EXIT
"""), "Every mutable field plus the three status transitions.")

    add_case("05_func_remove_counts", "functional", block("""
ADD id=r1 title=alpha dur=20 pri=40 start=0
ADD id=r2 title=beta dur=30 pri=50 start=20
ADD id=r3 title=gamma dur=40 pri=60 start=60
REMOVE id=r2
PLAN
REMOVE id=r1
REPORT
REMOVE id=r3
PLAN
REPORT
EXIT
"""), "Removals shift plan packing and remaining counts.")

    add_case("06_func_plan_packing", "functional", block("""
ADD id=p1 title=low dur=30 pri=20 start=0
ADD id=p2 title=high dur=20 pri=95 start=15
ADD id=p3 title=mid dur=10 pri=60 start=5
ADD id=p4 title=late dur=15 pri=60 start=200
ADD id=p5 title=done dur=50 pri=100 start=0
UPDATE id=p5 progress=100
PLAN
FILTER key=status op=eq val=pending
EXIT
"""), "Priority ordering, cursor gaps, a late start and a done exclusion.")

    add_case("07_func_filter_numeric", "functional", block("""
ADD id=f1 title=one dur=10 pri=10 start=0 tag=ops
ADD id=f2 title=two dur=20 pri=40 start=100 tag=ops
ADD id=f3 title=three dur=30 pri=70 start=200 tag=study
ADD id=f4 title=four dur=40 pri=100 start=300 tag=study
FILTER key=pri op=eq val=40
FILTER key=pri op=ge val=70
FILTER key=pri op=lt val=40
FILTER key=dur op=gt val=20
FILTER key=start op=le val=100
FILTER key=progress op=eq val=0
EXIT
"""), "Numeric predicates across eq/ne/lt/le/gt/ge.")

    add_case("08_func_filter_text", "functional", block("""
ADD id=s1 title=alpha dur=10 pri=10 start=0 tag=ops
ADD id=s2 title=beta dur=10 pri=20 start=10 tag=study
ADD id=s3 title=gamma dur=10 pri=30 start=20 tag=ops
UPDATE id=s2 progress=45
UPDATE id=s3 progress=100
FILTER key=status op=eq val=pending
FILTER key=status op=eq val=active
FILTER key=status op=eq val=done
FILTER key=tag op=ne val=ops
FILTER key=title op=eq val=beta
FILTER key=title op=ge val=beta
EXIT
"""), "Status, tag and title predicates over mixed states.")

    add_case("09_func_report_stats", "functional", block("""
ADD id=m1 title=a dur=5 pri=10 start=0
ADD id=m2 title=b dur=10 pri=20 start=5
ADD id=m3 title=c dur=15 pri=30 start=15
ADD id=m4 title=d dur=20 pri=40 start=30
ADD id=m5 title=e dur=25 pri=50 start=50
ADD id=m6 title=f dur=60 pri=60 start=75
ADD id=m7 title=g dur=70 pri=70 start=135
UPDATE id=m1 progress=100
UPDATE id=m2 progress=20
REPORT
EXIT
"""), "Even and odd medians, percentile index and outlier detection.")

    add_case("10_func_rollback_chain", "functional", block("""
ADD id=b1 title=a dur=10 pri=10 start=0
ADD id=b2 title=b dur=10 pri=20 start=10
ADD id=b3 title=c dur=10 pri=30 start=20
UPDATE id=b1 progress=100
REMOVE id=b2
ROLLBACK n=2
INSPECT id=b1
INSPECT id=b2
ADD id=b4 title=d dur=10 pri=40 start=30
ROLLBACK n=3
REPORT
ROLLBACK n=99
EXIT
"""), "Chained undos, replay after truncation and a range error.")

    add_case("11_edge_empty", "boundary", block("""
PLAN
REPORT
FILTER key=pri op=ge val=0
ROLLBACK n=1
INSPECT id=ghost
REMOVE id=ghost
EXIT
"""), "Every query against an empty registry.")

    add_case("12_edge_thresholds", "boundary", block("""
ADD id=e1 title=min dur=1 pri=0 start=0
ADD id=e2 title=max dur=600 pri=100 start=10080
INSPECT id=e1
INSPECT id=e2
FILTER key=pri op=le val=0
FILTER key=pri op=lt val=100
FILTER key=pri op=eq val=100
FILTER key=dur op=ge val=600
UPDATE id=e1 progress=99
INSPECT id=e1
UPDATE id=e1 progress=100
INSPECT id=e1
PLAN
REPORT
EXIT
"""), "Exact boundary sweeps on pri, dur, start and progress.")
    add_case("13_edge_zero_neg_extremes", "boundary", block("""
ADD id=z1 title=zero dur=0 pri=0 start=0
ADD id=z2 title=neg dur=-5 pri=50 start=0
ADD id=z3 title=negpri dur=5 pri=-1 start=0
ADD id=z4 title=negstart dur=5 pri=50 start=-1
ADD id=z5 title=bigdur dur=601 pri=50 start=0
ADD id=z6 title=bigpri dur=5 pri=101 start=0
ADD id=z7 title=huge dur=5 pri=50 start=99999999999999999999
ADD id=z8 title=plus dur=+7 pri=+50 start=+3
INSPECT id=z8
UPDATE id=z8 progress=101
UPDATE id=z8 progress=-1
UPDATE id=z8 progress=100
ROLLBACK n=0
ROLLBACK n=-2
REPORT
EXIT
"""), "Signed extremes, zero bounds and oversized integers.")

    add_case("14_edge_single_and_ties", "boundary", block("""
ADD id=q3 title=tie dur=20 pri=50 start=40
ADD id=q1 title=tie dur=20 pri=50 start=0
ADD id=q2 title=tie dur=20 pri=50 start=20
ADD id=q4 title=short dur=5 pri=50 start=0
ADD id=q5 title=top dur=20 pri=51 start=0
PLAN
FILTER key=pri op=eq val=50
REMOVE id=q5
REPORT
EXIT
"""), "Identity tie-breaking on pri, dur and id plus a single-row state.")

    add_case("15_cf_early_exits", "control_flow", block("""
QUIT
ADD id=never title=ignored dur=10 pri=10 start=0
PLAN
REPORT
"""), "Immediate QUIT ignores every trailing command.")

    add_case("16_cf_loop_continue_break", "control_flow", block("""
  ADD id=k1 title=pad dur=10 pri=10 start=0  

ADD id=k2 title=pad2 dur=10 pri=20 start=10
\t
UPDATE id=k1 progress=0
UPDATE id=k1 progress=100
UPDATE id=k1 progress=50
FILTER key=status op=eq val=done
FILTER key=status op=ne val=done
UPDATE id=k2 progress=100
FILTER key=status op=eq val=done
FILTER key=pri op=ge val=15
PLAN
UPDATE id=k1 progress=0
PLAN
REPORT
UPDATE id=k1 progress=100
PLAN
REPORT
EXIT
"""), "Blank and padded lines with alternating branches each iteration.")

    add_case("17_err_syntax_args", "error_handling", block("""
ADD id=bad
ADD id
ADD id=x1 id=x2 title=t dur=10 pri=10 start=0
ADD id=x3 title=t dur=10 pri=10 start=0 colour=red
ADD id=x4 title=t dur=ten pri=10 start=0
add id=x5 title=lower dur=10 pri=10 start=0
PLAN threw=1
REPORT noise
FLY
REMOVE
ROLLBACK
UPDATE id=x5
ADD id=x6 title=ok dur=10 pri=10 start=0
INSPECT id=x6
EXIT
"""), "Malformed frames, duplicate keys, unknown key/command, then recovery.")

    add_case("18_err_domain_recovery", "error_handling", block("""
ADD id=d1 title=a dur=10 pri=10 start=0
ADD id=d1 title=b dur=10 pri=10 start=0
UPDATE id=missing progress=10
REMOVE id=missing
INSPECT id=missing
ROLLBACK n=5
ADD id=d2 title=b dur=10 pri=10 start=0
UPDATE id=d2 dur=0
UPDATE id=d2 pri=200
UPDATE id=d2 start=10081
UPDATE id=d2 tag=
REMOVE id=d1
ROLLBACK n=1
INSPECT id=d1
REPORT
EXIT
"""), "Duplicate, missing and range errors interleaved with valid recovery.")

    add_case("19_stress_scale", "stress", stress_scale(rng),
             "Seven hundred deterministic commands over a forty-id pool.")

    add_case("20_stress_adversarial_churn", "stress", stress_churn(rng),
             "Sixty interleaved create/update/remove/rollback/query cycles.")


def main():
    """Generate all cases and the manifest."""
    os.makedirs(CASE_DIR, exist_ok=True)
    build_all()
    seen = set()
    for case in CASES:
        if case["id"] in seen:
            raise SystemExit("duplicate case id: " + case["id"])
        seen.add(case["id"])
    if len(CASES) < 20 or len(CASES) > 24:
        raise SystemExit("case count out of range: %d" % len(CASES))
    tag_counts = {}
    for case in CASES:
        tag_counts[case["tag"]] = tag_counts.get(case["tag"], 0) + 1
    manifest = {
        "schema_version": "2.0",
        "task_id": "p108_scheduleplus",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(ROOT, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases tags=%s" % (len(CASES), sorted(tag_counts.items())))


if __name__ == "__main__":
    main()
