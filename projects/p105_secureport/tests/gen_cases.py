"""Deterministic generator for the SecurePort semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(2026)
RECORDS = []


def emit(cid, tag, body, description):
    if not body.endswith("\n"):
        body = body + "\n"
    os.makedirs(CASES, exist_ok=True)
    with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write(body)
    RECORDS.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def capacity_case():
    lines = []
    for i in range(64):
        lines.append("ADD cap%02d %d TCP ALLOW %d" % (i, 2000 + i, (i * 7) % 51))
    lines.append("LIST ALLOW")
    lines.append("ADD over 3000 TCP ALLOW 10")
    lines.append("UNDO")
    lines.append("ADD over 3001 TCP ALLOW 10")
    lines.append("TOP 3")
    lines.append("STATS")
    return "\n".join(lines) + "\n"


def stress_scale():
    lines = []
    ids = []
    for i in range(200):
        pid = "n%03d" % i
        port = 1000 + i * 7
        proto = "TCP" if i % 3 else "UDP"
        action = "BLOCK" if i % 11 == 0 else "ALLOW"
        score = (i * 13) % 901
        lines.append("ADD %s %d %s %s %d" % (pid, port, proto, action, score))
        ids.append(pid)
    for step in range(360):
        op = RNG.randrange(100)
        pid = ids[RNG.randrange(len(ids))]
        if op < 45:
            nbytes = RNG.randrange(0, 1000001)
            verdict = "DENY" if RNG.randrange(2) else "OK"
            lines.append("CONN %s %d %s" % (pid, nbytes, verdict))
        elif op < 55:
            lines.append("UPD %s score %d" % (pid, RNG.randrange(0, 1001)))
        elif op < 62:
            action = "BLOCK" if RNG.randrange(2) else "ALLOW"
            lines.append("UPD %s action %s" % (pid, action))
        elif op < 70:
            lines.append("TOP %d" % RNG.randrange(0, 12))
        elif op < 78:
            low = RNG.randrange(1, 3000)
            lines.append("SCAN %d %d" % (low, low + RNG.randrange(0, 800)))
        elif op < 85:
            mode = ["ALL", "ALLOW", "BLOCK"][RNG.randrange(3)]
            lines.append("LIST " + mode)
        elif op < 92:
            lines.append("UNDO")
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("TOP 10")
    lines.append("LIST")
    return "\n".join(lines) + "\n"


def stress_churn():
    lines = []
    live = []
    for i in range(40):
        pid = "c%02d" % i
        proto = "TCP" if i % 2 else "UDP"
        lines.append("ADD %s %d %s ALLOW %d" % (pid, 4000 + i, proto, (i * 21) % 400))
        live.append(pid)
    for step in range(200):
        op = RNG.randrange(100)
        if op < 18 and live:
            pid = live.pop(RNG.randrange(len(live)))
            lines.append("DEL " + pid)
        elif op < 36:
            lines.append("UNDO")
        elif op < 60 and live:
            pid = live[RNG.randrange(len(live))]
            verdict = "DENY" if step % 3 else "OK"
            lines.append("CONN %s %d %s" % (pid, RNG.randrange(0, 300000), verdict))
        elif op < 74 and live:
            pid = live[RNG.randrange(len(live))]
            lines.append("UPD %s score %d" % (pid, RNG.randrange(0, 1001)))
        elif op < 84:
            lines.append("TOP %d" % RNG.randrange(1, 6))
        elif op < 92:
            lines.append("STATS")
        else:
            lines.append("SCAN %d %d" % (RNG.randrange(3800, 4200), RNG.randrange(4200, 4400)))
    lines.append("LIST")
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def main():
    emit(
        "01_smoke_basic",
        "smoke",
        """ADD p80 80 TCP ALLOW 120
ADD p443 443 TCP BLOCK 640
LIST
STATS
QUIT
""",
        "Two guarded ports, listing and aggregate telemetry.",
    )
    emit(
        "02_smoke_workflow",
        "smoke",
        """ADD web 8080 TCP ALLOW 200
CONN web 4096 OK
CONN web 8192 DENY
UPD web score 320
LIST ALLOW
TOP 2
STATS
UNDO
STATS
""",
        "Add, connect, update, rank, aggregate and one undo.",
    )
    emit(
        "03_func_add_list",
        "functional",
        """ADD p80 80 TCP ALLOW 120
ADD p443 443 TCP BLOCK 640
ADD p53 53 UDP ALLOW 90
ADD p22 22 TCP BLOCK 5
LIST
LIST ALLOW
LIST BLOCK
LIST ALL
""",
        "Registry creation and every listing filter path.",
    )
    emit(
        "04_func_conn_escalation",
        "functional",
        """ADD web1 8080 TCP ALLOW 260
