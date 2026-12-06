"""Deterministic generator for the 22 case semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")


def build_01():
    return ["INIT 40 25", "SPAWN alpha 12 3 15", "SPAWN bravo 30 2 40",
            "SPAWN charlie 7 5 0", "STATE", "QUERY targets", "BEST", "QUIT"]


def build_02():
    return ["INIT 60 30", "SPAWN A1 5 4 10", "SPAWN A2 8 2 5",
            "MOVE 5", "STRIKE A1", "STATE", "STATS", "UNDO", "STATE", "QUIT"]


def build_03():
    return ["INIT 80 40", "SPAWN mB 30 2 10", "SPAWN mA 30 2 10",
            "SPAWN mC 10 5 0", "SPAWN mD 0 1 100", "SPAWN mE 80 3 60",
            "QUERY targets", "RANK 4", "STATE"]


def build_04():
    return ["INIT 100 40", "SPAWN s1 50 3 20", "MOVE 10", "SNEAK 10",
            "MOVE 5", "QUERY pos", "STATE", "SNEAK -20", "MOVE 100",
            "MOVE 5", "SNEAK 3", "STATE", "QUERY reach"]


def build_05():
    return ["INIT 120 60", "SPAWN k1 10 3 10", "SPAWN k2 12 5 90",
            "SPAWN k3 13 1 0", "SPAWN k4 40 4 40", "MOVE 10", "STRIKE k1",
            "STRIKE k2", "STRIKE k2", "STRIKE k4", "MOVE 2", "STRIKE k3",
            "STATE", "STATS"]


def build_06():
    return ["INIT 50 30", "SPAWN u1 20 3 10", "MOVE 8", "MOVE 8",
            "STRIKE u1", "STATE", "UNDO", "STATE", "UNDO", "UNDO", "UNDO",
            "UNDO", "UNDO", "STATE", "HISTORY"]


def build_07():
    return ["INIT 90 35", "SPAWN q1 4 2 0", "SPAWN q2 6 3 30",
            "SPAWN q3 7 1 5", "SPAWN q4 40 5 50", "MOVE 3", "QUERY reach",
            "QUERY targets", "QUERY pos", "QUERY tiles", "STRIKE q2",
            "QUERY dead", "QUERY dead", "QUERY reach", "QUERY bogus"]


def build_08():
    return ["INIT 50 20", "SPAWN r1 10 5 0", "SPAWN r2 10 5 0",
            "SPAWN r3 0 1 0", "SPAWN r4 49 1 0", "SPAWN r5 25 5 100",
            "RANK 1", "RANK 3", "RANK 5", "RANK 100", "BEST"]


def build_09():
    return ["INIT 200 50", "SPAWN a1 10 1 0", "SPAWN a2 20 2 10",
            "SPAWN a3 30 2 20", "SPAWN a4 40 4 40", "SPAWN a5 50 5 100",
            "STATS", "MOVE 20", "STRIKE a2", "STATS", "STATE", "RANK 3"]


def build_10():
    return ["INIT 100 45", "SPAWN x1 4 2 0", "MOVE 4", "STRIKE x1",
            "SPAWN x2 30 5 30", "MOVE 26", "STRIKE x2", "SNEAK 5",
            "SPAWN x3 35 1 90", "STRIKE x3", "STATS", "QUERY targets",
            "RANK 2", "BEST", "UNDO", "STATE", "UNDO", "QUERY dead",
            "HISTORY", "STATE"]


def build_11():
    return ["", "   ", "\t", "  \t  ", "", "\t\t\t", "   "]


def build_12():
    return ["INIT 20 12", "SPAWN h1 11 1 0", "SPAWN h2 4 5 100",
            "SPAWN h3 14 5 100", "SPAWN h4 15 5 100", "MOVE 11",
            "STRIKE h1", "STRIKE h2", "STRIKE h3", "STRIKE h4", "UNDO",
            "STATE", "INIT 20 11", "SPAWN z1 11 1 0", "MOVE 11",
            "STRIKE z1", "STATE", "QUIT"]


def build_13():
    return ["INIT 1 1", "SPAWN n1 0 1 0", "SPAWN n2 1 5 100", "MOVE -1",
            "STRIKE n1", "MOVE 1", "SNEAK -1", "STRIKE n2", "MOVE -1000",
            "MOVE 1000", "SPAWN n3 -1 1 0", "SPAWN n4 2 1 0",
            "SPAWN n5 1 0 0", "SPAWN n6 1 6 0", "SPAWN n7 1 1 101",
            "QUERY targets", "RANK 2", "STATE"]


def build_14():
    return ["INIT 30 9", "SPAWN solo 15 3 5", "QUERY targets", "RANK 1",
            "BEST", "STATS", "MOVE 15", "STRIKE solo", "STATS", "BEST",
            "QUERY dead", "RANK 1", "QUIT"]


def build_15():
    return ["INIT 25 6", "SPAWN c1 2 2 0", "SPAWN c2 24 4 50",
            "STRIKE c1", "MOVE 24", "MOVE 1", "SNEAK 20", "MOVE 24",
            "STRIKE c2", "STATE", "QUIT"]


def build_16():
    lines = ["INIT 60 50"]
    for i in range(14):
        pos = (i * 7) % 55
        lines.append("SPAWN L%d %d %d %d" % (i, pos, i % 5 + 1, (i * 13) % 101))
    for i in range(8):
        lines.append("QUERY targets" if i % 2 == 0 else "RANK 3")
        lines.append("STATS" if i % 3 == 0 else "STATE")
    lines.append("MOVE 20")
    lines.append("QUERY reach")
    lines.append("STRIKE L1")
    lines.append("STRIKE L9")
    lines.append("UNDO")
    lines.append("BEST")
    return lines


def build_17():
    return ["INIT 5", "INIT five 5", "INIT 5 five", "INIT 0 5", "INIT 5 0",
            "INIT 100001 5", "INIT 5 1001", "SPAWN", "SPAWN a",
            "SPAWN a 1 1", "SPAWN a 1 1 1 1", "SPAWN bad-id 1 1 1",
            "SPAWN toolongid 1 1 1", "SPAWN ok 1 x 1", "SPAWN ok 1 1 x",
            "MOVE", "MOVE x", "MOVE 1 2", "RANK", "RANK x", "RANK 0",
            "QUERY", "QUERY", "STATS 1", "STATE 1", "HISTORY 1", "BEST 1",
            "FOO", "UNDO 1", "QUIT"]


def build_18():
    return ["INIT 30 20", "SPAWN g1 5 3 0", "SPAWN g1 6 3 0",
            "STRIKE ghost", "MOVE 20", "STRIKE g1", "MOVE -25",
            "SPAWN g2 40 2 0", "MOVE 2", "STRIKE g1", "STRIKE g1", "UNDO",
            "UNDO", "UNDO", "UNDO", "UNDO", "QUERY bogus", "STATE",
            "HISTORY"]


def build_19():
    rnd = random.Random(2026)
    lines = ["INIT 200 900"]
    marks = []
    for i in range(220):
        tid = "t%d" % i
        pos = rnd.randrange(0, 201)
        lines.append("SPAWN %s %d %d %d" % (tid, pos, rnd.randrange(1, 6),
                                            rnd.randrange(0, 101)))
        marks.append(tid)
    for i in range(200):
        step = rnd.randrange(-14, 15)
        lines.append("MOVE %d" % step if step != 0 else "SNEAK 1")
        if i % 4 == 0:
            lines.append("STRIKE %s" % marks[rnd.randrange(0, len(marks))])
    for i in range(40):
        verb = rnd.randrange(0, 5)
        if verb == 0:
            lines.append("RANK %d" % rnd.randrange(1, 12))
        elif verb == 1:
            lines.append("STATS")
        elif verb == 2:
            lines.append("QUERY reach")
        elif verb == 3:
            lines.append("QUERY targets")
        else:
            lines.append("BEST")
    lines.append("STATE")
    return lines


def build_20():
    rnd = random.Random(2026)
    lines = ["INIT 120 400"]
    live = []
    counter = 0
    for i in range(400):
        op = rnd.randrange(0, 7)
        if op == 0 or len(live) == 0:
            tid = "c%d" % counter
            counter += 1
            lines.append("SPAWN %s %d %d %d" % (tid, rnd.randrange(0, 121),
                                                rnd.randrange(1, 6),
                                                rnd.randrange(0, 101)))
            live.append(tid)
        elif op == 1:
            lines.append("MOVE %d" % rnd.randrange(-9, 10))
        elif op == 2:
            lines.append("SNEAK %d" % rnd.randrange(-5, 6))
        elif op == 3:
            lines.append("STRIKE %s" % live[rnd.randrange(0, len(live))])
        elif op == 4:
            lines.append("UNDO")
        elif op == 5:
            lines.append("QUERY %s" % ("reach" if i % 2 else "dead"))
        else:
            lines.append("RANK %d" % rnd.randrange(1, 6))
    for i in range(90):
        lines.append("QUERY targets" if i % 2 else "STATS")
        lines.append("UNDO")
    lines.append("STATE")
    return lines


def build_21():
    lines = ["INIT 100 100", "SPAWN d1 5 2 0"]
    for i in range(40):
        lines.append("MOVE 1")
    for i in range(30):
        lines.append("SNEAK 1")
    lines.append("HISTORY")
    lines.append("STATE")
    for i in range(20):
        lines.append("UNDO")
    lines.append("HISTORY")
    lines.append("STATE")
    return lines


def build_22():
    return ["INIT 1 1", "SPAWN b1 0 1 0", "STRIKE b1", "MOVE 1", "MOVE -1",
            "STATE", "INIT 100000 1000", "SPAWN big 100000 5 100",
            "MOVE 1000", "STATE", "SPAWN far 99999 1 0", "QUERY targets",
            "RANK 2", "STATS"]


def build_23():
    return ["INIT 10 5", "STATS", "BEST", "QUERY targets", "QUERY reach",
            "RANK 5", "SPAWN k 4 2 0", "STRIKE k", "STATS", "BEST",
            "QUERY dead", "QUERY targets", "HISTORY"]


def build_24():
    return ["INIT 12 4", "", "SPAWN", "nope", "MOVE 3", "SPAWN z 6 3 0",
            "STRIKE z", "UNDO", "QUERY reach", "BADCMD 1 2",
            "SPAWN z 7 3 0", "SPAWN w 7 3 0", "RANK 2", "SNEAK 2",
            "STATE", "", "QUIT"]


SPEC = [
    ("01_smoke_basic", "smoke", "Basic init, spawn and state inspection", build_01),
    ("02_smoke_workflow", "smoke", "Move, strike, stats and undo workflow", build_02),
    ("03_func_spawn_list", "functional", "Corridor ordering with equal position tie-break", build_03),
    ("04_func_move_sneak", "functional", "Energy and noise accounting for move and sneak", build_04),
    ("05_func_strike_chain", "functional", "Combo escalation and reach rejection during strikes", build_05),
    ("06_func_undo_chain", "functional", "Journal replay restores every scalar and the roster", build_06),
    ("07_func_query_family", "functional", "All QUERY sub-verbs including reach and dead filters", build_07),
    ("08_func_rank_topk", "functional", "Top-K ranking with value, position and id tie-breaks", build_08),
    ("09_func_stats_aggregate", "functional", "Integer mean, lower median and armor aggregation", build_09),
    ("10_func_cross_command", "functional", "Long interleaved cross-command state sequence", build_10),
    ("11_edge_empty", "boundary", "Whitespace only stdin produces no output", build_11),
    ("12_edge_thresholds", "boundary", "Exact reach 3, exact energy cost and one-short budget", build_12),
    ("13_edge_zero_neg_extremes", "boundary", "Zero and negative extremes with domain clamps", build_13),
    ("14_edge_single_and_ties", "boundary", "Single mark mission and empty ranking paths", build_14),
    ("15_cf_early_exits", "control_flow", "Early return guards leave state untouched", build_15),
    ("16_cf_loop_continue_break", "control_flow", "Repeated scans over a wide roster", build_16),
    ("17_err_syntax_args", "error_handling", "Arity, type and identifier syntax errors", build_17),
    ("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery", build_18),
    ("19_stress_scale", "stress", "700 command scale run over 220 marks", build_19),
    ("20_stress_adversarial_churn", "stress", "Interleaved spawn, move, strike, undo and query churn", build_20),
    ("21_func_history_depth", "functional", "Journal capacity 64 with deep undo drain", build_21),
    ("22_edge_bounds_sweep", "boundary", "Corridor bounds sweep at 1 and 100000 tiles", build_22),
    ("23_cf_ternary_branch", "control_flow", "Empty-roster branches in stats best and rank", build_23),
    ("24_err_multiline_recovery", "error_handling", "Blank lines, unknown verbs and recovery", build_24),
]


def main():
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for cid, tag, desc, builder in SPEC:
        lines = builder()
        if tag == "stress":
            assert 500 <= len(lines) <= 800, (cid, len(lines))
        text = "\n".join(lines)
        if text:
            text += "\n"
        with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as handle:
            handle.write(text)
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p129_ninja_assassin",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
