"""Deterministic generator for the 23-case semantic preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
RNG = random.Random(2026)
CASE_DEFS = []


def add_case(cid, tag, description, lines):
    CASE_DEFS.append({
        "id": cid,
        "tag": tag,
        "description": description,
        "lines": lines,
    })


def add_basic():
    add_case("01_smoke_basic", "smoke", "add three points and read every basic view", [
        "ADD s1 cpu 5",
        "ADD s2 cpu 7",
        "",
        "ADD s3 cpu 9",
        "STATS cpu",
        "RANGE cpu 0 10",
        "TOP cpu 2",
        "   ",
        "QUIT",
    ])
    add_case("02_smoke_workflow", "smoke", "mixed metrics with update delete undo", [
        "ADD w1 cpu 12",
        "ADD w2 cpu 18",
        "ADD w3 mem 40",
        "ADD w4 mem 64",
        "ADD w5 net 3",
        "STATS *",
        "UPD w2 30",
        "DEL w5",
        "SCAN cpu 20000 3",
        "TOP mem 2",
        "RANGE * 10 70",
        "UNDO",
        "UNDO",
        "STATS cpu",
    ])


def add_functional():
    add_case("03_func_add_query", "functional", "add then query each metric and wildcard", [
        "ADD q1 cpu 3", "ADD q2 cpu 8", "ADD q3 mem 15", "ADD q4 mem -4",
        "ADD q5 net 0", "ADD q6 net 22",
        "RANGE cpu -10 10", "RANGE mem 0 20", "RANGE net 1 100",
        "RANGE disk 0 100", "RANGE * -5 15", "STATS net",
    ])
    add_case("04_func_update_delete", "functional", "updates crossing zero then deletes", [
        "ADD d1 cpu 7", "ADD d2 cpu 14", "ADD d3 mem 21",
        "UPD d1 -9", "UPD d3 100", "STATS *",
        "DEL d2", "STATS cpu", "RANGE cpu -20 0",
        "DEL d1", "STATS cpu", "TOP * 2",
    ])
    add_case("05_func_undo_chain", "functional", "four stacked undos drain the history", [
        "ADD u1 cpu 4", "ADD u2 cpu 8", "UPD u1 100", "DEL u2",
        "STATS cpu",
        "UNDO", "STATS cpu",
        "UNDO", "STATS cpu",
        "UNDO", "STATS cpu",
        "UNDO", "UNDO", "STATS cpu",
    ])
    add_case("06_func_range_bounds", "functional", "inclusive and open range windows", [
        "ADD r1 cpu -7", "ADD r2 cpu -3", "ADD r3 cpu 0",
        "ADD r4 cpu 2", "ADD r5 cpu 5", "ADD r6 cpu 9",
        "RANGE cpu 0 5", "RANGE cpu 5 5", "RANGE cpu 6 9",
        "RANGE cpu -7 -4", "RANGE cpu 2 2", "RANGE cpu 5 0",
        "RANGE cpu -100 100",
    ])
    add_case("07_func_scan_thresholds", "functional", "score equality at every scan threshold", [
        "ADD x1 cpu 0", "ADD x2 cpu 0", "ADD x3 cpu 0", "ADD x4 cpu 100",
        "STATS cpu",
        "SCAN cpu 0 4", "SCAN cpu 10000 4", "SCAN cpu 10001 4",
        "SCAN cpu 30000 4", "SCAN cpu 30001 4", "SCAN cpu 100000 4",
    ])
    add_case("08_func_top_tiebreak", "functional", "equal deviations fall back to id order", [
        "ADD t1 cpu 5", "ADD t2 cpu 5", "ADD t3 cpu 5", "ADD t0 cpu 10",
        "STATS cpu", "TOP cpu 4", "TOP cpu 2",
        "ADD z1 mem -5", "ADD z2 mem 5", "TOP mem 3",
    ])
    add_case("09_func_stats_median", "functional", "lower median and mad on even and odd sizes", [
        "ADD m1 cpu 4", "ADD m2 cpu 8", "ADD m3 cpu 15",
        "ADD m4 cpu 16", "ADD m5 cpu 23", "ADD m6 cpu 42",
        "STATS cpu",
        "ADD m7 cpu 99", "STATS cpu",
        "DEL m1", "STATS cpu",
    ])
    add_case("10_func_wildcard_metric", "functional", "wildcard aggregation across all metrics", [
        "ADD g1 cpu 6", "ADD g2 cpu -2", "ADD g3 mem 30",
        "ADD g4 mem 12", "ADD g5 net 0", "ADD g6 net 1",
        "STATS *", "STATS cpu", "STATS mem", "STATS net",
        "TOP * 6", "SCAN * 10000 6", "RANGE * -2 12",
    ])
    lines = []
    for i in range(256):
        lines.append("ADD p%03d cap %d" % (i, i % 97))
    for i in range(256, 260):
        lines.append("ADD p%03d cap %d" % (i, i))
    lines.extend([
        "STATS cap",
        "UPD p000 555",
        "DEL p255",
        "UNDO",
        "UNDO",
        "STATS cap",
        "TOP cap 3",
    ])
    add_case("11_func_capacity_rollback", "functional", "capacity errors then undo restores slots", lines)


def add_boundary():
    add_case("12_edge_empty", "boundary", "empty stdin produces no output", [])
    add_case("13_edge_thresholds", "boundary", "range and scan equality sweeps", [
        "", "   ",
        "ADD e1 cpu -5", "ADD e2 cpu 0", "ADD e3 cpu 5", "ADD e4 cpu 10",
        "RANGE cpu 0 5", "RANGE cpu 4 6", "RANGE cpu -5 -5",
        "RANGE cpu 5 4", "RANGE cpu -6 -5", "RANGE cpu 10 10",
        "ADD k1 cpu 0", "ADD k2 cpu 0", "ADD k3 cpu 0", "ADD k4 cpu 100",
        "STATS cpu", "SCAN cpu 30000 4", "SCAN cpu 30001 4",
    ])
    add_case("14_edge_zero_neg_extremes", "boundary", "extremes and truncation toward zero", [
        "ADD n1 z -1000000", "ADD n2 z 1000000", "ADD n3 z 0",
        "ADD n4 z -1", "ADD n5 z 1",
        "STATS z", "RANGE z -1 1", "SCAN z 0 5", "TOP z 5",
        "ADD h1 half -1", "ADD h2 half 0", "STATS half",
        "ADD h3 half -3", "STATS half",
        "UPD h1 -1000000", "STATS half",
    ])
    add_case("15_edge_single_and_ties", "boundary", "single point store and tied values", [
        "ADD one solo 42", "STATS solo", "TOP solo 1", "SCAN solo 0 1",
        "RANGE solo 42 42", "RANGE solo 41 41",
        "ADD t1 tie 7", "ADD t2 tie 7", "ADD t3 tie 7",
        "TOP tie 3", "SCAN tie 0 3", "STATS tie",
    ])
    add_case("16_edge_bp_extremes", "boundary", "basis point and count limits", [
        "ADD b1 cpu 0", "ADD b2 cpu 10", "ADD b3 cpu 20",
        "SCAN cpu 0 3", "SCAN cpu 1000000 3", "SCAN cpu -1 3",
        "SCAN cpu 1000001 3", "TOP cpu 1", "TOP cpu 1000",
        "TOP cpu 0", "TOP cpu -5", "SCAN cpu 5000 0",
        "STATS cpu",
    ])


def add_control_flow():
    add_case("17_cf_early_exits", "control_flow", "quit short circuit and blank line skips", [
        "",
        "ADD a cpu 1",
        "QUIT",
        "ADD b mem 2",
        "STATS cpu",
        "",
        "ADD",
        "DEL",
    ])
    add_case("18_cf_loop_continue_break", "control_flow", "many narrow scans force skip branches", [
        "ADD l1 cpu -9", "ADD l2 cpu -6", "ADD l3 cpu -3", "ADD l4 cpu 0",
        "ADD l5 cpu 3", "ADD l6 cpu 6", "ADD l7 cpu 9", "ADD l8 cpu 12",
        "RANGE cpu -9 -7", "RANGE cpu -6 -4", "RANGE cpu -3 -1",
        "RANGE cpu 0 2", "RANGE cpu 3 5", "RANGE cpu 6 8",
        "RANGE cpu 9 11", "RANGE cpu 12 14",
        "TOP cpu 8", "SCAN cpu 10000 8", "BOGUS", "STATS cpu",
        "RANGE mem 0 5",
    ])
    add_case("19_cf_nested_branching", "control_flow", "alternating guard failures and recovery", [
        "ADD ok1 cpu 1", "ADD bad$id cpu 2", "ADD ok2 cpu 2",
        "ADD ok3 12345678901234567 3", "UPD missing 9",
        "ADD ok1 cpu 4", "UPD ok1 -30", "DEL missing",
        "DEL ok2", "STATS cpu", "UNDO", "STATS cpu",
        "ADD ok4 mem 2", "RANGE cpu -50 5", "TOP cpu 2",
    ])


def add_errors():
    add_case("20_err_syntax_args", "error_handling", "arity type and identifier rejections", [
        "ADD", "ADD only", "ADD a cpu", "ADD a cpu x1",
        "ADD a b 1 2", "UPD", "UPD a", "UPD a zz", "DEL",
        "DEL a b", "UNDO extra", "RANGE cpu 1", "RANGE cpu x 5",
        "SCAN cpu 5", "SCAN cpu x 2", "TOP", "TOP cpu x",
        "STATS", "STATS cpu extra", "ADD a#b cpu 5", "ADD a cpu 1000001",
        "STATS cpu",
    ])
    add_case("21_err_domain_recovery", "error_handling", "domain errors followed by valid work", [
        "UNDO",
        "DEL no1", "UPD no2 4", "ADD no3 cpu 1",
        "ADD no3 cpu 2", "STATS cpu",
        "UPD no3 7", "DEL no3", "DEL no3", "STATS cpu",
        "UNDO", "STATS cpu", "UNDO", "STATS cpu",
        "ADD fresh mem 5", "ADD fresh mem 6",
        "RANGE fresh 0 10", "TOP fresh 1",
    ])


def add_stress():
    lines = []
    for i in range(150):
        lines.append("ADD s%04d %s %d" % (i, ["cpu", "mem", "net"][i % 3], RNG.randint(-1000, 1000)))
    for i in range(250):
        lines.append("UPD s%04d %d" % (RNG.randrange(150), RNG.randint(-2000, 2000)))
    for i in range(120):
        lo = RNG.randint(-2000, 0)
        lines.append("RANGE %s %d %d" % (["cpu", "mem", "net", "*"][i % 4], lo, lo + RNG.randint(0, 4000)))
    for i in range(60):
        lines.append("STATS %s" % ["cpu", "mem", "net", "*"][i % 4])
    for i in range(60):
        lines.append("TOP %s %d" % (["cpu", "mem", "*"][i % 3], RNG.randint(1, 20)))
    for i in range(60):
        lines.append("SCAN %s %d %d" % (["cpu", "mem", "*"][i % 3], RNG.randint(0, 50000), RNG.randint(1, 10)))
    add_case("22_stress_scale", "stress", "700 deterministic mixed operations at scale", lines)

    churn = []
    for i in range(400):
        pid = "c%02d" % RNG.randrange(25)
        roll = RNG.random()
        if roll < 0.38:
            churn.append("ADD %s %s %d" % (pid, ["cpu", "mem"][i % 2], RNG.randint(-500, 500)))
        elif roll < 0.62:
            churn.append("UPD %s %d" % (pid, RNG.randint(-600, 600)))
        elif roll < 0.78:
            churn.append("DEL %s" % pid)
        elif roll < 0.90:
            churn.append("UNDO")
        elif roll < 0.95:
            churn.append("RANGE mem -200 200")
        else:
            churn.append("SCAN cpu 20000 3")
    add_case("23_stress_adversarial_churn", "stress", "interleaved churn with undo storms", churn)


def build():
    os.makedirs(CASES_DIR, exist_ok=True)
    add_basic()
    add_functional()
    add_boundary()
    add_control_flow()
    add_errors()
    add_stress()
    cases = []
    for entry in CASE_DEFS:
        cid = entry["id"]
        text = "\n".join(entry["lines"])
        if text:
            text = text + "\n"
        with open(os.path.join(CASES_DIR, cid + ".in"), "w", encoding="utf-8") as fh:
            fh.write(text)
        cases.append({
            "id": cid,
            "tag": entry["tag"],
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": entry["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p183_data_anomaly_explorer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    build()
