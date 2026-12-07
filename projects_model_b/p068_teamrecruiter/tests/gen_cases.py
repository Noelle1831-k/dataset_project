"""Deterministic TeamRecruiter case generator (fixed seed 7777)."""
import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
MANIFEST = os.path.join(ROOT, "manifest.json")
RNG = random.Random(7777)
ENTRIES = []


def sign(pid, name, role, age, skill, potential, fee):
    return "SIGN id=%s name=%s role=%s age=%d skill=%d potential=%d fee=%d" % (
        pid, name, role, age, skill, potential, fee
    )


def add(case_id, tag, lines, description):
    """Write one input case and append its manifest entry."""
    text = "\n".join(lines) + "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="ascii") as handle:
        handle.write(text)
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def basic_cases():
    add("01_smoke_basic", "smoke", [
        "INIT budget=100000 slots=4",
        "REPORT",
        sign("p001", "Ava", "GUARD", 22, 70, 85, 12000),
        "REPORT",
        "EXIT",
    ], "Initialize, audit an empty club, sign one athlete, audit again.")
    add("02_smoke_workflow", "smoke", [
        "INIT budget=90000 slots=4",
        sign("p101", "Blair", "WING", 20, 64, 90, 9000),
        "TRAIN id=p101 gain=4",
        "SHORTLIST sort=score limit=2",
        "RELEASE id=p101",
        "ROLLBACK steps=2",
        "REPORT",
        "QUIT",
    ], "End-to-end sign, train, shortlist, release, rollback and report.")


def functional_cases():
    add("03_func_scout_sign", "functional", [
        "INIT budget=60000 slots=5",
        sign("g01", "Gale", "guard", 19, 55, 92, 15000),
        sign("w01", "Wren", "WING", 26, 78, 60, 21000),
        sign("p01", "Page", "POST", 33, 88, 40, 18000),
        "SIGN id=g01 name=Gale role=GUARD age=19 skill=55 potential=92 fee=15000",
        "SHORTLIST role=GUARD min_skill=50",
        "REPORT",
        "EXIT",
    ], "Every sign validation branch, role filter and duplicate rejection.")
    add("04_func_training", "functional", [
        "INIT budget=50000 slots=3",
        sign("t01", "Tess", "WING", 18, 60, 95, 10000),
        "TRAIN id=t01 gain=6",
        "TRAIN id=t01 gain=1",
        "SHORTLIST sort=skill order=desc",
        "REPORT",
        "EXIT",
    ], "Training cost, score recomputation and capped growth near 99.")
    add("05_func_release_refund", "functional", [
        "INIT budget=30000 slots=3",
        sign("r01", "Rex", "POST", 24, 72, 70, 16000),
        sign("r02", "Ria", "GUARD", 21, 68, 80, 9000),
        "RELEASE id=r01",
        "REPORT",
        "RELEASE id=r02",
        "SHORTLIST",
        "EXIT",
    ], "Quarter-fee refunds and aggregate changes after releases.")
    add("06_func_rollback_chain", "functional", [
        "INIT budget=80000 slots=4",
        sign("c01", "Cora", "GUARD", 23, 66, 77, 11000),
        "TRAIN id=c01 gain=3",
        sign("c02", "Cato", "WING", 28, 81, 55, 17000),
        "RELEASE id=c02",
        "ROLLBACK steps=1",
        "ROLLBACK steps=2",
        "ROLLBACK steps=1",
        "REPORT",
        "EXIT",
    ], "Nested rollback chain restores the correct budget and roster snapshot.")
    add("07_func_shortlist_filters", "functional", [
        "INIT budget=90000 slots=8",
        sign("a01", "Amy", "GUARD", 19, 44, 88, 7000),
        sign("a02", "Ash", "GUARD", 27, 82, 55, 19000),
        sign("a03", "Ari", "WING", 22, 71, 76, 14000),
        sign("a04", "Ace", "POST", 31, 90, 44, 23000),
        "SHORTLIST role=GUARD min_skill=40 sort=skill order=asc limit=3",
        "SHORTLIST role=WING sort=age order=desc",
        "SHORTLIST role=POST min_skill=95",
        "EXIT",
    ], "Filter combinations, empty result, limits and role-specific scans.")
    add("08_func_report_metrics", "functional", [
        "INIT budget=120000 slots=6",
        sign("m01", "Mia", "GUARD", 18, 51, 90, 6000),
        sign("m02", "Moe", "WING", 21, 67, 78, 12000),
        sign("m03", "Mac", "POST", 25, 74, 66, 18000),
        sign("m04", "Mya", "GUARD", 30, 83, 52, 22000),
        sign("m05", "Mik", "WING", 35, 95, 35, 26000),
        "TRAIN id=m01 gain=2",
        "REPORT",
        "EXIT",
    ], "Even median, nearest-rank P90, mean score, maximum and elite count.")
    add("09_func_sort_ties", "functional", [
        "INIT budget=100000 slots=6",
        sign("b01", "Bea", "WING", 24, 60, 90, 8000),
        sign("b02", "Bo", "WING", 24, 60, 90, 8000),
        sign("b03", "Bly", "WING", 24, 60, 90, 8000),
        sign("b04", "Bri", "WING", 24, 61, 90, 9000),
        "SHORTLIST sort=score order=desc limit=0",
        "SHORTLIST sort=score order=asc limit=0",
        "SHORTLIST sort=name order=asc limit=4",
        "SHORTLIST sort=fee order=desc limit=2",
        "EXIT",
    ], "Deterministic ID tie-breaks across descending, ascending and lexical sorts.")
    add("10_func_cross_state", "functional", [
        "INIT budget=70000 slots=4",
        sign("x01", "Xia", "POST", 20, 58, 84, 10000),
        "TRAIN id=x01 gain=5",
        sign("x02", "Xu", "GUARD", 26, 79, 61, 13000),
        "TRAIN id=x02 gain=2",
        "RELEASE id=x01",
        "ROLLBACK steps=2",
        "TRAIN id=x01 gain=1",
        "SHORTLIST role=POST min_skill=60 sort=score",
        "REPORT",
        "EXIT",
    ], "Cross-command budget, roster, training, release and rollback state.")


