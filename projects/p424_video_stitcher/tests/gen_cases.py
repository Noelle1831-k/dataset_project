"""Deterministic generator for the p424 video stitcher test corpus.

Writes tests/cases/*.in and tests/manifest.json. Output expectations are
recorded from the Python reference engine via `smoke_runner.py --record-oracle`.
"""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")


def clip_line(cid, src, dur, tier, trans):
    return "ADD %s %s %d %d %d" % (cid, src, dur, tier, trans)


def build_smoke_basic(rng):
    out = [
        clip_line("k1", "cafe", 1200, 0, 0),
        clip_line("k2", "street", 2400, 1, 2),
        clip_line("k3", "studio", 800, 3, 1),
        "LIST",
        "STATS",
        "RANK 3 dur",
        "QUIT",
    ]
    return out


def build_smoke_workflow(rng):
    out = [
        "IMPORT 3 a1 north 900 1 0 a2 south 1500 0 1 a3 east 400 2 3",
        "MOVE a3 0",
        "QUERY mindur 500",
        "RANK 2 cost",
        "UNDO",
        "LIST 0 2",
        "STATS",
    ]
    return out


def build_func_add_set(rng):
    out = [clip_line("f1", "s1", 600, 2, 0), clip_line("f2", "s2", 1800, 1, 3)]
    for cid, field, val in (("f1", "dur", 950), ("f2", "tier", 0), ("f1", "trans", 2)):
        out.append("SET %s %s %d" % (cid, field, val))
    out += ["LIST", "STATS", "RANK 2 dur", "SET f2 dur 250", "LIST"]
    return out


def build_func_import(rng):
    out = [
        "IMPORT 4 b1 p1 1000 0 1 b2 p2 300 3 0 b3 p3 2200 1 2 b4 p4 700 4 3",
        "LIST",
        "QUERY trans 1",
        "QUERY src p3",
        "STATS",
        "RANK 4 tier",
        "IMPORT 2 b5 p5 50 2 2 b6 p6 90 0 1",
        "STATS",
    ]
    return out


def build_func_query(rng):
    out = [
        "IMPORT 5 q1 a 400 0 0 q2 b 900 1 1 q3 c 1600 2 2 q4 d 2100 0 3 q5 e 150 4 0"
    ]
    for kind, arg in (("tier", "0"), ("tier", "4"), ("mindur", "900"), ("maxdur", "900"),
                      ("trans", "0"), ("trans", "3"), ("src", "c"), ("src", "zzz")):
        out.append("QUERY %s %s" % (kind, arg))
    out += ["QUERY tier 7", "QUERY mindur x", "QUERY bogus 1", "STATS"]
    return out


def build_func_rank(rng):
    out = [
        "IMPORT 5 r1 x 700 2 0 r2 y 700 2 3 r3 z 700 2 1 r4 w 1400 0 2 r5 v 1400 4 0"
    ]
    for key in ("dur", "tier", "trans", "cost"):
        out.append("RANK 5 %s" % key)
    out += ["RANK 0 dur", "RANK 2 dur", "RANK 9 trans", "MOVE r5 0", "RANK 3 cost", "RANK 3 dur"]
    return out


def build_func_move(rng):
    out = ["IMPORT 4 m1 a 100 0 0 m2 b 200 1 1 m3 c 300 2 2 m4 d 400 3 3"]
    moves = [("m1", "3"), ("m4", "0"), ("m2", "1"), ("m3", "2"), ("m1", "0"), ("m2", "3")]
    for cid, pos in moves:
        out.append("MOVE %s %s" % (cid, pos))
        out.append("LIST")
    out += ["MOVE m1 9", "MOVE nope 1", "RANK 4 cost"]
    return out


def build_func_del(rng):
    out = ["IMPORT 5 d1 a 500 0 1 d2 b 800 1 2 d3 c 1200 2 3 d4 d 300 3 0 d5 e 2000 4 1"]
    for cid in ("d2", "d4", "d1", "d2", "d5"):
        out.append("DEL %s" % cid)
        out.append("LIST")
    out += ["STATS", "RANK 2 cost", "DEL zz", "UNDO", "UNDO", "LIST"]
    return out


def build_func_undo_chain(rng):
    out = ["IMPORT 3 u1 a 100 0 0 u2 b 200 1 1 u3 c 300 2 2"]
    acts = ["SET u2 dur 260", "MOVE u3 0", "DEL u1", "SET u3 trans 0", "IMPORT 1 u4 d 40 3 1"]
    for act in acts:
        out.append(act)
    out.append("STATS")
    for _ in range(7):
        out.append("UNDO")
    out.append("LIST")
    out += ["UNDO", "IMPORT 2 u5 e 10 0 0 u6 f 20 1 1", "UNDO", "UNDO", "STATS"]
    return out


