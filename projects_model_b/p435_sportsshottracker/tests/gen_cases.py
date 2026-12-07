"""Deterministic case generator for SportsShotTracker (seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
CASES_DIR = os.path.join(HERE, "cases")
RNG = random.Random(7777)

TYPES = ["two", "three", "free", "lateral", "penalty"]
OUTCOMES = ["made", "missed"]
SPORTS = ["basketball", "hockey", "soccer"]


def emit(rows):
    """Join command rows with newlines."""
    return "\n".join(rows) + "\n"


def case_smoke_basic():
    return emit([
        "REGISTER id=kobe name=kobe sport=basketball",
        "REGISTER id=mia name=mia sport=soccer",
        "LOG shot=1 athlete=kobe type=three dist=720 outcome=made",
        "LOG shot=2 athlete=kobe type=two dist=310 outcome=missed",
        "LOG shot=3 athlete=mia type=penalty dist=1100 outcome=made",
        "REPORT athlete=kobe",
        "LEADERBOARD metric=acc top=2",
        "EXIT",
    ])


def case_smoke_workflow():
    return emit([
        "REGISTER id=ana name=ana sport=hockey",
        "LOG shot=10 athlete=ana type=lateral dist=450 outcome=made",
        "LOG shot=11 athlete=ana type=free dist=220 outcome=missed",
        "UPDATE shot=11 outcome=made",
        "REPORT athlete=ana",
        "REMOVE shot=10",
        "ROLLBACK steps=1",
        "REPORT athlete=ana",
        "LEADERBOARD metric=made top=1",
        "EXIT",
    ])


def case_func_registry():
    return emit([
        "REGISTER id=a1 name=alice sport=basketball",
        "REGISTER id=a2 name=bob sport=hockey",
        "REGISTER id=a3 name=carol sport=soccer",
        "REGISTER id=a1 name=alice2 sport=hockey",
        "LOG shot=1 athlete=a1 type=two dist=120 outcome=made",
        "LOG shot=2 athlete=a2 type=three dist=640 outcome=missed",
        "LOG shot=3 athlete=ghost type=free dist=90 outcome=made",
        "LOG shot=1 athlete=a3 type=penalty dist=990 outcome=made",
        "REPORT athlete=a2",
        "REPORT athlete=a1 min_dist=100 max_dist=200",
        "EXIT",
    ])


def case_func_update_remove():
    return emit([
        "REGISTER id=u1 name=uma sport=hockey",
        "LOG shot=1 athlete=u1 type=two dist=300 outcome=missed",
        "LOG shot=2 athlete=u1 type=three dist=810 outcome=made",
        "LOG shot=3 athlete=u1 type=free dist=150 outcome=made",
        "UPDATE shot=1 outcome=made",
        "UPDATE shot=2 dist=900",
        "UPDATE shot=2 dist=950 outcome=missed",
        "UPDATE shot=9 outcome=made",
        "UPDATE shot=3 dist=0",
        "REMOVE shot=1",
        "REPORT athlete=u1",
        "REMOVE shot=2",
        "ROLLBACK steps=2",
        "REPORT athlete=u1",
        "EXIT",
    ])


def case_func_rollback_chain():
    return emit([
        "REGISTER id=r1 name=rita sport=basketball",
        "LOG shot=1 athlete=r1 type=lateral dist=400 outcome=made",
        "LOG shot=2 athlete=r1 type=free dist=80 outcome=missed",
        "LOG shot=3 athlete=r1 type=three dist=700 outcome=made",
        "ROLLBACK steps=2",
        "REPORT athlete=r1",
        "ROLLBACK steps=2",
        "REPORT athlete=r1",
        "REGISTER id=r2 name=rod sport=soccer",
        "LOG shot=4 athlete=r2 type=penalty dist=1100 outcome=made",
        "ROLLBACK steps=3",
        "LEADERBOARD metric=volume top=5",
        "EXIT",
    ])


def case_func_accuracy():
    return emit([
        "REGISTER id=m1 name=max sport=basketball",
        "LOG shot=1 athlete=m1 type=two dist=100 outcome=made",
        "LOG shot=2 athlete=m1 type=two dist=250 outcome=made",
        "LOG shot=3 athlete=m1 type=three dist=700 outcome=missed",
        "LOG shot=4 athlete=m1 type=free dist=50 outcome=made",
        "LOG shot=5 athlete=m1 type=three dist=800 outcome=missed",
        "LOG shot=6 athlete=m1 type=three dist=900 outcome=made",
        "REPORT athlete=m1",
        "REPORT athlete=m1 outcome=made",
        "REPORT athlete=m1 type=three",
        "REPORT athlete=m1 min_dist=0 max_dist=120",
        "LEADERBOARD metric=acc top=1",
        "EXIT",
    ])


def case_func_filters():
    return emit([
        "REGISTER id=f1 name=fay sport=soccer",
        "LOG shot=1 athlete=f1 type=free dist=60 outcome=made",
        "LOG shot=2 athlete=f1 type=two dist=180 outcome=missed",
        "LOG shot=3 athlete=f1 type=three dist=620 outcome=made",
        "LOG shot=4 athlete=f1 type=lateral dist=1000 outcome=made",
        "LOG shot=5 athlete=f1 type=penalty dist=1300 outcome=missed",
        "REPORT athlete=f1 min_dist=180 max_dist=1000",
        "REPORT athlete=f1 outcome=made type=three",
        "REPORT athlete=f1 min_dist=500",
        "REPORT athlete=f1 max_dist=17",
        "REPORT athlete=f1 type=two outcome=missed",
        "LEADERBOARD metric=made top=3 sport=soccer",
        "EXIT",
    ])


def case_func_hotspots():
    return emit([
        "REGISTER id=h1 name=hal sport=basketball",
        "LOG shot=1 athlete=h1 type=two dist=100 outcome=made",
        "LOG shot=2 athlete=h1 type=two dist=140 outcome=made",
        "LOG shot=3 athlete=h1 type=two dist=260 outcome=made",
        "LOG shot=4 athlete=h1 type=two dist=280 outcome=made",
        "LOG shot=5 athlete=h1 type=three dist=450 outcome=made",
        "LOG shot=6 athlete=h1 type=three dist=500 outcome=missed",
        "LOG shot=7 athlete=h1 type=three dist=610 outcome=made",
        "LOG shot=8 athlete=h1 type=three dist=640 outcome=made",
        "REPORT athlete=h1",
        "REGISTER id=h2 name=hop sport=hockey",
        "LOG shot=9 athlete=h2 type=free dist=30 outcome=missed",
        "LOG shot=10 athlete=h2 type=free dist=500 outcome=missed",
        "REPORT athlete=h2",
        "REPORT athlete=h2 outcome=made",
        "LEADERBOARD metric=acc top=2",
        "EXIT",
    ])


def case_func_leaderboard_ties():
    return emit([
        "REGISTER id=a1 name=ann sport=basketball",
        "REGISTER id=a2 name=ben sport=hockey",
        "REGISTER id=a3 name=cat sport=hockey",
        "REGISTER id=a4 name=dan sport=soccer",
        "LOG shot=1 athlete=a1 type=two dist=200 outcome=made",
        "LOG shot=2 athlete=a1 type=two dist=300 outcome=made",
        "LOG shot=3 athlete=a1 type=two dist=400 outcome=missed",
        "LOG shot=4 athlete=a1 type=two dist=500 outcome=missed",
        "LOG shot=5 athlete=a2 type=two dist=250 outcome=made",
        "LOG shot=6 athlete=a2 type=two dist=350 outcome=missed",
        "LOG shot=7 athlete=a3 type=two dist=600 outcome=made",
        "LOG shot=8 athlete=a3 type=two dist=700 outcome=missed",
        "LOG shot=9 athlete=a4 type=three dist=800 outcome=made",
        "LOG shot=10 athlete=a4 type=three dist=850 outcome=missed",
        "LOG shot=11 athlete=a4 type=three dist=870 outcome=made",
        "LOG shot=12 athlete=a4 type=three dist=900 outcome=missed",
        "LOG shot=13 athlete=a4 type=three dist=950 outcome=missed",
        "LOG shot=14 athlete=a4 type=three dist=990 outcome=missed",
        "LEADERBOARD metric=acc top=5",
        "LEADERBOARD metric=made top=2",
        "LEADERBOARD metric=volume top=3",
        "LEADERBOARD metric=acc top=2 sport=hockey",
        "EXIT",
    ])


def case_func_cross_state():
    return emit([
        "REGISTER id=x1 name=xena sport=basketball",
        "REGISTER id=x2 name=xavi sport=soccer",
        "LOG shot=1 athlete=x1 type=two dist=220 outcome=made",
        "LOG shot=2 athlete=x1 type=three dist=750 outcome=missed",
        "LOG shot=3 athlete=x2 type=penalty dist=1200 outcome=made",
        "UPDATE shot=2 outcome=made dist=760",
        "LEADERBOARD metric=acc top=2",
        "REMOVE shot=1",
        "ROLLBACK steps=2",
        "REPORT athlete=x1",
        "REPORT athlete=x2",
        "UPDATE shot=2 outcome=missed",
        "LEADERBOARD metric=made top=3",
        "REMOVE shot=3",
        "ROLLBACK steps=1",
        "REPORT athlete=x2 min_dist=1000",
        "EXIT",
    ])


def case_edge_empty():
    return emit([
        "",
        "   ",
        "\t",
        "EXIT",
        "REGISTER id=never name=never sport=soccer",
    ])


def case_edge_thresholds():
    rows = ["REGISTER id=t1 name=t1 sport=basketball"]
    pattern = ["made", "missed", "missed", "missed", "made"]
    for idx, outcome in enumerate(pattern, start=1):
        rows.append("LOG shot={} athlete=t1 type=two dist={} outcome={}".format(idx, 100 * idx, outcome))
    rows += ["REPORT athlete=t1", "REGISTER id=t2 name=t2 sport=hockey"]
    for idx, outcome in enumerate(["made", "missed", "missed", "missed", "missed"], start=6):
        rows.append("LOG shot={} athlete=t2 type=two dist={} outcome={}".format(idx, 100 * idx, outcome))
    rows += ["REPORT athlete=t2", "REGISTER id=t3 name=t3 sport=soccer"]
    for idx in range(11, 16):
        rows.append("LOG shot={} athlete=t3 type=free dist=150 outcome=made".format(idx))
    rows += ["REPORT athlete=t3", "REGISTER id=t4 name=t4 sport=basketball"]
    for idx in range(16, 20):
        rows.append("LOG shot={} athlete=t4 type=three dist=600 outcome=missed".format(idx))
    rows += ["REPORT athlete=t4", "REGISTER id=t5 name=t5 sport=hockey"]
    for idx, outcome in enumerate(["made", "made", "made", "missed", "missed", "missed", "missed", "missed"], start=20):
        rows.append("LOG shot={} athlete=t5 type=two dist=200 outcome={}".format(idx, outcome))
    rows += [
        "REPORT athlete=t5",
        "REGISTER id=t6 name=t6 sport=basketball",
        "REPORT athlete=t6 min_dist=0 max_dist=0",
        "REPORT athlete=t6 min_dist=150 max_dist=150",
        "LOG shot=30 athlete=t6 type=two dist=149 outcome=made",
        "LOG shot=31 athlete=t6 type=two dist=150 outcome=made",
        "LOG shot=32 athlete=t6 type=two dist=599 outcome=made",
        "LOG shot=33 athlete=t6 type=two dist=600 outcome=made",
        "REPORT athlete=t6",
        "REPORT athlete=t6 min_dist=150 max_dist=150",
        "REPORT athlete=t6 min_dist=151",
        "REPORT athlete=t6 max_dist=149",
        "LEADERBOARD metric=acc top=3",
        "EXIT",
    ]
    return emit(rows)


def case_edge_extremes():
    return emit([
        "REGISTER id=z1 name=zed sport=soccer",
        "LOG shot=1 athlete=z1 type=free dist=0 outcome=made",
        "LOG shot=1000000 athlete=z1 type=penalty dist=9999 outcome=made",
        "REPORT athlete=z1",
        "LOG shot=2 athlete=z1 type=three dist=10000 outcome=made",
        "LOG shot=3 athlete=z1 type=three dist=-1 outcome=made",
        "LOG shot=0 athlete=z1 type=two dist=10 outcome=made",
        "LOG shot=1000001 athlete=z1 type=two dist=10 outcome=made",
        "REPORT athlete=z1 min_dist=9999 max_dist=100",
        "REPORT athlete=z1 min_dist=10000",
        "LEADERBOARD metric=acc top=0",
        "LEADERBOARD metric=acc top=51",
        "LEADERBOARD metric=made top=1000000",
        "ROLLBACK steps=0",
        "ROLLBACK steps=65",
        "REGISTER id=abcdefghijklmnopqrstuvwxy name=n sport=soccer",
        "REGISTER id=z2 name=abcdefghijklmnopqrstuvwxy sport=soccer",
        "REGISTER id=z2 name=ok sport=curling",
        "REPORT athlete=missing",
        "REPORT athlete=z1 outcome=blocked",
        "REPORT athlete=z1 type=three outcome=made",
        "EXIT",
    ])


def case_edge_single_ties():
    return emit([
        "REGISTER id=s1 name=solo sport=hockey",
        "LOG shot=42 athlete=s1 type=lateral dist=333 outcome=made",
        "REPORT athlete=s1",
        "REPORT athlete=s1 outcome=missed",
        "LEADERBOARD metric=acc top=1",
        "LEADERBOARD metric=volume top=50",
        "REGISTER id=s2 name=second sport=hockey",
        "LOG shot=43 athlete=s2 type=lateral dist=333 outcome=missed",
        "LEADERBOARD metric=made top=2",
        "LEADERBOARD metric=volume top=2",
        "LEADERBOARD metric=acc top=2",
        "EXIT",
    ])


def case_cf_early_exits():
    return emit([
        "REGISTER id=q1 name=quinn sport=basketball",
        "LOG shot=1 athlete=q1 type=two dist=210 outcome=made",
        "EXIT",
        "LOG shot=2 athlete=q1 type=two dist=900 outcome=missed",
        "REPORT athlete=q1",
        "LEADERBOARD metric=acc top=9",
    ])


def case_cf_loop_continue():
    return emit([
        "",
        "REGISTER id=c1 name=cleo sport=soccer",
        "",
        "LOG shot=1 athlete=c1 type=penalty dist=1100 outcome=made",
        "   ",
        "LOG shot=2 athlete=c1 type=penalty dist=1150 outcome=missed",
        "UPDATE shot=2 outcome=made",
        "REMOVE shot=1",
        "REPORT athlete=c1",
        "QUIT",
        "LOG shot=3 athlete=c1 type=free dist=20 outcome=made",
    ])


def case_err_syntax():
    return emit([
        "REGISTER",
        "REGISTER id=a",
        "REGISTER id=a name=ana",
        "REGISTER id=a name=ana sport=basketball extra=1",
        "LOG shot=1 athlete=a type=two dist=abc outcome=made",
        "LOG shot=1 athlete=a type=two dist outcome=made",
        "LOG shot=1 athlete=a type=two dist=10 outcome=made outcome=missed",
        "register id=b name=bob sport=hockey",
        "FROBNICATE id=b",
        "REGISTER id=a name=ana sport=basketball",
        "LOG shot=1 athlete=a type=two dist=10 outcome=made",
        "REPORT athlete=a",
        "EXIT",
    ])


def case_err_recovery():
    return emit([
        "ROLLBACK steps=1",
        "REGISTER id=e1 name=eve sport=basketball",
        "REGISTER id=e1 name=eve2 sport=hockey",
        "ROLLBACK steps=2",
        "LOG shot=1 athlete=e1 type=two dist=100 outcome=made",
        "LOG shot=5 athlete=ghost type=two dist=100 outcome=made",
        "LOG shot=1 athlete=e1 type=two dist=100 outcome=made",
        "UPDATE shot=9 outcome=made",
        "UPDATE shot=1",
        "REMOVE shot=9",
        "REPORT athlete=e1",
        "LOG shot=2 athlete=e1 type=three dist=700 outcome=missed",
        "UPDATE shot=2 outcome=made dist=710",
        "REMOVE shot=1",
        "ROLLBACK steps=3",
        "REPORT athlete=e1",
        "LEADERBOARD metric=acc top=2",
        "EXIT",
    ])


def case_stress_scale():
    rows = []
    for idx in range(1, 41):
        rows.append("REGISTER id=a{:02d} name=n{:02d} sport={}".format(idx, idx, SPORTS[idx % 3]))
    for idx in range(1, 501):
        athlete = "a{:02d}".format(RNG.randint(1, 40))
        rows.append("LOG shot={} athlete={} type={} dist={} outcome={}".format(
            idx, athlete, TYPES[idx % 5], RNG.randint(0, 999), OUTCOMES[RNG.randint(0, 1)]))
        if idx % 25 == 0:
            rows.append("REPORT athlete={}".format(athlete))
    for idx in range(8):
        rows.append("LEADERBOARD metric={} top={} sport={}".format(
            ["acc", "made", "volume"][idx % 3], 3 + idx, SPORTS[idx % 3]))
    rows.append("LEADERBOARD metric=acc top=10")
    rows.append("EXIT")
    return emit(rows)


def case_stress_churn():
    rows = []
    for idx in range(1, 5):
        rows.append("REGISTER id=k{} name=k{} sport={}".format(idx, idx, SPORTS[idx % 3]))
    live = []
    next_id = 1
    for step in range(240):
        pick = RNG.randint(1, 100)
        athlete = "k{}".format(RNG.randint(1, 4))
        if pick <= 58 or not live:
            rows.append("LOG shot={} athlete={} type={} dist={} outcome={}".format(
                next_id, athlete, TYPES[RNG.randint(0, 4)], RNG.randint(0, 999), OUTCOMES[RNG.randint(0, 1)]))
            live.append(next_id)
            next_id += 1
        elif pick <= 72:
            target = live[RNG.randint(0, len(live) - 1)]
            if RNG.randint(0, 1) == 0:
                rows.append("UPDATE shot={} dist={}".format(target, RNG.randint(0, 999)))
            else:
                rows.append("UPDATE shot={} outcome={}".format(target, OUTCOMES[RNG.randint(0, 1)]))
        elif pick <= 82:
            target = live[RNG.randint(0, len(live) - 1)]
            rows.append("REMOVE shot={}".format(target))
            live.remove(target)
        elif pick <= 90:
            rows.append("ROLLBACK steps={}".format(RNG.randint(1, 3)))
        elif pick <= 96:
            rows.append("REPORT athlete={} min_dist={}".format(athlete, RNG.randint(0, 400)))
        else:
            rows.append("LEADERBOARD metric={} top={}".format(
                ["acc", "made", "volume"][RNG.randint(0, 2)], RNG.randint(1, 5)))
        if step % 20 == 0:
            rows.append("LOG shot=0 athlete=ghost type=two dist=10 outcome=made")
            rows.append("UPDATE shot=999999 outcome=made")
    rows.append("REPORT athlete=k1")
    rows.append("LEADERBOARD metric=acc top=4")
    rows.append("EXIT")
    return emit(rows)


CASES = [
    ("01_smoke_basic", "smoke", "register two athletes, log shots, report and rank", case_smoke_basic),
    ("02_smoke_workflow", "smoke", "update, remove and rollback round trip", case_smoke_workflow),
    ("03_func_registry", "functional", "registry uniqueness and athlete ownership checks", case_func_registry),
    ("04_func_update_remove", "functional", "field updates, removals and two-step rollback", case_func_update_remove),
    ("05_func_rollback_chain", "functional", "multi-step rollback chains across registrations", case_func_rollback_chain),
    ("06_func_accuracy", "functional", "accuracy, mean, median and p90 rollups", case_func_accuracy),
    ("07_func_filters", "functional", "type, outcome and distance-range predicates", case_func_filters),
    ("08_func_hotspots", "functional", "hot-zone bands and made-only filtering", case_func_hotspots),
    ("09_func_leaderboard_ties", "functional", "multi-key leaderboard tie-breaking", case_func_leaderboard_ties),
    ("10_func_cross_state", "functional", "interleaved mutation, rollback and report state", case_func_cross_state),
    ("11_edge_empty", "boundary", "blank lines and immediate exit", case_edge_empty),
    ("12_edge_thresholds", "boundary", "alert and zone threshold sweeps", case_edge_thresholds),
    ("13_edge_zero_neg_extremes", "boundary", "zero, max and out-of-range tokens", case_edge_extremes),
    ("14_edge_single_and_ties", "boundary", "single-shot athletes and equal metrics", case_edge_single_ties),
    ("15_cf_early_exits", "control_flow", "EXIT short-circuits remaining input", case_cf_early_exits),
    ("16_cf_loop_continue", "control_flow", "blank-line skipping and QUIT termination", case_cf_loop_continue),
    ("17_err_syntax_args", "error_handling", "malformed tokens followed by valid recovery", case_err_syntax),
    ("18_err_domain_recovery", "error_handling", "domain errors followed by recovery commands", case_err_recovery),
    ("19_stress_scale", "stress", "500 shots across 40 athletes with reports", case_stress_scale),
    ("20_stress_adversarial_churn", "stress", "interleaved create/update/remove/rollback churn", case_stress_churn),
]


def main():
    """Write every case input plus the manifest."""
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = []
    for order, (case_id, tag, desc, builder) in enumerate(CASES, start=1):
        in_file = "cases/{}.in".format(case_id)
        with open(os.path.join(HERE, in_file), "w", encoding="utf-8") as handle:
            handle.write(builder())
        timeout = 3000 if tag == "stress" else 2000
        cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": in_file,
            "out_file": "cases/{}.out".format(case_id),
            "expected_exit_code": 0,
            "timeout_ms": timeout,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p435_sportsshottracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated {} cases".format(len(cases)))


if __name__ == "__main__":
    main()
