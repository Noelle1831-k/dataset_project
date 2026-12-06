"""Deterministic case generator for the Headlinr protocol suite."""

import json
import os
import random

SEED = 2026
ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")

TOPICS = ["tech", "world", "biz", "sport", "sci"]
SOURCES = ["wire", "daily", "globe", "post"]

RNG = random.Random(SEED)


def blank_pad(n):
    return [""] * n


def smoke_basic():
    return [
        "ADD a1 tech wire 80 300",
        "ADD a2 world daily 40 500 B",
        "ADD a3 biz globe 60 120",
        "LIST",
        "GET a1",
        "STATS",
        "QUIT",
    ]


def smoke_workflow():
    return [
        "ADD a1 tech wire 55 200",
        "PREF T tech 9",
        "PREF S wire 8",
        "BOOK a1 1",
        "TOP 1",
        "UPDATE a1 70 250",
        "DEL a1",
        "UNDO 3",
        "STATS",
        "QUIT",
    ]


def func_add_list():
    lines = []
    for i in range(6):
        topic = TOPICS[i % len(TOPICS)]
        source = SOURCES[i % len(SOURCES)]
        lines.append("ADD n%d %s %s %d %d" % (i, topic, source, 20 + i * 10, 100 + i * 40))
    lines.append("ADD n6 tech wire 10 50 B")
    lines.append("LIST tech")
    lines.append("LIST * wire")
    lines.append("LIST sport *")
    lines.append("LIST tech wire")
    lines.append("LIST zzz *")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def func_pref_ranking():
    return [
        "ADD a1 tech wire 50 200",
        "ADD a2 world daily 50 200",
        "ADD a3 biz globe 50 200",
        "TOP 3",
        "PREF T tech 9",
        "PREF S globe 9",
        "PREF T world 1",
        "TOP 3",
        "DROP S globe",
        "TOP 3",
        "DROP T tech",
        "TOP 3",
        "QUIT",
    ]


def func_bookmark_bonus():
    return [
        "ADD a1 sci post 40 400",
        "ADD a2 sci post 40 400",
        "ADD a3 sci post 40 400",
        "TOP 3",
        "BOOK a3 1",
        "TOP 3",
        "BOOK a3 0",
        "TOP 3",
        "UNDO 1",
        "TOP 3",
        "STATS",
        "QUIT",
    ]


def func_update_relevance():
    lines = ["ADD u1 tech wire 30 150", "ADD u2 tech wire 60 80", "TOP 2"]
    lines.append("UPDATE u1 95 150")
    lines.append("TOP 2")
    lines.append("UPDATE u2 0 1000")
    lines.append("TOP 2")
    lines.append("GET u1")
    lines.append("GET u2")
    lines.append("UPDATE u1 50 10")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def func_delete_undo():
    lines = []
    for i in range(4):
        lines.append("ADD d%d %s %s %d %d" % (i, TOPICS[i], SOURCES[i], 30 + i, 100 + i * 50))
    lines.append("DEL d1")
    lines.append("LIST")
    lines.append("UNDO")
    lines.append("LIST")
    lines.append("DEL d0")
    lines.append("DEL d2")
    lines.append("LIST")
    lines.append("UNDO 2")
    lines.append("LIST")
    lines.append("GET d0")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def func_undo_stack_multi():
    return [
        "ADD a1 tech wire 40 100",
        "PREF T tech 8",
        "UPDATE a1 60 220",
        "BOOK a1 1",
        "TOP 1",
        "UNDO 5",
        "STATS",
        "LIST",
        "UNDO 1",
        "UNDO 1",
        "UNDO 1",
        "UNDO 1",
        "UNDO 1",
        "UNDO 1",
        "STATS",
        "QUIT",
    ]


