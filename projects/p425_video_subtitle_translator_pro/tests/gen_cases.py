"""Deterministic generator for the subtitle translator semantic test suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
TASK_ID = "p425_video_subtitle_translator_pro"
RNG = random.Random(2026)
CASES = []


def add_case(cid, tag, desc, text):
    CASES.append((cid, tag, desc, text))


def build_scale(steps=600):
    lines = []
    for i in range(3):
        lines.append("SETUP v%d en %s 90000" % (i, ("fr", "de", "es")[i]))
    present = {0: [], 1: [], 2: []}
    counter = {0: 0, 1: 0, 2: 0}
    for step in range(steps):
        vid = RNG.randrange(3)
        op = RNG.randrange(100)
        if op < 30 and len(present[vid]) < 50:
            idx = counter[vid]
            counter[vid] += 1
            start = RNG.randrange(0, 83000)
            dur = RNG.randrange(500, 6000)
            text = "word%d alpha beta gamma delta" % RNG.randrange(20)
            lines.append("ADD v%d %d %d %d %s" % (vid, idx, start, start + dur, text))
            present[vid].append(idx)
        elif op < 50 and present[vid]:
            idx = RNG.choice(present[vid])
            start = RNG.randrange(0, 85000)
            dur = RNG.randrange(300, 5000)
            lines.append("EDIT v%d %d %d %d" % (vid, idx, start, start + dur))
        elif op < 62 and present[vid]:
            idx = RNG.choice(present[vid])
            lines.append("DEL v%d %d" % (vid, idx))
            present[vid].remove(idx)
        elif op < 72 and present[vid]:
            idx = RNG.choice(present[vid])
            lines.append("TRANS v%d %d texte manual %d" % (vid, idx, RNG.randrange(10)))
        elif op < 82:
            lines.append("AUTO v%d" % vid)
        elif op < 88:
            low = RNG.randrange(0, 80000)
            high = low + RNG.randrange(0, 15000)
            lines.append("QUERY v%d %d %d" % (vid, low, high))
        elif op < 92:
            lines.append("RANK v%d %d" % (vid, RNG.randrange(1, 6)))
        elif op < 96:
            lines.append("STATS v%d" % vid)
        elif op < 99:
            lines.append("EXPORT v%d %s" % (vid, ("srt", "vtt", "txt")[step % 3]))
        else:
            lines.append("UNDO v%d" % vid)
            if present[vid]:
                present[vid].pop()
    lines.append("QUIT")
    return lines


def build_churn(steps=220):
    lines = ["SETUP churn en es 30000"]
    present = []
    counter = 0
    for step in range(steps):
        op = RNG.randrange(100)
        if op < 34:
            idx = RNG.randrange(0, 7) if step % 3 == 0 else counter
            counter = max(counter, idx + 1)
            start = RNG.randrange(0, 20000)
            dur = RNG.randrange(400, 4000)
            lines.append("ADD churn %d %d %d churn text %d" % (idx, start, min(30000, start + dur), RNG.randrange(9)))
            if idx not in present:
                present.append(idx)
        elif op < 52 and present:
            idx = RNG.choice(present)
            start = RNG.randrange(0, 24000)
            dur = RNG.randrange(300, 3000)
            lines.append("EDIT churn %d %d %d" % (idx, start, min(30000, start + dur)))
        elif op < 64 and present:
            idx = RNG.choice(present)
            lines.append("DEL churn %d" % idx)
            present.remove(idx)
        elif op < 74 and present:
            idx = RNG.choice(present)
            lines.append("TRANS churn %d hand edited %d" % (idx, RNG.randrange(100)))
        elif op < 82:
            lines.append("AUTO churn")
        elif op < 90:
            low = RNG.randrange(0, 25000)
            high = low + RNG.randrange(0, 8000)
            lines.append("QUERY churn %d %d" % (low, high))
        elif op < 95:
            lines.append("STATS churn")
        elif op < 99:
            lines.append("RANK churn %d" % RNG.randrange(1, 5))
        else:
            lines.append("UNDO churn")
    lines.append("QUIT")
    return lines


def long_text():
    return "abcdefghij " * 12


def domain_recovery():
    lines = [
        "STATS ghost",
        "ADD ghost 0 0 1000 text",
        "SETUP d1 en fr 5000",
        "SETUP d1 en fr 5000",
        "ADD d1 0 0 1000 first",
        "ADD d1 0 1000 2000 dup",
        "ADD d1 1 4000 6000 beyond end",
        "ADD d1 2 2000 2000 zero",
        "EDIT d1 0 0 99999",
        "TRANS d1 5 hello",
        "DEL d1 5",
        "UNDO d1",
        "UNDO d1",
        "ADD d1 1 4000 5000 recovered",
        "STATS d1",
    ]
    for i in range(33):
        lines.append("SETUP vol%d en de 1000" % i)
    lines.append("SETUP extra en de 1000")
    lines.append("ADD extra 0 0 100 extra cue")
    lines.append("STATS d1")
    return lines


def main():
    add_case("01_smoke_basic", "smoke", "setup, three cues, stats and a range query", [
        "SETUP demo en fr 45000",
        "ADD demo 0 0 2500 Welcome to the show",
        "ADD demo 1 2600 5000 Tonight we explore the ocean",
        "ADD demo 2 5200 8000 Music plays softly here",
        "STATS demo",
        "QUERY demo 2400 5100",
        "QUIT",
    ])
    add_case("02_smoke_workflow", "smoke", "full pipeline: manual edit, auto batch, ranking, export, undo", [
        "SETUP film en de 120000",
        "ADD film 0 1000 4000 Opening scene begins now",
        "ADD film 1 4200 7000 The hero walks alone",
        "ADD film 2 7200 11000 A storm is coming",
        "TRANS film 0 Der Anfang beginnt jetzt",
        "AUTO film",
        "EDIT film 2 7000 11500",
        "STATS film",
        "RANK film 3",
        "EXPORT film vtt",
        "UNDO film",
        "DEL film 1",
        "UNDO film",
        "STATS film",
        "QUIT",
    ])
    add_case("03_func_add_crud", "functional", "duplicate index rejection, delete and re-create", [
        "SETUP crud en fr 60000",
        "ADD crud 0 0 2000 first cue text",
        "ADD crud 1 2000 4000 second cue text",
        "ADD crud 2 4000 6000 third cue text",
        "ADD crud 1 6000 8000 duplicate index attempt",
        "ADD crud 9 8800 9200 late cue",
        "DEL crud 2",
        "STATS crud",
        "ADD crud 2 4000 6100 recreated cue",
        "STATS crud",
        "QUERY crud 0 10000",
        "QUIT",
    ])
    add_case("04_func_translate_manual", "functional", "manual status survives AUTO and undo restores status", [
        "SETUP tr en es 40000",
        "ADD tr 0 0 2000 raw one here",
        "ADD tr 1 2000 5000 raw two here",
        "TRANS tr 0 manual first",
        "AUTO tr",
        "STATS tr",
        "TRANS tr 0 revised manual",
        "UNDO tr",
        "STATS tr",
        "QUERY tr 0 6000",
        "QUIT",
    ])
    add_case("05_func_auto_machine", "functional", "hash lexicon differs per destination language", [
        "SETUP a en es 30000",
        "SETUP b en de 30000",
        "ADD a 0 0 3000 open the door now",
        "ADD b 0 0 3000 open the door now",
        "AUTO a",
        "AUTO b",
        "QUERY a 0 3000",
        "QUERY b 0 3000",
        "UNDO b",
        "STATS b",
        "QUIT",
    ])
    add_case("06_func_retime_edit", "functional", "retiming reorders cue listing by start time", [
        "SETUP edit en fr 50000",
        "ADD edit 3 3000 5000 third but first",
        "ADD edit 1 1000 2000 second placed",
        "ADD edit 2 9000 12000 last cue",
        "EDIT edit 2 500 1500 moved early",
        "QUERY edit 0 20000",
        "EDIT edit 2 0 50000 long cue",
        "QUERY edit 40000 50000",
        "STATS edit",
        "QUIT",
    ])
    add_case("07_func_undo_replay", "functional", "stack unwind across add, edit, trans and delete", [
        "SETUP u en de 80000",
        "ADD u 0 0 1000 alpha",
        "ADD u 1 1000 2000 beta",
        "EDIT u 0 0 1200 alpha long",
        "TRANS u 0 hand text",
        "DEL u 1",
        "STATS u",
        "UNDO u",
        "STATS u",
        "UNDO u",
        "UNDO u",
        "UNDO u",
        "UNDO u",
        "UNDO u",
        "STATS u",
        "QUIT",
    ])
    add_case("08_func_export_formats", "functional", "srt, vtt and txt rendering with millisecond padding", [
        "SETUP fmt en fr 3600000",
        "ADD fmt 0 0 1500 Hello world",
        "ADD fmt 1 3599456 3599999 Late cue text",
        "EXPORT fmt srt",
        "EXPORT fmt vtt",
        "EXPORT fmt txt",
        "ADD fmt 2 500 900 Another one",
        "EXPORT fmt txt",
        "QUIT",
    ])
    add_case("09_func_query_ranges", "functional", "closed-interval intersection semantics", [
        "SETUP q en es 60000",
        "ADD q 0 1000 2000 one",
        "ADD q 1 2000 3000 two",
        "ADD q 2 3000 4000 three",
        "ADD q 3 7000 8000 four",
        "QUERY q 2000 2000",
        "QUERY q 2000 2999",
        "QUERY q 4000 6999",
        "QUERY q 0 10000",
        "QUERY q 8000 9000",
        "QUIT",
    ])
    add_case("10_func_rank_tiebreak", "functional", "equal risks break ties by start then index", [
        "SETUP r en de 60000",
        "ADD r 0 1000 2000 abcdefghijklmnopqrst",
        "ADD r 1 1000 2000 abcdefghijklmnopqrs",
        "ADD r 2 500 2500 abcdefghijklmnopq",
        "ADD r 3 3000 4000 tiny",
        "RANK r 2",
        "RANK r 10",
        "RANK r 1",
        "QUIT",
    ])
    add_case("11_edge_empty", "boundary", "whitespace-only stdin yields no output", "   \n\t\n \n\n\t \n")
    add_case("12_edge_thresholds", "boundary", "exact reading-budget, zero-length and query endpoints", [
        "SETUP th en fr 1000",
        "ADD th 0 0 1000 abcdefghijklmnopqrst",
        "ADD th 1 0 1000 abcdefghijklmnopqrstu",
        "ADD th 2 500 500 zero length reject",
        "ADD th 3 0 1001 beyond reject",
        "QUERY th 0 0",
        "QUERY th 1000 1000",
        "QUERY th 0 1000",
        "RANK th 2",
        "STATS th",
        "QUIT",
    ])
    add_case("13_edge_zero_neg_extremes", "boundary", "negative, reversed, oversized and 13-digit numbers", [
        "SETUP ext en de 3600000",
        "SETUP min en es 1",
        "ADD min 0 0 1 x",
        "ADD ext 0 0 3600000 full span cue",
        "ADD ext 1 -5 100 negative start",
        "ADD ext 2 100 50 reversed",
        "ADD ext 3 999999999999 100 big start",
        "ADD ext 4 1234567890123 1234567890123 thirteen digits",
        "QUERY ext -100 100",
        "QUERY min 0 1",
        "STATS ext",
        "STATS min",
        "EXPORT min txt",
        "QUIT",
    ])
    add_case("14_edge_single_and_ties", "boundary", "single cue workspace with rank/query/undo", [
        "SETUP one en fr 10000",
        "ADD one 7 100 900 only cue",
        "STATS one",
        "RANK one 1",
        "QUERY one 0 10000",
        "EXPORT one srt",
        "UNDO one",
        "STATS one",
        "QUIT",
    ])
    add_case("15_cf_early_exits", "control_flow", "argument-count guards fall through to a valid session", [
        "SETUP", "ADD", "TRANS x", "AUTO", "EDIT", "DEL", "UNDO", "QUERY", "RANK", "STATS", "EXPORT",
        "UNKNOWN x y",
        "SETUP cf en fr 20000",
        "ADD cf 0 0 1000 ok text",
        "ADD cf 0 0 1000 dup",
        "AUTO cf",
        "TRANS cf 0 manual now",
        "DEL cf 0",
        "UNDO cf",
        "STATS cf",
        "QUIT",
    ])
    add_case("16_cf_loop_continue_break", "control_flow", "auto skips manual cues and QUIT stops the loop", [
        "SETUP cf2 en de 90000",
        "ADD cf2 0 0 1000 raw first",
        "ADD cf2 1 1000 2000 raw second",
        "ADD cf2 2 2000 3000 manual third already",
        "TRANS cf2 2 translated third",
        "ADD cf2 3 3000 4000 raw fourth",
        "TRANS cf2 1 early manual",
        "AUTO cf2",
        "STATS cf2",
        "UNDO cf2",
        "STATS cf2",
        "QUIT",
        "ADD cf2 9 9000 9900 after quit",
    ])
    add_case("17_err_syntax_args", "error_handling", "id, language, numeric, text and format failures", [
        "SETUP bad_id_with_too_many_chars en fr 1000",
        "SETUP bad$id en fr 1000",
        "SETUP ok en zz 1000",
        "SETUP ok en fr abc",
        "SETUP ok en fr 1.5",
        "SETUP ok en fr +5",
        "SETUP ok en fr 1234567890123",
        "SETUP ok en fr 1000",
        "ADD ok 0 0 1000",
        "ADD ok 0 0 1000 |",
        "ADD ok 0 0 1000 this text is fine",
        "ADD ok 0 0 1000 " + long_text(),
        "ADD ok 0 0 1000 piped|text",
        "EXPORT ok pdf",
        "UNDO ok",
        "STATS ok",
        "QUIT",
    ])
    add_case("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery and the video cap", domain_recovery())
    add_case("19_stress_scale", "stress", "600 deterministic mixed commands over three videos", build_scale())
    add_case("20_stress_adversarial_churn", "stress", "220 interleaved add/update/delete/undo/query operations", build_churn())
    add_case("21_func_multi_video", "functional", "per-video undo stacks stay independent", [
        "SETUP m1 en fr 30000",
        "SETUP m2 es de 30000",
        "ADD m1 0 0 2000 one",
        "ADD m2 0 0 2000 zwei",
        "TRANS m1 0 un",
        "TRANS m2 0 dos",
        "UNDO m1",
        "STATS m1",
        "STATS m2",
        "UNDO m2",
        "STATS m1",
        "STATS m2",
        "QUERY m1 0 5000",
        "QUERY m2 0 5000",
        "QUIT",
    ])
    add_case("22_cf_interleaved_ops", "control_flow", "alternating mutation and inspection phases", [
        "SETUP w en de 25000",
        "ADD w 0 0 3000 alpha beta",
        "ADD w 1 3000 6000 gamma delta",
        "AUTO w",
        "QUERY w 0 6000",
        "EDIT w 0 500 2000",
        "DEL w 1",
        "UNDO w",
        "STATS w",
        "RANK w 1",
        "EXPORT w txt",
        "ADD w 2 20000 24000 late text",
        "STATS w",
        "QUERY w 23000 25000",
        "QUIT",
    ])

    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, text in CASES:
        in_file = "cases/%s.in" % cid
        if isinstance(text, list):
            body = "\n".join(text) + "\n"
        else:
            body = text
        with open(os.path.join(HERE, in_file), "w", encoding="utf-8") as handle:
            handle.write(body)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": in_file,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
