#!/usr/bin/env python3
"""Deterministic CyberDefender protocol case generator (seed 7777)."""
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASE_DIR = HERE / "cases"
TASK_ID = "p011_cyberdefender"

def reg(tid, sev, conf, src):
    """Build one REGISTER line."""
    return "REGISTER id=%s severity=%d confidence=%d source=%s" % (tid, sev, conf, src)

def upd(tid, *parts):
    """Build one UPDATE line from optional key=value parts."""
    return "UPDATE %s %s" % (tid, " ".join(parts))

def flt(status=None, min_severity=None, min_confidence=None, source=None, limit=None):
    """Build one FILTER line with a canonical field order."""
    parts = []
    if status is not None:
        parts.append("status=" + status)
    if min_severity is not None:
        parts.append("min_severity=%d" % min_severity)
    if min_confidence is not None:
        parts.append("min_confidence=%d" % min_confidence)
    if source is not None:
        parts.append("source=" + source)
    if limit is not None:
        parts.append("limit=%d" % limit)
    return "FILTER " + " ".join(parts) if parts else "FILTER"

CASES = []

def add(cid, tag, description, lines, timeout_ms=2000):
    """Register one case and its raw input lines."""
    CASES.append({
        "id": cid,
        "tag": tag,
        "description": description,
        "lines": lines,
        "timeout_ms": timeout_ms,
    })

def smoke_basic():
    return [
        reg("ALPHA", 3, 7000, "net"),
        "REPORT",
        flt(status="OPEN"),
        "LEADERBOARD 3",
        upd("ALPHA", "status=MITIGATED"),
        "ROLLBACK 1",
        "REMOVE ALPHA",
        "ROLLBACK 1",
        "REPORT",
        "EXIT",
    ]

def smoke_workflow():
    return [
        reg("S1", 5, 8500, "endpoint"),
        reg("S2", 2, 4000, "net"),
        upd("S1", "status=IGNORED"),
        flt(status="ANY", limit=10),
        "LEADERBOARD 1",
        "REPORT",
        "ROLLBACK 2",
        "REPORT",
        "QUIT",
    ]

def func_lifecycle():
    return [
        reg("LC01", 2, 5000, "host"),
        reg("LC02", 5, 8800, "net"),
        upd("LC01", "status=MITIGATED"),
        upd("LC01", "status=OPEN"),
        upd("LC01", "status=IGNORED"),
        upd("LC02", "severity=4"),
        upd("LC02", "confidence=8600"),
        upd("LC02", "status=MITIGATED"),
        "REPORT",
        flt(status="IGNORED"),
        flt(status="MITIGATED"),
        "ROLLBACK 3",
        "REPORT",
        "EXIT",
    ]

def func_filter_matrix():
    lines = [
        reg("F01", 1, 0, "net"),
        reg("F02", 2, 1000, "net"),
        reg("F03", 3, 5000, "host"),
        reg("F04", 4, 8500, "host"),
        reg("F05", 5, 10000, "cloud"),
        reg("F06", 4, 8500, "net"),
        flt(status="OPEN", min_severity=4),
        flt(min_confidence=8500),
        flt(source="net"),
        flt(status="OPEN", limit=2),
        flt(status="OPEN", min_severity=5, min_confidence=10000),
        flt(status="MITIGATED"),
        flt(status="ANY", min_severity=3, min_confidence=5000, source="host", limit=200),
        "EXIT",
    ]
    return lines

def func_leaderboard_ties():
    return [
        reg("B04", 5, 0, "net"),
        reg("B02", 3, 10000, "host"),
        reg("B01", 3, 10000, "cloud"),
        reg("B03", 3, 10000, "net"),
        reg("B05", 5, 1, "host"),
        "LEADERBOARD 10",
        "LEADERBOARD 2",
        upd("B04", "status=MITIGATED"),
        "LEADERBOARD 3",
        flt(status="OPEN", limit=5),
        "EXIT",
    ]

def func_rollback_chain():
    return [
        reg("RB1", 2, 2000, "net"),
        reg("RB2", 3, 3000, "host"),
        reg("RB3", 4, 9000, "cloud"),
        upd("RB1", "confidence=2500"),
        upd("RB1", "status=IGNORED"),
        "REMOVE RB2",
        upd("RB3", "severity=5"),
        "ROLLBACK 2",
        "REPORT",
        flt(status="ANY"),
        "ROLLBACK 5",
        "REPORT",
        "FILTER",
        "EXIT",
    ]

