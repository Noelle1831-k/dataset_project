"""Deterministic generator for the SimuChem contract suite (seed 7777)."""

import json
import random
from pathlib import Path

SEED = 7777
ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(SEED)
CASES.mkdir(parents=True, exist_ok=True)

MANIFEST = []


def add_case(case_id, tag, lines, description):
    """Write one input/output pair and append its manifest record."""
    name = case_id + ".in"
    out = case_id + ".out"
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / name).write_text(text, encoding="utf-8")
    (CASES / out).write_text("", encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + out,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", [
    "DEFINE id=water atoms=3 temp=320 pressure=520 catalyst=15",
    "DEFINE id=carbon atoms=5 temp=650 pressure=300 catalyst=40",
    "RUN id=water cycles=2",
    "REPORT mode=summary",
    "REPORT mode=top k=2",
    "EXIT",
], "Basic definition, run, summary and leaderboard")

add_case("02_smoke_workflow", "smoke", [
    "DEFINE id=alpha atoms=8 temp=400 pressure=480 catalyst=25",
    "RUN id=alpha cycles=3",
    "UPDATE id=alpha field=catalyst value=60",
    "RUN id=alpha cycles=1",
    "REPORT mode=stats",
    "ROLLBACK steps=1",
    "REPORT mode=range min=0 max=10000",
    "EXIT",
], "Full mutation workflow with stats and one-step undo")

add_case("03_func_define_run", "functional", [
    "DEFINE id=r1 atoms=2 temp=250 pressure=440 catalyst=10",
    "DEFINE id=r2 atoms=9 temp=700 pressure=880 catalyst=55",
    "DEFINE id=r3 atoms=15 temp=120 pressure=120 catalyst=90",
    "RUN id=r1",
    "RUN id=r2 cycles=4",
    "RUN id=r3 cycles=20",
    "RUN id=r1 cycles=2",
    "REPORT mode=summary",
], "Every DEFINE/RUN branch including default and maximum cycles")

add_case("04_func_update", "functional", [
    "DEFINE id=u1 atoms=12 temp=300 pressure=500 catalyst=20",
    "UPDATE id=u1 field=atoms value=40",
    "UPDATE id=u1 field=temp value=800",
    "UPDATE id=u1 field=pressure value=100",
    "UPDATE id=u1 field=catalyst value=99",
    "REPORT mode=stats",
    "RUN id=u1 cycles=5",
    "REPORT mode=top k=1",
], "Field-by-field updates, reset semantics and re-simulation")

add_case("05_func_remove", "functional", [
    "DEFINE id=x1 atoms=6 temp=280 pressure=610 catalyst=30",
    "DEFINE id=x2 atoms=11 temp=420 pressure=720 catalyst=45",
    "RUN id=x2 cycles=2",
    "REMOVE id=x1",
    "REPORT mode=summary",
    "REPORT mode=top k=3",
    "REMOVE id=x2",
    "REPORT mode=stats",
], "Removal changes counters, rankings and empty-state stats")

add_case("06_func_rollback", "functional", [
    "DEFINE id=q1 atoms=4 temp=350 pressure=500 catalyst=25",
    "DEFINE id=q2 atoms=7 temp=500 pressure=700 catalyst=35",
    "RUN id=q2 cycles=2",
    "UPDATE id=q1 field=temp value=900",
    "ROLLBACK steps=2",
    "REPORT mode=top k=2",
    "ROLLBACK steps=1",
    "REPORT mode=summary",
], "Two-step rollback restores conditions, then one-step restores all")

add_case("07_func_report_top", "functional", [
    "DEFINE id=zeta atoms=8 temp=400 pressure=600 catalyst=40",
    "DEFINE id=alpha atoms=8 temp=400 pressure=600 catalyst=40",
    "DEFINE id=beta atoms=8 temp=400 pressure=600 catalyst=40",
    "RUN id=beta cycles=2",
    "RUN id=zeta cycles=1",
    "REPORT mode=top k=5",
    "REPORT mode=top k=2",
], "Leaderboard tie-break by score, yield and ascending id")

add_case("08_func_report_range", "functional", [
    "DEFINE id=g1 atoms=1 temp=100 pressure=200 catalyst=5",
    "DEFINE id=g2 atoms=12 temp=300 pressure=500 catalyst=30",
    "DEFINE id=g3 atoms=40 temp=600 pressure=800 catalyst=70",
    "RUN id=g2 cycles=3",
    "REPORT mode=range min=0 max=10000",
    "REPORT mode=range min=4500 max=6000",
    "REPORT mode=range min=9000 max=9000",
], "Inclusive range scans, bounded filters and no-match footer")

