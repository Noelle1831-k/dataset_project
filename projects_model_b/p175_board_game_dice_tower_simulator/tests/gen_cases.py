"""Generate deterministic dice-tower protocol cases and their manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CASES = Path(__file__).resolve().parent / "cases"
RNG = random.Random(7777)


def add(cases, case_id, tag, body, description):
    """Append one case specification with normalized line endings."""
    text = "\n".join(body).strip("\n") + "\n"
    cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/{}.in".format(case_id),
        "out_file": "cases/{}.out".format(case_id),
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "_body": text,
    })


def build_cases():
    """Construct all twenty cases across the six required tags."""
    cases = []
    add(cases, "01_smoke_basic", "smoke", [
        "INIT seed=7 players=2 dice=2 sides=6",
        "",
        "ROLL",
        "STATE",
        "STATS",
        "QUIT",
    ], "Initialize, make one roll, inspect state and statistics.")

    seed = RNG.randint(10, 99999)
    add(cases, "02_smoke_workflow", "smoke", [
        "INIT seed={} players=3 dice=2 sides=8".format(seed),
        "ROLL", "ROLL", "ROLL", "ROLL", "ROLL",
        "FILTER order=asc",
        "UNDO", "STATE",
        "EXIT",
    ], "Five turns, an ordered query, rollback and clean exit.")

    add(cases, "03_func_roll_cycle", "functional", [
        "INIT seed=100 players=2 dice=3 sides=6",
        "STATE", "ROLL", "STATE", "ROLL", "STATE",
        "ROLL", "STATE", "ROLL", "STATE",
        "ROLL", "STATE", "ROLL", "STATE",
        "QUIT",
    ], "Exercise turn, round and acting-player progression.")

    add(cases, "04_func_undo_chain", "functional", [
        "INIT seed=2024 players=2 dice=2 sides=6",
        "ROLL", "ROLL", "ROLL", "ROLL",
        "UNDO", "STATS", "UNDO", "UNDO", "STATE", "UNDO", "STATE",
        "FILTER", "QUIT",
    ], "Long rollback chain restores seeds, scores and history depth.")

    add(cases, "05_func_filter_predicates", "functional", [
        "INIT seed=91 players=3 dice=2 sides=10",
        "ROLL", "ROLL", "ROLL", "ROLL", "ROLL", "ROLL", "ROLL", "ROLL",
        "FILTER player=1",
        "FILTER min=8",
        "FILTER max=10",
        "FILTER player=2 min=9 max=14",
        "FILTER player=3 order=desc limit=2",
        "QUIT",
    ], "Cover player, minimum, maximum and compound predicates.")

    add(cases, "06_func_filter_sort_limit", "functional", [
        "INIT seed=555 players=2 dice=2 sides=6",
    ] + ["ROLL"] * 12 + [
        "FILTER order=asc limit=3",
        "FILTER order=desc limit=3",
        "FILTER order=desc",
        "FILTER limit=1",
        "QUIT",
    ], "Total ordering, sequence tie-breaks and top-K limits.")

    add(cases, "07_func_stats_rollup", "functional", [
        "INIT seed=31337 players=3 dice=1 sides=20",
    ] + ["ROLL"] * 9 + [
        "STATS", "FILTER order=desc limit=4", "STATE", "QUIT",
    ], "Overall mean, median, extrema and per-player ranking.")

    add(cases, "08_func_state_transitions", "functional", [
        "STATE",
        "INIT",
        "STATE",
        "ROLL",
        "STATS",
        "INIT seed=8 players=4 dice=2 sides=4",
        "STATE",
        "ROLL", "ROLL",
        "STATE",
        "QUIT",
    ], "Reset transitions clear stale scores and journal entries.")

    add(cases, "09_func_init_defaults", "functional", [
        "INIT",
        "STATE",
        "ROLL", "ROLL", "ROLL",
        "STATE",
        "INIT seed=0 dice=1 sides=2 players=1",
        "ROLL", "ROLL", "STATE", "STATS",
        "QUIT",
    ], "Defaults, zero seed and minimal legal configuration.")

    add(cases, "10_func_roll_math", "functional", [
        "INIT seed=2147483647 players=2 dice=6 sides=20",
        "ROLL", "ROLL", "ROLL", "ROLL",
        "STATS", "STATE",
        "FILTER min=20 order=desc limit=5",
        "QUIT",
    ], "Maximum seed, six dice and twenty-sided arithmetic parity.")

    add(cases, "11_edge_empty", "boundary", [
        "", "   ", "QUIT",
    ], "Blank lines are ignored and an empty session exits cleanly.")

    add(cases, "12_edge_thresholds", "boundary", [
        "INIT seed=17 players=2 dice=2 sides=6",
        "ROLL", "ROLL", "ROLL", "ROLL", "ROLL",
        "ROLL", "ROLL", "ROLL", "ROLL", "ROLL",
        "FILTER max=0",
        "FILTER min=0 max=2",
        "FILTER min=3 max=3",
        "FILTER min=11 max=12",
        "FILTER min=12 max=12",
        "FILTER min=13",
        "FILTER min=13 max=12",
        "STATS",
        "QUIT",
    ], "Inclusive lower and upper threshold sweeps around totals.")

    add(cases, "13_edge_zero_neg_extremes", "boundary", [
        "INIT seed=0 players=1 dice=1 sides=2",
        "ROLL", "STATE",
        "FILTER player=0",
        "FILTER player=-1",
        "FILTER player=1 min=-5 max=9999999",
        "FILTER min=-10 max=-1",
        "FILTER min=2147483647",
        "INIT seed=-1",
        "INIT seed=2147483648",
        "INIT players=0",
        "INIT dice=7",
        "INIT sides=1",
        "INIT sides=21",
        "STATE", "QUIT",
    ], "Zero seed, negative boundaries, integer limits and reset recovery.")

    add(cases, "14_edge_single_and_ties", "boundary", [
        "INIT seed=44 players=1 dice=1 sides=2",
        "STATS",
        "ROLL", "ROLL", "ROLL", "ROLL", "ROLL", "ROLL",
        "STATS",
        "FILTER order=desc limit=1000",
        "STATE",
        "INIT seed=44 players=4 dice=1 sides=2",
        "STATS",
        "ROLL", "ROLL", "ROLL", "ROLL",
        "STATS",
        "QUIT",
    ], "Single-player limits, equal totals and ranked id tie-breaks.")

    add(cases, "15_cf_early_exits", "control_flow", [
        "INIT seed=73 players=2 dice=1 sides=6",
        "ROLL",
        "QUIT",
        "ROLL",
        "STATS",
    ], "QUIT short-circuits all remaining input after one roll.")

    add(cases, "16_cf_loop_continue_break", "control_flow", [
        "INIT seed=808 players=2 dice=2 sides=6",
        "ROLL", "", "ROLL", "FILTER count=2", "ROLL",
        "UNDO", "UNDO", "FILTER player=9", "STATE",
        "ROLL", "ROLL", "STATS", "QUIT extra=1", "STATE", "EXIT",
    ], "Blank-line continue, invalid guards, recovery and final EXIT.")

    add(cases, "17_err_syntax_args", "error_handling", [
        "INIT seed=abc",
        "INIT seed=1 seed=2",
        "INIT mystery=4",
        "INIT seed=12345678901",
        "INIT seed=1bad",
        "ROLL now",
        "STATE extra=1",
        "FILTER order=sideways",
        "FILTER min=abc",
        "FILTER player=1:2",
        "BOGUS",
        "INIT seed=9 players=2 dice=1 sides=6",
        "ROLL", "STATE", "STATS", "QUIT",
    ], "Malformed pairs, duplicates, unknown keys, bad values and recovery.")

    add(cases, "18_err_domain_recovery", "error_handling", [
        "FILTER",
        "STATS",
        "UNDO",
        "ROLL",
        "INIT seed=5 players=99",
        "INIT seed=5 players=2 dice=0",
        "INIT seed=5 players=2 dice=2 sides=6",
        "STATS",
        "UNDO",
        "ROLL", "ROLL", "UNDO", "STATS",
        "FILTER player=3",
        "FILTER min=99 max=1",
        "STATE",
        "QUIT",
    ], "Domain errors preserve state and valid commands recover.")

    stress_seed = RNG.randint(1000, 999999)
    stress = ["INIT seed={} players=4 dice=3 sides=6".format(stress_seed)]
    stress.extend(["ROLL"] * 560)
    for _ in range(10):
        stress.extend(["STATE", "FILTER order=desc limit=5", "STATS", "UNDO"])
    stress.append("QUIT")
    add(cases, "19_stress_scale", "stress", stress,
        "Six hundred deterministic commands over a large roll history.")

    churn = ["INIT seed={} players=3 dice=2 sides=8".format(RNG.randint(1, 999999))]
    for index in range(100):
        player = index % 3 + 1
        churn.extend([
            "ROLL", "ROLL",
            "FILTER player={} order=desc limit=2".format(player),
            "UNDO", "STATE", "STATS",
        ])
    churn.append("QUIT")
    add(cases, "20_stress_adversarial_churn", "stress", churn,
        "Interleaved create, query, rollback and aggregate churn cycles.")
    return cases


def main():
    """Write .in files and a schema-compliant manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    manifest_cases = []
    for case in cases:
        body = case.pop("_body")
        (CASES / (case["id"] + ".in")).write_text(body, encoding="utf-8")
        manifest_cases.append(case)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p175_board_game_dice_tower_simulator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    path = Path(__file__).resolve().parent / "manifest.json"
    path.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(manifest_cases)))


if __name__ == "__main__":
    main()