def func_top_ties():
    return [
        "ADD t1 tech wire 50 300",
        "ADD t2 tech wire 50 300",
        "ADD t3 tech wire 50 500",
        "ADD t4 tech wire 50 100 B",
        "ADD t5 tech wire 90 10",
        "TOP 2",
        "TOP 1",
        "TOP 100",
        "QUIT",
    ]


def func_stats_aggregates():
    return [
        "ADD s1 sci post 10 50",
        "ADD s2 sci post 30 400 B",
        "ADD s3 tech wire 70 700",
        "ADD s4 tech daily 90 20 B",
        "ADD s5 biz globe 20 900",
        "STATS",
        "PREF T tech 9",
        "STATS",
        "BOOK s5 1",
        "STATS",
        "DEL s2",
        "STATS",
        "QUIT",
    ]


def edge_empty():
    return ["", "   ", "\t", "", "QUIT", ""]


def edge_thresholds():
    return [
        "ADD lo tech wire 0 1",
        "ADD hi tech wire 100 1000",
        "ADD mid tech wire 100 401",
        "PREF T tech 1",
        "TOP 3",
        "PREF T tech 9",
        "TOP 3",
        "PREF S wire 1",
        "TOP 3",
        "PREF S wire 9",
        "TOP 3",
        "LIST * *",
        "TOP 100",
        "STATS",
        "QUIT",
    ]


def edge_zero_neg_extremes():
    return [
        "ADD z1 tech wire -5 100",
        "ADD z2 tech wire 50 -10",
        "ADD z3 tech wire 0 1",
        "PREF T tech 0",
        "PREF T tech -3",
        "PREF T tech 10",
        "PREF T tech -999999999",
        "BOOK z3 5",
        "BOOK z3 -1",
        "ADD z4 tech wire 100 999999999",
        "TOP 0",
        "TOP -3",
        "TOP 999",
        "GET z3",
        "STATS",
        "QUIT",
    ]


def edge_single_and_ties():
    return [
        "ADD only sci post 33 333 B",
        "TOP 1",
        "TOP 64",
        "LIST sci",
        "LIST * *",
        "GET only",
        "STATS",
        "PREF T sci 9",
        "TOP 1",
        "BOOK only 1",
        "TOP 1",
        "UNDO 3",
        "STATS",
        "QUIT",
    ]


def cf_early_exits():
    return [
        "DEL ghost",
        "",
        "GET ghost",
        "DROP T ghost",
        "DROP S ghost",
        "UNDO",
        "UPDATE ghost 10 10",
        "ADD g1 tech wire 20 120",
        "ADD g1 tech wire 20 120",
        "ADD g2 world daily 30 90 B",
        "ADD g3 world equity 0 5",
        "LIST world *",
        "BOOK g2 0",
        "UNDO 2",
        "STATS",
        "EOF",
        "ADD never tech wire 1 1",
    ]


def cf_loop_continue_break():
    lines = []
    for i in range(10):
        lines.append("ADD c%d %s %s %d %d" % (i, TOPICS[i % 5], SOURCES[i % 4], 10 + i * 9, 60 + i * 31))
    lines.append("LIST * *")
    lines.append("LIST tech *")
    lines.append("LIST * post")
    lines.append("LIST tech post")
    lines.append("LIST sci daily")
    lines.append("LIST * zzz")
    lines.append("TOP 4")
    for i in range(0, 10, 3):
        lines.append("DEL c%d" % i)
    lines.append("LIST")
    lines.append("UNDO 4")
    lines.append("LIST")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def err_syntax_args():
    return [
        "ADD",
        "ADD a1",
        "ADD a1 tech",
        "ADD a1 tech wire",
        "ADD a1 tech wire 80",
        "ADD a1 tech wire 80 300 B extra",
        "ADD bad-id tech wire 80 300",
        "ADD a1 te!ch wire 80 300",
        "ADD a1 tech wire 8x 300",
        "PREF",
        "PREF X tech 5",
        "PREF T tech",
        "PREF T tech seven",
        "PREF T tech 10",
        "DROP",
        "DROP Q tech",
        "UPDATE a1 80",
        "UPDATE a1 80 300 9",
        "UNDO abc",
        "UNDO 0",
        "TOP",
        "TOP two",
        "TOP 0",
        "TOP 101",
        "LIST a b c",
        "GET",
        "GET a1 extra",
        "BOOK a1",
        "BOOK a1 2",
        "BOOK a1 yes",
        "STATS extra",
        "BOGUS x y",
        "QUIT",
    ]


