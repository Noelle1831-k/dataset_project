#!/usr/bin/env python3
"""Generate deterministic protocol cases and the manifest for Traffic Predictor Plus."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)


def register(sid, origin, dest, length, speed, capacity, volume, incidents=0, status="open"):
    return ("REGISTER id=%s from=%s to=%s length=%d speed=%d capacity=%d "
            "volume=%d incidents=%d status=%s"
            % (sid, origin, dest, length, speed, capacity, volume, incidents, status))


def build_cases():
    """Return ordered (id, tag, description, lines) tuples."""
    cases = []
    cases.append(("01_smoke_basic", "smoke", "Minimal register, forecast, and report flow.", [
        register("S1", "A", "B", 1200, 60, 3000, 2400), "PREDICT id=S1",
        "REPORT limit=5", "EXIT"]))
    cases.append(("02_smoke_workflow", "smoke", "Stateful workflow with update, route, rollback, and report.", [
        register("S1", "A", "B", 800, 40, 2000, 1500),
        register("S2", "B", "C", 1400, 50, 2600, 1900),
        "UPDATE id=S1 volume=1800", "PREDICT id=S2 horizon=6",
        "REPORT sort=congestion limit=2", "ROUTE from=A to=C", "ROLLBACK n=1",
        "REPORT sort=id", "EXIT"]))

    cases.append(("03_func_crud", "functional", "Create, partial update, remove, and verify deletion.", [
        register("F1", "N1", "N2", 2200, 55, 4200, 3100, 1),
        "UPDATE id=F1 speed=72 volume=1600 incidents=0",
        "PREDICT id=F1 horizon=3", "REMOVE id=F1", "REPORT sort=id", "EXIT"]))
    cases.append(("04_func_horizons", "functional", "Forecast factor sweep across all horizon regimes.", [
        register("H1", "A", "B", 1500, 40, 2000, 1800, 2),
        "PREDICT id=H1 horizon=1", "PREDICT id=H1 horizon=4",
        "PREDICT id=H1 horizon=8", "PREDICT id=H1 horizon=12",
        "PREDICT id=H1 horizon=16", "PREDICT id=H1 horizon=20",
        "PREDICT id=H1 horizon=24", "UPDATE id=H1 incidents=0",
        "PREDICT id=H1 horizon=1", "EXIT"]))
    cases.append(("05_func_route_ties", "functional", "Equal-cost path tie-break and closed-edge exclusion.", [
        register("T1", "A", "B", 1200, 60, 3000, 2100),
        register("T2", "B", "D", 1200, 60, 3000, 2100),
        register("T3", "A", "C", 1200, 60, 3000, 2100),
        register("T4", "C", "D", 1200, 60, 3000, 2100),
        register("T5", "A", "D", 300, 100, 5000, 1000, 0, "closed"),
        "ROUTE from=A to=D horizon=12", "ROUTE from=A to=B",
        "REPORT status=closed limit=5", "EXIT"]))
    cases.append(("06_func_reports", "functional", "Combined status, threshold, sort, and limit predicates.", [
        register("R1", "A", "B", 900, 30, 2500, 3000, 1, "closed"),
        register("R2", "B", "C", 1700, 65, 2000, 3500, 3),
        register("R3", "C", "D", 2400, 80, 5000, 3000, 1),
        register("R4", "D", "E", 3100, 90, 6000, 1200),
        "REPORT status=closed sort=delay limit=2",
        "REPORT sort=volume limit=2",
        "REPORT sort=congestion min_congestion=5000 limit=3",
        "REPORT sort=id", "EXIT"]))
    cases.append(("07_func_rollback_chain", "functional", "Multi-mutation reverse replay then full drain.", [
        register("S1", "A", "B", 1000, 50, 3000, 1800),
        register("S2", "B", "C", 1000, 50, 3000, 1800),
        register("S3", "C", "D", 1000, 50, 3000, 1800),
        "UPDATE id=S1 volume=2600 incidents=2", "REMOVE id=S2",
        "ROLLBACK n=3", "REPORT sort=id",
        "ROLLBACK n=100", "REPORT sort=id", "EXIT"]))
    cases.append(("08_func_alerts_closed", "functional", "Threshold alert transitions and closure policy.", [
        register("A1", "X", "Y", 700, 25, 1500, 4000),
        "UPDATE id=A1 status=closed", "PREDICT id=A1 horizon=5",
        "UPDATE id=A1 status=open volume=900 incidents=0",
        "PREDICT id=A1 horizon=5", "UPDATE id=A1 incidents=10",
        "REPORT sort=congestion", "EXIT"]))
    cases.append(("09_func_cross_state", "functional", "Updates alter routing weights and aggregate report state.", [
        register("R1", "A", "B", 1800, 45, 4000, 2600),
        register("R2", "B", "C", 2600, 50, 3800, 2200),
        "ROUTE from=A to=C horizon=1",
        "UPDATE id=R1 capacity=1200 volume=3900",
        "PREDICT id=R2 horizon=18", "UPDATE id=R1 length=2600 speed=38",
        "ROUTE from=A to=C horizon=9", "REPORT sort=delay limit=2", "EXIT"]))
    cases.append(("10_func_sort_ties", "functional", "Stable identifier tie-breaks across report sort keys.", [
        register("U1", "A", "B", 1000, 50, 3000, 2000),
        register("U2", "A", "B", 1000, 50, 3000, 2000),
        register("U3", "A", "B", 1000, 50, 3000, 2000, 2),
        "REPORT sort=congestion limit=2", "REPORT sort=volume limit=2",
        "REPORT min_congestion=5000 limit=2", "EXIT"]))

    cases.append(("11_edge_empty", "boundary", "Empty registry and degenerate routing behavior.", [
        "", "   ", "REPORT", "ROLLBACK", "PREDICT id=ghost", "ROUTE from=A to=A",
        "REPORT limit=0", "EXIT"]))
    cases.append(("12_edge_thresholds", "boundary", "Exact congestion threshold inclusivity sweeps.", [
        register("T1", "A", "B", 1000, 60, 15500, 10000),
        register("T2", "B", "C", 1000, 60, 10000, 10000),
        register("T3", "C", "D", 1000, 60, 5000, 10000),
        register("T4", "D", "E", 1000, 60, 9000, 8000, 0, "closed"),
        register("T5", "E", "F", 1000, 60, 25000, 10000),
        "REPORT min_congestion=4000 sort=id",
        "REPORT min_congestion=4001 sort=id",
        "REPORT min_congestion=6200 sort=id",
        "REPORT min_congestion=6201 sort=id",
        "REPORT min_congestion=10000 sort=id", "EXIT"]))
    cases.append(("13_edge_zero_extremes", "boundary", "Zero flow, maximum dimensions, and invalid extremes.", [
        register("Z1", "A", "B", 1, 200, 100000, 0),
        "PREDICT id=Z1 horizon=1",
        register("Z2", "B", "C", 200000, 1, 1, 100000, 10),
        "PREDICT id=Z2 horizon=24", "UPDATE id=Z1 speed=-1",
        "UPDATE id=Z1 volume=-5", "UPDATE id=Z1 incidents=11",
        "REPORT sort=congestion limit=2", "EXIT"]))
    cases.append(("14_edge_single_ties", "boundary", "Single-row limits and three-way congestion ties.", [
        register("Q1", "A", "B", 1000, 50, 5000, 4000),
        register("Q2", "A", "B", 1000, 50, 5000, 4000),
        register("Q3", "A", "B", 1000, 50, 5000, 4000),
        "REPORT sort=congestion limit=2", "REPORT sort=id limit=1",
        "ROLLBACK", "REPORT sort=id", "EXIT"]))

    cases.append(("15_cf_early_exits", "control_flow", "Exit guard errors do not terminate before later commands.", [
        register("C1", "A", "B", 1300, 55, 2600, 2100),
        "EXIT trailing=1", "REMOVE id=C1", "REPORT sort=id limit=3", "QUIT"]))
    cases.append(("16_cf_loop_continue_break", "control_flow", "Filter continues, closed-edge breaks, and capped scans.", [
        register("F1", "A", "B", 900, 30, 1500, 3000),
        register("F2", "B", "C", 900, 30, 1500, 3000),
        register("F3", "C", "D", 900, 30, 1500, 3000),
        register("F4", "B", "D", 400, 70, 5000, 900, 0, "closed"),
        register("F5", "A", "C", 1800, 30, 1800, 2800),
        "REPORT min_congestion=8000 limit=1 sort=id",
        "REPORT status=closed limit=2",
        "ROUTE from=A to=D horizon=2", "PREDICT id=F4", "EXIT"]))

    cases.append(("17_err_syntax_args", "error_handling", "Malformed tokens, duplicates, and unknown verbs.", [
        "REGISTER id S1", "REGISTER id=S1 a=b=c", "REGISTER id=S1 id=S2",
        "REGISTER id=S1 from=A to=B length=100 speed=10 capacity=200",
        "ZIP code=123", "UPDATE id=S1", "ROLLBACK n=0", "REPORT sort=foo",
        "REPORT status=moving", "EXIT"]))
    cases.append(("18_err_domain_recovery", "error_handling", "Domain failures followed by successful recovery mutations.", [
        "ROLLBACK n=1", register("R1", "A", "B", 0, 40, 2200, 1200),
        register("R1", "A", "B", 1000, 40, 2200, 1200),
        register("R1", "A", "B", 1000, 40, 2200, 1200),
        "UPDATE id=absent volume=100", "UPDATE id=R1 volume=-1",
        "PREDICT id=absent", "UPDATE id=R1 volume=500 incidents=1",
        "REMOVE id=R1", "PREDICT id=R1", "ROLLBACK n=2",
        "REPORT sort=id", "EXIT"]))

    scale = []
    for index in range(120):
        length = 500 + (index * 37) % 1800
        speed = 30 + (index * 11) % 60
        capacity = 1800 + (index * 53) % 4200
        volume = 600 + (index * 97) % 9000
        scale.append(register("N%03d" % index, "A%03d" % index, "A%03d" % (index + 1),
                              length, speed, capacity, volume, index % 3))
    for index in range(120):
        scale.append("PREDICT id=N%03d horizon=%d" % (index, (index % 24) + 1))
    for index in range(120):
        volume = 500 + (index * 83) % 11000
        scale.append("UPDATE id=N%03d volume=%d incidents=%d"
                     % (index, volume, (index * 7) % 5))
    for index in range(120):
        sort_key = ("id", "congestion", "delay", "volume")[index % 4]
        scale.append("REPORT sort=%s limit=5" % sort_key)
    for index in range(60):
        scale.append("ROUTE from=A%03d to=A%03d horizon=%d"
                     % (index, index + 30, (index % 12) + 1))
    scale.append("EXIT")
    cases.append(("19_stress_scale", "stress", "540-command scale workflow over a 120-segment chain.", scale))

    churn = []
    for cycle in range(80):
        sid = "C%03d" % cycle
        volume = 700 + (cycle * 131) % 5000
        churn.append(register(sid, "A", "B", 800 + cycle % 900, 35 + cycle % 40,
                              2000 + cycle % 3000, volume, cycle % 3))
        churn.append("UPDATE id=%s volume=%d incidents=%d"
                     % (sid, volume + 200, (cycle + 1) % 4))
        churn.append("PREDICT id=%s horizon=%d" % (sid, (cycle % 24) + 1))
        churn.append("REPORT sort=congestion limit=3")
        churn.append("ROLLBACK n=1")
        churn.append("REMOVE id=%s" % sid)
        churn.append("ROLLBACK n=2")
    churn.extend(["REPORT sort=id", "ROLLBACK", "EXIT"])
    cases.append(("20_stress_adversarial_churn", "stress", "560-command create/update/remove/rollback churn.", churn))
    return cases


def main():
    """Write all input files and the schema-2.0 manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    entries = []
    for cid, tag, description, lines in build_cases():
        path = CASES / (cid + ".in")
        text = "\n".join(lines)
        if text:
            text += "\n"
        path.write_text(text, encoding="utf-8")
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p078_traffic_predictor_plus",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with (BASE / "manifest.json").open("w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
