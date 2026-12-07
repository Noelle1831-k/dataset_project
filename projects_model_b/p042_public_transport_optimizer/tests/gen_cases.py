#!/usr/bin/env python3
"""Generate the fixed Model-B acceptance corpus (seed 7777)."""
import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
RNG = random.Random(7777)

def route(rid, mode, distance, minutes, fare, transfers=0, comfort=50):
    return ("REGISTER id={} mode={} distance={} minutes={} fare={} "
            "transfers={} comfort={}").format(rid, mode, distance, minutes, fare, transfers, comfort)

MANUAL = {
"01_smoke_basic": """REGISTER id=R1 mode=BUS distance=12 minutes=35 fare=250 transfers=1 comfort=72
RANK mode=ALL k=1
REPORT
EXIT
""",
"02_smoke_workflow": """REGISTER id=R1 mode=BUS distance=12 minutes=35 fare=250 transfers=1 comfort=72
REGISTER id=M1 mode=METRO distance=8 minutes=18 fare=300 transfers=0 comfort=80
UPDATE id=R1 minutes=28 fare=220
FILTER mode=ALL max_minutes=40 max_fare=350 max_transfers=1 sort=score
REMOVE id=M1
REPORT
QUIT
""",
"03_func_register_modes": "\n".join([
route("B1", "BUS", 10, 20, 200, 0, 50), route("M1", "METRO", 8, 15, 300, 0, 80),
route("T1", "TRAM", 6, 25, 150, 1, 40), route("R1", "RAIL", 40, 55, 900, 2, 90),
"RANK mode=ALL k=4", "FILTER mode=ALL max_minutes=30 max_fare=350 max_transfers=1 sort=score",
"REPORT", "EXIT"]) + "\n",
"04_func_update_fields": "\n".join([
route("U1", "BUS", 20, 50, 400, 3, 30), route("U2", "RAIL", 30, 40, 800, 1, 70),
"UPDATE id=U1 mode=METRO distance=14 minutes=26 fare=320 transfers=0 comfort=65",
"UPDATE id=U2 fare=700 comfort=95", "RANK mode=ALL k=2",
"FILTER mode=METRO max_minutes=30 max_fare=500 max_transfers=2 sort=time",
"REPORT", "EXIT"]) + "\n",
"05_func_remove": "\n".join([
route("K1", "BUS", 5, 15, 100), route("K2", "METRO", 9, 12, 250),
route("K3", "TRAM", 7, 22, 180), "REMOVE id=K2", "FILTER mode=METRO max_minutes=99 max_fare=999 max_transfers=9",
"REPORT", "REMOVE id=K3", "REPORT", "EXIT"]) + "\n",
"06_func_filter_branches": "\n".join([
route("F1", "BUS", 4, 10, 90, 0, 20), route("F2", "BUS", 18, 42, 300, 2, 70),
route("F3", "METRO", 11, 16, 260, 0, 75), route("F4", "TRAM", 9, 31, 150, 1, 45),
"FILTER mode=METRO max_minutes=20 max_fare=300 max_transfers=1 sort=score",
"FILTER mode=ALL max_minutes=31 max_fare=300 max_transfers=2 sort=fare",
"FILTER mode=ALL max_minutes=10 max_fare=100 max_transfers=0 sort=id",
"FILTER mode=RAIL max_minutes=99 max_fare=999 max_transfers=9 sort=time",
"EXIT"]) + "\n",
"07_func_rank_ties": "\n".join([
route("Z9", "BUS", 10, 20, 300, 1, 50), route("A1", "BUS", 10, 20, 300, 1, 50),
route("M5", "BUS", 10, 20, 300, 1, 50), route("Q2", "METRO", 5, 12, 200, 0, 90),
"RANK mode=BUS k=2", "RANK mode=ALL k=5", "FILTER mode=BUS max_minutes=20 max_fare=300 max_transfers=1 sort=score",
"EXIT"]) + "\n",
"08_func_rollback_chain": "\n".join([
route("V1", "BUS", 10, 20, 200), route("V2", "TRAM", 12, 25, 250),
"UPDATE id=V1 minutes=18 fare=180", "REMOVE id=V2", "ROLLBACK n=1",
"ROLLBACK n=2", "ROLLBACK n=3", "FILTER mode=ALL max_minutes=99 max_fare=999 max_transfers=9",
"REPORT", "EXIT"]) + "\n",
"09_func_report_stats": "\n".join([
route("S1", "BUS", 3, 9, 100, 0, 10), route("S2", "BUS", 15, 33, 200, 1, 40),
route("S3", "METRO", 8, 17, 300, 0, 60), route("S4", "RAIL", 60, 75, 700, 2, 80),
"REPORT", "UPDATE id=S4 fare=750", "REPORT", "REMOVE id=S1", "REPORT", "EXIT"]) + "\n",
"10_func_mixed_workflow": "\n".join([
route("A10", "BUS", 8, 18, 160, 0, 35), route("B10", "METRO", 12, 21, 340, 1, 85),
route("C10", "TRAM", 5, 14, 120, 0, 25),
"UPDATE id=A10 comfort=90", "FILTER mode=ALL max_minutes=25 max_fare=400 max_transfers=1 sort=score",
"RANK mode=ALL k=2", "REMOVE id=C10", "ROLLBACK n=1",
"UPDATE id=B10 fare=250", "REPORT", "FILTER mode=ALL max_minutes=25 max_fare=400 max_transfers=1 sort=id",
"EXIT"]) + "\n",
"11_edge_empty": """REPORT
FILTER mode=ALL max_minutes=10 max_fare=10 max_transfers=0
RANK mode=ALL k=1
ROLLBACK n=1
FILTER mode=BUS max_minutes=999 max_fare=999 max_transfers=9
EXIT
""",
"12_edge_thresholds": "\n".join([
route("T1", "BUS", 1, 1, 0, 0, 0), route("T2", "BUS", 1000, 1440, 100000, 10, 100),
"FILTER mode=BUS max_minutes=1 max_fare=0 max_transfers=0 sort=score",
"FILTER mode=BUS max_minutes=1439 max_fare=99999 max_transfers=9 sort=score",
"FILTER mode=BUS max_minutes=1440 max_fare=100000 max_transfers=10 sort=score",
"REGISTER id=T3 mode=TRAM distance=1001 minutes=1 fare=0 transfers=0 comfort=0",
"REGISTER id=T4 mode=TRAM distance=1 minutes=1441 fare=0 transfers=0 comfort=0",
"UPDATE id=T2 transfers=11", "REPORT", "EXIT"]) + "\n",
"13_edge_zero_neg_extremes": "\n".join([
route("X1", "TRAM", 1, 1, 0, 0, 0),
"REGISTER id=X2 mode=TRAM distance=0 minutes=1 fare=0 transfers=0 comfort=0",
"REGISTER id=X3 mode=TRAM distance=1 minutes=1 fare=-1 transfers=0 comfort=0",
"REGISTER id=X4 mode=TRAM distance=1 minutes=1 fare=0 transfers=11 comfort=0",
"REGISTER id=X5 mode=TRAM distance=1 minutes=1 fare=0 transfers=0 comfort=101",
"UPDATE id=X1 fare=-5", "UPDATE id=X1 comfort=100",
"FILTER mode=TRAM max_minutes=1 max_fare=0 max_transfers=0 sort=score", "REPORT", "EXIT"]) + "\n",
"14_edge_single_and_ties": "\n".join([
route("ONE", "RAIL", 50, 60, 900, 2, 95), "REPORT", "RANK mode=RAIL k=50",
route("AAA", "RAIL", 50, 60, 900, 2, 95), route("ZZZ", "RAIL", 50, 60, 900, 2, 95),
"RANK mode=RAIL k=3", "FILTER mode=RAIL max_minutes=60 max_fare=900 max_transfers=2 sort=id",
"EXIT"]) + "\n",
"15_cf_early_exits": "\n".join([
route("E1", "BUS", 10, 20, 200), "RANK mode=ALL k=1", "EXIT",
"REGISTER id=E2 mode=BUS distance=1 minutes=1 fare=0 transfers=0 comfort=0",
"REPORT", "BOGUS"]) + "\n",
"16_cf_loop_quirk": "\n\n".join([
route("L1", "METRO", 6, 12, 220, 0, 70), "", "BOGUS",
route("L2", "METRO", 20, 44, 500, 2, 20), "",
"UPDATE id=L2 minutes=40", "FILTER mode=METRO max_minutes=45 max_fare=600 max_transfers=2 sort=score",
"REPORT", "", "QUIT", route("L3", "BUS", 1, 1, 1)]) + "\n",
"17_err_syntax_args": "\n".join([
"BOGUS", "REGISTER", "REGISTER id=E1 mode=BUS distance=12 minutes=35 fare=250 transfers=1",
"REGISTER id=E1 mode=CAR distance=12 minutes=35 fare=250 transfers=1 comfort=50",
"REGISTER id=E1 mode=BUS distance=x minutes=35 fare=250 transfers=1 comfort=50",
"UPDATE id=E1", "REMOVE id=", "ROLLBACK n=0", "ROLLBACK n=abc",
"FILTER mode=BUS max_minutes=10 max_fare=100 max_transfers=0 sort=bad",
"REPORT x=1", "REGISTER id=E1 mode=BUS distance=12 minutes=35 fare=250 transfers=1 comfort=50",
"UPDATE id=E1 comfort=75", "REPORT", "EXIT"]) + "\n",
"18_err_domain_recovery": "\n".join([
route("G1", "BUS", 10, 20, 200), route("G1", "BUS", 10, 20, 200),
"UPDATE id=NOPE minutes=12", "REMOVE id=NOPE", "UPDATE id=G1 mode=CAR",
"UPDATE id=G1 transfers=99", "ROLLBACK n=2", "ROLLBACK n=1",
route("G2", "METRO", 15, 25, 350, 1, 60), "UPDATE id=G2 fare=300", "REMOVE id=G2",
"ROLLBACK n=1", "FILTER mode=ALL max_minutes=30 max_fare=400 max_transfers=1 sort=score",
"REPORT", "EXIT"]) + "\n",
}