def err_domain_recovery():
    return [
        "STATS",
        "GET missing1",
        "DEL missing2",
        "UPDATE missing3 40 200",
        "BOOK missing4 1",
        "UNDO",
        "DROP T never",
        "DROP S never",
        "ADD r1 tech wire 40 100",
        "ADD r1 tech wire 40 100",
        "STATS",
        "LIST",
        "TOP 1",
        "PREF T tech 9",
        "GET r1",
        "DEL r1",
        "GET r1",
        "UNDO",
        "GET r1",
        "BOOK r1 1",
        "UNDO 2",
        "STATS",
        "QUIT",
    ]


def stress_scale():
    lines = []
    for i in range(300):
        aid = "h%03d" % i
        topic = TOPICS[RNG.randrange(len(TOPICS))]
        source = SOURCES[RNG.randrange(len(SOURCES))]
        score = RNG.randrange(0, 101)
        words = RNG.randrange(1, 1001)
        mark = "B" if RNG.randrange(0, 4) == 0 else ""
        lines.append(("ADD %s %s %s %d %d %s" % (aid, topic, source, score, words, mark)).strip())
    for i in range(120):
        kind = RNG.randrange(0, 5)
        aid = "h%03d" % RNG.randrange(0, 300)
        if kind == 0:
            lines.append("UPDATE %s %d %d" % (aid, RNG.randrange(0, 101), RNG.randrange(1, 1001)))
        elif kind == 1:
            lines.append("BOOK %s %d" % (aid, RNG.randrange(0, 2)))
        elif kind == 2:
            lines.append("PREF T %s %d" % (TOPICS[RNG.randrange(0, 5)], RNG.randrange(1, 10)))
        elif kind == 3:
            lines.append("DEL %s" % aid)
        else:
            lines.append("TOP %d" % RNG.randrange(1, 21))
    for i in range(80):
        lines.append("LIST %s *" % TOPICS[RNG.randrange(0, 5)])
    lines.append("STATS")
    lines.append("TOP 10")
    lines.append("QUIT")
    return lines


def stress_adversarial_churn():
    lines = []
    alive = []
    for step in range(240):
        act = RNG.randrange(0, 9)
        if act == 0 or len(alive) == 0:
            aid = "x%03d" % step
            lines.append("ADD %s %s %s %d %d%s" % (
                aid,
                TOPICS[RNG.randrange(0, 5)],
                SOURCES[RNG.randrange(0, 4)],
                RNG.randrange(0, 101),
                RNG.randrange(1, 1001),
                " B" if RNG.randrange(0, 3) == 0 else "",
            ))
            alive.append(aid)
        elif act == 1:
            lines.append("UNDO %d" % RNG.randrange(1, 4))
        elif act == 2:
            lines.append("TOP %d" % RNG.randrange(1, 8))
        elif act == 3:
            lines.append("UPDATE %s %d %d" % (alive[RNG.randrange(0, len(alive))],
                                              RNG.randrange(0, 101), RNG.randrange(1, 1001)))
        elif act == 4:
            idx = RNG.randrange(0, len(alive))
            lines.append("DEL %s" % alive[idx])
            alive.pop(idx)
        elif act == 5:
            lines.append("BOOK %s %d" % (alive[RNG.randrange(0, len(alive))], RNG.randrange(0, 2)))
        elif act == 6:
            lines.append("LIST %s *" % TOPICS[RNG.randrange(0, 5)])
        elif act == 7:
            lines.append("PREF S %s %d" % (SOURCES[RNG.randrange(0, 4)], RNG.randrange(1, 10)))
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def extra_get_detail():
    return [
        "ADD g1 sport post 12 55",
        "ADD g2 sport post 12 55 B",
        "GET g1",
        "GET g2",
        "LIST sport post",
        "STATS",
        "PREF T sport 2",
        "PREF S post 7",
        "GET g1",
        "GET g2",
        "UNDO 2",
        "GET g2",
        "QUIT",
    ]


