"""Deterministic case generator for the Data Frequency Analyzer suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RND = random.Random(7777)
CASES_LIST = []


def add_case(case_id, tag, lines, description):
    """Write one .in file plus an empty .out slot for oracle recording."""
    name = case_id + ".in"
    with open(os.path.join(CASES, name), "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    with open(os.path.join(CASES, case_id + ".out"), "w", encoding="utf-8") as handle:
        handle.write("")
    CASES_LIST.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def basic_smoke():
    return [
        "REGISTER alpha Alpha",
        "ADD alpha 5",
        "ADD alpha 3",
        "ADD alpha 5",
        "FREQ alpha",
        "STATS alpha",
        "INSPECT alpha",
        "EXIT",
    ]


def workflow_smoke():
    values = [4, -2, 4, 7, 7, 1]
    lines = ["REGISTER sales Sales"]
    for value in values:
        lines.append("ADD sales {}".format(value))
    lines.extend(
        [
            "FREQ sales",
            "LEADERBOARD sales 3",
            "FILTER sales -2 4",
            "ROLLBACK 1",
            "STATS sales",
            "QUIT",
        ]
    )
    return lines


def register_inspect():
    lines = [
        "REGISTER reg_a Alpha",
        "REGISTER reg_b Beta",
        "REGISTER reg_c Gamma",
        "INSPECT reg_a",
        "INSPECT reg_b",
        "ADD reg_b 6",
        "ADD reg_b 2",
        "INSPECT reg_b",
        "REGISTER reg_b Duplicate",
        "REGISTER reg_d Delta",
        "INSPECT reg_d",
        "STATS reg_b",
    ]
    return lines


def leaderboard_share():
    values = [11, 11, 11, 11, 7, 7, 7, 3, 3, 9]
    lines = ["REGISTER lb Board"]
    for value in values:
        lines.append("ADD lb {}".format(value))
    lines.extend(["LEADERBOARD lb 2", "LEADERBOARD lb 4", "LEADERBOARD lb 64", "FREQ lb"])
    return lines


def stats_even():
    values = [-4, 7, 7, 1, -4, 9]
    lines = ["REGISTER even Even"]
    for value in values:
        lines.append("ADD even {}".format(value))
    lines.extend(["STATS even", "STATS even", "FILTER even 1 7"])
    return lines


def ordered_values():
    values = [2, 1, 2, 3, 1, 2]
    lines = ["REGISTER ord Order"]
    for value in values:
        lines.append("ADD ord {}".format(value))
    lines.extend(["FREQ ord", "LEADERBOARD ord 2", "INSPECT ord"])
    return lines


def tie_break():
    values = [9, -4, 0, 9, -4, 0, 5, 5, 5, -4]
    lines = ["REGISTER ties Ties"]
    for value in values:
        lines.append("ADD ties {}".format(value))
    lines.extend(["FREQ ties", "STATS ties", "LEADERBOARD ties 4"])
    return lines


def even_median():
    values = [-5, 2, 8, 4, -9, 6]
    lines = ["REGISTER med Median"]
    for value in values:
        lines.append("ADD med {}".format(value))
    lines.extend(["STATS med", "FILTER med -5 4", "LEADERBOARD med 6"])
    return lines


def odd_negative():
    values = [-7, -2, -9, -4]
    lines = ["REGISTER odd Odd"]
    for value in values:
        lines.append("ADD odd {}".format(value))
    lines.extend(["STATS odd", "FILTER odd -9 -4", "FREQ odd"])
    return lines


def filter_ranges():
    values = [-10, -5, 0, 3, 5, 10, 15]
    lines = ["REGISTER flt Flt"]
    for value in values:
        lines.append("ADD flt {}".format(value))
    lines.extend(
        [
            "FILTER flt 0 0",
            "FILTER flt -100 -50",
            "FILTER flt 100 200",
            "FILTER flt -5 5",
            "FILTER flt 5 5",
        ]
    )
    return lines


def rollback_chain():
    lines = [
        "REGISTER chain Chain",
        "ADD chain 1",
        "ADD chain 2",
        "ADD chain 3",
        "REGISTER side Side",
        "ADD side 8",
        "INSPECT chain",
        "ROLLBACK 3",
        "INSPECT chain",
        "INSPECT side",
        "ADD chain 4",
        "ROLLBACK 0",
        "ROLLBACK 50",
        "INSPECT chain",
    ]
    return lines


def edge_empty():
    lines = [
        "REGISTER empty Empty",
        "FREQ empty",
        "STATS empty",
        "FILTER empty 0 10",
        "LEADERBOARD empty 3",
        "INSPECT empty",
        "ADD empty 0",
        "STATS empty",
    ]
    return lines


def edge_thresholds():
    lines = [
        "REGISTER edge Edge",
        "ADD edge -1000000000",
        "ADD edge 1000000000",
        "ADD edge 0",
        "FILTER edge -1000000000 1000000000",
        "FILTER edge 0 0",
        "LEADERBOARD edge 1",
        "LEADERBOARD edge 64",
        "LEADERBOARD edge 65",
        "ROLLBACK 0",
        "ROLLBACK 1001",
        "STATS edge",
    ]
    return lines


def edge_extremes():
    values = [0, -1, -999999999, 0, -450000000, -1]
    lines = ["REGISTER ext Ext"]
    for value in values:
        lines.append("ADD ext {}".format(value))
    lines.extend(["STATS ext", "FREQ ext", "LEADERBOARD ext 2", "FILTER ext -450000000 -1"])
    return lines


def single_ties():
    lines = [
        "REGISTER solo Solo",
        "ADD solo 7",
        "STATS solo",
        "FREQ solo",
        "LEADERBOARD solo 1",
        "REGISTER pair Pair",
        "ADD pair 3",
        "ADD pair 1",
        "ADD pair 2",
        "ADD pair 1",
        "ADD pair 2",
        "STATS pair",
    ]
    return lines


def early_exit():
    lines = [
        "EXIT now",
        "REGISTER live Live",
        "ADD live 3",
        "",
        "   ",
        "STATS live",
        "QUIT",
        "ADD live 4",
        "FREQ live",
    ]
    return lines


def loop_flow():
    values = [-3, 0, 3, 6, 9, -6, 12]
    lines = ["REGISTER flow Flow"]
    for value in values:
        lines.append("ADD flow {}".format(value))
    for low, high in ((0, 6), (3, 3), (-6, -3), (7, 9)):
        lines.append("FILTER flow {} {}".format(low, high))
        if low == high:
            lines.append("LEADERBOARD flow 2")
        else:
            lines.append("FREQ flow")
    lines.extend(["ROLLBACK 2", "STATS flow", "INSPECT flow"])
    return lines


def error_syntax():
    lines = [
        "REGISTER",
        "REGISTER onlyone",
        "REGISTER Bad UPPER",
        "REGISTER ok Good",
        "REGISTER ok Again",
        "ADD ok",
        "ADD ok 1 2",
        "ADD missing 5",
        "ADD ok 1000000001",
        "ADD ok -1000000001",
        "ADD ok 12x",
        "LEADERBOARD ok",
        "LEADERBOARD ok 0",
        "LEADERBOARD ok 999",
        "FILTER ok 5",
        "FILTER ok 9 2",
        "ROLLBACK abc",
        "ROLLBACK -1",
        "NOPE 1 2",
        "ADD ok 42",
        "STATS ok",
    ]
    return lines


def error_recovery():
    lines = [
        "REGISTER rec Rec",
        "STATS ghost",
        "FREQ ghost",
        "INSPECT ghost",
        "STATS rec",
        "FILTER rec 0 5",
        "ADD rec 4",
        "ADD rec 4",
        "ADD rec -1",
        "STATS rec",
        "REGISTER rec Dup",
        "ROLLBACK 1",
        "INSPECT rec",
        "ADD rec 100",
        "ROLLBACK 2",
        "INSPECT rec",
        "FREQ rec",
    ]
    return lines


def stress_scale():
    lines = ["REGISTER bulk Bulk", "REGISTER aux Aux"]
    for index in range(640):
        dataset = "bulk" if index % 4 else "aux"
        lines.append("ADD {} {}".format(dataset, RND.randint(-60, 60)))
        if index % 100 == 50:
            lines.append("FREQ " + dataset)
            lines.append("STATS " + dataset)
        if index % 120 == 90:
            lines.append("FILTER bulk -20 20")
        if index % 160 == 30:
            lines.append("LEADERBOARD aux 5")
    lines.extend(["ROLLBACK 5", "STATS bulk", "FREQ aux", "INSPECT bulk", "INSPECT aux"])
    return lines


def stress_churn():
    lines = ["REGISTER c0 C0", "REGISTER c1 C1", "REGISTER c2 C2"]
    for index in range(460):
        dataset = "c{}".format(index % 3)
        phase = index % 12
        if phase in (0, 1):
            lines.append("ADD {} {}".format(dataset, RND.randint(-9, 9)))
        elif phase == 2:
            lines.append("ROLLBACK 1")
        elif phase == 3:
            lines.append("ADD {} {}".format(dataset, RND.randint(-9, 9)))
        elif phase == 4:
            lines.append("REGISTER tmp{} T{}".format(index, index))
        elif phase == 5:
            lines.append("ROLLBACK 2")
        elif phase == 6:
            lines.append("FREQ " + dataset)
        elif phase == 7:
            lines.append("LEADERBOARD {} 3".format(dataset))
        elif phase == 8:
            lines.append("STATS " + dataset)
        elif phase == 9:
            lines.append("FILTER {} -4 4".format(dataset))
        elif phase == 10:
            lines.append("ROLLBACK 0")
        else:
            lines.append("INSPECT " + dataset)
    lines.extend(["ROLLBACK 4", "INSPECT c0", "STATS c1"])
    return lines


def build():
    """Assemble the full tagged case set and manifest."""
    add_case("01_smoke_basic", "smoke", basic_smoke(), "register/add/freq/stats/inspect")
    add_case("02_smoke_workflow", "smoke", workflow_smoke(), "end-to-end workflow with quit")
    add_case("03_func_register_inspect", "functional", register_inspect(), "register, inspect and duplicate ids")
    add_case("04_func_add_ordering", "functional", ordered_values(), "add ordering and frequency sort")
    add_case("05_func_freq_ties", "functional", tie_break(), "frequency ties by value ascending")
    add_case("06_func_leaderboard_share", "functional", leaderboard_share(), "leaderboard shares and clamping")
    add_case("07_func_stats_even", "functional", stats_even(), "even-count median and mean truncation")
    add_case("08_func_stats_odd", "functional", odd_negative(), "negative odd median and mean truncation")
    add_case("09_func_filter_ranges", "functional", filter_ranges(), "range bucket sweep")
    add_case("10_func_rollback_chain", "functional", rollback_chain(), "nested register/add rollback")
    add_case("11_edge_empty", "boundary", edge_empty(), "empty dataset semantics")
    add_case("12_edge_thresholds", "boundary", edge_thresholds(), "value, k and rollback limits")
    add_case("13_edge_zero_neg_extremes", "boundary", edge_extremes(), "zero and negative extremes")
    add_case("14_edge_single_and_ties", "boundary", single_ties(), "single observation and mode ties")
    add_case("15_cf_early_exits", "control_flow", early_exit(), "exit guards and blank-line skipping")
    add_case("16_cf_loop_continue_break", "control_flow", loop_flow(), "branching filter/loop flow")
    add_case("17_err_syntax_args", "error_handling", error_syntax(), "syntax, arity and bounds errors")
    add_case("18_err_domain_recovery", "error_handling", error_recovery(), "missing ids then recovery")
    add_case("19_stress_scale", "stress", stress_scale(), "640 deterministic observations")
    add_case("20_stress_adversarial_churn", "stress", stress_churn(), "interleaved churn and rollback")
    manifest = {
        "schema_version": "2.0",
        "task_id": "p380_data_frequency_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    os.makedirs(CASES, exist_ok=True)
    build()
    print("generated {} cases".format(len(CASES_LIST)))
