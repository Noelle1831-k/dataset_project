"""Generate 20 deterministic semantic-preservation cases for Decorator."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK = "p317_decorator"
KINDS = ("border", "frame", "ornament", "pattern")
COLORS = ("gold", "ink", "rose", "teal", "sand", "gray")
os.makedirs(CASES, exist_ok=True)


CASES_DEF = []
count = 0


def add(cid, tag, text, description, timeout=2000):
    global count
    count += 1
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text.rstrip() + "\n")
    CASES_DEF.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    })


def stress_scale():
    rng = random.Random(2026)
    lines = []
    for i in range(12):
        kind = KINDS[i % 4]
        color = COLORS[(i + 2) % 6]
        lines.append("DEF a%02d %s %d %d %s" % (i, kind, i % 7 + 1, i % 5 + 1, color))
    for i in range(400):
        x = (i * 37) % 997
        y = (i * 53) % 503
        scale = i % 10 + 1
        lines.append("ADD d%03d a%02d %d %d %d" % (i, i % 12, x, y, scale))
        if i % 40 == 0:
            lines.append("QUERY stats")
        if i % 50 == 0:
            lines.append("QUERY top 11")
        if i % 67 == 0:
            lines.append("QUERY hist kind")
    for i in range(120):
        lines.append("MOVE d%03d %d %d" % (i * 3 % 400, i * 11 % 701, i * 7 % 311))
        lines.append("SCALE d%03d %d" % (i * 7 % 400, i % 10 + 1))
        if i % 20 == 0:
            lines.append("DEL d%03d" % (i * 5 % 400))
        if i % 10 == 0:
            lines.append("QUERY filter kind " + KINDS[i % 4])
        if i % 15 == 0:
            lines.append("QUERY box %d %d %d %d" % (i, i, i + 90, i + 70))
        if i % 25 == 0:
            lines.append("UNDO 3")
    lines.append("QUERY top 20 ornament")
    lines.append("QUERY hist color")
    lines.append("QUERY stats")
    return "\n".join(lines)


def stress_churn():
    rng = random.Random(2026)
    lines = []
    for i in range(10):
        lines.append("DEF base%d %s %d %d %s" % (i, KINDS[i % 4], i % 6 + 2, i % 4 + 1, COLORS[i % 6]))
    for i in range(250):
        lines.append("ADD obj%03d base%d %d %d %d" % (i, i % 10, i * 9 % 401, i * 17 % 257, i % 10 + 1))
    for i in range(140):
        if i % 3 == 0:
            lines.append("UNDO %d" % (i % 4 + 1))
        if i % 5 == 0:
            lines.append("MOVE obj%03d %d %d" % (i * 3 % 250, i * 13 % 601, i * 5 % 251))
        if i % 5 == 0:
            lines.append("SCALE obj%03d %d" % (i * 7 % 250, i % 10 + 1))
        if i % 7 == 0:
            lines.append("DEL obj%03d" % (i * 11 % 250))
        if i % 11 == 0:
            lines.append("ADD obj%03d base%d 0 0 1" % (i * 11 % 250, i % 10))
        if i % 9 == 0:
            lines.append("QUERY stats")
        if i % 13 == 0:
            lines.append("QUERY top 7 " + KINDS[i % 4])
        if i % 17 == 0:
            lines.append("QUERY filter color " + COLORS[i % 6])
    lines.append("QUERY hist kind")
    lines.append("QUERY stats")
    return "\n".join(lines)


add("01_smoke_basic", "smoke", """
DEF pat_1 pattern 3 2 rose
ADD orn_1 pat_1 0 0 1
QUERY list
QUERY find orn_1
QUERY stats
""", "Define one pattern, place it, list and inspect it.")

add("02_smoke_workflow", "smoke", """
DEF fr_a frame 5 5 teal
DEF bd_b border 2 8 gold
ADD d1 fr_a 10 20 2
ADD d2 bd_b 4 4 1
MOVE d2 30 7
SCALE d1 3
QUERY list
QUERY top 2
DEL d2
UNDO 1
QUERY filter kind border
""", "Full create-transform-rank-delete-undo workflow.")

add("03_func_def_list", "functional", """
DEF A_border border 2 2 gold
DEF z_frame frame 1 9 ink
DEF m_pattern pattern 4 1 rose
ADD a01 A_border 0 0 4
ADD B2 z_frame 5 5 2
ADD b1 m_pattern 7 2 3
QUERY list
QUERY find A_border
QUERY find a01
QUERY filter asset A_border
""", "Definitions, three placements, ASCII id ordering and lookup.")

add("04_func_filter", "functional", """
DEF borderA border 2 3 gold
DEF frameB frame 3 3 teal
DEF patC pattern 1 5 gold
DEF ornD ornament 2 2 ink
ADD d1 borderA 0 0 1
ADD d2 frameB 2 2 2
ADD d3 patC 8 1 1
ADD d4 ornD 1 9 3
QUERY filter kind border
QUERY filter color gold
QUERY filter asset patC
QUERY filter color GOLD
QUERY list
""", "Every exact-field filter plus invalid color rejection.")

add("05_func_box", "functional", """
DEF sq frame 2 2 sand
ADD d1 sq 0 0 1
ADD d2 sq 5 5 2
ADD d3 sq 10 10 1
QUERY box 1 1 4 4
QUERY box 4 4 5 5
QUERY box 0 0 11 11
QUERY box 2 2 4 4
QUERY box 5 5 5 5
""", "Inclusive footprint-box intersection at several boundaries.")

add("06_func_top_ties", "functional", """
DEF small border 2 2 gray
DEF wide frame 4 3 gray
ADD d01 small 0 0 1
ADD d02 small 1 1 1
ADD d03 wide 2 2 1
ADD d04 small 4 4 2
QUERY top 10
QUERY top 2 border
QUERY top 1 frame
QUERY hist kind
QUERY stats
""", "Ranking by area with deterministic id tie breaks and kind filter.")

add("07_func_scale_del", "functional", """
DEF tile pattern 3 2 teal
ADD box tile 4 1 1
QUERY find box
SCALE box 5
QUERY find box
MOVE box 20 8
SCALE box 10
QUERY find box
DEL box
QUERY list
QUERY find box
QUERY stats
""", "Scale changes derived area; delete then missing lookup.")

add("08_func_undo", "functional", """
DEF a frame 2 2 red
DEF b border 3 1 blue
ADD x a 0 0 1
MOVE x 4 4
SCALE x 3
ADD y b 7 2 2
UNDO 2
QUERY list
UNDO 3
QUERY list
QUERY stats
ADD z a 0 0 1
QUERY list
UNDO 1
UNDO 2
""", "Multi-step snapshot rollback across all mutation kinds.")

add("09_func_hist", "functional", """
DEF b1 border 1 1 gold
DEF b2 border 2 1 gold
DEF f1 frame 1 2 ink
DEF f2 frame 3 1 ink
DEF o1 ornament 2 2 rose
DEF p1 pattern 1 3 teal
ADD z1 b1 0 0 1
ADD z2 b2 1 1 1
ADD a1 f1 2 2 1
ADD a2 f2 3 3 1
ADD m1 o1 4 4 1
ADD m2 p1 5 5 1
ADD m3 b1 6 6 1
QUERY hist kind
QUERY hist color
QUERY top 4
""", "Histogram bucket ordering with count and lexical tie breaks.")

add("10_func_stats", "functional", """
DEF k1 border 1 1 gold
DEF k2 frame 1 2 teal
DEF k3 ornament 4 2 gold
DEF unused pattern 9 9 gray
ADD d1 k1 0 0 2
ADD d2 k2 1 1 2
ADD d3 k3 2 2 1
ADD d4 k3 3 3 1
ADD d5 k1 4 4 4
ADD d6 k2 5 5 4
QUERY stats
QUERY hist color
""", "Integer mean, lower median, extrema, distinct colors, unused asset.")

add("11_edge_empty", "boundary", "\n   \n\t\n\nQUIT\n", "Blank and whitespace-only input yields no output.", 1000)

add("12_edge_thresholds", "boundary", """
DEF edge frame 1000 1000 az
ADD top edge 1000000 1000000 10
ADD tiny edge 0 0 1
QUERY stats
QUERY box 1000000 1000000 1000000 1000000
QUERY box 999999 999999 999999 999999
QUERY top 1
QUERY filter asset edge
DEF off frame 1000 1000 az
ADD odd off 0 0 1
DEL odd
UNDO 1
QUERY list
""", "Maximum dimensions, coordinates, scale and degenerate boxes.")

add("13_edge_zero_neg_extremes", "boundary", """
DEF zero border 1 1 black
ADD d0 zero 0 0 1
ADD dp zero +0 -0 1
MOVE d0 0 0
SCALE d0 10
QUERY list
DEF bad border 0 1 black
ADD bad2 zero -1 0 1
MOVE d0 0 -5
SCALE d0 0
QUERY stats
""", "Signed zero accepted, negative coordinates and scale rejected.")

add("14_edge_single_and_ties", "boundary", """
DEF one pattern 3 3 gray
ADD only one 6 6 1
QUERY stats
QUERY top 5
QUERY top 1 pattern
QUERY hist kind
QUERY box 6 6 8 8
DEF twin pattern 3 3 gray
ADD bob twin 0 0 1
ADD amy twin 1 1 1
QUERY top 2 pattern
QUERY stats
QUERY hist color
""", "Single-item statistics, oversized top-k and equal-area ties.")

add("15_cf_early_exits", "control_flow", """
ADD ghost missing 0 0 1
DEF early border 2 2 sand
ADD leaf early 1 1 2
MOVE ghost 4 4
QUERY find ghost
UNDO 1
QUERY list
UNDO 1
UNDO 1
QUERY stats
DEF later frame 1 1 ink
QUERY top 0
QUERY filter kind alien
QUIT
QUERY list
""", "Guard clauses and invalid actions before valid recovery, then QUIT.")

add("16_cf_loop_continue_break", "control_flow", """
DEF aa border 1 1 gold
DEF bb frame 2 2 ink
DEF cc ornament 3 1 rose
DEF dd pattern 1 4 teal
DEF ee border 2 3 gold
ADD r1 aa 0 0 1
ADD r2 bb 1 1 2
ADD r3 cc 2 2 3
ADD r4 dd 3 3 4
ADD r5 ee 4 4 5
ADD r6 aa 5 5 6
ADD r7 bb 6 6 7
ADD r8 cc 7 7 8
QUERY hist kind
QUERY filter kind border
QUERY box 0 0 30 30
QUERY top 50
DEL r4
DEL r5
UNDO 1
QUERY list
QUERY hist color
""", "Scan, bucket, filter and rank loops over a larger composition.")

add("17_err_syntax_args", "error_handling", """
DEF
DEF a border 3 4
DEF a border 3 x gold
DEF a alien 3 4 gold
ADD d1 a 0 0
ADD d1 a -1 0 1
MOVE d1 0
SCALE d1 -2
DEL
UNDO
UNDO 0
QUERY
QUERY wat
QUERY filter mood gold
QUERY filter kind alien
QUERY box 3 1 2 4
QUERY top 0
QUERY top 2 alien
QUERY hist shade
BADCMD x
QUIT extra
DEF good border 2 2 teal
ADD ok good 1 1 2
QUERY list
""", "Every syntax, arity, token and option error followed by recovery.")

add("18_err_domain_recovery", "error_handling", """
DEF a border 2 2 gold
DEF a frame 3 3 ink
ADD d a 1 1 1
UNDO 1
QUERY list
ADD d a 2 2 2
ADD d a 3 3 3
ADD e ghost 0 0 1
MOVE e 1 1
SCALE e 2
DEL e
UNDO 5
QUERY filter color gold
QUERY find d
QUERY stats
DEL d
UNDO 1
QUERY find d
""", "Duplicate and missing domain objects, bad undo, then clean recovery.")

add("19_stress_scale", "stress", stress_scale(), "681 deterministic mixed operations at scale.", 4000)
add("20_stress_adversarial_churn", "stress", stress_churn(), "Interleaved churn, undo, duplicates and queries.", 4000)

os.makedirs(CASES, exist_ok=True)
with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump({
        "schema_version": "2.0",
        "task_id": TASK,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_DEF,
    }, handle, indent=2)
    handle.write("\n")
print("generated", len(CASES_DEF), "cases")
