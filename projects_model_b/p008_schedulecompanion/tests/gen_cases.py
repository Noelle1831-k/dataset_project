"""Deterministic case generator for the ScheduleCompanion model-B cohort."""
import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
SEED = 7777


def task(tid, pri, dur, due, tag):
    return "ADD id=%s pri=%d dur=%d due=%d tag=%s" % (tid, pri, dur, due, tag)


def case_smoke_basic():
    return [
        task("alpha", 5, 60, 1, "focus"),
        task("beta", 2, 30, 12, "admin"),
        "FILTER",
        "REPORT",
        "PLAN budget=100",
        "EXIT",
    ]


def case_smoke_workflow():
    return [
        task("plan1", 4, 45, 3, "work"),
        task("plan2", 3, 120, 7, "work"),
        task("read1", 2, 25, 1, "study"),
        "UPDATE id=plan2 pri=5",
        "FILTER tag=work",
        "PLAN budget=180",
        "REPORT",
        "ROLLBACK steps=1",
        "REPORT",
        "QUIT",
    ]


def case_add_update():
    return [
        task("t1", 3, 40, 9, "work"),
        task("t2", 1, 20, 20, "home"),
        task("t3", 4, 90, 4, "study"),
        "UPDATE id=t1 pri=5",
        "UPDATE id=t2 dur=10",
        "UPDATE id=t3 due=0",
        "UPDATE id=t1 tag=focus due=30",
        "FILTER tag=focus",
        "REPORT",
    ]


def case_remove_lookup():
    return [
        task("r1", 4, 30, 2, "work"),
        task("r2", 3, 60, 5, "work"),
        task("r3", 2, 15, 1, "home"),
        task("r4", 5, 120, 8, "study"),
        "REMOVE id=r2",
        "FILTER tag=work",
        "REMOVE id=r4",
        "REPORT",
        "PLAN budget=60",
    ]


def case_plan_packing():
    return [
        task("p1", 5, 60, 0, "work"),
        task("p2", 4, 50, 2, "work"),
        task("p3", 3, 30, 3, "work"),
        task("p4", 2, 10, 6, "work"),
        task("p5", 1, 200, 20, "work"),
        "PLAN budget=100",
        "PLAN budget=240",
        "REPORT",
    ]


def case_filter_predicates():
    return [
        task("f1", 1, 20, 0, "a"),
        task("f2", 2, 25, 5, "a"),
        task("f3", 3, 35, 11, "b"),
        task("f4", 5, 50, 30, "b"),
        task("f5", 4, 75, 2, "c"),
        "FILTER pri_min=4",
        "FILTER due_max=2",
        "FILTER tag=b",
        "FILTER pri_min=3 due_max=11 tag=a",
        "FILTER pri_min=5 due_max=0 tag=zzz",
        "FILTER",
    ]


def case_report_metrics():
    return [
        task("m1", 2, 10, 1, "x"),
        task("m2", 3, 20, 2, "x"),
        task("m3", 4, 40, 3, "y"),
        task("m4", 5, 80, 4, "y"),
        "REPORT",
        "UPDATE id=m1 dur=480",
        "UPDATE id=m2 dur=5",
        "REPORT",
        "REMOVE id=m4",
        "REMOVE id=m3",
        "REPORT",
    ]


def case_rollback_chain():
    return [
        task("c1", 3, 30, 4, "chain"),
        task("c2", 4, 45, 8, "chain"),
        "UPDA" + "TE id=c1 pri=5",
        "REMOVE id=c2",
        "ROLLBACK steps=1",
        "REPORT",
        "ROLLBACK steps=1",
        "ROLLBACK steps=1",
        "REPORT",
        "ROLLBACK steps=1",
        "PLAN budget=50",
    ]


def case_ranking_ties():
    return [
        task("aa", 3, 60, 10, "tie"),
        task("bb", 3, 60, 10, "tie"),
        task("cc", 3, 60, 10, "tie"),
        task("dd", 3, 52, 12, "tie"),
        task("ee", 3, 60, 11, "tie"),
        task("ff", 4, 100, 40, "tie"),
        "REPORT",
        "FILTER tag=tie",
        "PLAN budget=400",
    ]


def case_cross_state():
    return [
        task("s1", 2, 25, 6, "alpha"),
        task("s2", 5, 35, 0, "alpha"),
        task("s3", 3, 60, 14, "beta"),
        "UPDATE id=s3 pri=5 due=1",
        "PLAN budget=70",
        "REMOVE id=s2",
        "FILTER tag=alpha",
        "UPDATE id=s1 dur=10 tag=beta",
        "REPORT",
        "PLAN budget=40",
        "REMOVE id=s3",
        "REPORT",
    ]


