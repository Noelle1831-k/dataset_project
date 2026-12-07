"""Deterministic case generator for Science Analyzer (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
CASES = []


def emit(case_id, tag, description, lines):
    text = "\n".join(lines) + "\n"
    path = CASES_DIR / (case_id + ".in")
    path.write_text(text, encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


emit("01_smoke_basic", "smoke", "Register, filter and report a tiny cohort.", [
    "REGISTER id=alpha group=control value=12 weight=3",
    "REGISTER id=beta group=trial value=-4 weight=5",
    "REGISTER id=gamma group=trial value=9",
    "FILTER order=id_asc",
    "REPORT",
    "EXIT",
])

emit("02_smoke_workflow", "smoke", "Mutation, ranking, rollback and report sequence.", [
    "REGISTER id=s1 group=A value=10 weight=2",
    "REGISTER id=s2 group=A value=7 weight=3",
    "REGISTER id=s3 group=B value=5 weight=4",
    "UPDATE id=s2 value=11",
    "LEADERBOARD top=3",
    "REMOVE id=s1",
    "FILTER group=A order=score_desc",
    "ROLLBACK n=2",
    "REPORT",
    "QUIT",
])

emit("03_func_register_update", "functional", "Register/update field replacements and scores.", [
    "REGISTER id=r1 group=alpha value=20 weight=3",
    "REGISTER id=r2 group=beta value=-5",
    "UPDATE id=r1 weight=1",
    "UPDATE id=r1 value=-9",
    "UPDATE id=r2 value=0 weight=7",
    "FILTER order=id_asc",
    "REPORT group=alpha",
    "REPORT group=beta",
    "EXIT",
])

emit("04_func_remove_crud", "functional", "Removal and post-delete repository behavior.", [
    "REGISTER id=a group=g value=3 weight=2",
    "REGISTER id=b group=g value=4 weight=1",
    "REGISTER id=c group=g value=5 weight=8",
    "REMOVE id=b",
    "FILTER group=g order=id_asc",
    "REPORT group=g",
    "UPDATE id=b value=2",
    "REMOVE id=b",
    "FILTER group=g",
    "EXIT",
])

emit("05_func_filter_ranges", "functional", "Inclusive range predicates across groups.", [
    "REGISTER id=n5 group=x value=-5 weight=2",
    "REGISTER id=n4 group=x value=-4",
    "REGISTER id=n3 group=y value=-3 weight=9",
    "REGISTER id=n2 group=y value=-2",
    "REGISTER id=n1 group=x value=-1",
    "REGISTER id=z group=y value=0 weight=2",
    "REGISTER id=p1 group=x value=1",
    "REGISTER id=p2 group=y value=2 weight=3",
    "FILTER min=-1 max=1 order=id_asc",
    "FILTER group=x min=-4 max=1 order=value_desc limit=4",
    "FILTER group=y min=-3 max=0 order=score_asc",
    "FILTER group=x min=1 max=-1",
    "EXIT",
])

emit("06_func_filter_ordering", "functional", "All order modes, tie-breaks and limits.", [
    "REGISTER id=aa group=sort value=4 weight=2",
    "REGISTER id=ab group=sort value=4 weight=1",
    "REGISTER id=ac group=sort value=-2 weight=9",
    "REGISTER id=ad group=sort value=0 weight=5",
    "REGISTER id=ae group=sort value=-2 weight=4",
    "FILTER group=sort order=value_asc",
    "FILTER group=sort order=value_desc limit=3",
    "FILTER group=sort order=score_asc",
    "FILTER group=sort order=score_desc limit=2",
    "FILTER group=sort order=id_asc limit=0",
    "EXIT",
])

emit("07_func_report_stats", "functional", "Odd/even integer means, percentiles and outliers.", [
    "REGISTER id=a group=stats value=-2 weight=2",
    "REGISTER id=b group=stats value=0",
    "REGISTER id=c group=stats value=4 weight=3",
    "REGISTER id=d group=stats value=8 weight=2",
    "REGISTER id=e group=stats value=90",
    "REGISTER id=f group=ctrl value=1",
    "REPORT group=stats",
    "REPORT group=ctrl",
    "UPDATE id=e value=10",
    "REPORT group=stats",
    "EXIT",
])

emit("08_func_leaderboard", "functional", "Metric switches, top-K cuts and id tie-breaks.", [
    "REGISTER id=l1 group=L value=-8 weight=5",
    "REGISTER id=l2 group=L value=9 weight=2",
    "REGISTER id=l3 group=L value=6 weight=3",
    "REGISTER id=l4 group=R value=12 weight=1",
    "REGISTER id=l5 group=L value=-1 weight=1",
    "REGISTER id=l6 group=R value=3 weight=4",
    "LEADERBOARD top=4",
    "LEADERBOARD top=3 group=L metric=value",
    "LEADERBOARD top=5 metric=weight",
    "LEADERBOARD top=1 group=R metric=score",
    "EXIT",
])

emit("09_func_rollback_chains", "functional", "LIFO updates, removals and registrations.", [
    "REGISTER id=q1 group=q value=1 weight=1",
    "REGISTER id=q2 group=q value=2 weight=2",
    "UPDATE id=q1 value=10 weight=3",
    "REMOVE id=q2",
    "REGISTER id=q3 group=q value=30",
    "ROLLBACK n=1",
    "FILTER order=id_asc",
    "ROLLBACK n=2",
    "FILTER order=id_asc",
    "REPORT",
    "ROLLBACK n=2",
    "REPORT",
    "EXIT",
])

emit("10_func_cross_state", "functional", "Interleaved mutations, queries and a clean rebuild.", [
    "REGISTER id=x1 group=x value=5 weight=4",
    "REGISTER id=x2 group=y value=-3 weight=2",
    "UPDATE id=x1 value=-7",
    "FILTER order=score_desc",
    "UPDATE id=x2 group=z value=6",
    "REPORT",
    "LEADERBOARD top=2 metric=value",
    "REMOVE id=x1",
    "ROLLBACK n=1",
    "FILTER group=x order=value_asc",
    "UPDATE id=x1 weight=2",
    "REPORT group=x",
    "EXIT",
])

emit("11_edge_empty", "boundary", "Empty filters, reports, ranks and history.", [
    "",
    "FILTER",
    "REPORT",
    "LEADERBOARD top=3",
    "ROLLBACK n=1",
    "REMOVE id=ghost",
    "FILTER group=none",
    "REPORT group=none",
    "LEADERBOARD top=1 group=none",
    "EXIT",
])

emit("12_edge_thresholds", "boundary", "Exact value, weight, limit and boundary sweeps.", [
    "REGISTER id=lo group=edge value=-1000000 weight=100",
    "REGISTER id=lm group=edge value=-999999",
    "REGISTER id=z group=edge value=0 weight=1",
    "REGISTER id=hm group=edge value=999999 weight=2",
    "REGISTER id=hi group=edge value=1000000 weight=1",
    "FILTER min=-1 max=1 order=id_asc",
    "FILTER min=-1000000 max=-999999 order=value_asc",
    "FILTER max=1 limit=0",
    "FILTER min=-1000000 max=1000000 order=value_desc",
    "UPDATE id=lo weight=1",
    "UPDATE id=hi weight=100",
    "REPORT group=edge",
    "LEADERBOARD top=2",
    "EXIT",
])

emit("13_edge_zero_neg_extremes", "boundary", "Signed extremes, zero and negative ranking.", [
    "REGISTER id=m group=neg value=-1000000 weight=100",
    "REGISTER id=n group=neg value=-1 weight=99",
    "REGISTER id=z group=neg value=0 weight=1",
    "REGISTER id=p group=neg value=1 weight=1",
    "REGISTER id=q group=neg value=1000000 weight=1",
    "REPORT group=neg",
    "FILTER min=-1000000 max=0 order=value_desc",
    "LEADERBOARD top=5 metric=value",
    "UPDATE id=m weight=1",
    "REPORT group=neg",
    "EXIT",
])

emit("14_edge_single_and_ties", "boundary", "Single records and equal-score identifier ties.", [
    "REGISTER id=t1 group=tie value=6 weight=2",
    "REGISTER id=t2 group=tie value=4 weight=3",
    "REGISTER id=t3 group=tie value=12 weight=1",
    "REPORT group=tie",
    "LEADERBOARD top=3 metric=score",
    "FILTER group=tie order=score_desc limit=2",
    "REMOVE id=t1",
    "FILTER group=tie order=value_desc",
    "REMOVE id=t2",
    "REMOVE id=t3",
    "REPORT group=tie",
    "EXIT",
])

emit("15_cf_early_exits", "control_flow", "Blank lines and EXIT short-circuit later commands.", [
    "",
    "   ",
    "REGISTER id=e1 group=e value=3",
    "EXIT",
    "REGISTER id=e2 group=e value=8",
    "REPORT",
])

emit("16_cf_loop_continue", "control_flow", "Errors recover while valid commands continue.", [
    "",
    "REGISTER id=f1 group=f value=1",
    "UPDATE id=f1 nope=2",
    "REGISTER id=f2 group=f value=100 weight=100",
    "UPDATE id=f1 weight=4",
    "",
    "FILTER group=f min=0 max=100 order=score_desc",
    "ROLLBACK n=0",
    "ROLLBACK n=999",
    "UPDATE id=f2 value=-2",
    "REPORT group=f",
    "EXIT",
])

emit("17_err_syntax_args", "error_handling", "Malformed commands, keys and numeric forms.", [
    "BOGUS x=1",
    "REGISTER id=solo group=g",
    "REGISTER id=solo group=g value=1 value=2",
    "REGISTER id=solo group=g value=+5",
    "REGISTER id=bad! group=g value=1",
    "UPDATE id=missing",
    "ROLLBACK n=-1",
    "ROLLBACK n=0",
    "FILTER min=1 max=-1",
    "LEADERBOARD top=0",
    "REGISTER id=ok group=g value=2 weight=0",
    "REGISTER id=ok group=g value=2 weight=1",
    "FILTER group=g",
    "EXIT",
])

emit("18_err_domain_recovery", "error_handling", "Duplicate, missing and oversized rollback recovery.", [
    "REGISTER id=d1 group=d value=5 weight=2",
    "REGISTER id=d1 group=d value=6",
    "UPDATE id=none value=1",
    "REMOVE id=none",
    "ROLLBACK n=2",
    "ROLLBACK n=1",
    "REGISTER id=d2 group=d value=-3",
    "FILTER order=id_asc",
    "ROLLBACK n=99",
    "UPDATE id=d1 value=9 weight=3",
    "LEADERBOARD top=2",
    "EXIT",
])

scale = []
for index in range(120):
    group = "g" + str(index % 5)
    value = RNG.randint(-100000, 100000)
    weight = RNG.randint(1, 50)
    scale.append("REGISTER id=s%03d group=%s value=%d weight=%d" % (index, group, value, weight))
active = [("s%03d" % index) for index in range(120)]
next_id = 120
for step in range(530):
    choice = RNG.randint(0, 9)
    if choice <= 2 and active:
        key = RNG.choice(active)
        scale.append("UPDATE id=%s value=%d weight=%d" % (key, RNG.randint(-100000, 100000), RNG.randint(1, 50)))
    elif choice == 3 and active:
        key = RNG.choice(active)
        scale.append("REMOVE id=%s" % key)
        active.remove(key)
    elif choice <= 5:
        scale.append("REGISTER id=s%03d group=g%d value=%d weight=%d" % (
            next_id, next_id % 5, RNG.randint(-100000, 100000), RNG.randint(1, 50)))
        active.append("s%03d" % next_id)
        next_id += 1
    elif choice == 6:
        scale.append("FILTER group=g%d min=-50000 max=50000 order=score_desc limit=5" % RNG.randint(0, 4))
    elif choice == 7:
        scale.append("REPORT group=g%d" % RNG.randint(0, 4))
    elif choice == 8:
        scale.append("LEADERBOARD top=5 group=g%d metric=%s" % (RNG.randint(0, 4), RNG.choice(["score", "value", "weight"])))
    else:
        scale.append("ROLLBACK n=1")
scale.append("EXIT")
emit("19_stress_scale", "stress", "650 deterministic mixed commands over a growing cohort.", scale)

churn = []
for round_no in range(40):
    key = "c%02d" % round_no
    churn.append("REGISTER id=%s group=c value=%d weight=%d" % (
        key, ((round_no * 37) % 201) - 100, (round_no % 7) + 1))
    churn.append("UPDATE id=%s value=%d weight=%d" % (
        key, ((round_no * 53) % 241) - 120, (round_no % 5) + 2))
    if round_no % 3 == 0:
        churn.append("REMOVE id=%s" % key)
    if round_no % 4 == 0:
        churn.append("ROLLBACK n=%d" % ((round_no % 3) + 1))
    if round_no % 2 == 0:
        churn.append("FILTER group=c order=score_asc limit=4")
    if round_no % 5 == 0:
        churn.append("LEADERBOARD top=3 metric=weight")
    if round_no % 7 == 0:
        churn.append("REPORT")
churn.append("EXIT")
emit("20_stress_adversarial_churn", "stress", "Create/update/remove/rollback/query churn cycles.", churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p310_science_analyzer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(CASES), "cases")
