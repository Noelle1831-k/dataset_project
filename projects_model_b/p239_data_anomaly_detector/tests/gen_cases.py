"""Deterministic test corpus generator for the anomaly detector (seed 7777)."""
import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
rng = random.Random(7777)
records = []


def emit(case_id, tag, commands, description):
    os.makedirs(CASES, exist_ok=True)
    text = "\n".join(commands) + "\n"
    with open(os.path.join(CASES, case_id + ".in"), "w", encoding="utf-8") as handle:
        handle.write(text)
    records.append({
        "id": case_id, "tag": tag, "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id, "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


emit("01_smoke_basic", "smoke", [
    "REGISTER id=temp name=server_temp baseline=70 threshold=5",
    "ADD id=temp value=72", "ADD id=temp value=77", "ANALYZE id=temp",
    "LIST filter=flagged", "EXIT",
], "Register one series, append points, and analyze.")

emit("02_smoke_workflow", "smoke", [
    "REGISTER id=cpu name=cpu_load baseline=50 threshold=8",
    "REGISTER id=mem name=memory_use baseline=400 threshold=40",
    "ADD id=cpu value=55", "ADD id=cpu value=63", "ADD id=mem value=300",
    "ADD id=mem value=450", "UPDATE id=cpu threshold=12",
    "LIST sort=score order=desc limit=2", "REMOVE id=mem", "ROLLBACK",
    "ANALYZE id=cpu", "EXIT",
], "Cross-command CRUD, report, and rollback workflow.")

emit("03_func_lifecycle", "functional", [
    "REGISTER id=s1 name=flow baseline=10 threshold=3",
    "ADD id=s1 value=12", "UPDATE id=s1 name=flow_v2 baseline=20 threshold=5",
    "ADD id=s1 value=27", "ANALYZE id=s1", "REMOVE id=s1", "ROLLBACK",
    "ANALYZE id=s1", "REMOVE id=s1", "LIST", "EXIT",
], "Full lifecycle with update, remove, and restore.")

emit("04_func_anomaly_branches", "functional", [
    "REGISTER id=a name=branch_a baseline=0 threshold=10",
    "ADD id=a value=0", "ADD id=a value=10", "ADD id=a value=11",
    "ADD id=a value=-11", "ANALYZE id=a",
    "REGISTER id=b name=branch_b baseline=0 threshold=1000",
    "ADD id=b value=500", "ANALYZE id=b", "LIST sort=score order=desc", "EXIT",
], "Strict anomaly branch and score-capping branch.")

emit("05_func_sort_ties", "functional", [
    "REGISTER id=d name=same baseline=0 threshold=10",
    "REGISTER id=c name=same baseline=0 threshold=10",
    "REGISTER id=b name=other baseline=0 threshold=10",
    "REGISTER id=a name=other baseline=0 threshold=10",
    "ADD id=a value=15", "ADD id=b value=15", "ADD id=c value=5",
    "ADD id=d value=25", "LIST sort=anomalies order=desc",
    "LIST sort=score order=desc", "LIST sort=name order=desc", "EXIT",
], "Multi-key ties resolve by ascending identifier.")

emit("06_func_rollback_chain", "functional", [
    "REGISTER id=x name=xray baseline=5 threshold=2", "ADD id=x value=9",
    "UPDATE id=x threshold=6", "ADD id=x value=20", "ROLLBACK", "ROLLBACK",
    "ROLLBACK", "LIST", "ROLLBACK", "ANALYZE id=x", "EXIT",
], "Chained rollback including an empty-history recovery.")

emit("07_func_filters", "functional", [
    "REGISTER id=c1 name=clean_one baseline=0 threshold=10",
    "REGISTER id=f1 name=flag_one baseline=0 threshold=2",
    "REGISTER id=c2 name=clean_two baseline=8 threshold=4",
    "ADD id=c1 value=5", "ADD id=f1 value=9", "ADD id=c2 value=8",
    "LIST filter=clean", "LIST filter=flagged", "LIST filter=all",
    "LIST filter=clean sort=id order=desc", "EXIT",
], "Clean, flagged, and all predicate branches.")

emit("08_func_update_policy", "functional", [
    "REGISTER id=u name=update_me baseline=1 threshold=2",
    "UPDATE id=u", "UPDATE id=u threshold=0", "UPDATE id=u name=renamed",
    "ADD id=u value=10", "UPDATE id=u baseline=9 threshold=1",
    "ANALYZE id=u", "LIST sort=name order=desc", "EXIT",
], "Atomic update validation followed by successful recovery.")

emit("09_func_list_limit", "functional", [
    "REGISTER id=e name=e baseline=0 threshold=1",
    "REGISTER id=d name=d baseline=0 threshold=1",
    "REGISTER id=c name=c baseline=0 threshold=1",
    "REGISTER id=b name=b baseline=0 threshold=1",
    "REGISTER id=a name=a baseline=0 threshold=1",
    "LIST limit=1", "LIST sort=baseline order=desc limit=3",
    "LIST sort=points order=asc limit=2", "LIST limit=100", "EXIT",
], "LIST limits and alternate sort keys.")

emit("10_func_mixed_workflow", "functional", [
    "REGISTER id=p name=pressure baseline=100 threshold=15",
    "ADD id=p value=115", "ADD id=p value=116", "UPDATE id=p threshold=20",
    "REGISTER id=q name=flow baseline=-5 threshold=4",
    "ADD id=q value=-1", "LIST filter=flagged sort=score order=asc",
    "REMOVE id=p", "ANALYZE id=q", "ROLLBACK", "LIST sort=id order=desc", "EXIT",
], "Mixed state transitions, update, and rollback semantics.")

emit("11_edge_empty", "boundary", [
    "LIST", "LIST filter=clean", "ROLLBACK", "ANALYZE id=missing", "LIST limit=1",
    "EXIT",
], "Empty registry, empty journal, and missing lookup.")

emit("12_edge_thresholds", "boundary", [
    "REGISTER id=t name=thresholds baseline=10 threshold=5",
    "ADD id=t value=5", "ADD id=t value=15", "ADD id=t value=16",
    "ADD id=t value=4", "ANALYZE id=t", "UPDATE id=t threshold=6",
    "ANALYZE id=t", "UPDATE id=t threshold=1", "ADD id=t value=11",
    "ADD id=t value=12", "ANALYZE id=t", "EXIT",
], "Exact threshold equality, one-below, and one-above sweeps.")

emit("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER id=z name=zero baseline=0 threshold=1",
    "ADD id=z value=0", "ADD id=z value=-1", "ADD id=z value=1",
    "ANALYZE id=z", "REGISTER id=n name=negative baseline=-100 threshold=5",
    "ADD id=n value=-106", "ADD id=n value=-94", "ADD id=n value=-107",
    "ANALYZE id=n", "UPDATE id=n baseline=-1000000 threshold=1000000",
    "ADD id=n value=1", "ANALYZE id=n", "EXIT",
], "Zero, negative means and medians, and integer extremes.")

emit("14_edge_single_and_ties", "boundary", [
    "REGISTER id=one name=solo baseline=-2 threshold=9", "ADD id=one value=-9",
    "ANALYZE id=one", "REGISTER id=two name=pair baseline=0 threshold=9",
    "ADD id=two value=-3", "ADD id=two value=-4", "ANALYZE id=two",
    "REGISTER id=r name=tie baseline=0 threshold=9", "ADD id=r value=10",
    "LIST sort=score order=asc", "LIST sort=id order=desc", "EXIT",
], "Single/even medians and equal-score tie ordering.")

emit("15_cf_early_exits", "control_flow", [
    "REGISTER id=k name=keep baseline=1 threshold=1", "ADD id=k value=4",
    "EXIT", "LIST", "ADD id=k value=99", "QUIT",
], "EXIT short-circuits the remaining stream.")

emit("16_cf_loop_continue_break", "control_flow", [
    "", "REGISTER id=m name=loop baseline=0 threshold=2", "",
    "NOPE id=m value=1", "ADD id=m value=1", "ADD id=m value=5", "",
    "LIST filter=flagged", "QUIT", "ADD id=m value=8",
], "Blank lines and invalid commands continue before a clean quit.")

emit("17_err_syntax_args", "error_handling", [
    "REGISTER id=a name=x baseline=10",
    "REGISTER id=a name=x baseline=10 threshold=5 extra=1",
    "ADD id=a value=1x", "LIST filter=weird", "UPDATE id=a name",
    "REGISTER id=a name=x baseline=10 threshold=5",
    "ADD id=a value=12", "LIST", "EXIT",
], "Syntax, missing, extra, and malformed arguments recover cleanly.")

cap_cmds = ["REGISTER id=cap name=capacity baseline=0 threshold=10"]
cap_cmds.extend(["ADD id=cap value=0"] * 65)
cap_cmds.extend([
    "ANALYZE id=cap", "UPDATE id=cap name=still_cap", "ANALYZE id=cap",
    "REGISTER id=ok name=recovered baseline=0 threshold=1",
    "ADD id=ok value=2", "LIST sort=points order=desc limit=2", "EXIT",
])
emit("18_err_domain_recovery", "error_handling", [
    "REGISTER id=bad! name=x baseline=0 threshold=1",
    "REGISTER id=r name=r baseline=abc threshold=1",
    "REGISTER id=r name=r baseline=0 threshold=0",
    "ADD id=ghost value=1", "REMOVE id=ghost", "UPDATE id=ghost name=q",
    "REGISTER id=dupe name=first baseline=0 threshold=1",
    "REGISTER id=dupe name=second baseline=0 threshold=1",
] + cap_cmds, "Argument, duplicate, missing-id, and capacity recovery.")

scale = []
for index in range(14):
    ident = "s%02d" % index
    scale.append("REGISTER id=%s name=series_%d baseline=%d threshold=%d" %
                 (ident, index, 20 + index, 3 + index % 5))
for index in range(14):
    ident = "s%02d" % index
    for _ in range(35):
        scale.append("ADD id=%s value=%d" % (ident, 20 + index + rng.randint(-12, 12)))
for index in range(14):
    scale.append("ANALYZE id=s%02d" % index)
for index in range(6):
    scale.append("UPDATE id=s%02d threshold=%d" % (index, 2 + index))
for index in range(10):
    scale.append("LIST filter=flagged sort=score order=desc limit=5")
for index in range(6):
    scale.append("REMOVE id=s%02d" % index)
    scale.append("ROLLBACK")
scale.append("EXIT")
emit("19_stress_scale", "stress", scale, "Fourteen series, 490 points, and aggregate queries.")

churn = []
for index in range(24):
    churn.append("REGISTER id=u%02d name=churn_%d baseline=%d threshold=%d" %
                 (index, index, index - 5, 1 + index % 7))
for cycle in range(60):
    for step in range(8):
        ident = "u%02d" % ((cycle * 7 + step) % 24)
        churn.append("ADD id=%s value=%d" % (ident, rng.randint(-30, 30)))
    target = "u%02d" % (cycle % 24)
    churn.append("UPDATE id=%s baseline=%d threshold=%d" %
                 (target, cycle % 31 - 10, 1 + cycle % 9))
    churn.append("ANALYZE id=%s" % target)
    if cycle % 4 == 0:
        churn.append("REMOVE id=%s" % target)
        churn.append("ROLLBACK")
    if cycle % 7 == 0:
        churn.append("LIST filter=flagged sort=anomalies order=desc limit=4")
churn.append("LIST sort=id order=desc limit=10")
churn.append("EXIT")
emit("20_stress_adversarial_churn", "stress", churn, "Interleaved append, update, remove, rollback, analyze, and list churn.")

manifest = {"schema_version": "2.0", "task_id": "p239_data_anomaly_detector",
            "default_timeout_ms": 2000, "float_tol": None, "cases": records}
with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated=%d" % len(records))
