#!/usr/bin/env python3
"""Generate deterministic ThreatHunter protocol cases and manifest."""

import json
import os
import random


ROOT = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(ROOT, "cases")
TASK_ID = "p085_threathunter"
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, description, lines):
    """Queue one case with a normalized newline-terminated input."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": list(lines),
    })


add("01_smoke_basic", "smoke", "Register, inspect, filter, and remove one threat.", [
    "REGISTER id=T001 severity=4 confidence=87 source=ids host=web01",
    "UPDATE id=T001 status=INVESTIGATING",
    "FILTER severity_min=4",
    "LEADERBOARD top=2",
    "REPORT id=T001",
    "REPORT",
    "REMOVE id=T001",
    "REPORT",
    "EXIT",
])

add("02_smoke_workflow", "smoke", "A multi-record triage workflow with rollback.", [
    "REGISTER id=T101 severity=5 confidence=96 source=edr host=db01",
    "REGISTER id=T102 severity=3 confidence=71 source=fw host=edge01 status=INVESTIGATING",
    "REGISTER id=T103 severity=1 confidence=44 source=proxy host=web02 status=MITIGATED",
    "UPDATE id=T102 confidence=88 status=MITIGATED",
    "FILTER status=MITIGATED sort=risk_desc",
    "LEADERBOARD top=3",
    "REPORT",
    "ROLLBACK steps=1",
    "REPORT id=T102",
    "EXIT",
])


variants = [
    "REGISTER id=A1 severity=1 confidence=0 source=fw host=h1",
    "REGISTER id=A2 severity=2 confidence=45 source=ids host=h2 status=INVESTIGATING",
    "REGISTER id=A3 severity=3 confidence=70 source=proxy host=h3 status=MITIGATED",
    "REGISTER id=A4 severity=4 confidence=91 source=edr host=h4 status=CLOSED",
    "REGISTER id=A5 severity=5 confidence=100 source=dns host=h5",
    "REPORT",
    "FILTER sort=id_asc",
    "REPORT id=A4",
]
add("03_func_register_variants", "functional", "Registration defaults, status variants, and ordering.", variants)


updates = [
    "REGISTER id=B1 severity=2 confidence=30 source=ids host=web07",
    "REGISTER id=B2 severity=5 confidence=80 source=edr host=db02",
    "UPDATE id=B1 severity=5",
    "UPDATE id=B1 confidence=90 status=INVESTIGATING",
    "UPDATE id=B2 source=proxy host=edge09 status=CLOSED",
    "FILTER id_asc=ignored",
    "REPORT id=B1",
    "REPORT id=B2",
    "LEADERBOARD top=2",
    "REPORT",
]
updates.remove("FILTER id_asc=ignored")
updates.insert(6, "FILTER sort=risk_desc")
add("04_func_update_policy", "functional", "Field-by-field updates and derived-risk refresh.", updates)


add("05_func_remove_rollback", "functional", "Removal followed by single and multi-step restoration.", [
    "REGISTER id=C1 severity=3 confidence=55 source=ids host=h1",
    "REGISTER id=C2 severity=4 confidence=66 source=fw host=h2",
    "REGISTER id=C3 severity=2 confidence=77 source=edr host=h3",
    "REMOVE id=C2",
    "FILTER",
    "ROLLBACK",
    "FILTER",
    "REMOVE id=C1",
    "REMOVE id=C3",
    "ROLLBACK steps=2",
    "LEADERBOARD top=4",
    "EXIT",
])


add("06_func_filter_ranges", "functional", "Inclusive range predicates over severity and confidence.", [
    "REGISTER id=D1 severity=1 confidence=10 source=fw host=edge1",
    "REGISTER id=D2 severity=2 confidence=25 source=ids host=edge2",
    "REGISTER id=D3 severity=3 confidence=50 source=edr host=db1",
    "REGISTER id=D4 severity=4 confidence=75 source=proxy host=web1",
    "REGISTER id=D5 severity=5 confidence=100 source=dns host=web2",
    "FILTER severity_min=2 severity_max=4 confidence_min=25 confidence_max=75",
    "FILTER severity_min=4 sort=risk_desc",
    "FILTER confidence_max=25 sort=confidence_desc",
    "FILTER source=edr",
    "FILTER host=web2 status=OPEN",
    "EXIT",
])


add("07_func_sort_ties", "functional", "All deterministic sort modes and tie-breaking.", [
    "REGISTER id=E3 severity=4 confidence=60 source=ids host=h3",
    "REGISTER id=E1 severity=4 confidence=60 source=ids host=h1",
    "REGISTER id=E2 severity=4 confidence=60 source=ids host=h2",
    "REGISTER id=E4 severity=2 confidence=95 source=fw host=h4",
    "FILTER sort=id_desc",
    "FILTER sort=risk_asc",
    "FILTER sort=risk_desc limit=3",
    "FILTER sort=confidence_asc",
    "FILTER sort=severity_desc",
    "LEADERBOARD top=5",
    "EXIT",
])


add("08_func_report_metrics", "functional", "Median, percentile, mean, and risk rollups.", [
    "REGISTER id=F1 severity=1 confidence=0 source=fw host=h1 status=OPEN",
    "REGISTER id=F2 severity=2 confidence=20 source=ids host=h2 status=INVESTIGATING",
    "REGISTER id=F3 severity=3 confidence=40 source=edr host=h3 status=MITIGATED",
    "REGISTER id=F4 severity=4 confidence=60 source=proxy host=h4 status=CLOSED",
    "REGISTER id=F5 severity=5 confidence=80 source=dns host=h5 status=OPEN",
    "REGISTER id=F6 severity=2 confidence=100 source=ids host=h6 status=OPEN",
    "REPORT",
    "LEADERBOARD top=4",
    "REMOVE id=F6",
    "REPORT",
    "EXIT",
])


add("09_func_rollback_chain", "functional", "Stack-ordered undo across register, update, and remove.", [
    "REGISTER id=G1 severity=1 confidence=10 source=fw host=h1",
    "UPDATE id=G1 severity=2",
    "UPDATE id=G1 confidence=30",
    "REGISTER id=G2 severity=3 confidence=40 source=ids host=h2",
    "REMOVE id=G2",
    "ROLLBACK steps=3",
    "FILTER",
    "REPORT id=G1",
    "ROLLBACK steps=2",
    "FILTER",
    "REPORT",
    "EXIT",
])


add("10_func_cross_state", "functional", "Chained state changes, bounded output, and detail views.", [
    "REGISTER id=H1 severity=5 confidence=90 source=edr host=db1",
    "REGISTER id=H2 severity=4 confidence=90 source=edr host=db2",
    "REGISTER id=H3 severity=3 confidence=90 source=edr host=db3",
    "UPDATE id=H1 status=INVESTIGATING",
    "REMOVE id=H2",
    "ROLLBACK steps=1",
    "UPDATE id=H2 status=MITIGATED",
    "FILTER status=MITIGATED limit=0",
    "FILTER status=MITIGATED limit=1 sort=id_desc",
    "REPORT id=H1",
    "REPORT",
    "EXIT",
])


add("11_edge_empty", "boundary", "Empty stream state, empty filters, and unavailable undo.", [
    "",
    "   ",
    "ROLLBACK",
    "FILTER",
    "LEADERBOARD",
    "REPORT",
    "FILTER limit=0",
    "LEADERBOARD top=20",
    "EXIT",
    "",
])


thresholds = [
    "REGISTER id=J1 severity=1 confidence=0 source=fw host=h1",
    "REGISTER id=J2 severity=5 confidence=100 source=edr host=h2",
    "REGISTER id=J3 severity=3 confidence=50 source=ids host=h3",
    "FILTER severity_min=5",
    "FILTER severity_max=1",
    "FILTER confidence_min=0",
    "FILTER confidence_max=100",
    "FILTER severity_min=3 severity_max=3",
    "FILTER confidence_min=50 confidence_max=50",
    "FILTER confidence_min=51",
    "LEADERBOARD top=3",
    "EXIT",
]
add("12_edge_thresholds", "boundary", "Exact inclusive boundaries and just-outside sweeps.", thresholds)


add("13_edge_zero_neg_extremes", "boundary", "Zero limits, invalid negatives, and undo distance edges.", [
    "FILTER limit=0",
    "REGISTER id=K1 severity=0 confidence=50 source=fw host=h1",
    "REGISTER id=K2 severity=6 confidence=50 source=fw host=h1",
    "REGISTER id=K3 severity=3 confidence=101 source=fw host=h1",
    "ROLLBACK steps=0",
    "ROLLBACK steps=101",
    "ROLLBACK",
    "REPORT",
    "REGISTER id=K4 severity=1 confidence=0 source=fw host=h1",
    "LEADERBOARD top=1",
    "FILTER confidence_max=0",
    "REPORT",
    "EXIT",
])


add("14_edge_single_and_ties", "boundary", "Single-entity queries and equal-risk id ties.", [
    "REGISTER id=L4 severity=4 confidence=60 source=ids host=h4",
    "REGISTER id=L2 severity=4 confidence=60 source=ids host=h2",
    "REGISTER id=L3 severity=4 confidence=60 source=ids host=h3",
    "REPORT id=L2",
    "FILTER status=OPEN sort=confidence_desc",
    "FILTER sort=id_desc limit=2",
    "LEADERBOARD top=3",
    "LEADERBOARD top=1",
    "EXIT",
])


add("15_cf_early_exits", "control_flow", "QUIT short-circuits the stream; blank lines are skipped.", [
    "",
    "REGISTER id=M1 severity=2 confidence=33 source=fw host=h1",
    "REPORT id=M1",
    "",
    "QUIT",
    "REGISTER id=M2 severity=5 confidence=99 source=edr host=h2",
    "REPORT",
    "BOGUS",
])


add("16_cf_loop_continue", "control_flow", "Repeated guarded queries followed by EXIT.", [
    "REGISTER id=N1 severity=1 confidence=15 source=proxy host=web1",
    "REGISTER id=N2 severity=3 confidence=45 source=proxy host=web2",
    "REGISTER id=N3 severity=5 confidence=95 source=edr host=db1",
    "FILTER limit=0",
    "FILTER severity_max=1",
    "FILTER severity_min=5",
    "REPORT id=N1",
    "REPORT id=N3",
    "LEADERBOARD top=1",
    "LEADERBOARD top=20",
    "REPORT",
    "EXIT",
    "FILTER",
    "REMOVE id=N1",
])


add("17_err_syntax_args", "error_handling", "Malformed tokens, invalid types, and bad argument keys.", [
    "BOGUS",
    "REGISTER id=T1 severity=4 confidence=80 source=ids host=web01 extra=1",
    "REGISTER id=T2 severity=5 confidence=50 source=ids",
    "REGISTER id=T3 severity=abc confidence=50 source=ids host=web02",
    "REGISTER id=T4 severity=-1 confidence=50 source=ids host=web02",
    "REGISTER id=T5 severity=2 confidence=30 source=ids host=web02 trailing",
    "UPDATE id=T1",
    "UPDATE id=T1 severity=9",
    "FILTER sort=unknown",
    "LEADERBOARD top=0",
    "REPORT foo=bar",
    "REMOVE",
    "REGISTER id=T6 severity=3 confidence=60 source=edr host=web03",
    "REPORT id=T6",
    "EXIT",
])


add("18_err_domain_recovery", "error_handling", "Duplicate and missing entities recover into valid work.", [
    "REGISTER id=U1 severity=3 confidence=70 source=ids host=h1",
    "REGISTER id=U1 severity=4 confidence=80 source=ids host=h1",
    "UPDATE id=NOPE status=CLOSED",
    "UPDATE id=U1 status=UNKNOWN",
    "REMOVE id=NOPE",
    "REPORT id=NOPE",
    "ROLLBACK steps=5",
    "REMOVE id=U1",
    "ROLLBACK",
    "UPDATE id=U1 status=CLOSED confidence=88",
    "FILTER status=CLOSED",
    "REPORT",
    "ROLLBACK steps=2",
    "REPORT",
    "EXIT",
])


def stress_scale():
    """Build a 600-command mixed deterministic workload."""
    lines = []
    ids = []
    sources = ["ids", "edr", "fw", "proxy", "dns"]
    statuses = ["OPEN", "INVESTIGATING", "MITIGATED", "CLOSED"]
    for index in range(70):
        ident = "S%03d" % index
        ids.append(ident)
        lines.append("REGISTER id=%s severity=%d confidence=%d source=%s host=h%03d status=%s" % (
            ident, RNG.randint(1, 5), RNG.randint(0, 100),
            RNG.choice(sources), index, RNG.choice(statuses)))
    for _ in range(240):
        ident = RNG.choice(ids)
        lines.append("UPDATE id=%s severity=%d confidence=%d status=%s" % (
            ident, RNG.randint(1, 5), RNG.randint(0, 100), RNG.choice(statuses)))
    for _ in range(100):
        lines.append("FILTER severity_min=%d confidence_min=%d sort=%s limit=%d" % (
            RNG.randint(1, 4), RNG.randint(0, 80),
            RNG.choice(["id_asc", "risk_desc", "confidence_desc", "severity_asc"]),
            RNG.randint(0, 8)))
    for _ in range(60):
        lines.append("LEADERBOARD top=%d" % RNG.randint(1, 8))
    for _ in range(30):
        lines.append("REPORT")
    for _ in range(40):
        lines.append("REMOVE id=%s" % RNG.choice(ids))
    for _ in range(30):
        lines.append("ROLLBACK steps=%d" % RNG.randint(1, 4))
    for _ in range(20):
        lines.append("REPORT id=%s" % RNG.choice(ids))
    lines.append("EXIT")
    return lines


add("19_stress_scale", "stress", "600 deterministic mixed mutations, filters, ranks, and reports.", stress_scale())


def adversarial_churn():
    """Build interleaved create/update/remove/rollback/query cycles."""
    lines = ["REGISTER id=P%03d severity=3 confidence=50 source=ids host=h%03d" % (i, i)
             for i in range(20)]
    for cycle in range(60):
        for offset in range(2):
            ident = "C%02d%02d" % (cycle, offset)
            lines.append("REGISTER id=%s severity=%d confidence=%d source=edr host=churn%02d" % (
                ident, RNG.randint(1, 5), RNG.randint(0, 100), cycle))
        for offset in range(2):
            lines.append("UPDATE id=%s severity=%d status=%s" % (
                RNG.choice(["P%03d" % RNG.randrange(20), "C%02d%02d" % (cycle, 0)]),
                RNG.randint(1, 5), RNG.choice(["OPEN", "INVESTIGATING", "MITIGATED"])))
        lines.append("REMOVE id=%s" % RNG.choice(["P%03d" % RNG.randrange(20), "C%02d00" % cycle]))
        lines.append("ROLLBACK steps=%d" % RNG.randint(1, 3))
        lines.append("FILTER severity_min=%d sort=risk_desc limit=3" % RNG.randint(1, 4))
        lines.append("LEADERBOARD top=3")
        lines.append("REPORT")
    lines.append("EXIT")
    return lines


add("20_stress_adversarial_churn", "stress", "Interleaved churn cycles with restore and requery.", adversarial_churn())


def main():
    """Write all .in files and the manifest deterministically."""
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        in_file = "cases/%s.in" % case["id"]
        path = os.path.join(ROOT, in_file)
        content = "\n".join(case["lines"]) + "\n"
        with open(path, "w", encoding="utf-8", newline="\n") as handle:
            handle.write(content)
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": in_file,
            "out_file": "cases/%s.out" % case["id"],
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8", newline="\n") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
