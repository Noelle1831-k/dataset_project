#!/usr/bin/env python3
"""Generate the fixed Model-B protocol corpus and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def project_line(pid, cx, dup, cov, style):
    """Build one canonical register command."""
    return f"REGISTER id={pid} complexity={cx} duplication={dup} coverage={cov} style={style}"


def make_case(case_id, tag, lines, description):
    """Write an input case and return its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    in_file = f"cases/{case_id}.in"
    (CASES / f"{case_id}.in").write_text("\n".join(lines) + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": in_file,
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


cases = []
cases.append(make_case(
    "01_smoke_basic", "smoke",
    [project_line("CORE", 180, 900, 9400, 8800), "REPORT id=CORE",
     "FILTER field=coverage min=8000 max=10000", "EXIT"],
    "Register one project, report it, and filter its coverage."))
cases.append(make_case(
    "02_smoke_workflow", "smoke",
    [project_line("API", 220, 1200, 8100, 8600),
     "UPDATE id=API field=coverage value=9300",
     "LEADERBOARD k=3", project_line("UI", 640, 3300, 6200, 7300),
     "FILTER field=complexity min=0 max=700", "REMOVE id=API", "REPORT id=API",
     "ROLLBACK steps=1", "REPORT id=API", "EXIT"],
    "Exercise registration, update, ranking, filtering, removal, and rollback."))

cases.append(make_case(
    "03_func_register_report", "functional",
    [project_line("A1", 0, 0, 10000, 10000), project_line("B2", 500, 2500, 7000, 7500),
     project_line("C3", 1000, 10000, 0, 0), "REPORT id=A1", "REPORT id=B2",
     "REPORT id=C3", "EXIT"],
    "Reports across the full metric and grade range."))
cases.append(make_case(
    "04_func_update_fields", "functional",
    [project_line("MOD", 300, 1800, 7200, 8100),
     "UPDATE id=MOD field=complexity value=700",
     "UPDATE id=MOD field=duplication value=4000",
     "UPDATE id=MOD field=coverage value=6200",
     "UPDATE id=MOD field=style value=7100", "REPORT id=MOD",
     "UPDATE id=MOD field=complexity value=701", "REPORT id=MOD", "EXIT"],
    "Update every metric field and observe score/alert changes."))
cases.append(make_case(
    "05_func_remove_registry", "functional",
    [project_line("X1", 100, 500, 9000, 9000), project_line("X2", 200, 800, 8000, 8000),
     "REMOVE id=X1", "REPORT id=X1", "REMOVE id=X1", "FILTER field=coverage min=0 max=10000",
     project_line("X1", 400, 1000, 6000, 7000), "REPORT id=X1", "EXIT"],
    "Removal, duplicate removal errors, filter shrink, and re-registration."))
cases.append(make_case(
    "06_func_filter_ranges", "functional",
    [project_line("F1", 100, 900, 9100, 9000), project_line("F2", 300, 1200, 7600, 8200),
     project_line("F3", 600, 3400, 6800, 7400), project_line("F4", 900, 8000, 4100, 5900),
     "FILTER field=complexity min=100 max=600", "FILTER field=duplication min=1200 max=1200",
     "FILTER field=coverage min=7000 max=8000", "FILTER field=style min=7500 max=9999",
     "FILTER field=complexity min=901 max=1000", "EXIT"],
    "Inclusive range scans, exact matches, and empty filter results."))
cases.append(make_case(
    "07_func_leaderboard_ties", "functional",
    [project_line("TIE_B", 320, 1500, 8200, 8900),
     project_line("TIE_A", 320, 1500, 8200, 8900),
     project_line("TIE_C", 320, 1500, 8200, 8900),
     project_line("LOW", 880, 7000, 5000, 6000),
     project_line("TOP", 40, 200, 9800, 9600),
     "LEADERBOARD k=2", "LEADERBOARD k=10", project_line("MID", 640, 2800, 7100, 7600),
     "LEADERBOARD k=4", "EXIT"],
    "Top-K limits and deterministic score/complexity/id tie-breaks."))
cases.append(make_case(
    "08_func_rollback_chain", "functional",
    [project_line("R1", 200, 1000, 8500, 8500), project_line("R2", 400, 2000, 7500, 8000),
     "UPDATE id=R1 field=coverage value=6000", "REMOVE id=R2",
     "UPDATE id=R1 field=style value=6000", "ROLLBACK steps=2",
     "REPORT id=R1", "REPORT id=R2", "FILTER field=coverage min=0 max=10000",
     "ROLLBACK steps=10", "REPORT id=R1", "REPORT id=R2", "EXIT"],
    "Multi-step rollback of interleaved updates and removals."))
cases.append(make_case(
    "09_func_cross_command", "functional",
    [project_line("M1", 120, 700, 9300, 9100), project_line("M2", 680, 3900, 6100, 7200),
     "FILTER field=coverage min=6000 max=9400", "UPDATE id=M2 field=duplication value=2900",
     "UPDATE id=M2 field=coverage value=7000", "REPORT id=M2", "LEADERBOARD k=2",
     "REMOVE id=M1", "ROLLBACK steps=3", "FILTER field=coverage min=9000 max=10000",
     "EXIT"],
    "Cross-command state transitions and rollback recovery."))
cases.append(make_case(
    "10_func_alerts_grade", "functional",
    [project_line("G_EXC", 100, 1000, 9700, 9600),
     project_line("G_HEA", 450, 2200, 7800, 7900),
     project_line("G_WAT", 650, 3200, 6800, 7400),
     project_line("G_CRT", 950, 9000, 2500, 4000),
     "REPORT id=G_EXC", "REPORT id=G_HEA", "REPORT id=G_WAT", "REPORT id=G_CRT",
     "EXIT"],
    "All grades and ordered alert combinations."))

cases.append(make_case(
    "11_edge_empty", "boundary",
    ["", "FILTER field=style min=0 max=10000", "LEADERBOARD k=1",
     "ROLLBACK steps=1", "REPORT id=NONE", "REMOVE id=NONE", "   ", "EXIT"],
    "Empty registry queries and errors."))
cases.append(make_case(
    "12_edge_thresholds", "boundary",
    [project_line("TH1", 749, 2999, 6999, 7499),
     project_line("TH2", 750, 3000, 7000, 7500),
     project_line("TH3", 0, 0, 10000, 10000),
     project_line("TH4", 1000, 10000, 0, 0),
     "REPORT id=TH1", "REPORT id=TH2", "REPORT id=TH3", "REPORT id=TH4",
     "FILTER field=complexity min=749 max=750",
     "FILTER field=duplication min=2999 max=3000", "EXIT"],
    "Exact alert and range threshold sweeps."))
cases.append(make_case(
    "13_edge_zero_neg_extremes", "boundary",
    [project_line("Z0", 0, 0, 0, 0), project_line("ZMAX", 1000, 10000, 10000, 10000),
     "UPDATE id=Z0 field=complexity value=-1",
     "UPDATE id=Z0 field=coverage value=10001",
     "REGISTER id=BAD complexity=-1 duplication=0 coverage=0 style=0",
     "REGISTER id=BAD complexity=0 duplication=-1 coverage=0 style=0",
     "REGISTER id=BAD complexity=0 duplication=0 coverage=0 style=0",
     "UPDATE id=BAD field=complexity value=abc", "FILTER field=coverage min=-1 max=0",
     "LEADERBOARD k=0", "ROLLBACK steps=0", "REPORT id=ZMAX", "EXIT"],
    "Zero, maximum, negative, overflow-like, and empty-argument boundaries."))
cases.append(make_case(
    "14_edge_single_and_ties", "boundary",
    [project_line("ONLY", 500, 5000, 5000, 5000),
     "REPORT id=ONLY", "FILTER field=coverage min=5000 max=5000",
     "FILTER field=coverage min=5001 max=5000", "LEADERBOARD k=1",
     "LEADERBOARD k=1000", "ROLLBACK steps=1", "EXIT"],
    "Single record, exact boundary filtering, oversized K, empty journal."))

cases.append(make_case(
    "15_cf_early_exits", "control_flow",
    [project_line("E1", 100, 1000, 9000, 9000), "UNKNOWN foo=bar",
     "REPORT id=E1", "EXIT ignored=yes", "REGISTER id=AFTER complexity=0 duplication=0 coverage=0 style=0",
     "REPORT id=AFTER"],
    "Explicit EXIT ends the stream before trailing commands."))
cases.append(make_case(
    "16_cf_loop_continue_break", "control_flow",
    ["", "BOGUS key=value", project_line("C1", 100, 1000, 9000, 9000),
     "UPDATE id=C1 field=coverage", "UPDATE id=C1 field=coverage value=8000",
     "REGISTER id=C1 complexity=0 duplication=0 coverage=0 style=0", "",
     "report id=C1", "LEADERBOARD k=1", "QUIT", "REPORT id=NEVER"],
    "Blank/error lines continue, invalid commands break only their own operation."))
cases.append(make_case(
    "17_err_syntax_args", "error_handling",
    ["REGISTER", "REGISTER id", "REGISTER id=E1 complexity=1 duplication=2 coverage=3",
     "REGISTER id=E1 complexity=1 duplication=2 coverage=3 style=4 extra=5",
     "REGISTER id=E1 complexity=1 duplication=2 coverage=3 style=4 style=5",
     "UPDATE id=E1 field=imaginary value=1", "UPDATE id=E1 field=style",
     "FILTER field=style min=1", "LEADERBOARD k", "ROLLBACK steps",
     "REPORT id=", "EXIT"],
    "Malformed tokens, wrong key sets, and missing arguments."))
cases.append(make_case(
    "18_err_domain_recovery", "error_handling",
    [project_line("REC", 1000, 10000, 0, 0), "REPORT id=REC",
     "UPDATE id=MISSING field=coverage value=8000", "REMOVE id=MISSING",
     project_line("REC", 0, 1, 2, 3),
     "UPDATE id=REC field=coverage value=10001",
     "UPDATE id=REC field=coverage value=8900", "REPORT id=REC",
     "FILTER field=coverage min=9000 max=8000", "ROLLBACK steps=1",
     "REPORT id=REC", "EXIT"],
    "Domain and syntax errors followed by successful recovery commands."))

scale = [project_line(f"BASE{i}", i * 7 % 1001, i * 31 % 10001, i * 17 % 10001, i * 13 % 10001)
         for i in range(8)]
seen = [f"P{i:04d}" for i in range(650)]
for i in range(650):
    roll = RNG.randrange(100)
    if roll < 42:
        scale.append(project_line(
            f"P{i:04d}", RNG.randrange(0, 1001), RNG.randrange(0, 10001),
            RNG.randrange(0, 10001), RNG.randrange(0, 10001)))
    elif roll < 68:
        scale.append(f"UPDATE id={RNG.choice(seen)} field={RNG.choice(['complexity','duplication','coverage','style'])} value={RNG.randrange(0,1001) if RNG.randrange(2)==0 else RNG.randrange(0,10001)}")
    elif roll < 77:
        scale.append(f"REPORT id={RNG.choice(seen)}")
    elif roll < 85:
        lo = RNG.randrange(0, 9000)
        scale.append(f"FILTER field={RNG.choice(['complexity','duplication','coverage','style'])} min={lo} max={lo + RNG.randrange(100, 2000)}")
    elif roll < 92:
        scale.append(f"LEADERBOARD k={RNG.randrange(1, 21)}")
    elif roll < 96:
        scale.append(f"REMOVE id={RNG.choice(seen)}")
    else:
        scale.append(f"ROLLBACK steps={RNG.randrange(1, 4)}")
scale.append("EXIT")
cases.append(make_case("19_stress_scale", "stress", scale,
                      "Deterministic 650-command mixed workload."))

churn = [project_line(f"CH{i}", 100 + i * 50, 500 + i * 300, 9000 - i * 200, 8500 - i * 100)
         for i in range(12)]
for cycle in range(6):
    for i in range(0, 12, 2):
        churn.append(f"UPDATE id=CH{i} field=coverage value={(8800 - cycle * 300 + i * 100) % 10001}")
    for i in range(1, 12, 3):
        churn.append(f"REMOVE id=CH{i}")
    churn.append(f"ROLLBACK steps={2 + cycle % 3}")
    churn.append("FILTER field=coverage min=5000 max=9000")
    churn.append("LEADERBOARD k=5")
    for i in range(0, 12, 4):
        churn.append(f"REPORT id=CH{i}")
churn.append("EXIT")
cases.append(make_case("20_stress_adversarial_churn", "stress", churn,
                      "Interleaved create/update/remove/rollback/query churn cycles."))

manifest = {
    "schema_version": "2.0",
    "task_id": "p264_code_quality_metrics_analyzer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(cases)} cases")
