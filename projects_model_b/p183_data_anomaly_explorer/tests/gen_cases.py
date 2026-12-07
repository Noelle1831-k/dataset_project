#!/usr/bin/env python3
"""Generate the deterministic Model-B anomaly-explorer test corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, description, lines):
    """Register one input transcript."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "text": "\n".join(lines) + "\n",
    })


def vec(values):
    """Encode an integer vector for values=."""
    return ",".join(str(value) for value in values)


add("01_smoke_basic", "smoke", "Register and report a compact series.", [
    "REGISTER id=temp1 name=temp values=10,10,10,10,40 sensitivity=50",
    "REPORT id=temp1",
    "RANK k=3",
    "EXIT",
])

add("02_smoke_workflow", "smoke", "Register, update, remove and rollback across two series.", [
    "REGISTER id=s1 name=alpha values=1,2,3,4 sensitivity=25",
    "REGISTER id=s2 name=beta values=9,9,9,30 sensitivity=50",
    "UPDATE id=s1 add=99",
    "REMOVE id=s2",
    "ROLLBACK steps=2",
    "FILTER min_score=0 limit=10",
    "RANK k=2 by=rate",
    "EXIT",
])

add("03_func_register_report", "functional", "Even-length median, MAD and point flags.", [
    "REGISTER id=even name=readings values=4,8,12,20,21,100 sensitivity=20",
    "REPORT id=even",
    "EXIT",
])

add("04_func_update_state", "functional", "Repeated appends preserve prior observations.", [
    "REGISTER id=up name=stream values=0,0,0,500 sensitivity=80",
    "UPDATE id=up add=1",
    "UPDATE id=up add=2",
    "UPDATE id=up add=1000",
    "REPORT id=up",
    "RANK by=anomalies",
    "EXIT",
])

add("05_func_remove_restore", "functional", "Removal followed by exact rollback restoration.", [
    "REGISTER id=r1 name=one values=2,4,6,8 sensitivity=10",
    "REGISTER id=r2 name=two values=5,5,5,5,80 sensitivity=60",
    "REMOVE id=r1",
    "REPORT id=r1",
    "ROLLBACK steps=1",
    "REPORT id=r1",
    "FILTER min_score=0 limit=8",
    "EXIT",
])

add("06_func_rollback_chain", "functional", "Three-step undo chain mixed with queries.", [
    "REGISTER id=a name=aa values=1,1,1 sensitivity=50",
    "REGISTER id=b name=bb values=2,2,2 sensitivity=50",
    "UPDATE id=a add=10",
    "UPDATE id=b add=20",
    "REMOVE id=a",
    "ROLLBACK steps=1",
    "ROLLBACK steps=2",
    "REPORT id=a",
    "REPORT id=b",
    "EXIT",
])

add("07_func_filter_ranges", "functional", "Inclusive filter cuts and deterministic ordering.", [
    "REGISTER id=z name=zed values=0,0,0,300 sensitivity=1",
    "REGISTER id=a name=aye values=0,0,0,300 sensitivity=1",
    "REGISTER id=m name=emm values=1,1,1 sensitivity=100",
    "REGISTER id=n name=enn values=10,10,20,10,10 sensitivity=100",
    "FILTER min_score=0 max_score=10000 limit=4",
    "FILTER min_score=5000 limit=2",
    "FILTER min_score=10000 max_score=10000",
    "FILTER min_score=0 max_score=0 limit=8",
    "EXIT",
])

add("08_func_rank_ties", "functional", "Tie breaking is id ascending for every ranking mode.", [
    "REGISTER id=d4 name=four values=0,0,0,40 sensitivity=50",
    "REGISTER id=d3 name=three values=0,0,0,40 sensitivity=50",
    "REGISTER id=d2 name=two values=0,0,0,40 sensitivity=50",
    "REGISTER id=d1 name=one values=0,0,0,40 sensitivity=50",
    "RANK k=4 by=max",
    "RANK k=4 by=rate",
    "RANK k=2 by=anomalies",
    "EXIT",
])

