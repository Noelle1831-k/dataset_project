"""Generate the deterministic Model-B prediction corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CASES = ROOT / "tests" / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)

cases = []


def add(case_id, tag, lines, description):
    """Write one input file and append its manifest descriptor."""
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(lines).rstrip() + "\n", encoding="utf-8")
    cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", [
    "REGISTER alice AZUL 8000 AGGRO",
    "REGISTER bob AZUL 7000 DEFENSIVE",
    "RECORD alice 910 4",
    "PREDICT alice 4",
    "INSPECT alice",
    "LEADERBOARD AZUL 2",
    "EXIT",
    "STATS AZUL",
], "registration, scoring, prediction, inspection, ranking, and clean exit")

add("02_smoke_workflow", "smoke", [
    "REGISTER carol CATA 6500 BALANCED",
    "REGISTER dave CATA 5500 AGGRO",
    "RECORD carol 700 4",
    "RECORD dave 800 3",
    "PREDICT carol 4",
    "PREDICT dave 4",
    "LEADERBOARD CATA",
    "STATS CATA",
    "ROLLBACK 1",
    "INSPECT dave",
    "STATS CATA",
    "QUIT",
], "end-to-end workflow with undo and a post-undo report")

add("03_func_register", "functional", [
    "REGISTER r1 QWI 1200 AGGRESSIVE",
    "REGISTER r1 QWI 1200 AGGRO",
    "REGISTER r2 QWI 2500 DEFENSIVE",
    "REGISTER r3 QWI 9000 BALANCED",
    "INSPECT r1",
    "INSPECT r2",
    "LEADERBOARD QWI",
    "EXIT",
], "profile construction across all strategy modes")

add("04_func_record_update", "functional", [
    "REGISTER m1 TTR 6100 BALANCED",
    "RECORD m1 400 2",
    "RECORD m1 620 4",
    "RECORD m1 510 3",
    "RECORD m1 720 8",
    "RECORD m1 500 4",
    "INSPECT m1",
    "PREDICT m1 4",
    "STATS TTR",
    "EXIT",
], "rolling match aggregates, best score, and history-aware forecast")

add("05_func_predict", "functional", [
    "REGISTER pa AZUL 3000 AGGRO",
    "REGISTER pb AZUL 3000 BALANCED",
    "REGISTER pc AZUL 3000 DEFENSIVE",
    "RECORD pa 100 2",
    "RECORD pb 900 8",
    "RECORD pc 450 4",
    "PREDICT pa 2",
    "PREDICT pa 8",
    "PREDICT pb 2",
    "PREDICT pb 8",
    "PREDICT pc 2",
    "PREDICT pc 8",
    "EXIT",
], "strategy and table-size branches of the score projection")

add("06_func_leaderboard", "functional", [
    "REGISTER aa CATA 5000 AGGRO",
    "REGISTER bb CATA 5000 BALANCED",
    "REGISTER cc CATA 9000 DEFENSIVE",
    "REGISTER dd CATA 9000 DEFENSIVE",
    "REGISTER ee CATA 1000 AGGRO",
    "RECORD cc 300 4",
    "LEADERBOARD CATA",
    "LEADERBOARD CATA 1",
    "LEADERBOARD CATA 10",
    "EXIT",
], "multi-key ranking, ties, default bound, and top-K bounds")

add("07_func_inspect", "functional", [
    "REGISTER ia QWI 4444 AGGRO",
    "REGISTER ib QWI 8888 DEFENSIVE",
    "REGISTER ic TTR 2222 BALANCED",
    "RECORD ia 275 2",
    "RECORD ia 625 7",
    "RECORD ib 1000 8",
    "INSPECT ia",
    "INSPECT ib",
    "INSPECT ic",
    "EXIT",
], "inspection of empty and populated histories")

add("08_func_stats", "functional", [
    "REGISTER s1 TTR 5000 BALANCED",
    "REGISTER s2 TTR 7000 AGGRO",
    "REGISTER s3 TTR 3000 DEFENSIVE",
    "RECORD s1 0 2",
    "RECORD s1 1000 8",
    "RECORD s2 250 4",
    "RECORD s2 750 4",
    "RECORD s3 500 6",
    "STATS TTR",
    "ROLLBACK 2",
    "STATS TTR",
    "EXIT",
], "mean, median, nearest-rank p90, extrema, and outlier counting")

add("09_func_rollback", "functional", [
    "REGISTER u1 AZUL 4100 AGGRO",
    "REGISTER u2 AZUL 7200 BALANCED",
    "RECORD u1 300 4",
    "RECORD u1 800 4",
    "RECORD u2 650 3",
    "ROLLBACK 1",
    "INSPECT u2",
    "ROLLBACK 2",
    "INSPECT u1",
    "STATS AZUL",
    "ROLLBACK 3",
    "STATS AZUL",
    "EXIT",
], "chained inverse replay across records and registrations")

add("10_func_cross_state", "functional", [
    "REGISTER xa AZUL 6000 AGGRO",
    "REGISTER xb CATA 8000 DEFENSIVE",
    "REGISTER xc AZUL 7000 BALANCED",
    "RECORD xa 410 4",
    "RECORD xb 990 4",
    "RECORD xc 730 4",
    "LEADERBOARD AZUL",
    "LEADERBOARD CATA",
    "STATS AZUL",
    "STATS CATA",
    "ROLLBACK 1",
    "STATS CATA",
    "INSPECT xb",
    "EXIT",
], "game-isolated indexes, reports, and rollback effects")

add("11_edge_empty", "boundary", [
    "",
    "   ",
    "LEADERBOARD EMPTYG",
    "STATS EMPTYG",
    "INSPECT nobody",
    "ROLLBACK 1",
    "QUIT",
], "empty tables, blank lines, and no-op lookups")

add("12_edge_thresholds", "boundary", [
    "REGISTER t0 EDGE 0 DEFENSIVE",
    "REGISTER t1 EDGE 10000 AGGRO",
    "RECORD t0 0 2",
    "RECORD t1 1000 8",
    "PREDICT t0 2",
    "PREDICT t1 8",
    "LEADERBOARD EDGE 1",
    "LEADERBOARD EDGE 10",
    "RECORD t1 1001 4",
    "RECORD t1 500 9",
    "PREDICT t0 9",
    "LEADERBOARD EDGE 11",
    "EXIT",
], "inclusive boundary sweeps and first out-of-range values")

add("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER z0 ZERO 0 DEFENSIVE",
    "REGISTER z9 ZERO 10000 AGGRO",
    "RECORD z0 0 2",
    "RECORD z9 1000 8",
    "PREDICT z0 2",
    "PREDICT z0 8",
    "PREDICT z9 2",
    "PREDICT z9 8",
    "STATS ZERO",
    "REGISTER neg ZERO -1 BALANCED",
    "RECORD z0 -5 4",
    "PREDICT z9 -2",
    "EXIT",
], "zero and maximum values plus rejection of negative integers")

add("14_edge_single_and_ties", "boundary", [
    "REGISTER aa TIE 5000 BALANCED",
    "REGISTER ab TIE 5000 BALANCED",
    "REGISTER ac TIE 5000 BALANCED",
    "INSPECT aa",
    "LEADERBOARD TIE 1",
    "LEADERBOARD TIE 2",
    "LEADERBOARD TIE 3",
    "RECORD ab 600 4",
    "INSPECT ab",
    "EXIT",
], "single-player and exact-tie ordering by ascending identifier")

add("15_cf_early_exits", "control_flow", [
    "REGISTER early AZUL 6000 AGGRO",
    "PREDICT early 4",
    "EXIT",
    "RECORD early 1000 4",
    "STATS AZUL",
], "EXIT short-circuits the remaining input stream")

add("16_cf_loop_continue_break", "control_flow", [
    "",
    "REGISTER loop1 CATA 3000 DEFENSIVE",
    "   ",
    "INSPECT missing",
    "RECORD loop1 600 3",
    "PREDICT loop1 3",
    "",
    "LEADERBOARD CATA 1",
    "ROLLBACK 1",
    "STATS CATA",
    "QUIT",
    "REGISTER late CATA 1000 AGGRO",
], "blank-line continues, error recovery, and QUIT break")

add("17_err_syntax_args", "error_handling", [
    "FOO bar",
    "REGISTER only_two",
    "REGISTER bad! AZUL 5000 AGGRO",
    "REGISTER okay azul 5000 AGGRO",
    "REGISTER okay AZUL 5000 RANDOM",
    "REGISTER okay2 AZUL abc AGGRO",
    "REGISTER okay3 AZUL 5000 AGGRO extra",
    "PREDICT okay",
    "RECORD okay 1 2 3",
    "EXIT",
], "unknown verbs, arity, malformed tokens, and argument typing")

add("18_err_domain_recovery", "error_handling", [
    "REGISTER dup AZUL 5000 AGGRO",
    "REGISTER dup AZUL 5000 AGGRO",
    "INSPECT ghost",
    "RECORD ghost 500 4",
    "REGISTER rec AZUL 6000 BALANCED",
    "RECORD rec 1001 4",
    "PREDICT rec 1",
    "ROLLBACK 1",
    "RECORD rec 700 4",
    "RECORD rec 800 5",
    "PREDICT rec 5",
    "LEADERBOARD AZUL 2",
    "ROLLBACK 1",
    "STATS AZUL",
    "EXIT",
], "domain errors followed by successful state recovery")

stress = ["REGISTER p%02d %s %d %s" % (
    i, ["AZUL", "CATA", "TTR", "QWI"][i % 4], 1000 + i * 90,
    ["AGGRO", "BALANCED", "DEFENSIVE"][i % 3]) for i in range(1, 41)]
for _ in range(560):
    idx = RNG.randint(1, 40)
    player = "p%02d" % idx
    game = ["AZUL", "CATA", "TTR", "QWI"][idx % 4]
    roll = RNG.randint(0, 99)
    if roll < 42:
        stress.append("RECORD %s %d %d" % (player, RNG.randint(0, 1000), RNG.randint(2, 8)))
    elif roll < 62:
        stress.append("PREDICT %s %d" % (player, RNG.randint(2, 8)))
    elif roll < 76:
        stress.append("INSPECT %s" % player)
    elif roll < 88:
        stress.append("LEADERBOARD %s %d" % (game, RNG.randint(1, 10)))
    elif roll < 96:
        stress.append("STATS %s" % game)
    else:
        stress.append("ROLLBACK %d" % RNG.randint(1, 3))
stress.append("EXIT")
add("19_stress_scale", "stress", stress,
    "more than five hundred deterministic interleaved operations")

churn = []
for i in range(1, 9):
    churn.append("REGISTER c%02d CHURN %d %s" % (
        i, 4000 + i * 500, ["AGGRO", "BALANCED", "DEFENSIVE"][i % 3]))
churn.append("RECORD c01 100 2")
churn.append("RECORD c02 900 8")
churn.append("LEADERBOARD CHURN 5")
churn.append("STATS CHURN")
index = 3
for cycle in range(90):
    player = "c%02d" % index
    if cycle % 9 == 0:
        churn.append("ROLLBACK 2")
    elif cycle % 9 == 1:
        churn.append("REGISTER %s CHURN %d AGGRO" % (player, 3000 + cycle))
        index += 1
    elif cycle % 9 == 2:
        churn.append("RECORD %s %d %d" % (player, RNG.randint(0, 1000), RNG.randint(2, 8)))
    elif cycle % 9 == 3:
        churn.append("INSPECT %s" % ("c%02d" % max(1, index - 1)))
    elif cycle % 9 == 4:
        churn.append("PREDICT %s %d" % ("c%02d" % max(1, index - 1), RNG.randint(2, 8)))
    elif cycle % 9 == 5:
        churn.append("ROLLBACK 3")
    elif cycle % 9 == 6:
        churn.append("RECORD %s %d 4" % ("c%02d" % max(1, index - 2), RNG.randint(0, 1000)))
    elif cycle % 9 == 7:
        churn.append("LEADERBOARD CHURN 10")
    else:
        churn.append("STATS CHURN")
churn.extend(["ROLLBACK 3", "LEADERBOARD CHURN", "STATS CHURN", "QUIT"])
add("20_stress_adversarial_churn", "stress", churn,
    "interleaved create, score, inspect, report, and rollback cycles")

manifest = {
    "schema_version": "2.0",
    "task_id": ROOT.name,
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(ROOT / "tests" / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(cases), "cases")
