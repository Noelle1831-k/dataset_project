"""Generate the deterministic 20-case Model-B acceptance suite with seed 7777."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES = os.path.join(ROOT, "tests", "cases")
KINDS = ("road", "signal", "transit")
ZONES = ("north", "south", "east", "west")
CASES_LIST = []


def add(case_id, tag, lines, description):
    """Write one input file and append its manifest descriptor."""
    os.makedirs(CASES, exist_ok=True)
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASES_LIST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def asset_lines(prefix, count, cap=200, mode="balanced"):
    """Build a deterministic family of valid ADD commands."""
    lines = ["INIT cap=%d mode=%s" % (cap, mode)]
    for i in range(count):
        lines.append("ADD id=%s%03d kind=%s zone=%s flow=%d capacity=%d" % (
            prefix, i, KINDS[i % 3], ZONES[i % 4],
            (i * 137 + 50) % 1200, 300 + (i % 5) * 100))
    return lines


def build_scale(rng):
    """600-command scale case with live-id-safe mutations."""
    lines = ["INIT cap=260 mode=balanced"]
    live = []
    for i in range(300):
        ident = "S%03d" % i
        live.append(ident)
        lines.append("ADD id=%s kind=%s zone=%s flow=%d capacity=%d" % (
            ident, KINDS[i % 3], ZONES[(i * 7) % 4],
            rng.randint(0, 2500), rng.randint(100, 1400)))
    for step in range(300):
        choice = step % 10
        if choice < 5:
            ident = live[rng.randrange(len(live))]
            lines.append("UPDATE id=%s flow=%d capacity=%d" % (
                ident, rng.randint(0, 2600), rng.randint(80, 1600)))
        elif choice < 8:
            ident = live.pop(rng.randrange(len(live)))
            lines.append("REMOVE id=%s" % ident)
        elif choice == 8:
            lines.append("ROLLBACK n=%d" % rng.randint(1, 3))
        else:
            if step % 20 == 9:
                lines.append("FILTER sort=util order=desc k=8 min_util=3000")
            else:
                lines.append("REPORT")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def build_churn(rng):
    """650-command interleaved create/update/remove/rollback/query case."""
    lines = ["INIT cap=140 mode=priority"]
    live = []
    serial = 0
    for step in range(650):
        choice = step % 10
        if choice < 2 or (choice >= 5 and not live):
            ident = "C%03d" % serial
            serial += 1
            live.append(ident)
            lines.append("ADD id=%s kind=%s zone=%s flow=%d capacity=%d" % (
                ident, KINDS[(step + serial) % 3], ZONES[step % 4],
                rng.randint(0, 1400), rng.randint(90, 1300)))
        elif choice < 5:
            ident = live[rng.randrange(len(live))]
            lines.append("UPDATE id=%s flow=%d capacity=%d zone=%s" % (
                ident, rng.randint(0, 1800), rng.randint(100, 1500),
                ZONES[rng.randrange(4)]))
        elif choice < 7:
            ident = live.pop(rng.randrange(len(live)))
            lines.append("REMOVE id=%s" % ident)
        elif choice == 7:
            lines.append("ROLLBACK n=%d" % rng.randint(1, 4))
        elif choice == 8:
            lines.append("FILTER sort=util order=desc k=5 level=CRITICAL")
        else:
            lines.append("REPORT")
    lines.extend(["FILTER k=10 sort=util order=desc", "REPORT", "QUIT"])
    return lines


def main():
    rng = random.Random(7777)
    add("01_smoke_basic", "smoke", [
        "INIT cap=10 mode=balanced",
        "ADD id=R1 kind=road zone=north flow=120 capacity=400",
        "ADD id=T1 kind=transit zone=south flow=80 capacity=200",
        "FILTER", "REPORT", "EXIT"], "Basic init/add/list/report/exit path.")
    add("02_smoke_workflow", "smoke", [
        "INIT cap=8 mode=priority",
        "ADD id=A1 kind=road zone=east flow=600 capacity=800",
        "ADD id=A2 kind=signal zone=west flow=200 capacity=500",
        "UPDATE id=A2 flow=450",
        "REMOVE id=A1",
        "ROLLBACK n=2",
        "FILTER sort=util order=desc",
        "REPORT", "QUIT"], "Cross-command workflow with undo and quit.")
    add("03_func_add_variants", "functional", asset_lines("A", 9, 12) + [
        "FILTER kind=transit",
        "FILTER zone=north sort=id",
        "REPORT", "EXIT"], "Every kind/zone combination and ADD validation path.")
    add("04_func_update_remove", "functional", [
        "INIT cap=9", "ADD id=X1 kind=road zone=north flow=300 capacity=500",
        "ADD id=X2 kind=signal zone=east flow=40 capacity=250",
        "ADD id=X3 kind=transit zone=south flow=900 capacity=1000",
        "UPDATE id=X1 flow=450", "UPDATE id=X2 capacity=80",
        "UPDATE id=X3 zone=west capacity=1200",
        "FILTER sort=util order=desc", "REMOVE id=X2",
        "ROLLBACK n=1", "REPORT", "EXIT"],
        "Optional UPDATE fields, REMOVE, and restore.")
    add("05_func_filter_predicates", "functional", [
        "INIT cap=30 mode=balanced",
        "ADD id=K1 kind=road zone=north flow=100 capacity=1000",
        "ADD id=K2 kind=road zone=south flow=6000 capacity=10000",
        "ADD id=K3 kind=signal zone=east flow=7000 capacity=10000",
        "ADD id=K4 kind=signal zone=west flow=9000 capacity=10000",
        "ADD id=K5 kind=transit zone=north flow=12000 capacity=10000",
        "FILTER kind=road zone=north",
        "FILTER level=MEDIUM",
        "FILTER min_util=6000 max_util=9000 sort=util order=asc",
        "FILTER min_util=9001 max_util=20000 k=2",
        "REPORT", "EXIT"], "All predicate dimensions and inclusive ranges.")
    add("06_func_sort_ties", "functional", [
        "INIT cap=20",
        "ADD id=Z9 kind=road zone=north flow=500 capacity=1000",
        "ADD id=Z1 kind=signal zone=north flow=500 capacity=1000",
        "ADD id=Z5 kind=transit zone=north flow=500 capacity=1000",
        "ADD id=M2 kind=road zone=south flow=250 capacity=1000",
        "ADD id=A0 kind=signal zone=east flow=1000 capacity=1000",
        "FILTER sort=util order=desc",
        "FILTER sort=util order=asc k=3",
        "FILTER sort=id order=desc k=2", "REPORT", "EXIT"],
        "Multi-key sorting, descending ties, and top-K truncation.")
    add("07_func_rollback_chain", "functional", [
        "INIT cap=6 mode=priority",
        "ADD id=Q1 kind=road zone=north flow=700 capacity=700",
        "UPDATE id=Q1 flow=300 capacity=900",
        "ADD id=Q2 kind=signal zone=east flow=500 capacity=1000",
        "REMOVE id=Q1",
        "ROLLBACK n=3", "REPORT",
        "ROLLBACK n=1", "FILTER", "ROLLBACK n=99", "EXIT"],
        "Replay chain across add/update/remove and journal exhaustion.")
    add("08_func_report_metrics", "functional", [
        "INIT cap=20 mode=balanced",
        "ADD id=P1 kind=road zone=north flow=1000 capacity=4000",
        "ADD id=P2 kind=signal zone=east flow=2000 capacity=4000",
        "ADD id=P3 kind=transit zone=south flow=3000 capacity=8000",
        "ADD id=P4 kind=road zone=west flow=500 capacity=1000",
        "REPORT", "REMOVE id=P2", "REPORT",
        "ADD id=P5 kind=signal zone=north flow=9000 capacity=10000",
        "REPORT", "EXIT"], "Mean, median, peak tie-break, alerts, and history.")
    add("09_func_modes_capacity", "functional", [
        "INIT cap=3 mode=priority",
        "ADD id=M1 kind=road zone=north flow=7001 capacity=10000",
        "ADD id=M2 kind=signal zone=east flow=7000 capacity=10000",
        "ADD id=M3 kind=transit zone=south flow=8500 capacity=10000",
        "REPORT", "ADD id=M4 kind=road zone=west flow=1 capacity=1",
        "REMOVE id=M2", "INIT cap=3 mode=balanced",
        "ADD id=B1 kind=road zone=north flow=8501 capacity=10000",
        "ADD id=B2 kind=signal zone=east flow=8500 capacity=10000",
        "REPORT", "EXIT"], "Priority/balanced alert cutoffs and capacity refusal.")
    add("10_func_topk_range", "functional", [
        "INIT cap=15", "ADD id=L1 kind=road zone=north flow=0 capacity=500",
        "ADD id=L2 kind=signal zone=south flow=333 capacity=1000",
        "ADD id=L3 kind=transit zone=east flow=999 capacity=1000",
        "ADD id=L4 kind=road zone=west flow=2001 capacity=2000",
        "FILTER sort=util order=desc k=0",
        "FILTER sort=util order=desc k=1",
        "FILTER min_util=5000 max_util=9999 sort=id",
        "FILTER sort=util order=asc k=2", "REPORT", "EXIT"],
        "Top-K edge values zero/one, ranges, and ascending utilization.")
    add("11_edge_empty", "boundary", [
        "INIT cap=1 mode=priority", "FILTER", "FILTER k=0",
        "REPORT", "ROLLBACK n=1", "REMOVE id=NONE",
        "UPDATE id=NONE flow=0", "REPORT", "EXIT"],
        "Empty registry, no-match filters, and recoverable misses.")
    add("12_edge_thresholds", "boundary", [
        "INIT cap=12 mode=balanced",
        "ADD id=H0 kind=road zone=north flow=0 capacity=10000",
        "ADD id=H1 kind=road zone=north flow=6000 capacity=10000",
        "ADD id=H2 kind=road zone=north flow=6001 capacity=10000",
        "ADD id=H3 kind=road zone=north flow=8500 capacity=10000",
        "ADD id=H4 kind=road zone=north flow=8501 capacity=10000",
        "ADD id=H5 kind=road zone=north flow=10000 capacity=10000",
        "ADD id=H6 kind=road zone=north flow=10001 capacity=10000",
        "FILTER min_util=6000 max_util=6000",
        "FILTER min_util=6001 max_util=8500",
        "FILTER min_util=8501 max_util=10000",
        "FILTER min_util=10001 max_util=20000",
        "REPORT", "INIT cap=5 mode=priority",
        "ADD id=T0 kind=signal zone=east flow=7000 capacity=10000",
        "ADD id=T1 kind=signal zone=east flow=7001 capacity=10000",
        "ADD id=T2 kind=signal zone=east flow=8500 capacity=10000",
        "ADD id=T3 kind=signal zone=east flow=8501 capacity=10000",
        "REPORT", "EXIT"], "Exact level and alert threshold sweeps.")
    add("13_edge_zero_neg_extremes", "boundary", [
        "INIT cap=6 mode=balanced",
        "ADD id=E0 kind=road zone=north flow=0 capacity=1",
        "ADD id=E1 kind=signal zone=south flow=1 capacity=1000000",
        "ADD id=E2 kind=transit zone=east flow=1000000 capacity=1",
        "ADD id=E3 kind=road zone=west flow=1000000 capacity=1000000",
        "FILTER sort=util order=asc",
        "FILTER sort=util order=desc k=1",
        "REPORT", "ROLLBACK n=1", "REPORT", "EXIT"],
        "Zero flow, minimal/large capacities, and 64-bit safe utilization.")
    add("14_edge_single_and_ties", "boundary", [
        "INIT cap=5 mode=priority",
        "ADD id=ONE kind=road zone=north flow=1 capacity=3",
        "FILTER", "FILTER sort=util order=desc",
        "REPORT", "ADD id=B1 kind=signal zone=east flow=2 capacity=6",
        "ADD id=A1 kind=transit zone=west flow=4 capacity=12",
        "FILTER sort=util order=desc", "FILTER sort=id order=asc k=2",
        "REPORT", "EXIT"], "Single-asset reports and equal-utilization tie ordering.")
    add("15_cf_early_exits", "control_flow", [
        "INIT cap=4 mode=balanced",
        "ADD id=X1 kind=road zone=north flow=1200 capacity=1000",
        "FILTER sort=util order=desc",
        "EXIT",
        "ADD id=X2 kind=signal zone=east flow=1 capacity=1",
        "REMOVE id=X1",
        "REPORT"], "Explicit EXIT short-circuits all trailing commands.")
    add("16_cf_loop_continue_break", "control_flow", [
        "INIT cap=10", "", "report", "ADD id=W1 kind=road zone=west flow=4400 capacity=8000",
        "  ", "filter zone=west", "FILTER level=CRITICAL", "",
        "FILTER k=0 sort=id order=desc", "ADD id=W2 kind=signal zone=west flow=9000 capacity=8000",
        "FILTER zone=west k=2", "ROLLBACK n=1", "FILTER", "REPORT", "QUIT"],
        "Blank-line skipping, mixed-case verbs, guard clauses, zero limits.")
    add("17_err_syntax_args", "error_handling", [
        "BOGUS", "ADD A1", "INIT cap=abc", "INIT cap=0",
        "ADD id=X kind=road zone=north flow=1 capacity=0",
        "ADD id=X kind=road zone=north flow=-1 capacity=10",
        "ADD id=X kind=road zone=north flow=1.5 capacity=10",
        "ADD id=X kind=road zone=north flow=1 capacity=10 extra=9",
        "ADD id=X kind=road zone=north flow=1 flow=2 capacity=10",
        "ADD id=X kind=ferry zone=north flow=1 capacity=10",
        "ADD id=X kind=road zone=center flow=1 capacity=10",
        "ADD id=!bad kind=road zone=north flow=1 capacity=10",
        "UPDATE id=X", "REMOVE id=", "FILTER min_util=abc",
        "FILTER sort=bogus", "FILTER min_util=90 max_util=10",
        "REPORT junk=1", "ROLLBACK n=0", "INIT cap=5",
        "ADD id=OK kind=road zone=east flow=100 capacity=200",
        "FILTER", "REPORT", "EXIT"], "Syntax/type/range errors followed by recovery.")
    add("18_err_domain_recovery", "error_handling", [
        "INIT cap=2 mode=balanced",
        "ADD id=A1 kind=road zone=north flow=50 capacity=200",
        "ADD id=A2 kind=signal zone=south flow=100 capacity=200",
        "ADD id=A3 kind=transit zone=east flow=1 capacity=1",
        "ADD id=A1 kind=road zone=east flow=1 capacity=1",
        "UPDATE id=GHOST flow=12", "REMOVE id=GHOST",
        "ROLLBACK n=4", "ROLLBACK n=1", "REMOVE id=A2",
        "REMOVE id=A2", "UPDATE id=A1 flow=150 capacity=300",
        "FILTER sort=util order=desc", "REPORT", "EXIT"],
        "Duplicate/capacity/not-found/journal errors then successful recovery.")
    add("19_stress_scale", "stress", build_scale(rng),
        "600-command scale workload with indexed mutations and queries.")
    add("20_stress_adversarial_churn", "stress", build_churn(rng),
        "650-command churn with reversals, repeated queries, and top-K cuts.")

    manifest = {
        "schema_version": "2.0",
        "task_id": "p024_city_traffic_manager",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(os.path.join(ROOT, "tests", "manifest.json"), "w",
              encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(CASES_LIST)


if __name__ == "__main__":
    print("generated_cases=%d" % main())
