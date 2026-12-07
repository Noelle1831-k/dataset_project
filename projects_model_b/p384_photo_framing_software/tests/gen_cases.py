"""Deterministic test corpus generator for the framing CLI (seed 7777)."""

import json
import math
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(7777)
MANIFEST = []


def add(case_id, tag, description, lines):
    """Write one input file and register its manifest entry."""
    CASE = CASES / (case_id + ".in")
    CASE.write_text("\n".join(lines) + "\n", encoding="utf-8")
    MANIFEST.append({
        "id": case_id, "tag": tag, "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id, "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


add("01_smoke_basic", "smoke", "Create two profiles and inspect registry output.", [
    "REGISTER f1 classic 120 20 none",
    "REGISTER f2 modern 80 10 shadow",
    "REPORT ALL",
    "FILTER style=classic",
    "REPORT f1",
    "EXIT",
])
add("02_smoke_workflow", "smoke", "Update, filter, rollback and leaderboard workflow.", [
    "REGISTER a artistic 200 35 vignette",
    "UPDATE a width=240 border=40",
    "FILTER style=artistic",
    "ROLLBACK 1",
    "REPORT a",
    "LEADERBOARD 3",
    "QUIT",
])

add("03_func_register_report", "functional", "Exercise every style and effect pair.", [
    "REGISTER r1 classic 100 20 none",
    "REGISTER r2 modern 200 30 shadow",
    "REGISTER r3 artistic 300 40 vignette",
    "REPORT r1",
    "REPORT r3",
    "REPORT ALL",
    "FILTER effect=shadow",
])
add("04_func_update_atomic", "functional", "Multi-field and semantic updates.", [
    "REGISTER u1 classic 100 10 none",
    "REGISTER u2 artistic 500 50 vignette",
    "UPDATE u1 width=250 border=60 style=modern",
    "UPDATE u2 effect=shadow",
    "REPORT u1",
    "FILTER style=modern sort=width",
    "LEADERBOARD 10",
])
add("05_func_remove_lookup", "functional", "Removal and repeated lookup failures.", [
    "REGISTER v1 classic 10 0 none",
    "REGISTER v2 modern 20 5 shadow",
    "REGISTER v3 artistic 30 10 vignette",
    "REGISTER v4 classic 40 15 none",
    "REMOVE v2",
    "REMOVE v2",
    "REPORT v2",
    "REMOVE v4",
    "FILTER",
    "REPORT ALL",
])
add("06_func_filter_matrix", "functional", "Predicates, sorting and limits across the catalogue.", [
    "REGISTER g1 classic 90 12 shadow",
    "REGISTER g2 modern 140 20 none",
    "REGISTER g3 artistic 220 8 vignette",
    "REGISTER g4 modern 310 50 vignette",
    "FILTER style=modern",
    "FILTER effect=vignette",
    "FILTER min_width=100 max_width=250",
    "FILTER min_score=400 max_score=800 sort=id",
    "FILTER sort=width limit=2",
])
add("07_func_leaderboard_ties", "functional", "Tie-breaking by width and identifier.", [
    "REGISTER b modern 100 0 none",
    "REGISTER a modern 100 0 none",
    "REGISTER c classic 150 0 none",
    "REGISTER d artistic 50 0 shadow",
    "LEADERBOARD 3",
    "LEADERBOARD 1",
    "LEADERBOARD 10",
])
add("08_func_rollback_chain", "functional", "Chained undo restores nested prior states.", [
    "REGISTER w1 classic 100 0 none",
    "REGISTER w2 modern 120 5 shadow",
    "REGISTER w3 artistic 160 8 vignette",
    "UPDATE w1 width=300",
    "REMOVE w2",
    "ROLLBACK 1",
    "ROLLBACK 2",
    "REPORT ALL",
    "ROLLBACK 1",
    "REPORT ALL",
])
add("09_func_cross_state", "functional", "Cross-command state changes and aggregate views.", [
    "REGISTER x1 classic 70 0 none",
    "REGISTER x2 modern 130 15 shadow",
    "REGISTER x3 artistic 210 25 vignette",
    "REGISTER x4 classic 310 35 none",
    "REGISTER x5 modern 410 45 shadow",
    "UPDATE x2 border=80 effect=vignette",
    "REMOVE x3",
    "ROLLBACK 1",
    "FILTER min_score=500 sort=score limit=3",
    "LEADERBOARD 5",
    "REPORT ALL",
])
add("10_func_style_effects", "functional", "Nine style/effect combinations stress ordering.", [
    "REGISTER q1 classic 50 5 none",
    "REGISTER q2 classic 50 5 shadow",
    "REGISTER q3 classic 50 5 vignette",
    "REGISTER q4 modern 50 5 none",
    "REGISTER q5 modern 50 5 shadow",
    "REGISTER q6 modern 50 5 vignette",
    "REGISTER q7 artistic 50 5 none",
    "REGISTER q8 artistic 50 5 shadow",
    "REGISTER q9 artistic 50 5 vignette",
    "FILTER sort=score limit=5",
    "LEADERBOARD 9",
])

add("11_edge_empty", "boundary", "Queries against an empty catalogue remain well formed.", [
    "FILTER",
    "FILTER style=classic",
    "LEADERBOARD 5",
    "REPORT ALL",
    "ROLLBACK 1",
    "REPORT missing",
])
add("12_edge_thresholds", "boundary", "Exact min/max width, border and score boundaries.", [
    "REGISTER tmin classic 1 0 none",
    "REGISTER tmax artistic 2000 500 vignette",
    "REGISTER mid modern 100 25 shadow",
    "FILTER min_score=525 max_score=525",
    "FILTER min_width=2000 max_width=2000",
    "FILTER border=500",
    "LEADERBOARD 10",
    "REPORT ALL",
])
add("13_edge_zero_neg_extremes", "boundary", "Zero, negative and out-of-range values then recovery.", [
    "REGISTER z1 classic 0 0 none",
    "REGISTER z2 classic -1 0 none",
    "REGISTER z3 classic 2001 0 none",
    "REGISTER z4 classic 10 -1 none",
    "REGISTER z5 classic 10 501 none",
    "REGISTER ok classic 1 0 none",
    "UPDATE ok border=500",
    "FILTER min_score=99999",
    "REPORT ok",
    "REPORT ALL",
])
add("14_edge_single_and_ties", "boundary", "Single-frame views and exact score/width ties.", [
    "REGISTER solo classic 1 0 none",
    "REPORT solo",
    "REGISTER b modern 100 0 none",
    "REGISTER a modern 100 0 none",
    "REGISTER c classic 150 0 none",
    "LEADERBOARD 10",
    "FILTER sort=width limit=1",
    "REPORT ALL",
])

add("15_cf_early_exits", "control_flow", "Reserved exits stop the loop and ignore trailing lines.", [
    "REGISTER e1 classic 12 2 none",
    "",
    "REMOVE absent",
    "EXIT",
    "REGISTER e2 modern 30 4 shadow",
    "QUIT",
])
add("16_cf_loop_continue_break", "control_flow", "Blank lines, errors, alternating branches and recovery.", [
    "REGISTER c1 classic 40 0 none",
    "",
    "UPDATE c1 width=0",
    "FILTER style=nope",
    "UPDATE c1 width=80",
    "LEADERBOARD 0",
    "",
    "REMOVE c1",
    "ROLLBACK 1",
    "REPORT ALL",
    "FILTER min_width=1 max_width=80 sort=id",
])

add("17_err_syntax_args", "error_handling", "Malformed commands each emit an error and processing continues.", [
    "REGISTER onlyid classic 10 0",
    "REGISTER e1 classic ten 0 none",
    "REGISTER e2 classic 10",
    "UPDATE e3",
    "UPDATE e3 width=one",
    "UPDATE e3 style=classic width=10 width=20",
    "FILTER style",
    "FILTER min_width=x",
    "FILTER bogus=1",
    "LEADERBOARD many",
    "REPORT one two",
    "NOPE",
    "REGISTER good artistic 60 4 vignette",
    "UPDATE good border=12",
    "REPORT good",
])
add("18_err_domain_recovery", "error_handling", "Conflicts, missing IDs, rollback bounds, then valid recovery.", [
    "REGISTER d1 classic 20 0 none",
    "REGISTER d1 modern 30 0 none",
    "UPDATE d2 width=40",
    "REMOVE d3",
    "ROLLBACK 2",
    "UPDATE d1 style=unknown",
    "UPDATE d1 effect=glow",
    "ROLLBACK 1",
    "UPDATE d1 border=30",
    "REPORT d1",
    "ROLLBACK 9",
    "REPORT ALL",
])

initial = ["f%02d" % i for i in range(30)]
styles = ["classic", "modern", "artistic"]
effects = ["none", "shadow", "vignette"]
lines = []
for idx, fid in enumerate(initial):
    lines.append("REGISTER %s %s %d %d %s" % (
        fid, styles[idx % 3], 20 + idx * 11, idx % 90, effects[idx % 3]))
for _ in range(260):
    fid = RNG.choice(initial)
    field = RNG.choice(["width", "border", "style", "effect"])
    if field == "width":
        value = str(RNG.randint(1, 2000))
    elif field == "border":
        value = str(RNG.randint(0, 500))
    elif field == "style":
        value = RNG.choice(styles)
    else:
        value = RNG.choice(effects)
    lines.append("UPDATE %s %s=%s" % (fid, field, value))
for _ in range(160):
    kind = RNG.randrange(6)
    if kind == 0:
        clause = "style=" + RNG.choice(styles)
    elif kind == 1:
        clause = "effect=" + RNG.choice(effects)
    elif kind == 2:
        low = RNG.randint(0, 300)
        clause = "min_width=%d max_width=%d" % (low, RNG.randint(low, 900))
    elif kind == 3:
        low = RNG.randint(0, 1200)
        clause = "min_score=%d max_score=%d" % (low, RNG.randint(low, 7000))
    elif kind == 4:
        clause = "sort=" + RNG.choice(["score", "width", "border", "id"])
    else:
        clause = "sort=id limit=%d" % RNG.randint(1, 12)
    lines.append("FILTER " + clause)
for _ in range(60):
    if RNG.randrange(4) == 0:
        lines.append("REPORT ALL")
    else:
        lines.append("REPORT " + RNG.choice(initial))
for _ in range(60):
    lines.append("LEADERBOARD %d" % RNG.randint(1, 50))
for _ in range(30):
    lines.append("ROLLBACK 1")
add("19_stress_scale", "stress", "Six hundred deterministic mixed register/update/query operations.", lines)
assert len(lines) == 600

lines = []
for idx in range(15):
    lines.append("REGISTER p%02d %s %d %d %s" % (
        idx, styles[idx % 3], 40 + idx * 17, idx * 3, effects[idx % 3]))
for cycle in range(80):
    tag = "y%03d" % cycle
    lines.append("REGISTER %s %s %d %d %s" % (
        tag, styles[cycle % 3], 60 + (cycle * 7) % 400,
        (cycle * 13) % 100, effects[(cycle + 1) % 3]))
    lines.append("UPDATE %s width=%d border=%d" % (
        tag, 100 + (cycle * 5) % 500, (cycle * 11) % 200))
    lines.append("REMOVE %s" % tag)
    lines.append("ROLLBACK 1")
    lines.append("FILTER sort=score limit=7")
    lines.append("REPORT ALL")
lines.extend([
    "LEADERBOARD 9", "REPORT y079", "ROLLBACK 2",
    "FILTER effect=shadow limit=4", "EXIT",
])
add("20_stress_adversarial_churn", "stress", "Five hundred interleaved churn cycles with undo and queries.", lines)
assert len(lines) == 500

(HERE / "manifest.json").write_text(json.dumps({
    "schema_version": "2.0", "task_id": "p384_photo_framing_software",
    "default_timeout_ms": 2000, "float_tol": None, "cases": MANIFEST,
}, indent=2) + "\n", encoding="utf-8")
print("generated", len(MANIFEST), "cases")
