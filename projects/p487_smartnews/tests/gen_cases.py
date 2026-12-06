"""Deterministic case generator for the SmartNews protocol (seed 2026)."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES = os.path.join(ROOT, "tests", "cases")
TOPICS = ["tech", "world", "sports", "science", "market"]
AUTHORS = ["w0", "w1", "w2", "w3", "w09"]
CASE_LIST = []


def add_case(case_id, tag, description, lines):
    body = "\n".join(lines)
    if body:
        body += "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    CASE_LIST.append(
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
        "ADD n1 world 7000 8000 w0",
        "ADD n2 tech 8500 6000 w1",
        "LIST tech",
        "REC u1 2",
        "STATS",
    ]


def smoke_workflow():
    return [
        "ADD n1 tech 8000 5000 w0",
        "ADD n2 sports 9000 9000 w1",
        "PREF u1 tech 9000",
        "TOUCH n1",
        "TICK 2000",
        "REC u1 3",
        "STATS",
        "UNDO",
        "STATS",
    ]


def func_crud():
    return [
        "ADD n1 tech 4000 4000 w0",
        "ADD n1 tech 4000 4000 w0",
        "ADD n2 world 5000 5000 w1",
        "DEL n3",
        "ADD n3 sports 6000 6000 w2",
        "DEL n2",
        "LIST tech",
        "LIST world",
        "ADD n2 world 5100 5100 w1",
        "STATS",
    ]


def func_pref():
    return [
        "ADD n1 tech 6000 6000 w0",
        "ADD n2 sports 9000 6000 w1",
        "PREF u1 tech 1000",
        "REC u1 2",
        "PREF u1 tech 10000",
        "REC u1 2",
        "PREF u2 tech 0",
        "REC u2 1",
        "STATS",
        "UNDO",
        "REC u1 2",
    ]


def func_ties():
    return [
        "ADD t3 news 5000 5000 w0",
        "ADD t1 news 5000 5000 w0",
        "ADD t5 news 5000 5000 w0",
        "ADD t2 news 5000 5000 w1",
        "REC u1 4",
        "REC u1 2",
        "TOUCH t5",
        "REC u1 4",
        "ADD t4 news 5001 5000 w2",
        "REC u1 5",
    ]


def func_decay():
    return [
        "ADD d1 tech 5000 10000 w0",
        "ADD d2 tech 5000 1000 w1",
        "TICK 100",
        "LIST tech",
        "TICK 500",
        "LIST tech",
        "TOUCH d2",
        "TICK 2000",
        "LIST tech",
        "TOUCH d2",
        "TICK 900000",
        "LIST tech",
        "STATS",
    ]


def func_undo():
    return [
        "ADD n1 tech 4000 4000 w0",
        "ADD n2 world 4000 4000 w1",
        "PREF u1 tech 8000",
        "TOUCH n1",
        "TICK 400",
        "DEL n2",
        "REC u1 2",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "REC u1 2",
        "STATS",
        "UNDO",
        "UNDO",
    ]


def func_list_stats():
    return [
        "ADD n1 tech 7000 7000 w0",
        "ADD n2 tech 6000 6000 w0",
        "ADD n3 world 5000 5000 w1",
        "ADD n4 world 5000 5000 w1",
        "ADD n5 sports 9000 9000 w2",
        "ADD n6 sports 3000 3000 w2",
        "PREF u1 tech 9000",
        "PREF u1 world 1000",
        "PREF u2 sports 5000",
        "LIST tech",
        "LIST world",
        "LIST sports",
        "LIST science",
        "STATS",
        "TOUCH n5",
        "STATS",
    ]


def func_score():
    return [
        "ADD s1 tech 10000 0 w0",
        "ADD s2 tech 0 10000 w0",
        "ADD s3 tech 0 0 w0",
        "REC u1 3",
        "PREF u1 tech 10000",
        "REC u1 3",
        "ADD s4 tech 10000 10000 w0",
        "REC u1 4",
        "PREF u1 tech 0",
        "ADD s5 tech 9999 9999 w0",
        "REC u1 5",
    ]


def func_delete_restore():
    return [
        "ADD n1 tech 8000 8000 w0",
        "ADD n2 tech 9999 9999 w1",
        "ADD n3 tech 1000 1000 w2",
        "REC u1 3",
        "DEL n2",
        "REC u1 2",
        "UNDO",
        "REC u1 3",
        "DEL n2",
        "DEL n2",
        "UNDO",
        "REC u1 3",
        "STATS",
    ]


def func_topk():
    lines = []
    for i in range(1, 9):
        lines.append("ADD k%d topic 1000 1000 w%d" % (i, i % 3))
    lines += ["REC u0 1", "REC u0 3", "REC u0 5", "REC u0 50"]
    for i in range(1, 9):
        if i % 2 == 0:
            lines.append("PREF u1 topic %d" % (i * 500))
        else:
            lines.append("PREF u2 topic %d" % ((10 - i) * 500))
    lines += ["REC u1 4", "REC u2 4", "LIST topic", "STATS"]
    return lines


def edge_thresholds():
    return [
        "ADD lo tech 0 0 w0",
        "ADD hi tech 10000 10000 w1",
        "ADD near tech 9999 9999 w2",
        "ADD over tech 10001 5000 w3",
        "ADD over2 tech 5000 10001 w3",
        "ADD neg tech -1 5000 w3",
        "PREF u1 tech 0",
        "PREF u1 tech 10000",
        "PREF u1 tech 10001",
        "PREF u1 tech -1",
        "TICK 0",
        "TICK 99",
        "TICK 100",
        "TICK 1000000000",
        "LIST tech",
        "REC u1 50",
        "REC u1 51",
        "REC u1 0",
        "REC u1 -3",
    ]


def edge_extremes():
    return [
        "ADD z1 tech +500 0005000 w0",
        "ADD z2 tech -0 0000 w1",
        "ADD z3 tech 1000000001 5000 w2",
        "ADD z4 tech 2147483647 5000 w2",
        "ADD z5 tech 999999999999 5000 w2",
        "ADD z6 tech 5000 5000 w3",
        "REC u1 6",
        "TICK -1",
        "TICK -1000000",
        "TICK +400",
        "LIST tech",
        "STATS",
    ]


def edge_single_ties():
    return [
        "ADD solo tech 5000 5000 w0",
        "REC u1 50",
        "REC u1 1",
        "LIST tech",
        "LIST news",
        "STATS",
        "DEL solo",
        "REC u1 5",
        "STATS",
        "UNDO",
        "STATS",
    ]


def edge_capacity():
    lines = []
    for i in range(129):
        lines.append("ADD c%03d tech 5000 5000 w0" % i)
    lines.append("STATS")
    for i in range(130):
        lines.append("PREF u%03d tech 7000" % i)
    lines.append("STATS")
    lines += ["REC u000 2", "UNDO", "STATS", "LIST tech"]
    return lines


def cf_early_exits():
    return [
        "ADD e1 tech 4000 4000 w0",
        "REC u1 1",
        "QUIT",
        "ADD e2 tech 4000 4000 w0",
        "STATS",
        "REC u1 1",
    ]


def cf_tokenizer():
    return [
        "   ADD  n1\ttech 5000 5000 w0 ",
        "\t\t",
        "",
        "   ",
        "REC\tu1   2",
        "add n2 tech 4000 4000 w1",
        "LIST tech",
        "   BOGUS   ",
        "QUIT   ",
        "STATS",
    ]


def err_syntax():
    return [
        "ADD",
        "ADD n1 tech 5000",
        "ADD n1 tech 5000 5000 w0 extra",
        "ADD bad!id tech 5000 5000 w0",
        "ADD n2 tech 5000xx 5000 w0",
        "ADD n3 tech 5000 5000 w0!",
        "PREF u1 tech",
        "PREF u1 tech 5000 extra",
        "DEL",
        "LIST",
        "REC u1",
        "STATS extra",
        "UNDO extra",
        "ADD ok1 tech 5000 5000 w0",
        "ADD ok2 tech 6000 6000 w1",
        "LIST tech",
        "REC u1 2",
    ]


def err_domain():
    return [
        "DEL ghost",
        "TOUCH ghost",
        "TOUCH ghost2",
        "ADD n1 tech 5000 5000 w0",
        "DEL ghost",
        "TOUCH ghost",
        "ADD n2 tech 10001 5000 w1",
        "PREF u1 unknown 20000",
        "REC u1 2",
        "UNDO",
        "DEL n1",
        "UNDO",
        "TOUCH n1",
        "STATS",
        "UNDO",
        "STATS",
    ]


def err_recovery():
    return [
        "ADD r1 tech 4000 4000 w0",
        "ADD r1 tech 4000 4000 w0",
        "REC u1 1",
        "PREF u1 tech 8000",
        "PREF u1 tech 8001x",
        "REC u1 1",
        "TICK x",
        "TICK -5",
        "TOUCH r9",
        "ADD r2 world 6000 6000 w1",
        "REC u1 2",
        "DEL r1",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
    ]


def stress_scale(rng):
    lines = []
    for i in range(70):
        lines.append(
            "ADD n%03d %s %d %d w%d"
            % (i, TOPICS[i % len(TOPICS)], rng.randint(0, 10000), rng.randint(0, 10000), i % 10)
        )
    for i in range(20):
        lines.append("PREF u%d %s %d" % (rng.randint(1, 5), TOPICS[rng.randrange(5)], rng.randint(0, 10000)))
    total = 620
    while len(lines) < total:
        pick = rng.randrange(100)
        if pick < 26:
            lines.append(
                "ADD x%03d %s %d %d w%d"
                % (rng.randrange(100, 199), TOPICS[rng.randrange(5)], rng.randint(0, 10000), rng.randint(0, 10000), rng.randrange(12))
            )
        elif pick < 40:
            lines.append("PREF u%d %s %d" % (rng.randint(1, 6), TOPICS[rng.randrange(5)], rng.randint(0, 10000)))
        elif pick < 52:
            lines.append("DEL n%03d" % rng.randrange(70))
        elif pick < 60:
            lines.append("TOUCH n%03d" % rng.randrange(70))
        elif pick < 70:
            lines.append("TICK %d" % rng.choice([0, 55, 100, 250, 1000, 5000]))
        elif pick < 86:
            lines.append("REC u%d %d" % (rng.randint(1, 6), rng.randint(1, 12)))
        elif pick < 92:
            lines.append("LIST %s" % TOPICS[rng.randrange(5)])
        elif pick < 96:
            lines.append("STATS")
        elif pick < 99:
            lines.append("UNDO")
        else:
            lines.append("ADD n000 tech 1 1 w0")
    return lines


def stress_churn(rng):
    lines = []
    total = 240
    while len(lines) < total:
        pick = rng.randrange(100)
        if pick < 22:
            lines.append("ADD q%03d %s %d %d w%d" % (rng.randrange(100, 160), TOPICS[rng.randrange(5)], rng.randint(0, 10000), rng.randint(0, 10000), rng.randrange(9)))
        elif pick < 34:
            lines.append("DEL q%03d" % rng.randrange(100, 160))
        elif pick < 46:
            lines.append("TOUCH q%03d" % rng.randrange(100, 160))
        elif pick < 58:
            lines.append("PREF u%d %s %d" % (rng.randint(1, 4), TOPICS[rng.randrange(5)], rng.randint(0, 10000)))
        elif pick < 68:
            lines.append("UNDO")
        elif pick < 76:
            lines.append("TICK %d" % rng.choice([37, 100, 999, 10000]))
        elif pick < 88:
            lines.append("REC u%d %d" % (rng.randint(1, 4), rng.randint(1, 6)))
        elif pick < 94:
            lines.append("LIST %s" % TOPICS[rng.randrange(5)])
        elif pick < 98:
            lines.append("STATS")
        else:
            lines.append(rng.choice(["ADD", "REC u1", "TICK -2", "PREF u1 tech 99999", "BOGUS"]))
    return lines


def main():
    os.makedirs(CASES, exist_ok=True)
    rng = random.Random(2026)
    add_case("01_smoke_basic", "smoke", "Add two articles, list a topic, recommend and print stats.", smoke_basic())
    add_case("02_smoke_workflow", "smoke", "Preference-driven recommendation, touch, decay and undo.", smoke_workflow())
    add_case("03_func_catalog_crud", "functional", "Duplicate add, delete, re-add and topic listings.", func_crud())
    add_case("04_func_pref_upsert", "functional", "Preference upsert changes ranking deterministically.", func_pref())
    add_case("05_func_recommend_ties", "functional", "Full tie-break chain over equal scores and touch break.", func_ties())
    add_case("06_func_decay_touch", "functional", "Freshness decay steps and the touch freshness cap.", func_decay())
    add_case("07_func_undo_chain", "functional", "Deep rollback of add/pref/touch/tick/delete then empty stack.", func_undo())
    add_case("08_func_list_stats", "functional", "Multi-topic listings and aggregate counters.", func_list_stats())
    add_case("09_func_score_formula", "functional", "Exact integer score formula across extreme weights.", func_score())
    add_case("10_func_delete_restore", "functional", "Delete, rollback, re-delete cycle keeps catalog consistent.", func_delete_restore())
    add_case("11_func_topk_selection", "functional", "Bounded top-K insertion for many k and user weights.", func_topk())
    add_case("12_edge_empty", "boundary", "Empty and whitespace-only stdin produces no output.", ["", "   ", "\t\t", " "])
    add_case("13_edge_thresholds", "boundary", "Exact 0/10000 acceptance and 10001 rejection sweeps.", edge_thresholds())
    add_case("14_edge_zero_neg_extremes", "boundary", "Signed tokens, zero forms and oversized integers.", edge_extremes())
    add_case("15_edge_single_ties", "boundary", "Single-article catalog and tie handling on delete.", edge_single_ties())
    add_case("16_edge_capacity", "boundary", "Article and preference capacity boundaries.", edge_capacity())
    add_case("17_cf_early_exits", "control_flow", "QUIT stops the loop and ignores trailing commands.", cf_early_exits())
    add_case("18_cf_tokenizer_blanks", "control_flow", "Whitespace variants, blank lines and unknown command recovery.", cf_tokenizer())
    add_case("19_err_syntax_args", "error_handling", "Malformed argument counts, identifiers and numbers with recovery.", err_syntax())
    add_case("20_err_domain_recovery", "error_handling", "Missing ids and range faults followed by valid commands.", err_domain())
    add_case("21_err_recovery_undo", "error_handling", "Failed mutations must not consume undo history.", err_recovery())
    add_case("22_stress_scale", "stress", "620 deterministic mixed commands over 70 articles.", stress_scale(rng))
    add_case("23_stress_churn", "stress", "Interleaved add/delete/touch/undo/query churn.", stress_churn(rng))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p487_smartnews",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASE_LIST,
    }
    path = os.path.join(ROOT, "tests", "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASE_LIST))


if __name__ == "__main__":
    main()