def extra_undo_exhaustion():
    return [
        "ADD e1 tech wire 10 10",
        "ADD e2 tech wire 20 20",
        "ADD e3 tech wire 30 30",
        "UNDO 10",
        "STATS",
        "LIST",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "TOP 3",
        "QUIT",
    ]


CASES_SPEC = [
    ("01_smoke_basic", "smoke", smoke_basic, "basic add/list/get/stats happy path"),
    ("02_smoke_workflow", "smoke", smoke_workflow, "full workflow with pref/book/update/del/undo"),
    ("03_func_add_list", "functional", func_add_list, "adds across topics/sources with filtered lists"),
    ("04_func_pref_ranking", "functional", func_pref_ranking, "preference weights reorder the leaderboard"),
    ("05_func_bookmark_bonus", "functional", func_bookmark_bonus, "bookmark bonus flips ties and undo restores"),
    ("06_func_update_relevance", "functional", func_update_relevance, "updates recompute relevance and rank order"),
    ("07_func_delete_undo", "functional", func_delete_undo, "delete then undo multi-step restores records"),
    ("08_func_undo_stack_multi", "functional", func_undo_stack_multi, "undo counts drain the history stack fully"),
    ("09_func_top_ties", "functional", func_top_ties, "top-k tie-break by words then id"),
    ("10_func_stats_aggregates", "functional", func_stats_aggregates, "aggregate stats react to prefs and bookmarking"),
    ("11_edge_empty", "boundary", edge_empty, "whitespace-only input ends at QUIT with no output"),
    ("12_edge_thresholds", "boundary", edge_thresholds, "score/weight/word bounds and TOP 100 sweep"),
    ("13_edge_zero_neg_extremes", "boundary", edge_zero_neg_extremes, "zero and negative numeric inputs rejected"),
    ("14_edge_single_and_ties", "boundary", edge_single_and_ties, "single article ties and repeated bookmark"),
    ("15_cf_early_exits", "control_flow", cf_early_exits, "guard clauses, dup detection, EOF early exit"),
    ("16_cf_loop_continue_break", "control_flow", cf_loop_continue_break, "loop filters with wildcards and deletes"),
    ("17_err_syntax_args", "error_handling", err_syntax_args, "malformed arity and bad scalar arguments"),
    ("18_err_domain_recovery", "error_handling", err_domain_recovery, "domain errors followed by valid recovery"),
    ("19_stress_scale", "stress", stress_scale, "300 adds plus 200 mixed operations"),
    ("20_stress_adversarial_churn", "stress", stress_adversarial_churn, "interleaved churn of mutation and query"),
    ("21_func_get_detail_book", "functional", extra_get_detail, "detail blocks under preference changes"),
    ("22_edge_history_exhaustion", "boundary", extra_undo_exhaustion, "undo beyond stack depth saturates"),
]


def write_all():
    os.makedirs(CASES, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p494_headlinr",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, fn, desc in CASES_SPEC:
        lines = fn()
        path = os.path.join(CASES, cid + ".in")
        with open(path, "w", encoding="utf-8") as fh:
            fh.write("\n".join(lines))
            fh.write("\n")
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest_path = os.path.join(ROOT, "manifest.json")
    with open(manifest_path, "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("cases=%d manifest=%s" % (len(manifest["cases"]), manifest_path))


if __name__ == "__main__":
    write_all()
