"""Deterministic generator for the Photo Filterizer semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")

FILTERS = ["bw", "sepia", "vintage", "invert", "artistic"]


def body(lines):
    if not lines:
        return ""
    text = "\n".join(lines)
    if not text.endswith("\n"):
        text += "\n"
    return text


def write_case(identifier, tag, description, lines):
    path = os.path.join(CASES, identifier + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body(lines))
    return {
        "id": identifier,
        "tag": tag,
        "in_file": "cases/" + identifier + ".in",
        "out_file": "cases/" + identifier + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def smoke_cases():
    basic = [
        "LOAD canvas 4 4 7",
        "PREVIEW canvas",
        "FILTER canvas bw 50",
        "PREVIEW canvas",
        "HIST canvas 2",
        "LIST",
        "RANK 2",
    ]
    flow = [
        "LOAD sky 6 5 11",
        "LOAD leaf 3 7 42",
        "FILTER sky sepia 65",
        "FILTER leaf invert 100",
        "PREVIEW sky",
        "PREVIEW leaf",
        "LIST sepia",
        "LIST invert",
        "RANK 2",
        "UNDO leaf",
        "PREVIEW leaf",
        "UNDO sky",
        "LIST",
        "QUIT",
        "LOAD ignored 2 2 1",
    ]
    return [
        ("01_smoke_basic", "smoke", "Load one canvas, preview, filter, histogram, list and rank", basic),
        ("02_smoke_workflow", "smoke", "Two images, filters, listing, rank, double undo and QUIT", flow),
    ]


def functional_cases():
    geometry = []
    for idx in range(1, 6):
        width = idx * 3
        height = 1 + idx
        seed = idx * 29
        ident = "geo%d" % idx
        geometry.append("LOAD %s %d %d %d" % (ident, width, height, seed))
        geometry.append("PREVIEW %s" % ident)
        geometry.append("HIST %s %d" % (ident, idx))
    geometry.append("LIST")
    geometry.append("RANK 5")

    every_filter = ["LOAD art 9 7 33"]
    for name in FILTERS:
        every_filter.append("FILTER art %s 100" % name)
        every_filter.append("PREVIEW art")
        every_filter.append("LIST %s" % name)
    every_filter.append("HIST art 4")

    sweep = ["LOAD ramp 8 8 5"]
    for level in [0, 1, 25, 50, 75, 99, 100]:
        sweep.append("FILTER ramp bw %d" % level)
        sweep.append("PREVIEW ramp")
    sweep.append("RANK 1")

    chain = ["LOAD edit 5 5 90", "PREVIEW edit"]
    for step in range(6):
        name = FILTERS[step % len(FILTERS)]
        chain.append("FILTER edit %s %d" % (name, step * 17))
        chain.append("PREVIEW edit")
    for step in range(3):
        chain.append("UNDO edit")
    chain.append("PREVIEW edit")
    chain.append("LIST")
    chain.append("HIST edit 5")

    buckets = ["LOAD tone 7 6 200"]
    buckets.append("FILTER tone vintage 40")
    for bucket in range(8):
        buckets.append("HIST tone %d" % bucket)
    buckets.append("PREVIEW tone")

    selectors = [
        "LOAD one 4 4 1",
        "LOAD two 4 4 2",
        "LOAD three 4 4 3",
        "FILTER one bw 30",
        "FILTER two sepia 30",
        "FILTER three bw 70",
        "LIST",
        "LIST bw",
        "LIST sepia",
        "LIST -",
        "LIST artistic",
        "UNDO two",
        "LIST sepia",
        "LIST -",
        "RANK 9",
        "RANK 9 bw",
        "RANK 0",
    ]

    ties = [
        "LOAD t1 3 3 55",
        "LOAD t2 3 3 55",
        "LOAD t3 3 3 55",
        "LOAD t4 2 2 55",
        "RANK 4",
        "FILTER t1 invert 100",
        "FILTER t2 invert 100",
        "FILTER t3 invert 100",
        "RANK 4",
        "PREVIEW t1",
        "PREVIEW t2",
        "RANK 2 invert",
    ]

    cross = [
        "LOAD alpha 5 4 12",
        "LOAD beta 2 9 13",
        "FILTER alpha bw 20",
        "PREVIEW beta",
        "FILTER beta artistic 80",
        "HIST beta 6",
        "UNDO alpha",
        "PREVIEW alpha",
        "RANK 2",
        "LIST",
        "FILTER beta vintage 55",
        "RANK 5",
        "PREVIEW beta",
        "LIST vintage",
        "LIST bw",
        "HIST alpha 0",
        "HIST beta 7",
    ]

    channel = ["LOAD chan 6 6 255", "PREVIEW chan", "FILTER chan bw 0", "PREVIEW chan"]
    channel.append("FILTER chan bw 100")
    channel.append("PREVIEW chan")
    channel.append("HIST chan 0")
    channel.append("HIST chan 7")

    pipeline = ["LOAD p1 4 8 3", "LOAD p2 8 4 4", "LOAD p3 1 1 0"]
    pipeline.append("FILTER p1 vintage 45")
    pipeline.append("FILTER p2 sepia 45")
    pipeline.append("FILTER p3 bw 45")
    pipeline.append("RANK 3")
    pipeline.append("PREVIEW p1")
    pipeline.append("PREVIEW p3")
    pipeline.append("UNDO p2")
    pipeline.append("LIST")
    pipeline.append("FILTER p1 invert 12")
    pipeline.append("RANK 3 vintage")
    pipeline.append("HIST p1 1")
    pipeline.append("HIST p2 1")

    return [
        ("03_func_geometry", "functional", "Multiple canvas geometries, previews and per-image histograms", geometry),
        ("04_func_filters_all", "functional", "Every filter name at full intensity with selector listings", every_filter),
        ("05_func_intensity_sweep", "functional", "Intensity boundary sweep 0..100 on the bw blend", sweep),
        ("06_func_undo_chain", "functional", "Six stacked filters followed by three inverse replays", chain),
        ("07_func_histogram_buckets", "functional", "All eight luma buckets after a vintage transform", buckets),
        ("08_func_list_selector", "functional", "Listing with filter selectors, the '-' selector and undo recovery", selectors),
        ("09_func_rank_ties", "functional", "Equal luminance tie-breaking by ascending identifier", ties),
        ("10_func_cross_state", "functional", "Independent images keep separate state across mixed commands", cross),
        ("21_func_channel_math", "functional", "Channel means, extremes and checksum under zero and full bw", channel),
        ("22_func_full_pipeline", "functional", "End-to-end load, filter, rank, undo and histogram pipeline", pipeline),
    ]


def boundary_cases():
    empty = []
    thresholds = [
        "LOAD tiny 1 1 0",
        "PREVIEW tiny",
        "HIST tiny 0",
        "HIST tiny 7",
        "LOAD big 64 64 255",
        "PREVIEW big",
        "FILTER big bw 0",
        "PREVIEW big",
        "FILTER big invert 100",
        "PREVIEW big",
        "RANK 0",
        "RANK 64",
        "RANK 65",
        "LIST",
    ]
    for step in range(64):
        thresholds.append("FILTER big artistic %d" % (step % 101))
    thresholds.append("PREVIEW big")
    for step in range(64):
        thresholds.append("UNDO big")
    thresholds.append("PREVIEW big")
    thresholds.append("UNDO big")

    extremes = [
        "LOAD neg 2 2 -1",
        "LOAD over 2 2 256",
        "FILTER neg bw -5",
        "FILTER neg bw 101",
        "HIST neg 8",
        "HIST neg -1",
        "LOAD plus 2 2 +7",
        "LOAD zeros 2 2 007",
        "PREVIEW zeros",
        "LOAD huge 999999999999 2 0",
        "RANK -1",
        "RANK +3",
        "LIST",
        "PREVIEW zeros",
    ]

    singles = ["LOAD s1 1 1 0", "LOAD s2 1 1 0", "LOAD s3 1 1 255", "PREVIEW s1", "PREVIEW s2", "PREVIEW s3"]
    singles.append("RANK 3")
    singles.append("FILTER s1 bw 50")
    singles.append("FILTER s2 bw 50")
    singles.append("RANK 3")
    singles.append("LIST bw")
    singles.append("HIST s3 1")

    return [
        ("11_edge_empty", "boundary", "Empty stdin: no commands, no output, exit 0", empty),
        ("12_edge_thresholds", "boundary", "Exact 1/64 dimensions, 0/255 seed, undo depth 64 and out-of-range k", thresholds),
        ("13_edge_zero_neg_extremes", "boundary", "Signed, oversized, negative and leading-zero integer arguments", extremes),
        ("14_edge_single_and_ties", "boundary", "One-pixel canvases with identical seeds and shared luminance", singles),
    ]


def control_flow_cases():
    early = [
        "LOAD first 3 3 9",
        "PREVIEW first",
        "QUIT",
        "LOAD after 3 3 9",
        "FILTER first bw 50",
    ]
    loops = ["", "   ", "LOAD loop 4 4 1", "BOGUS", "FILTER loop bw 10", "   ", "FILTER loop nope 10", "UNDO loop"]
    loops.append("PREVIEW loop")
    loops.append("RANK 1")
    loops.append("FILTER loop sepia 90")
    loops.append("FILTER loop sepia 100")
    loops.append("UNDO loop")
    loops.append("HIST loop 2")
    loops.append("LOAD spare 1 2 3")
    loops.append("LIST")
    loops.append("RANK 2")
    loops.append("QUIT")

    return [
        ("15_cf_early_exits", "control_flow", "QUIT short-circuits the stream and trailing commands never run", early),
        ("16_cf_loop_continue_break", "control_flow", "Blank lines, invalid commands and alternating branches inside the loop", loops),
    ]


def error_cases():
    syntax = [
        "LOAD",
        "LOAD only_id",
        "LOAD x 2 2",
        "LOAD x 2 2 3 extra",
        "FILTER",
        "FILTER x",
        "FILTER x bw",
        "PREVIEW",
        "HIST x",
        "UNDO",
        "LIST a b",
        "RANK",
        "RANK 1 2 3",
        "lowercase_command",
        "LOAD bad-id 2 2 1",
        "LOAD bad$id 2 2 1",
        "LOAD 0123456789abcdefg 2 2 1",
        "PREVIEW good",
    ]
    domain = [
        "LOAD ok 4 4 10",
        "LOAD ok 4 4 10",
        "FILTER ok bw 101",
        "FILTER ok bw -1",
        "FILTER ok sketch 50",
        "FILTER missing bw 50",
        "UNDO missing",
        "UNDO ok",
        "HIST missing 0",
        "HIST ok 9",
        "LOAD ok 0 4 10",
        "LOAD wide 65 4 10",
        "LOAD ok2 2 2 256",
        "RANK 1 nope",
        "LIST nope",
        "PREVIEW ok",
        "FILTER ok sepia 100",
        "PREVIEW ok",
        "UNDO ok",
        "PREVIEW ok",
    ]
    return [
        ("17_err_syntax_args", "error_handling", "Arity, identifier and unknown-command failures before recovery", syntax),
        ("18_err_domain_recovery", "error_handling", "Duplicate/range/domain failures followed by valid recovery commands", domain),
    ]


def stress_cases(rng):
    ids = ["img%d" % number for number in range(1, 13)]
    scale = []
    for step in range(600):
        pick = rng.randrange(100)
        ident = rng.choice(ids)
        if pick < 24:
            scale.append("LOAD %s %d %d %d" % (ident, rng.randint(1, 12), rng.randint(1, 12), rng.randint(0, 255)))
        elif pick < 58:
            scale.append("FILTER %s %s %d" % (ident, rng.choice(FILTERS), rng.randint(0, 100)))
        elif pick < 70:
            scale.append("UNDO %s" % ident)
        elif pick < 80:
            scale.append("PREVIEW %s" % ident)
        elif pick < 88:
            scale.append("HIST %s %d" % (ident, rng.randint(0, 7)))
        elif pick < 94:
            scale.append("LIST %s" % rng.choice(FILTERS))
        else:
            scale.append("RANK %d" % rng.randint(0, 6))
    scale.append("LIST")
    scale.append("RANK 12")

    churn = ["LOAD base 10 10 31", "LOAD spare 6 6 77"]
    for step in range(240):
        pick = rng.randrange(100)
        ident = rng.choice(["base", "spare", "temp", "extra"])
        if pick < 20:
            churn.append("LOAD %s %d %d %d" % (ident, rng.randint(1, 9), rng.randint(1, 9), rng.randint(0, 255)))
        elif pick < 55:
            churn.append("FILTER %s %s %d" % (ident, rng.choice(FILTERS), rng.randint(0, 100)))
        elif pick < 75:
            churn.append("UNDO %s" % ident)
        elif pick < 85:
            churn.append("HIST %s %d" % (ident, rng.randint(0, 7)))
        elif pick < 93:
            churn.append("PREVIEW %s" % ident)
        else:
            churn.append("LIST %s" % rng.choice(FILTERS))
    churn.append("RANK 4")
    churn.append("LIST -")
    churn.append("PREVIEW base")
    churn.append("QUIT")

    return [
        ("19_stress_scale", "stress", "600 deterministic mixed commands over twelve canvases", scale),
        ("20_stress_adversarial_churn", "stress", "Churn of loads, filters, undos, scans and scans over four ids", churn),
    ]


def main():
    rng = random.Random(2026)
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    specs = []
    specs.extend(smoke_cases())
    specs.extend(functional_cases())
    specs.extend(boundary_cases())
    specs.extend(control_flow_cases())
    specs.extend(error_cases())
    specs.extend(stress_cases(rng))
    cases = []
    for identifier, tag, description, lines in specs:
        cases.append(write_case(identifier, tag, description, lines))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p357_photo_filterizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d case inputs" % len(cases))


if __name__ == "__main__":
    main()