def stress_scale():
    lines = []
    for i in range(300):
        rid = "S{:03d}".format(i)
        mode = ("BUS", "METRO", "TRAM", "RAIL")[i % 4]
        lines.append(route(rid, mode, 1 + i % 100, 2 + i % 140, (i * 37) % 5000,
                           i % 6, (i * 13) % 101))
    for i in range(120):
        rid = "S{:03d}".format((i * 7) % 300)
        field = ("minutes", "fare", "comfort", "transfers")[i % 4]
        value = (i % 140 + 2) if field == "minutes" else ((i * 29) % 5000 if field == "fare" else i % 101)
        lines.append("UPDATE id={} {}={}".format(rid, field, value))
    for i in range(100):
        mode = ("ALL", "BUS", "METRO", "TRAM", "RAIL")[i % 5]
        if i % 3 == 0:
            lines.append("RANK mode={} k={}".format(mode, 1 + i % 10))
        else:
            lines.append("FILTER mode={} max_minutes={} max_fare={} max_transfers={} sort={}".format(
                mode, 20 + i % 300, 100 + i * 7, i % 4, ("score", "time", "fare", "id")[i % 4]))
    for i in range(50):
        lines.append("REMOVE id=S{:03d}".format((i * 11) % 300))
    for i in range(30):
        lines.append("REPORT")
    lines.append("EXIT")
    return "\n".join(lines) + "\n"