def build_func_stats_pipeline(rng):
    out = ["IMPORT 4 s1 a 900 0 1 s2 b 1800 2 2 s3 c 420 1 0 s4 d 60 4 3", "STATS"]
    out += ["SET s2 dur 1810", "SET s3 tier 0", "MOVE s4 0", "STATS"]
    out += ["DEL s1", "STATS", "QUERY maxdur 1000", "RANK 3 cost", "STATS"]
    return out


def build_edge_empty(rng):
    return ["", "   ", "\t", "QUIT"]


def build_edge_thresholds(rng):
    out = [
        clip_line("t1", "a", 1, 4, 3),
        clip_line("t2", "b", 600000, 0, 0),
        clip_line("t3", "c", 2, 3, 1),
        "SET t1 dur 1", "SET t1 dur 600000", "SET t1 dur 600001",
        "SET t2 dur 0",
        "SET t2 tier 4", "SET t2 tier 5",
        "SET t2 trans 3", "SET t2 trans 4",
        "RANK 0 dur", "RANK 1 dur", "RANK 1000 trans",
        "LIST 0 1", "LIST 2 1", "LIST 3 1", "LIST 3 0", "LIST 0 0",
        "MOVE t3 2", "MOVE t3 3", "MOVE t3 0",
        "STATS",
    ]
    return out


def build_edge_zero_neg(rng):
    out = [
        "ADD z0 s 0 0 0", "ADD z1 s -5 0 0", "ADD z2 s 5 -1 0", "ADD z3 s 5 0 -1",
        "ADD z4 s +5 0 0", "ADD z5 s 5 0 0",
        "RANK -1 dur", "RANK 5 -1", "LIST -1 0", "MOVE z5 -1",
        "QUERY maxdur 0", "QUERY mindur -3", "STATS", "LIST",
    ]
    return out


def build_edge_single_ties(rng):
    out = [
        clip_line("a1", "x", 500, 1, 1),
        "STATS", "RANK 1 dur", "RANK 3 dur", "LIST", "LIST 0 1", "LIST 1 1",
        "SET a1 dur 500", "MOVE a1 0", "UNDO",
        "ADD b2 y 500 1 1", clip_line("c3", "z", 500, 1, 1),
        "RANK 3 dur", "RANK 5 cost", "STATS", "QUERY mindur 500", "QUERY src x",
    ]
    return out


def build_cf_early_exits(rng):
    out = [
        "ADD e1 a 100 0 0",
        "ADD e1 a 100 0 0",
        "DEL nope",
        "SET nope dur 5",
        "RANK x dur",
        "QUERY tier x",
        "MOVE e1 4",
        "STATS",
        "QUIT",
        "ADD never z 10 0 0",
        "STATS",
    ]
    return out


def build_cf_loop(rng):
    out = []
    for i in range(1, 6):
        out.append("ADD l%d s%d %d %d %d" % (i, i % 3, 100 * i, i % 4, i % 3))
        if i % 2 == 0:
            out.append("SET l1 tier %d" % (i % 5))
        else:
            out.append("QUERY maxdur %d" % (100 * i))
        out.append("BOGUS" if i == 3 else "LIST %d 2" % (i % 2))
    out += ["UNDO", "UNDO", "UNDO", "RANK 5 trans", "STATS", "DEL l4", "STATS", "UNDO", "LIST"]
    return out


def build_err_syntax(rng):
    out = [
        "ADD", "ADD a", "ADD a b", "ADD a b 10 1", "ADD a b 10 1 0 extra",
        "SET", "SET a", "SET a dur", "SET a dur 1 2",
        "DEL", "DEL a b", "MOVE", "MOVE a", "MOVE a 1 2",
        "QUERY", "QUERY tier", "QUERY tier 1 2",
        "RANK", "RANK 1", "RANK 1 dur x",
        "LIST 1", "LIST 1 2 3", "UNDO 1", "STATS 1",
        "ADD ab#cd s 10 0 0", "ADD toolongsourcesource s 10 0 0",
        "ADD ok s 10 0 0", "LIST",
    ]
    return out


def build_err_domain(rng):
    out = [
        "ADD dup s1 100 0 0",
        "ADD dup s2 200 0 0",
        "IMPORT 2 dup x 50 0 0 ib y 60 0 0",
        "IMPORT 3 j1 a 10 0 0 j1 b 20 0 0 j2 c 30 0 0",
        "SET dup bogus 3",
        "SET dup tier 9",
        "DEL ghost",
        "MOVE ghost 0",
        "QUERY bogus 1",
        "RANK 2 bogus",
        "STATS",
        "ADD ok2 s3 400 2 1",
        "SET ok2 dur 900",
        "QUERY mindur 300",
        "RANK 2 dur",
        "UNDO",
        "UNDO",
        "STATS",
    ]
    return out


