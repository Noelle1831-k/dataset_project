"""Generate deterministic dice-tower CLI cases and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = []


def add(case_id, tag, description, lines):
    """Register one case definition."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": lines,
    })


add("01_smoke_basic", "smoke", "Initialize, roll, inspect statistics, exit.", [
    "INIT tower=ivory dice=2 sides=6 seed=42",
    "ROLL player=ann",
    "STATS",
    "EXIT",
])

add("02_smoke_workflow", "smoke", "Core command workflow across one session.", [
    "INIT tower=jade dice=3 sides=8 seed=7",
    "ROLL player=ann",
    "ROLL player=bob",
    "INSPECT id=2",
    "FILTER face=1",
    "LEADERBOARD top=2",
    "UNDO n=1",
    "STATS",
    "EXIT",
])

add("03_func_init_roll", "functional", "INIT configuration and deterministic roll output.", [
    "INIT tower=obsidian dice=4 sides=10 seed=1234",
    "ROLL player=mina",
    "ROLL player=mina",
    "INSPECT id=1",
    "INSPECT id=2",
    "EXIT",
])

add("04_func_multi_player", "functional", "Stable player allocation and combined statistics.", [
    "INIT tower=oak dice=1 sides=12 seed=9",
    "ROLL player=zed",
    "ROLL player=amy",
    "ROLL player=zed",
    "ROLL player=boa",
    "STATS",
    "FILTER player=zed",
    "LEADERBOARD top=4",
    "EXIT",
])

add("05_func_filter_player", "functional", "Player predicate filtering and empty results.", [
    "INIT tower=glass dice=2 sides=6 seed=88",
    "ROLL player=ann",
    "ROLL player=bob",
    "ROLL player=ann",
    "FILTER player=ann",
    "FILTER player=cat",
    "EXIT",
])

add("06_func_filter_ranges", "functional", "Range and face predicates compose as a conjunction.", [
    "INIT tower=iron dice=3 sides=6 seed=301",
    "ROLL player=ann",
    "ROLL player=bob",
    "ROLL player=cat",
    "FILTER min_total=5 max_total=12",
    "FILTER max_total=4",
    "FILTER face=3 min_total=1",
    "FILTER player=bob face=6",
    "EXIT",
])

add("07_func_leaderboard_ties", "functional", "Stable multi-key ranking and top-K truncation.", [
    "INIT tower=pearl dice=2 sides=6 seed=5",
    "ROLL player=ann",
    "ROLL player=bob",
    "ROLL player=cat",
    "ROLL player=dan",
    "LEADERBOARD top=2",
    "LEADERBOARD top=10",
    "EXIT",
])

add("08_func_undo_chain", "functional", "Repeated rollback restores repository and journal depth.", [
    "INIT tower=ruby dice=2 sides=8 seed=64",
    "ROLL player=ann",
    "ROLL player=bob",
    "ROLL player=cat",
    "ROLL player=dan",
    "UNDO n=2",
    "STATS",
    "UNDO n=2",
    "STATS",
    "EXIT",
])

add("09_func_cross_command", "functional", "Undo then branch with a new roll and reused sequence.", [
    "INIT tower=sand dice=3 sides=6 seed=111",
    "ROLL player=ann",
    "ROLL player=bob",
    "UNDO n=1",
    "ROLL player=cat",
    "INSPECT id=2",
    "FILTER player=cat",
    "LEADERBOARD top=3",
    "EXIT",
])

add("10_func_stats_rollups", "functional", "Mean basis points, median, maximum, and perfect rolls.", [
    "INIT tower=steel dice=2 sides=2 seed=0",
    "ROLL player=ann",
    "ROLL player=bob",
    "ROLL player=cat",
    "ROLL player=dan",
    "STATS",
    "LEADERBOARD top=1",
    "EXIT",
])

add("11_edge_empty", "boundary", "Queries over an initialized but empty repository.", [
    "INIT tower=empty dice=1 sides=6 seed=0",
    "STATS",
    "FILTER",
    "LEADERBOARD top=10",
    "UNDO n=1",
    "STATS",
    "EXIT",
])

add("12_edge_thresholds", "boundary", "Exact configuration and filter range boundaries.", [
    "INIT tower=low dice=1 sides=2 seed=0",
    "ROLL player=ann",
    "INIT tower=high dice=6 sides=12 seed=9999",
    "ROLL player=max",
    "FILTER min_total=0 max_total=1000000",
    "FILTER max_total=0",
    "FILTER min_total=1000000",
    "FILTER face=12",
    "LEADERBOARD top=1",
    "STATS",
    "EXIT",
])