def stress_churn():
    lines = []
    active = []
    for i in range(24):
        rid = "C{:02d}".format(i)
        lines.append(route(rid, ("BUS", "METRO", "TRAM", "RAIL")[i % 4],
                           2 + (i * 3) % 40, 8 + (i * 5) % 60, (i * 90) % 800,
                           i % 3, (i * 9) % 100))
        active.append(rid)
    counter = 24
    for step in range(260):
        action = RNG.randrange(6)
        if action == 0:
            rid = "C{:02d}".format(counter)
            counter += 1
            lines.append(route(rid, ("BUS", "METRO", "TRAM", "RAIL")[step % 4],
                               1 + step % 55, 4 + step % 90, (step * 31) % 900,
                               step % 4, (step * 7) % 101))
            active.append(rid)
        elif action == 1 and active:
            rid = active[RNG.randrange(len(active))]
            lines.append("UPDATE id={} {}={}".format(rid, ("minutes", "fare", "comfort")[step % 3],
                                                      1 + step % 120))
        elif action == 2 and active:
            pos = RNG.randrange(len(active))
            lines.append("REMOVE id=" + active.pop(pos))
        elif action == 3:
            lines.append("ROLLBACK n={}".format(1 + step % 4))
        elif action == 4:
            lines.append("FILTER mode={} max_minutes={} max_fare={} max_transfers={} sort={}".format(
                ("ALL", "BUS", "METRO", "TRAM")[step % 4], 20 + step % 100,
                50 + step % 700, step % 4, ("score", "time", "fare", "id")[step % 4]))
        else:
            lines.append("REPORT" if step % 9 else "RANK mode=ALL k={}".format(1 + step % 6))
    lines.extend(["REPORT", "EXIT"])
    return "\n".join(lines) + "\n"

