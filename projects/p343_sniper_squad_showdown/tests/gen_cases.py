"""Deterministic generator for the Sniper Squad Showdown case suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK = "p343_sniper_squad_showdown"

CASES_LIST = []


def add(cid, tag, description, lines):
    """Register one case and write its stdin file."""
    body = "\n".join(lines)
    if body:
        body += "\n"
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    CASES_LIST.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_cases():
    add("01_smoke_basic", "smoke", "init, recruit, target, plan, step and stats", [
        "INIT OPAL 2 50",
        "RECRUIT HAWK 60 AWM 100 100",
        "TARGET VX1 400 500 3000 10",
        "PLAN HAWK VX1 STEALTH",
        "STEP 8",
        "QUERY STATS",
        "QUERY RANK 3",
        "QUERY STATE",
    ])
    add("02_smoke_workflow", "smoke", "two snipers, two targets, mixed approaches", [
        "INIT EMBER 1 30",
        "RECRUIT KITE 80 M24 0 0",
        "RECRUIT LYNX 55 SR25 500 500",
        "TARGET T_A 200 200 4000 0",
        "TARGET T_B 900 900 2500 30",
        "PLAN KITE T_A ASSAULT",
        "PLAN LYNX T_B STEALTH",
        "STEP 12",
        "QUERY SNIPERS",
        "QUERY TARGETS",
        "QUERY STATS",
    ])


def functional_cases():
    add("03_func_recruit_target", "functional", "recruit variants and duplicate rejection", [
        "INIT NIGHTFALL 3 60",
        "RECRUIT ALPHA 100 AWM 0 0",
        "RECRUIT BRAVO 1 M24 999 999",
        "RECRUIT CHARLIE 33 SR25 250 750",
        "RECRUIT ALPHA 50 M24 10 10",
        "TARGET GOLD 10 10 10000 0",
        "TARGET SILVER 500 500 1 100",
        "TARGET GOLD 20 20 5000 5",
        "QUERY SNIPERS",
        "QUERY TARGETS",
        "QUERY STATE",
    ])
    add("04_func_plan_prep", "functional", "prep ticks across rifles, approaches and distance", [
        "INIT GRIDLOCK 2 80",
        "RECRUIT A1 50 M24 0 0",
        "RECRUIT A2 50 AWM 0 0",
        "RECRUIT A3 50 SR25 0 0",
        "TARGET NEAR 10 10 1000 0",
        "TARGET FAR 900 900 1000 0",
        "TARGET MID 400 400 1000 0",
        "PLAN A1 NEAR STEALTH",
        "PLAN A2 MID ASSAULT",
        "PLAN A3 FAR STEALTH",
        "QUERY SNIPERS",
        "PLAN A1 NEAR ASSAULT",
        "QUERY SNIPERS",
        "QUERY STATE",
    ])
    add("05_func_step_hit", "functional", "guaranteed hits, stealth bonus and fast prep bonus", [
        "INIT OVERWATCH 1 40",
        "RECRUIT ACE 95 AWM 300 300",
        "TARGET CORE 320 330 8000 0",
        "TARGET RELAY 700 700 4000 0",
        "PLAN ACE CORE STEALTH",
        "STEP 3",
        "PLAN ACE RELAY ASSAULT",
        "STEP 5",
        "QUERY SNIPERS",
        "QUERY STATS",
    ])
    add("06_func_step_miss_alert", "functional", "assault misses raise alert and compromise the mission", [
        "INIT BLACKOUT 5 60",
        "RECRUIT ROOK 5 M24 0 0",
        "TARGET DECOY 999 999 100 100",
        "PLAN ROOK DECOY ASSAULT",
        "STEP 12",
        "STEP 12",
        "QUERY STATE",
        "QUERY STATS",
    ])
    add("07_func_undo_rollback", "functional", "snapshot stack unwinds recruit, plan and step", [
        "INIT REWIND 2 50",
        "RECRUIT S1 70 AWM 100 100",
        "TARGET G1 150 150 2000 0",
        "PLAN S1 G1 STEALTH",
        "STEP 4",
        "QUERY STATE",
        "QUERY SNIPERS",
        "UNDO 1",
        "QUERY STATE",
        "UNDO 2",
        "QUERY STATE",
        "UNDO 1",
        "QUERY STATE",
        "QUERY STATS",
    ])
    add("08_func_query_rank_ties", "functional", "ranking tie break on kills then identifier", [
        "INIT TIERLIST 2 40",
        "RECRUIT ZULU 60 AWM 0 0",
        "RECRUIT BETA 60 AWM 0 0",
        "RECRUIT MIKE 60 AWM 0 0",
        "TARGET P1 20 20 1000 0",
        "TARGET P2 20 20 1000 0",
        "PLAN ZULU P1 STEALTH",
        "PLAN BETA P2 STEALTH",
        "STEP 6",
        "QUERY RANK 5",
        "QUERY RANK 2",
        "QUERY RANK 0",
    ])
    add("09_func_stats_aggregate", "functional", "mean, median and best over eliminated values", [
        "INIT LEDGER 1 80",
        "RECRUIT Q1 100 AWM 0 0",
        "RECRUIT Q2 100 AWM 0 0",
        "TARGET V1 10 10 1000 0",
        "TARGET V2 10 10 2000 0",
        "TARGET V3 10 10 5001 0",
        "TARGET V4 10 10 7777 0",
        "PLAN Q1 V1 STEALTH",
        "PLAN Q2 V2 STEALTH",
        "STEP 6",
        "QUERY STATS",
        "PLAN Q1 V3 STEALTH",
        "STEP 5",
        "QUERY STATS",
        "QUERY STATE",
    ])
    add("10_func_find_filter", "functional", "skill floor filtering with descending order", [
        "INIT SIEVE 2 40",
        "RECRUIT F1 12 M24 0 0",
        "RECRUIT F2 61 SR25 0 0",
        "RECRUIT F3 60 AWM 0 0",
        "RECRUIT F4 100 M24 0 0",
        "QUERY FIND 60",
        "QUERY FIND 0",
        "QUERY FIND 100",
        "QUERY FIND 101",
        "QUERY TARGETS",
    ])
    add("22_func_timeout", "functional", "tick limit expires and live targets escape", [
        "INIT CURFEW 3 5",
        "RECRUIT SLOW 20 SR25 0 0",
        "TARGET LATE 900 900 6000 80",
        "PLAN SLOW LATE STEALTH",
        "STEP 3",
        "QUERY STATE",
        "STEP 9",
        "QUERY STATE",
        "QUERY TARGETS",
        "STEP 1",
        "UNDO 1",
        "QUERY STATE",
    ])


def boundary_cases():
    add("11_edge_empty", "boundary", "empty and whitespace only stdin exits cleanly", [
        "",
        "   ",
        "\t\t",
        "",
    ])
    add("12_edge_thresholds", "boundary", "exact hit threshold boundary sweeps", [
        "INIT KNIFEEDGE 1 30",
        "RECRUIT EXACT 46 AWM 0 0",
        "RECRUIT UNDER 45 AWM 0 0",
        "TARGET PLATE 20 20 1000 20",
        "PLAN EXACT PLATE ASSAULT",
        "STEP 4",
        "PLAN UNDER PLATE ASSAULT",
        "STEP 4",
        "QUERY SNIPERS",
        "QUERY TARGETS",
        "QUERY STATS",
    ])
    add("13_edge_zero_neg_extremes", "boundary", "zero coordinates, extreme values and negatives", [
        "INIT ZEROG 5 100",
        "RECRUIT ZERO 1 M24 0 0",
        "RECRUIT MAX 100 AWM 999 999",
        "TARGET TINY 0 0 1 0",
        "TARGET HUGE 999 999 10000 0",
        "TARGET WALL 500 500 5 100",
        "PLAN ZERO TINY STEALTH",
        "PLAN MAX HUGE STEALTH",
        "STEP 10",
        "RECRUIT NEG -5 M24 0 0",
        "TARGET NEGT -1 0 100 0",
        "RECRUIT DEEP 100 SR25 0 0",
        "QUERY STATS",
        "QUERY SNIPERS",
        "QUERY STATE",
    ])
    add("14_edge_single_and_ties", "boundary", "single sniper single target and duplicated scores", [
        "INIT LONEWOLF 1 20",
        "RECRUIT ONLY 77 M24 500 500",
        "TARGET ONE 500 500 3333 0",
        "PLAN ONLY ONE ASSAULT",
        "STEP 2",
        "QUERY RANK 1",
        "QUERY STATS",
        "QUERY FIND 77",
        "QUERY FIND 78",
        "RECRUIT TWIN 77 M24 500 500",
        "QUERY RANK 4",
        "QUERY SNIPERS",
    ])
    add("21_edge_capacity", "boundary", "squad and target tables cap out with ERR LIMIT", [
        "INIT FULLHOUSE 2 60",
        "RECRUIT S01 50 M24 0 0", "RECRUIT S02 50 M24 1 1", "RECRUIT S03 50 M24 2 2",
        "RECRUIT S04 50 M24 3 3", "RECRUIT S05 50 M24 4 4", "RECRUIT S06 50 M24 5 5",
        "RECRUIT S07 50 M24 6 6", "RECRUIT S08 50 M24 7 7", "RECRUIT S09 50 M24 8 8",
        "RECRUIT S10 50 M24 9 9", "RECRUIT S11 50 M24 10 10", "RECRUIT S12 50 M24 11 11",
        "RECRUIT S13 50 M24 12 12", "RECRUIT S14 50 M24 13 13", "RECRUIT S15 50 M24 14 14",
        "RECRUIT S16 50 M24 15 15", "RECRUIT S17 50 M24 16 16", "RECRUIT S18 50 M24 17 17",
        "RECRUIT S19 50 M24 18 18", "RECRUIT S20 50 M24 19 19", "RECRUIT S21 50 M24 20 20",
        "RECRUIT S22 50 M24 21 21", "RECRUIT S23 50 M24 22 22", "RECRUIT S24 50 M24 23 23",
        "RECRUIT S25 50 M24 24 24",
        "TARGET T01 0 0 10 0", "TARGET T02 1 1 10 0", "TARGET T03 2 2 10 0",
        "TARGET T04 3 3 10 0", "TARGET T05 4 4 10 0", "TARGET T06 5 5 10 0",
        "TARGET T07 6 6 10 0", "TARGET T08 7 7 10 0", "TARGET T09 8 8 10 0",
        "TARGET T10 9 9 10 0", "TARGET T11 10 10 10 0", "TARGET T12 11 11 10 0",
        "TARGET T13 12 12 10 0", "TARGET T14 13 13 10 0", "TARGET T15 14 14 10 0",
        "TARGET T16 15 15 10 0", "TARGET T17 16 16 10 0", "TARGET T18 17 17 10 0",
        "TARGET T19 18 18 10 0", "TARGET T20 19 19 10 0", "TARGET T21 20 20 10 0",
        "TARGET T22 21 21 10 0", "TARGET T23 22 22 10 0", "TARGET T24 23 23 10 0",
        "TARGET T25 24 24 10 0", "TARGET T26 25 25 10 0", "TARGET T27 26 26 10 0",
        "TARGET T28 27 27 10 0", "TARGET T29 28 28 10 0", "TARGET T30 29 29 10 0",
        "TARGET T31 30 30 10 0", "TARGET T32 31 31 10 0", "TARGET T33 32 32 10 0",
        "QUERY STATE",
        "QUERY STATS",
    ])


def control_flow_cases():
    add("15_cf_early_exits", "control_flow", "guard clauses stop work after terminal states", [
        "INIT EXITPLAN 2 15",
        "RECRUIT FAST 100 AWM 0 0",
        "TARGET SOLE 50 50 1500 0",
        "PLAN FAST SOLE STEALTH",
        "STEP 5",
        "STEP 5",
        "PLAN FAST SOLE ASSAULT",
        "STEP 2",
        "QUERY STATE",
        "UNDO 1",
        "QUERY STATE",
        "QUERY STATS",
    ])
    add("16_cf_loop_continue_break", "control_flow", "tick loop skips idle snipers and breaks on failure", [
        "INIT LOOPHOLE 5 20",
        "RECRUIT IDLE1 60 AWM 0 0",
        "RECRUIT SHOOT 8 M24 900 900",
        "TARGET MISS1 999 999 100 90",
        "PLAN SHOOT MISS1 ASSAULT",
        "STEP 1",
        "STEP 1",
        "STEP 1",
        "STEP 1",
        "STEP 1",
        "STEP 1",
        "STEP 4",
        "STEP 4",
        "QUERY STATE",
        "QUERY SNIPERS",
    ])


def error_cases():
    add("17_err_syntax_args", "error_handling", "wrong arity and unknown verbs stay recoverable", [
        "INIT",
        "INIT ONLYNAME 2",
        "RECRUIT",
        "RECRUIT A 50",
        "TARGET T 1 2 3",
        "PLAN A T",
        "STEP",
        "STEP 1 2",
        "UNDO",
        "QUERY",
        "QUERY RANK",
        "QUERY FIND",
        "QUERY NOPE",
        "FLY",
        "INIT RECOVER 1 20",
        "RECRUIT A 50 AWM 0 0",
        "QUERY SNIPERS",
    ])
    add("18_err_domain_recovery", "error_handling", "domain violations rejected then valid commands succeed", [
        "INIT BADDOMAIN 3 40",
        "RECRUIT A 0 AWM 0 0",
        "RECRUIT B 101 AWM 0 0",
        "RECRUIT C 50 XYZ 0 0",
        "RECRUIT D 50 AWM 1000 0",
        "RECRUIT 9LIVES 50 AWM 0 0",
        "TARGET T 0 0 0 0",
        "TARGET T2 0 0 10001 0",
        "TARGET T3 0 0 10 101",
        "PLAN A T SIDE",
        "PLAN GHOST T STEALTH",
        "STEP 0",
        "STEP 101",
        "UNDO 33",
        "INIT GOOD 2 30",
        "RECRUIT ACE 90 AWM 0 0",
        "TARGET CORE 30 40 5000 5",
        "PLAN ACE CORE STEALTH",
        "STEP 6",
        "QUERY STATS",
        "QUERY SNIPERS",
    ])


def stress_cases():
    rng = random.Random(2026)
    lines = ["INIT STORMDROP 4 400"]
    for i in range(8):
        lines.append("RECRUIT S%d %d %s %d %d" % (
            i, 40 + i * 7, ["M24", "AWM", "SR25"][i % 3], i * 37 % 1000, i * 91 % 1000))
    for i in range(12):
        lines.append("TARGET T%d %d %d %d %d" % (
            i, i * 61 % 1000, i * 149 % 1000, 500 + i * 400, i * 9 % 60))
    for step in range(560):
        pick = rng.randrange(100)
        if pick < 40:
            lines.append("PLAN S%d T%d %s" % (
                rng.randrange(8), rng.randrange(12),
                "STEALTH" if rng.randrange(2) == 0 else "ASSAULT"))
        elif pick < 80:
            lines.append("STEP %d" % rng.randrange(1, 5))
        elif pick < 86:
            lines.append("UNDO %d" % rng.randrange(1, 3))
        elif pick < 93:
            lines.append("QUERY RANK %d" % rng.randrange(0, 5))
        elif pick < 97:
            lines.append("QUERY STATS")
        else:
            lines.append("QUERY STATE")
    lines.append("QUERY SNIPERS")
    lines.append("QUERY STATS")
    lines.append("QUERY STATE")
    add("19_stress_scale", "stress", "six hundred deterministic commands over a full board", lines)

    churn = []
    churn.append("INIT CHURNYARD 3 120")
    bid = 0
    for round_no in range(45):
        bid += 1
        churn.append("RECRUIT C%d %d %s %d %d" % (
            bid, 30 + round_no % 60, ["M24", "AWM", "SR25"][round_no % 3],
            round_no * 13 % 1000, round_no * 7 % 1000))
        churn.append("TARGET G%d %d %d %d %d" % (
            bid, round_no * 17 % 1000, round_no * 23 % 1000,
            100 + round_no * 90, round_no % 40))
        churn.append("PLAN C%d G%d %s" % (
            bid, bid, "STEALTH" if round_no % 2 == 0 else "ASSAULT"))
        churn.append("STEP 2")
        if round_no % 3 == 0:
            churn.append("UNDO 1")
        if round_no % 4 == 0:
            churn.append("QUERY RANK 3")
        if round_no % 5 == 0:
            churn.append("QUERY STATS")
        if round_no % 7 == 0:
            churn.append("QUERY STATE")
        if round_no % 11 == 0:
            churn.append("PLAN C%d G%d STEALTH" % (bid, bid))
            churn.append("UNDO 2")
    churn.append("QUERY SNIPERS")
    churn.append("QUERY TARGETS")
    churn.append("QUERY STATS")
    add("20_stress_adversarial_churn", "stress", "interleaved add, plan, step, undo and query churn", churn)


def main():
    """Write every case stdin file and the manifest."""
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES_LIST))


if __name__ == "__main__":
    main()
