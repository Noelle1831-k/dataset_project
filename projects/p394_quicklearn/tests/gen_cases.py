"""Deterministic generator for the QuickLearn semantic-preservation suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
MANIFEST = os.path.join(ROOT, "manifest.json")
DEFAULT_TIMEOUT = 2000
CASES = []
rng = random.Random(2026)


def add(cid, cat, diff, mins, score, title):
    return "ADD %s %s %d %d %d %s" % (cid, cat, diff, mins, score, title)


def case(cid, tag, desc, text):
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": DEFAULT_TIMEOUT,
        "description": desc,
    })
    path = os.path.join(CASES_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)


def smoke_basic():
    rows = [
        add("m1", "math", 2, 30, 88, "Fractions and ratios"),
        add("m2", "math", 1, 10, 70, "Place value"),
        "TOP 3 *",
        "STATS",
    ]
    return "\n".join(rows) + "\n"


def smoke_workflow():
    rows = [
        add("a1", "algebra", 3, 40, 80, "Linear equations"),
        add("g1", "geometry", 2, 25, 75, "Angles and proofs"),
        "UPD a1 4 50 90",
        "TOP 2 *",
        "PLAN 60",
        "UNDO",
        "STATS",
    ]
    return "\n".join(rows) + "\n"


def func_all_commands():
    rows = [
        add("c1", "chem", 2, 20, 60, "Periodic trends"),
        add("c2", "chem", 3, 35, 82, "Bonding basics"),
        add("p1", "physics", 4, 50, 91, "Newton laws"),
        "UPD c1 3 25 74 Revised periodic trends",
        "TOP 2 chem",
        "DEL p1",
        "STATS",
        "PLAN 70",
        "UNDO",
        "TOP 1 *",
    ]
    return "\n".join(rows) + "\n"


def func_rank_ties():
    rows = [
        add("b2", "math", 2, 30, 80, "Same score longer read"),
        add("a9", "math", 1, 20, 80, "Same score shorter read"),
        add("c1", "math", 3, 20, 80, "Same score same time"),
        add("d4", "bio", 2, 10, 95, "Top quality"),
        "TOP 4 *",
        "TOP 3 math",
        "TOP 1 *",
    ]
    return "\n".join(rows) + "\n"


def func_plan_density():
    rows = [
        add("h1", "history", 2, 10, 60, "Density six thousand"),
        add("h2", "history", 3, 20, 60, "Density three thousand"),
        add("h3", "history", 1, 30, 90, "Density three thousand"),
        add("h4", "history", 4, 5, 100, "Density twenty thousand"),
        add("h5", "history", 5, 60, 99, "Large but cheap density"),
        "PLAN 40",
        "PLAN 5",
        "PLAN 200",
        "TOP 5 history 90",
    ]
    return "\n".join(rows) + "\n"


def func_undo_chain():
    rows = [
        add("u1", "art", 1, 15, 50, "First card"),
        add("u2", "art", 2, 25, 65, "Second card"),
        "UPD u1 3 20 77 Third revision",
        "DEL u2",
        "TOP 3 *",
        "UNDO",
        "TOP 3 *",
        "UNDO",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
    ]
    return "\n".join(rows) + "\n"


def func_category_filter():
    rows = [
        add("k1", "kids", 1, 12, 40, "Colors"),
        add("k2", "kids", 2, 18, 88, "Shapes"),
        add("s1", "science", 4, 40, 90, "Volcanoes"),
        add("s2", "science", 3, 30, 66, "Weather"),
        add("z1", "zoology", 2, 22, 88, "Mammals"),
        "TOP 5 * 80",
        "TOP 5 science",
        "TOP 5 science 90",
        "TOP 5 nosuch",
        "TOP 10 *",
    ]
    return "\n".join(rows) + "\n"


def func_median_mean():
    rows = [
        add("n1", "nums", 1, 10, 0, "Zero score"),
        add("n2", "nums", 2, 20, 100, "Full score"),
        "STATS",
        add("n3", "nums", 3, 30, 51, "Odd one out"),
        "STATS",
        add("n4", "nums", 4, 40, 49, "Near half"),
        "STATS",
        "DEL n1",
        "STATS",
    ]
    return "\n".join(rows) + "\n"


def func_update_delete():
    rows = [
        add("x1", "code", 2, 15, 60, "Loops"),
        add("x2", "code", 3, 25, 95, "Recursion"),
        add("x3", "code", 1, 12, 60, "Variables"),
        "UPD x1 5 45 99 Promoted loops",
        "TOP 3 code",
        "DEL x2",
        "TOP 3 code",
        "UPD x1 2 15 61 Demoted loops",
        "TOP 3 code",
        "STATS",
    ]
    return "\n".join(rows) + "\n"


def func_cross_state():
    rows = [
        add("q1", "quant", 2, 20, 70, "Alpha"),
        add("q2", "quant", 2, 20, 70, "Beta"),
        "PLAN 20",
        "DEL q1",
        "PLAN 20",
        "UNDO",
        add("q1", "quant", 2, 20, 70, "Alpha again"),
        "TOP 3 quant",
        "PLAN 40",
        "UPD q2 4 30 80",
        "TOP 3 quant",
        "STATS",
    ]
    return "\n".join(rows) + "\n"


def edge_empty():
    return "\n   \n\t\n  \t  \n"


def edge_thresholds():
    rows = [
        add("t1", "edge", 1, 1, 0, "Minimum card"),
        add("t2", "edge", 5, 1440, 100, "Maximum card"),
        "TOP 1 edge",
        "TOP 3000 *",
        "TOP 3000 * 100",
        "TOP 2 edge 0",
        "PLAN 1",
        "PLAN 1441",
        "PLAN 100000",
        "STATS",
    ]
    return "\n".join(rows) + "\n"


def edge_zero_neg_extremes():
    rows = [
        add("z1", "edge", 0, 10, 50, "Bad difficulty"),
        add("z2", "edge", 1, 0, 50, "Bad minutes"),
        add("z3", "edge", 1, 10, -1, "Negative score"),
        add("z4", "edge", 1, 10, 101, "Score too high"),
        "TOP 0 *",
        "TOP -2 *",
        "PLAN 0",
        "PLAN -5",
        add("z5", "edge", 2, 5, 0, "Zero score accepted"),
        "PLAN 5",
        "STATS",
    ]
    return "\n".join(rows) + "\n"


def edge_single_and_ties():
    rows = [
        add("only", "solo", 3, 7, 42, "The only note"),
        "TOP 5 *",
        "TOP 1 solo",
        "PLAN 7",
        "PLAN 6",
        "STATS",
        add("twinA", "solo", 3, 7, 42, "Identical metrics A"),
        "TOP 2 solo",
        "PLAN 14",
        "STATS",
    ]
    return "\n".join(rows) + "\n"


def cf_early_exits():
    rows = [
        add("e1", "flow", 1, 10, 50, "Before quit"),
        "",
        "TOP 2 *",
        "QUIT",
        add("e2", "flow", 2, 20, 60, "Must not appear"),
        "STATS",
    ]
    return "\n".join(rows) + "\n"


def cf_loop_continue_break():
    rows = []
    for i in range(18):
        mins = 5 + (i % 4) * 10
        rows.append(add("l%02d" % i, "loops", 1 + i % 5, mins,
                        40 + (i * 7) % 61, "Loop drill %d" % i))
    rows.append("PLAN 55")
    rows.append("TOP 6 loops 70")
    rows.append("PLAN 3")
    rows.append("TOP 1 loops")
    return "\n".join(rows) + "\n"


def err_syntax_args():
    rows = [
        "ADD tooFew math 2 20 70 Missing title tokens",
        "ADD",
        "ADD x1 math",
        "UPD onlyid",
        "UPD",
        "DEL x1 extra",
        "TOP",
        "TOP 2 math 50 extra",
        "PLAN",
        "STATS extra",
        "UNDO extra",
        "FROBULATE 1 2 3",
        add("x1", "math", 2, 20, 70, "Recovered card"),
        "TOP 1 *",
    ]
    return "\n".join(rows) + "\n"


def err_domain_recovery():
    rows = [
        add("bad id", "math", 2, 20, 70, "Space in id"),
        "ADD zz math 0 20 70 Bad difficulty",
        "ADD zz math 6 20 70 Bad difficulty high",
        "ADD zz math 2 1441 70 Bad minutes",
        "ADD zz math 2 20 101 Bad score",
        add("yy", "math", 2, 20, 70, "Good card"),
        "UPD yy 9 20 70 Bad update",
        "UPD missing 2 20 70",
        "DEL missing",
        "UNDO",
        "UNDO",
        "TOP 2 *",
        "STATS",
    ]
    return "\n".join(rows) + "\n"


def stress_scale():
    rows = []
    cats = ["alpha", "beta", "gamma", "delta", "epsilon", "zeta"]
    for i in range(320):
        cat = cats[i % len(cats)]
        rows.append(add("s%03d" % i, cat, 1 + i % 5, 3 + (i * 3) % 120,
                        (i * 37) % 101, "Scale summary number %d" % i))
    for i in range(120):
        rows.append("TOP %d %s %d" % (1 + i % 15, cats[i % len(cats)],
                                      (i * 11) % 101))
    for i in range(80):
        rows.append("UPD s%03d %d %d %d Rev %d" % (
            (i * 7) % 320, 1 + i % 5, 5 + (i * 5) % 100,
            (i * 29) % 101, i))
    for i in range(60):
        rows.append("DEL s%03d" % ((i * 13) % 320))
    for i in range(40):
        rows.append("PLAN %d" % (10 + (i * 17) % 200))
    for i in range(30):
        rows.append("UNDO")
    rows.append("STATS")
    return "\n".join(rows) + "\n"


def stress_adversarial_churn():
    rows = []
    cats = ["churnA", "churnB", "churnC", "churnD"]
    for step in range(120):
        rows.append(add("c%03d" % step, cats[step % 4], 1 + step % 5,
                        2 + (step * 7) % 90, (step * 23) % 101,
                        "Churn entry %d" % step))
        if step % 3 == 0:
            rows.append("UPD c%03d %d %d %d Touch %d" % (
                (step * 5) % 120, 1 + step % 5, 3 + (step * 3) % 80,
                (step * 31) % 101, step))
        if step % 4 == 0:
            rows.append("TOP %d %s" % (1 + step % 9, cats[step % 4]))
        if step % 5 == 0:
            rows.append("DEL c%03d" % ((step * 11) % 120))
        if step % 7 == 0:
            rows.append("PLAN %d" % (20 + step % 120))
        if step % 9 == 0:
            rows.append("UNDO")
        if step % 11 == 0:
            rows.append("STATS")
        if step % 13 == 0:
            rows.append("ADD c%03d churnZ 2 10 50 Reinsert %d" % (step, step))
    rows.append("TOP 12 * 60")
    rows.append("PLAN 300")
    rows.append("STATS")
    return "\n".join(rows) + "\n"


def cf_guard_shortcircuit():
    rows = [
        add("g1", "guard", 2, 15, 75, "Original"),
        add("g1", "guard", 9  , 15, 75, "Duplicate wins before arg check"),
        add("G-2", "guard", 2, 15, 75, "Hyphen id allowed"),
        add("G_3", "guard2", 2, 15, 75, "Underscore id allowed"),
        "ADD g4 guard 2 15 75",
        "UPD g1 3 25 85",
        "UPD ghost 3 25 85",
        "UNDO",
        "UNDO",
        "TOP 5 guard",
        "TOP 5 guard 80",
    ]
    return "\n".join(rows) + "\n"


def err_arg_types():
    rows = [
        "ADD +5 guard 2 15 75 Signed id rejected",
        "ADD g5 guard +2 15 75 Signed difficulty accepted",
        "ADD g6 guard 2 +15 75 Signed minutes accepted",
        "ADD g7 guard 2 15 +75 Signed score accepted",
        "ADD g8 guard 02 015 075 Leading zeros accepted",
        "ADD g9 guard 2 15 1x Suffix junk",
        "ADD g10 guard 2 15 9007199254740992 Huge number",
        "PLAN +40",
        "TOP +2 *",
        "TOP 2 * +0",
        add("g11", "guard", 5, 1440, 100, "Upper bounds"),
        "TOP 2 guard 100",
        "STATS",
    ]
    return "\n".join(rows) + "\n"


def build():
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    case("01_smoke_basic", "smoke", "Create three cards and read the aggregate report.", smoke_basic())
    case("02_smoke_workflow", "smoke", "Create, update, rank, plan and undo once.", smoke_workflow())
    case("03_func_all_commands", "functional", "Every command type in one session.", func_all_commands())
    case("04_func_rank_ties", "functional", "Score, minutes and id tie-breaking in ranked scans.", func_rank_ties())
    case("05_func_plan_density", "functional", "Greedy density ordering with budget skips.", func_plan_density())
    case("06_func_undo_chain", "functional", "Chained undo across add, update and delete.", func_undo_chain())
    case("07_func_category_filter", "functional", "Category browse and inclusive min_score filters.", func_category_filter())
    case("08_func_median_mean", "functional", "Lower-median and floor-mean behaviour as counts change.", func_median_mean())
    case("09_func_update_delete", "functional", "Updates reorder rankings and deletes shrink the library.", func_update_delete())
    case("10_func_cross_state", "functional", "Reinsert after undo and replan across state changes.", func_cross_state())
    case("11_edge_empty", "boundary", "Empty and whitespace-only input produces no output.", edge_empty())
    case("12_edge_thresholds", "boundary", "Exact lower and upper bounds for every numeric field.", edge_thresholds())
    case("13_edge_zero_neg_extremes", "boundary", "Zero and negative arguments are rejected, then recovery.", edge_zero_neg_extremes())
    case("14_edge_single_and_ties", "boundary", "Single card, duplicate metrics, exact-fit budgets.", edge_single_and_ties())
    case("15_cf_early_exits", "control_flow", "QUIT terminates before trailing commands run.", cf_early_exits())
    case("16_cf_loop_continue_break", "control_flow", "Greedy loop skips oversized cards and keeps scanning.", cf_loop_continue_break())
    case("21_cf_guard_shortcircuit", "control_flow", "Guard ordering, duplicate detection and id character rules.", cf_guard_shortcircuit())
    case("17_err_syntax_args", "error_handling", "Wrong token counts and unknown commands followed by recovery.", err_syntax_args())
    case("18_err_domain_recovery", "error_handling", "Out-of-domain values and missing ids followed by valid commands.", err_domain_recovery())
    case("22_err_arg_types", "error_handling", "Signed integers, leading zeros, junk suffixes and huge values.", err_arg_types())
    case("19_stress_scale", "stress", "620 mixed commands over a 320-card library.", stress_scale())
    case("20_stress_adversarial_churn", "stress", "Interleaved churn of add, update, delete, undo, query and plan.", stress_adversarial_churn())
    payload = {
        "schema_version": "2.0",
        "task_id": "p394_quicklearn",
        "default_timeout_ms": DEFAULT_TIMEOUT,
        "float_tol": None,
        "cases": CASES,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(payload, handle, indent=2, sort_keys=False)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    build()
