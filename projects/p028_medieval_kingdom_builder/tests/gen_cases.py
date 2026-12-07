"""Deterministic semantic-preservation corpus for the kingdom engine.

Writes tests/cases/*.in and tests/manifest.json. Run from any directory;
every path is resolved relative to this file. The oracle outputs are
recorded separately by smoke_runner.py --record-oracle.
"""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
TASK_ID = "p028_medieval_kingdom_builder"

RNG = random.Random(2026)
CASES = []


def add(case_id, tag, description, lines):
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "description": description,
            "text": "\n".join(lines) + "\n",
        }
    )


def build_smoke():
    add(
        "01_smoke_basic",
        "smoke",
        "Initialize a kingdom, raise three structures and print every view.",
        [
            "INIT 200 60 200",
            "BUILD keep castle",
            "BUILD granary farm",
            "BUILD bazaar market",
            "STATE",
            "LIST",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "02_smoke_workflow",
        "smoke",
        "Build, advance ticks, upgrade, rank and roll back one transition.",
        [
            "INIT 300 100 250",
            "BUILD keep castle",
            "BUILD wheat farm",
            "BUILD coin market",
            "TICK 5",
            "UPGRADE wheat",
            "TICK 7",
            "STATE",
            "RANK 3",
            "UNDO",
            "STATE",
            "QUIT",
        ],
    )


def build_functional():
    add(
        "03_func_build_types",
        "functional",
        "One building of every type: costs, canonical type report and scores.",
        [
            "INIT 500 200 400",
            "BUILD c1 castle",
            "BUILD f1 farm",
            "BUILD m1 market",
            "BUILD n1 mine",
            "BUILD b1 barracks",
            "STATE",
            "RANK 9",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "04_func_upgrade_chain",
        "functional",
        "Escalating upgrade prices up to level five, then the cap error.",
        [
            "INIT 5000 2000 5000",
            "BUILD keep castle",
            "UPGRADE keep",
            "UPGRADE keep",
            "UPGRADE keep",
            "UPGRADE keep",
            "UPGRADE keep",
            "RANK 1",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "05_func_demolish_refund",
        "functional",
        "Refunds floor half of total investment, including odd values.",
        [
            "INIT 200 100 200",
            "BUILD farm1 farm",
            "UPGRADE farm1",
            "BUILD mine1 mine",
            "UPGRADE mine1",
            "BUILD bar1 barracks",
            "DEMOLISH farm1",
            "DEMOLISH mine1",
            "DEMOLISH bar1",
            "STATE",
            "LIST",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "06_func_tick_events",
        "functional",
        "Harvest and raid branches across ticks seven, eleven and twenty-two.",
        [
            "INIT 600 300 600",
            "BUILD keep castle",
            "UPGRADE keep",
            "UPGRADE keep",
            "BUILD wheat farm",
            "BUILD mint market",
            "BUILD pit mine",
            "BUILD camp barracks",
            "TICK 1",
            "STATE",
            "TICK 6",
            "STATE",
            "TICK 4",
            "STATE",
            "TICK 11",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "07_func_undo_replay",
        "functional",
        "Four rollbacks replay earlier states, then the stack runs dry.",
        [
            "INIT 400 120 400",
            "BUILD keep castle",
            "BUILD wheat farm",
            "BUILD mint market",
            "TICK 2",
            "UPGRADE wheat",
            "DEMOLISH mint",
            "UNDO",
            "STATE",
            "UNDO",
            "STATE",
            "UNDO",
            "STATE",
            "UNDO",
            "UNDO",
            "STATE",
            "QUIT",
        ],
    )
    add(
        "08_func_rank_ties",
        "functional",
        "Equal scores fall back to ascending names; rank limits zero and large.",
        [
            "INIT 900 400 900",
            "BUILD farm_a farm",
            "BUILD farm_b farm",
            "BUILD mine_a mine",
            "BUILD mine_b mine",
            "BUILD bar_a barracks",
            "BUILD bar_b barracks",
            "RANK 0",
            "RANK 2",
            "RANK 10",
            "STATE",
            "QUIT",
        ],
    )
    add(
        "09_func_stats_aggregates",
        "functional",
        "Aggregate levels, integer mean and per-type report with mixed levels.",
        [
            "INIT 1200 600 1200",
            "BUILD keep castle",
            "UPGRADE keep",
            "UPGRADE keep",
            "BUILD wheat_a farm",
            "UPGRADE wheat_a",
            "BUILD wheat_b farm",
            "BUILD mint market",
            "BUILD camp barracks",
            "TICK 3",
            "STATS",
            "RANK 3",
            "QUIT",
        ],
    )
    add(
        "10_func_cross_state",
        "functional",
        "Interleaved economy: tick income funds upgrades then demolitions.",
        [
            "INIT 100 40 100",
            "BUILD wheat farm",
            "BUILD mint market",
            "TICK 8",
            "UPGRADE mint",
            "TICK 4",
            "BUILD keep castle",
            "DEMOLISH wheat",
            "TICK 7",
            "STATE",
            "STATS",
            "UNDO",
            "STATE",
            "QUIT",
        ],
    )
    add(
        "11_func_mixed_economy",
        "functional",
        "Balanced economy over twenty ticks exercises long-run aggregation.",
        [
            "INIT 2000 800 2000",
            "BUILD k1 castle",
            "BUILD f1 farm",
            "BUILD f2 farm",
            "BUILD m1 market",
            "BUILD m2 market",
            "BUILD n1 mine",
            "BUILD b1 barracks",
            "TICK 20",
            "STATE",
            "STATS",
            "RANK 7",
            "LIST",
            "QUIT",
        ],
    )


def build_boundary():
    add(
        "12_edge_empty",
        "boundary",
        "Only blank and whitespace lines: no protocol output at all.",
        ["", "   ", "\t", "  \t  ", ""],
    )
    add(
        "13_edge_thresholds",
        "boundary",
        "Exact affordability, one-short failures and tick/rank limit sweeps.",
        [
            "INIT 40 0 30",
            "BUILD keep castle",
            "BUILD spare farm",
            "INIT 39 0 30",
            "BUILD keep castle",
            "INIT 50 0 40",
            "BUILD keep castle",
            "UPGRADE keep",
            "INIT 90 0 70",
            "BUILD keep castle",
            "UPGRADE keep",
            "UPGRADE keep",
            "TICK 1",
            "TICK 1000",
            "TICK 1001",
            "TICK 0",
            "STATE",
            "RANK 0",
            "RANK 1",
            "RANK 1000",
            "QUIT",
        ],
    )
    add(
        "14_edge_zero_neg_extremes",
        "boundary",
        "Zero resources, extreme values and signed or malformed integers.",
        [
            "INIT 0 0 0",
            "BUILD a1 castle",
            "STATE",
            "STATS",
            "TICK 1",
            "INIT 1000000000 1000000000 1000000000",
            "BUILD rich market",
            "INIT +10 20 30",
            "INIT -5 20 30",
            "INIT 0x10 20 30",
            "INIT 10.5 20 30",
            "INIT 1000000001 0 0",
            "INIT 1000000000 1000000000 1000000000",
            "STATE",
            "QUIT",
        ],
    )
    add(
        "15_edge_single_and_ties",
        "boundary",
        "One building, identical-score ties and a single-entry rank.",
        [
            "INIT 200 100 200",
            "BUILD only mine",
            "STATE",
            "RANK 1",
            "LIST",
            "STATS",
            "INIT 900 500 900",
            "BUILD mix_a mine",
            "BUILD mix_b mine",
            "BUILD mix_c barracks",
            "BUILD mix_d barracks",
            "RANK 4",
            "STATS",
            "QUIT",
        ],
    )
    add(
        "16_edge_capacity",
        "boundary",
        "Sixty-four structures fill the cap; the sixty-fifth returns RANGE.",
        ["INIT 1000000 1000000 1000000"]
        + ["BUILD f%02d farm" % i for i in range(1, 65)]
        + [
            "BUILD overflow farm",
            "STATS",
            "RANK 3",
            "DEMOLISH f01",
            "BUILD refill farm",
            "STATE",
            "QUIT",
        ],
    )


def build_control_flow():
    add(
        "17_cf_early_exits",
        "control_flow",
        "Guards fire before INIT, empty kingdoms reject queries, QUIT stops input.",
        [
            "STATE",
            "LIST",
            "RANK",
            "STATS",
            "BUILD ghost castle",
            "TICK 2",
            "UNDO",
            "INIT 100 50 100",
            "STATE",
            "LIST",
            "RANK 0",
            "UNDO",
            "BUILD a1 farm",
            "STATE extra",
            "TICK",
            "RANK 1 extra",
            "QUIT",
            "STATE",
            "BUILD after castle",
        ],
    )
    add(
        "18_cf_loop_break_continue",
        "control_flow",
        "Long tick loops hit harvest, raid, starvation and repeated bad rows.",
        [
            "INIT 300 100 300",
            "BUILD keep castle",
            "BUILD wheat farm",
            "BUILD camp barracks",
            "TICK 7",
            "TICK 4",
            "TICK 11",
            "DEMOLISH wheat",
            "TICK 7",
            "TICK 11",
            "BUILD bad! farm",
            "TICK 3",
            "BUILD wheat farm",
            "TICK 5",
            "STATE",
            "STATS",
            "QUIT",
        ],
    )


def build_errors():
    add(
        "19_err_syntax_args",
        "error_handling",
        "Unknown commands, arity faults, illegal names and non-numeric fields.",
        [
            "PING",
            "BUILD",
            "BUILD x",
            "BUILD x dragon",
            "BUILD Upper castle",
            "BUILD bad-name farm",
            "BUILD this_name_is_far_too_long farm",
            "BUILD a1 farm extra",
            "INIT",
            "INIT 10",
            "INIT 10 20",
            "INIT 10 20 30 40",
            "INIT ten 20 30",
            "UPGRADE",
            "UPGRADE no_such",
            "DEMOLISH no_such",
            "TICK",
            "TICK two",
            "UNDO now",
            "STATE now",
            "RANK -1",
            "STATS total",
            "INIT 100 50 100",
            "BUILD a1 farm",
            "STATE",
            "QUIT",
        ],
    )
    add(
        "20_err_domain_recovery",
        "error_handling",
        "Every domain error is followed by a valid command that recovers.",
        [
            "INIT 100 50 100",
            "BUILD a1 farm",
            "BUILD a1 market",
            "DEMOLISH a1",
            "DEMOLISH a1",
            "BUILD b1 castle",
            "UPGRADE b1",
            "UPGRADE b1",
            "UPGRADE b1",
            "UPGRADE b1",
            "UPGRADE b1",
            "INIT 5000 200 5000",
            "BUILD b1 castle",
            "UPGRADE b1",
            "UPGRADE b1",
            "UPGRADE b1",
            "UPGRADE b1",
            "UPGRADE b1",
            "BUILD cheap farm",
            "TICK 999999",
            "UNDO",
            "STATE",
            "INIT 20 10 20",
            "BUILD b1 castle",
            "STATE",
            "QUIT",
        ],
    )


def stress_scale():
    lines = ["INIT 100000 100000 100000"]
    for i in range(650):
        roll = RNG.randrange(100)
        if roll < 35:
            lines.append("BUILD s%03d %s" % (i % 80, "castle farm market mine barracks".split()[RNG.randrange(5)]))
        elif roll < 55:
            lines.append("UPGRADE s%03d" % RNG.randrange(80))
        elif roll < 62:
            lines.append("DEMOLISH s%03d" % RNG.randrange(80))
        elif roll < 72:
            lines.append("TICK %d" % RNG.randrange(1, 12))
        elif roll < 78:
            lines.append("STATE")
        elif roll < 84:
            lines.append("RANK %d" % RNG.randrange(0, 6))
        elif roll < 90:
            lines.append("STATS")
        elif roll < 95:
            lines.append("UNDO")
        else:
            lines.append("LIST")
    lines.append("STATE")
    return lines


def stress_churn():
    lines = ["INIT 10000 5000 10000"]
    for i in range(520):
        roll = RNG.randrange(100)
        slot = i % 10
        if roll < 30:
            lines.append("BUILD c%02d %s" % (slot, "castle farm market mine barracks".split()[RNG.randrange(5)]))
        elif roll < 50:
            lines.append("UPGRADE c%02d" % RNG.randrange(10))
        elif roll < 62:
            lines.append("DEMOLISH c%02d" % RNG.randrange(10))
        elif roll < 74:
            lines.append("UNDO")
        elif roll < 82:
            lines.append("TICK %d" % RNG.randrange(1, 5))
        elif roll < 88:
            lines.append("RANK %d" % RNG.randrange(0, 4))
        elif roll < 94:
            lines.append("STATE")
        else:
            lines.append("STATS")
    lines.append("LIST")
    lines.append("STATE")
    return lines


def build_stress():
    add("21_stress_scale", "stress", "650 generated commands over a growing economy.", stress_scale())
    add("22_stress_churn", "stress", "520 churn commands mixing add/update/delete/undo/query.", stress_churn())


def main():
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for case in CASES:
        in_file = "cases/%s.in" % case["id"]
        with open(os.path.join(HERE, in_file), "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        entries.append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": in_file,
                "out_file": "cases/%s.out" % case["id"],
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": case["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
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