def func_remove_restore():
    return [
        reg("X1", 4, 9000, "net"),
        "REMOVE X1",
        flt(status="ANY"),
        "ROLLBACK 1",
        upd("X1", "status=IGNORED"),
        "ROLLBACK 1",
        upd("X1", "severity=2"),
        "REMOVE X1",
        reg("X1", 1, 0, "host"),
        "REMOVE X1",
        "ROLLBACK 2",
        flt(status="ANY"),
        "EXIT",
    ]

def func_report_math():
    return [
        reg("R1", 1, 0, "net"),
        reg("R2", 2, 0, "host"),
        reg("R3", 3, 0, "cloud"),
        upd("R2", "status=MITIGATED"),
        upd("R3", "status=IGNORED"),
        reg("R4", 4, 0, "net"),
        reg("R5", 5, 0, "host"),
        "REPORT",
        reg("R6", 4, 8500, "net"),
        "REPORT",
        upd("R6", "status=IGNORED"),
        "REPORT",
        "EXIT",
    ]

def func_threshold_alerts():
    return [
        reg("TA1", 4, 8499, "net"),
        reg("TA2", 4, 8500, "host"),
        reg("TA3", 5, 8500, "cloud"),
        reg("TA4", 3, 10000, "net"),
        reg("TA5", 4, 10000, "host"),
        upd("TA2", "status=MITIGATED"),
        upd("TA2", "status=OPEN"),
        upd("TA3", "confidence=8499"),
        upd("TA3", "confidence=8500"),
        "REPORT",
        "LEADERBOARD 5",
        "EXIT",
    ]

def func_source_scan():
    return [
        reg("SS1", 2, 1000, "net"),
        reg("SS2", 4, 9000, "net"),
        reg("SS3", 3, 5000, "host"),
        reg("SS4", 1, 100, "Net"),
        flt(source="net"),
        flt(source="Net"),
        flt(source="cloud", min_severity=2),
        flt(status="ANY", limit=1),
        "LEADERBOARD 4",
        "EXIT",
    ]

def edge_empty():
    return [
        "",
        "   ",
        "REPORT",
        "FILTER",
        "LEADERBOARD",
        "ROLLBACK",
        "REMOVE ghost",
        "",
        "EXIT",
    ]

def edge_thresholds():
    lines = []
    for index in range(1, 26):
        sev = 1 + (index % 5)
        conf = (0, 8499, 8500, 8501, 10000)[index % 5]
        src = "net" if index % 2 else "host"
        lines.append(reg("T%02d" % index, sev, conf, src))
    lines.extend([
        flt(min_severity=1, limit=200),
        flt(min_severity=5),
        flt(min_confidence=10000),
        flt(min_confidence=8499),
        flt(limit=1),
        "LEADERBOARD 50",
        upd("T01", "confidence=10000"),
        upd("T02", "status=IGNORED"),
        upd("T03", "severity=5"),
        "ROLLBACK 50",
        "REPORT",
        "EXIT",
    ])
    return lines

def edge_extremes():
    return [
        reg("Z1", 1, 0, "net"),
        "REMOVE Z1",
        "ROLLBACK 1",
        "REGISTER id=Z2 severity=0 confidence=0 source=net",
        "REGISTER id=Z3 severity=6 confidence=0 source=net",
        "REGISTER id=Z4 severity=1 confidence=-1 source=net",
        "UPDATE Z1 confidence=-5",
        "UPDATE Z1 severity=0",
        "UPDATE Z1 confidence=10001",
        "ROLLBACK 0",
        "ROLLBACK -3",
        "ROLLBACK 51",
        "LEADERBOARD 0",
        "LEADERBOARD 51",
        flt(min_confidence=10001),
        flt(min_severity=6),
        flt(limit=0),
        flt(limit=201),
        "REGISTER id=Z5 severity=5 confidence=99999999999999999999 source=net",
        "UPDATE Z1 confidence=10000",
        "ROLLBACK 2",
        "REPORT",
        "EXIT",
    ]

