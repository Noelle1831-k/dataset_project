"""Deterministic case generator for the symptom tracker (seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(7777)
PATIENTS = ["ann", "bob", "cy", "dee", "eli", "fay", "gus", "hal"]
SYMPTOMS = ["headache", "fever", "cough", "nausea", "fatigue", "chills"]


def save(case_id, tag, description, lines):
    """Persist one .in file and return its manifest entry."""
    name = case_id + ".in"
    path = os.path.join(CASES, name)
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def stress_scale():
    """500-800 interleaved deterministic commands over a stable id space."""
    lines = []
    live = []
    counter = 0
    for step in range(620):
        action = RNG.randrange(100)
        if action < 55:
            counter += 1
            sid = "S%04d" % counter
            patient = PATIENTS[RNG.randrange(len(PATIENTS))]
            symptom = SYMPTOMS[RNG.randrange(len(SYMPTOMS))]
            sev = 1 + RNG.randrange(10)
            dur = RNG.randrange(0, 1441)
            lines.append("LOG id=%s patient=%s symptom=%s severity=%d duration=%d" % (
                sid, patient, symptom, sev, dur))
            live.append(sid)
        elif action < 75 and live:
            sid = live[RNG.randrange(len(live))]
            sev = 1 + RNG.randrange(10)
            lines.append("UPDATE id=%s severity=%d" % (sid, sev))
        elif action < 85 and live:
            sid = live.pop(RNG.randrange(len(live)))
            lines.append("REMOVE id=%s" % sid)
        elif action < 92:
            symptom = SYMPTOMS[RNG.randrange(len(SYMPTOMS))]
            low = 1 + RNG.randrange(5)
            lines.append("FILTER symptom=%s min_sev=%d max_sev=%d" % (
                symptom, low, low + 4))
        elif action < 97:
            patient = PATIENTS[RNG.randrange(len(PATIENTS))]
            lines.append("REPORT patient=%s" % patient)
        else:
            lines.append("LEADERBOARD k=%d" % (1 + RNG.randrange(5)))
    lines.append("EXIT")
    return lines


def stress_churn():
    """Adversarial create/update/remove/rollback/query cycles."""
    lines = []
    live = []
    for step in range(240):
        action = RNG.randrange(100)
        if action < 48:
            sid = "C%03d" % step
            patient = PATIENTS[RNG.randrange(3)]
            symptom = SYMPTOMS[RNG.randrange(4)]
            sev = RNG.randrange(1, 11)
            dur = 5 * RNG.randrange(0, 289)
            lines.append("LOG id=%s patient=%s symptom=%s severity=%d duration=%d" % (
                sid, patient, symptom, sev, dur))
            live.append(sid)
        elif action < 68:
            sid = "C%03d" % RNG.randrange(step + 1)
            lines.append("UPDATE id=%s duration=%d" % (sid, RNG.randrange(0, 1441)))
        elif action < 80:
            sid = "C%03d" % RNG.randrange(step + 1)
            lines.append("REMOVE id=%s" % sid)
        elif action < 88:
            lines.append("ROLLBACK n=%d" % (1 + RNG.randrange(3)))
        elif action < 94:
            lines.append("FILTER symptom=%s" % SYMPTOMS[RNG.randrange(4)])
        else:
            lines.append("LEADERBOARD symptom=%s k=3" % SYMPTOMS[RNG.randrange(4)])
    lines.append("ROLLBACK n=1000")
    lines.append("FILTER")
    lines.append("EXIT")
    return lines


def build_cases():
    """Return the ordered case list."""
    cases = []
    cases.append(save("01_smoke_basic", "smoke", "Log two entries and filter them.", [
        "LOG id=S001 patient=ann symptom=headache severity=6 duration=90",
        "LOG id=S002 patient=bob symptom=fever severity=4 duration=45",
        "FILTER",
        "REPORT patient=ann",
        "EXIT",
    ]))
    cases.append(save("02_smoke_workflow", "smoke", "Create, update, rank and undo.", [
        "LOG id=S010 patient=ann symptom=cough severity=9 duration=120",
        "LOG id=S011 patient=bob symptom=cough severity=5 duration=60",
        "UPDATE id=S011 severity=8",
        "LEADERBOARD symptom=cough k=5",
        "ROLLBACK n=1",
        "REMOVE id=S010",
        "FILTER",
        "EXIT",
    ]))
    cases.append(save("03_func_log_alert", "functional", "Alert threshold at severity 8.", [
        "LOG id=L1 patient=ann symptom=fever severity=7 duration=30",
        "LOG id=L2 patient=ann symptom=fever severity=8 duration=30",
        "LOG id=L3 patient=bob symptom=fever severity=10 duration=30",
        "LOG id=L1 patient=bob symptom=cough severity=2 duration=5",
        "LOG id=L4 patient=cy symptom=cough severity=1 duration=0",
        "FILTER symptom=fever",
        "EXIT",
    ]))
    cases.append(save("04_func_update_revisions", "functional", "Revision counter chains.", [
        "LOG id=U1 patient=ann symptom=nausea severity=3 duration=20",
        "UPDATE id=U1 severity=5",
        "UPDATE id=U1 duration=80",
        "UPDATE id=U1 severity=9 duration=200",
        "FILTER",
        "ROLLBACK n=1",
        "FILTER",
        "EXIT",
    ]))
    cases.append(save("05_func_remove_lookup", "functional", "Remove, miss and re-add identifiers.", [
        "LOG id=R1 patient=ann symptom=chills severity=4 duration=15",
        "LOG id=R2 patient=bob symptom=chills severity=5 duration=25",
        "REMOVE id=R2",
        "REMOVE id=R2",
        "REPORT patient=bob",
        "LOG id=R2 patient=bob symptom=chills severity=7 duration=35",
        "FILTER symptom=chills",
        "EXIT",
    ]))
    cases.append(save("06_func_filter_sort", "functional", "Multi-key ordering and combined predicates.", [
        "LOG id=F3 patient=ann symptom=headache severity=7 duration=30",
        "LOG id=F1 patient=ann symptom=headache severity=7 duration=90",
        "LOG id=F2 patient=ann symptom=headache severity=7 duration=90",
        "LOG id=F4 patient=bob symptom=headache severity=9 duration=10",
        "FILTER symptom=headache",
        "FILTER patient=ann min_sev=7 max_sev=7",
        "FILTER patient=ann symptom=fever",
        "FILTER min_sev=8",
        "EXIT",
    ]))
    cases.append(save("07_func_report_patient", "functional", "Patient rollups with even and odd counts.", [
        "LOG id=P1 patient=ann symptom=fever severity=3 duration=10",
        "LOG id=P2 patient=ann symptom=cough severity=4 duration=50",
        "LOG id=P3 patient=ann symptom=fever severity=8 duration=90",
        "REPORT patient=ann",
        "REMOVE id=P3",
        "REPORT patient=ann",
        "EXIT",
    ]))
    cases.append(save("08_func_report_symptom", "functional", "Symptom spans multiple patients.", [
        "LOG id=Q1 patient=ann symptom=fever severity=2 duration=0",
        "LOG id=Q2 patient=bob symptom=fever severity=10 duration=1440",
        "LOG id=Q3 patient=cy symptom=fever severity=6 duration=600",
        "REPORT symptom=fever",
        "ROLLBACK n=1",
        "REPORT symptom=fever",
        "EXIT",
    ]))
    cases.append(save("09_func_leaderboard_ties", "functional", "Average ties fall back to volume then name.", [
        "LOG id=K1 patient=dee symptom=fever severity=6 duration=10",
        "LOG id=K2 patient=ann symptom=fever severity=6 duration=20",
        "LOG id=K3 patient=eli symptom=fever severity=4 duration=30",
        "LOG id=K4 patient=eli symptom=fever severity=8 duration=40",
        "LOG id=K5 patient=bob symptom=fever severity=6 duration=50",
        "LEADERBOARD symptom=fever",
        "LEADERBOARD symptom=fever k=2",
        "LEADERBOARD k=1",
        "EXIT",
    ]))
    cases.append(save("10_func_rollback_chains", "functional", "Nested undo across all mutation kinds.", [
        "LOG id=B1 patient=ann symptom=cough severity=5 duration=30",
        "UPDATE id=B1 severity=8",
        "LOG id=B2 patient=bob symptom=cough severity=6 duration=40",
        "REMOVE id=B2",
        "ROLLBACK n=1",
        "FILTER",
        "ROLLBACK n=2",
        "FILTER",
        "ROLLBACK n=99",
        "FILTER",
        "EXIT",
    ]))
    cases.append(save("11_edge_empty", "boundary", "Empty registry queries and empty history.", [
        "",
        "   ",
        "FILTER",
        "LEADERBOARD",
        "REPORT patient=ann",
        "ROLLBACK n=1",
        "REPORT symptom=fever",
        "EXIT",
    ]))
    cases.append(save("12_edge_thresholds", "boundary", "Exact range boundaries for severity and duration.", [
        "LOG id=T1 patient=ann symptom=cough severity=1 duration=0",
        "LOG id=T2 patient=ann symptom=cough severity=7 duration=1439",
        "LOG id=T3 patient=ann symptom=cough severity=8 duration=1440",
        "LOG id=T4 patient=bob symptom=cough severity=10 duration=1440",
        "LOG id=T5 patient=bob symptom=cough severity=0 duration=10",
        "LOG id=T6 patient=bob symptom=cough severity=11 duration=10",
        "LOG id=T7 patient=bob symptom=cough severity=5 duration=1441",
        "FILTER min_sev=8 max_sev=8",
        "FILTER min_sev=8 max_sev=7",
        "FILTER min_sev=1 max_sev=1",
        "REPORT patient=ann",
        "EXIT",
    ]))
    cases.append(save("13_edge_zero_neg_extremes", "boundary", "Negative, zero and oversized tokens.", [
        "LOG id=N1 patient=ann symptom=fever severity=-1 duration=30",
        "LOG id=N2 patient=ann symptom=fever severity=5 duration=-5",
        "LOG id=N3 patient=ann symptom=fever severity=0 duration=0",
        "LOG id=N4 patient=ann symptom=fever severity=0005 duration=0000",
        "LOG id=N5 patient=ann symptom=fever severity=999999999999999999999 duration=10",
        "LOG id=N6 patient=ann symptom=fever severity=5 duration=999999999999999999999",
        "LOG id=N7 patient=ann symptom=fever severity=5 duration=10",
        "FILTER symptom=fever",
        "REPORT patient=ann",
        "EXIT",
    ]))
    cases.append(save("14_edge_single_and_ties", "boundary", "Single entry statistics and identifier ties.", [
        "LOG id=Z2 patient=ann symptom=fatigue severity=5 duration=45",
        "REPORT symptom=fatigue",
        "LEADERBOARD symptom=fatigue k=50",
        "LOG id=Z1 patient=ann symptom=fatigue severity=5 duration=45",
        "FILTER symptom=fatigue",
        "REPORT patient=ann",
        "EXIT",
    ]))
    cases.append(save("15_cf_early_exits", "control_flow", "EXIT guards and unreachable trailing input.", [
        "LOG id=E1 patient=ann symptom=fever severity=3 duration=10",
        "BADCMD x=1",
        "EXIT extra=1",
        "LOG id=E2 patient=ann symptom=fever severity=4 duration=10",
        "QUIT",
        "LOG id=E3 patient=ann symptom=fever severity=5 duration=10",
    ]))
    cases.append(save("16_cf_loop_continue_break", "control_flow", "Errors never abort the scan loop.", [
        "LOG id=W1 patient=ann symptom=nausea severity=2 duration=5",
        "UPDATE id=W9 severity=4",
        "FILTER patient=ann",
        "LOG id=W1 patient=ann symptom=nausea severity=3 duration=6",
        "UPDATE id=W1 severity=10",
        "ALERT id=W1",
        "FILTER min_sev=9",
        "REMOVE id=W9",
        "REPORT patient=ann",
        "EXIT",
    ]))
    cases.append(save("17_err_syntax_args", "error_handling", "Malformed tokens and argument arity.", [
        "BOGUS",
        "LOG",
        "LOG id=X1 patient=ann symptom=fever severity=5",
        "LOG id=X2 patient=ann symptom=fever severity=5 duration=10 extra=1",
        "LOG id=X3 patient=ann symptom=fever severity=5 severity=6 duration=10",
        "LOG id=X4 patient=ann symptom=fever severity=five duration=10",
        "LOG id=X5 patient=ann symptom=f&ver severity=5 duration=10",
        "UPDATE id=X1 severity=5 duration=7 extra=2",
        "REPORT patient=ann symptom=fever",
        "REPORT",
        "LEADERBOARD k=0",
        "LEADERBOARD k=51",
        "ROLLBACK n=0",
        "LOG id=X6 patient=ann symptom=cough severity=5 duration=10",
        "FILTER",
        "EXIT",
    ]))
    cases.append(save("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery.", [
        "UPDATE id=ghost severity=5",
        "REMOVE id=ghost",
        "REPORT patient=ghost",
        "LOG id=D1 patient=ann symptom=fever severity=8 duration=20",
        "LOG id=D1 patient=bob symptom=cough severity=3 duration=30",
        "ROLLBACK n=50",
        "REMOVE id=D1",
        "REMOVE id=D1",
        "ROLLBACK n=1",
        "RFILTER",
        "FILTER",
        "UPDATE id=D1 severity=9",
        "REPORT patient=ann",
        "LEADERBOARD k=3",
        "EXIT",
    ]))
    cases.append(save("19_stress_scale", "stress", "620 deterministic mixed operations.", stress_scale()))
    cases.append(save("20_stress_adversarial_churn", "stress", "Interleaved churn with rollbacks and scans.", stress_churn()))
    return cases


def main():
    """Write cases and manifest.json."""
    os.makedirs(CASES, exist_ok=True)
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p366_medical_symptom_tracker_lite",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
