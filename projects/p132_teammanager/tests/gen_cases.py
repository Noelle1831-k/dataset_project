"""Deterministic generator for the TeamManager semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
ROLES = ("gk", "def", "mid", "fwd")
CASES = []


def add(cid, tag, description, lines):
    text = "".join(line + "\n" for line in lines)
    path = os.path.join(CASES_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append(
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


def roster(prefix, count, skill, salary):
    lines = []
    for i in range(count):
        role = ROLES[i % len(ROLES)]
        lines.append("SIGN %s%d %s %d %d" % (prefix, i + 1, role, skill, salary))
    return lines


def case_01():
    lines = ["INIT 120000 6"]
    lines += roster("s", 5, 55, 400)
    lines += [
        "MATCH 20",
        "MATCH 30",
        "TRAIN s3 8",
        "QUERY all",
        "STATS",
        "STATE",
    ]
    add("01_smoke_basic", "smoke", "init, recruit five players, two matches and a full listing", lines)


def case_02():
    lines = ["INIT 90000 5"]
    lines += roster("w", 4, 60, 500)
    lines += [
        "TRAIN w1 5",
        "MATCH 24",
        "QUERY top 3",
        "MATCH 12",
        "RELEASE w2",
        "QUERY role mid",
        "STATS",
        "UNDO",
        "STATE",
    ]
    add("02_smoke_workflow", "smoke", "end-to-end workflow with training, matches, release and undo", lines)


def case_03():
    lines = ["INIT 4000 3"]
    lines += roster("r", 3, 50, 800)
    lines += [
        "SIGN r1 fwd 60 700",
        "SIGN r4 def 40 500",
        "QUERY all",
        "RELEASE r2",
        "SIGN r5 gk 65 300",
        "SIGN r6 mid 65 1000",
        "QUERY all",
        "QUERY role gk",
    ]
    add("03_func_recruit_roster", "functional", "signing fees, duplicate guard, roster cap and replacement", lines)


def case_04():
    lines = ["INIT 20000 4"]
    lines += roster("t", 3, 40, 200)
    lines += [
        "TRAIN t1 10",
        "TRAIN t1 10",
        "TRAIN t1 20",
        "TRAIN t1 19",
        "TRAIN t1 1",
        "TRAIN t2 20",
        "QUERY all",
        "STATS",
    ]
    add("04_func_training_curve", "functional", "training cost ladder, fatigue growth and skill ceiling", lines)


def case_05():
    lines = ["INIT 100000 5"]
    lines += [
        "SIGN a7 fwd 70 501",
        "SIGN a8 mid 70 999",
        "SIGN a9 def 70 1000",
        "SIGN a1 gk 70 1",
        "RELEASE a7",
        "RELEASE a8",
        "RELEASE a9",
        "RELEASE a1",
        "QUERY all",
        "STATS",
    ]
    add("05_func_release_refund", "functional", "integer half-salary refunds for odd and even wages", lines)


def case_06():
    lines = ["INIT 60000 5"]
    lines += ["SIGN g1 gk 10 100", "SIGN d1 def 10 100", "SIGN f1 fwd 10 100"]
    lines += ["MATCH 7", "STATS"]
    lines += ["INIT 60000 5"]
    lines += ["SIGN g1 gk 10 100", "SIGN d1 def 10 100", "SIGN f1 fwd 10 100"]
    lines += ["MATCH 6", "STATS"]
    lines += ["INIT 60000 5"]
    lines += ["SIGN g1 gk 10 100", "SIGN d1 def 10 100", "SIGN f1 fwd 10 100"]
    lines += ["MATCH 8", "STATS"]
    add("06_func_match_outcomes", "functional", "exact draw, win and loss thresholds of the match engine", lines)


def case_07():
    lines = ["INIT 30000 4"]
    lines += roster("u", 3, 45, 300)
    lines += [
        "TRAIN u1 5",
        "RELEASE u2",
        "MATCH 18",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY all",
        "STATE",
    ]
    add("07_func_undo_stack", "functional", "four-deep undo replay restores the pre-history state", lines)


def case_08():
    lines = ["INIT 150000 8"]
    lines += [
        "SIGN k1 gk 88 900",
        "SIGN k2 def 65 800",
        "SIGN k3 mid 65 700",
        "SIGN k4 fwd 99 600",
        "SIGN k5 mid 40 500",
        "QUERY role mid",
        "QUERY min 66",
        "QUERY min 99",
        "QUERY top 3",
        "QUERY top 1",
    ]
    add("08_func_query_filters", "functional", "role filter, skill floor sweep and top-k ranking", lines)


def case_09():
    lines = ["INIT 200000 9"]
    lines += [
        "SIGN z3 fwd 50 100",
        "SIGN z1 fwd 50 100",
        "SIGN z2 fwd 50 100",
        "SIGN y1 mid 66 100",
        "SIGN y2 mid 66 100",
        "SIGN x1 gk 99 100",
        "TRAIN z1 1",
        "QUERY top 6",
        "QUERY top 2",
    ]
    add("09_func_ranking_ties", "functional", "tie-breaking by skill then ascending identifier", lines)


def case_10():
    lines = ["INIT 120000 7"]
    lines += roster("q", 6, 51, 450)
    lines += ["TRAIN q2 3", "MATCH 30", "STATS", "QUERY all", "STATS"]
    add("10_func_stats_aggregation", "functional", "integer means, max skill, power total and role counts", lines)


def case_11():
    lines = []
    add("11_edge_empty", "boundary", "empty stdin with no command produces no output", lines)
    add("11b_edge_blank", "boundary", "whitespace-only lines are ignored", ["", "   ", "\t", "  \t ", ""])


def case_12():
    lines = ["INIT 3 1", "SIGN e1 fwd 1 1", "SIGN e2 mid 50 1"]
    lines += ["INIT 100000 2", "SIGN e1 fwd 1 500", "SIGN e2 mid 99 500", "SIGN e3 def 40 500"]
    lines += ["INIT 100000 3", "SIGN e1 fwd 94 500", "TRAIN e1 5", "TRAIN e1 1", "TRAIN e1 20"]
    lines += ["INIT 100000 30", "SIGN e31 gk 50 100", "MATCH 4", "QUERY min 0", "QUERY top 30", "QUERY top 31"]
    add("12_edge_thresholds", "boundary", "inclusive boundaries for budget, roster, skill and train delta", lines)


def case_13():
    lines = [
        "INIT -5 4",
        "INIT 100 0",
        "INIT 100 31",
        "INIT 0 2",
        "SIGN n1 fwd 0 100",
        "SIGN n2 fwd 100 100",
        "SIGN n3 fwd +50 100",
        "SIGN n4 fwd 50 -100",
        "SIGN n5 fwd 50 100000",
        "TRAIN n3 -1",
        "TRAIN n3 21",
        "TRAIN n3 9999999999999",
        "MATCH -3",
        "MATCH 0",
        "MATCH 101",
        "QUERY min -1",
        "QUERY top 0",
        "QUERY min 0",
        "STATS",
    ]
    add("13_edge_zero_neg_extremes", "boundary", "signed, zero, oversized and out-of-range numeric arguments", lines)


def case_14():
    lines = ["INIT 0 30", "UNDO", "STATS", "QUERY all", "QUERY top 1", "STATE"]
    lines += ["INIT 1000 1", "SIGN solo fwd 99 1", "MATCH 99", "QUERY top 1", "STATS", "RELEASE solo"]
    lines += ["QUERY all", "STATS", "MATCH 1", "UNDO", "UNDO"]
    add("14_edge_single_and_ties", "boundary", "single-player club, empty roster and repeated undo on one entry", lines)


def case_15():
    lines = ["INIT 5000 2"]
    lines += ["SIGN p1 gk 50 100", "UNDO", "QUERY all"]
    lines += ["SIGN p2 def 50 100", "QUIT", "SIGN p3 fwd 90 100", "STATS"]
    add("15_cf_early_exits", "control_flow", "QUIT stops the stream and trailing commands never run", lines)


def case_16():
    lines = ["INIT 60000 4"]
    for i in range(1, 9):
        lines.append("SIGN c%d %s %d 150" % (i, ROLES[i % 4], 30 + i))
        if i % 3 == 0:
            lines.append("TRAIN c%d %d" % (i, i))
        lines.append("QUERY top 2")
    lines += ["RELEASE c2", "RELEASE c5", "RELEASE c9", "QUERY all", "MATCH 9", "STATS", "UNDO", "STATS"]
    add("16_cf_loop_continue_break", "control_flow", "repeated interleaved blocks with releases and ranking rescans", lines)


def case_17():
    lines = [
        "init 50000 3",
        "SIGN",
        "SIGN a",
        "SIGN a fwd",
        "SIGN a fwd 50",
        "SIGN a fwd 50 500 extra",
        "SIGN a striker 50 500",
        "SIGN bad!id fwd 50 500",
        "SIGN this_identifier_is_way_too_long fwd 50 500",
        "TRAIN",
        "TRAIN a",
        "RELEASE",
        "MATCH",
        "MATCH a",
        "QUERY",
        "QUERY role",
        "QUERY role striker",
        "QUERY min",
        "QUERY top",
        "QUERY topp 3",
        "QUERY all extra",
        "STATS extra",
        "STATE extra",
        "UNDO extra",
        "INIT 1 2 3",
        "NOPE",
        "   ",
    ]
    add("17_err_syntax_args", "error_handling", "arity, type, identifier and mode syntax errors on every command", lines)


def case_18():
    lines = ["INIT 900 3", "UNDO", "RELEASE ghost", "TRAIN ghost 3", "MATCH 10"]
    lines += ["SIGN f1 fwd 80 200", "SIGN f2 mid 80 200", "SIGN f3 def 80 200", "SIGN f4 gk 80 500"]
    lines += ["SIGN f1 mid 10 100", "TRAIN f1 30", "SIGN f5 gk 70 400"]
    lines += ["MATCH 5", "QUERY all", "UNDO", "QUERY all", "STATS"]
    add("18_err_domain_recovery", "error_handling", "domain failures each followed by a successful recovery command", lines)


def build_stress_scale(rng):
    lines = ["INIT 5000000 30"]
    live = []
    for i in range(1, 31):
        pid = "a%02d" % i
        lines.append("SIGN %s %s %d %d" % (pid, ROLES[i % 4], rng.randint(30, 90), rng.randint(200, 2500)))
        live.append(pid)
    counter = 31
    for step in range(660):
        op = rng.randint(0, 5)
        if op == 0 and live:
            who = live[rng.randint(0, len(live) - 1)]
            lines.append("TRAIN %s %d" % (who, rng.randint(1, 12)))
        elif op == 1:
            lines.append("MATCH %d" % rng.randint(1, 100))
        elif op == 2:
            lines.append("QUERY top %d" % rng.randint(1, 8))
        elif op == 3:
            lines.append("QUERY role %s" % ROLES[step % 4])
        elif op == 4 and live:
            who = live.pop(rng.randint(0, len(live) - 1))
            lines.append("RELEASE %s" % who)
        else:
            pid = "n%03d" % counter
            counter += 1
            lines.append("SIGN %s %s %d %d" % (pid, ROLES[counter % 4], rng.randint(25, 95), rng.randint(150, 3000)))
            live.append(pid)
    lines.append("STATS")
    return lines


def build_stress_churn(rng):
    lines = ["INIT 2000000 20"]
    live = []
    counter = 1
    for step in range(600):
        op = rng.randint(0, 8)
        if op <= 1:
            pid = "c%03d" % counter
            counter += 1
            lines.append("SIGN %s %s %d %d" % (pid, ROLES[counter % 4], rng.randint(20, 98), rng.randint(100, 4000)))
            live.append(pid)
        elif op <= 3 and live:
            who = live[rng.randint(0, len(live) - 1)]
            lines.append("TRAIN %s %d" % (who, rng.randint(1, 15)))
        elif op == 4 and live:
            who = live.pop(rng.randint(0, len(live) - 1))
            lines.append("RELEASE %s" % who)
        elif op == 5:
            lines.append("MATCH %d" % rng.randint(1, 100))
        elif op == 6:
            lines.append("UNDO")
        elif op == 7:
            lines.append("QUERY %s" % ("all" if step % 2 == 0 else "top 4"))
        else:
            lines.append("STATS")
    lines += ["QUERY all", "STATE", "STATS"]
    return lines


def main():
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    case_01()
    case_02()
    case_03()
    case_04()
    case_05()
    case_06()
    case_07()
    case_08()
    case_09()
    case_10()
    case_11()
    case_12()
    case_13()
    case_14()
    case_15()
    case_16()
    case_17()
    case_18()
    rng = random.Random(2026)
    add("19_stress_scale", "stress", "691 deterministic commands spanning sign, train, match and query", build_stress_scale(rng))
    add("20_stress_adversarial_churn", "stress", "600 interleaved mutations, undo and statistics over a churning roster", build_stress_churn(rng))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p132_teammanager",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(CASES))


if __name__ == "__main__":
    main()
