"""Generate deterministic semantic-preservation cases for Kingdom Strategist."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")

UNIT = ["infantry", "archer", "cavalry", "siege"]
BUILD = ["farm", "barracks", "market", "quarry", "wall"]
TARGET = ["k1", "k2", "k3", "k4", "k5"]


def case(cid, tag, description, text):
    """One manifest row plus its stdin payload."""
    return {
        "id": cid,
        "tag": tag,
        "description": description,
        "text": text if text.endswith("\n") else text + "\n",
    }


def stress_scale():
    """A long mixed workload with deterministic randomness."""
    rng = random.Random(2026)
    lines = ["INIT 900 700 800 600"]
    for _ in range(620):
        roll = rng.randrange(100)
        if roll < 24:
            lines.append("BUILD %s %d" % (BUILD[rng.randrange(5)], rng.randrange(1, 6)))
        elif roll < 50:
            lines.append("TRAIN %s %d" % (UNIT[rng.randrange(4)], rng.randrange(1, 12)))
        elif roll < 66:
            lines.append("TURN %d" % rng.randrange(1, 4))
        elif roll < 82:
            lines.append("MARCH %s %s %d" % (
                TARGET[rng.randrange(5)], UNIT[rng.randrange(4)],
                rng.randrange(1, 9)))
        elif roll < 90:
            lines.append("UNDO")
        elif roll < 95:
            lines.append("RANK")
        else:
            lines.append("STATS")
    lines.append("STATS")
    return "\n".join(lines)


def stress_churn():
    """Interleaved mutation, rollback and query pressure."""
    rng = random.Random(2026)
    lines = ["INIT 400 300 350 250"]
    for _ in range(360):
        roll = rng.randrange(100)
        if roll < 20:
            lines.append("BUILD %s 2" % BUILD[rng.randrange(5)])
        elif roll < 40:
            lines.append("TRAIN %s %d" % (UNIT[rng.randrange(4)], rng.randrange(3, 25)))
        elif roll < 55:
            lines.append("TURN 2")
        elif roll < 72:
            lines.append("MARCH %s %s %d" % (
                TARGET[rng.randrange(5)], UNIT[rng.randrange(4)],
                rng.randrange(1, 15)))
        elif roll < 88:
            lines.append("UNDO")
        elif roll < 95:
            lines.append("RANK")
        else:
            lines.append("STATS")
    lines.append("RANK")
    return "\n".join(lines)


def build_cases():
    """All 22 cases spanning the six required tags."""
    return [
        case("01_smoke_basic", "smoke", "Initialization, one build, one rank", """INIT 300 200 250 150
BUILD farm 1
RANK
QUIT"""),
        case("02_smoke_workflow", "smoke", "Full build/train/turn/march cycle", """INIT 600 400 500 300
BUILD barracks 2
TRAIN infantry 40
TURN 3
MARCH k1 infantry 20
STATS
UNDO
RANK"""),
        case("03_func_build_costs", "functional", "Multiple building types and budgets", """INIT 500 300 400 200
BUILD farm 2
BUILD market 1
BUILD wall 2
STATS
RANK
BUILD barracks 3
TURN 5
RANK"""),
        case("04_func_train_capacity", "functional", "Capacity ceiling and unit costs", """INIT 1000 500 500 300
BUILD barracks 2
TRAIN infantry 80
TRAIN archer 10
TRAIN cavalry 5
TURN 3
STATS"""),
        case("05_func_tick_production", "functional", "Production, upkeep and starvation decay", """INIT 500 200 400 200
BUILD barracks 4
TRAIN infantry 120
TURN 10
STATS"""),
        case("06_func_march_win", "functional", "Winning battle, loot and vassalization", """INIT 1000 600 500 300
BUILD barracks 5
TRAIN infantry 150
TRAIN archer 50
MARCH k1 infantry 150
RANK
UNDO
MARCH k1 archer 50"""),
        case("07_func_march_lose", "functional", "Defeat against a fortified capital", """INIT 500 300 300 100
TRAIN infantry 30
MARCH k5 infantry 30
STATS"""),
        case("08_func_undo_chain", "functional", "Nested undo restores exact state", """INIT 400 300 300 200