def edge_single_ties():
    return [
        reg("ONE", 5, 10000, "net"),
        "LEADERBOARD 1",
        "LEADERBOARD 50",
        flt(status="OPEN", limit=200),
        "REPORT",
        reg("TIE1", 2, 5000, "host"),
        reg("TIE2", 2, 5000, "host"),
        reg("TIE3", 2, 5000, "host"),
        "LEADERBOARD 4",
        flt(status="OPEN"),
        upd("ONE", "status=IGNORED"),
        "LEADERBOARD 4",
        "REPORT",
        "EXIT",
    ]

def cf_early_exits():
    return [
        reg("E1", 3, 5000, "net"),
        "EXIT extra",
        "",
        flt(status="OPEN"),
        "EXIT    ",
        reg("E2", 1, 0, "host"),
        "REPORT",
        "QUIT",
        "REMOVE E1",
        "REPORT",
    ]

def cf_loop_branches():
    return [
        "   ",
        "register id=E1 severity=3 confidence=5000 source=net",
        "UPDATE E1 severity=4",
        "UPDATE ghost severity=1",
        "",
        "filter status=OPEN",
        "ROLLBACK 1",
        "ROLLBACK 1",
        "REMOVE E1",
        "LEADERBOARD 2",
        "nonsense command here",
        "REPORT",
        "",
        "rollback 1",
        "quit",
    ]

def err_syntax_args():
    return [
        "REGISTER",
        "REGISTER id=E1 severity=3 confidence=5000",
        "REGISTER id=E1 severity=3 confidence=5000 source=net extra=1",
        "REGISTER id=E1 id=E1 severity=3 confidence=5000 source=net",
        "REGISTER id= severity=3 confidence=5000 source=net",
        "REGISTER id=E1 severity=abc confidence=5000 source=net",
        "REGISTER id=E1 severity=3.5 confidence=5000 source=net",
        "REGISTER id=E1 severity=3 confidence=5000 source=ne,t",
        "UPDATE",
        "UPDATE ghost severity=3",
        "REMOVE",
        "ROLLBACK 0",
        "ROLLBACK x",
        "ROLLBACK 1 2",
        "FILTER limit=0",
        "FILTER bogus=1",
        "FILTER status=BOGUS",
        "LEADERBOARD 51",
        "LEADERBOARD x",
        "REPORT extra",
        "NOPE",
        "EXIT",
    ]

def err_domain_recovery():
    return [
        reg("D1", 2, 1000, "net"),
        upd("D1", "status=MITIGATED"),
        upd("D1", "status=IGNORED"),
        "REMOVE D2",
        reg("D1", 1, 0, "host"),
        flt(status="OPEN"),
        "ROLLBACK 1",
        "REMOVE D1",
        "ROLLBACK 1",
        "ROLLBACK 1",
        "ROLLBACK 1",
        reg("D2", 4, 8600, "cloud"),
        upd("D2", "status=OPEN"),
        "REPORT",
        "EXIT",
    ]

def stress_scale(rng):
    lines = []
    ids = ["N%03d" % index for index in range(1, 81)]
    for index, tid in enumerate(ids):
        lines.append(reg(tid, 1 + (index % 5), rng.randint(0, 10000), rng.choice(["net", "host", "cloud"])))
    for _ in range(160):
        tid = rng.choice(ids)
        field = rng.choice(["status", "severity", "confidence"])
        if field == "status":
            lines.append(upd(tid, "status=" + rng.choice(["OPEN", "MITIGATED", "IGNORED"])))
        elif field == "severity":
            lines.append(upd(tid, "severity=%d" % rng.randint(1, 5)))
        else:
            lines.append(upd(tid, "confidence=%d" % rng.randint(0, 10000)))
    for _ in range(60):
        lines.append(flt(status=rng.choice(["ANY", "OPEN", "MITIGATED", "IGNORED"]),
                         min_severity=rng.randint(1, 5), limit=rng.randint(1, 50)))
    for _ in range(50):
        lines.append("LEADERBOARD %d" % rng.randint(1, 20))
    for _ in range(40):
        lines.append("REPORT")
    for _ in range(50):
        lines.append("REMOVE " + rng.choice(ids))
    for _ in range(60):
        lines.append("ROLLBACK %d" % rng.randint(1, 5))
    for _ in range(40):
        lines.append(flt(min_confidence=rng.randint(0, 10000), source=rng.choice(["net", "host"])))
    lines.append("REPORT")
    lines.append("EXIT")
    assert 500 <= len(lines) <= 800, len(lines)
    return lines

