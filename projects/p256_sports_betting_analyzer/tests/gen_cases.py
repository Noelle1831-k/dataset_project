import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
random.seed(2026)


def lines(*commands):
    return "\n".join(commands) + "\n"


cases = []


def add(case_id, tag, description, text):
    cases.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "text": text,
    })


add("01_smoke_basic", "smoke", "Initialize, add one match, place a bet, and query stats.",
    lines("INIT 1000", "MATCH m1 Reds Blues 200 300 400 60 40", "BET b1 m1 H 100",
          "STATS", "QUIT"))

add("02_smoke_workflow", "smoke", "Complete predict-settle-undo workflow.",
    lines("INIT 2000", "MATCH m1 Alpha Beta 220 320 380 55 45",
          "BET b1 m1 D 120", "PREDICT m1", "SETTLE m1 D", "STATS", "UNDO", "STATS", "QUIT"))

add("03_func_init_match", "functional", "Match registration and duplicate rejection.",
    lines("INIT 500", "MATCH a1 Team_One Team-Two 180 310 420 70 20",
          "MATCH a2 Home Away 150 350 500 10 90", "MATCH a1 Dup Dup 100 100 100 0 0",
          "PREDICT a1", "PREDICT a2", "QUIT"))

add("04_func_bet_settle", "functional", "Winning and losing bets settle against one result.",
    lines("INIT 1000", "MATCH m1 A B 200 300 350 50 50", "BET w m1 H 100",
          "BET l m1 A 200", "PREDICT m1", "SETTLE m1 H", "STATS", "QUIT"))

add("05_func_prediction", "functional", "Prediction normalization across varied forms and odds.",
    lines("INIT 3000", "MATCH p1 Strong Weak 120 500 900 95 5",
          "MATCH p2 Weak Strong 900 500 120 5 95", "MATCH p3 Even Even 250 250 250 50 50",
          "MATCH p4 Drift Draw 600 150 300 20 40", "PREDICT p1", "PREDICT p2",
          "PREDICT p3", "PREDICT p4", "QUIT"))

add("06_func_undo_stack", "functional", "Repeated undo replays snapshots in reverse order.",
    lines("INIT 800", "MATCH m1 A B 210 300 400 40 60", "BET b1 m1 H 100",
          "BET b2 m1 D 200", "SETTLE m1 A", "UNDO", "STATS", "UNDO", "STATS",
          "UNDO", "STATS", "UNDO", "STATS", "UNDO", "QUIT"))

add("07_func_stats", "functional", "Stats aggregation with mixed settled results.",
    lines("INIT 5000", "MATCH m1 A B 200 300 400 50 50", "MATCH m2 C D 250 280 360 70 30",
          "BET b1 m1 H 300", "BET b2 m1 D 100", "BET b3 m2 A 250",
          "BET b4 m2 D 150", "SETTLE m1 H", "SETTLE m2 D", "STATS", "QUIT"))

add("08_func_multi_settle", "functional", "Multiple bets on one match and zero-bet settlement.",
    lines("INIT 4000", "MATCH m1 A B 210 300 380 40 60", "MATCH m2 C D 190 320 450 30 70",
          "BET b1 m1 H 100", "BET b2 m1 H 200", "BET b3 m1 D 50",
          "SETTLE m1 D", "STATS", "SETTLE m2 A", "STATS", "QUIT"))

add("09_func_bankroll_funds", "functional", "Stake bounds and bankroll conservation.",
    lines("INIT 100", "MATCH m1 A B 200 300 400 50 50", "BET b1 m1 H 100",
          "BET b2 m1 D 1", "SETTLE m1 H", "STATS", "UNDO", "STATS", "UNDO", "UNDO", "QUIT"))

add("10_func_full_cycle", "functional", "Cross-command lifecycle with all core commands.",
    lines("INIT 1500", "MATCH m1 A B 180 330 450 65 35", "MATCH m2 C D 260 270 340 45 55",
          "BET b1 m1 H 250", "BET b2 m2 D 300", "PREDICT m1", "PREDICT m2",
          "SETTLE m1 H", "BET b3 m2 A 400", "SETTLE m2 A", "STATS",
          "UNDO", "SETTLE m2 D", "STATS", "QUIT"))

add("11_edge_empty", "boundary", "Empty, whitespace, and blank-line input.",
    "\n   \n\t\n\n")

add("12_edge_thresholds", "boundary", "Minimum and maximum odds, forms, and exact stake.",
    lines("INIT 100000", "MATCH lo Low High 101 101 101 0 0",
          "MATCH hi High Low 100000 100000 100000 100 100",
          "BET b1 lo H 100000", "BET b2 lo D 1", "PREDICT lo", "PREDICT hi",
          "SETTLE lo H", "STATS", "QUIT"))

add("13_edge_zero_neg_extremes", "boundary", "Zero, negative, and overflowing-looking arguments.",
    lines("INIT 0", "INIT -5", "INIT 10", "MATCH m1 A B 100 200 300 0 100",
          "MATCH m2 A B 101 101 101 -1 0", "BET b1 m1 H 0", "BET b1 m1 H -1",
          "BET b1 m1 H 10", "SETTLE m1 H", "STATS", "QUIT"))

