"""Deterministically generate the ThreatAnalyzer semantic-preservation suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)
RECORDS = []


def emit(case_id, tag, text, description):
    """Write one input file and register its manifest entry."""
    if not text.endswith("\n"):
        text += "\n"
    path = CASES / (case_id + ".in")
    path.write_text(text, encoding="utf-8")
    RECORDS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def lines_case(case_id, tag, lines, description):
    emit(case_id, tag, "\n".join(lines) + "\n", description)


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    lines_case("01_smoke_basic", "smoke", [
        "ADD t100 4 9000 firewall",
        "ADD t200 2 4500 endpoint",
        "",
        "LIST ALL 1",
        "STATS",
        "QUIT",
    ], "Create two threats, list them, and report aggregate state.")
    lines_case("02_smoke_workflow", "smoke", [
        "ADD t1 3 7000 ids",
        "UPDATE t1 5 9500",
        "TRIAGE t1 TRIAGED",
        "RANK 3 0",
        "STATS",
        "UNDO",
        "UNDO",
        "LIST ALL 1",
    ], "Update, triage, rank, and roll back a two-step workflow.")

    lines_case("03_func_add_list", "functional", [
        "ADD alpha 5 9900 sensor",
        "ADD beta 1 1200 audit",
        "ADD gamma 4 8100 packet",
        "ADD alpha 2 3000 duplicate",
        "LIST ALL 1",
        "LIST OPEN 4",
        "LIST OPEN 5",
    ], "Exercise creation, duplicate rejection, and filtered listing bounds.")
    lines_case("04_func_update_triage", "functional", [
        "ADD a1 2 3000 log",
        "UPDATE a1 4 8800",
        "UPDATE missing 3 5000",
        "TRIAGE a1 TRIAGED",
        "TRIAGE a1 TRIAGED",
        "TRIAGE a1 MITIGATED",
        "LIST TRIAGED 1",
        "LIST MITIGATED 1",
        "STATS",
    ], "Cover numeric updates, missing IDs, and repeated/successful triage.")
    lines_case("05_func_remove_undo", "functional", [
        "ADD r1 4 7600 dns",
        "ADD r2 1 2000 proxy",
        "REMOVE r1",
        "REMOVE missing",
        "UNDO",
        "LIST ALL 1",
        "REMOVE r2",
        "UNDO",
        "STATS",
    ], "Delete records and restore full snapshots through undo.")
    lines_case("06_func_undo_stack", "functional", [
        "ADD u1 3 6000 mail",
        "ADD u2 5 9200 beacon",
        "UPDATE u1 2 4100",
        "TRIAGE u2 CLOSED",
        "REMOVE u1",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST ALL 1",
        "RANK 5 0",
        "UNDO",
        "UNDO",
        "LIST ALL 1",
    ], "Replay a multi-action LIFO undo stack in exact inverse order.")
    lines_case("07_func_filter_status", "functional", [
        "ADD f1 3 5000 net",
        "ADD f2 3 5000 host",
        "ADD f3 4 8500 auth",
        "ADD f4 2 2500 file",
        "TRIAGE f1 TRIAGED",
        "TRIAGE f2 MITIGATED",
        "TRIAGE f3 CLOSED",
        "LIST OPEN 1",
        "LIST TRIAGED 1",
        "LIST MITIGATED 1",
        "LIST CLOSED 1",
        "LIST CLOSED 4",
        "LIST ALL 3",
    ], "Filter every lifecycle state and combine status with severity.")
    lines_case("08_func_rank_ties", "functional", [
        "ADD z9 5 9000 edge",
        "ADD a1 5 9000 core",
        "ADD m5 5 8999 proxy",
        "ADD b2 4 10000 log",
        "ADD c3 1 10000 dns",
        "ADD d4 5 7000 vpn",
        "RANK 10 0",
        "RANK 3 0",
        "RANK 10 9000",
        "RANK 2 10000",
    ], "Verify severity, confidence, and lexical-ID tie-breaking in rank.")
    lines_case("09_func_stats", "functional", [
        "ADD s1 1 1000 a",
        "ADD s2 2 2000 b",
        "ADD s3 4 8000 c",
        "ADD s4 5 10000 d",
        "STATS",
        "TRIAGE s2 MITIGATED",
        "STATS",
        "REMOVE s4",
        "STATS",
    ], "Check integer mean, even median, high-risk threshold, and open count.")

    lines_case("10_func_cross_state", "functional", [
        "ADD x1 2 1500 disk",
        "ADD x2 5 9900 c2",
        "ADD x3 3 6500 user",
        "ADD x4 4 8200 dns",
        "UPDATE x1 4 7000",
        "TRIAGE x2 MITIGATED",
        "TRIAGE x3 CLOSED",
        "REMOVE x4",
        "LIST ALL 1",
        "RANK 4 0",
        "STATS",
        "UNDO",
        "UNDO",
        "LIST ALL 4",
        "RANK 2 8000",
        "STATS",
    ], "Interleave all mutation kinds and verify restored cross-command state.")

    emit("11_edge_empty", "boundary", " \n\t\n\n", "Whitespace-only input yields no output and exit zero.")
    lines_case("12_edge_thresholds", "boundary", [
        "ADD lo 1 0 zero",
        "ADD hi 5 10000 top",
        "ADD mid 5 9999 edge",
        "LIST ALL 1",
        "LIST ALL 5",
        "RANK 1 0",
        "RANK 1 10000",
        "RANK 1000 9999",
        "TRIAGE lo OPEN",
        "TRIAGE lo TRIAGED",
        "STATS",
    ], "Probe inclusive severity/confidence boundaries and K limits.")
    lines_case("13_edge_zero_neg_extremes", "boundary", [
        "ADD n1 0 100 zero",
        "ADD n2 6 100 high",
        "ADD n3 1 -1 neg",
        "ADD n4 1 10001 high",
        "ADD ok1 +2 +0003 plus",
        "ADD ok2 5 10000 cap",
        "LIST ALL +1",
        "RANK 2 -0",
        "TRIAGE ok1 BOGUS",
        "TRIAGE ok2 OPEN",
        "STATS",
    ], "Invalid zero, negative, overflow, and signed integer inputs recover.")
    lines_case("14_edge_single_and_ties", "boundary", [
        "ADD solo 3 5000 only",
        "RANK 1 0",
        "STATS",
        "ADD tieb 3 5000 b",
        "ADD tiea 3 5000 a",
        "RANK 3 5000",
        "STATS",
    ], "Single-record median, odd/even cardinality, and full ranking ties.")

    lines_case("15_cf_early_exits", "control_flow", [
        "ADD",
        "ADD onlyid 4",
        "UPDATE noid 3",
        "UPDATE ghost 3 5000",
        "TRIAGE ghost OPEN",
        "REMOVE",
        "LIST OPEN",
        "RANK 0 0",
        "STATS extra",
        "UNDO extra",
        "NOPE x y",
        "ADD guard 4 8000 ok",
        "LIST ALL 1",
        "STATS",
    ], "Exercise guard clauses and early error exits before recovery.")
    cf_lines = []
    for index in range(36):
        cf_lines.append("ADD c%02d %d %d src%d" % (
            index, 1 + (index % 5), (index * 317) % 10001, index))
        if index % 5 == 0:
            cf_lines.append("TRIAGE c%02d TRIAGED" % index)
        if index % 7 == 0:
            cf_lines.append("LIST ALL %d" % (1 + index % 5))
        if index % 9 == 0:
            cf_lines.append("")
    cf_lines.extend(["RANK 6 0", "RANK 4 8000", "STATS", "QUIT",
                     "ADD ignored 1 1 never", "LIST ALL 1"])
    lines_case("16_cf_loop_continue_break", "control_flow", cf_lines,
               "Blank-line continues, long command loop, status branches, and QUIT break.")

    lines_case("17_err_syntax_args", "error_handling", [
        "ADD a 2 3000",
        "ADD b 2 3000 src extra",
        "UPDATE",
        "UPDATE u 1",
        "TRIAGE t",
        "TRIAGE t1 OPEN extra",
        "REMOVE",
        "REMOVE r one two",
        "LIST",
        "LIST OPEN 1 extra",
        "RANK",
        "RANK 1",
        "STATS noisy",
        "UNDO noisy",
        "lower unknown",
        "ADD okay 3 6000 source",
        "STATS",
    ], "Malformed arity and unknown commands emit stable errors then recover.")
    lines_case("18_err_domain_recovery", "error_handling", [
        "ADD d1 1 100 net",
        "ADD d1 3 300 dup",
        "UPDATE d1 0 100",
        "UPDATE d1 1 10001",
        "UPDATE absent 5 9000",
        "TRIAGE d1 UNKNOWN",
        "TRIAGE d1 OPEN",
        "TRIAGE d1 CLOSED",
        "REMOVE d1",
        "UNDO",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST ALL 1",
        "UNDO",
    ], "Domain errors do not corrupt state; undo then drains to empty history.")

    stress = []
    for index in range(600):
        severity = 1 + (index * 7) % 5
        confidence = (index * 131) % 10001
        stress.append("ADD q%03d %d %d feed%d" % (index, severity, confidence, index % 11))
        if index % 17 == 0:
            status = ["TRIAGED", "MITIGATED", "CLOSED"][index % 3]
            stress.append("TRIAGE q%03d %s" % (index, status))
    for index in range(30):
        stress.append("LIST ALL %d" % (1 + index % 5))
    for index in range(10):
        stress.append("RANK %d %d" % (1 + index, index * 1000))
    for _ in range(10):
        stress.append("STATS")
    lines_case("19_stress_scale", "stress", stress,
               "A 685-command deterministic scale run with 600 live records.")

    churn = []
    active = []
    serial = 0
    commands = 0
    while commands < 400:
        choice = RNG.randrange(6)
        if choice == 0 or not active:
            serial += 1
            threat_id = "k%03d" % serial
            active.append(threat_id)
            churn.append("ADD %s %d %d churn%d" % (
                threat_id, RNG.randint(1, 5), RNG.randint(0, 10000), serial % 8))
        elif choice == 1:
            threat_id = RNG.choice(active)
            churn.append("UPDATE %s %d %d" % (
                threat_id, RNG.randint(1, 5), RNG.randint(0, 10000)))
        elif choice == 2:
            threat_id = RNG.choice(active)
            churn.append("TRIAGE %s %s" % (
                threat_id, RNG.choice(["OPEN", "TRIAGED", "MITIGATED", "CLOSED"])))
        elif choice == 3:
            threat_id = RNG.choice(active)
            churn.append("REMOVE " + threat_id)
            active.remove(threat_id)
        elif choice == 4:
            churn.append("UNDO")
        else:
            churn.append(RNG.choice(["LIST ALL 1", "RANK 5 4000", "STATS"]))
        commands += 1
    churn.append("LIST ALL 5")
    churn.append("STATS")
    lines_case("20_stress_adversarial_churn", "stress", churn,
               "Four hundred mixed add/update/triage/remove/undo/query operations.")

    manifest = {
        "schema_version": "2.0",
        "task_id": "p060_threatanalyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": RECORDS,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(RECORDS))


if __name__ == "__main__":
    main()