add("09_func_sensitivity_boundary", "functional", "Sensitivity thresholds sweep across exact score boundaries.", [
    "REGISTER id=p1 name=one values=0,1,2,3,1000 sensitivity=1",
    "REGISTER id=p2 name=two values=0,1,2,3,1000 sensitivity=2",
    "REGISTER id=p3 name=three values=0,1,2,3,1000 sensitivity=10",
    "REGISTER id=p4 name=four values=0,1,2,3,1000 sensitivity=100",
    "REPORT id=p1",
    "REPORT id=p4",
    "RANK k=4 by=rate",
    "EXIT",
])

add("10_func_cross_command", "functional", "Long cross-command state journey with update, filter and undo.", [
    "REGISTER id=x name=xray values=7,8,9,10 sensitivity=100",
    "UPDATE id=x add=100",
    "FILTER min_score=0 max_score=10000 limit=3",
    "REGISTER id=y name=yankee values=0,0,0,0,50 sensitivity=1",
    "UPDATE id=y add=0",
    "RANK k=3 by=max",
    "REMOVE id=y",
    "ROLLBACK steps=2",
    "REPORT id=y",
    "FILTER min_score=100 limit=6",
    "EXIT",
])

add("11_edge_empty", "boundary", "Queries and undo against a completely empty registry.", [
    "FILTER min_score=0",
    "FILTER min_score=5000 limit=1",
    "RANK k=8",
    "RANK by=rate",
    "REPORT id=ghost",
    "ROLLBACK steps=1",
    "EXIT",
])

add("12_edge_thresholds", "boundary", "Exact equality at 3333, 5000 and 10000 score cuts.", [
    "REGISTER id=e1 name=cut1 values=0,1,2,2,3 sensitivity=1",
    "REGISTER id=e2 name=cut2 values=0,1,2,2,3 sensitivity=2",
    "REGISTER id=e3 name=cut3 values=0,1,2,2,3 sensitivity=3",
    "REPORT id=e1",
    "REPORT id=e2",
    "REPORT id=e3",
    "FILTER min_score=10000 max_score=10000",
    "FILTER min_score=5000 max_score=5000",
    "EXIT",
])

add("13_edge_zero_neg_extremes", "boundary", "Zero vectors, extreme values and rejected negative fields.", [
    "REGISTER id=zero name=zeros values=0,0,0,0 sensitivity=1",
    "REGISTER id=peak name=peaks values=0,0,1000000 sensitivity=100",
    "UPDATE id=zero add=0",
    "REPORT id=zero",
    "REPORT id=peak",
    "FILTER min_score=10000 max_score=10000",
    "FILTER min_score=-1",
    "FILTER min_score=10000 max_score=9999",
    "UPDATE id=zero add=-5",
    "RANK k=64 by=max",
    "ROLLBACK steps=64",
    "EXIT",
])

add("14_edge_single_and_ties", "boundary", "Single observation and equal score pairs.", [
    "REGISTER id=solo name=single values=42 sensitivity=100",
    "REGISTER id=t1 name=tie values=0,10 sensitivity=50",
    "REGISTER id=t2 name=tie values=0,10 sensitivity=50",
    "REPORT id=solo",
    "REPORT id=t1",
    "RANK k=3",
    "FILTER min_score=10000 max_score=10000 limit=3",
    "EXIT",
])

add("15_cf_early_exits", "control_flow", "Blank lines, a bad report, an argument-bearing EXIT and ignored tail.", [
    "",
    "   ",
    "REGISTER id=q name=quit values=0,0,0,9 sensitivity=30",
    "REPORT id=missing",
    "EXIT trailing=bad",
    "UPDATE id=q add=777",
    "REPORT id=q",
])

add("16_cf_loop_continue_break", "control_flow", "Guarded invalid lines interleave with continued valid work.", [
    "REGISTER id=c1 name=continue values=1,1,1,1 sensitivity=100",
    "REGISTER id=c1 name=dup values=2,2 sensitivity=100",
    "WIBBLE",
    "UPDATE id=c1 add=3",
    "UPDATE id=c1 add=nope",
    "FILTER min_score=0 limit=1",
    "FILTER min_score=0 limit=0",
    "RANK k=0",
    "REGISTER id=c2 name=second values=9,9,9,40 sensitivity=10",
    "QUIT",
    "REPORT id=c1",
])

