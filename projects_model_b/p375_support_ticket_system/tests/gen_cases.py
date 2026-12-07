#!/usr/bin/env python3
"""Generate the deterministic Model-B support-ticket corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
MANIFEST = ROOT / "manifest.json"
RNG = random.Random(7777)
ENTRIES = []


def add(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    in_file = "cases/%s.in" % case_id
    (ROOT / in_file).write_text(text, encoding="utf-8")
    ENTRIES.append({
        "id": case_id, "tag": tag, "in_file": in_file,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", "Single ticket through inspect, filter, and leaderboard.",
    ["REGISTER id=T1 agent=alice priority=3 category=technical", "INSPECT id=T1",
     "FILTER", "LEADERBOARD", "EXIT"])

add("02_smoke_workflow", "smoke", "Full ticket lifecycle ending in a closed ticket.",
    ["REGISTER id=T2 agent=bob priority=5 category=billing", "UPDATE id=T2 status=WORKING",
     "UPDATE id=T2 agent=carol", "UPDATE id=T2 status=RESOLVED",
     "UPDATE id=T2 status=CLOSED", "INSPECT id=T2", "FILTER status=CLOSED",
     "LEADERBOARD"])

add("03_func_register_update", "functional", "Registration fields and mutable-field updates.",
    ["REGISTER id=A1 agent=ann priority=1 category=account",
     "REGISTER id=B2 agent=ben priority=4 category=feature",
     "REGISTER id=C3 agent=cid priority=5 category=other",
     "UPDATE id=A1 priority=2 agent=ann2", "UPDATE id=B2 category=technical",
     "UPDATE id=C3 status=WORKING", "INSPECT id=A1", "INSPECT id=B2", "FILTER sort=agent"])

add("04_func_escalation", "functional", "Automatic escalation at p5=3 and p4=4 update counts.",
    ["REGISTER id=P5 agent=ops priority=5 category=technical",
     "UPDATE id=P5 agent=one", "UPDATE id=P5 agent=two", "UPDATE id=P5 agent=three",
     "INSPECT id=P5", "REGISTER id=P4 agent=ops priority=4 category=account",
     "UPDATE id=P4 agent=a", "UPDATE id=P4 agent=b", "UPDATE id=P4 agent=c",
     "UPDATE id=P4 agent=d", "INSPECT id=P4", "REGISTER id=P3 agent=ops priority=3 category=other",
     "UPDATE id=P3 agent=a", "UPDATE id=P3 agent=b", "UPDATE id=P3 agent=c",
     "UPDATE id=P3 agent=d", "UPDATE id=P3 agent=e", "INSPECT id=P3"])

add("05_func_remove_rollback", "functional", "Remove follows by one- and multi-step restoration.",
    ["REGISTER id=R1 agent=rosa priority=2 category=billing",
     "UPDATE id=R1 status=WORKING", "REMOVE id=R1", "ROLLBACK",
     "INSPECT id=R1", "ROLLBACK steps=2", "FILTER", "ROLLBACK steps=50"])

add("06_func_rollback_chain", "functional", "A three-deep rollback chain across create/update/remove.",
    ["REGISTER id=D1 agent=dan priority=4 category=technical",
     "REGISTER id=D2 agent=dan priority=1 category=other",
     "UPDATE id=D1 status=WORKING", "UPDATE id=D2 status=ESCALATED",
     "REMOVE id=D1", "ROLLBACK steps=3", "INSPECT id=D1", "INSPECT id=D2", "FILTER sort=score"])

add("07_func_filter_predicates", "functional", "Every filter predicate alone and combined.",
    ["REGISTER id=F1 agent=amy priority=1 category=billing",
     "REGISTER id=F2 agent=amy priority=2 category=technical",
     "REGISTER id=F3 agent=zoe priority=2 category=technical",
     "UPDATE id=F1 status=WORKING", "UPDATE id=F2 status=RESOLVED",
     "FILTER status=WORKING", "FILTER agent=amy", "FILTER priority=2",
     "FILTER category=technical", "FILTER agent=amy status=RESOLVED priority=2 category=technical",
     "FILTER agent=none"])

add("08_func_filter_sort_limit", "functional", "All sort modes, limits, and deterministic ties.",
    ["REGISTER id=S1 agent=zed priority=2 category=technical",
     "REGISTER id=S2 agent=amy priority=2 category=billing",
     "REGISTER id=S3 agent=amy priority=5 category=other",
     "REGISTER id=S4 agent=bob priority=1 category=feature",
     "FILTER sort=id limit=2", "FILTER sort=agent limit=3", "FILTER sort=priority limit=2",
     "FILTER sort=score limit=2", "FILTER category=feature"])

add("09_func_leaderboard_ties", "functional", "Leaderboard ordering with a two-agent score tie.",
    ["REGISTER id=L1 agent=amy priority=2 category=billing",
     "REGISTER id=L2 agent=zed priority=2 category=billing",
     "REGISTER id=L3 agent=amy priority=1 category=technical",
     "REGISTER id=L4 agent=zed priority=1 category=technical",
     "REGISTER id=L5 agent=bob priority=5 category=technical",
     "UPDATE id=L5 status=RESOLVED", "LEADERBOARD limit=2", "LEADERBOARD", "LEADERBOARD limit=9"])

add("10_func_inspect_branches", "functional", "Inspect across nonterminal and terminal statuses.",
    ["REGISTER id=I1 agent=ivy priority=3 category=feature",
     "REGISTER id=I2 agent=ivy priority=4 category=billing",
     "REGISTER id=I3 agent=ivy priority=2 category=technical",
     "UPDATE id=I1 status=WORKING", "UPDATE id=I2 status=ESCALATED",
     "UPDATE id=I3 status=WORKING", "UPDATE id=I3 status=RESOLVED",
     "UPDATE id=I3 status=CLOSED", "INSPECT id=I1", "INSPECT id=I2",
     "INSPECT id=I3", "FILTER status=CLOSED"])

add("11_edge_empty", "boundary", "Empty and whitespace-only input exits cleanly.",
    ["", "   ", "\t", "", "EXIT"])

add("12_edge_thresholds", "boundary", "Exact escalation, priority, and limit boundaries.",
    ["REGISTER id=E4 agent=edge priority=4 category=other",
     "UPDATE id=E4 agent=a", "UPDATE id=E4 agent=b", "UPDATE id=E4 agent=c",
     "INSPECT id=E4", "UPDATE id=E4 agent=d", "INSPECT id=E4",
     "REGISTER id=E5 agent=edge priority=5 category=other",
     "UPDATE id=E5 agent=a", "UPDATE id=E5 agent=b", "INSPECT id=E5",
     "UPDATE id=E5 agent=c", "INSPECT id=E5", "FILTER priority=1",
     "FILTER priority=5 limit=1", "REGISTER id=E1 agent=edge priority=1 category=other",
     "INSPECT id=E1", "FILTER limit=50"])

add("13_edge_zero_neg_extremes", "boundary", "Invalid zero, negative, oversized, and case values.",
    ["REGISTER id=Z1 agent=z priority=0 category=other",
     "REGISTER id=Z2 agent=z priority=6 category=other",
     "REGISTER id=Z3 agent=z priority=-1 category=other",
     "REGISTER id=Z4 agent=z priority=9999999999 category=other",
     "REGISTER id=" + "X" * 13 + " agent=z priority=1 category=other",
     "REGISTER id=Z5 agent=z priority=1 category=Other",
     "REGISTER id=Z6 agent=z priority=2 category=technical",
     "UPDATE id=Z6 status=open", "ROLLBACK steps=0", "ROLLBACK steps=51",
     "INSPECT id=Z6", "FILTER limit=51", "EXIT"])

add("14_edge_single_and_ties", "boundary", "Single-ticket state plus equal-score sort ties.",
    ["REGISTER id=Q1 agent=solo priority=3 category=feature", "INSPECT id=Q1",
     "FILTER", "LEADERBOARD", "REGISTER id=Q2 agent=tie priority=3 category=feature",
     "REGISTER id=Q3 agent=tie2 priority=3 category=feature",
     "FILTER sort=score", "FILTER sort=priority", "LEADERBOARD limit=1"])

add("15_cf_early_exits", "control_flow", "EXIT stops the loop and ignores trailing input.",
    ["REGISTER id=X1 agent=x priority=1 category=other", "INSPECT id=X1", "EXIT",
     "REGISTER id=X2 agent=x priority=2 category=other", "INSPECT id=X1"])

add("16_cf_loop_continue_break", "control_flow", "Blank lines, unknown commands, and guard recovery.",
    ["", "REGISTER id=Y1 agent=y priority=2 category=billing", "   ",
     "NOTACOMMAND key=value", "REGISTER id=Y2 agent=y priority=4 category=technical",
     "", "UPDATE id=Y2 status=WORKING", "UPDATE id=Y2", "UPDATE id=Y2 priority=4",
     "FILTER agent=y", "QUIT", "REGISTER id=Y3 agent=y priority=1 category=other"])

add("17_err_syntax_args", "error_handling", "Syntax, argument, and command vocabulary errors.",
    ["REGISTER id=E1 agent=a priority=1", "REGISTER id=E2 id=E2 agent=a priority=2 category=other",
     "REGISTER id=E3 agent=a priority=x category=other", "UPDATE id=E3",
     "ROLLBACK steps=abc", "FILTER limit=0", "LEADERBOARD foo=1", "INSPECT",
     "REMOVE id=E3 extra=1", "BADCOMMAND id=E3", "EXIT"])

add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery operations.",
    ["UPDATE id=missing status=WORKING", "REMOVE id=missing", "ROLLBACK",
     "REGISTER id=U1 agent=uma priority=2 category=account",
     "REGISTER id=U1 agent=uma priority=2 category=account",
     "UPDATE id=U1 status=CLOSED", "UPDATE id=U1 status=WORKING",
     "UPDATE id=U1 status=WORKING", "UPDATE id=U1 status=RESOLVED",
     "UPDATE id=U1 status=CLOSED", "UPDATE id=U1 status=WORKING",
     "UPDATE id=U1 agent=uma2", "FILTER category=nope",
     "INSPECT id=U1", "ROLLBACK steps=3", "INSPECT id=U1", "REMOVE id=U1", "ROLLBACK"])

scale = []
for i in range(80):
    scale.append("REGISTER id=S%03d agent=agent%d priority=%d category=%s"
                 % (i, i % 12, 1 + i % 5, ("billing", "technical", "account", "feature", "other")[i % 5]))
for i in range(140):
    scale.append("UPDATE id=S%03d agent=agent%d priority=%d" % (i % 80, (i * 3) % 15, 1 + (i * 2) % 5))
for i in range(100):
    scale.append("FILTER sort=%s limit=%d" % (("id", "agent", "priority", "score")[i % 4], 1 + i % 12))
for i in range(60):
    scale.append("LEADERBOARD limit=%d" % (1 + i % 10))
for i in range(80):
    scale.append("INSPECT id=S%03d" % (i % 80))
for i in range(25):
    scale.append("REMOVE id=S%03d" % i)
for i in range(20):
    scale.append("ROLLBACK steps=1")
for i in range(100):
    scale.append("UPDATE id=S%03d status=WORKING" % (20 + (i % 60)))
scale.append("FILTER sort=score limit=9")
scale.append("LEADERBOARD limit=12")
scale.append("EXIT")
add("19_stress_scale", "stress", "Six-hundred-command deterministic mixed workload.", scale)

churn = []
for i in range(30):
    ticket = "C%03d" % i
    churn.append("REGISTER id=%s agent=churn%d priority=%d category=technical"
                 % (ticket, i % 6, 1 + i % 5))
    churn.append("UPDATE id=%s status=WORKING" % ticket)
    churn.append("FILTER agent=churn%d sort=priority" % (i % 6))
    churn.append("UPDATE id=%s priority=%d" % (ticket, 1 + (i * 3) % 5))
    churn.append("ROLLBACK steps=1")
    churn.append("REMOVE id=%s" % ticket)
    churn.append("ROLLBACK")
    churn.append("LEADERBOARD limit=3")
churn.append("FILTER")
churn.append("ROLLBACK steps=5")
churn.append("LEADERBOARD limit=50")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback/query churn.", churn)

MANIFEST.write_text(json.dumps({
    "schema_version": "2.0", "task_id": "p375_support_ticket_system",
    "default_timeout_ms": 2000, "float_tol": None, "cases": ENTRIES,
}, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(ENTRIES))
