"""Deterministic generator for the 22-case semantic preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
CASES_LIST = []


def write_case(case_id, tag, lines, description):
    path = os.path.join(CASES, case_id + ".in")
    text = "\n".join(lines)
    if text:
        text += "\n"
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES_LIST.append(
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


def base_routines():
    return [
        "ADD r1 stretch 15 4 60",
        "ADD r2 read 30 3 45",
        "ADD r3 run 45 5 80",
        "ADD r4 journal 20 2 35",
        "ADD r5 meditate 10 4 70",
        "ADD r6 water 5 1 90",
        "ADD r7 study 60 3 50",
        "ADD r8 sleep 480 5 95",
    ]


def case_smoke_basic():
    lines = base_routines()[:4] + ["LIST", "TOP 2", "STATS", "QUIT", "this is ignored"]
    write_case("01_smoke_basic", "smoke", lines, "Four routines, listing, ranking, stats and QUIT")


def case_smoke_workflow():
    lines = [
        "ADD a1 walk 25 3 55",
        "ADD a2 code 90 5 75",
        "LOG a1 OK 25",
        "LOG a2 OK 95",
        "LOG a1 SKIP 0",
        "LIST",
        "SEARCH a",
        "PLAN 120",
        "UNDO",
        "STATS",
        "",
    ]
    write_case("02_smoke_workflow", "smoke", lines, "Add, log, skip, plan, undo and stats workflow")


def case_func_crud():
    lines = base_routines() + [
        "UPD r2 35 4 52",
        "UPD r7 55 4 61",
        "DEL r6",
        "DEL r1",
        "LIST",
        "TOP 5",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST",
    ]
    write_case("03_func_crud_lifecycle", "functional", lines, "Create, update, delete then triple undo restores state")


def case_logging():
    lines = [
        "ADD s1 walk 30 3 50",
        "ADD s2 gym 60 5 85",
        "LOG s1 OK 30",
        "LOG s1 OK 28",
        "LOG s1 OK 31",
        "LOG s1 SKIP 0",
        "LOG s1 OK 30",
        "LOG s2 OK 62",
        "LOG s2 OK 58",
        "LOG s2 SKIP 12",
        "LIST",
        "STATS",
        "TOP 2",
    ]
    write_case("04_func_logging_streaks", "functional", lines, "Streak increments, resets on SKIP and total minutes")


def case_update_delete():
    lines = base_routines() + [
        "UPD r1 1440 5 100",
        "UPD r2 1 1 1",
        "LOG r1 OK 1440",
        "LOG r2 SKIP 0",
        "LIST",
        "SEARCH j",
        "DEL r8",
        "DEL r5",
        "STATS",
        "TOP 10",
        "UNDO",
        "UNDO",
        "LIST",
    ]
    write_case("05_func_update_delete", "functional", lines, "Extreme updates, deletion and undo of deleted rows")


def case_undo_chain():
    lines = [
        "ADD u1 alpha 12 2 40",
        "ADD u2 beta 18 3 60",
        "LOG u1 OK 12",
        "UPD u2 20 4 65",
        "DEL u1",
        "UNDO",
        "UNDO",
        "STATS",
        "UNDO",
        "LIST",
        "TOP 3",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST",
        "STATS",
    ]
    write_case("06_func_undo_chain", "functional", lines, "Deep undo replay with LIST/STATS rolled back one frame")


def case_ranking_ties():
    lines = [
        "ADD t1 same 20 3 50",
        "ADD t2 same 20 3 50",
        "ADD t3 same 10 3 50",
        "ADD t4 same 20 4 40",
        "LOG t1 OK 20",
        "LOG t2 OK 20",
        "LOG t3 SKIP 0",
        "TOP 4",
        "LIST",
        "TOP 2",
        "TOP 1",
    ]
    write_case("07_func_ranking_ties", "functional", lines, "Score ties broken by duration then id ascending")


def case_plan():
    lines = [
        "ADD p1 a 30 5 90",
        "ADD p2 b 20 4 80",
        "ADD p3 c 15 3 70",
        "ADD p4 d 10 2 60",
        "ADD p5 e 60 1 40",
        "PLAN 0",
        "PLAN 5",
        "PLAN 45",
        "PLAN 60",
        "PLAN 65",
        "PLAN 100",
        "PLAN 1440",
        "LOG p2 OK 20",
        "PLAN 45",
        "TOP 5",
    ]
    write_case("08_func_plan_knapsack", "functional", lines, "Capacity sweep over the integer knapsack planner")


def case_search_list():
    lines = base_routines() + [
        "SEARCH a",
        "SEARCH z",
        "SEARCH e",
        "SEARCH stretch",
        "SEARCH STRETCH",
        "SEARCH _",
        "LIST",
        "DEL r3",
        "SEARCH e",
        "LIST",
    ]
    write_case("09_func_search_list", "functional", lines, "Substring search casing and listing order")


def case_stats_cross():
    lines = base_routines() + [
        "LOG r1 OK 15",
        "LOG r2 OK 30",
        "LOG r3 OK 44",
        "LOG r3 OK 46",
        "LOG r4 SKIP 0",
        "LOG r5 OK 10",
        "LOG r6 SKIP 0",
        "LOG r8 OK 470",
        "STATS",
        "TOP 3",
        "PLAN 90",
        "SEARCH e",
    ]
    write_case("10_func_stats_cross", "functional", lines, "Cross command aggregation and mixed ranking")


def case_edge_empty():
    lines = ["", "   ", "\t", "", "LIST", "STATS", "TOP 5", "SEARCH x", "PLAN 0", ""]
    write_case("11_edge_empty", "boundary", lines, "Whitespace and empty stdin produce empty-state lines")


def case_thresholds():
    lines = [
        "ADD e1 min 1 1 1",
        "ADD e2 max 1440 5 100",
        "ADD e3 p5 60 5 50",
        "ADD e4 p1 60 1 50",
        "UPD e1 1440 5 100",
        "LOG e1 OK 1440",
        "LOG e2 SKIP 0",
        "PLAN 1440",
        "PLAN 1439",
        "SEARCH m",
        "STATS",
        "TOP 1",
        "TOP 100",
    ]
    write_case("12_edge_thresholds", "boundary", lines, "Exact domain edges 1/1440, 1/5, 1/100 and budget 1440")


def case_zero_negative():
    lines = [
        "ADD z1 zero 0 3 50",
        "ADD z2 neg -5 3 50",
        "ADD z3 ok 10 0 50",
        "ADD z4 ok 10 6 50",
        "ADD z5 ok 10 3 0",
        "ADD z6 ok 10 3 101",
        "ADD z7 ok 10 3 55",
        "LOG z7 OK -3",
        "LOG z7 SKIP 0",
        "PLAN -1",
        "TOP 0",
        "TOP -2",
        "SEARCH z",
        "STATS",
        "UPD z7 0 3 55",
        "UPD z7 10 3 55",
        "LIST",
    ]
    write_case("13_edge_zero_neg_extremes", "boundary", lines, "Zero and negative arguments rejected then recovery")


def case_single_ties():
    lines = [
        "ADD one solo 7 2 33",
        "TOP 1",
        "TOP 3",
        "PLAN 7",
        "PLAN 6",
        "SEARCH so",
        "STATS",
        "LOG one OK 7",
        "LOG one SKIP 0",
        "LIST",
        "UNDO",
        "LIST",
        "STATS",
    ]
    write_case("14_edge_single_and_ties", "boundary", lines, "Single routine repeated ties and exact fit planning")


def case_early_exits():
    lines = base_routines()[:5] + [
        "TOP 2",
        "QUIT",
        "ADD late late 10 3 50",
        "LIST",
        "STATS",
        "BROKEN",
    ]
    write_case("15_cf_early_exits", "control_flow", lines, "QUIT terminates the stream and later lines are ignored")


def case_loop_flow():
    lines = [
        "ADD c1 cycle 10 3 50",
        "ADD c2 cycle 10 3 50",
        "ADD c3 cycle 10 3 50",
        "LOG c1 OK 10",
        "LOG c2 SKIP 0",
        "LOG c3 OK 10",
        "UNDO",
        "UNDO",
        "LOG c2 SKIP 5",
        "LOG c3 OK 10",
        "SEARCH cycle",
        "TOP 3",
        "STATS",
        "LOG c1 SKIP 0",
        "LOG c1 OK 10",
        "LOG c1 OK 10",
        "TOP 2",
        "PLAN 20",
        "",
    ]
    write_case("16_cf_loop_continue_break", "control_flow", lines, "Alternating OK/SKIP, undo and loop driven scans")


def case_err_syntax():
    lines = [
        "FROB",
        "",
        "ADD",
        "ADD only",
        "ADD a b",
        "ADD a b c d e f",
        "TOP",
        "TOP 1 2",
        "PLAN 1 2",
        "SEARCH",
        "UNDO x",
        "LIST x",
        "STATS x",
        "DEL",
        "LOG",
        "LOG a",
        "UPD",
        "QUIT",
    ]
    write_case("17_err_syntax_args", "error_handling", lines, "Unknown commands and wrong arity before a clean QUIT")


def case_err_domain():
    lines = [
        "ADD d1 name 10 3 50",
        "ADD d1 dup 10 3 50",
        "ADD bad_id! name 10 3 50",
        "ADD d2 bad name! 10 3 50",
        "ADD d3 name 10 3 50",
        "LOG d1 OK 10",
        "LOG missing OK 10",
        "LOG d1 MAYBE 10",
        "UPD d3 0 3 50",
        "UPD d3 10 3 50",
        "DEL nope",
        "UNDO",
        "UNDO",
        "DEL d1",
        "UNDO",
        "LIST",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST",
    ]
    write_case("18_err_domain_recovery", "error_handling", lines, "Domain errors interleaved with valid recovery and undo")


def build_stress_scale(rng):
    lines = []
    live = []
    for i in range(40):
        rid = "s%02d" % i
        live.append(rid)
        lines.append("ADD %s habit%d %d %d %d" % (rid, i, 5 + rng.randrange(120), 1 + rng.randrange(5), 1 + rng.randrange(100)))
    for step in range(560):
        pick = rng.randrange(100)
        rid = live[rng.randrange(len(live))]
        if pick < 32:
            lines.append("LOG %s %s %d" % (rid, "OK" if rng.randrange(4) else "SKIP", rng.randrange(0, 121)))
        elif pick < 46:
            lines.append("UPD %s %d %d %d" % (rid, 5 + rng.randrange(120), 1 + rng.randrange(5), 1 + rng.randrange(100)))
        elif pick < 58:
            lines.append("TOP %d" % (1 + rng.randrange(12)))
        elif pick < 68:
            lines.append("SEARCH %s" % ("habit" if rng.randrange(2) else "1"))
        elif pick < 78:
            lines.append("STATS")
        elif pick < 86:
            lines.append("PLAN %d" % rng.randrange(0, 181))
        elif pick < 94:
            lines.append("UNDO")
        elif pick < 98:
            if len(live) > 6:
                victim = live.pop(rng.randrange(len(live)))
                lines.append("DEL %s" % victim)
        else:
            fresh = "n%03d" % step
            live.append(fresh)
            lines.append("ADD %s fresh%d %d %d %d" % (fresh, step, 5 + rng.randrange(100), 1 + rng.randrange(5), 1 + rng.randrange(100)))
    lines.append("LIST")
    lines.append("STATS")
    return lines


def case_stress_scale():
    rng = random.Random(2026)
    lines = build_stress_scale(rng)
    write_case("19_stress_scale", "stress", lines, "600 deterministic mixed operations over 40+ routines")


def case_stress_churn():
    rng = random.Random(2026)
    lines = []
    live = ["c%d" % i for i in range(12)]
    for rid in live:
        lines.append("ADD %s churn%s 20 3 50" % (rid, rid))
    for step in range(300):
        phase = step % 6
        if phase == 0:
            fresh = "x%03d" % step
            live.append(fresh)
            lines.append("ADD %s tmp%d %d %d %d" % (fresh, step, 5 + rng.randrange(90), 1 + rng.randrange(5), 1 + rng.randrange(100)))
        elif phase == 1:
            lines.append("LOG %s OK %d" % (live[rng.randrange(len(live))], rng.randrange(1, 61)))
        elif phase == 2:
            lines.append("UNDO")
        elif phase == 3:
            if len(live) > 4:
                victim = live.pop(len(live) // 2)
                lines.append("DEL %s" % victim)
            else:
                lines.append("STATS")
        elif phase == 4:
            lines.append("TOP %d" % (1 + rng.randrange(8)))
            lines.append("PLAN %d" % rng.randrange(0, 100))
        else:
            lines.append("SEARCH %s" % ("t" if rng.randrange(2) else "c"))
            lines.append("LIST")
    lines.append("STATS")
    write_case("20_stress_adversarial_churn", "stress", lines, "Interleaved add/log/del/undo/query churn with 300 rounds")


def case_plan_bounds():
    lines = [
        "ADD b1 short 5 5 100",
        "ADD b2 long 700 4 90",
        "ADD b3 mid 300 3 80",
        "PLAN 0",
        "PLAN 1",
        "PLAN 4",
        "PLAN 5",
        "PLAN 6",
        "PLAN 299",
        "PLAN 300",
        "PLAN 305",
        "PLAN 700",
        "PLAN 1000",
        "PLAN 1440",
    ]
    write_case("21_func_plan_bounds", "functional", lines, "Planner exact fit boundaries across three durations")


def case_edge_budget():
    lines = [
        "ADD q1 a 10 1 1",
        "ADD q2 b 10 1 1",
        "ADD q3 c 10 1 1",
        "PLAN 30",
        "PLAN 29",
        "PLAN 20",
        "PLAN 19",
        "PLAN 10",
        "PLAN 9",
        "SEARCH a",
        "SEARCH b",
        "SEARCH q",
        "TOP 3",
        "STATS",
        "DEL q2",
        "PLAN 30",
        "UNDO",
        "PLAN 30",
    ]
    write_case("22_edge_budget_exact", "boundary", lines, "Exact-fit budget selection and deletion rollback")


def main():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    for stale in os.listdir(CASES):
        if stale.endswith(".in") or stale.endswith(".out"):
            os.remove(os.path.join(CASES, stale))
    case_smoke_basic()
    case_smoke_workflow()
    case_func_crud()
    case_logging()
    case_update_delete()
    case_undo_chain()
    case_ranking_ties()
    case_plan()
    case_search_list()
    case_stats_cross()
    case_edge_empty()
    case_thresholds()
    case_zero_negative()
    case_single_ties()
    case_early_exits()
    case_loop_flow()
    case_err_syntax()
    case_err_domain()
    case_stress_scale()
    case_stress_churn()
    case_plan_bounds()
    case_edge_budget()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p483_daily_routine_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES_LIST))


if __name__ == "__main__":
    main()
