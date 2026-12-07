#!/usr/bin/env python3
"""Deterministic generator for the SafeScan semantic-preservation suite."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"
RNG = random.Random(2026)

KINDS = ["FILE", "APP", "SYS"]


def add(item_id, kind, size, digest, severity):
    return "ADD %s %s %s %s %s" % (item_id, kind, size, digest, severity)


def scan(item_id):
    return "SCAN %s" % item_id


def integrity(item_id, digest):
    return "INTEGRITY %s %s" % (item_id, digest)


def show(item_id):
    return "SHOW %s" % item_id


def listing(scope, minimum):
    return "LIST %s %s" % (scope, minimum)


def rank(limit):
    return "RANK %s" % limit


def set_threshold(value):
    return "SET %s" % value


def delete(item_id):
    return "DEL %s" % item_id


UNDO = "UNDO"
STATS = "STATS"
HIST = "HIST"


def hexhash(length):
    return "".join(RNG.choice("0123456789abcdef") for _ in range(length))


def build_cases():
    cases = []

    cases.append((
        "01_smoke_basic", "smoke", "Three artifact kinds registered, scanned and reported.",
        [add(1, "FILE", 2048, "ab12cd34", 10), add(2, "APP", 8192, "ff00aa11", 45),
         add(3, "SYS", 4096, "0123456789abcdef", 70), scan(1), scan(2), scan(3),
         show(3), listing("ALL", 0), rank(3), STATS],
    ))
    cases.append((
        "02_smoke_workflow", "smoke", "Register, scan, verify, retune, list, rank and undo.",
        [add(10, "FILE", 1024, "aaaa1111", 20), add(11, "APP", 4096, "bbbb2222", 55),
         add(12, "SYS", 16384, "cccc3333", 40), scan(10), scan(11), integrity(11, "deadbeef"),
         set_threshold(40), scan(12), listing("APP", 0), rank(2), HIST, UNDO, show(11), STATS],
    ))
    cases.append((
        "03_func_add_show", "functional", "ADD normalization plus SHOW projections and duplicate guards.",
        [add(21, "file", 512, "ABCD1234", 5), add(22, "App", 2048, "00ff00ff", 60),
         add(23, "sys", 0, "99998888", 100), add(21, "FILE", 10, "11112222", 1),
         show(21), show(22), show(23), show(9999), show(0), scan(22), show(22)],
    ))
    cases.append((
        "04_func_scan_scores", "functional", "Score formula across size caps, hash entropy and clamping.",
        [add(31, "FILE", 0, "0000", 0), add(32, "FILE", 1023, "abcd", 100),
         add(33, "SYS", 30720, "ffffffff", 0), add(34, "APP", 8191, "deadbeef", 50),
         add(35, "FILE", 1024, "12345678", 50), add(36, "SYS", 30721, "0f0f0f0f", 90),
         scan(31), scan(32), scan(33), scan(34), scan(35), scan(36), scan(33),
         show(33), HIST],
    ))
    cases.append((
        "05_func_integrity", "functional", "Hash verification, tamper flagging and repair by match.",
        [add(41, "APP", 4096, "cafe0001", 30), add(42, "SYS", 8192, "beef0002", 65),
         scan(41), integrity(41, "CAFE0001"), integrity(42, "12345678"), show(42),
         integrity(42, "beef0002"), show(42), UNDO, show(42), STATS],
    ))
    cases.append((
        "06_func_list_filter", "functional", "Scope and minimum-score filtering with empty result sets.",
        [add(51, "FILE", 1024, "11110000", 10), add(52, "APP", 2048, "22220000", 40),
         add(53, "SYS", 4096, "33330000", 80), add(54, "FILE", 8192, "44440000", 95),
         add(55, "APP", 512, "55550000", 55), add(56, "SYS", 16384, "66660000", 5),
         scan(51), scan(53), scan(54), scan(55), listing("ALL", 0), listing("FILE", 0),
         listing("APP", 50), listing("SYS", 80), listing("ALL", 100), listing("NOPE", 0),
         listing("ALL", -1), listing("ALL", 101), "LIST ALL"],
    ))
    cases.append((
        "07_func_rank_ties", "functional", "Equal scores break ties by ascending id; k clamping.",
        [add(9, "FILE", 1024, "abcdef01", 50), add(5, "FILE", 1024, "abcdef01", 50),
         add(3, "FILE", 1024, "abcdef01", 50), add(7, "SYS", 2048, "aaaa0001", 20),
         scan(9), scan(5), scan(3), scan(7), rank(2), rank(10), rank(1), rank(0), rank(-3),
         rank(4)],
    ))
    cases.append((
        "08_func_undo_chain", "functional", "Nested undo replay over ADD, SCAN, SET, DEL and INTEGRITY.",
        [add(61, "FILE", 1024, "0a0b0c0d", 12), add(62, "APP", 2048, "1a1b1c1d", 33),
         add(63, "SYS", 4096, "2a2b2c2d", 77), scan(61), set_threshold(25), delete(62),
         integrity(61, "ffffffff"), UNDO, UNDO, UNDO, UNDO, UNDO, UNDO, show(61),
         show(62), show(63), HIST, STATS],
    ))
    cases.append((
        "09_func_stats_median", "functional", "Integer mean and odd/even median across deletions.",
        [add(71, "FILE", 1024, "10000001", 11), add(72, "APP", 1024, "20000002", 23),
         add(73, "SYS", 1024, "30000003", 37), add(74, "FILE", 2048, "40000004", 48),
         add(75, "APP", 2048, "50000005", 61), scan(71), scan(72), scan(73), scan(74),
         scan(75), STATS, delete(73), STATS, delete(71), STATS],
    ))
    cases.append((
        "10_func_threshold_alerts", "functional", "Threshold sweeps change alert verdicts and counters.",
        [add(81, "FILE", 1024, "aaaabbbb", 58), add(82, "APP", 1024, "ccccdddd", 55),
         set_threshold(0), scan(81), scan(82), set_threshold(100), scan(81), scan(82),
         set_threshold(60), scan(81), show(81), STATS, UNDO, STATS],
    ))
    cases.append((
        "11_edge_empty", "boundary", "Blank and whitespace-only input yields no output.",
        ["", "   ", "\t", "     \t     ", ""],
    ))
    cases.append((
        "12_edge_thresholds", "boundary", "Exact == vs < boundaries for size caps, findings and scores.",
        [add(91, "FILE", 30720, "abcd1234", 40), add(92, "FILE", 30721, "abcd1234", 40),
         add(93, "FILE", 8191, "abcd1234", 40), add(94, "FILE", 8192, "abcd1234", 40),
         add(95, "FILE", 0, "abcd1234", 0), add(96, "FILE", 0, "abcd1234", 100),
         scan(91), scan(92), scan(93), scan(94), scan(95), scan(96),
         set_threshold(0), scan(95), set_threshold(100), scan(96),
         listing("ALL", 100), listing("ALL", 0), rank(6), rank(7)],
    ))
    cases.append((
        "13_edge_zero_neg_extremes", "boundary", "Zero values, signed literals and out-of-domain extremes.",
        [add(1, "FILE", 0, "0000", 0), scan(1), add(2, "FILE", -1, "aa11", 5),
         add(3, "FILE", 1, "aa11", -5), add(0, "FILE", 1, "aa11", 5),
         add(10000, "FILE", 1, "aa11", 5), add(4, "FILE", +10, "AAAA", +7),
         scan(4), scan(-1), rank(-2), set_threshold(-1), set_threshold(101),
         add(5, "SYS", 1000000000, "ffffffff", 100), add(6, "SYS", 1000000001, "ffffffff", 100),
         show(4), STATS],
    ))
    cases.append((
        "14_edge_single_and_ties", "boundary", "Single-element and empty registries with tied scores.",
        [add(101, "APP", 1024, "abcdef99", 30), rank(1), listing("ALL", 0), STATS,
         delete(101), rank(1), STATS, add(102, "SYS", 512, "12341234", 50),
         add(103, "APP", 512, "12341234", 50), scan(102), scan(103), rank(2), listing("ALL", 0)],
    ))
    cases.append((
        "15_edge_hash_len", "boundary", "Hash length and alphabet edges, including case folding.",
        [add(111, "FILE", 1, "abc", 5), add(112, "FILE", 1, "abcd", 5),
         add(113, "FILE", 1, "0123456789abcdef", 5), add(114, "FILE", 1, "0123456789abcdef0", 5),
         add(115, "FILE", 1, "zzzz", 5), add(116, "FILE", 1, "12g4", 5),
         add(117, "APP", 1, "ABCDEF12", 5), integrity(117, "abcdef12"), integrity(117, "ABCDEF12"),
         show(112), show(113)],
    ))
    return cases


def build_control_cases():
    return [
        (
            "16_cf_early_exits", "control_flow", "Guard clauses exit before mutation on bad identifiers.",
            [scan(201), integrity(201, "abcd"), delete(201), show(201), rank(0),
             add(201, "FILE", 1024, "abcd0001", 15), scan(201), show(201),
             integrity(201, "abcd0002"), show(201), delete(201), show(201), STATS],
        ),
        (
            "17_cf_loop_continue_break", "control_flow", "Filter sweeps and undo drain until the stack empties.",
            [add(211, "FILE", 1024, "10001000", 9), add(212, "APP", 2048, "20002000", 35),
             add(213, "SYS", 4096, "30003000", 68), add(214, "FILE", 8192, "40004000", 91),
             scan(211), scan(212), scan(213), scan(214),
             listing("ALL", 0), listing("ALL", 20), listing("ALL", 40),
             listing("ALL", 60), listing("ALL", 80), listing("ALL", 100),
             UNDO, UNDO, UNDO, UNDO, UNDO, UNDO, UNDO, UNDO,
             STATS, HIST],
        ),
        (
            "18_cf_short_circuit", "control_flow", "Tampered low-score artifacts still raise alerts.",
            [add(221, "FILE", 0, "0000", 0), set_threshold(100), scan(221),
             integrity(221, "ffff"), show(221), scan(221), set_threshold(0), scan(221),
             add(222, "APP", 0, "1111", 0), scan(222), integrity(222, "2222"),
             scan(222), STATS, rank(2)],
        ),
    ]


def build_error_cases():
    return [
        (
            "19_err_syntax_args", "error_handling", "Every command rejects wrong arity and non-numeric tokens.",
            ["ADD", "ADD 231", "ADD 231 FILE 1024 abcd", "ADD 231 FILE 1024 abcd 5 EXTRA",
             "SCAN", "SCAN 231 231", "INTEGRITY 231", "INTEGRITY 231 abcd EXTRA",
             "SET", "SET 10 20", "DEL", "DEL 231 231", "SHOW", "SHOW 231 231",
             "LIST", "LIST ALL", "LIST ALL 0 EXTRA", "RANK", "RANK 2 3", "STATS 1",
             "HIST 1", "UNDO 2", "ADD abc FILE 1024 abcd 5", "SCAN abc",
             "RANK abc", "SET abc", "FLY 1", "", add(231, "FILE", 1024, "abcd", 5), scan(231)],
        ),
        (
            "20_err_domain_recovery", "error_handling", "Domain violations followed by valid recovery traffic.",
            [add(241, "DISK", 10, "abcd", 5), add(242, "FILE", 10, "xy", 5),
             add(243, "FILE", 10, "abcd", 200), add(243, "FILE", 10, "abcd", 5),
             add(243, "APP", 4096, "abcd1234", 30), scan(243), show(243),
             integrity(244, "abcd"), integrity(243, "zzzz"), scan(244), delete(244),
             add(245, "SYS", 2048, "99990000", 88), scan(245), listing("ALL", 0),
             rank(2), STATS, UNDO, UNDO, STATS],
        ),
    ]


def build_stress_cases():
    scale = []
    for item_id in range(1, 201):
        scale.append(add(item_id, RNG.choice(KINDS), RNG.randint(0, 50000), hexhash(8), RNG.randint(0, 100)))
    for item_id in range(1, 201):
        scale.append(scan(item_id))
    for step in range(8):
        scale.append(listing(RNG.choice(["ALL", "FILE", "APP", "SYS"]), RNG.randint(0, 80)))
        scale.append(rank(RNG.randint(1, 40)))
        scale.append(STATS)
    for item_id in range(1, 41):
        scale.append(integrity(item_id, hexhash(8) if item_id % 3 else ""))
    for value in (0, 25, 50, 75, 100, 60):
        scale.append(set_threshold(value))
    for _ in range(40):
        scale.append(UNDO)
    scale.append(HIST)
    scale.append(STATS)

    churn = []
    for item_id in range(301, 361):
        churn.append(add(item_id, RNG.choice(KINDS), RNG.randint(0, 20000), hexhash(6), RNG.randint(0, 100)))
    for step in range(60):
        item_id = RNG.randint(301, 372)
        move = step % 12
        if move == 0:
            churn.append(scan(item_id))
        elif move == 1:
            churn.append(add(360 + step, RNG.choice(KINDS), RNG.randint(0, 9000), hexhash(4), RNG.randint(0, 100)))
        elif move == 2:
            churn.append(delete(item_id))
        elif move == 3:
            churn.append(UNDO)
        elif move == 4:
            churn.append(integrity(item_id, hexhash(6)))
        elif move == 5:
            churn.append(set_threshold(RNG.randint(0, 100)))
        elif move == 6:
            churn.append(listing("ALL", RNG.randint(0, 90)))
        elif move == 7:
            churn.append(rank(RNG.randint(1, 12)))
        elif move == 8:
            churn.append(STATS)
        elif move == 9:
            churn.append(UNDO)
        elif move == 10:
            churn.append(show(item_id))
        else:
            churn.append(delete(item_id + 1))
    for _ in range(20):
        churn.append(UNDO)
    churn.append(STATS)

    return [
        ("21_stress_scale", "stress", "600+ deterministic commands over a 200-artifact registry.", scale),
        ("22_stress_adversarial_churn", "stress", "Interleaved add/del/scan/undo churn with recovery.", churn),
    ]


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    cases = build_cases() + build_control_cases() + build_error_cases() + build_stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p075_safescan",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, description, lines in cases:
        text = "\n".join(lines)
        if text:
            text += "\n"
        in_file = "cases/%s.in" % case_id
        out_file = "cases/%s.out" % case_id
        (CASES_DIR / ("%s.in" % case_id)).write_text(text, encoding="utf-8")
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": in_file,
            "out_file": out_file,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    (BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
