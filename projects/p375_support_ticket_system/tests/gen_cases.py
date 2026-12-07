"""Deterministic generator for the 20-case semantic preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
SEED = 2026
STATES = ["OPEN", "PENDING", "RESOLVED", "CLOSED"]
AGENTS = ["alice", "bob", "carol", "dave"]


def payload(lines):
    return "\n".join(lines) + "\n" if lines else ""


def smoke_basic():
    return [
        "CREATE T1 3 40 alice billing_refund",
        "CREATE T2 5 10 bob login_failure",
        "CREATE T3 2 120 carol password_reset",
        "QUERY ALL",
        "TOP 2",
        "STATS",
    ]


def smoke_workflow():
    return [
        "CREATE T1 2 15 alice password_reset",
        "UPDATE T1 4 55 PENDING",
        "ASSIGN T1 carol",
        "ESCALATE T1",
        "QUERY PENDING",
        "TOP 3",
        "UNDO",
        "QUERY PENDING",
        "STATS",
        "QUIT",
    ]


def func_create_query():
    lines = []
    for i in range(1, 7):
        lines.append("CREATE C%d %d %d %s topic_%d" % (i, 1 + i % 5, i * 33, AGENTS[i % 4], i))
    lines.append("UPDATE C2 4 90 PENDING")
    lines.append("UPDATE C3 2 12 RESOLVED")
    lines.append("UPDATE C5 5 70 CLOSED")
    lines.append("QUERY ALL")
    lines.append("QUERY OPEN")
    lines.append("QUERY OPEN alice")
    lines.append("QUERY PENDING")
    return lines


def func_update_status():
    lines = ["CREATE U1 1 5 alice new", "CREATE U2 2 25 bob new", "CREATE U3 3 65 carol new", "CREATE U4 4 125 dave new"]
    for i, state in enumerate(STATES, start=1):
        lines.append("UPDATE U%d %d %d %s" % (i, i, i * 45, state))
        lines.append("STATS")
    lines.append("QUERY CLOSED")
    lines.append("TOP 2")
    return lines


def func_assign_agents():
    lines = []
    for i in range(1, 6):
        lines.append("CREATE A%d %d %d %s inbox" % (i, 2 + i % 4, 10 * i, AGENTS[i % 4]))
    lines.append("ASSIGN A1 dave")
    lines.append("ASSIGN A3 alice")
    lines.append("ASSIGN A5 bob")
    lines.append("QUERY ALL")
    lines.append("QUERY ALL dave")
    lines.append("QUERY OPEN alice")
    lines.append("TOP 4")
    return lines


def func_escalate_cap():
    return [
        "CREATE E1 5 10 alice vip_outage",
        "ESCALATE E1",
        "ESCALATE E1",
        "ESCALATE E1",
        "CREATE E2 1 80 bob slow_page",
        "ESCALATE E2",
        "ESCALATE E2",
        "ESCALATE E2",
        "ESCALATE E2",
        "ESCALATE E2",
        "UPDATE E2 1 80 CLOSED",
        "ESCALATE E2",
        "QUERY ALL",
        "TOP 5",
        "UNDO",
        "QUERY CLOSED",
        "STATS",
    ]


def func_purge_batch():
    lines = []
    for i in range(1, 7):
        lines.append("CREATE P%d %d %d %s batch" % (i, 1 + i % 5, i * 20, AGENTS[i % 4]))
    lines.append("UPDATE P1 3 20 OPEN")
    lines.append("UPDATE P2 3 40 PENDING")
    lines.append("UPDATE P3 4 60 PENDING")
    lines.append("UPDATE P4 2 80 RESOLVED")
    lines.append("UPDATE P5 5 100 CLOSED")
    lines.append("PURGE PENDING")
    lines.append("QUERY ALL")
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("QUERY ALL")
    lines.append("STATS")
    return lines


def func_top_ranking():
    return [
        "CREATE K1 3 40 alice same_score",
        "CREATE K2 3 40 alice same_score",
        "CREATE K3 3 40 alice same_score",
        "CREATE K4 5 0 bob urgent",
        "CREATE K5 1 10000 carol stale",
        "TOP 3",
        "TOP 100",
        "TOP 0",
        "TOP 101",
        "TOP x",
        "STATS",
    ]


def func_stats_report():
    lines = []
    for i in range(1, 8):
        lines.append("CREATE R%d %d %d %s report" % (i, 1 + (i * 2) % 5, (i * 17) % 200, AGENTS[i % 4]))
    lines.append("UPDATE R1 2 33 PENDING")
    lines.append("UPDATE R2 4 51 RESOLVED")
    lines.append("UPDATE R3 5 77 CLOSED")
    lines.append("UPDATE R4 1 9 PENDING")
    lines.append("STATS")
    lines.append("PURGE RESOLVED")
    lines.append("STATS")
    return lines


def func_undo_chain():
    return [
        "CREATE H1 1 10 alice chain",
        "UPDATE H1 4 80 PENDING",
        "ASSIGN H1 bob",
        "ESCALATE H1",
        "CREATE H2 3 30 carol chain",
        "PURGE PENDING",
        "QUERY ALL",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "QUERY ALL",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
    ]


def edge_empty():
    return ["", "   ", "\t", "  \t  "]


def edge_thresholds():
    return [
        "CREATE Z1 1 0 alice zero_age",
        "CREATE Z2 1 19 alice below_bucket",
        "CREATE Z3 1 20 alice exact_bucket",
        "CREATE Z4 1 21 alice above_bucket",
        "CREATE Z5 5 1000000 bob max_age",
        "CREATE Z6 3 999999 carol large_age",
        "TOP 1",
        "TOP 100",
        "TOP 101",
        "QUERY ALL",
        "STATS",
    ]


def edge_zero_neg_extremes():
    return [
        "CREATE N1 1 0 alice min",
        "CREATE N2 5 1000000 bob max",
        "CREATE N3 1 -1 alice negative",
        "CREATE N4 0 10 alice low_priority",
        "CREATE N5 6 10 alice high_priority",
        "CREATE N6 3 1000001 alice over_age",
        "UPDATE N1 5 1000000 CLOSED",
        "UPDATE N1 0 0 CLOSED",
        "UPDATE N1 5 1000000 CLOSED",
        "QUERY ALL",
        "TOP 2",
        "STATS",
    ]


def edge_single_and_ties():
    return [
        "CREATE S1 2 10 alice only",
        "TOP 1",
        "QUERY ALL",
        "STATS",
        "CREATE S2 2 10 bob tie",
        "CREATE S0 2 10 carol tie",
        "TOP 2",
        "QUERY ALL",
        "ESCALATE S0",
        "TOP 3",
        "UNDO",
        "TOP 3",
    ]


def cf_early_exits():
    return [
        "BOGUS now",
        "CREATE F1 3 30 alice guarded",
        "ASSIGN F1 !bad",
        "CREATE F2 5 50 bob second",
        "ESCALATE F9",
        "QUERY ALL",
        "UNDO",
        "TOP 2",
        "QUIT",
        "CREATE LATE 1 1 alice ignored",
        "STATS",
        "QUERY ALL",
    ]


def cf_loop_continue_break():
    lines = []
    for i in range(1, 9):
        state = STATES[i % 4]
        lines.append("CREATE L%d %d %d %s loop" % (i, 1 + i % 5, i * 7, AGENTS[i % 4]))
        lines.append("UPDATE L%d %d %d %s" % (i, 1 + i % 5, i * 7, state))
    lines.append("PURGE PENDING")
    lines.append("QUERY ALL")
    for _ in range(10):
        lines.append("UNDO")
    lines.append("STATS")
    lines.append("QUERY ALL")
    return lines


def err_syntax_args():
    return [
        "create T1 3 10 alice",
        "CREATE",
        "CREATE T1",
        "CREATE T1 3",
        "CREATE T1 3 10",
        "UPDATE T1",
        "UPDATE T1 3 10 OPEN extra",
        "ASSIGN T1",
        "ASSIGN T1 bob extra",
        "ESCALATE",
        "ESCALATE T1 extra",
        "PURGE",
        "PURGE OPEN extra",
        "UNDO extra",
        "STATS extra",
        "QUERY",
        "QUERY OPEN alice extra",
        "TOP",
        "TOP 2 3",
        "CREATE T1 3 ten alice bad_int",
        "CREATE T1 3 10 alice trailing_words here",
    ]


def err_domain_recovery():
    return [
        "CREATE T1 3 10 alice ok",
        "CREATE T1 3 10 bob duplicate",
        "CREATE T2 3 10 alice",
        "CREATE T2 3x 10 alice",
        "CREATE T2 3 10 host!name",
        "UPDATE T9 3 10 OPEN",
        "UPDATE T1 3 10 UNKNOWN",
        "ASSIGN T1 bad agent",
        "ASSIGN T9 bob",
        "ESCALATE T9",
        "PURGE BROKEN",
        "UNDO",
        "CREATE T3 4 44 carol recover",
        "QUERY ALL",
        "TOP 2",
        "STATS",
    ]


def stress_scale():
    rng = random.Random(SEED)
    lines = []
    for i in range(480):
        tid = "S%03d" % i
        priority = 1 + (i * 7) % 5
        minutes = (i * 37) % 90000
        agent = AGENTS[i % 4]
        lines.append("CREATE %s %d %d %s queue_%d" % (tid, priority, minutes, agent, i % 9))
        if i % 11 == 0:
            lines.append("ESCALATE %s" % tid)
        if i % 17 == 0:
            state = STATES[(i // 17) % 4]
            lines.append("UPDATE %s %d %d %s" % (tid, 1 + i % 5, i % 500, state))
        if i % 29 == 0:
            lines.append("QUERY %s" % STATES[(i // 29) % 4])
        if i % 40 == 0:
            ranked = rng.randint(1, 8)
            lines.append("TOP %d" % ranked)
    lines.append("STATS")
    lines.append("PURGE CLOSED")
    lines.append("QUERY ALL")
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("STATS")
    return lines


def stress_churn():
    rng = random.Random(SEED + 1)
    lines = []
    for i in range(140):
        tid = "X%03d" % i
        state = STATES[i % 4]
        lines.append("CREATE %s %d %d %s churn" % (tid, 1 + i % 5, rng.randint(0, 5000), rng.choice(AGENTS)))
        if i % 4 == 0:
            lines.append("ESCALATE %s" % tid)
        if i % 6 == 0:
            lines.append("UPDATE %s %d %d %s" % (tid, rng.randint(1, 5), rng.randint(0, 9000), state))
        if i % 9 == 0:
            lines.append("PURGE %s" % STATES[(i // 9) % 4])
        if i % 5 == 0:
            lines.append("UNDO")
        if i % 12 == 0:
            lines.append("QUERY %s" % state)
        if i % 20 == 0:
            lines.append("TOP %d" % rng.randint(1, 10))
    lines.append("STATS")
    lines.append("TOP 20")
    lines.append("QUERY ALL")
    return lines


def case_defs():
    return [
        ("01_smoke_basic", "smoke", smoke_basic, "Create tickets then query, rank and report."),
        ("02_smoke_workflow", "smoke", smoke_workflow, "Full lifecycle create/update/assign/escalate with undo."),
        ("03_func_create_query", "functional", func_create_query, "Create six varied tickets and filter by state and agent."),
        ("04_func_update_status", "functional", func_update_status, "Update every status and report after each transition."),
        ("05_func_assign_agents", "functional", func_assign_agents, "Agent assignment plus agent-filtered listings."),
        ("06_func_escalate_cap", "functional", func_escalate_cap, "Escalation saturation and closed-ticket rejection."),
        ("07_func_purge_batch", "functional", func_purge_batch, "Batch purge of a state with undo restoration."),
        ("08_func_top_ranking", "functional", func_top_ranking, "Ranking ties, lexicographic order and k bounds."),
        ("09_func_stats_report", "functional", func_stats_report, "Aggregate counters, integer mean and median."),
        ("10_func_undo_chain", "functional", func_undo_chain, "Chained undo replays older snapshots correctly."),
        ("11_edge_empty", "boundary", edge_empty, "Whitespace-only input produces no output."),
        ("12_edge_thresholds", "boundary", edge_thresholds, "Score bucket boundaries at 19/20/21 and k limits."),
        ("13_edge_zero_neg_extremes", "boundary", edge_zero_neg_extremes, "Zero, negative and maximum numeric bounds."),
        ("14_edge_single_and_ties", "boundary", edge_single_and_ties, "Single ticket and equal-score tie breaking."),
        ("15_cf_early_exits", "control_flow", cf_early_exits, "Guard clauses, failed mutations and QUIT short circuit."),
        ("16_cf_loop_continue_break", "control_flow", cf_loop_continue_break, "Purge scanning plus undo stack drain loop."),
        ("17_err_syntax_args", "error_handling", err_syntax_args, "Unknown commands, arity, integer and option errors."),
        ("18_err_domain_recovery", "error_handling", err_domain_recovery, "Domain errors followed by valid recovery traffic."),
        ("19_stress_scale", "stress", stress_scale, "500+ deterministic creates with interleaved queries."),
        ("20_stress_adversarial_churn", "stress", stress_churn, "Churn of create/update/purge/undo/query batches."),
    ]


def main():
    os.makedirs(CASES, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p375_support_ticket_system",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for name, tag, builder, description in case_defs():
        in_file = "cases/%s.in" % name
        out_file = "cases/%s.out" % name
        with open(os.path.join(HERE, in_file), "w", encoding="utf-8") as handle:
            handle.write(payload(builder()))
        manifest["cases"].append({
            "id": name,
            "tag": tag,
            "in_file": in_file,
            "out_file": out_file,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