CONN web1 4096 OK
CONN web1 4096 OK
CONN web1 102400 DENY
CONN web1 2048 DENY
CONN web1 0 OK
CONN web1 655360 DENY
LIST
TOP 1
STATS
""",
        "Deny scoring growth, benign decay and BLOCK escalation.",
    )
    emit(
        "05_func_undo_add_del",
        "functional",
        """ADD a1 1001 TCP ALLOW 50
ADD a2 1002 UDP BLOCK 700
UNDO
LIST
DEL a1
LIST
UNDO
LIST
UNDO
LIST
UNDO
""",
        "Undo replay for ADD and DEL including an empty journal.",
    )
    emit(
        "06_func_undo_conn",
        "functional",
        """ADD c1 2222 TCP ALLOW 300
CONN c1 5000 DENY
CONN c1 7000 DENY
TOP 3
UNDO
TOP 3
UNDO
TOP 3
CONN c1 1000000 DENY
STATS
""",
        "Undo restores counters and score after repeated connections.",
    )
    emit(
        "07_func_scan_filter",
        "functional",
        """ADD s1 20 TCP ALLOW 10
ADD s2 21 TCP BLOCK 500
ADD s3 22 UDP ALLOW 20
ADD s4 23 UDP BLOCK 900
ADD s5 24 TCP ALLOW 30
SCAN 20 23
SCAN 20 23 BLOCK
SCAN 21 21 ALLOW
SCAN 22 24 ALLOW
SCAN 25 30
SCAN 10 65535
""",
        "Inclusive range scans with optional action predicates.",
    )
    emit(
        "08_func_ranking_ties",
        "functional",
        """ADD t1 9001 TCP ALLOW 500
ADD t2 9002 TCP BLOCK 500
ADD t3 9003 UDP BLOCK 500
ADD t4 9004 UDP ALLOW 500
CONN t2 4096 DENY
CONN t3 8192 DENY
CONN t4 4096 DENY
TOP 6
TOP 2
TOP 0
LIST
""",
        "Multi-key ranking with denied and port tie-breakers.",
    )
    emit(
        "09_func_stats_median",
        "functional",
        """ADD m1 7001 TCP ALLOW 10
ADD m2 7002 TCP ALLOW 40
ADD m3 7003 UDP BLOCK 70
ADD m4 7004 UDP ALLOW 100
ADD m5 7005 TCP BLOCK 130
STATS
ADD m6 7006 UDP ALLOW 160
STATS
DEL m6
STATS
""",
        "Odd and even median plus outlier detection across updates.",
    )
    emit(
        "10_func_cross_command",
        "functional",
        """ADD x1 6001 TCP ALLOW 30
ADD x2 6002 UDP BLOCK 800
ADD x3 6003 TCP ALLOW 5
UPD x1 score 610
UPD x2 proto TCP
ADD x4 6002 TCP ALLOW 10
UPD x2 proto UDP
ADD x4 6002 TCP ALLOW 10
UPD x3 action BLOCK
TOP 3
LIST
STATS
DEL x2
UNDO
LIST
""",
        "Binding conflict, rebinding and cross-command state coherence.",
    )
    emit(
        "11_edge_empty",
        "boundary",
        "   \n\n\t\n  \n",
        "Whitespace-only stdin terminates cleanly with no output.",
    )
    emit(
        "12_edge_thresholds",
        "boundary",
        """ADD e1 1 TCP ALLOW 0
ADD e2 65535 UDP ALLOW 1000
ADD e3 1 UDP BLOCK 0
SCAN 1 1
SCAN 1 65535 BLOCK
CONN e1 0 DENY
CONN e1 1000000 DENY
CONN e2 512 DENY
CONN e2 511 DENY
STATS
""",
        "Exact port, score and byte boundaries plus score saturation.",
    )
    emit(
        "13_edge_zero_neg_extremes",
        "boundary",
        """ADD z1 80 TCP ALLOW -1
ADD z2 81 TCP ALLOW 1001
ADD z3 0 TCP ALLOW 5
ADD z4 65536 TCP ALLOW 5
CONN z1 -5 OK
CONN z2 1000001 DENY
CONN z3 999999999999999999999 DENY
TOP -1
TOP 65
SCAN 0 10
SCAN 65536 70000
SCAN 10 5
UPD z3 score -7
UPD z3 score 1001
STATS
ADD z5 1234 TCP ALLOW 0
ADD z6 1235 UDP BLOCK 0
CONN z5 0 OK
CONN z6 0 DENY
STATS
""",
        "Negative, zero and oversized integers on every numeric field.",
    )
    emit(
        "14_edge_single_and_ties",
        "boundary",
        """ADD only 4444 TCP BLOCK 250
