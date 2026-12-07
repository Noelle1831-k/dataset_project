#!/usr/bin/env python3
"""Deterministic generator for the Secret Note Keeper semantic test corpus."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
RNG = random.Random(2026)

ALNUM = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"
PUNCT = "!#$%&*+,-./:;<=>?@^_~|()[]{}"
PRINTABLE = "".join(chr(c) for c in range(33, 127) if chr(c) != " ")

CASES_LIST = []


def emit(case_id, tag, lines, description):
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES_LIST.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def word(limit=12):
    size = RNG.randint(3, limit)
    return "".join(RNG.choice(ALNUM) for _ in range(size))


def body(limit=40):
    size = RNG.randint(4, limit)
    return "".join(RNG.choice(PRINTABLE) for _ in range(size))


def smoke_basic():
    lines = [
        "BOOK work Alpha",
        "BOOK home Beta",
        "ADD n_001 work 4 quarterly-plan",
        "ADD n_002 home 2 grocery#list",
        "FIND * -",
        "STATS",
        "QUIT",
    ]
    emit("01_smoke_basic", "smoke", lines, "create two notebooks, add notes, list all, stats")


def smoke_workflow():
    lines = [
        "BOOK vault Personal",
        "ADD a1 vault 3 firstEntry",
        "ADD a2 vault 5 topSecret",
        "FIND vault secret",
        "EDIT a1 4 secondEntry",
        "DEL a2",
        "RANK 1",
        "STATS",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT",
    ]
    emit("02_smoke_workflow", "smoke", lines, "full lifecycle with edit, delete and rollback")


def func_book_add():
    lines = ["BOOK b1 notes", "BOOK b2 ideas", "BOOK b3 drafts", "STATS"]
    for i in range(1, 7):
        bid = "b%d" % (1 + (i % 3))
        lines.append("ADD n%d %s %d payload%d" % (i, bid, 1 + (i % 5), i))
    lines.extend(["FIND * -", "STATS", "QUIT"])
    emit("03_func_book_add", "functional", lines, "notebook creation and scored note insertion")


def func_edit_del():
    lines = [
        "BOOK b1 core",
        "ADD n1 b1 2 alpha",
        "ADD n2 b1 4 beta",
        "EDIT n1 5 alphabeta",
        "EDIT n2 1 b",
        "DEL n2",
        "ADD n2 b1 3 beta-again",
        "EDIT n2 3 beta",
        "DEL n2",
        "DEL n2",
        "FIND b1 -",
        "STATS",
        "QUIT",
    ]
    emit("04_func_edit_del", "functional", lines, "revision bumps, tombstones and rejected re-adds")


def func_find_scope():
    lines = [
        "BOOK b1 red",
        "BOOK b2 blue",
        "ADD n1 b1 3 RedApple",
        "ADD n2 b2 4 blueBerry",
        "ADD n3 b1 2 greenRED",
        "FIND b1 red",
        "FIND b2 RED",
        "FIND * berry",
        "FIND * -",
        "FIND b1 zzz",
        "QUIT",
    ]
    emit("05_func_find_scope", "functional", lines, "case-insensitive search with scope filters")


def func_rank_ties():
    lines = ["BOOK b1 tie", "BOOK b2 tie2"]
    lines.extend(
        [
            "ADD t1 b1 3 aaaa",
            "ADD t2 b2 3 aaaa",
            "ADD t3 b1 5 z",
            "ADD t4 b2 4 bbbb",
            "ADD t5 b1 1 cccccccc",
            "RANK 3",
            "RANK 10",
            "EDIT t2 5 a",
            "RANK 4",
            "QUIT",
        ]
    )
    emit("06_func_rank_ties", "functional", lines, "score ties resolved by ascending identifier")


def func_undo_replay():
    lines = [
        "BOOK b1 log",
        "ADD n1 b1 3 one",
        "EDIT n1 4 two",
        "ADD n2 b1 2 three",
        "DEL n1",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "FIND * -",
        "QUIT",
    ]
    emit("07_func_undo_replay", "functional", lines, "five-deep inverse replay ending in empty vault")


def func_stats_median():
    lines = ["BOOK b1 s1", "BOOK b2 s2", "BOOK b3 s3"]
    prios = [3, 5, 1, 2, 4, 3, 5]
    for i, prio in enumerate(prios):
        bid = "b%d" % (1 + (i % 3))
        lines.append("ADD m%d %s %d body%d" % (i + 1, bid, prio, i + 1))
    lines.extend(
        [
            "STATS",
            "DEL m3",
            "STATS",
            "DEL m7",
            "STATS",
            "DEL m1",
            "STATS",
            "QUIT",
        ]
    )
    emit("08_func_stats_median", "functional", lines, "mean, lower median and top-book drift")


def func_cipher_roundtrip():
    lines = ["BOOK b1 cipher"]
    samples = ["aA0!~", "zzzzzzzzzz", "~!@#$%^&*()_+{}|:\"<>?"[:40], "0123456789", "MiXeD_CaSe-42"]
    for i, sample in enumerate(samples):
        lines.append("ADD c%d b1 %d %s" % (i + 1, 1 + i, sample))
    lines.extend(["FIND * -", "FIND * ~", "RANK 5", "QUIT"])
    emit("09_func_cipher_roundtrip", "functional", lines, "printable-character encryption round trip")


def func_cross_state():
    lines = ["BOOK b1 left", "BOOK b2 right", "ADD x1 b1 2 domino", "ADD x2 b2 3 dominoes"]
    lines.extend(
        [
            "FIND * domino",
            "EDIT x1 5 domino",
            "FIND b1 domino",
            "DEL x2",
            "ADD x3 b2 4 domino2",
            "RANK 2",
            "STATS",
            "UNDO",
            "STATS",
            "QUIT",
        ]
    )
    emit("10_func_cross_state", "functional", lines, "multiple notebooks mutate under one query stream")


def edge_empty():
    emit("11_edge_empty", "boundary", ["   ", "", "\t", "  \t  "], "whitespace-only input yields no output")


def edge_thresholds():
    long_body = "".join(RNG.choice(ALNUM) for _ in range(64))
    long_id = "id_%s" % "".join(RNG.choice(ALNUM) for _ in range(9))
    lines = [
        "BOOK b1 edge",
        "ADD n1 b1 1 %s" % long_body,
        "ADD %s b1 5 short" % long_id,
        "ADD n3 b1 6 overflow",
        "ADD n4 b1 0 underflow",
        "RANK 1",
        "RANK 100",
        "RANK 101",
        "FIND b1 -",
        "QUIT",
    ]
    emit("12_edge_thresholds", "boundary", lines, "prio, rank and length boundaries")


def edge_zero_neg():
    lines = [
        "BOOK b1 neg",
        "ADD n1 b1 -2 minus",
        "ADD n2 b1 +4 plus",
        "ADD n3 b1 007 leading",
        "ADD n4 b1 -0 zero",
        "ADD n5 b1 5 big",
        "RANK -1",
        "DEL n3",
        "STATS",
        "QUIT",
    ]
    emit("13_edge_zero_neg_extremes", "boundary", lines, "signed, zero and over-wide numeric tokens")


def edge_single_ties():
    lines = [
        "BOOK b_one solo",
        "ADD only b_one 3 solo",
        "RANK 1",
        "RANK 100",
        "FIND b_one -",
        "ADD aaa b_one 3 solo",
        "ADD zzz b_one 3 solo",
        "ADD mmm b_one 3 solo",
        "RANK 4",
        "UNDO",
        "RANK 3",
        "QUIT",
    ]
    emit("14_edge_single_and_ties", "boundary", lines, "single note plus four-way score tie")


def cf_early_exits():
    lines = [
        "",
        "BOOK b1 gate",
        "ADD n1 b1 4 kept",
        "QUIT",
        "ADD n2 b1 5 dropped",
        "RANK 5",
        "STATS",
        "",
        "  ",
    ]
    emit("15_cf_early_exits", "control_flow", lines, "QUIT short-circuits remaining commands")


def cf_loop_break():
    lines = ["BOOK b1 loop"]
    for i in range(1, 13):
        lines.append("ADD k%02d b1 %d needle%d" % (i, 1 + (i % 5), i))
    lines.extend(
        [
            "FIND b1 absenttoken",
            "FIND b1 NEEDLE",
            "RANK 2",
            "DEL k12",
            "UNDO",
            "DEL k01",
            "UNDO",
            "UNDO",
            "RANK 6",
            "STATS",
            "QUIT",
        ]
    )
    emit("16_cf_loop_continue_break", "control_flow", lines, "scan loops, empty hits and repeated undo")


def err_syntax_args():
    lines = [
        "BOOK",
        "BOOK b1",
        "BOOK b1 too many args",
        "ADD n1 b1",
        "ADD n1 b1 2",
        "EDIT n1",
        "DEL",
        "FIND",
        "FIND b1",
        "RANK",
        "STATS extra",
        "UNDO extra",
        "BOGUS foo bar",
        "ADD a b c d e f g h i",
        "BOOK b1 ok",
        "ADD n1 b1 3 fine",
        "STATS",
        "QUIT",
    ]
    emit("17_err_syntax_args", "error_handling", lines, "arg-count, unknown-command and token-overflow errors")


def err_domain_recovery():
    lines = [
        "ADD ghost b9 3 lost",
        "BOOK b1 live",
        "BOOK b1 live",
        "ADD n1 b2 3 nowhere",
        "ADD n1 b1 4 first",
        "ADD n1 b1 5 duplicate",
        "EDIT n1 9 badprio",
        "EDIT n1 4 good",
        "EDIT missing 2 nope",
        "DEL n2",
        "DEL n1",
        "DEL n1",
        "ADD n1 b1 2 recycled",
        "FIND b1 -",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT",
    ]
    emit("18_err_domain_recovery", "error_handling", lines, "domain violations followed by valid recovery")


def stress_scale():
    lines = []
    for i in range(8):
        lines.append("BOOK bk%d shelf%d" % (i, i))
    note = 0
    for i in range(520):
        note += 1
        bid = "bk%d" % (i % 8)
        prio = 1 + (i % 5)
        lines.append("ADD s%04d %s %d %s" % (note, bid, prio, body(24)))
        if i % 40 == 7:
            lines.append("EDIT s%04d %d %s" % (note - 3, 1 + (i % 4), body(20)))
        if i % 55 == 11:
            lines.append("DEL s%04d" % (note - 9))
        if i % 90 == 20:
            lines.append("RANK %d" % (1 + (i % 7)))
        if i % 120 == 33:
            lines.append("FIND bk%d %s" % (i % 8, "zzz"))
        if i % 150 == 44:
            lines.append("UNDO")
        if i % 200 == 77:
            lines.append("STATS")
    lines.extend(["RANK 100", "STATS", "FIND * -", "QUIT"])
    emit("19_stress_scale", "stress", lines, "520 inserts with periodic edits, deletes and reports")


def stress_churn():
    lines = ["BOOK b1 churn", "BOOK b2 churn"]
    live = []
    for i in range(260):
        action = RNG.randint(0, 9)
        if action < 4 or not live:
            nid = "c%03d" % i
            bid = "b%d" % (1 + (i % 2))
            lines.append("ADD %s %s %d %s" % (nid, bid, 1 + (i % 5), body(18)))
            live.append(nid)
        elif action == 4:
            pick = RNG.choice(live)
            lines.append("EDIT %s %d %s" % (pick, 1 + (i % 5), body(16)))
        elif action == 5:
            pick = RNG.choice(live)
            lines.append("DEL %s" % pick)
            live.remove(pick)
        elif action == 6:
            lines.append("UNDO")
        elif action == 7:
            lines.append("RANK %d" % (1 + (i % 9)))
        elif action == 8:
            lines.append("FIND b%d %s" % (1 + (i % 2), "abc"))
        else:
            lines.append("STATS")
    lines.extend(["FIND * -", "STATS", "RANK 20", "QUIT"])
    emit("20_stress_adversarial_churn", "stress", lines, "interleaved add/edit/del/undo/query churn")


def func_multibook_rank():
    lines = ["BOOK zz last", "BOOK aa first", "BOOK mm middle"]
    plan = [("n1", "zz", 5, "top"), ("n2", "aa", 5, "tie"), ("n3", "mm", 4, "mid"),
            ("n4", "aa", 2, "low"), ("n5", "zz", 3, "more"), ("n6", "mm", 1, "tiny")]
    for nid, bid, prio, txt in plan:
        lines.append("ADD %s %s %d %s" % (nid, bid, prio, txt))
    lines.extend(["RANK 6", "DEL n2", "STATS", "UNDO", "STATS", "FIND aa -", "QUIT"])
    emit("21_func_multi_book_rank", "functional", lines, "identical scores across notebooks and top-book ties")


def edge_whitespace():
    lines = [
        "  BOOK   b1    padded   ",
        "\tADD\tn1\tb1\t3\tspaced\t",
        "   FIND   b1   spaced   ",
        "RANK    2",
        "STATS",
        "QUIT",
    ]
    emit("22_edge_whitespace_tokens", "boundary", lines, "tabs and repeated separators are token-neutral")


def main():
    os.makedirs(CASES, exist_ok=True)
    smoke_basic()
    smoke_workflow()
    func_book_add()
    func_edit_del()
    func_find_scope()
    func_rank_ties()
    func_undo_replay()
    func_stats_median()
    func_cipher_roundtrip()
    func_cross_state()
    edge_empty()
    edge_thresholds()
    edge_zero_neg()
    edge_single_ties()
    cf_early_exits()
    cf_loop_break()
    err_syntax_args()
    err_domain_recovery()
    stress_scale()
    stress_churn()
    func_multibook_rank()
    edge_whitespace()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p162_secret_note_keeper",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES_LIST))


if __name__ == "__main__":
    main()
