"""Deterministic generator for the Rhythm Dance Studio case suite (seed 7777)."""
import json
import os
import random

BASE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASE_DIR = os.path.join(BASE, "tests", "cases")
STYLES = ("JAZZ", "HIPHOP", "BALLET", "SALSA", "TAP")
CASES = []


def add(cid, tag, lines, desc, timeout=2000):
    """Register one case with its stdin script."""
    CASES.append({"id": cid, "tag": tag, "lines": lines,
                  "description": desc, "timeout_ms": timeout})


def churn_lines():
    """Interleaved create/update/remove/rollback/query churn."""
    out = []
    pool = ["d%02d" % i for i in range(1, 25)]
    for step in range(130):
        pick = step % 7
        if pick == 0:
            out.append("REGISTER %s %s %d %d" % (pool[step // 7 % 24], STYLES[step % 5],
                                                 1 + step % 5, (step % 9) * 1000))
        elif pick == 1:
            out.append("UPDATE %s ENROLLED %d" % (pool[step % 24], step % 41))
        elif pick == 2:
            out.append("UPDATE %s RATING %d" % (pool[(step + 3) % 24], (step * 137) % 10001))
        elif pick == 3:
            out.append("REMOVE %s" % pool[(step + 5) % 24])
        elif pick == 4:
            out.append("ROLLBACK %d" % (1 + step % 4))
        elif pick == 5:
            style = "*" if step % 3 == 0 else STYLES[step % 5]
            out.append("FILTER %s %d %d" % (style, step % 6, 1000000 - step * 13))
        else:
            out.append("LEADERBOARD %d" % (1 + step % 5))
        if step % 11 == 0:
            out.append("REPORT")
    out.append("EXIT")
    return out


def scale_lines():
    """Large deterministic workload of 501 commands."""
    out = []
    ids = []
    for i in range(60):
        cid = "s%03d" % i
        ids.append(cid)
        out.append("REGISTER %s %s %d %d" % (cid, STYLES[i % 5], 1 + i % 5, (i % 9) * 1250))
    for i in range(240):
        cid = ids[(i * 7) % 60]
        field = ("ENROLLED", "RATING", "FEE", "LEVEL")[i % 4]
        if field == "ENROLLED":
            val = (i * 3) % 45
        elif field == "RATING":
            val = (i * 211) % 10001
        elif field == "FEE":
            val = (i * 101) % 1000001
        else:
            val = 1 + i % 5
        out.append("UPDATE %s %s %d" % (cid, field, val))
    for i in range(200):
        kind = i % 5
        if kind == 0:
            out.append("FILTER * 1 1000000")
        elif kind == 1:
            out.append("FILTER %s %d 500000" % (STYLES[i % 5], i % 6))
        elif kind == 2:
            out.append("LEADERBOARD %d" % (1 + i % 8))
        elif kind == 3:
            out.append("REPORT")
        else:
            out.append("ROLLBACK %d" % (1 + i % 3))
    out.append("EXIT")
    return out


def build():
    """Assemble all 20 tagged cases."""
    add("01_smoke_basic", "smoke", [
        "", "REGISTER jz1 JAZZ 2 3000", "   ", "UPDATE jz1 ENROLLED 15",
        "UPDATE jz1 RATING 7200", "REPORT", ""],
        "Two-register-free smoke: create, enrol, rate, report.")
    add("02_smoke_workflow", "smoke", [
        "REGISTER a HIPHOP 3 4500", "REGISTER b BALLET 2 2500",
        "UPDATE a ENROLLED 22", "UPDATE a RATING 8100", "FILTER * 1 5000",
        "LEADERBOARD 2", "REPORT", "ROLLBACK 1", "REPORT", "EXIT"],
        "End-to-end studio workflow with one rollback step.")

    add("03_func_register_batch", "functional", [
        "REGISTER jz1 JAZZ 2 3000", "REGISTER hp1 HIPHOP 4 5000",
        "REGISTER jz2 JAZZ 3 4000", "REGISTER jz1 JAZZ 2 3000",
        "REGISTER bd1 SWING 2 1000", "REGISTER tp1 TAP 5 0",
        "FILTER JAZZ 1 1000000", "LEADERBOARD 4"], "Batch registration incl. duplicate and bad style.")
    add("04_func_update_fields", "functional", [
        "REGISTER a TAP 1 1000", "UPDATE a LEVEL 5", "UPDATE a FEE 2500",
        "UPDATE a ENROLLED 12", "UPDATE a RATING 7000", "UPDATE a MOOD 3",
        "UPDATE a LEVEL 9", "UPDATE a FEE -5", "FILTER * 0 1000000", "REPORT"],
        "Every mutable field plus bad field and out-of-range recovery.")
    add("05_func_remove_recovery", "functional", [
        "REGISTER a SALSA 3 3200", "REGISTER b SALSA 3 3200", "REMOVE b",
        "REMOVE b", "REGISTER b JAZZ 4 9000", "FILTER * 1 1000000",
        "REMOVE a", "LEADERBOARD 2", "REPORT"], "Removal, missing id, re-registration.")
    add("06_func_filter_ranges", "functional", [
        "REGISTER a JAZZ 1 1000", "REGISTER b JAZZ 3 5000", "REGISTER c HIPHOP 5 1000000",
        "REGISTER d BALLET 2 700", "REGISTER e TAP 4 26000",
        "FILTER JAZZ 2 6000", "FILTER HIPHOP 1 1000000", "FILTER * 4 30000",
        "FILTER * 0 700", "FILTER BALLET 0 600"], "Style, level and fee range sweeps.")
    add("07_func_sort_ties", "functional", [
        "REGISTER t1 JAZZ 2 1000", "REGISTER t2 JAZZ 2 1000", "REGISTER t3 JAZZ 2 1000",
        "UPDATE t1 ENROLLED 10", "UPDATE t2 ENROLLED 0", "UPDATE t2 RATING 1000",
        "UPDATE t3 ENROLLED 10", "UPDATE t3 RATING 1",
        "FILTER * 0 1000000", "LEADERBOARD 3"], "Equal scores resolved by enrolment then id.")
    add("08_func_leaderboard_topk", "functional", [
        "REGISTER a JAZZ 2 1000", "REGISTER b JAZZ 2 1000", "REGISTER c JAZZ 2 1000",
        "REGISTER d JAZZ 2 1000", "UPDATE a ENROLLED 30", "UPDATE b ENROLLED 20",
        "UPDATE c ENROLLED 10", "UPDATE d ENROLLED 5",
        "LEADERBOARD 1", "LEADERBOARD 3", "LEADERBOARD 10", "LEADERBOARD 100"],
        "Top-K truncation for several K values.")
    add("09_func_rollback_chain", "functional", [
        "REGISTER a JAZZ 2 1000", "REGISTER b JAZZ 2 1000", "UPDATE a ENROLLED 5",
        "ROLLBACK 1", "FILTER * 0 1000000", "ROLLBACK 2", "REPORT",
        "ROLLBACK 1", "REGISTER c TAP 1 0", "ROLLBACK 0", "REPORT"],
        "Rollback chain down to empty studio and NO_HISTORY recovery.")
    add("10_func_report_math", "functional", [
        "REGISTER a JAZZ 2 1000", "REGISTER b JAZZ 2 2000", "REGISTER c JAZZ 2 3000",
        "REGISTER d JAZZ 2 4000", "REGISTER e JAZZ 2 1000000",
        "UPDATE a ENROLLED 20", "UPDATE a RATING 8000", "UPDATE b ENROLLED 19",
        "UPDATE b RATING 8000", "REPORT"], "Median, p95, mean and outlier rollup.")

    add("11_edge_empty", "boundary", ["", "", "   ", "REPORT", "LEADERBOARD 5",
                                      "FILTER * 0 0", "REPORT", "EXIT"],
        "Empty studio queries before any registration.")
    add("12_edge_thresholds", "boundary", [
        "REGISTER a JAZZ 2 1000", "UPDATE a RATING 5999", "UPDATE a ENROLLED 20",
        "UPDATE a RATING 6000", "UPDATE a RATING 7999", "UPDATE a RATING 8000",
        "UPDATE a ENROLLED 19", "UPDATE a ENROLLED 20", "UPDATE a RATING 6000",
        "FILTER * 0 1000000"], "Exact status threshold sweeps 5999/6000/7999/8000 and 19/20.")
    add("13_edge_zero_neg_extremes", "boundary", [
        "REGISTER z TAP 1 0", "UPDATE z ENROLLED 0", "UPDATE z RATING 0",
        "UPDATE z FEE 1000000", "UPDATE z ENROLLED 10000", "UPDATE z LEVEL 5",
        "REGISTER n JAZZ -1 100", "REGISTER m JAZZ 2 -100", "UPDATE z FEE 999999999",
        "REPORT", "LEADERBOARD 2"], "Zero and maximum extremes plus negative rejection.")
    add("14_edge_single_and_ties", "boundary", [
        "REGISTER only JAZZ 1 0", "FILTER * 1 0", "LEADERBOARD 1", "LEADERBOARD 7",
        "REGISTER twin JAZZ 1 0", "FILTER * 1 1000000", "REPORT"],
        "Single-entity studio then an identical-score tie.")

    add("15_cf_early_exits", "control_flow", [
        "REGISTER a JAZZ 2 1000", "QUIT", "REGISTER b JAZZ 3 2000", "REPORT"],
        "QUIT terminates the loop and later commands are never executed.")
    add("16_cf_loop_continue_break", "control_flow", [
        "", "GARBAGE a b", "REGISTER a JAZZ 2 1000", "   ",
        "REGISTER a JAZZ 2 1000", "", "FILTER * 0 1000000",
        "NOPE", "UPDATE a RATING 8500", "EXIT", "REPORT"],
        "Blank and unknown lines skipped, loop continues, EXIT breaks.")

    add("17_err_syntax_args", "error_handling", [
        "REGISTER a JAZZ 3", "UPDATE a LEVEL", "ROLLBACK", "FILTER * 1",
        "LEADERBOARD x", "REPORT extra", "REGISTER a-b JAZZ 2 1000",
        "REGISTER a JAZZ two 1000", "REGISTER a JAZZ 2 1e3", "", "EXIT"],
        "Arity, type and identifier syntax failures without any state change.")
    add("18_err_domain_recovery", "error_handling", [
        "UPDATE ghost LEVEL 2", "REMOVE ghost", "ROLLBACK 3", "FILTER SWING 1 100",
        "LEADERBOARD 0", "REGISTER a JAZZ 2 1000", "UPDATE a FEE 5000",
        "UPDATE a LEVEL 0", "FILTER * 1 1000000", "ROLLBACK 1", "REPORT"],
        "Domain errors followed by valid recovery commands.")

    add("19_stress_scale", "stress", scale_lines(), "501-command scale workload.", 3000)
    add("20_stress_adversarial_churn", "stress", churn_lines(),
        "Adversarial create/update/remove/rollback churn.", 3000)


def emit():
    """Write .in files and the manifest."""
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    entries = []
    for case in CASES:
        name = case["id"] + ".in"
        with open(os.path.join(CASE_DIR, name), "w", encoding="utf-8") as handle:
            handle.write("\n".join(case["lines"]) + "\n")
        entries.append({"id": case["id"], "tag": case["tag"],
                        "in_file": "cases/" + name,
                        "out_file": "cases/" + case["id"] + ".out",
                        "expected_exit_code": 0, "timeout_ms": case["timeout_ms"],
                        "description": case["description"]})
    manifest = {"schema_version": "2.0", "task_id": "p049_rhythm_dance_studio",
                "default_timeout_ms": 2000, "float_tol": None, "cases": entries}
    with open(os.path.join(BASE, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=1)
        handle.write("\n")
    tags = sorted({case["tag"] for case in CASES})
    print("cases=%d tags=%s" % (len(entries), tags))


if __name__ == "__main__":
    random.Random(7777)
    build()
    emit()