def case_edge_empty():
    return ["", "   ", "FILTER", "PLAN budget=5", "REPORT", "REMOVE id=none", "FILTER tag=x", "EXIT"]


def case_edge_thresholds():
    return [
        task("lo", 1, 5, 0, "edge"),
        task("hi", 5, 480, 365, "edge"),
        task("mid", 3, 240, 50, "edge"),
        "FILTER pri_min=1 due_max=365",
        "FILTER pri_min=5 due_max=0",
        "FILTER due_max=364",
        "PLAN budget=5",
        "PLAN budget=2400",
        "UPDATE id=lo pri=5 dur=480 due=365",
        "REPORT",
    ]


def case_edge_zero_neg_extremes():
    return [
        task("z1", 1, 5, 0, "z"),
        task("z2", 5, 480, 365, "z"),
        "PLAN budget=5",
        "PLAN budget=2400",
        "UPDATE id=z2 due=0",
        "REPORT",
        "ROLLBACK steps=1",
        "ROLLBACK steps=2",
        "REPORT",
    ]


def case_edge_single_and_ties():
    return [
        task("only", 5, 5, 0, "one"),
        "REPORT",
        "FILTER",
        "PLAN budget=5",
        "UPDATE id=only pri=3",
        "REPORT",
        "REMOVE id=only",
        "REPORT",
        "PLAN budget=10",
    ]


def case_cf_early_exits():
    return [
        task("e1", 4, 30, 1, "early"),
        "REPORT",
        "EXIT",
        "ADD id=ghost pri=5 dur=10 due=0 tag=ghost",
        "REPORT",
    ]


def case_cf_loop_continue_break():
    return [
        "",
        task("l1", 5, 70, 3, "loop"),
        "",
        task("l2", 4, 60, 5, "loop"),
        task("l3", 2, 12, 9, "loop"),
        "PLAN budget=80",
        "PLAN budget=150",
        "PLAN budget=300",
        "FILTER due_max=4",
        "FILTER due_max=3",
        "ROLLBACK steps=1",
        "ADD id=l4 pri=3 dur=33 due=0 tag=loop",
        "PLAN budget=68",
        "REPORT",
    ]


def case_err_syntax_args():
    return [
        "ADD id=x1 pri=3 dur=30",
        "ADD id=x2 pri=three dur=20 due=1 tag=w",
        "ADD id=x3 pri=9 dur=20 due=1 tag=w",
        "ADD id=x4 pri=0 dur=20 due=1 tag=w",
        "ADD id=x5 dur=20 due=1 tag=w",
        "ADD id=x6 pri=2 dur=20 due=1 tag=w extra=1",
        "ADD id=x7 pri=2 pri=4 dur=20 due=1 tag=w",
        "ADD id=x8 pri=2 dur=20 due=999 tag=w",
        "ADD id=x9 pri=2 dur=20 due=1 tag=wo rk",
        "FROBNICATE x=1",
        "PLAN",
        "PLAN budget=4",
        "PLAN budget=2401",
        "REPORT extra",
        "ROLLBACK steps=0",
        task("ok1", 2, 20, 1, "w"),
        "FILTER",
    ]


def case_err_domain_recovery():
    return [
        task("d1", 3, 30, 2, "d"),
        task("d1", 5, 15, 0, "d"),
        "UPDATE id=missing pri=4",
        "REMOVE id=missing",
        "ROLLBACK steps=9",
        "UPDATE id=d1 pri=6",
        "UPDATE id=d1 due=400",
        "UPDATE id=d1",
        "FILTER due_max=999",
        "ADD id=d2 pri=2 dur=44 due=4 tag=d",
        "UPDATE id=d2 dur=4800",
        "UPDATE id=d2 dur=480",
        "PLAN budget=500",
        "REPORT",
    ]