add_case("09_func_stats", "functional", [
    "DEFINE id=m1 atoms=3 temp=0 pressure=1 catalyst=0",
    "DEFINE id=m2 atoms=17 temp=210 pressure=240 catalyst=15",
    "DEFINE id=m3 atoms=31 temp=430 pressure=470 catalyst=40",
    "DEFINE id=m4 atoms=48 temp=720 pressure=760 catalyst=65",
    "RUN id=m2 cycles=2",
    "RUN id=m3 cycles=5",
    "REPORT mode=stats",
    "REPORT mode=summary",
], "Median, p90, outlier and aggregate statistics branches")

add_case("10_func_rollback_chain", "functional", [
    "DEFINE id=a atoms=2 temp=200 pressure=300 catalyst=10",
    "DEFINE id=b atoms=6 temp=400 pressure=500 catalyst=30",
    "DEFINE id=c atoms=10 temp=700 pressure=800 catalyst=60",
    "UPDATE id=b field=pressure value=900",
    "RUN id=c cycles=4",
    "REMOVE id=a",
    "REPORT mode=summary",
    "ROLLBACK steps=4",
    "REPORT mode=top k=3",
    "ROLLBACK steps=1",
    "REPORT mode=summary",
], "Long rollback chain across update, run and remove mutations")

add_case("11_edge_empty", "boundary", [
    "",
    "   ",
    "REPORT mode=summary",
    "REPORT mode=top k=100",
    "REPORT mode=stats",
    "REPORT mode=range min=0 max=10000",
], "Blank-line handling and empty-registry report defaults")

add_case("12_edge_thresholds", "boundary", [
    "DEFINE id=low atoms=1 temp=0 pressure=1 catalyst=0",
    "DEFINE id=high atoms=500 temp=1000 pressure=1000 catalyst=100",
    "RUN id=low cycles=1",
    "RUN id=low cycles=20",
    "RUN id=high cycles=1",
    "UPDATE id=low field=atoms value=500",
    "UPDATE id=low field=temp value=1000",
    "UPDATE id=low field=pressure value=1000",
    "UPDATE id=low field=catalyst value=100",
    "REPORT mode=range min=10000 max=10000",
    "REPORT mode=stats",
], "Exact minimum and maximum field/cycle threshold sweeps")

add_case("13_edge_zero_neg_extremes", "boundary", [
    "DEFINE id=bad atoms=-1 temp=300 pressure=500 catalyst=10",
    "DEFINE id=bad atoms=4 temp=-5 pressure=500 catalyst=10",
    "DEFINE id=bad atoms=4 temp=300 pressure=0 catalyst=10",
    "DEFINE id=bad atoms=4 temp=300 pressure=500 catalyst=101",
    "DEFINE id=z atoms=1 temp=0 pressure=1 catalyst=0",
    "UPDATE id=z field=temp value=1000",
    "UPDATE id=z field=pressure value=1000",
    "REPORT mode=range min=0 max=0",
    "REPORT mode=range min=9999 max=10000",
], "Negative, zero and out-of-range extremes followed by recovery")

add_case("14_edge_single_ties", "boundary", [
    "DEFINE id=t1 atoms=5 temp=300 pressure=500 catalyst=20",
    "DEFINE id=t2 atoms=5 temp=300 pressure=500 catalyst=20",
    "DEFINE id=t3 atoms=5 temp=300 pressure=500 catalyst=20",
    "RUN id=t2 cycles=1",
    "RUN id=t3 cycles=1",
    "REPORT mode=top k=1",
    "REPORT mode=top k=3",
    "REPORT mode=range min=4300 max=4300",
], "Single-record top-K and identical-score identifier ties")

add_case("15_cf_early_exits", "control_flow", [
    "DEFINE id=e1 atoms=4 temp=220 pressure=410 catalyst=12",
    "RUN id=e1 cycles=1",
    "EXIT",
    "DEFINE id=ignored atoms=4 temp=220 pressure=410 catalyst=12",
    "REPORT mode=summary",
], "EXIT short-circuits the input loop immediately")

add_case("16_cf_loop_continue", "control_flow", [
    "",
    "DEFINE id=c1 atoms=5 temp=310 pressure=450 catalyst=21",
    "FROB",
    "RUN id=c1 cycles=0",
    "RUN id=c1 cycles=3",
    "   ",
    "UPDATE id=c1 field=atoms value=7",
    "REPORT mode=top k=1",
    "QUIT",
], "Blank lines, invalid commands and recovery all preserve the loop")