def stress_churn(rng):
    lines = []
    for index in range(1, 11):
        lines.append(reg("C%03d" % index, 1 + (index % 5), index * 700, "net"))
    serial = 10
    pool = ["C%03d" % index for index in range(1, 11)]
    for cycle in range(55):
        serial += 1
        fresh = "G%03d" % serial
        pool.append(fresh)
        lines.append(reg(fresh, 1 + (serial % 5), (serial * 321) % 10001, rng.choice(["net", "host", "cloud"])))
        target = rng.choice(pool)
        lines.append(upd(target, rng.choice(["status=MITIGATED", "status=IGNORED", "severity=%d" % rng.randint(1, 5)])))
        lines.append(upd("X%03d" % serial, "confidence=%d" % rng.randint(0, 10000)))
        lines.append("REMOVE " + target)
        lines.append("ROLLBACK 1")
        lines.append(flt(status="OPEN", limit=5))
        lines.append("LEADERBOARD 3")
        lines.append("REPORT")
        lines.append(upd(target, "severity=%d" % rng.randint(1, 5)))
        lines.append("ROLLBACK 2")
    lines.append("REPORT")
    lines.append("EXIT")
    assert 500 <= len(lines) <= 800, len(lines)
    return lines

def build_cases():
    """Populate the case table in manifest order."""
    add("01_smoke_basic", "smoke", "Single register with report, filter, leaderboard and rollback.", smoke_basic())
    add("02_smoke_workflow", "smoke", "Two records, status change, queries and two-step rollback.", smoke_workflow())
    add("03_func_lifecycle", "functional", "Legal status cycle plus multi-field updates and rollback.", func_lifecycle())
    add("04_func_filter_matrix", "functional", "Conjunctive filter predicates with limit and source scans.", func_filter_matrix())
    add("05_func_leaderboard_ties", "functional", "Risk ranking with identifier tie-breaks and status gating.", func_leaderboard_ties())
    add("06_func_rollback_chain", "functional", "Layered updates, deletion and multi-step inverse replay.", func_rollback_chain())
    add("07_func_remove_restore", "functional", "Removal restore, re-registration and repeated undo.", func_remove_restore())
    add("08_func_report_math", "functional", "Odd and even median sweeps plus status and critical counts.", func_report_math())
    add("09_func_threshold_alerts", "functional", "Severity/confidence alert boundary with re-open triggering.", func_threshold_alerts())
    add("10_func_source_scan", "functional", "Case-sensitive source filtering and top-risk limit.", func_source_scan())
    add("11_edge_empty", "boundary", "Empty state, blank lines and missing-identifier recovery.", edge_empty())
    add("12_edge_thresholds", "boundary", "Exact range limits for filters, leaderboard and rollback.", edge_thresholds())
    add("13_edge_zero_neg_extremes", "boundary", "Zero, negative, overflow and out-of-range arguments.", edge_extremes())
    add("14_edge_single_and_ties", "boundary", "Single record, oversized requests and equal-risk ordering.", edge_single_ties())
    add("15_cf_early_exits", "control_flow", "EXIT argument rejection, whitespace, and QUIT short-circuit.", cf_early_exits())
    add("16_cf_loop_branches", "control_flow", "Per-line continue branches, mixed case and invalid lines.", cf_loop_branches())
    add("17_err_syntax_args", "error_handling", "Malformed pairs, types, ranges and unknown commands.", err_syntax_args())
    add("18_err_domain_recovery", "error_handling", "Domain conflicts followed by valid recovery commands.", err_domain_recovery())
    add("19_stress_scale", "stress", "Deterministic 600-command register/update/query/rollback scale run.", stress_scale(random.Random(7777)))
    add("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback churn cycles.", stress_churn(random.Random(7777)))
    assert 20 <= len(CASES) <= 24, len(CASES)

def write_artifacts():
    """Write all .in files and the manifest consumed by the smoke runner."""
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        cid = case["id"]
        in_name = cid + ".in"
        text = "\n".join(case["lines"]) + "\n"
        (CASE_DIR / in_name).write_text(text, encoding="utf-8")
        manifest_cases.append({
            "id": cid,
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": case["timeout_ms"],
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")

if __name__ == "__main__":
    build_cases()
    write_artifacts()
    print("generated %d cases" % len(CASES))
