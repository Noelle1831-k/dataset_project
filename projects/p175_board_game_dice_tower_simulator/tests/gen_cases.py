"""Deterministic generator for the dice-tower semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p175_board_game_dice_tower_simulator"


def header(seed=7, tiers=(3, 2, 1), players=((1, "ana"), (2, "bo"), (3, "cy"))):
    lines = ["INIT %d" % seed]
    for t in tiers:
        lines.append("TIER %d" % t)
    for pid, name in players:
        lines.append("ADD %d %s" % (pid, name))
    return lines


def play(pid, n):
    return ["ROLL %d" % pid for _ in range(n)]


def basic_smoke():
    lines = header(11, (4,), ((1, "ana"), (2, "bo")))
    lines += play(1, 2) + play(2, 1)
    lines += ["RANK", "STATS", "STATE", "QUIT"]
    return lines


def workflow_smoke():
    lines = header(101, (2, 5), ((10, "rex"), (20, "mimi"), (30, "zoe")))
    lines += play(10, 3) + play(20, 2) + ["STEP 10 4", "STEP 20 2"]
    lines += ["QUERY 10", "UNDO", "QUERY 10", "RANK 2", "STATS", "QUIT"]
    return lines


def func_tiers():
    lines = ["INIT 42"]
    for value in range(1, 10):
        lines.append("TIER %d" % value)
    lines += ["ADD 5 tia", "ROLL 5", "STATE", "TIER 9", "STATE"]
    lines += ["STATS", "QUIT"]
    return lines


def func_roll_sequence():
    lines = header(2026, (1, 1, 1, 1), ((7, "qi"), (8, "wu")))
    for i in range(12):
        lines.append("ROLL %d" % (7 if i % 3 else 8))
    lines += ["QUERY 7", "QUERY 8", "STATE", "QUIT"]
    return lines


def func_step_economy():
    lines = header(31, (3, 4, 5), ((1, "a"), (2, "b")))
    lines += play(1, 8) + play(2, 4)
    lines += ["STEP 1 10", "STEP 1 100", "STEP 2 1", "STEP 2 6", "QUERY 1", "QUERY 2"]
    lines += ["STATS", "RANK", "QUIT"]
    return lines


def func_undo_chain():
    lines = header(9, (2,), ((1, "a"), (2, "b")))
    lines += ["ROLL 1", "ROLL 1", "STEP 1 1", "TIER 6", "ROLL 1"]
    lines += ["UNDO", "STATE", "UNDO", "STATE", "UNDO", "QUERY 1"]
    lines += ["UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "STATS", "QUIT"]
    return lines


def func_rank_ties():
    lines = ["INIT 77"]
    for value in (2, 2):
        lines.append("TIER %d" % value)
    for pid, name in ((4, "d"), (2, "b"), (9, "i"), (1, "a")):
        lines.append("ADD %d %s" % (pid, name))
    for pid in (4, 2, 9, 1):
        lines.append("ROLL %d" % pid)
        lines.append("ROLL %d" % pid)
    lines += ["RANK", "RANK 2", "RANK 4", "RANK 9", "QUERY 9", "STATS", "QUIT"]
    return lines


def func_rank_topk():
    lines = header(555, (1, 2, 3), tuple((i, "p%d" % i) for i in range(1, 7)))
    for pid in (3, 3, 3, 1, 1, 5, 6, 2):
        lines.append("ROLL %d" % pid)
    for k in (1, 2, 3, 5, 6):
        lines.append("RANK %d" % k)
    lines += ["RANK", "QUIT"]
    return lines


def func_stats_aggregate():
    lines = ["INIT 314"]
    lines.append("TIER 4")
    for pid in range(1, 9):
        lines.append("ADD %d n%d" % (pid, pid))
    for pid in range(1, 9):
        for _ in range(pid):
            lines.append("ROLL %d" % pid)
    lines += ["STATS", "STATE", "RANK 3", "QUIT"]
    return lines


def func_cross_state():
    lines = header(808, (5, 5), ((100, "hub"), (200, "spoke")))
    lines += ["ROLL 100", "ROLL 200", "STEP 100 2", "UNDO", "ROLL 200"]
    lines += ["TIER 1", "ROLL 200", "UNDO", "UNDO", "STATE", "QUERY 200", "STATS"]
    lines += ["INIT 909", "ADD 100 hub", "TIER 2", "ROLL 100", "QUERY 100", "QUIT"]
    return lines


def edge_empty():
    return ["", "   ", "\t\t", "  \t  ", ""]


def edge_thresholds():
    lines = ["INIT 1", "INIT 2147483647", "INIT 0", "INIT 2147483648", "INIT -5"]
    lines += ["TIER 0", "TIER 1", "TIER 9", "TIER 10", "TIER -1", "STATE"]
    lines += ["ADD 1 t", "ROLL 1", "STEP 1 0", "STEP 1 1000", "STEP 1 1001"]
    lines += ["STEP 1 1", "STEP 1 100", "QUERY 1", "STATS", "QUIT"]
    return lines


def edge_zero_neg():
    lines = ["INIT 5", "TIER 3"]
    lines += ["ADD 0 z", "ADD -1 neg", "ADD 1 -bad", "ADD 1 ok", "ADD 1 dup"]
    lines += ["ADD 99999 big", "QUERY -1", "QUERY 0", "QUERY 99999", "QUERY 1"]
    lines += ["ROLL -1", "ROLL 1", "STEP 1 -5", "STATE", "STATS", "QUIT"]
    return lines


def edge_single_and_ties():
    lines = ["INIT 333", "TIER 1", "ADD 8 solo", "ROLL 8", "ROLL 8", "RANK", "STATS"]
    lines += ["UNDO", "UNDO", "RANK", "STATS", "STATE", "QUIT"]
    return lines


def cf_early_exits():
    lines = ["QUERY 1", "STATS", "STATE", "RANK"]
    lines += header(4, (2,), ((1, "a"),))
    lines += ["ROLL 1", "BOGUS 1", "", "roll 1", "RaNk 1", "QUIT", "ROLL 1", "STATS"]
    return lines


def cf_loop_continue_break():
    random.seed(2026)
    lines = ["INIT 61"]
    for step in range(30):
        if step % 4 == 0:
            lines.append("TIER %d" % ((step % 9) + 1))
        if step % 3 == 0:
            lines.append("ADD %d w%d" % (step + 1, step))
        if step % 5 == 1:
            lines.append("")
        lines.append("ROLL %d" % ((step % 10) + 1))
    lines += ["RANK", "STATS", "QUIT"]
    return lines


def err_syntax():
    lines = ["INIT 2", "TIER", "TIER 1 2", "TIER x", "ADD", "ADD 1", "ADD a b"]
    lines += ["ADD 1 fine", "ADD 2 x y", "ROLL", "ROLL 1 2", "STEP 1"]
    lines += ["QUERY", "RANK 1 2", "STATS 1", "STATE 1", "UNDO 1", "NOPE"]
    lines += ["ROLL 1", "STATS", "QUIT"]
    return lines


def err_domain_recovery():
    lines = ["INIT 8", "STEP 1 1", "UNDO", "QUERY 1", "RANK 1"]
    lines += ["ADD 1 a", "ADD 1 a", "STEP 1 1", "STEP 1 100", "ROLL 1"]
    lines += ["UNDO", "UNDO", "UNDO", "STATE"]
    lines += ["ADD 2 b", "TIER 2", "STEP 2 1", "STEP 2 100", "STATS", "QUIT"]
    return lines


def stress_scale():
    rng = random.Random(2026)
    lines = ["INIT 4242"]
    for value in (1, 2, 3, 4, 5, 6, 7, 8):
        lines.append("TIER %d" % value)
    for pid in range(1, 21):
        lines.append("ADD %d pl%d" % (pid, pid))
    cmds = 0
    while cmds < 560:
        pid = rng.randint(1, 20)
        pick = rng.randint(0, 9)
        if pick < 6:
            lines.append("ROLL %d" % pid)
        elif pick < 7:
            lines.append("STEP %d %d" % (pid, rng.randint(1, 40)))
        elif pick < 8:
            lines.append("QUERY %d" % pid)
        elif pick < 9:
            lines.append("RANK %d" % rng.randint(1, 8))
        else:
            lines.append("UNDO")
        cmds += 1
    lines += ["RANK", "STATS", "STATE", "QUIT"]
    return lines


def stress_churn():
    rng = random.Random(2027)
    lines = ["INIT 606"]
    for pid in range(1, 13):
        lines.append("ADD %d c%d" % (pid, pid))
    for tier in (1, 1, 2, 3, 5, 8):
        lines.append("TIER %d" % tier)
    cmds = 0
    while cmds < 520:
        action = rng.randint(0, 11)
        pid = rng.randint(1, 14)
        if action < 3:
            lines.append("ROLL %d" % pid)
        elif action < 5:
            lines.append("STEP %d %d" % (pid, rng.randint(1, 24)))
        elif action < 7:
            lines.append("UNDO")
        elif action < 8:
            lines.append("ADD %d x%d" % (pid, pid))
        elif action < 9:
            lines.append("QUERY %d" % pid)
        elif action < 10:
            lines.append("RANK %d" % rng.randint(1, 6))
        elif action < 11:
            lines.append("STATS")
        else:
            lines.append("STATE")
        cmds += 1
    lines += ["RANK", "STATS", "QUIT"]
    return lines


def func_rank_wide():
    lines = ["INIT 1234", "TIER 2", "TIER 4", "TIER 6"]
    for pid in range(20, 0, -2):
        lines.append("ADD %d wide%d" % (pid, pid))
    for pid in range(2, 21, 2):
        for _ in range(pid // 2):
            lines.append("ROLL %d" % pid)
    lines += ["RANK", "RANK 7", "STATS", "STATE", "QUIT"]
    return lines


def func_reinit():
    lines = header(2020, (2, 2, 2), ((1, "old"), (2, "older")))
    lines += play(1, 4) + ["STEP 1 2", "STATE", "UNDO", "RANK"]
    lines += ["INIT 11", "STATE", "ADD 1 fresh", "ROLL 1", "QUERY 1", "STATS", "QUIT"]
    return lines


CASES = [
    ("01_smoke_basic", "smoke", basic_smoke, "init, tiers, rolls, rank and stats"),
    ("02_smoke_workflow", "smoke", workflow_smoke, "add/roll/step/query/undo/rank chain"),
    ("03_func_tiers", "functional", func_tiers, "tier append sweep and capacity"),
    ("04_func_roll_sequence", "functional", func_roll_sequence, "cross-player LCG roll parity"),
    ("05_func_step_economy", "functional", func_step_economy, "token accrual and STEP spend"),
    ("06_func_undo_chain", "functional", func_undo_chain, "deep undo replay of snapshots"),
    ("07_func_rank_ties", "functional", func_rank_ties, "tie-break by rolls then id"),
    ("08_func_rank_topk", "functional", func_rank_topk, "top-k windows and k beyond size"),
    ("09_func_stats_aggregate", "functional", func_stats_aggregate, "totals, extremes, mean, median"),
    ("10_func_cross_state", "functional", func_cross_state, "interleaved state and reinit reset"),
    ("11_edge_empty", "boundary", edge_empty, "empty and whitespace-only stdin"),
    ("12_edge_thresholds", "boundary", edge_thresholds, "exact range boundaries for seed/tier/step"),
    ("13_edge_zero_neg", "boundary", edge_zero_neg, "zero, negative and extreme ids"),
    ("14_edge_single_and_ties", "boundary", edge_single_and_ties, "one player repeated undo"),
    ("15_cf_early_exits", "control_flow", cf_early_exits, "guards before init, early QUIT"),
    ("16_cf_loop_continue_break", "control_flow", cf_loop_continue_break, "blank line skips, capped loops"),
    ("17_err_syntax", "error_handling", err_syntax, "arity/type errors followed by recovery"),
    ("18_err_domain_recovery", "error_handling", err_domain_recovery, "domain errors then valid recovery"),
    ("19_stress_scale", "stress", stress_scale, "560 deterministic mixed commands"),
    ("20_stress_churn", "stress", stress_churn, "520 interleaved churn commands"),
    ("21_func_rank_wide", "functional", func_rank_wide, "wide leaderboard ordering and top-7 window"),
    ("22_func_state_reinit", "functional", func_reinit, "history reset across INIT boundary"),
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = []
    for ident, tag, builder, desc in CASES:
        lines = builder()
        body = "\n".join(lines)
        if body:
            body += "\n"
        else:
            body = "\n".join(lines)
        path = os.path.join(CASES_DIR, ident + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(body)
        cases.append({
            "id": ident,
            "tag": tag,
            "in_file": "cases/%s.in" % ident,
            "out_file": "cases/%s.out" % ident,
            "expected_exit_code": 0,
            "timeout_ms": 4000 if tag == "stress" else 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(cases))


if __name__ == "__main__":
    main()