add_case("17_err_syntax_args", "error_handling", [
    "FROB",
    "DEFINE id=x atoms=ten temp=300 pressure=500 catalyst=10",
    "DEFINE id=x atoms=4 temp=300 pressure=500 catalyst=10 extra=1",
    "DEFINE id=x atoms=4 temp=300 pressure=500 catalyst=10 atoms=5",
    "RUN id=x cycles=0",
    "REPORT mode=top k=0",
    "REPORT mode=range min=9000 max=100",
    "DEFINE id=x atoms=4 temp=300 pressure=500 catalyst=10",
    "REPORT mode=summary",
    "EXIT trailing=1",
], "Malformed tokens, missing/extra args, duplicate keys and bounds")

add_case("18_err_domain_recovery", "error_handling", [
    "ROLLBACK steps=1",
    "RUN id=ghost",
    "DEFINE id=alpha atoms=6 temp=350 pressure=550 catalyst=25",
    "DEFINE id=alpha atoms=6 temp=350 pressure=550 catalyst=25",
    "UPDATE id=ghost field=temp value=400",
    "UPDATE id=alpha field=pressure value=600",
    "REMOVE id=ghost",
    "REPORT mode=top k=1",
    "REMOVE id=alpha",
    "ROLLBACK steps=1",
    "REPORT mode=summary",
], "Domain failures followed by valid recovery and rollback")

scale = []
for i in range(200):
    atoms = RNG.randint(1, 500)
    temp = RNG.randint(0, 1000)
    pressure = RNG.randint(1, 1000)
    catalyst = RNG.randint(0, 100)
    ident = "s%03d" % i
    scale.append("DEFINE id=%s atoms=%d temp=%d pressure=%d catalyst=%d"
                 % (ident, atoms, temp, pressure, catalyst))
    if i % 2 == 0:
        scale.append("RUN id=%s cycles=%d" % (ident, RNG.randint(1, 20)))
for i in range(200):
    if i % 2 == 1:
        scale.append("RUN id=s%03d cycles=%d" % (i, RNG.randint(1, 20)))
for i in range(60):
    field = ("temp", "pressure", "catalyst")[i % 3]
    value = {"temp": RNG.randint(0, 1000), "pressure": RNG.randint(1, 1000),
             "catalyst": RNG.randint(0, 100)}[field]
    scale.append("UPDATE id=s%03d field=%s value=%d" % (i, field, value))
for i in range(80):
    mode = i % 4
    if mode == 0:
        scale.append("REPORT mode=summary")
    elif mode == 1:
        scale.append("REPORT mode=top k=%d" % (1 + i % 10))
    elif mode == 2:
        scale.append("REPORT mode=range min=%d max=%d" % (i * 10, 6000 + i * 30))
    else:
        scale.append("REPORT mode=stats")
for i in range(20):
    scale.append("ROLLBACK steps=1")
scale.append("EXIT")
add_case("19_stress_scale", "stress", scale,
         "561 deterministic commands over 200 experiments and 80 reports")

churn = []
for i in range(100):
    ident = "c%03d" % i
    atoms = RNG.randint(2, 300)
    temp = RNG.randint(50, 950)
    pressure = RNG.randint(50, 950)
    catalyst = RNG.randint(0, 95)
    churn.append("DEFINE id=%s atoms=%d temp=%d pressure=%d catalyst=%d"
                 % (ident, atoms, temp, pressure, catalyst))
    churn.append("RUN id=%s cycles=%d" % (ident, 1 + i % 7))
    churn.append("UPDATE id=%s field=temp value=%d" % (ident, i % 1001))
    churn.append("REPORT mode=top k=2")
    churn.append("ROLLBACK steps=1")
    churn.append("REMOVE id=%s" % ident)
    if i % 5 == 0:
        churn.append("REPORT mode=summary")
churn.extend([
    "REPORT mode=stats",
    "REPORT mode=range min=0 max=10000",
    "ROLLBACK steps=3",
    "REPORT mode=top k=3",
    "EXIT",
])
add_case("20_stress_adversarial_churn", "stress", churn,
         "625 interleaved create/run/update/rollback/remove/report cycles")

manifest = {
    "schema_version": "2.0",
    "task_id": "p361_simuchem",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2, sort_keys=False) + "\n", encoding="utf-8")
print("generated", len(MANIFEST), "cases")
