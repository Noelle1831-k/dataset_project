#!/usr/bin/env python3
"""Deterministic generator for the SecureDetect semantic test corpus."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")

TYPES = ["MALWARE", "INTRUSION", "PHISHING", "DDOS", "EXFIL"]


def emit(cases, cid, tag, lines, desc):
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("".join(line + "\n" for line in lines))
    cases.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def build_fixed():
    cases = []
    emit(cases, "01_smoke_basic", "smoke", [
        "ADD A100 MALWARE 5 10.0.0.7 940",
        "ADD A101 PHISHING 3 mail.example 415",
        "ADD A102 DDOS 4 172.16.5.9 780",
        "SHOW A100",
        "SHOW A101",
        "STATS",
        "QUERY 3 5 ALL",
        "TOP 3",
    ], "Create three alerts, inspect two, aggregate and filter them.")
    emit(cases, "02_smoke_workflow", "smoke", [
        "ADD T1 INTRUSION 4 host-a 610",
        "ADD T2 EXFIL 5 host-b 880",
        "UPDATE T1 5 720",
        "MITIGATE T2",
        "QUERY 1 5 ALL",
        "TOP 2",
        "LOG",
        "UNDO",
        "SHOW T2",
        "QUIT",
    ], "End-to-end mutate, rank, audit then roll back the mitigation.")
    emit(cases, "03_func_add_show", "functional", [
        "# every threat type and severity survives a round trip",
        "ADD M1 MALWARE 1 host-1 0",
        "ADD I1 INTRUSION 2 host-2 120",
        "ADD P1 PHISHING 3 host-3 260",
        "ADD D1 DDOS 4 host-4 505",
        "ADD E1 EXFIL 5 host-5 900",
        "SHOW M1", "SHOW I1", "SHOW P1", "SHOW D1", "SHOW E1",
        "STATS",
    ], "Exercise all five threat types through ADD and SHOW.")
    emit(cases, "04_func_update_mitigate", "functional", [
        "ADD U1 MALWARE 1 edge-1 500",
        "ADD U2 EXFIL 2 edge-2 500",
        "UPDATE U1 5 1000",
        "UPDATE U1 1 0",
        "MITIGATE U1",
        "MITIGATE U1",
        "SHOW U1",
        "TOP 5",
        "UPDATE U2 4 610",
        "STATS",
    ], "Update to both range boundaries, mitigate twice, then rank.")
    emit(cases, "05_func_delete_undo", "functional", [
        "ADD K1 MALWARE 3 host-k1 300",
        "ADD K2 DDOS 4 host-k2 450",
        "ADD K3 PHISHING 2 host-k3 200",
        "DEL K2",
        "STATS",
        "UNDO",
        "SHOW K2",
        "STATS",
        "QUERY 1 5 ALL",
        "UNDO",
        "UNDO",
        "UNDO",
    ], "Delete then restore an alert, draining the undo stack afterwards.")
    emit(cases, "06_func_query_filter", "functional", [
        "ADD Q1 MALWARE 1 s1 700", "ADD Q2 MALWARE 3 s2 700",
        "ADD Q3 DDOS 2 s3 310", "ADD Q4 PHISHING 5 s4 120",
        "ADD Q5 EXFIL 4 s5 990", "ADD Q6 INTRUSION 3 s6 505",
        "QUERY 1 5 ALL", "QUERY 1 2 ALL", "QUERY 3 3 ALL",
        "QUERY 4 5 MALWARE", "QUERY 1 5 EXFIL", "QUERY 2 4 DDOS",
        "QUERY 1 5 INTRUSION",
    ], "Severity windows combined with threat-type filters and score ordering.")
    emit(cases, "07_func_top_ties", "functional", [
        "ADD R1 MALWARE 4 h1 900", "ADD R2 DDOS 5 h2 900",
        "ADD R3 EXFIL 3 h3 900", "ADD R4 PHISHING 2 h4 640",
        "ADD R5 INTRUSION 1 h5 640",
        "TOP 3", "TOP 5", "TOP 1",
        "MITIGATE R1", "TOP 2", "TOP 5", "TOP 9",
    ], "Ranking ties resolved by ascending id, mitigated rows excluded.")
    emit(cases, "08_func_stats_aggregate", "functional", [
        "ADD G1 MALWARE 1 g1 0", "ADD G2 MALWARE 2 g2 1",
        "ADD G3 DDOS 3 g3 2", "ADD G4 DDOS 5 g4 999",
        "ADD G5 EXFIL 4 g5 998",
        "STATS", "MITIGATE G4", "STATS", "DEL G1", "STATS",
    ], "Integer floor averages, max score and per-type counts over time.")
    emit(cases, "09_func_log_audit", "functional", [
        "ADD L1 MALWARE 2 l1 300", "UPDATE L1 4 600",
        "MITIGATE L1", "DEL L1", "UNDO", "UNDO",
        "LOG",
        "SHOW L1",
        "ADD L2 DDOS 1 l2 50",
        "LOG",
        "UNDO", "LOG",
    ], "Audit trail keeps every mutation even after undo replays.")
    emit(cases, "10_func_cross_state", "functional", [
        "ADD C1 MALWARE 5 c1 870", "ADD C2 PHISHING 4 c2 560",
        "ADD C3 DDOS 3 c3 560", "UPDATE C2 5 880",
        "QUERY 4 5 ALL", "MITIGATE C1", "TOP 3",
        "DEL C3", "UNDO", "STATS", "UNDO", "UNDO",
        "SHOW C2", "QUERY 1 5 ALL",
    ], "Interleaved mutations whose effects are observed by later commands.")
    emit(cases, "11_edge_empty", "boundary", [
        "", "   ", "\t", "# only comments from here", "# still nothing",
        "   # indented comment", "",
    ], "Empty and whitespace-only input must be ignored silently.")
    emit(cases, "12_edge_thresholds", "boundary", [
        "ADD B1 MALWARE 1 h1 0", "ADD B2 MALWARE 5 h2 1000",
        "ADD B3 DDOS 3 h3 1", "ADD B4 EXFIL 2 h4 999",
        "QUERY 1 1 ALL", "QUERY 5 5 ALL", "QUERY 3 3 ALL",
        "QUERY 1 5 ALL", "QUERY 0 5 ALL", "QUERY 1 6 ALL",
        "QUERY 3 2 ALL", "QUERY 1 5 MALWARE",
        "UPDATE B1 5 1000", "UPDATE B2 1 0", "TOP 4",
    ], "Exact inclusive range boundaries versus out-of-range windows.")
    emit(cases, "13_edge_zero_neg_extremes", "boundary", [
        "ADD Z1 MALWARE 0 h1 10", "ADD Z2 MALWARE 1 h2 -1",
        "ADD Z3 DDOS 2 h3 0", "ADD Z4 EXFIL -3 h4 500",
        "ADD Z5 PHISHING 5 h5 999999999999999999",
        "UPDATE Z3 2 -0", "UPDATE Z1 1 0",
        "ADD Z6 MALWARE 1 h6 0007",
        "TOP 3", "STATS", "SHOW Z6",
    ], "Zero, negative, leading-zero and overflowing numeric tokens.")
    emit(cases, "14_edge_single_and_ties", "boundary", [
        "ADD S1 MALWARE 4 only 400",
        "SHOW S1", "TOP 1", "TOP 100", "QUERY 4 4 ALL", "STATS",
        "UPDATE S1 4 400", "ADD S2 DDOS 2 second 400",
        "TOP 2", "QUERY 1 5 ALL",
    ], "Single-record database plus equal-score tie ordering.")
    emit(cases, "15_cf_early_exits", "control_flow", [
        "ADD E1 MALWARE 3 h1 300",
        "NOPE",
        "SHOW",
        "ADD E2 DDOS 1 h2 5",
        "QUIT",
        "ADD E3 EXFIL 5 h3 999",
        "TOP 2",
    ], "Unknown commands and early QUIT stop the stream immediately.")
    emit(cases, "16_cf_loop_continue_break", "control_flow", [
        "ADD W1 MALWARE 1 h1 100", "ADD W1 MALWARE 1 h1 100",
        "ADD W2 DDOS 2 h2 200", "ADD W3 EXFIL 3 h3 300",
        "QUERY 1 1 ALL", "QUERY 2 2 ALL", "QUERY 1 5 ALL",
        "TOP 4", "TOP 2", "TOP 1", "DEL W1", "DEL W1",
        "QUERY 1 5 ALL", "UNDO", "TOP 3", "STATS", "LOG",
    ], "Repeated duplicates and lookups drive guard and loop branches.")
    emit(cases, "17_err_syntax_args", "error_handling", [
        "ADD", "ADD X1", "ADD X1 MALWARE 3", "ADD X1 MALWARE 3 h 5 extra",
        "UPDATE", "UPDATE X1", "UPDATE X1 3", "DEL", "MITIGATE",
        "SHOW A B", "TOP", "TOP 3 extra", "QUERY 1 2", "QUERY 1 2 3 4",
        "STATS now", "LOG now", "UNKNOWN arg", "ADD Y1 MALWARE 3 h 5",
        "STATS",
    ], "Wrong arity for every command followed by one valid recovery add.")
    emit(cases, "18_err_domain_recovery", "error_handling", [
        "SHOW ghost", "DEL ghost", "MITIGATE ghost", "UPDATE ghost 2 5",
        "ADD OK1 WORM 3 h 5", "ADD OK1 MALWARE 9 h 5",
        "ADD OK1 MALWARE 3 h 1001", "ADD OK1 MALWARE 3 h 5",
        "ADD OK1 DDOS 2 h 7", "QUERY 1 5 WORM", "QUERY x 5 ALL",
        "UPDATE OK1 4 55", "MITIGATE OK1", "MITIGATE OK1",
        "SHOW OK1", "UNDO", "SHOW OK1", "UNDO", "STATS",
    ], "Domain violations then successful recovery via undo and retry.")
    emit(cases, "21_edge_capacity", "boundary",
         ["ADD CAP%04d MALWARE %d host 100" % (i, (i % 5) + 1)
          for i in range(500)] + [
             "STATS",
             "ADD OVER MALWARE 3 host 100",
             "DEL CAP0001",
             "ADD OVER MALWARE 3 host 100",
             "STATS",
         ], "Fill the 500-entry table, reject overflow, free a slot and retry.")
    emit(cases, "22_func_undo_deep", "functional", [
        "ADD D1 MALWARE 2 h1 200", "UPDATE D1 4 600",
        "MITIGATE D1", "DEL D1",
        "UNDO", "SHOW D1", "UNDO", "SHOW D1", "TOP 1",
        "UNDO", "SHOW D1", "UNDO", "SHOW D1", "UNDO", "UNDO",
    ], "Four-deep undo chain restored step by step until the stack empties.")
    return cases


def churn_lines(rng, count, prefix, max_ids):
    lines = []
    known = []
    counter = 0
    while len(lines) < count:
        op = rng.randint(0, 11)
        if op <= 2 or not known:
            counter += 1
            if counter > max_ids:
                continue
            aid = "%s%03d" % (prefix, counter)
            known.append(aid)
            lines.append("ADD %s %s %d host%d %d" % (
                aid, TYPES[rng.randrange(5)], rng.randint(1, 5),
                rng.randint(0, 20), rng.randint(0, 1000)))
        elif op == 3:
            aid = known[rng.randrange(len(known))]
            lines.append("UPDATE %s %d %d" % (aid, rng.randint(1, 5),
                                              rng.randint(0, 1000)))
        elif op == 4:
            lines.append("MITIGATE " + known[rng.randrange(len(known))])
        elif op == 5:
            lines.append("DEL " + known[rng.randrange(len(known))])
        elif op == 6:
            lines.append("UNDO")
        elif op == 7:
            lo = rng.randint(1, 5)
            lines.append("QUERY %d %d %s" % (lo, rng.randint(lo, 5),
                                             rng.choice(TYPES + ["ALL"])))
        elif op == 8:
            lines.append("TOP %d" % rng.randint(1, 8))
        elif op == 9:
            lines.append("SHOW " + known[rng.randrange(len(known))])
        elif op == 10:
            lines.append("STATS")
        else:
            lines.append("LOG")
    return lines


def build_stress():
    cases = []
    rng = random.Random(2026)
    emit(cases, "19_stress_scale", "stress",
         churn_lines(rng, 600, "S", 180),
         "600 deterministic mixed commands over a bounded alert set.")
    rng2 = random.Random(2026)
    emit(cases, "20_stress_adversarial_churn", "stress",
         churn_lines(rng2, 420, "X", 60) + ["STATS", "LOG", "QUIT"],
         "Adversarial add/update/delete/undo churn with audit replay.")
    return cases


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = build_fixed() + build_stress()
    assert 20 <= len(cases) <= 24, len(cases)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p066_securedetect",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
