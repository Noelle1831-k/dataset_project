#!/usr/bin/env python3
"""Deterministic generator for the Gradient Maker semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
COLORS = ["FF0000", "00FF00", "0000FF", "FFFFFF", "000000",
          "808080", "123456", "ABCDEF", "FF00FF", "00FFFF"]

CASES = []


def emit(cid, tag, text, desc):
    if not text.endswith("\n"):
        text += "\n"
    with open(os.path.join(CASES_DIR, cid + ".in"), "w", encoding="utf-8") as fh:
        fh.write(text)
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def gen_stress_scale(rng):
    pool = ["g%02d" % i for i in range(40)] + ["ghost1", "ghost2"]
    lines = []
    for _ in range(600):
        roll = rng.random()
        gid = pool[rng.randrange(len(pool))]
        if roll < 0.18:
            lines.append("DEF %s %s %d %d" % (gid, rng.choice(("linear", "radial")),
                                              rng.randint(0, 360), rng.randint(0, 100)))
        elif roll < 0.52:
            lines.append("STOP %s %d %s" % (gid, rng.randint(0, 100), rng.choice(COLORS)))
        elif roll < 0.68:
            field = rng.choice(("type", "angle", "opacity"))
            if field == "type":
                val = rng.choice(("linear", "radial"))
            elif field == "angle":
                val = str(rng.randint(0, 360))
            else:
                val = str(rng.randint(0, 100))
            lines.append("SET %s %s %s" % (gid, field, val))
        elif roll < 0.76:
            lines.append("DEL " + gid)
        elif roll < 0.86:
            lines.append("SAMPLE %s %d" % (gid, rng.randint(2, 12)))
        elif roll < 0.93:
            metric = rng.choice(("stops", "span", "alpha", "lum"))
            if rng.random() < 0.5:
                lines.append("TOP %d %s %s" % (rng.randint(1, 6), metric,
                                               rng.choice(("all", "linear", "radial", "dark", "bright"))))
            else:
                lines.append("TOP %d %s" % (rng.randint(1, 6), metric))
        elif roll < 0.97:
            lines.append("STATS")
        else:
            lines.append("UNDO %d" % rng.randint(1, 3))
    return "\n".join(lines) + "\n"


def gen_stress_churn():
    lines = []
    for b in range(80):
        gid = "x%02d" % b
        lines.append("DEF %s %s %d %d" % (gid, "linear" if b % 2 == 0 else "radial",
                                          (b * 7) % 361, (b * 13) % 101))
        lines.append("STOP %s 0 %s" % (gid, COLORS[b % len(COLORS)]))
        lines.append("STOP %s 100 %s" % (gid, COLORS[(b + 5) % len(COLORS)]))
        lines.append("SAMPLE %s 5" % gid)
        lines.append("SET %s opacity %d" % (gid, (b * 3) % 101))
        lines.append("TOP 3 lum")
        if b % 3 == 0:
            lines.append("UNDO 2")
        if b % 4 == 1 and b > 0:
            lines.append("DEL x%02d" % (b - 1))
        if b % 10 == 0:
            lines.append("STATS")
    return "\n".join(lines) + "\n"


emit("01_smoke_basic", "smoke",
     "DEF sun linear 90 100\n"
     "STOP sun 0 FF0000\n"
     "STOP sun 100 FFFF00\n"
     "SAMPLE sun 5\n"
     "STATS\n"
     "QUIT\n", "create one gradient, sample its ramp and print stats")

emit("02_smoke_workflow", "smoke",
     "DEF a linear 0 80\n"
     "DEF b radial 180 40\n"
     "STOP a 0 000000\n"
     "STOP a 50 808080\n"
     "STOP a 100 FFFFFF\n"
     "STOP b 0 00FF00\n"
     "SET a opacity 55\n"
     "TOP 3 lum\n"
     "DEL b\n"
     "UNDO 1\n"
     "STATS\n", "workflow of create, update, rank, delete and rollback")

emit("03_func_create_validate", "functional",
     "DEF g_1 linear 0 0\n"
     "DEF g-2 radial 360 100\n"
     "DEF G3 linear 45 50\n"
     "DEF g_1 linear 10 10\n"
     "DEF bad!id linear 0 0\n"
     "DEF t1 spiral 10 10\n"
     "DEF t2 linear 361 10\n"
     "DEF t3 linear 10 101\n"
     "DEF t4 linear 10 10 extra\n"
     "TOP 9 alpha\n"
     "STATS\n", "id/type/range validation on creation and valid extremes")

emit("04_func_stops_replace", "functional",
     "DEF s1 linear 0 100\n"
     "STOP s1 50 FF0000\n"
     "STOP s1 50 00FF00\n"
     "STOP s1 0 000000\n"
     "STOP s1 100 FFFFFF\n"
     "STOP s1 25 111111\n"
     "STOP s1 75 222222\n"
     "STOP s1 10 333333\n"
     "STOP s1 90 444444\n"
     "STOP s1 60 555555\n"
     "STOP s1 61 666666\n"
     "SAMPLE s1 4\n"
     "TOP 2 stops\n", "stop insertion, same-position recolor and eight-stop cap")

emit("05_func_set_fields", "functional",
     "DEF q1 linear 30 90\n"
     "STOP q1 0 101010\n"
     "STOP q1 100 F0F0F0\n"
     "SET q1 type radial\n"
     "SET q1 angle 225\n"
     "SET q1 opacity 12\n"
     "TOP 5 alpha\n"
     "TOP 5 lum\n"
     "TOP 5 stops\n"
     "TOP 3 span\n"
     "SAMPLE q1 3\n", "field updates reflected by every metric query")

emit("06_func_delete_query", "functional",
     "DEF k1 linear 0 100\n"
     "DEF k2 radial 0 100\n"
     "DEF k3 linear 0 100\n"
     "STOP k1 0 000000\n"
     "STOP k1 100 FFFFFF\n"
     "STOP k2 0 FFFFFF\n"
     "STOP k3 0 808080\n"
     "TOP 10 stops\n"
     "TOP 10 lum\n"
     "TOP 10 lum dark\n"
     "TOP 10 lum bright\n"
     "TOP 10 stops linear\n"
     "DEL k2\n"
     "TOP 10 stops\n"
     "TOP 10 stops radial\n"
     "DEL k2\n", "filtered ranking before and after deletion")

emit("07_func_undo_stack", "functional",
     "DEF u1 linear 10 50\n"
     "STOP u1 0 000000\n"
     "STOP u1 100 FFFFFF\n"
     "UNDO 1\n"
     "SAMPLE u1 5\n"
     "UNDO 2\n"
     "STATS\n"
     "UNDO 5\n"
     "DEF u2 radial 0 0\n"
     "STOP u2 50 ABCDEF\n"
     "UNDO 99\n"
     "STATS\n", "multi-step rollback, exhausted-stack and clamped undo counts")

emit("08_func_sample_linear", "functional",
     "DEF r1 linear 0 100\n"
     "STOP r1 0 000000\n"
     "STOP r1 100 FFFFFF\n"
     "SAMPLE r1 5\n"
     "SAMPLE r1 9\n"
     "DEF r2 radial 45 70\n"
     "STOP r2 10 0000FF\n"
     "STOP r2 40 FF0000\n"
     "STOP r2 90 00FF00\n"
     "SAMPLE r2 7\n"
     "SAMPLE r2 3\n", "channel interpolation on even and uneven stop spacing")

emit("09_func_rank_tiebreak", "functional",
     "DEF b linear 0 100\n"
     "DEF A radial 0 40\n"
     "DEF a linear 0 40\n"
     "DEF B radial 0 40\n"
     "DEF _x linear 0 40\n"
     "DEF 0z linear 0 40\n"
     "STOP b 0 000000\n"
     "STOP b 100 FFFFFF\n"
     "STOP A 0 000000\n"
     "STOP B 0 000000\n"
     "TOP 10 alpha\n"
     "TOP 4 alpha\n"
     "TOP 3 stops\n"
     "TOP 6 stops\n", "ASCII id tie-breaking after equal metric values")

emit("10_func_stats_aggregate", "functional",
     "DEF m1 linear 0 100\n"
     "DEF m2 radial 0 50\n"
     "DEF m3 linear 0 0\n"
     "STOP m1 0 000000\n"
     "STOP m1 100 FFFFFF\n"
     "STOP m2 20 FFFFFF\n"
     "STOP m2 60 FFFFFF\n"
     "STOP m2 80 000000\n"
     "STOP m3 90 010203\n"
     "STATS\n"
     "DEL m3\n"
     "STATS\n"
     "TOP 5 span\n", "aggregate means, lower median and post-delete recount")

emit("11_edge_empty", "boundary", "\n   \n\t\n\n\n",
     "blank and whitespace-only stdin must emit nothing")

emit("12_edge_thresholds", "boundary",
     "DEF t1 linear 360 100\n"
     "DEF t2 linear 0 0\n"
     "SET t1 angle 0\n"
     "SET t2 opacity 100\n"
     "STOP t1 0 000000\n"
     "STOP t1 100 FFFFFF\n"
     "STOP t2 100 ABCDEF\n"
     "STOP t2 0 111111\n"
     "STOP t2 101 FFFFFF\n"
     "STOP t2 -1 FFFFFF\n"
     "SAMPLE t1 2\n"
     "SAMPLE t1 64\n"
     "SAMPLE t1 65\n"
     "SAMPLE t1 1\n"
     "TOP 1 stops\n"
     "TOP 64 stops\n"
     "TOP 65 stops\n"
     "TOP 0 stops\n"
     "UNDO 128\n"
     "UNDO 129\n"
     "UNDO 0\n", "inclusive bounds swept on angle, opacity, pos, n, k and undo depth")

emit("13_edge_zero_neg_extremes", "boundary",
     "DEF z1 linear +0 -0\n"
     "DEF z2 radial 007 050\n"
     "STOP z1 000 FF0000\n"
     "STOP z1 +100 00FF00\n"
     "STOP z1 -0 0000FF\n"
     "SAMPLE z1 3\n"
     "DEF z3 linear 999999999 10\n"
     "DEF z4 linear 1e3 10\n"
     "DEF z5 linear --1 10\n"
     "DEF z6 linear 1_0 10\n"
     "TOP 3 alpha\n", "signed zero, leading zeros and malformed integer literals")

emit("14_edge_single_and_ties", "boundary",
     "DEF one radial 270 10\n"
     "STOP one 50 336699\n"
     "SAMPLE one 2\n"
     "SAMPLE one 64\n"
     "TOP 1 stops\n"
     "TOP 2 stops\n"
     "DEF two linear 0 10\n"
     "STOP two 50 336699\n"
     "TOP 2 lum\n"
     "TOP 2 span\n"
     "TOP 2 alpha\n", "single-stop constant ramp and fully tied rankings")

emit("15_cf_early_exits", "control_flow",
     "BOGUS a b c\n"
     "DEF\n"
     "DEF x\n"
     "DEF x linear 10\n"
     "STOP\n"
     "STOP x\n"
     "SAMPLE\n"
     "TOP\n"
     "TOP 1\n"
     "TOP 1 stops extra1 extra2\n"
     "STATS now\n"
     "DEF v1 linear 0 100\n"
     "STOP v1 0 000000\n"
     "QUIT\n"
     "DEF v2 radial 0 100\n"
     "STOP v2 0 FFFFFF\n", "guard-clause early returns then QUIT truncating the stream")

emit("16_cf_loop_continue_break", "control_flow",
     "DEF loop linear 0 100\n"
     "STOP loop 90 111111\n"
     "STOP loop 70 222222\n"
     "STOP loop 50 333333\n"
     "STOP loop 30 444444\n"
     "STOP loop 10 555555\n"
     "STOP loop 0 666666\n"
     "STOP loop 100 777777\n"
     "SAMPLE loop 9\n"
     "SAMPLE loop 33\n"
     "TOP 2 stops\n"
     "DEF loop2 radial 0 100\n"
     "STOP loop2 5 000000\n"
     "STOP loop2 95 FFFFFF\n"
     "SAMPLE loop2 64\n"
     "STATS\n", "reverse-inserted stops force sorting plus break-clamped scans")

emit("17_err_syntax_args", "error_handling",
     "DEF\n"
     "DEF a\n"
     "DEF a linear\n"
     "DEF a linear 0\n"
     "DEF a linear 0 100 extra\n"
     "DEF 1bad! linear 0 0\n"
     "DEF good2 linear x 10\n"
     "DEF good3 linear 10 y\n"
     "DEF good1 linear 0 0\n"
     "STOP\n"
     "STOP good1\n"
     "STOP good1 5\n"
     "STOP good1 5 12345\n"
     "STOP good1 5 12345G\n"
     "STOP good1 5 123456\n"
     "SET\n"
     "SET good1\n"
     "SET good1 tone\n"
     "SET good1 tone linear\n"
     "SET good1 angle\n"
     "SET good1 angle 500\n"
     "SET good1 opacity -5\n"
     "UNDO -3\n"
     "UNDO 0\n"
     "SAMPLE good1\n"
     "SAMPLE good1 1\n"
     "SAMPLE missing 2\n"
     "TOP\n"
     "TOP 1\n"
     "TOP 1 nope\n"
     "TOP 1 stops nope\n"
     "STATS extra\n", "syntax, arity, field, metric and filter rejections")

emit("18_err_domain_recovery", "error_handling",
     "DEF r1 linear 0 100\n"
     "DEF r1 radial 10 10\n"
     "SET r1 angle 90\n"
     "DEF r2 radial 0 100\n"
     "DEF r3 linear 0 100\n"
     "DEL r2\n"
     "SET r2 opacity 50\n"
     "SAMPLE r3 4\n"
     "STOP r3 0 000000\n"
     "SAMPLE r3 4\n"
     "STOP r3 101 FFFFFF\n"
     "STOP r3 100 ZZZZZZ\n"
     "DEL r3\n"
     "DEL r3\n"
     "UNDO 2\n"
     "SAMPLE r3 3\n"
     "TOP 3 lum\n"
     "STATS\n", "domain failures followed by valid recovery commands")

emit("19_stress_scale", "stress", gen_stress_scale(random.Random(2026)),
     "600 pseudo-random mixed commands over a 42-id pool")

emit("20_stress_adversarial_churn", "stress", gen_stress_churn(),
     "80 interleaved create/update/delete/undo/sample/rank churn blocks")

emit("21_func_filter_matrix", "functional",
     "DEF f1 linear 0 100\n"
     "DEF f2 radial 0 30\n"
     "DEF f3 linear 0 0\n"
     "DEF f4 radial 0 70\n"
     "STOP f1 0 000000\n"
     "STOP f1 100 FFFFFF\n"
     "STOP f2 0 202020\n"
     "STOP f2 100 404040\n"
     "STOP f3 0 F0F0F0\n"
     "STOP f4 0 101010\n"
     "STOP f4 100 303030\n"
     "TOP 10 lum all\n"
     "TOP 10 lum dark\n"
     "TOP 10 lum bright\n"
     "TOP 10 alpha linear\n"
     "TOP 10 alpha radial\n"
     "TOP 10 stops dark\n"
     "STATS\n"
     "SET f4 type linear\n"
     "STATS\n"
     "TOP 10 lum linear\n", "five-way filter matrix before and after a type change")

lines = []
for i in range(65):
    lines.append("DEF c%02d linear %d %d" % (i, i % 361, i % 101))
for pos in range(9):
    lines.append("STOP c00 %d %s" % (pos * 10, COLORS[pos % len(COLORS)]))
lines.append("STOP c00 0 000000")
lines.append("SAMPLE c00 5")
lines.append("TOP 5 stops")
lines.append("STATS")
emit("22_edge_capacity_full", "boundary", "\n".join(lines) + "\n",
     "64-gradient capacity, ninth-stop rejection and full-table replacement")


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p287_gradient_maker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
