"""Deterministic generator for the Strategic Conquest semantic test suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
TASK_ID = "p036_strategic_conquest"
ENTRIES = []


def add(case_id, tag, lines, description):
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_basic():
    add("01_smoke_basic", "smoke", [
        "INIT 4",
        "STATS",
        "QUERY MAP",
        "RANK",
        "QUIT",
    ], "Initialise a four-territory map and dump stats, map and ranking.")


def smoke_workflow():
    add("02_smoke_workflow", "smoke", [
        "INIT 8",
        "CLAIM Red 1 6",
        "CLAIM Red 2 4",
        "CLAIM Blue 3 5",
        "MOVE Red 1 2 3",
        "TICK 2",
        "QUERY EMPIRE Red",
        "QUERY EMPIRE Blue",
        "RANK",
        "QUIT",
    ], "Two-empire claim, reinforce, tick and report workflow.")


def func_claim_gold():
    add("03_func_claim_gold", "functional", [
        "INIT 10",
        "CLAIM Red 1 9",
        "CLAIM Red 2 9",
        "CLAIM Red 3 9",
        "QUERY EMPIRE Red",
        "TICK 3",
        "QUERY EMPIRE Red",
        "CLAIM Blue 4 12",
        "CLAIM Blue 5 99",
        "QUERY EMPIRE Blue",
    ], "Claim costs consume gold, ticks restore income, overpriced claims fail.")


def func_move_modes():
    add("04_func_move_occupy_reinforce", "functional", [
        "INIT 7",
        "CLAIM Red 1 8",
        "MOVE Red 1 2 3",
        "QUERY TERR 2",
        "MOVE Red 1 2 2",
        "QUERY TERR 2",
        "QUERY EMPIRE Red",
        "MOVE Red 2 1 1",
        "QUERY EMPIRE Red",
    ], "Neutral occupation, same-owner reinforcement and reverse movement.")


def func_combat():
    add("05_func_combat_win_lose", "functional", [
        "INIT 6",
        "CLAIM Red 1 10",
        "CLAIM Blue 2 4",
        "MOVE Red 1 2 6",
        "QUERY TERR 2",
        "QUERY EMPIRE Red",
        "QUERY EMPIRE Blue",
        "CLAIM Blue 3 6",
        "MOVE Blue 3 2 1",
        "QUERY TERR 2",
        "RANK",
        "STATS",
    ], "Combat resolution for attacker win and defender repulse.")


def func_tick_growth():
    add("06_func_tick_income_growth", "functional", [
        "INIT 6",
        "CLAIM Red 1 3",
        "CLAIM Red 4 3",
        "QUERY EMPIRE Red",
        "TICK 1",
        "QUERY EMPIRE Red",
        "TICK 5",
        "QUERY EMPIRE Red",
        "STATS",
        "QUERY TERR 1",
    ], "Incremental tick income and garrison growth accumulate correctly.")


def func_undo_replay():
    add("07_func_undo_replay", "functional", [
        "INIT 9",
        "CLAIM Red 1 7",
        "MOVE Red 1 2 2",
        "TICK 4",
        "QUERY EMPIRE Red",
        "UNDO 2",
        "QUERY EMPIRE Red",
        "UNDO 3",
        "QUERY EMPIRE Red",
        "STATS",
        "UNDO 1",
        "RANK",
    ], "Undo replays claims, moves and individual tick steps.")


def func_query_views():
    add("08_func_query_map_terr", "functional", [
        "INIT 12",
        "CLAIM Green 8 6",
        "CLAIM Green 9 4",
        "QUERY MAP",
        "QUERY TERR 8",
        "QUERY TERR 9",
        "QUERY TERR 31",
        "QUERY EMPIRE Green",
        "QUERY EMPIRE Nobody",
    ], "Map, territory and empire views plus missing-empire diagnostics.")


def func_rank_tiebreak():
    add("09_func_rank_tiebreak", "functional", [
        "INIT 10",
        "CLAIM Delta 1 6",
        "CLAIM Alpha 2 6",
        "CLAIM Echo 3 6",
        "CLAIM Bravo 4 1",
        "MOVE Alpha 2 1 2",
        "TICK 2",
        "RANK",
        "QUERY EMPIRE Alpha",
        "STATS",
    ], "Ranking orders by territory, troop, gold and finally name.")


def func_stats_median():
    add("10_func_stats_median_hist", "functional", [
        "INIT 12",
        "STATS",
        "CLAIM Red 1 5",
        "CLAIM Red 8 5",
        "TICK 2",
        "STATS",
        "QUERY MAP",
        "UNDO 2",
        "STATS",
    ], "Integer mean, lower median, extremes and terrain histogram stability.")


def edge_empty():
    add("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        "",
    ], "Whitespace-only stdin must terminate cleanly with no output.")


def edge_thresholds():
    add("12_edge_thresholds", "boundary", [
        "INIT 1",
        "STATS",
        "QUERY TERR 1",
        "CLAIM A 1 1",
        "CLAIM B 1 1",
        "MOVE A 1 1 1",
        "TICK 500",
        "STATS",
        "UNDO 500",
        "STATS",
        "TICK 501",
        "INIT 200",
        "STATS",
        "QUERY TERR 200",
        "UNDO 1",
    ], "Exact boundary sweeps for size 1, size 200, tick 500 and undo depth.")


def edge_extremes():
    add("13_edge_zero_neg_extremes", "boundary", [
        "INIT 0",
        "INIT -3",
        "INIT 3",
        "CLAIM A 0 5",
        "CLAIM A 1 0",
        "CLAIM A 1 -2",
        "CLAIM A 1 +5",
        "CLAIM A 999999999 5",
        "CLAIM A x 5",
        "MOVE A 1 2 0",
        "MOVE A 1 2 -1",
        "TICK -1",
        "UNDO 0",
        "STATS",
    ], "Zero, negative, signed and oversized numeric arguments.")


def edge_single_ties():
    add("14_edge_single_and_ties", "boundary", [
        "INIT 1",
        "STATS",
        "QUERY TERR 1",
        "CLAIM Zeta 1 3",
        "CLAIM Alpha 1 3",
        "INIT 9",
        "CLAIM Bob 1 4",
        "CLAIM Amy 3 4",
        "CLAIM Cid 5 4",
        "RANK",
        "QUERY EMPIRE Amy",
        "UNDO 1",
        "RANK",
    ], "Single-territory map without neighbours and three-way rank ties.")


def control_early():
    add("15_cf_early_exits", "control_flow", [
        "STATS",
        "QUERY MAP",
        "RANK",
        "UNDO 1",
        "TICK 1",
        "CLAIM A 1 1",
        "MOVE A 1 1 1",
        "INIT 6",
        "CLAIM Red 1 4",
        "QUIT",
        "INIT 4",
        "STATS",
    ], "Guard clauses before INIT and early exit at QUIT.")


def control_loops():
    add("16_cf_loop_continue_break", "control_flow", [
        "INIT 12",
        "CLAIM A 1 5",
        "CLAIM A 3 4",
        "CLAIM B 2 6",
        "CLAIM B 4 3",
        "MOVE A 1 2 3",
        "TICK 10",
        "QUERY EMPIRE A",
        "UNDO 3",
        "QUERY EMPIRE A",
        "TICK 60",
        "STATS",
        "UNDO 60",
        "STATS",
        "RANK",
        "QUERY MAP",
    ], "Long tick loops, capped growth, deep undo drains and loop breaks.")


def err_syntax():
    add("17_err_syntax_args", "error_handling", [
        "INIT",
        "INIT 4 5",
        "INIT abc",
        "CLAIM",
        "CLAIM A",
        "CLAIM A 1",
        "CLAIM A one two",
        "CLAIM A! 2 3",
        "MOVE A 1 2",
        "MOVE A 1 2 3 4",
        "TICK",
        "TICK 1 2",
        "UNDO",
        "UNDO 1 2",
        "QUERY",
        "QUERY EMPIRE",
        "QUERY KINGDOM A",
        "QUERY TERR x",
        "RANK 2",
        "STATS 2",
        "WALTZ",
        "INIT 4",
        "STATS",
    ], "Malformed arity, unknown commands and non-numeric arguments.")


def err_recovery():
    add("18_err_domain_recovery", "error_handling", [
        "INIT 10",
        "CLAIM Red 1 5",
        "CLAIM Red 2 3",
        "CLAIM Red 7 4",
        "CLAIM Blue 2 3",
        "CLAIM Red 8 4",
        "MOVE Red 2 1 2",
        "MOVE Red 1 2 99",
        "MOVE Red 1 3 2",
        "MOVE Red 7 8 2",
        "MOVE Blue 2 1 2",
        "CLAIM Blue 3 99",
        "TICK 2",
        "QUERY TERR 7",
        "CLAIM Red 3 4",
        "MOVE Red 3 2 4",
        "QUERY EMPIRE Red",
        "STATS",
        "RANK",
    ], "Domain errors (owned, water, troops, adjacency, empire, gold) then recovery.")


def build_stress_scale():
    rng = random.Random(2026)
    lines = ["INIT 60"]
    empires = ["Red", "Blue", "Green", "Gold"]
    for _ in range(560):
        roll = rng.randint(0, 99)
        emp = empires[rng.randint(0, 3)]
        tid = rng.randint(1, 60)
        if roll < 28:
            lines.append("CLAIM %s %d %d" % (emp, tid, rng.randint(1, 18)))
        elif roll < 55:
            lines.append("MOVE %s %d %d %d" % (emp, tid, rng.randint(1, 60), rng.randint(1, 5)))
        elif roll < 70:
            lines.append("TICK %d" % rng.randint(1, 3))
        elif roll < 78:
            lines.append("UNDO %d" % rng.randint(1, 5))
        elif roll < 86:
            lines.append("QUERY EMPIRE %s" % emp)
        elif roll < 92:
            lines.append("QUERY TERR %d" % tid)
        elif roll < 97:
            lines.append("STATS")
        else:
            lines.append("RANK")
    lines.append("QUIT")
    add("19_stress_scale", "stress", lines,
        "560 deterministic mixed commands over sixty territories.")


def build_stress_churn():
    rng = random.Random(4040)
    lines = ["INIT 24"]
    empires = ["Alpha", "Beta", "Gamma"]
    for step in range(420):
        pick = step % 6
        emp = empires[step % 3]
        tid = (step * 7) % 24 + 1
        if pick == 0:
            lines.append("CLAIM %s %d %d" % (emp, tid, 2 + step % 9))
        elif pick == 1:
            lines.append("MOVE %s %d %d %d" % (emp, tid, (tid + 3) % 24 + 1, 1 + step % 4))
        elif pick == 2:
            lines.append("TICK 1")
        elif pick == 3:
            lines.append("UNDO 1")
        elif pick == 4:
            lines.append("QUERY EMPIRE %s" % emp)
        else:
            lines.append("QUERY TERR %d" % tid)
        if rng.randint(0, 19) == 0:
            lines.append("STATS")
        if rng.randint(0, 29) == 0:
            lines.append("RANK")
    lines.append("QUIT")
    add("20_stress_adversarial_churn", "stress", lines,
        "Interleaved claim/move/tick/undo/query churn with periodic aggregates.")


def func_water_caps():
    add("21_func_water_and_caps", "functional", [
        "INIT 12",
        "QUERY TERR 8",
        "CLAIM Red 8 4",
        "CLAIM Red 7 6",
        "MOVE Red 7 8 2",
        "CLAIM Red 1 9",
        "MOVE Red 1 2 9",
        "TICK 400",
        "QUERY TERR 7",
        "QUERY TERR 2",
        "STATS",
        "UNDO 2",
        "STATS",
    ], "Water tiles reject claims and moves, growth caps at 999.")


def err_no_init():
    add("22_err_missing_init", "functional", [
        "CLAIM Red 1 3",
        "MOVE Red 1 2 1",
        "TICK 2",
        "UNDO 1",
        "QUERY EMPIRE Red",
        "QUERY TERR 1",
        "STATS",
        "RANK",
        "INIT 5",
        "CLAIM Red 1 4",
        "MOVE Red 1 2 1",
        "TICK 1",
        "UNDO 3",
        "STATS",
        "QUIT",
    ], "Every stateful command is rejected before INIT and recovers afterwards.")


def main():
    os.makedirs(CASES, exist_ok=True)
    smoke_basic()
    smoke_workflow()
    func_claim_gold()
    func_move_modes()
    func_combat()
    func_tick_growth()
    func_undo_replay()
    func_query_views()
    func_rank_tiebreak()
    func_stats_median()
    edge_empty()
    edge_thresholds()
    edge_extremes()
    edge_single_ties()
    control_early()
    control_loops()
    err_syntax()
    err_recovery()
    build_stress_scale()
    build_stress_churn()
    func_water_caps()
    err_no_init()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(ENTRIES))


if __name__ == "__main__":
    main()
