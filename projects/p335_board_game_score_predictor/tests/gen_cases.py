"""Deterministic generator for the 22-case semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
RNG = random.Random(2026)

TYPES = ("ARENA", "RACE", "PUZZLE", "COOP")
STRATS = ("AGGR", "BALA", "DEFE", "ADPT")
NAMES = ("Ada", "Bolt", "Cyan", "Dune", "Echo", "Frost", "Gale", "Haze", "Iris", "Jade")


def write_case(cases, case_id, tag, description, lines):
    path = os.path.join(CASES_DIR, case_id + ".in")
    text = "\n".join(lines)
    if text:
        text += "\n"
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    cases.append(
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


def add_line(pid, name, skill, form, exp, strat):
    return "ADD {} {} {} {} {} {}".format(pid, name, skill, form, exp, strat)


def smoke_cases(cases):
    write_case(
        cases, "01_smoke_basic", "smoke",
        "Single roster, prediction and stats after two adds.",
        [
            "INIT 5",
            add_line(1, "Alice", 800, 700, 600, "AGGR"),
            add_line(2, "Bob", 600, 500, 400, "BALA"),
            "PREDICT ARENA 2 1 2",
            "STATS",
            "QUIT",
        ],
    )
    write_case(
        cases, "02_smoke_workflow", "smoke",
        "Full init/add/record/predict/find/stats/undo workflow.",
        [
            "INIT 8",
            add_line(4, "Dune", 720, 640, 500, "ADPT"),
            add_line(2, "Bolt", 480, 610, 380, "AGGR"),
            add_line(9, "Iris", 910, 510, 700, "DEFE"),
            "RECORD 4 ARENA 760",
            "RECORD 2 RACE 520",
            "PREDICT RACE 3 4 2 9",
            "FIND 480 720",
            "STATS",
            "UNDO",
            "STATS",
            "QUIT",
        ],
    )


def functional_cases(cases):
    write_case(
        cases, "03_func_init_add", "functional",
        "Capacity, duplicate ids and listing after repeated adds.",
        [
            "INIT 4",
            add_line(7, "Gale", 650, 500, 420, "BALA"),
            add_line(3, "Cyan", 840, 770, 610, "AGGR"),
            add_line(5, "Echo", 260, 310, 180, "DEFE"),
            add_line(1, "Ada", 990, 880, 940, "ADPT"),
            "ADD 6 Extra 500 500 500 BALA",
            "ADD 3 Copy 100 100 100 DEFE",
            "FIND 0 1000",
            "STATS",
            "QUIT",
        ],
    )
    write_case(
        cases, "04_func_record_adapt", "functional",
        "Residual accumulation and bias adaptation across game types.",
        [
            "INIT 6",
            add_line(2, "Bolt", 700, 500, 400, "AGGR"),
            "RECORD 2 ARENA 900",
            "RECORD 2 ARENA 950",
            "RECORD 2 PUZZLE 300",
            "RECORD 2 COOP 400",
            "PREDICT ARENA 1 2",
            "PREDICT PUZZLE 1 2",
            "STATS",
            "QUIT",
        ],
    )
    write_case(
        cases, "05_func_predict_ranking", "functional",
        "Ranking order across five players with distinct profiles.",
        [
            "INIT 9",
            add_line(11, "Ada", 950, 900, 800, "AGGR"),
            add_line(4, "Dune", 700, 650, 600, "ADPT"),
            add_line(8, "Haze", 520, 480, 500, "BALA"),
            add_line(2, "Bolt", 300, 350, 250, "DEFE"),
            add_line(6, "Frost", 100, 200, 50, "DEFE"),
            "PREDICT ARENA 5 11 4 8 2 6",
            "PREDICT COOP 3 6 2 8",
            "QUIT",
        ],
    )
    write_case(
        cases, "06_func_ties", "functional",
        "Identical profiles tie on score and break by ascending pid.",
        [
            "INIT 6",
            add_line(20, "Jade", 600, 600, 600, "BALA"),
            add_line(3, "Cyan", 600, 600, 600, "BALA"),
            add_line(9, "Iris", 600, 600, 600, "BALA"),
            add_line(1, "Ada", 600, 600, 600, "BALA"),
            "PREDICT ARENA 4 20 9 3 1",
            "PREDICT ARENA 2 20 1",
            "STATS",
            "QUIT",
        ],
    )
    write_case(
        cases, "07_func_find_range", "functional",
        "Inclusive skill range scans including empty and full spans.",
        [
            "INIT 7",
            add_line(5, "Echo", 100, 200, 300, "DEFE"),
            add_line(2, "Bolt", 350, 400, 450, "BALA"),
            add_line(7, "Gale", 500, 550, 600, "AGGR"),
            add_line(1, "Ada", 650, 700, 750, "ADPT"),
            add_line(9, "Iris", 900, 950, 1000, "AGGR"),
            "FIND 350 650",
            "FIND 900 900",
            "FIND 901 1000",
            "FIND 0 1000",
            "FIND 100 0",
            "QUIT",
        ],
    )
    write_case(
        cases, "08_func_stats", "functional",
        "Even-count median, averages, best player and outlier selection.",
        [
            "INIT 10",
            add_line(12, "Jade", 420, 500, 300, "DEFE"),
            add_line(3, "Cyan", 800, 700, 650, "AGGR"),
            add_line(8, "Haze", 610, 520, 480, "ADPT"),
            add_line(1, "Ada", 950, 900, 880, "BALA"),
            add_line(6, "Frost", 250, 340, 210, "DEFE"),
            add_line(15, "Iris", 700, 660, 590, "AGGR"),
            "RECORD 12 ARENA 300",
            "RECORD 3 ARENA 700",
            "RECORD 1 ARENA 990",
            "STATS",
            "QUIT",
        ],
    )
    write_case(
        cases, "09_func_undo_chain", "functional",
        "Nested undo of records and adds replays earlier state.",
        [
            "INIT 5",
            add_line(2, "Bolt", 500, 600, 700, "BALA"),
            add_line(4, "Dune", 800, 700, 600, "AGGR"),
            "RECORD 2 ARENA 850",
            "RECORD 4 ARENA 500",
            "STATS",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS",
            add_line(2, "Bolt", 500, 600, 700, "BALA"),
            "FIND 0 1000",
            "QUIT",
        ],
    )
    write_case(
        cases, "10_func_cross_command", "functional",
        "Undo flips predictions and stats back to the prior snapshot.",
        [
            "INIT 6",
            add_line(1, "Ada", 640, 700, 520, "ADPT"),
            add_line(2, "Bolt", 880, 620, 740, "AGGR"),
            "RECORD 2 ARENA 600",
            "RECORD 2 ARENA 640",
            "PREDICT ARENA 2 1 2",
            "UNDO",
            "PREDICT ARENA 2 1 2",
            "FIND 500 900",
            "STATS",
            "UNDO",
            "UNDO",
            "STATS",
            "QUIT",
        ],
    )
    write_case(
        cases, "21_func_bias_clamp", "functional",
        "Extreme residuals saturate the adaptive bias at plus/minus 100.",
        [
            "INIT 4",
            add_line(1, "Ada", 50, 50, 50, "DEFE"),
            add_line(2, "Bolt", 990, 990, 990, "AGGR"),
            "RECORD 1 ARENA 1000",
            "RECORD 1 RACE 1000",
            "RECORD 1 PUZZLE 1000",
            "RECORD 2 ARENA 0",
            "RECORD 2 RACE 0",
            "RECORD 2 PUZZLE 0",
            "RECORD 2 COOP 0",
            "PREDICT ARENA 1 1",
            "PREDICT ARENA 1 2",
            "PREDICT ARENA 2 1 2",
            "STATS",
            "QUIT",
        ],
    )
    write_case(
        cases, "22_func_ranking_depth", "functional",
        "Crowding penalty activates only from count three upward.",
        [
            "INIT 8",
            add_line(1, "Ada", 800, 800, 800, "AGGR"),
            add_line(2, "Bolt", 400, 500, 600, "BALA"),
            add_line(3, "Cyan", 900, 400, 200, "DEFE"),
            add_line(4, "Dune", 300, 700, 500, "ADPT"),
            "PREDICT ARENA 1 1",
            "PREDICT ARENA 2 1 2",
            "PREDICT ARENA 3 1 2 4",
            "PREDICT ARENA 4 4 3 2 1",
            "PREDICT RACE 3 3 1 2",
            "PREDICT COOP 4 1 2 3 4",
            "QUIT",
        ],
    )


def boundary_cases(cases):
    write_case(
        cases, "11_edge_empty", "boundary",
        "Whitespace-only stdin produces no output and exits zero.",
        ["   ", "\t", "", "   \t   ", "QUIT"],
    )
    write_case(
        cases, "12_edge_thresholds", "boundary",
        "Exact bound hits versus one-past-bound rejections.",
        [
            "INIT 1000",
            add_line(1, "Ada", 0, 0, 0, "DEFE"),
            add_line(2, "Bolt", 1000, 1000, 1000, "AGGR"),
            "RECORD 1 ARENA 0",
            "RECORD 2 ARENA 1000",
            "PREDICT ARENA 1 1",
            "PREDICT ARENA 2 1 2",
            "PREDICT ARENA 3 1 2 1",
            "FIND 0 0",
            "FIND 1000 1000",
            "FIND 0 1000",
            "ADD 3 Cyan 1001 1000 1000 BALA",
            "ADD 4 Dune 1000 1000 1000",
            "STATS",
            "QUIT",
        ],
    )
    write_case(
        cases, "13_edge_zero_neg_extremes", "boundary",
        "Negative literals rejected while zero literals stay valid.",
        [
            "INIT 6",
            "ADD 1 Ada -1 500 500 AGGR",
            "ADD 2 Bolt 500 -5 500 BALA",
            "ADD 4 Dune -0 -0 -0 ADPT",
            add_line(5, "Echo", 0, 0, 0, "DEFE"),
            "RECORD 4 ARENA -0",
            "RECORD 5 COOP -1",
            "RECORD 5 COOP 0",
            "PREDICT ARENA 1 4",
            "PREDICT COOP 1 5",
            "FIND 0 0",
            "STATS",
            "QUIT",
        ],
    )
    write_case(
        cases, "14_edge_single_and_ties", "boundary",
        "Single-player roster, tie ordering and emptying by undo.",
        [
            "INIT 2",
            add_line(9, "Iris", 500, 500, 500, "BALA"),
            "PREDICT ARENA 1 9",
            "PREDICT RACE 1 9",
            add_line(2, "Bolt", 500, 500, 500, "ADPT"),
            "PREDICT ARENA 2 9 2",
            "UNDO",
            "UNDO",
            "STATS",
            "FIND 0 1000",
            "QUIT",
        ],
    )


def control_flow_cases(cases):
    write_case(
        cases, "15_cf_early_exits", "control_flow",
        "Guard clauses for pre-init commands and quit short-circuit.",
        [
            "ADD 1 Ada 500 500 500 AGGR",
            "FIND 0 1000",
            "QUIT",
            "INIT 3",
            "ADD 2 Bolt 600 600 600 BALA",
            "BOGUS 1 2 3",
            "STATS",
            "QUIT",
            "ADD 9 Late 100 100 100 DEFE",
        ],
    )
    write_case(
        cases, "16_cf_loop_continue_break", "control_flow",
        "Blank-line continue handling and repeated undo to empty.",
        [
            "INIT 4",
            "",
            add_line(3, "Cyan", 700, 600, 500, "AGGR"),
            "   ",
            add_line(1, "Ada", 400, 500, 600, "ADPT"),
            "\t",
            "RECORD 3 PUZZLE 900",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS",
            "",
            add_line(5, "Echo", 0, 0, 0, "DEFE"),
            "FIND 700 700",
            "QUIT",
        ],
    )


def error_cases(cases):
    write_case(
        cases, "17_err_syntax_args", "error_handling",
        "Arity, numeric, name, type and unknown-command diagnostics with recovery.",
        [
            "INIT",
            "INIT 3 4",
            "INIT 4",
            "ADD 1 Ada 500 500",
            "ADD 0 Zero 500 500 500 AGGR",
            "ADD 1 Bad!Name 500 500 500 AGGR",
            "ADD 1 Ada 500 500 500 SILLY",
            "ADD 1 Ada 500 500 500 AGGR",
            "RECORD 1 CHESS 500",
            "RECORD 1 ARENA abc",
            "RECORD 1 ARENA",
            "PREDICT ARENA 3 1",
            "PREDICT ARENA 0 1",
            "PREDICT ARENA x 1",
            "FIND 500",
            "FIND 900 100",
            "NOPE",
            "PREDICT ARENA 1 1",
            "QUIT",
        ],
    )
    write_case(
        cases, "18_err_domain_recovery", "error_handling",
        "Domain violations followed by valid recovery commands.",
        [
            "INIT 0",
            "INIT 3",
            "ADD 1 Ada 500 500 500 AGGR",
            "ADD 2 Bolt 500 500 500 BALA",
            "ADD 3 Cyan 500 500 500 DEFE",
            "ADD 4 Dune 500 500 500 ADPT",
            "ADD 1 Again 500 500 500 ADPT",
            "RECORD 9 ARENA 500",
            "RECORD 1 ARENA 1001",
            "RECORD 1 ARENA -2",
            "UNDO",
            "UNDO",
            "ADD 4 Dune 500 500 500 ADPT",
            "RECORD 4 COOP 1000",
            "PREDICT COOP 4 1 2 3 4",
            "STATS",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS",
            "QUIT",
        ],
    )


def stress_cases(cases):
    lines = ["INIT 300"]
    roster = []
    pid = 1
    for slot in range(80):
        skill = RNG.randrange(0, 1001)
        form = RNG.randrange(0, 1001)
        exp = RNG.randrange(0, 1001)
        strat = STRATS[RNG.randrange(0, 4)]
        lines.append(add_line(pid, NAMES[slot % 10] + str(slot), skill, form, exp, strat))
        roster.append(pid)
        pid += 1
    for step in range(320):
        chosen = roster[RNG.randrange(0, len(roster))]
        gtype = TYPES[RNG.randrange(0, 4)]
        actual = RNG.randrange(0, 1001)
        lines.append("RECORD {} {} {}".format(chosen, gtype, actual))
    for block in range(9):
        count = RNG.randrange(1, 9)
        picked = []
        while len(picked) < count:
            candidate = roster[RNG.randrange(0, len(roster))]
            if candidate not in picked:
                picked.append(candidate)
        gtype = TYPES[RNG.randrange(0, 4)]
        lines.append("PREDICT {} {} {}".format(gtype, count, " ".join(str(v) for v in picked)))
        if block % 2 == 0:
            lines.append("FIND {} {}".format(120, 880))
    lines.extend(["STATS", "UNDO", "UNDO", "UNDO", "STATS"])
    lines.append("QUIT")
    write_case(cases, "19_stress_scale", "stress",
               "Six hundred deterministic roster, record and prediction commands.",
               lines)

    churn = ["INIT 120"]
    active = []
    known = []
    next_pid = 1
    depth = 0
    steps = 460
    for step in range(steps):
        roll = RNG.randrange(0, 100)
        if roll < 30 or not active:
            strat = STRATS[RNG.randrange(0, 4)]
            churn.append(add_line(next_pid, "P" + str(next_pid), RNG.randrange(0, 1001),
                                  RNG.randrange(0, 1001), RNG.randrange(0, 1001), strat))
            active.append(next_pid)
            known.append(next_pid)
            next_pid += 1
            depth += 1
        elif roll < 78:
            chosen = active[RNG.randrange(0, len(active))]
            gtype = TYPES[RNG.randrange(0, 4)]
            churn.append("RECORD {} {} {}".format(chosen, gtype, RNG.randrange(0, 1001)))
            depth += 1
        elif roll < 88 and depth > 0:
            churn.append("UNDO")
            depth -= 1
        else:
            if active:
                count = RNG.randrange(1, min(5, len(active)) + 1)
                picked = []
                while len(picked) < count:
                    candidate = active[RNG.randrange(0, len(active))]
                    if candidate not in picked:
                        picked.append(candidate)
                gtype = TYPES[RNG.randrange(0, 4)]
                churn.append("PREDICT {} {} {}".format(gtype, count,
                                                       " ".join(str(v) for v in picked)))
            else:
                churn.append("STATS")
        if step % 37 == 0:
            churn.append("STATS")
    churn.extend(["FIND 0 1000", "STATS", "QUIT"])
    write_case(cases, "20_stress_adversarial_churn", "stress",
               "Interleaved add, record, undo, predict and stats churn.",
               churn)


def main():
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    cases = []
    smoke_cases(cases)
    functional_cases(cases)
    boundary_cases(cases)
    control_flow_cases(cases)
    error_cases(cases)
    stress_cases(cases)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p335_board_game_score_predictor",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote {} cases".format(len(cases)))


if __name__ == "__main__":
    main()
