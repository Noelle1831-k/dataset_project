#!/usr/bin/env python3
"""Deterministic case generator for p371_text_snippet_organizer."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(ROOT, "cases")
TASK_ID = "p371_text_snippet_organizer"
WORDS = ["sliding", "window", "retry", "planner", "snippet", "buffer", "cache", "vector", "stream", "cursor"]
TAGS = ["net", "db", "ui", "cli", "misc", "test"]


def a(sid, tag, lang, chars, score, desc):
    return "ADD {0} {1} {2} {3} {4} {5}".format(sid, tag, lang, chars, score, desc)


def basic():
    return [
        a("s1", "python", "py", 120, 9000, "list comprehension helper"),
        a("s2", "sql", "db", 64, 7500, "join two tables safely"),
        "GET s1",
        "TOP 1 *",
        "STATS *",
        "GET nope",
    ]


def workflow():
    return [
        a("s1", "net", "py", 88, 6000, "tcp handshake notes"),
        a("s2", "ui", "js", 42, 8200, "debounce helper"),
        "RETAG s2 front",
        "UPD s1 90 6100 tcp handshake retry notes",
        "SEARCH retry",
        "TOP 2 *",
        "DEL s2",
        "STATS front",
        "UNDO",
        "GET s2",
    ]


def add_get():
    return [
        a("g1", "net", "py", 12, 100, "socket read loop"),
        a("g2", "db", "sql", 300, 4200, "index scan plan"),
        a("g3", "ui", "js", 7, 8800, "focus trap"),
        a("g4", "misc", "go", 55, 3300, "worker pool sizing"),
        "GET g1",
        "GET g2",
        "GET g3",
        "GET g4",
        "GET ghost",
        a("g1", "net", "py", 1, 1, "duplicate"),
        "STATS *",
    ]


def update_del():
    return [
        a("u1", "net", "py", 40, 5000, "first body"),
        a("u2", "db", "sql", 80, 6100, "second body"),
        a("u3", "ui", "js", 20, 7200, "third body"),
        "UPD u1 200 9100 rewritten body",
        "GET u1",
        "UPD u9 10 10 ghost body",
        "DEL u2",
        "GET u2",
        "DEL u2",
        "STATS *",
        "TOP 5 *",
    ]


def topk():
    return [
        a("a1", "net", "py", 50, 9000, "tie alpha"),
        a("b2", "net", "py", 50, 9000, "tie bravo"),
        a("c3", "net", "py", 40, 9000, "shorter tie"),
        a("d4", "net", "py", 30, 9500, "top score"),
        a("e5", "db", "sql", 10, 9500, "db only"),
        "TOP 3 *",
        "TOP 10 *",
        "TOP 0 net",
        "TOP 6 net",
        "TOP 2 db",
        "TOP -1 net",
    ]


def search():
    return [
        a("f1", "net", "py", 30, 5000, "retry backoff helper"),
        a("f2", "db", "sql", 44, 5000, "retry budget planner"),
        a("f3", "ui", "js", 25, 9000, "cache eviction notes"),
        a("f4", "misc", "go", 60, 4000, "cursor pagination walkthrough"),
        "SEARCH retry",
        "SEARCH retry budget",
        "SEARCH cache",
        "SEARCH zzz",
        "SEARCH RETRY",
        "SEARCH",
    ]


def undo_chain():
    return [
        a("h1", "net", "py", 30, 4000, "first draft"),
        a("h2", "db", "sql", 60, 5000, "second draft"),
        a("h3", "ui", "js", 90, 6000, "third draft"),
        "UPD h1 44 4400 first rewrite",
        "RETAG h2 fresh",
        "DEL h3",
        "UNDO",
        "GET h3",
        "UNDO",
        "GET h2",
        "UNDO",
        "GET h1",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS *",
    ]


def retag_stats():
    return [
        a("r1", "net", "py", 10, 1000, "one"),
        a("r2", "net", "py", 20, 2000, "two"),
        a("r3", "db", "sql", 30, 3000, "three"),
        a("r4", "db", "sql", 41, 4000, "four"),
        "RETAG r2 archive",
        "STATS *",
        "STATS net",
        "STATS archive",
        "STATS db",
        "RETAG r1 Bad",
        "RETAG zz net",
        "STATS Bad",
    ]


def wrap():
    return [
        a("w1", "misc", "py", 35, 5000, "alpha beta gamma delta epsilon zeta"),
        "WRAP w1 5",
        "WRAP w1 12",
        "WRAP w1 200",
        "WRAP w1 1",
        "WRAP ghost 4",
        "WRAP w1 abc",
        "WRAP w1",
    ]


def capacity():
    lines = []
    for i in range(64):
        lines.append(a("cap%02d" % i, TAGS[i % len(TAGS)], "py", i, 100 + i, "slot number %d" % i))
    lines.append(a("cap64", "net", "py", 10, 500, "overflow slot"))
    lines.append("STATS *")
    lines.append("DEL cap10")
    lines.append(a("cap64", "net", "py", 10, 500, "refill slot"))
    lines.append("TOP 2 *")
    lines.append("GET cap10")
    return lines


def cross():
    return [
        a("x1", "net", "py", 70, 5000, "tcp keepalive tuning"),
        a("x2", "net", "py", 15, 8000, "dns cache probe"),
        a("x3", "db", "sql", 33, 5000, "vacuum schedule"),
        "UPD x3 35 5200 vacuum schedule weekly",
        "SEARCH cache",
        "TOP 2 net",
        "STATS net",
        "RETAG x1 infra",
        "STATS infra",
        "DEL x2",
        "TOP 3 *",
        "UNDO",
        "GET x2",
        "WRAP x3 10",
    ]


def empty_case():
    return ["", "   ", "\t", ""]


def thresholds():
    return [
        a("t01", "net", "py", 0, 0, "zero chars zero score"),
        a("t02", "net", "py", 1000000, 10000, "max chars max score"),
        a("t03", "net", "py", 1000001, 5000, "too many chars"),
        a("t04", "net", "py", 10, 10001, "score clue"),
        a("t05", "net", "py", -0, 0, "signed zero chars"),
        a("t06", "net", "py", -5, 100, "negative chars"),
        "GET t02",
        "TOP 100 *",
        "TOP 101 *",
        "WRAP t01 1",
        "WRAP t02 200",
        "WRAP t02 0",
        "WRAP t02 201",
        a("abcdefghijkl", "abcdefghij", "abcdef", 5, 5, "long names ok"),
        a("abcdefghijklm", "net", "py", 5, 5, "id too long"),
        a("n2", "abcdefghijk", "py", 5, 5, "tag too long"),
        a("n3", "net", "python3", 5, 5, "lang too long"),
    ]


def zero_neg():
    return [
        a("z1", "net", "py", 0, 0, "all zero"),
        a("z2", "net", "py", -0, -0, "signed zeros"),
        a("z3", "net", "py", -1, 0, "neg chars"),
        a("z4", "net", "py", 0, -1, "neg score"),
        a("z5", "net", "py", +7, +8, "plus signs"),
        "GET z1",
        "GET z2",
        "GET z5",
        "STATS net",
        "DEL z1",
        "STATS net",
    ]


def single_ties():
    return [
        a("q1", "tag", "py", 10, 500, "only one"),
        "GET q1",
        "TOP 5 *",
        "TOP 5 tag",
        "TOP 5 nope",
        "STATS nope",
        "STATS tag",
        a("q2", "tag", "py", 10, 500, "tie same chars"),
        a("q3", "tag", "py", 10, 500, "tie same chars again"),
        a("q4", "tag", "py", 5, 500, "shorter tie"),
        "TOP 10 tag",
        "TOP 4 tag",
    ]


def early_exits():
    return [
        a("e1", "net", "py", 20, 1000, "keep me"),
        "TOP x *",
        "GET e1",
        "QUIT",
        a("e2", "net", "py", 20, 1000, "never added"),
        "DEL e1",
    ]


def loop_continue():
    lines = []
    for i in range(40):
        lines.append(a("L%02d" % i, "net", "py", i, 1000 + i, "pair number %d" % i))
        lines.append("DEL L%02d" % i)
    for i in range(70):
        lines.append("UNDO")
    lines.append("STATS *")
    for i in range(3):
        lines.append("UNDO")
    return lines


def err_syntax():
    return [
        "ADD",
        "ADD x",
        "ADD x tag py 1",
        "ADD x tag py 1 2",
        "UPD",
        "UPD x",
        "RETAG",
        "RETAG x",
        "DEL",
        "GET",
        "TOP",
        "TOP 1",
        "STATS",
        "WRAP",
        "WRAP x",
        "BOGUS cmd now",
        "add x tag py 1 2 lower",
        "ADD x Bad py 1 2 upper tag",
    ]


def err_recovery():
    return [
        "DEL ghost",
        "ADD ok1 net py 10 100 recover one",
        "ADD ok1 net py 10 100 duplicate then",
        "UPD ok1 abc 100 bad chars",
        "UPD ok1 12 99999 bad score",
        "UPD ok1 12 100 fine update",
        "GET ok1",
        "RETAG ok1 db",
        "TOP 3 db",
        "WRAP ok1 0",
        "WRAP ok1 3",
        "SEARCH fine",
        "STATS db",
    ]


def stress_scale():
    rng = random.Random(2026)
    lines = []
    for i in range(600):
        rid = "s%03d" % rng.randrange(0, 90)
        tag = TAGS[rng.randrange(0, len(TAGS))]
        mode = i % 10
        if mode < 4:
            desc = " ".join(WORDS[rng.randrange(0, len(WORDS))] for _ in range(1 + rng.randrange(0, 3)))
            lines.append(a(rid, tag, "py", rng.randrange(0, 400), rng.randrange(0, 10001), desc))
        elif mode < 6:
            lines.append("UPD {0} {1} {2} churn body {3}".format(rid, rng.randrange(0, 400), rng.randrange(0, 10001), i))
        elif mode == 6:
            lines.append("RETAG {0} {1}".format(rid, tag))
        elif mode == 7:
            lines.append("DEL {0}".format(rid))
        elif mode == 8:
            lines.append("TOP {0} {1}".format(rng.randrange(0, 6), tag))
        else:
            pick = rng.randrange(0, 5)
            if pick == 0:
                lines.append("SEARCH " + WORDS[rng.randrange(0, len(WORDS))])
            elif pick == 1:
                lines.append("STATS " + tag)
            elif pick == 2:
                lines.append("WRAP {0} {1}".format(rid, 1 + rng.randrange(1, 40)))
            elif pick == 3:
                lines.append("UNDO")
            else:
                lines.append("GET " + rid)
    return lines


def stress_churn():
    rng = random.Random(77)
    pool = ["k%02d" % i for i in range(24)]
    lines = []
    for i in range(520):
        rid = pool[rng.randrange(0, len(pool))]
        step = i % 6
        if step == 0:
            lines.append(a(rid, TAGS[rng.randrange(0, len(TAGS))], "py", rng.randrange(0, 200), rng.randrange(0, 10001), "churn cell " + str(i)))
        elif step == 1:
            lines.append("UPD {0} {1} {2} churn rewrite {3}".format(rid, rng.randrange(0, 200), rng.randrange(0, 10001), i))
        elif step == 2:
            lines.append("TOP {0} *".format(rng.randrange(0, 8)))
        elif step == 3:
            lines.append("DEL " + rid)
        elif step == 4:
            lines.append("UNDO")
            lines.append("UNDO")
        else:
            lines.append("STATS " + TAGS[rng.randrange(0, len(TAGS))])
            lines.append("SEARCH churn")
    lines.append("TOP 5 *")
    lines.append("STATS *")
    return lines


def history_overflow():
    lines = []
    for i in range(80):
        lines.append(a("m%02d" % i, "net", "py", i, 2000 + i, "entry number %d" % i))
    for i in range(70):
        lines.append("UNDO")
    lines.append("STATS *")
    lines.append("UNDO")
    return lines


DESCRIPTIONS = {
    "01_smoke_basic": "Minimal add, point read, single-row ranking and aggregate stats.",
    "02_smoke_workflow": "End-to-end add, retag, update, search, delete and undo recovery.",
    "03_func_add_get": "ADD validation including duplicate id rejection and GET projection of every field.",
    "04_func_update_del": "UPD replaces chars/score/desc; DEL removes rows; missing ids are rejected.",
    "05_func_topk_rank": "Ranking by score desc, chars asc, id asc with k clipping and bad k.",
    "06_func_search": "Substring search over descriptions, multi-word needle, case sensitivity, no hits.",
    "07_func_undo_chain": "LIFO replay of DEL, RETAG, UPD and ADD followed by NOHIST exhaustion.",
    "08_func_retag_stats": "Retag moves rows between tag groups and reshapes odd/even medians.",
    "09_func_wrap_render": "Greedy word wrap at widths 1, 5, 12 and 200 plus argument guards.",
    "10_func_capacity_limit": "Capacity 64 enforced, ERR FULL on overflow, refill after delete.",
    "11_func_cross_commands": "Interleaved CRUD, search, ranking, stats, retag and wrap share one state.",
    "12_edge_empty": "Whitespace-only stdin produces no output and exit code 0.",
    "13_edge_thresholds": "Exact inclusive bounds for chars, score, k, width, id, tag and lang.",
    "14_edge_zero_neg_extremes": "Signed zero accepted, negative metrics rejected, plus signs parsed.",
    "15_edge_single_and_ties": "Single-row pools, identical scores and full tie-break ordering.",
    "16_cf_early_exits": "QUIT terminates mid-stream after a rejected command; later lines ignored.",
    "17_cf_loop_continue_break": "Undo stack shift loop drops the oldest entry; 70 pops exhaust it.",
    "18_err_syntax_args": "Every command rejects wrong arity or unknown verbs without dying.",
    "19_err_domain_recovery": "Domain errors (missing id, bad range, duplicate) followed by valid recovery.",
    "20_stress_scale": "600 deterministic mixed commands across 90 ids and 6 tags.",
    "21_stress_adversarial_churn": "520 interleaved add/update/delete/undo/query/stat commands.",
    "22_func_history_overflow": "History cap of 64 keeps only the newest mutations for replay.",
}


def build_cases():
    return [
        ("01_smoke_basic", "smoke", basic()),
        ("02_smoke_workflow", "smoke", workflow()),
        ("03_func_add_get", "functional", add_get()),
        ("04_func_update_del", "functional", update_del()),
        ("05_func_topk_rank", "functional", topk()),
        ("06_func_search", "functional", search()),
        ("07_func_undo_chain", "functional", undo_chain()),
        ("08_func_retag_stats", "functional", retag_stats()),
        ("09_func_wrap_render", "functional", wrap()),
        ("10_func_capacity_limit", "functional", capacity()),
        ("11_func_cross_commands", "functional", cross()),
        ("12_edge_empty", "boundary", empty_case()),
        ("13_edge_thresholds", "boundary", thresholds()),
        ("14_edge_zero_neg_extremes", "boundary", zero_neg()),
        ("15_edge_single_and_ties", "boundary", single_ties()),
        ("16_cf_early_exits", "control_flow", early_exits()),
        ("17_cf_loop_continue_break", "control_flow", loop_continue()),
        ("18_err_syntax_args", "error_handling", err_syntax()),
        ("19_err_domain_recovery", "error_handling", err_recovery()),
        ("20_stress_scale", "stress", stress_scale()),
        ("21_stress_adversarial_churn", "stress", stress_churn()),
        ("22_func_history_overflow", "functional", history_overflow()),
    ]


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, lines in build_cases():
        text = "\n".join(lines)
        if len(lines) > 0:
            text += "\n"
        with open(os.path.join(CASE_DIR, cid + ".in"), "w", encoding="utf-8") as fh:
            fh.write(text)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": DESCRIPTIONS[cid],
        })
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated {0} cases".format(len(manifest["cases"])))


if __name__ == "__main__":
    main()