add("17_err_syntax_args", "error_handling", "Malformed fields, missing fields and unknown commands recover.", [
    "REGISTER id=bad name=bad values=1,,2",
    "REGISTER id=bad2 name=bad values=1,2 extra=3",
    "REGISTER id=bad3 name=bad values=1,2",
    "REGISTER id=bad4 name=bad",
    "UPDATE id=bad3",
    "REPORT",
    "FILTER min_score=abc",
    "FILTER min_score=0 limit=0",
    "RANK by=unknown",
    "NOPE",
    "REPORT id=bad3",
    "EXIT",
])

add("18_err_domain_recovery", "error_handling", "Duplicate, capacity, bounds and not-found failures followed by recovery.", [
    "REGISTER id=good name=good values=1,2,3 sensitivity=50",
    "REGISTER id=good name=again values=4,5,6",
    "REGISTER id=big name=big values=1000001",
    "UPDATE id=ghost add=1",
    "REMOVE id=ghost",
    "ROLLBACK steps=0",
    "ROLLBACK steps=99",
    "UPDATE id=good add=900",
    "FILTER min_score=0 max_score=10000 limit=2",
    "ROLLBACK steps=1",
    "REPORT id=good",
    "EXIT",
])

scale = []
for number in range(40):
    values = [number % 17, number % 17, number % 17, (number * 37) % 1000]
    scale.append("REGISTER id=st%02d name=s%02d values=%s sensitivity=%d"
                 % (number, number, vec(values), 1 + number % 100))
for number in range(320):
    ident = "st%02d" % (number % 40)
    value = (number * 97 + 13) % 1000001
    scale.append("UPDATE id=%s add=%d" % (ident, value))
for number in range(40):
    ident = "st%02d" % (number % 40)
    scale.append("REPORT id=%s" % ident)
for number in range(120):
    if number % 3 == 0:
        scale.append("FILTER min_score=%d max_score=10000 limit=8" % (number * 79 % 10001))
    elif number % 3 == 1:
        scale.append("RANK k=%d by=%s" % (1 + number % 9, ("max", "rate", "anomalies")[number % 3]))
    else:
        scale.append("REMOVE id=st%02d" % (number % 40))
for number in range(40):
    scale.append("ROLLBACK steps=1")
scale.append("RANK k=12 by=rate")
scale.append("EXIT")
add("19_stress_scale", "stress", "More than 500 commands over forty evolving series.", scale)

churn = []
for cycle in range(52):
    left = "ch%02dL" % cycle
    right = "ch%02dR" % cycle
    churn.append("REGISTER id=%s name=left values=%s sensitivity=%d"
                 % (left, vec([cycle, cycle, cycle, 500 + cycle]), 1 + cycle % 100))
    churn.append("REGISTER id=%s name=right values=%s sensitivity=%d"
                 % (right, vec([0, cycle % 5, 0, cycle % 5, 0]), 1 + (cycle * 3) % 100))
    churn.append("UPDATE id=%s add=%d" % (left, (cycle * 11) % 1000001))
    churn.append("UPDATE id=%s add=%d" % (right, (cycle * 19) % 1000001))
    churn.append("FILTER min_score=%d limit=6" % (cycle * 131 % 10001))
    churn.append("RANK k=4 by=%s" % ("max", "rate", "anomalies")[cycle % 3])
    churn.append("REMOVE id=%s" % left)
    churn.append("ROLLBACK steps=%d" % (1 + cycle % 3))
    churn.append("REPORT id=%s" % right)
    if cycle % 7 == 0:
        churn.append("ROLLBACK steps=2")
    if cycle % 11 == 0:
        churn.append("REMOVE id=%s" % right)
        churn.append("ROLLBACK steps=1")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", "Interleaved create, append, remove, undo and query cycles.", churn)


def main():
    """Write every transcript and the exact manifest."""
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        in_name = case["id"] + ".in"
        (CASE_DIR / in_name).write_text(case["text"], encoding="utf-8")
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p183_data_anomaly_explorer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
