"""Deterministic generator for the dice tower semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
MANIFEST = os.path.join(BASE, "manifest.json")
RNG = random.Random(2026)
CASES = []


def add_case(case_id, tag, description, body):
    text = body if isinstance(body, str) else "\n".join(body) + "\n"
    path = os.path.join(CASES_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def smoke_basic():
    return [
        "INIT 6 2 3 42",
        "DROP",
        "STATE",
        "STATS",
        "QUIT",
    ]


def smoke_workflow():
    return [
        "INIT 8 3 2 2026",
        "CONFIG 10 4 5",
        "DROP",
        "QUERY 1",
        "UNDO",
        "STATE",
        "STATS",
    ]


def func_init_config():
    return [
        "INIT 4 1 0 7",
        "STATE",
        "DROP",
        "CONFIG 20 5 10",
        "DROP 2",
        "CONFIG 100 20 6",
        "STATE",
        "DROP 20",
        "QUERY 3",
    ]


def func_drop_variants():
    lines = ["INIT 12 3 4 555", "DROP", "DROP 1", "DROP 5", "DROP 20"]
    lines.append("LIST 0")
    lines.append("STATS")
    lines.append("STATE")
    return lines


def func_query_list():
    lines = ["INIT 10 2 3 90"]
    for _ in range(6):
        lines.append("DROP")
    lines.append("QUERY 1")
    lines.append("QUERY 6")
    lines.append("QUERY 7")
    lines.append("LIST 11")
    lines.append("LIST 0")
    return lines


def func_rank_ties():
    lines = ["INIT 4 2 1 31337"]
    for _ in range(9):
        lines.append("DROP")
    lines.append("RANK 3")
    lines.append("RANK 0")
    lines.append("RANK 100")
    return lines


def func_undo_chain():
    return [
        "INIT 6 2 3 8",
        "DROP",
        "CONFIG 12 4 2",
        "DROP 4",
        "DROP 3",
        "UNDO",
        "UNDO",
        "STATE",
        "UNDO",
        "QUERY 1",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATE",
        "STATS",
    ]


def func_stats_integer():
    lines = ["INIT 6 3 2 424242"]
    for _ in range(5):
        lines.append("DROP")
    lines.append("DROP 1")
    lines.append("STATS")
    lines.append("CONFIG 6 2 0")
    lines.append("DROP 1")
    lines.append("DROP 1")
    lines.append("STATS")
    return lines


def func_distribution():
    lines = ["INIT 3 5 0 11"]
    for _ in range(8):
        lines.append("DROP")
    lines.append("STATS")
    lines.append("DROP 1")
    lines.append("STATS")
    return lines


def func_cross_state():
    return [
        "INIT 20 4 3 999",
        "DROP",
        "RANK 2",
        "CONFIG 6 2 1",
        "DROP 2",
        "QUERY 2",
        "UNDO",
        "LIST 7",
        "STATE",
        "DROP",
        "STATS",
        "RANK 10",
        "UNDO",
        "STATE",
        "STATS",
    ]


def edge_empty():
    return "   \n\n\t\n \n"


def edge_thresholds():
    lines = ["INIT 6 3 0 606"]
    for _ in range(7):
        lines.append("DROP")
    lines.append("LIST 3")
    lines.append("LIST 4")
    lines.append("LIST 18")
    lines.append("LIST 17")
    lines.append("LIST 19")
    lines.append("LIST 100")
    return lines


def edge_zero_neg():
    return [
        "INIT 6 2 3 1",
        "DROP 0",
        "DROP -1",
        "DROP 21",
        "CONFIG 1 2 3",
        "CONFIG 101 2 3",
        "CONFIG 6 0 3",
        "CONFIG 6 21 3",
        "CONFIG 6 2 -1",
        "CONFIG 6 2 11",
        "QUERY 0",
        "QUERY -4",
        "QUERY 99",
        "LIST -100",
        "LIST 0",
        "RANK -2",
        "STATE",
    ]


def edge_ties():
    lines = ["INIT 2 1 0 5"]
    for _ in range(8):
        lines.append("DROP 1")
    lines.append("RANK 8")
    lines.append("STATS")
    lines.append("LIST 1")
    lines.append("LIST 2")
    return lines


def cf_early_exits():
    return [
        "INIT 6 2 3 70",
        "LIST 0",
        "QUIT",
        "DROP",
        "DROP",
        "RANK 1",
    ]


def cf_loops():
    lines = ["INIT 8 2 4 1234"]
    for step in range(12):
        if step % 3 == 0:
            lines.append("DROP")
        elif step % 3 == 1:
            lines.append("DROP 2")
        else:
            lines.append("UNDO")
    lines.append("STATS")
    lines.append("RANK 5")
    lines.append("LIST 9")
    return lines


def err_syntax():
    return [
        "DROP",
        "INIT",
        "INIT 6 2 3",
        "INIT six 2 3 9",
        "INIT 6 2 3 9x",
        "CONFIG 6 2",
        "DROP 1 2",
        "QUERY",
        "QUERY abc",
        "LIST",
        "LIST 1.5",
        "RANK",
        "STATS 1",
        "STATE extra",
        "FLY 3",
        "UNDO",
        "STATS",
    ]


def err_recovery():
    return [
        "INIT 6 2 3 77",
        "DROP 99",
        "DROP 3",
        "QUERY 1",
        "CONFIG 0 2 3",
        "CONFIG 6 2 3",
        "DROP 2",
        "UNDO",
        "UNDO",
        "QUERY 9",
        "LIST 0",
        "RANK 1",
        "STATS",
        "STATE",
    ]


def stress_scale():
    lines = ["INIT 12 3 4 987654321"]
    for _ in range(600):
        pick = RNG.randint(1, 100)
        if pick <= 52:
            if RNG.randint(0, 3) == 0:
                lines.append("DROP %d" % RNG.randint(1, 5))
            else:
                lines.append("DROP")
        elif pick <= 62:
            lines.append("UNDO")
        elif pick <= 72:
            lines.append("STATS")
        elif pick <= 82:
            lines.append("RANK %d" % RNG.randint(0, 12))
        elif pick <= 92:
            lines.append("QUERY %d" % RNG.randint(1, 60))
        elif pick <= 97:
            lines.append("LIST %d" % RNG.randint(0, 30))
        else:
            lines.append("CONFIG %d %d %d" % (RNG.randint(2, 20), RNG.randint(1, 6), RNG.randint(0, 6)))
    lines.append("STATE")
    lines.append("QUIT")
    return lines


def stress_churn():
    lines = ["INIT 9 2 5 314159"]
    for _ in range(320):
        pick = RNG.randint(1, 100)
        if pick <= 34:
            lines.append("DROP %d" % RNG.randint(1, 4))
        elif pick <= 48:
            lines.append("CONFIG %d %d %d" % (RNG.randint(2, 16), RNG.randint(1, 5), RNG.randint(0, 8)))
        elif pick <= 66:
            lines.append("UNDO")
        elif pick <= 76:
            lines.append("QUERY %d" % RNG.randint(1, 40))
        elif pick <= 84:
            lines.append("LIST %d" % RNG.randint(0, 25))
        elif pick <= 92:
            lines.append("RANK %d" % RNG.randint(0, 10))
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return lines


def build():
    os.makedirs(CASES_DIR, exist_ok=True)
    add_case("01_smoke_basic", "smoke", "init, drop, state and stats", smoke_basic())
    add_case("02_smoke_workflow", "smoke", "config, drop, query and undo round trip", smoke_workflow())
    add_case("03_func_init_config", "functional", "init/config extremes and drop sizes", func_init_config())
    add_case("04_func_drop_variants", "functional", "default and explicit drop counts", func_drop_variants())
    add_case("05_func_query_list", "functional", "query by id plus threshold scans", func_query_list())
    add_case("06_func_rank_ties", "functional", "ranking with equal totals and clamped k", func_rank_ties())
    add_case("07_func_undo_chain", "functional", "nested undo restores config and rolls", func_undo_chain())
    add_case("08_func_stats_integer", "functional", "floor mean and lower median", func_stats_integer())
    add_case("09_func_distribution", "functional", "face histogram across drops", func_distribution())
    add_case("10_func_cross_state", "functional", "mixed commands sharing one state", func_cross_state())
    add_case("11_edge_empty", "boundary", "whitespace only stdin exits cleanly", edge_empty())
    add_case("12_edge_thresholds", "boundary", "list threshold equality sweeps", edge_thresholds())
    add_case("13_edge_zero_neg_extremes", "boundary", "zero, negative and oversized arguments", edge_zero_neg())
    add_case("14_edge_single_and_ties", "boundary", "single die rolls and tie ordering", edge_ties())
    add_case("15_cf_early_exits", "control_flow", "quit mid stream and guarded handlers", cf_early_exits())
    add_case("16_cf_loop_continue_break", "control_flow", "alternating drop/undo loop with breaks", cf_loops())
    add_case("17_err_syntax_args", "error_handling", "syntax and arity errors then recovery", err_syntax())
    add_case("18_err_domain_recovery", "error_handling", "domain errors followed by valid commands", err_recovery())
    add_case("19_stress_scale", "stress", "600 interleaved commands at scale", stress_scale())
    add_case("20_stress_adversarial_churn", "stress", "320 adversarial churn transitions", stress_churn())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p106_board_game_dice_tower",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    build()
