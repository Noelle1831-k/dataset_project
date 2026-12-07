"""Deterministic protocol case generator (seed 7777) for the conquest engine."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST_PATH = os.path.join(HERE, "manifest.json")

CASES = []


def add(cid, tag, description, lines, timeout=2000):
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
        "lines": lines,
    })


def init(name="ACADEMY"):
    return ["INIT name=%s" % name]


def report():
    return ["REPORT"]


add("01_smoke_basic", "smoke", "Initialize, inspect capital and report.",
    init("ALPHA") + ["INSPECT territory=T1"] + report() + ["EXIT"])
add("02_smoke_workflow", "smoke", "Recruit, fortify, capture and advance.",
    init("BETA") + ["RECRUIT troops=3", "FORTIFY territory=T2 points=1",
                    "MARCH from=T1 to=T4 troops=8", "TICK turns=1"] +
    report() + ["EXIT"])

add("03_func_recruit_fortify", "functional", "Recruit economy and fortification cap.",
    init("GAMMA") + ["REPORT", "RECRUIT troops=5", "FORTIFY territory=T1 points=4",
                     "RECRUIT troops=10", "FORTIFY territory=T1 points=4",
                     "FORTIFY territory=T1 points=1", "INSPECT territory=T1"] +
    report() + ["EXIT"])
add("04_func_march_win", "functional", "Two winning attacks against fixed garrisons.",
    init("DELTA") + ["MARCH from=T1 to=T4 troops=10",
                     "MARCH from=T2 to=T6 troops=8", "TICK turns=1"] +
    report() + ["EXIT"])
add("05_func_march_loss", "functional", "Losing attack retreats half, then a winning push.",
    init("EPSILON") + ["MARCH from=T1 to=T9 troops=1",
                       "INSPECT territory=T9", "MARCH from=T1 to=T9 troops=2",
                       "INSPECT territory=T9"] + report() + ["EXIT"])
add("06_func_move_reinforce", "functional", "Friendly march moves troops without a battle.",
    init("ZETA") + ["RECRUIT troops=6", "MARCH from=T1 to=T3 troops=10",
                    "MARCH from=T1 to=T3 troops=5", "INSPECT territory=T3",
                    "INSPECT territory=T1"] + ["EXIT"])
add("07_func_tick_income", "functional", "Income accrues and garrisons grow each tick.",
    init("ETA") + ["TICK turns=1", "REPORT", "TICK turns=3",
                   "INSPECT territory=T1"] + report() + ["EXIT"])
add("08_func_rollback_chain", "functional", "Journal chain undo restores old economy.",
    init("THETA") + ["RECRUIT troops=5", "FORTIFY territory=T1 points=3",
                     "MARCH from=T1 to=T4 troops=5", "ROLLBACK steps=1",
                     "ROLLBACK steps=2"] + report() +
    ["ROLLBACK steps=2", "REPORT", "EXIT"])
add("09_func_query_filter", "functional", "Filter predicates across terrain and owner.",
    init("IOTA") + ["FILTER terrain=FOREST", "FILTER owner=ENEMY",
                    "FILTER terrain=MOUNTAIN owner=ENEMY",
                    "FILTER terrain=DESERT owner=PLAYER",
                    "FILTER owner=NEUTRAL", "INSPECT territory=T11"] +
    report() + ["EXIT"])
add("10_func_leaderboard_report", "functional", "Top-K boards and report rollups.",
    init("KAPPA") + ["TICK turns=2", "FORTIFY territory=T1 points=2",
                     "LEADERBOARD k=1", "LEADERBOARD k=5",
                     "LEADERBOARD k=12", "REPORT",
                     "MARCH from=T1 to=T5 troops=2", "REPORT", "EXIT"])

add("11_edge_empty", "boundary", "Blank and whitespace lines are ignored.",
    ["", "   ", "INIT name=EDGE", "", "REPORT", " ", "EXIT", ""])
add("12_edge_thresholds", "boundary", "Exact capacity, fort, tick and k boundaries.",
    init("THRESH") + ["TICK turns=20", "TICK turns=21", "TICK turns=0",
                      "RECRUIT troops=3", "RECRUIT troops=1",
                      "FORTIFY territory=T1 points=8",
                      "FORTIFY territory=T1 points=1",
                      "LEADERBOARD k=12", "LEADERBOARD k=13", "LEADERBOARD k=0",
                      "REPORT", "EXIT"])
add("13_edge_zero_neg_extremes", "boundary", "Zero, negative and huge arguments rejected.",
    init("EXTREME") + ["RECRUIT troops=0", "MARCH from=T1 to=T9 troops=0",
                       "TICK turns=-1", "FORTIFY territory=T1 points=-5",
                       "LEADERBOARD k=-2", "MARCH from=T1 to=T9 troops=400",
                       "MARCH from=T1 to=T9 troops=12", "INSPECT territory=T9",
                       "REPORT", "EXIT"])
add("14_edge_single_and_ties", "boundary", "Single-entry board, empty garrison and median.",
    init("TIES") + ["MARCH from=T1 to=T10 troops=4",
                    "MARCH from=T2 to=T11 troops=4",
                    "MARCH from=T2 to=T4 troops=4", "REPORT",
                    "LEADERBOARD k=1", "FILTER owner=PLAYER", "INSPECT territory=T2",
                    "REPORT", "EXIT"])

add("15_cf_early_exits", "control_flow", "EXIT short-circuits later lines.",
    init("EXITCASE") + ["REPORT", "EXIT", "MARCH from=T1 to=T9 troops=1",
                        "REPORT", "QUIT"])
add("16_cf_loop_continue_break", "control_flow", "Errors continue, then QUIT terminates.",
    init("LOOP") + ["REPORT", "BOGUS", "RECRUIT troops=5", "TICK turns=1",
                    "RECRUIT troops=2 troops=3", "ROLLBACK steps=1",
                    "FILTER terrain=VOLCANO", "REPORT", "QUIT"])

add("17_err_syntax_args", "error_handling", "Malformed syntax followed by valid recovery.",
    ["REPORT", "INIT", "INIT name=", "INIT name=Bad!", "FOO",
     "INIT name=Good bad", "TICK turns=abc", "MARCH from=T1",
     "MARCH from=T1 to=T2", "INSPECT", "FILTER terrain=VOLCANO",
     "LEADERBOARD k=0"] + init("RECOVER") +
    ["TICK turns=1", "REPORT", "EXIT"])
add("18_err_domain_recovery", "error_handling", "Domain errors then healthy commands.",
    init("RECOVERY") + ["INIT name=AGAIN", "MARCH from=T9 to=T1 troops=5",
                        "MARCH from=T1 to=T99 troops=5", "MARCH from=T1 to=T1 troops=1",
                        "MARCH from=T1 to=T9 troops=20", "FORTIFY territory=T4 points=1",
                        "RECRUIT troops=60", "RECRUIT troops=5",
                        "MARCH from=T1 to=T8 troops=5", "TICK turns=1",
                        "REPORT", "EXIT"])

rng = random.Random(7777)
scale = ["INIT name=STRESS"]
targets = [("T%d" % i) for i in range(4, 13)]
for _ in range(600):
    roll = rng.randrange(10)
    if roll < 3:
        scale.append("RECRUIT troops=%d" % rng.randint(1, 6))
    elif roll < 5:
        scale.append("FORTIFY territory=%s points=%d" % (rng.choice(("T1", "T2", "T3")),
                                                         rng.randint(1, 2)))
    elif roll < 7:
        scale.append("MARCH from=%s to=%s troops=%d" % (
            rng.choice(("T1", "T2", "T3")), rng.choice(targets), rng.randint(1, 4)))
    elif roll < 8:
        scale.append("TICK turns=%d" % rng.randint(1, 2))
    elif roll < 9:
        scale.append("FILTER terrain=%s" % rng.choice(
            ("PLAINS", "HILLS", "FOREST", "DESERT", "MOUNTAIN")))
    else:
        scale.append("LEADERBOARD k=%d" % rng.randint(1, 8))
scale += ["REPORT", "ROLLBACK steps=5", "REPORT", "EXIT"]
add("19_stress_scale", "stress", "600 deterministic mixed commands.",
    scale, timeout=4000)

churn = ["INIT name=CHURN", "TICK turns=2"]
cycle = ["RECRUIT troops=2", "FORTIFY territory=T1 points=1",
         "MARCH from=T1 to=T4 troops=3", "ROLLBACK steps=1", "TICK turns=1",
         "ROLLBACK steps=1", "FILTER owner=PLAYER", "LEADERBOARD k=4"]
for index in range(64):
    churn.extend(cycle)
    if index % 5 == 0:
        churn.append("REPORT")
churn += ["ROLLBACK steps=3", "REPORT", "EXIT"]
add("20_stress_adversarial_churn", "stress", "Interleaved create/attack/undo churn.",
    churn, timeout=4000)

os.makedirs(CASES_DIR, exist_ok=True)
manifest_cases = []
for case in CASES:
    path = os.path.join(CASES_DIR, case["id"] + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(case["lines"]) + "\n")
    entry = {key: case[key] for key in (
        "id", "tag", "in_file", "out_file", "expected_exit_code",
        "timeout_ms", "description")}
    manifest_cases.append(entry)
manifest = {
    "schema_version": "2.0",
    "task_id": "p034_strategic_conquest_world_domination",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
with open(MANIFEST_PATH, "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated %d cases" % len(manifest_cases))
