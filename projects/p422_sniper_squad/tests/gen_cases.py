"""Deterministic generator for the Sniper Squad semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(2026)
RIFLES = ["M40", "AWM", "SR25", "TAC50"]
CASES_LIST = []


def write_case(cid, tag, lines, description):
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    body = "\n".join(lines)
    if body:
        body += "\n"
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w") as handle:
        handle.write(body)
    CASES_LIST.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def case_basic():
    write_case(
        "01_smoke_basic",
        "smoke",
        [
            "INIT OP_BLUE 4 100",
            "SPAWN 1 Ghost 700 3 120",
            "SPAWN 2 Viper 1200 2 90",
            "STATUS 1",
            "SHOT 2 AWM 3",
            "STATS",
            "QUIT",
        ],
        "Init, spawn two targets, inspect one, fire once and report stats.",
    )


def case_workflow():
    write_case(
        "02_smoke_workflow",
        "smoke",
        [
            "INIT MISSION_K9 5 250",
            "SPAWN 10 Raven 480 2 160",
            "SPAWN 11 Ghost 910 4 110",
            "SPAWN 12 Viper 1350 1 80",
            "SHOT 10 SR25 -2",
            "SHOT 11 M40 6",
            "RANK 2",
            "QUERY 0 5000",
            "STATS",
            "UNDO",
            "STATUS 11",
            "STATS",
            "QUIT",
        ],
        "Full workflow: spawn, shots, ranking, range scan, stats, undo replay.",
    )


def case_init_spawn():
    write_case(
        "03_func_init_spawn",
        "functional",
        [
            "SPAWN 1 Ghost 500 2 100",
            "INIT ALPHA 3 40",
            "INIT BETA 3 40",
            "SPAWN 1 Ghost 500 2 100",
            "SPAWN 1 Ghost 600 2 100",
            "SPAWN 2 Viper 900 4 100",
            "SPAWN 3 Raven 300 1 100",
            "SPAWN 4 Talon 2200 5 100",
            "SPAWN 5 Wolf 100 3 100",
            "QUERY 0 9999",
            "STATS",
            "STATUS 2",
        ],
        "INIT guard and duplicate/capacity enforcement on SPAWN.",
    )


def case_shot_resolution():
    write_case(
        "04_func_shot_resolution",
        "functional",
        [
            "INIT RANGE_DAY 6 0",
            "SPAWN 1 Alpha 550 1 240",
            "SPAWN 2 Bravo 700 2 240",
            "SPAWN 3 Charlie 1300 3 240",
            "SPAWN 4 Delta 1600 5 240",
            "SPAWN 5 Echo 2400 4 240",
            "SHOT 1 SR25 0",
            "SHOT 1 SR25 8",
            "SHOT 2 M40 0",
            "SHOT 2 M40 -20",
            "SHOT 3 AWM 4",
            "SHOT 4 TAC50 -9",
            "SHOT 5 TAC50 20",
            "SHOT 5 AWM -20",
            "SHOT 5 SR25 0",
            "STATS",
        ],
        "Wind, distance penalty, priority bonus and rifle accuracy across all four rifles.",
    )


def case_kill():
    write_case(
        "05_func_kill_and_dead",
        "functional",
        [
            "INIT HARD_TARGET 4 60",
            "SPAWN 7 Ghost 700 4 45",
            "SPAWN 8 Viper 350 1 30",
            "SHOT 7 AWM 0",
            "SHOT 7 AWM 0",
            "SHOT 7 AWM 0",
            "SHOT 8 SR25 1",
            "SHOT 8 SR25 1",
            "STATUS 7",
            "STATUS 8",
            "STATS",
            "UNDO",
            "UNDO",
            "SHOT 8 SR25 0",
            "STATS",
        ],
        "Kill bonus, hp clamping, DEAD_TARGET guard and undo of lethal shots.",
    )


def case_query():
    write_case(
        "06_func_query_ranges",
        "functional",
        [
            "INIT SCAN_GRID 8 0",
            "SPAWN 9 Wolf 400 2 100",
            "SPAWN 3 Raven 400 1 100",
            "SPAWN 5 Ghost 250 4 100",
            "SPAWN 6 Viper 900 3 100",
            "SPAWN 2 Talon 1500 5 100",
            "QUERY 250 400",
            "QUERY 0 5000",
            "QUERY 401 899",
            "QUERY 900 900",
            "QUERY 1500 1500",
            "SHOT 6 M40 2",
            "QUERY 900 1500",
        ],
        "Range scan inclusivity, empty results and distance/id ordering ties.",
    )


def case_rank():
    write_case(
        "07_func_rank_ties",
        "functional",
        [
            "INIT BOARD 8 0",
            "SPAWN 4 Alpha 600 1 200",
            "SPAWN 1 Bravo 600 1 200",
            "SPAWN 6 Charlie 600 1 200",
            "SPAWN 2 Delta 700 5 200",
            "RANK 3",
            "SHOT 6 AWM 0",
            "SHOT 2 M40 0",
            "SHOT 1 SR25 0",
            "RANK 5",
            "RANK 1",
            "STATS",
        ],
        "Score ranking with identifier tie-break and top-K truncation.",
    )


def case_undo():
    write_case(
        "08_func_undo_stack",
        "functional",
        [
            "INIT ROLLBACK 5 30",
            "UNDO",
            "SPAWN 1 Ghost 500 3 100",
            "UNDO",
            "QUERY 0 1000",
            "UNDO",
            "SPAWN 2 Viper 900 2 100",
            "SHOT 2 AWM 1",
            "SHOT 2 AWM 1",
            "UNDO",
            "UNDO",
            "STATUS 2",
            "STATS",
            "RANK 2",
            "UNDO",
            "QUERY 0 5000",
        ],
        "LIFO undo of spawn and shot records, empty-stack guard, replay consistency.",
    )


def case_stats():
    write_case(
        "09_func_stats_median",
        "functional",
        [
            "INIT ANALYTICS 6 77",
            "SPAWN 1 Alpha 550 1 100",
            "SPAWN 2 Bravo 800 2 100",
            "SPAWN 3 Charlie 1100 3 100",
            "SPAWN 4 Delta 1700 4 100",
            "SHOT 1 SR25 0",
            "STATS",
            "SHOT 2 M40 0",
            "STATS",
            "SHOT 3 AWM -3",
            "STATS",
            "SHOT 4 TAC50 6",
            "STATS",
        ],
        "Integer mean, lower/average median, hit-rate basis points across 1-4 shots.",
    )


def case_cross_state():
    write_case(
        "10_func_cross_state",
        "functional",
        [
            "INIT CROSSFIRE 5 15",
            "SPAWN 1 Ghost 640 4 80",
            "SPAWN 2 Viper 1200 2 150",
            "SPAWN 3 Raven 320 1 60",
            "SHOT 3 SR25 -4",
            "SHOT 1 AWM 2",
            "SHOT 2 M40 11",
            "QUERY 600 1300",
            "STATUS 2",
            "RANK 3",
            "UNDO",
            "RANK 3",
            "UNDO",
            "UNDO",
            "STATS",
            "SHOT 3 SR25 -4",
            "STATS",
            "QUIT",
        ],
        "Interleaved mutations and queries keep store, history and analytics coherent.",
    )


def case_empty():
    write_case(
        "11_edge_empty",
        "boundary",
        ["", "   ", "\t", "", "QUIT", "  "],
        "Blank and whitespace-only input produces no output and exits cleanly.",
    )


def case_thresholds():
    write_case(
        "12_edge_thresholds",
        "boundary",
        [
            "INIT LIMITS 4 0",
            "SPAWN 1 Edge 550 1 200",
            "SHOT 1 SR25 5",
            "SHOT 1 SR25 6",
            "SHOT 1 SR25 -5",
            "SPAWN 2 Rim 600 3 200",
            "SHOT 2 SR25 0",
            "SHOT 2 SR25 -20",
            "SPAWN 3 Far 5000 5 200",
            "SHOT 3 TAC50 20",
            "SPAWN 4 Near 1 1 200",
            "SHOT 4 SR25 0",
            "STATS",
        ],
        "Exact hit threshold 55 vs 53, wind bounds and extreme distance penalties.",
    )


def case_extremes():
    write_case(
        "13_edge_zero_neg_extremes",
        "boundary",
        [
            "INIT EXTREME 3 0",
            "SPAWN 1000000 Ghost 5000 5 1",
            "SPAWN 999999 Viper 1 1 500",
            "SHOT 999999 AWM -20",
            "SHOT 999999 AWM 20",
            "SHOT 1000000 SR25 -20",
            "SHOT 1000000 SR25 20",
            "STATUS 1000000",
            "STATUS 999999",
            "QUERY 0 0",
            "QUERY 5000 5000",
            "RANK 3",
            "STATS",
        ],
        "Identifier extremes, hp 1 vs 500, negative wind and out-of-range distances.",
    )


def case_single_ties():
    write_case(
        "14_edge_single_and_ties",
        "boundary",
        [
            "INIT SINGLETON 1 5",
            "SPAWN 1 Solo 900 1 200",
            "SHOT 1 SR25 0",
            "SHOT 1 SR25 0",
            "STATS",
            "RANK 1",
            "QUERY 900 900",
            "STATUS 1",
            "SHOT 1 SR25 0",
            "STATS",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS",
        ],
        "Capacity one, single-target ranking and total unwinding of the history stack.",
    )


def case_early_exits():
    write_case(
        "15_cf_early_exits",
        "control_flow",
        [
            "QUIT now",
            "STATS",
            "UNDO",
            "QUERY 0 100",
            "RANK 1",
            "INIT GUARD_DAY 2 10",
            "SPAWN 1 Ghost 700 2 50",
            "SHOT 1 AWM 0",
            "SHOT 1 AWM 0",
            "SHOT 1 AWM 0",
            "SPAWN 1 Ghost 800 2 50",
            "SPAWN 2 Viper 300 5 50",
            "SPAWN 3 Raven 300 1 50",
            "QUERY 0 5000",
            "QUIT",
        ],
        "Guard clauses short-circuit before init, duplicate ids, full capacity and dead targets.",
    )


def case_loop_flow():
    write_case(
        "16_cf_loop_continue_break",
        "control_flow",
        [
            "INIT NIGHT_RAID 6 45",
            "SPAWN 1 Alpha 300 1 120",
            "",
            "spawn 2 bravo 750 2 120",
            "SPAWN 3 charlie 1500 3 120",
            "shot 1 SR25 0",
            "",
            "SHOT 2 AWM 12",
            "shot 3 TAC50 0",
            "SHOT 1 SR25 0",
            "SHOT 1 SR25 0",
            "QUERY 200 400",
            "QUERY 400 700",
            "SHOT 2 AWM 0",
            "SHOT 2 AWM 0",
            "RANK 6",
            "STATS",
            "UNDO",
            "UNDO",
            "UNDO",
            "QUERY 0 5000",
            "STATS",
            "QUIT",
        ],
        "Lowercase verbs, blank lines, empty query windows and alternating hit/miss branches.",
    )


def case_syntax():
    write_case(
        "17_err_syntax_args",
        "error_handling",
        [
            "INIT",
            "INIT BAD_NAME! 3 0",
            "INIT GOOD_DAY 3 0",
            "SPAWN 1",
            "SPAWN one Ghost 500 2 100",
            "SPAWN 01 Ghost 500 2 100",
            "SPAWN +1 Ghost 500 2 100",
            "SPAWN 2 Gh@st 500 2 100",
            "SPAWN 2 Ghost 500 2 100",
            "SHOT 2",
            "SHOT 2 LASER 0",
            "SHOT 2 AWM abc",
            "QUERY 1",
            "QUERY 10 ten",
            "RANK",
            "STATUS",
            "STATS extra",
            "BOGUS 1 2",
            "QUERY 0 5000",
            "STATS",
            "QUIT",
        ],
        "Arity, leading-zero, sign, name, rifle and integer syntax errors followed by recovery.",
    )


def case_domain():
    write_case(
        "18_err_domain_recovery",
        "error_handling",
        [
            "INIT TIGHT 2 0",
            "SPAWN 1 Ghost 500 2 100",
            "SPAWN 1 Viper 500 2 100",
            "SPAWN 2 Viper 0 2 100",
            "SPAWN 3 Raven 5001 2 100",
            "SPAWN 4 Talon 500 6 100",
            "SPAWN 5 Wolf 500 0 100",
            "SPAWN 6 Echo 500 2 0",
            "SPAWN 7 Foxtrot 500 2 501",
            "SPAWN 8 Delta 500 2 100",
            "SPAWN 9 Nine 500 2 100",
            "SPAWN 20 Twenty 500 2 100",
            "SPAWN 21 Twentyone 500 2 100",
            "SHOT 99 AWM 0",
            "SHOT 1 AWM 25",
            "SHOT 1 AWM -25",
            "QUERY 900 100",
            "QUERY -5 100",
            "RANK 0",
            "RANK 201",
            "STATS",
            "QUERY 0 5000",
            "QUIT",
        ],
        "Domain range failures, duplicate id, capacity overflow and post-error recovery.",
    )


def case_scale():
    lines = ["INIT BIG_OP 200 500"]
    ids = []
    for i in range(1, 161):
        dist = 1 + (i * 31) % 5000
        prio = 1 + i % 5
        hp = 1 + (i * 17) % 500
        name = "T" + str(i)
        lines.append("SPAWN %d %s %d %d %d" % (i, name, dist, prio, hp))
        ids.append(i)
    for step in range(320):
        tid = ids[RNG.randrange(len(ids))]
        rifle = RIFLES[RNG.randrange(len(RIFLES))]
        wind = RNG.randint(-20, 20)
        lines.append("SHOT %d %s %d" % (tid, rifle, wind))
        if step % 40 == 39:
            lines.append("STATS")
        elif step % 13 == 0:
            lines.append("QUERY %d %d" % (0, 1000 + step))
        elif step % 17 == 0:
            lines.append("RANK 4")
        elif step % 29 == 0:
            lines.append("UNDO")
    lines.append("QUERY 0 5000")
    lines.append("RANK 10")
    lines.append("STATS")
    lines.append("QUIT")
    write_case(
        "19_stress_scale",
        "stress",
        lines,
        "160 spawns and 320 shots with periodic queries, rankings, undos and stats.",
    )


def case_churn():
    lines = ["INIT CHURN 40 25"]
    live = []
    next_id = 1
    for step in range(430):
        mode = RNG.randrange(10)
        if mode < 3 and next_id <= 300:
            dist = RNG.randint(1, 5000)
            prio = RNG.randint(1, 5)
            hp = RNG.randint(1, 300)
            lines.append("SPAWN %d S%d %d %d %d" % (next_id, next_id, dist, prio, hp))
            live.append(next_id)
            next_id += 1
        elif mode < 7 and live:
            tid = live[RNG.randrange(len(live))]
            rifle = RIFLES[RNG.randrange(len(RIFLES))]
            wind = RNG.randint(-20, 20)
            lines.append("SHOT %d %s %d" % (tid, rifle, wind))
        elif mode == 7:
            lines.append("UNDO")
        elif mode == 8 and live:
            lo = RNG.randint(0, 3000)
            lines.append("QUERY %d %d" % (lo, lo + RNG.randint(0, 2500)))
        else:
            lines.append("STATS" if mode == 9 else "RANK %d" % RNG.randint(1, 5))
    lines.append("STATS")
    lines.append("QUIT")
    write_case(
        "20_stress_adversarial_churn",
        "stress",
        lines,
        "Interleaved spawn, shot, undo, query, rank and stats churn for 430 rounds.",
    )


def main():
    case_basic()
    case_workflow()
    case_init_spawn()
    case_shot_resolution()
    case_kill()
    case_query()
    case_rank()
    case_undo()
    case_stats()
    case_cross_state()
    case_empty()
    case_thresholds()
    case_extremes()
    case_single_ties()
    case_early_exits()
    case_loop_flow()
    case_syntax()
    case_domain()
    case_scale()
    case_churn()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p422_sniper_squad",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(os.path.join(HERE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(CASES_LIST)


if __name__ == "__main__":
    total = main()
    print("generated", total, "cases")
