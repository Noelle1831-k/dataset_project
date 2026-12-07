"""Deterministic generator for the Photo Filter Mixer semantic test suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")

CASES = []

def add(cid, tag, lines, desc):
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
        "text": text,
    })

def stress_lines(rng, count, churn):
    lines = [
        "DEF t1 TINT 12 -7 20",
        "DEF t2 SCALE 12000 8000 9500",
        "DEF t3 CONTRAST 13000",
        "DEF t4 GRAY",
        "DEF t5 CHAIN t1 t4",
        "LOAD s1 5 4 101",
        "LOAD s2 6 4 202",
        "LOAD s3 4 4 303",
        "LOAD s4 3 5 404",
    ]
    images = ["s1", "s2", "s3", "s4"]
    filters = ["t1", "t2", "t3", "t4", "t5"]
    fresh = [0]
    for i in range(count):
        roll = rng.randrange(100)
        img = images[rng.randrange(len(images))]
        filt = filters[rng.randrange(len(filters))]
        if roll < 26:
            lines.append("APPLY %s %s %d" % (img, filt, rng.choice([0, 2500, 5000, 10000])))
        elif roll < 40:
            other = filters[rng.randrange(len(filters))]
            lines.append("MIX %s %s %s %d" % (img, filt, other, rng.choice([0, 4000, 10000])))
        elif roll < (58 if churn else 50):
            lines.append("UNDO %s" % img)
        elif roll < (74 if churn else 70):
            lines.append("STATS %s" % img)
        elif roll < 84:
            lines.append("TOP %s %d" % (img, rng.randrange(1, 8)))
        elif roll < 88:
            lines.append("LIST")
        elif roll < 94:
            bad = rng.randrange(5)
            if bad == 0:
                lines.append("APPLY zz t1 10000")
            elif bad == 1:
                lines.append("APPLY %s nope 5000" % img)
            elif bad == 2:
                lines.append("TOP %s 999" % img)
            elif bad == 3:
                lines.append("APPLY %s %s 12000" % (img, filt))
            else:
                lines.append("ZZZ bogus")
        else:
            fresh[0] += 1
            lines.append("LOAD n%d %d %d %d" % (fresh[0], rng.randrange(2, 7),
                                                rng.randrange(2, 7), rng.randrange(1, 1 << 30)))
    lines.append("LIST")
    lines.append("QUIT")
    return lines

# --- smoke ---------------------------------------------------------------
add("01_smoke_basic", "smoke", [
    "DEF warm TINT 12 4 -8",
    "DEF soft GRAY",
    "LOAD pic1 4 3 12345",
    "APPLY pic1 warm 6000",
    "STATS pic1",
    "LIST",
    "QUIT",
], "minimal define/load/apply/stats flow")

add("02_smoke_workflow", "smoke", [
    "DEF t1 TINT 20 -10 5",
    "DEF s1 SCALE 9000 11000 9500",
    "LOAD a 5 4 2026",
    "APPLY a t1 10000",
    "APPLY a s1 5000",
    "STATS a",
    "TOP a 3",
    "UNDO a",
    "STATS a",
    "MIX a t1 s1 4000",
    "LIST",
    "QUIT",
], "full workflow with undo and mix")

# --- functional ----------------------------------------------------------
add("03_func_def_filters", "functional", [
    "DEF f_tint TINT 15 -9 4",
    "DEF f_scale SCALE 12000 8000 6000",
    "DEF f_cont CONTRAST 15000",
    "DEF f_inv INVERT",
    "DEF f_gray GRAY",
    "DEF f_duo DUOTONE 20 230",
    "DEF f_chain CHAIN f_gray f_tint",
    "LIST",
    "LOAD im 6 5 999",
    "APPLY im f_tint 10000",
    "APPLY im f_scale 10000",
    "APPLY im f_duo 10000",
    "APPLY im f_chain 10000",
    "STATS im",
    "TOP im 5",
    "QUIT",
], "every filter operator is defined and exercised")

add("04_func_apply_intensity", "functional", [
    "DEF t TINT 30 30 -40",
    "LOAD a 4 4 77",
    "APPLY a t 0",
    "STATS a",
    "APPLY a t 2500",
    "STATS a",
    "APPLY a t 10000",
    "STATS a",
    "TOP a 2",
    "QUIT",
], "intensity sweep 0/2500/10000 compounds on one buffer")

add("05_func_mix_blend", "functional", [
    "DEF tint TINT 40 -30 25",
    "DEF inv INVERT",
    "LOAD m 4 3 321",
    "MIX m tint inv 0",
    "STATS m",
    "MIX m tint inv 10000",
    "STATS m",
    "MIX m tint inv 5000",
    "STATS m",
    "UNDO m",
    "STATS m",
    "QUIT",
], "MIX blend weight endpoints and midpoint")

add("06_func_chain_compose", "functional", [
    "DEF base TINT 18 -6 9",
    "DEF tone GRAY",
    "DEF punch CONTRAST 14000",
    "DEF warm CHAIN base tone",
    "DEF combo CHAIN warm punch",
    "LOAD c 5 5 4242",
    "APPLY c combo 10000",
    "TOP c 4",
    "STATS c",
    "DEF nested CHAIN combo base",
    "APPLY c nested 6000",
    "STATS c",
    "QUIT",
], "nested CHAIN composition applies filters in order")

add("07_func_undo_replay", "functional", [
    "DEF a1 TINT 10 20 30",
    "DEF a2 TINT -25 -15 -5",
    "DEF a3 SCALE 5000 5000 5000",
    "LOAD u 4 4 8080",
    "APPLY u a1 10000",
    "APPLY u a2 10000",
    "APPLY u a3 10000",
    "APPLY u a1 4000",
    "STATS u",
    "UNDO u",
    "UNDO u",
    "UNDO u",
    "UNDO u",
    "STATS u",
    "UNDO u",
    "UNDO u",
    "QUIT",
], "revision counter and snapshot replay to the original buffer")

add("08_func_stats_aggregate", "functional", [
    "DEF boost SCALE 20000 20000 20000",
    "DEF crush SCALE 0 0 0",
    "DEF contrast CONTRAST 20000",
    "LOAD s 8 8 1234",
    "STATS s",
    "APPLY s boost 10000",
    "STATS s",
    "APPLY s crush 10000",
    "STATS s",
    "TOP s 6",
    "APPLY s contrast 10000",
    "STATS s",
    "QUIT",
], "clipping, min/max and median after extreme scaling")

add("09_func_top_ranking", "functional", [
    "DEF lift TINT 60 0 -60",
    "DEF mono GRAY",
    "LOAD r 4 4 555",
    "TOP r 1",
    "TOP r 3",
    "APPLY r lift 10000",
    "TOP r 16",
    "APPLY r mono 7000",
    "TOP r 5",
    "QUIT",
], "top-k ordering and full-image ranking")

add("10_func_cross_state", "functional", [
    "DEF warm TINT 30 -10 10",
    "DEF cool TINT -30 10 40",
    "LOAD p1 3 3 11",
    "LOAD p2 4 2 22",
    "LOAD p3 2 5 33",
    "APPLY p1 warm 8000",
    "APPLY p2 cool 3000",
    "STATS p1",
    "STATS p2",
    "STATS p3",
    "UNDO p2",
    "STATS p2",
    "APPLY p3 warm 10000",
    "TOP p1 2",
    "TOP p3 4",
    "LIST",
    "QUIT",
], "independent image state and per-image undo stacks")

# --- boundary ------------------------------------------------------------
add("11_edge_empty", "boundary", [
    "   ",
    "\t",
    "",
    "  \t  ",
], "whitespace-only stdin produces no output")

add("12_edge_thresholds", "boundary", [
    "DEF z SCALE 0 0 0",
    "DEF max SCALE 20000 20000 20000",
    "DEF lo CONTRAST 0",
    "DEF hi CONTRAST 20000",
    "LOAD th 3 3 2026",
    "APPLY th z 0",
    "STATS th",
    "APPLY th max 10000",
    "STATS th",
    "TOP th 9",
    "TOP th 10",
    "APPLY th lo 10000",
    "STATS th",
    "APPLY th hi 20000",
    "STATS th",
    "APPLY th hi -1",
    "TOP th 0",
    "QUIT",
], "exact inclusive/exclusive boundaries for bp and k")

add("13_edge_zero_neg_extremes", "boundary", [
    "DEF neg TINT -255 -255 -255",
    "DEF pos TINT 255 255 255",
    "DEF zero SCALE 0 0 0",
    "LOAD one 1 1 0",
    "STATS one",
    "APPLY one neg 10000",
    "STATS one",
    "TOP one 1",
    "APPLY one pos 10000",
    "STATS one",
    "APPLY one zero 10000",
    "STATS one",
    "LOAD big 32 32 2147483647",
    "STATS big",
    "APPLY big pos 10000",
    "STATS big",
    "QUIT",
], "negative tint extremes, seed 0, maximum grid and seed")

add("14_edge_single_and_ties", "boundary", [
    "DEF flat TINT -255 -255 -255",
    "LOAD t1 1 1 9",
    "TOP t1 1",
    "LOAD t2 2 2 5",
    "APPLY t2 flat 10000",
    "STATS t2",
    "TOP t2 2",
    "TOP t2 4",
    "LOAD u 4 1 77",
    "APPLY u flat 10000",
    "TOP u 4",
    "QUIT",
], "single pixel plus all-equal luma tie-breaking by index")

add("21_edge_capacity_limits", "boundary", [
    "DEF cap TINT 1 1 1",
    "LOAD big 4 4 55",
] + ["APPLY big cap 10000"] * 17 + [
    "UNDO big",
    "UNDO big",
    "APPLY big cap 10000",
] + ["DEF g%d TINT %d %d %d" % (i, i, i, i) for i in range(1, 66)] + [
    "LOAD x%d 1 1 %d" % (i, i) for i in range(1, 34)
] + [
    "LIST",
    "QUIT",
], "undo stack capacity, filter registry capacity, image registry capacity")

# --- control flow --------------------------------------------------------
add("15_cf_early_exits", "control_flow", [
    "BOGUS",
    "DEF d1 TINT 5 5 5",
    "APPLY nope d1 10000",
    "STATS nope",
    "DEF d2 CHAIN missing d1",
    "TOP ghost 2",
    "LOAD e1 2 2 3",
    "APPLY e1 d1 10000",
    "QUIT",
    "STATS e1",
    "LOAD after 2 2 4",
], "early returns on unknown ids and QUIT terminating the stream")

add("16_cf_loop_continue_break", "control_flow", [
    "",
    "   ",
    "DEF q1 TINT 10 10 10",
    "APPLY q1 q1 5",
    "APPLY q1 q1 5000",
    "nonsense command here",
    "LOAD q 3 3 12",
    "APPLY q q1 5000",
    "STATS q",
    "UNDO q",
    "UNDO q",
    "UNDO q",
    "LIST",
    "QUIT",
], "blank lines skipped, errors interleaved with valid recovery")

# --- error handling ------------------------------------------------------
add("17_err_syntax_args", "error_handling", [
    "def lower TINT 1 2 3",
    "DEF",
    "DEF x",
    "DEF x UNKNOWN 1 2",
    "DEF y TINT 1 2",
    "DEF y TINT 1 2 3 4",
    "DEF z TINT 1 2 three",
    "LOAD",
    "LOAD im 0 4 1",
    "LOAD im 33 1 1",
    "LOAD im 4 4 -1",
    "LOAD im 4 4 2147483648",
    "LOAD im 4 4 12 13",
    "APPLY",
    "APPLY a b",
    "MIX a b c",
    "TOP a",
    "STATS",
    "UNDO",
    "QUIT",
], "syntax, arity, type and range failures")

add("18_err_domain_recovery", "error_handling", [
    "DEF ok TINT 20 20 20",
    "STATS ghost",
    "APPLY ghost ok 10000",
    "UNDO ghost",
    "DEF ok TINT 5 5 5",
    "LOAD img 3 3 5",
    "APPLY img missing 10000",
    "APPLY img ok 10000",
    "MIX img ok missing 5000",
    "UNDO img",
    "UNDO img",
    "STATS img",
    "TOP img 9",
    "LIST",
    "QUIT",
], "duplicate/unknown domain errors followed by valid state changes")

# --- stress --------------------------------------------------------------
add("19_stress_scale", "stress", stress_lines(random.Random(2026), 700, False),
    "700 deterministic mixed operations across four images")

add("20_stress_adversarial_churn", "stress", stress_lines(random.Random(777), 600, True),
    "600 churn operations interleaving apply/mix/undo/query with bad input")

# --- extra functional ----------------------------------------------------
add("22_func_duotone_gray", "functional", [
    "DEF d1 DUOTONE 0 255",
    "DEF d2 DUOTONE 220 30",
    "DEF g1 GRAY",
    "DEF c1 CHAIN d1 g1",
    "LOAD x 6 6 777",
    "APPLY x d2 10000",
    "STATS x",
    "TOP x 8",
    "APPLY x c1 10000",
    "STATS x",
    "APPLY x d2 5000",
    "STATS x",
    "UNDO x",
    "UNDO x",
    "STATS x",
    "QUIT",
], "duotone inversion range and gray chain recomputation")

def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p389_photo_filter_mixer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        path = os.path.join(CASE_DIR, case["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": case["in_file"],
            "out_file": case["out_file"],
            "expected_exit_code": case["expected_exit_code"],
            "timeout_ms": case["timeout_ms"],
            "description": case["description"],
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(manifest["cases"]))

if __name__ == "__main__":
    main()
