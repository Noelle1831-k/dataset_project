"""Generate the fixed Model-B semantic test corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
SYMPTOMS = ["fever", "cough", "rash", "pain", "nausea"]

def stress_scale():
    lines = []
    for i in range(1, 601):
        symptom = SYMPTOMS[i % len(SYMPTOMS)]
        lines.append(f"LOG s{i} {symptom} {(i * 17) % 101} {(i % 366) + 1}")
    lines += ["REPORT ALL", "LEADERBOARD 5", "FILTER fever 40 70",
              "UPDATE s300 77", "REPORT fever", "ROLLBACK 2", "INSPECT s300", "EXIT"]
    return lines

def stress_churn():
    lines = []
    for i in range(1, 101):
        symptom = SYMPTOMS[i % len(SYMPTOMS)]
        rid = f"c{i}"
        lines.append(f"LOG {rid} {symptom} {(i * 11) % 101} {(i % 366) + 1}")
        lines.append(f"UPDATE {rid} {(i * 13) % 101}")
        lines.append(f"FILTER {symptom} 10 90")
        lines.append(f"REPORT {symptom}")
        lines.append("ROLLBACK 1")
        lines.append("LEADERBOARD 4")
        if i % 3 == 0:
            lines.append(f"REMOVE {rid}")
    lines.append("EXIT")
    return lines

def build():
    cases = []
    def add(cid, tag, lines, desc):
        cases.append((cid, tag, lines, desc))
    add("01_smoke_basic", "smoke", [
        "LOG a1 fever 30 2", "LOG a2 cough 50 3", "FILTER fever 0 100",
        "REPORT ALL", "EXIT"], "Create two records and inspect basic aggregates.")
    add("02_smoke_workflow", "smoke", [
        "LOG w1 pain 60 1", "UPDATE w1 75", "INSPECT w1", "LEADERBOARD 1",
        "REMOVE w1", "ROLLBACK 1", "REPORT pain", "EXIT"], "Full create-update-remove-rollback workflow.")
    add("03_func_log_inspect", "functional", [
        "LOG b1 rash 12 8", "LOG b2 RASH 34 9", "INSPECT b1", "INSPECT b2",
        "FILTER rash 0 100", "EXIT"], "Canonical id and lower-cased symptom inspection.")
    add("04_func_update_revisions", "functional", [
        "LOG u1 fever 10 1", "UPDATE u1 20", "UPDATE u1 30", "INSPECT u1",
        "REPORT fever", "EXIT"], "Revision counter across repeated updates.")
    add("05_func_remove", "functional", [
        "LOG r1 cough 40 5", "LOG r2 cough 50 6", "REMOVE r1", "INSPECT r1",
        "REMOVE r2", "LEADERBOARD 3", "EXIT"], "Removal and post-removal emptiness.")
    add("06_func_filter_order", "functional", [
        "LOG f1 fever 70 4", "LOG f2 fever 70 2", "LOG f3 fever 90 9",
        "LOG f4 fever 10 1", "FILTER fever 70 90", "EXIT"], "Severity, day and id ordering ties.")
    add("07_func_leaderboard_ties", "functional", [
        "LOG l1 pain 80 1", "LOG l2 pain 40 2", "LOG l3 rash 60 3",
        "LOG l4 rash 60 4", "LOG l5 cough 100 5", "LOG l6 nausea 100 6",
        "LEADERBOARD 4", "EXIT"], "Mean and count tie-breaking by symptom name.")
    add("08_func_report_stats", "functional", [
        "LOG m1 fever 1 1", "LOG m2 fever 4 2", "LOG m3 fever 9 3",
        "LOG m4 fever 20 4", "REPORT fever", "REPORT ALL", "EXIT"], "Mean, even median, spread and ALL scope.")
    add("09_func_rollback_chain", "functional", [
        "LOG z1 cough 10 1", "UPDATE z1 20", "LOG z2 cough 30 2",
        "UPDATE z2 40", "REMOVE z1", "ROLLBACK 2", "INSPECT z1", "INSPECT z2",
        "ROLLBACK 9", "LEADERBOARD 2", "EXIT"], "Multi-step rollback and overlong undo saturation.")
    add("10_func_all_scope", "functional", [
        "LOG a fever 0 1", "LOG b rash 100 2", "LOG c pain 50 3",
        "FILTER pain 50 50", "REPORT ALL", "LEADERBOARD 2", "EXIT"], "ALL report and exact-one-point filter.")
    add("11_edge_empty", "boundary", [
        "FILTER fever 0 100", "REPORT fever", "REPORT ALL", "LEADERBOARD 1",
        "LOG e1 fever 0 1", "REMOVE e1", "REPORT fever", "EXIT"], "Empty queries before and after deletion.")
    add("12_edge_thresholds", "boundary", [
        "LOG t0 fever 0 1", "LOG t50 fever 50 2", "LOG t99 fever 99 3",
        "LOG t100 fever 100 4", "FILTER fever 0 0", "FILTER fever 1 99",
        "FILTER fever 100 100", "REPORT fever", "EXIT"], "Inclusive severity boundary sweeps.")
    add("13_edge_zero_neg_extremes", "boundary", [
        "LOG x0 fever -1 1", "LOG x1 fever 101 1", "LOG x2 fever 5 0",
        "LOG x3 fever 5 367", "LOG ok fever 5 366", "UPDATE ok -2", "UPDATE ok 101",
        "LEADERBOARD 0", "LEADERBOARD 11", "ROLLBACK 0", "ROLLBACK 101",
        "FILTER fever 9 3", "REPORT fever", "EXIT"], "Negative and extreme bounds recovery.")
    add("14_edge_single_and_ties", "boundary", [
        "LOG one fever 37 7", "REPORT fever", "LOG tie1 rash 60 1",
        "LOG tie2 rash 60 1", "FILTER rash 60 60", "LEADERBOARD 10", "EXIT"],
        "Single-record statistics and duplicate tie fields.")
    add("15_cf_early_exits", "control_flow", [
        "LOG q1 pain 10 1", "BOGUS q1", "QUIT", "LOG after pain 90 2", "EXIT"],
        "QUIT stops routing and ignores trailing commands.")
    add("16_cf_loop_continue_break", "control_flow", [
        "", "   ", "log c1 FEVER 10 1", "UPDATE c1 20", "unknown", "",
        "FILTER fever 0 100", "ROLLBACK 1", "REPORT fever", "REMOVE c1", "EXIT"],
        "Blank lines, mixed case, unknown command and guarded rollback.")
    add("17_err_syntax_args", "error_handling", [
        "LOG", "LOG x", "LOG x fever 1", "LOG x fever 1 2 3",
        "LOG !bad fever 1 1", "LOG good fev3r 1 1", "LOG good fever +9 1",
        "LOG good fever 9 1", "UPDATE good", "FILTER fever 1", "REPORT",
        "LEADERBOARD", "ROLLBACK", "LOG good fever 8 2",
        "FILTER fever 0 100", "EXIT"], "Syntax and typed argument failures followed by recovery.")
    add("18_err_domain_recovery", "error_handling", [
        "LOG d1 fever 10 1", "LOG d1 fever 20 2", "UPDATE missing 30",
        "REMOVE missing", "INSPECT missing", "ROLLBACK 1", "INSPECT d1",
        "UPDATE d1 90", "REPORT fever", "EXIT"], "Duplicate/missing domain errors and recovered state.")
    add("19_stress_scale", "stress", stress_scale(), "600 deterministic records plus aggregate queries.")
    add("20_stress_adversarial_churn", "stress", stress_churn(),
        "Interleaved create/update/filter/report/rollback/remove churn.")
    return cases

def main():
    CASES.mkdir(parents=True, exist_ok=True)
    RNG.sample(range(1000), 20)
    rows = build()
    manifest = {"schema_version": "2.0", "task_id": "p430_medical_symptom_severity_analyzer",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for cid, tag, lines, desc in rows:
        name = cid + ".in"
        (CASES / name).write_text("\n".join(lines) + "\n", encoding="utf-8")
        manifest["cases"].append({"id": cid, "tag": tag, "in_file": "cases/" + name,
            "out_file": "cases/" + cid + ".out", "expected_exit_code": 0,
            "timeout_ms": 2000, "description": desc})
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(rows)} cases")

if __name__ == "__main__":
    main()