def boundary_cases():
    add("11_edge_empty", "boundary", [
        "",
        "INIT budget=0 slots=1",
        "",
        "REPORT",
        "SHORTLIST",
        "SHORTLIST limit=0",
        "RELEASE id=none",
        "EXIT",
    ], "Empty roster metrics, zero budget, zero limit and blank input lines.")
    add("12_edge_thresholds", "boundary", [
        "INIT budget=1000000 slots=6",
        sign("e16", "Edge16", "GUARD", 16, 40, 40, 0),
        sign("e20", "Edge20", "WING", 20, 40, 40, 0),
        sign("e21", "Edge21", "POST", 21, 40, 40, 0),
        sign("e24", "Edge24", "GUARD", 24, 41, 40, 0),
        sign("e32", "Edge32", "WING", 32, 39, 40, 0),
        sign("e40", "Edge40", "POST", 40, 40, 40, 0),
        "SHORTLIST min_skill=40 sort=age order=asc limit=0",
        "SHORTLIST min_skill=41 sort=score",
        "SHORTLIST role=ANY min_skill=40 limit=0",
        "EXIT",
    ], "Age-bracket and inclusive skill-threshold exact-boundary sweeps.")
    add("13_edge_zero_neg_extremes", "boundary", [
        "INIT budget=0 slots=1",
        sign("z01", "Zero", "GUARD", 22, 50, 50, 0),
        "TRAIN id=z01 gain=1",
        sign("z02", "Neg", "WING", -1, 50, 50, 0),
        sign("z03", "High", "POST", 99, 50, 50, 0),
        "SIGN id=z04 name=Bad role=GUARD age=22 skill=-2 potential=50 fee=0",
        "SHORTLIST min_skill=-5",
        "ROLLBACK steps=-1",
        "REPORT",
        "EXIT",
    ], "Zero budget, free signing, negative values and impossible extremes.")
    add("14_edge_single_and_ties", "boundary", [
        "INIT budget=5000 slots=1",
        sign("s01", "Solo", "POST", 27, 73, 73, 5000),
        "REPORT",
        "SHORTLIST sort=score order=desc limit=1",
        "TRAIN id=s01 gain=10",
        "REPORT",
        "SHORTLIST sort=name order=asc limit=0",
        "EXIT",
    ], "Single-player median/P90, one-slot cap and all-equal synthetic ties.")


def control_cases():
    add("15_cf_early_exits", "control_flow", [
        "INIT budget=100 slots=2",
        sign("q01", "Quill", "GUARD", 18, 40, 60, 100),
        "EXIT",
        "REPORT",
        "SIGN id=never name=Never role=WING age=20 skill=99 potential=99 fee=0",
        "QUIT",
        "REPORT",
    ], "EXIT short-circuits the input loop and all following commands are ignored.")
    add("16_cf_loop_continue_break", "control_flow", [
        "   ",
        "INIT budget=50000 slots=3",
        "BOGUS",
        sign("l01", "Lark", "WING", 20, 55, 70, 5000),
        "SHORTLIST role=GUARD",
        "SHORTLIST role=WING",
        "TRAIN id=l01 gain=2",
        "REPORT",
        "   ",
        "EXIT",
    ], "Blank lines and unknown commands continue the loop; valid commands break out.")