add("13_edge_zero_neg_extremes", "boundary", "Zero, negative, and oversized numeric arguments.", [
    "INIT tower=zero dice=0 sides=6 seed=0",
    "INIT tower=zero dice=1 sides=1 seed=0",
    "INIT tower=zero dice=1 sides=6 seed=-1",
    "INIT tower=zero dice=1 sides=6 seed=10000",
    "INIT tower=good dice=1 sides=6 seed=0",
    "ROLL player=ann",
    "INSPECT id=0",
    "FILTER face=-1",
    "FILTER min_total=1000001",
    "UNDO n=5",
    "STATS",
    "EXIT",
])

add("14_edge_single_and_ties", "boundary", "Single roll, one-item ranking, and repeated equal totals.", [
    "INIT tower=tiny dice=1 sides=3 seed=2",
    "ROLL player=solo",
    "LEADERBOARD top=1",
    "FILTER max_total=3",
    "UNDO n=1",
    "ROLL player=solo",
    "LEADERBOARD top=10",
    "EXIT",
])

add("15_cf_early_exits", "control_flow", "EXIT stops the stream before trailing commands.", [
    "INIT tower=exit dice=1 sides=6 seed=3",
    "ROLL player=ann",
    "EXIT",
    "ROLL player=bob",
    "STATS",
])

add("16_cf_loop_continue_break", "control_flow", "Blank lines and recoverable errors do not break the loop.", [
    "",
    "INIT tower=loop dice=2 sides=6 seed=8",
    "",
    "ROLL player=ann",
    "FILTER min_total=100",
    "ROLL player=bob",
    "ROLL player=",
    "STATS",
    "",
    "LEADERBOARD top=1",
    "QUIT",
    "STATS",
])

add("17_err_syntax_args", "error_handling", "Malformed syntax, duplicate keys, and wrong arity.", [
    "INIT tower=good dice=2 sides=6 seed=1",
    "INIT tower=good dice=2 sides=6",
    "INIT tower=good dice=2 sides=6 seed=1 extra=2",
    "INIT tower=good dice=2 sides=6 seed=1 seed=2",
    "roll player=ann",
    "ROLL player==ann",
    "ROLL",
    "BOGUS",
    "INSPECT id=one",
    "INIT tower=recover dice=2 sides=6 seed=2",
    "ROLL player=ann",
    "STATS",
    "EXIT",
])

add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery operations.", [
    "ROLL player=ann",
    "STATS",
    "INIT tower=recover dice=2 sides=6 seed=4",
    "INSPECT id=99",
    "UNDO n=1",
    "FILTER player=Ann",
    "ROLL player=ann",
    "ROLL player=bob",
    "UNDO n=3",
    "INSPECT id=2",
    "FILTER face=7",
    "FILTER min_total=50 max_total=2",
    "LEADERBOARD top=0",
    "ROLL player=cat",
    "STATS",
    "EXIT",
])

rng = random.Random(7777)
stress = ["INIT tower=stress dice=4 sides=10 seed=777"]
active = 0
players = ["ann", "bob", "cat", "dan", "eve"]
for turn in range(620):
    pick = rng.randint(1, 10)
    if pick <= 6:
        stress.append("ROLL player=%s" % rng.choice(players))
        active += 1
    elif pick <= 7:
        stress.append("STATS")
    elif pick <= 9:
        stress.append("FILTER min_total=%d max_total=%d" % (
            rng.randint(0, 20), rng.randint(21, 100)))
    elif active > 0:
        count = min(rng.randint(1, 4), active)
        stress.append("UNDO n=%d" % count)
        active -= count
    else:
        stress.append("ROLL player=%s" % rng.choice(players))
        active += 1
stress.extend(["LEADERBOARD top=10", "FILTER face=7", "STATS", "EXIT"])
add("19_stress_scale", "stress", "Six hundred deterministic mixed-scale operations.", stress)

churn = ["INIT tower=churn dice=3 sides=8 seed=2025"]
active = 0
for cycle in range(36):
    for player in players[:4]:
        churn.append("ROLL player=%s" % player)
        active += 1
    churn.append("STATS")
    churn.append("FILTER player=%s" % players[cycle % 5])
    churn.append("LEADERBOARD top=5")
    count = min(2, active)
    if count:
        churn.append("UNDO n=%d" % count)
        active -= count
    churn.append("ROLL player=%s" % players[(cycle + 2) % 5])
    active += 1
    churn.append("INSPECT id=%d" % max(1, active))
churn.extend(["STATS", "UNDO n=3", "LEADERBOARD top=2", "EXIT"])
add("20_stress_adversarial_churn", "stress", "Interleaved create, update, remove, rollback, and query cycles.", churn)


def main():
    """Write all .in files and the schema-2.0 manifest."""
    cases_dir = ROOT / "cases"
    cases_dir.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p106_board_game_dice_tower",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        source = cases_dir / (case["id"] + ".in")
        source.write_text("\n".join(case["lines"]) + "\n", encoding="utf-8")
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + case["id"] + ".in",
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    text = json.dumps(manifest, indent=2) + "\n"
    (ROOT / "manifest.json").write_text(text, encoding="utf-8")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
