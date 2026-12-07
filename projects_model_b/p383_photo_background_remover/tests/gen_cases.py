#!/usr/bin/env python3
"""Generate deterministic photo-mask CLI cases and manifest."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
SEED = 7777


def lines(*items):
    return "\n".join(items) + "\n"


def stress_scale(rng):
    out = []
    for i in range(6):
        w = rng.randint(2, 8)
        h = rng.randint(2, 8)
        out.append("LOAD P%d %d %d %d" % (i, w, h, rng.randint(0, 255)))
    for _ in range(620):
        pid = "P%d" % rng.randint(0, 5)
        tag = rng.random()
        if tag < 0.34:
            out.append("PAINT %s %d %d %d" % (pid, rng.randint(-1, 9),
                                              rng.randint(-1, 9), rng.randint(-2, 260)))
        elif tag < 0.60:
            out.append("MASK %s %d %d %d" % (pid, rng.randint(-1, 9),
                                             rng.randint(-1, 9), rng.randint(-1, 2)))
        elif tag < 0.75:
            out.append("APPLY %s %s" % (pid, rng.choice(
                ["CUTOUT", "REPLACE 12", "REPLACE 250", "REFINE 1",
                 "REFINE 3", "REFINE 8", "BOGUS", "REFINE 0"])))
        elif tag < 0.83:
            out.append("ROLLBACK %s %d" % (pid, rng.randint(0, 12)))
        elif tag < 0.91:
            key = rng.choice(["coverage", "subject", "removed", "w", "h"])
            op = rng.choice(["<", "<=", ">", ">=", "=="])
            out.append("FILTER %s %s %d" % (key, op, rng.randint(-5, 10000)))
        elif tag < 0.96:
            out.append("INSPECT %s" % pid)
        else:
            out.append(rng.choice(["NOPE", "LOAD P0 1 1 0", "APPLY P2", "FILTER bad < 3"]))
    out.append("EXIT")
    return lines(*out)


def stress_churn(rng):
    out = ["LOAD C0 6 6 40", "MASK C0 2 2 1", "PAINT C0 2 2 180"]
    for i in range(34):
        pid = "C%d" % i
        out.append("LOAD %s %d %d %d" % (pid, rng.randint(1, 7),
                                          rng.randint(1, 7), rng.randint(0, 255)))
        out.append("MASK %s %d %d 1" % (pid, rng.randint(0, 3), rng.randint(0, 3)))
    for i in range(560):
        pid = "C%d" % rng.randint(0, 34)
        if i % 9 == 0:
            out.append("INSPECT %s" % pid)
        elif i % 9 == 1:
            out.append("PAINT %s %d %d %d" % (pid, rng.randint(0, 5),
                                              rng.randint(0, 5), rng.randint(0, 255)))
        elif i % 9 == 2:
            out.append("MASK %s %d %d %d" % (pid, rng.randint(0, 5),
                                             rng.randint(0, 5), rng.randint(0, 1)))
        elif i % 9 == 3:
            out.append("APPLY %s %s" % (pid, rng.choice(
                ["CUTOUT", "REPLACE 200", "REFINE 1", "REFINE 2"])))
        elif i % 9 == 4:
            out.append("ROLLBACK %s %d" % (pid, rng.randint(1, 7)))
        elif i % 9 == 5:
            out.append("FILTER %s %s %d" % (rng.choice(["subject", "removed", "coverage"]),
                                             rng.choice(["<", ">=", "=="]),
                                             rng.randint(0, 4000)))
        elif i % 9 == 6:
            out.append("PAINT %s %d %d %d" % (pid, rng.randint(-1, 8),
                                              rng.randint(-1, 8), rng.randint(-1, 300)))
        elif i % 9 == 7:
            out.append("APPLY %s REFINE %d" % (pid, rng.randint(0, 10)))
        else:
            out.append("LOAD %s 2 2 5" % pid)
    out.append("ROLLBACK C0 2")
    out.append("INSPECT C0")
    out.append("QUIT")
    return lines(*out)


def build_cases(rng):
    cases = []
    def add(cid, tag, desc, body):
        cases.append((cid, tag, desc, body))

    add("01_smoke_basic", "smoke", "load, paint, mask, inspect, exit",
        lines("LOAD p1 3 2 9", "MASK p1 1 0 1", "PAINT p1 1 0 200",
              "INSPECT p1", "EXIT", "LOAD ignored 1 1 1"))
    add("02_smoke_workflow", "smoke", "cutout, replace, refine, filter, rollback",
        lines("LOAD p 4 3 12", "MASK p 1 1 1", "PAINT p 1 1 220",
              "MASK p 2 1 1", "PAINT p 2 1 80", "APPLY p CUTOUT",
              "FILTER coverage > 1000", "APPLY p REPLACE 7",
              "APPLY p REFINE 2", "ROLLBACK p 1", "INSPECT p", "EXIT"))
    add("03_func_load_paint", "functional", "dimensions, pixel writes and duplicate load",
        lines("LOAD a 4 3 10", "PAINT a 2 1 250", "MASK a 2 1 1",
              "INSPECT a", "LOAD b 2 2 0", "PAINT b 1 1 77", "INSPECT b",
              "PAINT a 3 2 5", "MASK a 0 0 1", "INSPECT a", "LOAD a 1 1 1"))
    add("04_func_mask_apply", "functional", "mask toggles followed by cutout",
        lines("LOAD c 3 2 33", "MASK c 1 0 1", "PAINT c 1 0 210",
              "PAINT c 0 0 1", "INSPECT c", "MASK c 1 0 0", "MASK c 1 0 1",
              "APPLY c CUTOUT", "INSPECT c", "FILTER removed == 5"))
    add("05_func_refine", "functional", "Chebyshev erosion on a solid subject block",
        lines("LOAD r 5 5 7", "MASK r 1 1 1", "MASK r 2 1 1", "MASK r 3 1 1",
              "MASK r 1 2 1", "MASK r 2 2 1", "MASK r 3 2 1",
              "MASK r 1 3 1", "MASK r 2 3 1", "MASK r 3 3 1",
              "APPLY r REFINE 1", "INSPECT r", "APPLY r REFINE 2",
              "INSPECT r", "ROLLBACK r 1", "INSPECT r"))
    add("06_func_replace", "functional", "background replacement and no-op changed count",
        lines("LOAD s 3 3 0", "MASK s 1 1 1", "PAINT s 1 1 200",
              "APPLY s REPLACE 8", "INSPECT s", "APPLY s REPLACE 8",
              "APPLY s REPLACE 255", "INSPECT s", "ROLLBACK s 2", "INSPECT s"))
    add("07_func_inspect_stats", "functional", "mean, nearest-rank percentiles and bbox",
        lines("LOAD q 4 4 0", "MASK q 0 0 1", "PAINT q 0 0 0",
              "MASK q 1 0 1", "PAINT q 1 0 10", "MASK q 3 0 1",
              "PAINT q 3 0 255", "MASK q 0 3 1", "PAINT q 0 3 10",
              "MASK q 2 2 1", "PAINT q 2 2 127", "INSPECT q",
              "FILTER coverage == 3125", "EXIT"))
    add("08_func_filter_ops", "functional", "all selectors and comparison operators",
        lines("LOAD p1 2 2 1", "MASK p1 0 0 1", "APPLY p1 CUTOUT",
              "LOAD p2 4 4 2", "MASK p2 0 0 1", "MASK p2 1 0 1",
              "MASK p2 0 1 1", "MASK p2 1 1 1", "APPLY p2 CUTOUT",
              "LOAD p3 1 1 3",
              "FILTER w >= 4", "FILTER h <= 1", "FILTER coverage == 2500",
              "FILTER subject > 1", "FILTER removed >= 1", "FILTER w < 2",
              "FILTER Coverage == 0", "FILTER subject != 1"))
    add("09_func_rollback_chain", "functional", "multi-step rollback restores versions and masks",
        lines("LOAD x 2 2 0", "MASK x 0 0 1", "PAINT x 0 0 5",
              "MASK x 1 1 1", "APPLY x CUTOUT", "ROLLBACK x 1", "INSPECT x",
              "ROLLBACK x 2", "INSPECT x", "ROLLBACK x 9", "INSPECT x"))
    add("10_func_multi_photo", "functional", "multiple photos, id sorting and aggregate filter",
        lines("LOAD z 2 3 0", "LOAD a 3 2 0", "LOAD m 2 2 0", "LOAD b 1 4 0",
              "MASK z 0 0 1", "MASK a 1 0 1", "MASK a 2 0 1", "MASK m 1 1 1",
              "MASK b 0 3 1", "FILTER subject >= 1", "FILTER h > 2",
              "INSPECT z", "INSPECT a", "INSPECT b"))
    add("11_edge_empty", "boundary", "empty stream plus empty-subject operations",
        lines("", "   ", "LOAD e 1 1 0", "INSPECT e", "FILTER subject == 0",
              "APPLY e CUTOUT", "APPLY e REFINE 8", "APPLY e REPLACE 255",
              "ROLLBACK e 1", "INSPECT e", "EXIT"))
    add("12_edge_thresholds", "boundary", "exact coverage and dimension thresholds",
        lines("LOAD t1 10 10 0", "MASK t1 0 0 1",
              "FILTER coverage <= 100", "FILTER coverage >= 100",
              "FILTER coverage > 100", "FILTER coverage == 100",
              "LOAD t2 10 10 0", "MASK t2 0 0 1", "MASK t2 1 0 1",
              "FILTER coverage >= 200", "FILTER coverage < 200",
              "LOAD big 32 32 255", "FILTER w == 32", "FILTER h >= 32",
              "APPLY big REFINE 8", "INSPECT big"))
    add("13_edge_zero_neg_extremes", "boundary", "zero, negative and maximum color values",
        lines("LOAD e 1 1 255", "PAINT e 0 0 0", "MASK e 0 0 1", "INSPECT e",
              "PAINT e -0 -0 0", "MASK e 0 0 -1", "PAINT e 0 0 -1",
              "FILTER coverage >= -9999", "LOAD z-_9 2 1 0",
              "MASK z-_9 0 0 1", "PAINT z-_9 0 0 255", "INSPECT z-_9",
              "APPLY z-_9 CUTOUT", "INSPECT z-_9"))
    add("14_edge_single_and_ties", "boundary", "single pixel and tied percentile values",
        lines("LOAD one 1 1 128", "MASK one 0 0 1", "INSPECT one",
              "LOAD tie 3 2 0", "MASK tie 0 0 1", "MASK tie 1 1 1", "MASK tie 2 0 1",
              "PAINT tie 0 0 7", "PAINT tie 1 1 7", "PAINT tie 2 0 7",
              "INSPECT tie", "FILTER coverage == 5000", "FILTER subject == 3"))
    add("15_cf_early_exits", "control_flow", "EXIT short-circuits all later commands",
        lines("LOAD live 2 2 1", "MASK live 0 0 1", "NOPE", "INSPECT live",
              "EXIT", "PAINT live 0 0 9", "INSPECT live"))
    add("16_cf_loop_continue_break", "control_flow", "blank-line skips and interleaved guards",
        lines("", "LOAD loop 3 3 0", "", "INSPECT loop", "APPLY loop",
              "MASK loop 1 1 1", "FILTER coverage == 1111", "",
              "PAINT loop 0 0 9", "FILTER subject == 1", "BOGUS",
              "FILTER coverage >= 0", "QUIT", "INSPECT loop"))
    add("17_err_syntax_args", "error_handling", "syntax, arity, type and coordinate failures",
        lines("BOGUS", "LOAD onlyid", "LOAD n1 0 1 2", "LOAD n2 33 1 2",
              "LOAD n3 1 1 999", "PAINT ghost 0 0 1", "PAINT n4 0 0 1",
              "MASK n5 0 0 2", "APPLY n6", "APPLY n7 BOGUS", "APPLY n7 CUTOUT extra",
              "INSPECT", "FILTER coverage ? 2", "ROLLBACK ghost 1",
              "A B C D E F G H I", "LOAD ok 1 1 0", "INSPECT ok"))
    add("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery",
        lines("LOAD dup 2 2 0", "LOAD dup 2 2 0", "PAINT missing 0 0 1",
              "ROLLBACK dup 1", "FILTER badop == 1", "FILTER w >= 1",
              "MASK dup 0 0 1", "APPLY dup REFINE 0", "APPLY dup REFINE 9",
              "APPLY dup CUTOUT", "INSPECT dup", "ROLLBACK dup 1", "INSPECT dup",
              "ROLLBACK dup 99", "FILTER removed >= 1"))
    add("19_stress_scale", "stress", "620 deterministic mixed operations across six photos",
        stress_scale(rng))
    add("20_stress_adversarial_churn", "stress", "interleaved create/update/rollback/query churn",
        stress_churn(rng))
    add("21_func_rollback_cap", "functional", "bounded eight-state journal and rollback depth",
        lines("LOAD cap 4 4 1", "MASK cap 0 0 1", "PAINT cap 0 0 2",
              "MASK cap 1 0 1", "PAINT cap 1 0 3", "MASK cap 2 0 1",
              "PAINT cap 2 0 4", "MASK cap 3 0 1", "PAINT cap 3 0 5",
              "MASK cap 0 1 1", "APPLY cap CUTOUT", "ROLLBACK cap 7",
              "INSPECT cap", "ROLLBACK cap 8", "FILTER subject >= 1"))
    add("22_err_recovery_chain", "error_handling", "repeated bad input never poisons later state",
        lines("LOAD rec 2 2 10", "PAINT rec x 0 1", "PAINT rec 0 y 2",
              "MASK rec 0 0 3", "MASK rec 9 9 1", "INSPECT rec",
              "FILTER badkey < 1", "FILTER w bad 1", "FILTER w >= nope",
              "APPLY rec REPLACE 999", "APPLY rec REFINE -1", "APPLY rec",
              "OKTHEN LOAD rec 2 2 10", "MASK rec 0 0 1", "INSPECT rec",
              "ROLLBACK rec 0", "ROLLBACK rec 1", "INSPECT rec"))
    return cases


def main():
    rng = random.Random(SEED)
    cases = build_cases(rng)
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for cid, tag, desc, body in cases:
        path = os.path.join(CASES, cid + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(body)
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p383_photo_background_remover",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