BUILD farm 3
TRAIN infantry 20
TURN 4
UNDO
RANK
UNDO
STATS
UNDO
UNDO"""),
        case("09_func_rank_order", "functional", "Ranking order and score composition", """INIT 0 0 0 0
RANK
BUILD market 1
RANK
TRAIN infantry 5
RANK"""),
        case("10_func_stats_flow", "functional", "Stats across changing world state", """INIT 600 400 500 300
TRAIN infantry 40
BUILD market 2
TURN 6
STATS
TRAIN archer 20
BUILD barracks 1
STATS
RANK"""),
        case("11_edge_empty", "boundary", "Whitespace-only stdin produces no output", "\n \t\n\n"),
        case("12_edge_thresholds", "boundary", "Exact command limits and cap boundaries", """INIT 1000000 1000000 1000000 1000000
BUILD farm 100
TURN 50
TRAIN infantry 500
BUILD farm 1
INIT 1000001 0 0 0
INIT 0 0 0 1000000
BUILD wall 100
TRAIN archer 500
TURN 51
UNDO"""),
        case("13_edge_zero_neg", "boundary", "Zero, negative and empty treasuries", """INIT 0 0 0 0
RANK
STATS
INIT -1 5 5 5
INIT 5 -3 5 5
TRAIN infantry 0
TRAIN infantry -2
BUILD farm 0
MARCH k1 infantry 1
TURN 0"""),
        case("14_edge_single_ties", "boundary", "Single troop moves, ties and rollback", """INIT 10 10 10 10
RANK
STATS
MARCH k1 infantry 1
RANK
UNDO
STATS"""),
        case("15_cf_early_exits", "control_flow", "Pre-init guards and QUIT early exit", """BUILD farm 1
INIT 300 200 200 100
BUILD farm 1
TRAIN infantry abc
TURN 2
QUIT
BUILD farm 50
RANK"""),
        case("16_cf_loop_break", "control_flow", "Long tick loop then repeated undo", """INIT 100 100 100 100
BUILD barracks 2
TRAIN infantry 60
TURN 50
UNDO
UNDO
UNDO
UNDO
UNDO
TURN 7
STATS
RANK
MARCH k1 infantry 1
QUIT"""),
        case("17_err_syntax_args", "error_handling", "Syntax, arity, name and range failures", """FOO
INIT 1 2
INIT a b c d
BUILD
BUILD castle 2
BUILD farm x
TRAIN dragon 1
TRAIN archer -5
TURN
TURN 0
MARCH
MARCH k1 infantry
MARCH k1 infantry 0
UNDO extra
RANK extra
STATS extra"""),
        case("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery", """INIT 5 5 5 5
BUILD farm 3
TRAIN infantry 10
TURN 2
BUILD market 2
TRAIN siege 10
MARCH k1 infantry 10
MARCH k9 infantry 1
MARCH p infantry 1
UNDO
UNDO
UNDO
UNDO
UNDO
RANK"""),
        case("19_stress_scale", "stress", "620 deterministic mixed commands", stress_scale()),
        case("20_stress_churn", "stress", "360 interleaved mutations and queries", stress_churn()),
        case("21_func_terrain", "functional", "Terrain modifiers for cavalry and infantry", """INIT 900 700 800 500
BUILD barracks 6
TRAIN cavalry 60
TRAIN infantry 40
MARCH k2 cavalry 60
STATS
MARCH k3 infantry 40
RANK
MARCH k4 infantry 10
UNDO"""),
        case("22_edge_build_cap", "boundary", "Building total cap and failed-command history", """INIT 1000000 1000000 1000000 1000000
BUILD farm 100
BUILD barracks 50
BUILD farm 1
BUILD wall 30
BUILD quarry 20
UNDO
RANK"""),
    ]


def main():
    """Write .in payloads and the manifest with stable ordering."""
    os.makedirs(CASES, exist_ok=True)
    entries = []
    cases = build_cases()
    for item in cases:
        path = os.path.join(CASES, item["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(item["text"])
        entries.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + item["id"] + ".in",
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p010_kingdom_strategist",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(entries))


if __name__ == "__main__":
    main()