add("14_edge_single_and_ties", "boundary", "Equal candidates and single-entity state transitions.",
    lines("INIT 500", "MATCH tie A B 200 200 200 50 50", "BET only tie D 50",
          "PREDICT tie", "SETTLE tie D", "STATS", "UNDO", "UNDO", "UNDO", "QUIT"))

add("15_cf_early_exits", "control_flow", "Guard clauses, QUIT syntax, and early EOF behavior.",
    lines("INIT 700", "MATCH m1 A B 210 310 410 60 40", "BET b1 m1 H 70",
          "QUIT now", "PREDICT m1", "STATS", "QUIT"))

add("16_cf_loop_continue_break", "control_flow", "Loop filtering, continue paths, and repeated settlement.",
    lines("INIT 2000", "MATCH m1 A B 200 300 400 50 50", "MATCH m2 C D 180 320 460 60 40",
          "BET a m1 H 100", "BET b m1 D 50", "BET c m2 A 150", "BET d m2 D 25",
          "SETTLE m1 D", "SETTLE m1 H", "SETTLE m2 A",
          "STATS", "PREDICT m1", "UNDO", "PREDICT m2", "QUIT"))

add("17_err_syntax_args", "error_handling", "Syntax and argument failures followed by valid recovery.",
    lines("STATS", "INIT", "INIT abc", "INIT 1000", "INIT 2000",
          "MATCH m1 A B 100 200 300 50 50", "MATCH m1 A B 101 201 301 10 20",
          "MATCH m! A B 200 300 400 40 60", "MATCH m3 A B 200 300 400 101 40",
          "BET b1 m1 X 10", "BET b1 m1 H 0", "BET b1 m1 H 1000",
          "BET b1 missing H 10", "BET b1 m1 H 10", "BET b1 m1 H 10",
          "SETTLE m1 Z", "SETTLE missing H", "STATS", "QUIT"))

add("18_err_domain_recovery", "error_handling", "Domain errors, stale matches, and recovery commands.",
    lines("INIT 600", "MATCH m1 A B 220 300 420 50 50",
          "BET b1 m1 H 100", "SETTLE m1 D", "SETTLE m1 D",
          "BET b2 m1 A 50", "PREDICT missing", "PREDICT m1",
          "UNDO", "BET b2 m1 A 50", "UNDO", "UNDO", "UNDO",
          "STATS", "QUIT"))

scale = ["INIT 100000"]
for i in range(48):
    h_odds = 130 + (i * 17) % 240
    d_odds = 260 + (i * 13) % 180
    a_odds = 250 + (i * 19) % 360
    h_form = (i * 11) % 101
    a_form = (i * 23) % 101
    mid = "sm{:02d}".format(i)
    scale.append("MATCH {} T{}A T{}B {} {} {} {} {}".format(
        mid, i, i, h_odds, d_odds, a_odds, h_form, a_form))
    for j in range(8):
        outcome = "HDA"[(i + j) % 3]
        stake = 20 + (i * 7 + j * 13) % 61
        scale.append("BET b{:02d}_{} {} {} {}".format(i, j, mid, outcome, stake))
    scale.append("PREDICT " + mid)
    scale.append("PREDICT " + mid)
    scale.append("STATS")
    scale.append("SETTLE {} {}".format(mid, "HDA"[(i * 2) % 3]))
    scale.append("STATS")
add("19_stress_scale", "stress", "625 deterministic commands over many matches and bets.",
    lines(*scale))

churn = ["INIT 10000"]
for i in range(30):
    mid = "c{}".format(i)
    churn.append("MATCH {} X{} Y{} {} {} {} {} {}".format(
        mid, i, i, 180 + i % 90, 280 + i % 70, 330 + i % 120, i % 101, (i * 3) % 101))
    churn.append("BET ba{} {} H {}".format(i, mid, 20 + i))
    churn.append("BET bb{} {} D {}".format(i, mid, 15 + i))
    churn.append("UNDO")
    churn.append("BET bb{} {} D {}".format(i, mid, 15 + i))
    churn.append("PREDICT " + mid)
    churn.append("SETTLE {} {}".format(mid, "HDA"[i % 3]))
    churn.append("STATS")
    churn.append("UNDO")
    churn.append("SETTLE {} {}".format(mid, "HDA"[(i + 1) % 3]))
    churn.append("STATS")
add("20_stress_adversarial_churn", "stress", "Interleaved add, bet, undo, settle, and stats churn.",
    lines(*churn))

os.makedirs(CASES, exist_ok=True)
manifest_cases = []
for item in cases:
    in_name = item["id"] + ".in"
    out_name = item["id"] + ".out"
    with open(os.path.join(CASES, in_name), "w", encoding="utf-8") as handle:
        handle.write(item["text"])
    manifest_cases.append({
        "id": item["id"],
        "tag": item["tag"],
        "in_file": "cases/" + in_name,
        "out_file": "cases/" + out_name,
        "expected_exit_code": 0,
        "timeout_ms": 2500 if item["tag"] == "stress" else 2000,
        "description": item["description"],
    })

manifest = {
    "schema_version": "2.0",
    "task_id": "p256_sports_betting_analyzer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated", len(cases), "cases")