def build_stress_scale(rng):
    out = []
    for i in range(1, 121):
        tier = (i * 7) % 5
        trans = (i * 3) % 4
        out.append("ADD s%03d src%02d %d %d %d" % (i, i % 17, 200 + (i * 37) % 5800, tier, trans))
    for step in range(200):
        i = rng.randint(1, 120)
        op = step % 5
        if op == 0:
            out.append("SET s%03d dur %d" % (i, 100 + rng.randint(0, 5000)))
        elif op == 1:
            out.append("MOVE s%03d %d" % (i, rng.randint(0, 119)))
        elif op == 2:
            out.append("QUERY %s %d" % (rng.choice(["tier", "trans", "mindur", "maxdur"]), rng.randint(0, 6000)))
        elif op == 3:
            out.append("RANK %d %s" % (rng.randint(1, 20), rng.choice(["dur", "tier", "trans", "cost"])))
        else:
            out.append("STATS")
    out += ["LIST 0 10", "STATS", "RANK 15 cost", "QUERY tier 0", "UNDO", "STATS", "LIST 110 10"]
    return out


def build_stress_churn(rng):
    out = []
    live = []
    counter = 0
    for step in range(560):
        op = rng.randint(0, 9)
        if op <= 2 or not live:
            counter += 1
            cid = "c%03d" % counter
            out.append("ADD %s g%d %d %d %d" % (cid, rng.randint(0, 9), 50 + rng.randint(0, 3000),
                                                rng.randint(0, 4), rng.randint(0, 3)))
            live.append(cid)
        elif op == 3:
            cid = rng.choice(live)
            field = rng.choice(["dur", "tier", "trans"])
            if field == "dur":
                out.append("SET %s dur %d" % (cid, 20 + rng.randint(0, 4000)))
            else:
                out.append("SET %s %s %d" % (cid, field, rng.randint(0, 3)))
        elif op == 4:
            cid = rng.choice(live)
            out.append("MOVE %s %d" % (cid, rng.randint(0, len(live) - 1)))
        elif op == 5:
            cid = rng.choice(live)
            out.append("DEL %s" % cid)
            live.remove(cid)
        elif op == 6:
            out.append("UNDO")
        elif op == 7:
            out.append("QUERY %s %d" % (rng.choice(["tier", "trans", "mindur"]), rng.randint(0, 500)))
        elif op == 8:
            out.append("RANK %d %s" % (rng.randint(0, 10), rng.choice(["dur", "tier", "trans", "cost"])))
        else:
            out.append("STATS")
    out += ["STATS", "LIST", "RANK 5 cost", "UNDO", "STATS"]
    return out


def case_table():
    return [
        ("01_smoke_basic", "smoke", "Minimal add/list/stats/rank happy path", build_smoke_basic),
        ("02_smoke_workflow", "smoke", "Import, move, query, rank, undo round trip", build_smoke_workflow),
        ("03_func_add_set", "functional", "Add plus in-place SET updates across fields", build_func_add_set),
        ("04_func_import", "functional", "Batch import, per-filter queries and tier ranking", build_func_import),
        ("05_func_query", "functional", "Every QUERY filter incl. empty and invalid arg", build_func_query),
        ("06_func_rank", "functional", "All RANK keys, top-k truncation and id tie-breaks", build_func_rank),
        ("07_func_move", "functional", "Repeated MOVE shifting positions and domain errors", build_func_move),
        ("08_func_del", "functional", "Delete chain, stats after shrink and undo restore", build_func_del),
        ("09_func_undo_chain", "functional", "Deep undo chain against stacked mutations", build_func_undo_chain),
        ("10_func_stats", "functional", "Stats pipeline with overlap recomputation", build_func_stats_pipeline),
        ("11_edge_empty", "boundary", "Blank/whitespace-only input then QUIT", build_edge_empty),
        ("12_edge_thresholds", "boundary", "Exact min/max duration, tier, trans and index bounds", build_edge_thresholds),
        ("13_edge_zero_neg", "boundary", "Zero, negative, signed and empty-domain extremes", build_edge_zero_neg),
        ("14_edge_single_ties", "boundary", "Single clip plus equal-key tie determinism", build_edge_single_ties),
        ("15_cf_early_exits", "control_flow", "Early return guards then QUIT short-circuit", build_cf_early_exits),
        ("16_cf_loop", "control_flow", "Alternating branch cadence with continue/break paths", build_cf_loop),
        ("17_err_syntax", "error_handling", "Arity, token and ident syntax errors with recovery", build_err_syntax),
        ("18_err_domain", "error_handling", "Duplicate/domain errors then valid recovery commands", build_err_domain),
        ("19_stress_scale", "stress", "120 clips plus 200 mixed operations at scale", build_stress_scale),
        ("20_stress_churn", "stress", "Interleaved add/set/move/del/undo/query churn", build_stress_churn),
    ]


def main():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    rng = random.Random(2026)
    manifest_cases = []
    for case_id, tag, desc, builder in case_table():
        lines = builder(rng)
        text = "\n".join(lines)
        if text and not text.endswith("\n"):
            text += "\n"
        path = os.path.join(CASES, case_id + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p424_video_stitcher",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