def error_cases():
    add("17_err_syntax_args", "error_handling", [
        "INIT budget=1000 slots=3",
        "SIGN id=x name=Broken role=GUARD age=22 skill=50",
        "INIT budget=one hundred slots=3",
        "INIT budget=1000 slots=3 extra=yes",
        "SIGN id=x name=X role=GUARD age=1=2 skill=50 potential=60 fee=1",
        "SIGN id=y id=z name=Y role=WING age=20 skill=50 potential=60 fee=1",
        "SIGN id=bad! name=Bad role=POST age=20 skill=50 potential=60 fee=1",
        "SHORTLIST min_skill=abc sort=score",
        "SHORTLIST sort=unknown order=desc",
        "SHORTLIST order=sideways",
        "INIT budget=1000 slots=3",
        sign("ok1", "Okay", "GUARD", 22, 50, 60, 100),
        "REPORT",
        "QUIT",
    ], "Malformed pairs, bad types, unknown keys/commands followed by recovery.")
    add("18_err_domain_recovery", "error_handling", [
        "SIGN id=early name=Early role=WING age=20 skill=50 potential=60 fee=1",
        "INIT budget=1000 slots=2",
        sign("d01", "Dee", "GUARD", 20, 50, 60, 500),
        sign("d02", "Dot", "WING", 22, 55, 65, 400),
        "TRAIN id=d01 gain=0",
        "TRAIN id=missing gain=2",
        "TRAIN id=d01 gain=99",
        "ROLLBACK steps=99",
        "SIGN id=d03 name=Third role=POST age=21 skill=60 potential=70 fee=0",
        "SIGN id=d01 name=Copy role=POST age=21 skill=60 potential=70 fee=0",
        "SIGN id=d04 name=BadRole role=COACH age=21 skill=60 potential=70 fee=0",
        "RELEASE id=missing",
        "RELEASE id=d02",
        "TRAIN id=d01 gain=4",
        "REPORT",
        "EXIT",
    ], "Domain errors (range, not-found, duplicate, full roster, role, rollback) then recovery.")


def stress_cases():
    scale = ["INIT budget=100000000 slots=30"]
    known = []
    for i in range(180):
        pid = "s%03d" % i
        role = ("GUARD", "WING", "POST")[i % 3]
        scale.append(sign(pid, "P%d" % i, role, 16 + (i % 25),
                          40 + (i % 55), 35 + ((i * 7) % 60),
                          5000 + (i % 17) * 700 + RNG.randint(0, 300)))
        if i >= 3:
            scale.append("TRAIN id=s%03d gain=%d" % ((i - 3) % (i + 1), 1 + (i % 9)))
        if i % 3 == 0 and known:
            scale.append("RELEASE id=" + known[-1])
            known.pop()
        if i % 7 == 0:
            scale.append("SHORTLIST role=%s sort=score order=desc limit=5" % role)
        if i % 20 == 0:
            scale.append("REPORT")
        known.append(pid)
        if i % 13 == 0 and i > 0:
            scale.append("ROLLBACK steps=2")
    scale.append("REPORT")
    scale.append("EXIT")
    add("19_stress_scale", "stress", scale,
        "Deterministic 500+ command scale run with signs, training, releases, filters and rollbacks.")

    churn = ["INIT budget=50000000 slots=8"]
    live = []
    for i in range(110):
        pid = "c%03d" % i
        churn.append(sign(pid, "C%d" % i, ("GUARD", "WING", "POST")[i % 3],
                          17 + (i % 22), 35 + (i % 60), 30 + ((i * 5) % 65),
                          3000 + (i % 11) * 500))
        if live:
            churn.append("TRAIN id=%s gain=%d" % (live[(i * 3) % len(live)], 1 + i % 8))
        if i % 5 == 0 and live:
            churn.append("RELEASE id=" + live[0])
            live.pop(0)
        if i % 9 == 0:
            churn.append("ROLLBACK steps=%d" % (1 + i % 3))
        churn.append("SHORTLIST sort=%s order=%s limit=3" % (
            ("score", "skill", "fee", "name")[i % 4], ("asc", "desc")[i % 2]))
        live.append(pid)
    churn.append("REPORT")
    churn.append("QUIT")
    add("20_stress_adversarial_churn", "stress", churn,
        "Interleaved create/update/remove/rollback/query churn as an adversarial stress cycle.")


def main():
    os.makedirs(CASES, exist_ok=True)
    basic_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p068_teamrecruiter",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    with open(MANIFEST, "w", encoding="ascii") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(ENTRIES))


if __name__ == "__main__":
    main()