GENERATED = {"19_stress_scale": ("stress", stress_scale(), "600+ deterministic registrations, updates, queries and removals"),
             "20_stress_adversarial_churn": ("stress", stress_churn(), "interleaved create/update/remove/rollback/query cycles")}
META = {
"01_smoke_basic": ("smoke", "basic register, rank and report"),
"02_smoke_workflow": ("smoke", "multi-command workflow with update, filter and remove"),
"03_func_register_modes": ("functional", "all transport modes and mixed ranking"),
"04_func_update_fields": ("functional", "partial updates across modes and fields"),
"05_func_remove": ("functional", "remove effects on filter and report"),
"06_func_filter_branches": ("functional", "mode predicates and every sort branch"),
"07_func_rank_ties": ("functional", "equal-score ranking tie breaks"),
"08_func_rollback_chain": ("functional", "multi-step rollback restoration"),
"09_func_report_stats": ("functional", "median and percentile rollups"),
"10_func_mixed_workflow": ("functional", "cross-command state and rollback replay"),
"11_edge_empty": ("boundary", "empty-state behavior for every query"),
"12_edge_thresholds": ("boundary", "inclusive bound and just-over-bound sweeps"),
"13_edge_zero_neg_extremes": ("boundary", "zero values and rejected negatives"),
"14_edge_single_and_ties": ("boundary", "single route and three-way ties"),
"15_cf_early_exits": ("control_flow", "EXIT short-circuits following input"),
"16_cf_loop_quirk": ("control_flow", "blank lines, errors, continue and QUIT"),
"17_err_syntax_args": ("error_handling", "syntax and argument errors followed by recovery"),
"18_err_domain_recovery": ("error_handling", "duplicate/not-found/range errors with recovery"),
}

def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = []
    for case_id in sorted(MANUAL):
        tag, desc = META[case_id]
        body = MANUAL[case_id]
        path = os.path.join(CASES_DIR, case_id + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(body)
        cases.append({"id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
                      "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
                      "timeout_ms": 2000, "description": desc})
    for case_id in sorted(GENERATED):
        tag, body, desc = GENERATED[case_id]
        with open(os.path.join(CASES_DIR, case_id + ".in"), "w", encoding="utf-8") as handle:
            handle.write(body)
        cases.append({"id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
                      "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
                      "timeout_ms": 2000, "description": desc})
    manifest = {"schema_version": "2.0", "task_id": "p042_public_transport_optimizer",
                "default_timeout_ms": 2000, "float_tol": None, "cases": cases}
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated {} cases".format(len(cases)))

if __name__ == "__main__":
    main()
