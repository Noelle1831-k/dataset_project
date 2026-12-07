"""Generate deterministic StaffEfficiency protocol cases and manifest."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(7777)
MANIFEST = []


def case(case_id, tag, lines, description):
    """Write one input file and append its manifest descriptor."""
    os.makedirs(CASES, exist_ok=True)
    filename = case_id + ".in"
    with open(os.path.join(CASES, filename), "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines).rstrip("\n") + "\n")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + filename,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


case("01_smoke_basic", "smoke", [
    "HIRE alice eng 80",
    "ASSIGN alice 10",
    "REPORT id=alice",
    "EXIT",
], "Create, assign and inspect one employee.")

case("02_smoke_workflow", "smoke", [
    "HIRE bob sales 60",
    "HIRE cara support 40",
    "TRAIN bob 10",
    "FEEDBACK cara 10",
    "FILTER role=* min_eff=0 order=id limit=2",
    "ROLLBACK 2",
    "REPORT",
    "QUIT",
], "Short multi-command workflow with a two-step rollback.")

case("03_func_hire_assign", "functional", [
    "HIRE d1 eng 55",
    "HIRE d2 sales 85",
    "ASSIGN d1 25",
    "ASSIGN d2 5",
    "ASSIGN d2 90",
    "REPORT id=d2",
    "HIRE d3 design 30",
    "REPORT id=d3",
], "Exercise hire, cumulative workloads and detail output.")

case("04_func_feedback_train", "functional", [
    "HIRE emma support 50",
    "FEEDBACK emma 20",
    "FEEDBACK emma -20",
    "TRAIN emma 10",
    "TRAIN emma 20",
    "REPORT id=emma",
    "REPORT",
], "Feedback and training update morale, skill and load.")

case("05_func_filter_order", "functional", [
    "HIRE zed eng 90",
    "HIRE amy sales 60",
    "HIRE mia support 75",
    "ASSIGN zed 30",
    "TRAIN amy 5",
    "FILTER role=* min_eff=0 order=skill limit=3",
    "FILTER role=* min_eff=0 order=morale limit=2",
    "FILTER role=sales min_eff=5000 order=id limit=3",
], "Each filter ordering and a role-restricted scan.")

case("06_func_report_detail", "functional", [
    "HIRE elite eng 90",
    "HIRE solid sales 70",
    "HIRE risk support 35",
    "FEEDBACK elite 20",
    "ASSIGN solid 20",
    "ASSIGN risk 80",
    "REPORT",
    "REPORT id=elite",
    "REPORT id=solid",
    "REPORT id=risk",
], "Statistics plus ELITE, STEADY/RISK detail bands.")

case("07_func_filter_ties", "functional", [
    "HIRE aaa eng 60",
    "HIRE bbb sales 80",
    "HIRE ccc support 60",
    "FEEDBACK bbb -30",
    "FILTER role=* min_eff=0 order=eff limit=5",
    "FILTER role=* min_eff=0 order=skill limit=5",
    "FILTER role=* min_eff=0 order=id limit=5",
], "Equal efficiency values require stable id tie-breaking.")

case("08_func_rollback_chain", "functional", [
    "HIRE a eng 50",
    "ASSIGN a 10",
    "TRAIN a 10",
    "HIRE b sales 70",
    "ROLLBACK 1",
    "REPORT",
    "ROLLBACK 3",
    "REPORT",
    "HIRE c support 65",
    "ROLLBACK 10",
    "REPORT",
], "Chained snapshots, extra rollback steps and recovery.")

case("09_func_state_flow", "functional", [
    "HIRE x eng 40",
    "HIRE y sales 95",
    "ASSIGN x 45",
    "ASSIGN y 75",
    "FEEDBACK x -20",
    "TRAIN y 5",
    "FILTER role=* min_eff=4000 order=morale limit=4",
    "REPORT id=y",
    "REPORT",
    "ROLLBACK 2",
    "FILTER role=* min_eff=0 order=eff limit=4",
], "Cross-command state transitions followed by mixed queries.")

case("10_func_train_clamps", "functional", [
    "HIRE maxed design 100",
    "TRAIN maxed 20",
    "TRAIN maxed 20",
    "FEEDBACK maxed 20",
    "ASSIGN maxed 100",
    "REPORT id=maxed",
    "TRAIN maxed 20",
    "REPORT id=maxed",
], "Training and workload boundaries clamp at 100.")

case("11_edge_empty", "boundary", [
    "REPORT",
    "FILTER role=* min_eff=0 order=eff limit=1",
    "ROLLBACK 1",
    "",
    "REPORT id=ghost",
    "QUIT",
], "Queries and rollback against an empty repository.")

case("12_edge_thresholds", "boundary", [
    "HIRE t1 eng 100",
    "HIRE t2 sales 80",
    "HIRE t3 support 60",
    "HIRE t4 design 40",
    "FEEDBACK t1 20",
    "ASSIGN t2 80",
    "FILTER role=* min_eff=6000 order=eff limit=2",
    "FILTER role=* min_eff=8000 order=eff limit=2",
    "REPORT id=t1",
    "REPORT id=t2",
    "REPORT id=t3",
    "REPORT id=t4",
], "Efficiency band and filter-inclusion threshold sweeps.")

case("13_edge_zero_neg_extremes", "boundary", [
    "HIRE zero eng 0",
    "FEEDBACK zero -20",
    "FEEDBACK zero -20",
    "FEEDBACK zero -20",
    "FEEDBACK zero -20",
    "FEEDBACK zero 20",
    "ASSIGN zero 100",
    "TRAIN zero 20",
    "REPORT id=zero",
    "REPORT",
], "Zero skill/morale and saturation at both extremes.")

case("14_edge_single_and_ties", "boundary", [
    "HIRE solo eng 50",
    "FILTER role=* min_eff=0 order=eff limit=1",
    "FILTER role=eng min_eff=0 order=skill limit=1",
    "FILTER role=sales min_eff=0 order=id limit=1",
    "REPORT",
    "REPORT id=solo",
    "ROLLBACK 1",
    "REPORT",
], "Single-element median, empty role filter and rollback-to-empty.")

case("15_cf_early_exits", "control_flow", [
    "HIRE first eng 70",
    "BOGUS",
    "EXIT",
    "HIRE ignored sales 99",
    "REPORT",
], "Unknown command then early EXIT; trailing lines are ignored.")

case("16_cf_loop_continue_break", "control_flow", [
    "HIRE loop1 eng 20",
    "",
    "   ",
    "HIRE loop2 sales 30",
    "ASSIGN loop1 0",
    "ASSIGN loop1 30",
    "QUIT",
    "HIRE never support 50",
], "Blank-line continuation and QUIT loop break.")

case("17_err_syntax_args", "error_handling", [
    "HIRE a eng",
    "HIRE a eng 101",
    "HIRE a wizard 70",
    "HIRE bad-id eng 30",
    "ASSIGN missing 0",
    "ASSIGN missing 101",
    "FEEDBACK missing 21",
    "TRAIN missing 0",
    "ROLLBACK 0",
    "FILTER role=* min_eff=8000 order=eff",
    "FILTER role=* min_eff=10001 order=eff limit=2",
    "FILTER role=* min_eff=0 order=nope limit=2",
    "FILTER role=* min_eff=0 order=eff limit=51",
    "REPORT id=bad-id",
    "REPORT extra",
], "Every rejected syntax, range, role and key class recovers.")

case("18_err_domain_recovery", "error_handling", [
    "HIRE keep eng 60",
    "HIRE keep sales 70",
    "ASSIGN ghost 10",
    "TRAIN ghost 10",
    "REPORT",
    "ROLLBACK 2",
    "REPORT",
    "HIRE again support 55",
    "ASSIGN again 10",
    "REPORT id=again",
], "Duplicate/not-found failures followed by valid recovery.")

initial = []
for i in range(40):
    initial.append("HIRE s%03d %s %d" % (
        i, ["eng", "sales", "support", "design"][i % 4], 35 + i % 60))
stress_scale = list(initial)
for i in range(650):
    pick = RNG.randrange(100)
    ident = "s%03d" % RNG.randrange(40)
    if pick < 22:
        stress_scale.append("ASSIGN %s %d" % (ident, 1 + RNG.randrange(40)))
    elif pick < 48:
        stress_scale.append("FEEDBACK %s %d" % (ident, RNG.randrange(-20, 21)))
    elif pick < 72:
        stress_scale.append("TRAIN %s %d" % (ident, 1 + RNG.randrange(20)))
    elif pick < 78:
        stress_scale.append("HIRE s%03d %s %d" % (
            40 + i % 30, ["eng", "sales", "support", "design"][i % 4],
            RNG.randrange(0, 101)))
    elif pick < 88:
        stress_scale.append("FILTER role=* min_eff=%d order=%s limit=%d" % (
            RNG.randrange(0, 9000), ["eff", "skill", "morale", "id"][i % 4],
            1 + RNG.randrange(12)))
    elif pick < 96:
        stress_scale.append("REPORT")
    else:
        stress_scale.append("ROLLBACK %d" % (1 + RNG.randrange(8)))
stress_scale.append("REPORT")
case("19_stress_scale", "stress", stress_scale,
     "Seven hundred deterministic mixed commands at population scale.")

churn = []
for cycle in range(80):
    ident = "c%03d" % cycle
    churn.extend([
        "HIRE %s %s %d" % (ident, ["eng", "sales", "support"][cycle % 3],
                           RNG.randrange(20, 90)),
        "ASSIGN %s %d" % (ident, 5 + RNG.randrange(50)),
        "FEEDBACK %s %d" % (ident, RNG.randrange(-20, 21)),
        "TRAIN %s %d" % (ident, 1 + RNG.randrange(12)),
        "FILTER role=* min_eff=0 order=eff limit=3",
        "ROLLBACK 1",
        "ROLLBACK 2",
        "REPORT",
    ])
churn.append("QUIT")
case("20_stress_adversarial_churn", "stress", churn,
     "Interleaved create, update, query and rollback churn cycles.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p198_staffefficiency",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated", len(MANIFEST), "cases")