LIST
STATS
TOP 1
CONN only 100 DENY
STATS
TOP 1
UNDO
STATS
""",
        "Single-record registry with repeated tie-breaking queries.",
    )
    emit(
        "15_cf_early_exits",
        "control_flow",
        """ADD a 5 TCP ALLOW 1
ADD b 6 TCP ALLOW 2
QUIT
ADD c 7 TCP ALLOW 3
STATS

  ADD q1 7 TCP ALLOW 4
quit
ADD q2 8 UDP ALLOW 5
""",
        "QUIT short-circuits the loop in both cases and after blanks.",
    )
    emit(
        "16_cf_loop_continue_break",
        "control_flow",
        """ADD g1 100 TCP ALLOW 1
ADD g2 101 TCP BLOCK 2
ADD g3 102 UDP ALLOW 3
ADD g4 103 UDP BLOCK 4
ADD g5 104 TCP ALLOW 5
SCAN 1 99
SCAN 100 100
SCAN 101 104 ALLOW
SCAN 101 104 BLOCK
SCAN 200 300
LIST ALLOW
LIST BLOCK
SCAN 102 102
TOP 5
""",
        "Range guards that skip records with continue-style filtering.",
    )
    emit(
        "17_err_syntax_args",
        "error_handling",
        """BOGUS
ADD
ADD a 1
ADD a 1 TCP ALLOW
ADD a 1 TCP NOPE 5
ADD a 1 SCTP ALLOW 5
ADD a 1x TCP ALLOW 5
ADD 9a 9000 TCP ALLOW 5
UPD
UPD a
UPD a score
UPD a bogus 5
UPD ghost score 5
DEL
DEL ghost
CONN a
CONN a 5
CONN a 5 MAYBE
CONN ghost 5 OK
LIST BAD
LIST ALLOW EXTRA
SCAN
SCAN 5
SCAN x 9
SCAN 5 x
SCAN 9 5
SCAN 5 9 BAD
TOP
TOP x
TOP 3 4
UNDO extra
STATS extra
""",
        "Syntax, arity, enum and unknown-command diagnostics only.",
    )
    emit(
        "18_err_domain_recovery",
        "error_handling",
        """ADD good1 1111 TCP ALLOW 100
ADD good1 1112 UDP ALLOW 50
CONN good1 100 OK
CONN ghost 100 OK
UPD ghost score 10
UPD good1 score abc
UPD good1 action NOPE
UPD good1 proto SCTP
DEL ghost
CONN good1 abc DENY
CONN good1 200 BAD
UPD good1 score 999999
ADD t2 1111 TCP ALLOW 20
LIST
STATS
TOP 2
UNDO
LIST
""",
        "Domain failures interleaved with valid recovering commands.",
    )
    emit(
        "21_func_capacity_full",
        "functional",
        capacity_case(),
        "Capacity ceiling of 64 records, ERR FULL and undo re-entry.",
    )
    emit(
        "19_stress_scale",
        "stress",
        stress_scale(),
        "560 mixed commands over 200 ports with full telemetry.",
    )
    emit(
        "20_stress_adversarial_churn",
        "stress",
        stress_churn(),
        "Interleaved add/update/delete/undo/scan churn over 240 steps.",
    )
    order = [
        "01_smoke_basic",
        "02_smoke_workflow",
        "03_func_add_list",
        "04_func_conn_escalation",
        "05_func_undo_add_del",
        "06_func_undo_conn",
        "07_func_scan_filter",
        "08_func_ranking_ties",
        "09_func_stats_median",
        "10_func_cross_command",
        "11_edge_empty",
        "12_edge_thresholds",
        "13_edge_zero_neg_extremes",
        "14_edge_single_and_ties",
        "15_cf_early_exits",
        "16_cf_loop_continue_break",
        "17_err_syntax_args",
        "18_err_domain_recovery",
        "19_stress_scale",
        "20_stress_adversarial_churn",
        "21_func_capacity_full",
    ]
    by_id = {item["id"]: item for item in RECORDS}
    ordered = [by_id[cid] for cid in order]
    manifest = {
        "schema_version": "2.0",
        "task_id": "p105_secureport",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ordered,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases written:", len(ordered))


if __name__ == "__main__":
    main()