def make_stress_scale(rng):
    lines = []
    added = []
    serial = 0
    for step in range(620):
        roll = rng.randrange(100)
        if roll < 52 or not added:
            serial += 1
            tid = "k%04d" % serial
            lines.append(task(tid, rng.randint(1, 5), rng.randint(5, 240),
                              rng.randint(0, 60), "g%d" % rng.randint(1, 4)))
            added.append(tid)
        elif roll < 70:
            tid = rng.choice(added)
            lines.append("UPDATE id=%s pri=%d dur=%d due=%d" % (
                tid, rng.randint(1, 5), rng.randint(5, 240), rng.randint(0, 60)))
        elif roll < 80:
            tid = added.pop(rng.randrange(len(added)))
            lines.append("REMOVE id=%s" % tid)
        elif roll < 90:
            lines.append("FILTER pri_min=%d due_max=%d" % (rng.randint(1, 5), rng.randint(0, 60)))
        else:
            lines.append("PLAN budget=%d" % rng.randint(5, 900))
    return lines + ["REPORT", "PLAN budget=1200", "EXIT"]


def make_stress_churn(rng):
    lines = []
    added = []
    serial = 0
    for cycle in range(18):
        for move in range(8):
            serial += 1
            tid = "q%03d" % serial
            lines.append(task(tid, rng.randint(1, 5), rng.randint(5, 120),
                              rng.randint(0, 30), "c%d" % rng.randint(1, 3)))
            added.append(tid)
        if added:
            lines.append("UPDATE id=%s pri=%d" % (rng.choice(added), rng.randint(1, 5)))
            lines.append("REMOVE id=%s" % added.pop(rng.randrange(len(added))))
        lines.append("ROLLBACK steps=%d" % rng.randint(1, 4))
        lines.append("PLAN budget=%d" % rng.randint(20, 400))
        lines.append("FILTER tag=c%d" % rng.randint(1, 3))
        lines.append("REPORT")
        if added:
            lines.append("REMOVE id=%s" % added.pop(rng.randrange(len(added))))
    return lines + ["ROLLBACK steps=5", "REPORT", "EXIT"]


BUILDERS = [
    ("01_smoke_basic", "smoke", "basic add/filter/report/plan/exit path", case_smoke_basic),
    ("02_smoke_workflow", "smoke", "update, filtered plan, rollback and quit", case_smoke_workflow),
    ("03_func_add_update", "functional", "partial updates across every field", case_add_update),
    ("04_func_remove_lookup", "functional", "indexed removal with remaining counts", case_remove_lookup),
    ("05_func_plan_packing", "functional", "greedy packing skips oversized tasks and continues", case_plan_packing),
    ("06_func_filter_predicates", "functional", "AND-combined predicates and empty match sets", case_filter_predicates),
    ("07_func_report_metrics", "functional", "median/p90 rollups across odd and even counts", case_report_metrics),
    ("08_func_rollback_chain", "functional", "repeated rollbacks walk the journal backwards", case_rollback_chain),
    ("09_func_ranking_ties", "functional", "score ties resolved by due, dur then id", case_ranking_ties),
    ("10_func_cross_state", "functional", "metrics stay correct after interleaved mutations", case_cross_state),
    ("11_edge_empty", "boundary", "empty registry with blank lines and no-match filters", case_edge_empty),
    ("12_edge_thresholds", "boundary", "inclusive bounds for pri, dur, due, budget and filters", case_edge_thresholds),
    ("13_edge_zero_neg_extremes", "boundary", "zero-day deadlines and maximal durations", case_edge_zero_neg_extremes),
    ("14_edge_single_and_ties", "boundary", "single-record lifecycle and budget edge", case_edge_single_and_ties),
    ("15_cf_early_exits", "control_flow", "EXIT short-circuits any trailing commands", case_cf_early_exits),
    ("16_cf_loop_continue_break", "control_flow", "continue-on-skip planning plus blank-line guards", case_cf_loop_continue_break),
    ("17_err_syntax_args", "error_handling", "syntax/type/range/duplicate-key rejects then recovery", case_err_syntax_args),
    ("18_err_domain_recovery", "error_handling", "duplicate, missing-id and rollback-range rejects with recovery", case_err_domain_recovery),
]


def main():
    rng = random.Random(SEED)
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for cid, tag, description, builder in BUILDERS:
        lines = builder()
        write_case(entries, cid, tag, description, lines)
    for cid, tag, description in (
        ("19_stress_scale", "stress", "620 deterministic mixed commands"),
        ("20_stress_adversarial_churn", "stress", "interleaved create/update/remove/rollback cycles"),
    ):
        lines = make_stress_scale(rng) if cid.startswith("19") else make_stress_churn(rng)
        write_case(entries, cid, tag, description, lines)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p008_schedulecompanion",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")
    print("generated %d cases" % len(entries))


def write_case(entries, cid, tag, description, lines):
    text = "\n".join(lines) + "\n"
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    entries.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


if __name__ == "__main__":
    main()
