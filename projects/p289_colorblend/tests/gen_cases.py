import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES = os.path.join(ROOT, "tests", "cases")

CASES_LIST = []


def add_case(case_id, tag, description, body):
    text = body
    if not text.endswith("\n"):
        text += "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES_LIST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def stress_scale():
    rng = random.Random(2026)
    lines = []
    for index in range(80):
        lines.append("ADD s%03d %d %d %d %d %d" % (
            index, rng.randrange(0, 1001), rng.randrange(0, 256),
            rng.randrange(0, 256), rng.randrange(0, 256),
            rng.randrange(0, 256)))
    next_id = 80
    fields = ["p", "r", "g", "b", "a"]
    while len(lines) < 680:
        roll = rng.random()
        if roll < 0.22 and next_id < 140:
            lines.append("ADD s%03d %d %d %d %d %d" % (
                next_id, rng.randrange(0, 1001), rng.randrange(0, 256),
                rng.randrange(0, 256), rng.randrange(0, 256),
                rng.randrange(0, 256)))
            next_id += 1
        elif roll < 0.42:
            sid = "s%03d" % rng.randrange(0, next_id)
            field = fields[rng.randrange(0, 5)]
            limit = 1000 if field == "p" else 255
            lines.append("SET %s %s %d" % (sid, field, rng.randrange(0, limit + 1)))
        elif roll < 0.55:
            sid = "s%03d" % rng.randrange(0, next_id)
            lines.append("DEL " + sid)
        elif roll < 0.68:
            lines.append("UNDO")
        elif roll < 0.81:
            lines.append("BLEND %d" % rng.randrange(0, 1001))
        elif roll < 0.91:
            lines.append("TOP %d" % rng.randrange(1, 51))
        elif roll < 0.97:
            lines.append("STATS")
        else:
            lines.append("LIST")
    lines.extend(["STATS", "TOP 10", "QUIT"])
    return "\n".join(lines)


def stress_churn():
    rng = random.Random(2026)
    fields = ["p", "r", "g", "b", "a"]
    lines = []
    for index in range(40):
        lines.append("ADD c%03d %d %d %d %d %d" % (
            index, rng.randrange(0, 1001), rng.randrange(0, 256),
            rng.randrange(0, 256), rng.randrange(0, 256),
            rng.randrange(0, 256)))
    next_id = 40
    for cycle in range(100):
        lines.append("ADD c%03d %d %d %d %d %d" % (
            next_id, rng.randrange(0, 1001), rng.randrange(0, 256),
            rng.randrange(0, 256), rng.randrange(0, 256),
            rng.randrange(0, 256)))
        victim = "c%03d" % rng.randrange(0, next_id + 1)
        field = fields[rng.randrange(0, 5)]
        limit = 1000 if field == "p" else 255
        lines.append("SET %s %s %d" % (victim, field, rng.randrange(0, limit + 1)))
        doomed = "c%03d" % rng.randrange(0, next_id + 1)
        lines.append("DEL " + doomed)
        lines.append("UNDO")
        query = rng.randrange(0, 4)
        if query == 0:
            lines.append("BLEND %d" % rng.randrange(0, 1001))
        elif query == 1:
            lines.append("TOP %d" % rng.randrange(1, 21))
        elif query == 2:
            lines.append("STATS")
        else:
            lines.append("LIST")
        next_id += 1
    lines.extend(["LIST", "TOP 50", "STATS", "UNDO", "QUIT"])
    return "\n".join(lines)


add_case("01_smoke_basic", "smoke", "Two-stop blend, listing, statistics, and ranking.",
"""ADD base 0 255 0 0 255
ADD tip 1000 0 0 255 128
BLEND 500
LIST
STATS
TOP 2
QUIT
""")
add_case("02_smoke_workflow", "smoke", "CRUD followed by delete, undo, exact blend, and stats.",
"""ADD a 100 10 20 30 40
ADD b 700 200 150 90 250
SET a p 300
SET b b 50
TOP 2
DEL a
UNDO
BLEND 300
STATS
""")
add_case("03_func_add_set_del", "functional", "Every field update plus deletion and reordered listing.",
"""ADD red 0 255 0 0 255
ADD green 500 0 255 0 255
ADD blue 1000 0 0 255 255
SET red g 20
SET red b 40
SET red a 128
SET green p 400
SET blue r 5
DEL green
LIST
STATS
""")
add_case("04_func_blend_interpolation", "functional", "Interpolation at exact and fractional positions, including falling channels.",
"""ADD low 100 10 200 30 255
ADD mid 550 240 40 130 180
ADD high 900 0 220 255 60
BLEND 100
BLEND 325
BLEND 550
BLEND 700
BLEND 900
""")
add_case("05_func_blend_boundaries", "functional", "Endpoint clamping below, between, and above stops.",
"""ADD edge 0 12 34 56 78
ADD high 1000 240 250 101 200
BLEND 0
BLEND 1
BLEND 250
BLEND 999
BLEND 1000
""")
add_case("06_func_top_ranking_ties", "functional", "Ranking ties resolved by position then lexicographic id.",
"""ADD p1 200 10 10 10 255
ADD z1 200 10 10 10 255
ADD a1 200 10 10 10 255
ADD q1 600 10 10 10 255
ADD b1 100 0 0 0 0
TOP 4
TOP 1
TOP 5
""")
add_case("07_func_list_sorting", "functional", "Listing order changes after a position update.",
"""ADD zeta 500 90 10 20 30
ADD alpha 0 1 2 3 4
ADD beta 500 5 6 7 8
ADD gamma 250 9 10 11 12
LIST
SET zeta p 0
LIST
SET alpha p 1000
LIST
""")
add_case("08_func_stats_aggregates", "functional", "Mean and span statistics after channel and position changes.",
"""ADD s1 0 10 20 30 40
ADD s2 250 30 40 50 60
ADD s3 1000 200 100 50 80
STATS
SET s2 p 900
SET s1 a 0
STATS
""")
add_case("09_func_undo_chain", "functional", "Repeated undo unwinds adds and restores an empty gradient.",
"""ADD a 0 10 20 30 40
ADD b 500 50 60 70 80
ADD c 1000 90 100 110 120
UNDO
LIST
UNDO
LIST
UNDO
LIST
UNDO
""")
add_case("10_func_cross_command_state", "functional", "Mutation, query, delete, and undo share one coherent state.",
"""ADD left 0 255 0 0 255
ADD right 1000 0 0 255 0
BLEND 400
SET right p 500
BLEND 500
DEL left
BLEND 0
UNDO
BLEND 0
STATS
""")
add_case("11_edge_empty", "boundary", "Whitespace-only input with a quit token produces no output.",
""" 

	
QUIT
""")
add_case("12_edge_thresholds", "boundary", "Exact position and channel thresholds plus TOP count limits.",
"""ADD z 0 0 0 0 0
ADD m 1000 255 255 255 255
SET z p 1
SET z p 999
SET m p 0
SET m p 1000
BLEND 0
BLEND 1000
TOP 1
TOP 50
TOP 51
SET z r 255
SET z r 0
STATS
""")
add_case("13_edge_zero_neg_extremes", "boundary", "Zeros, maxima, and negative or oversized values followed by recovery.",
"""ADD zero 0 0 0 0 0
ADD max 1000 255 255 255 255
SET zero p -1
SET zero r 256
SET max g -20
ADD badpos -1 1 2 3 4
ADD badalpha 5 1 2 3 256
TOP 1
STATS
""")
add_case("14_edge_single_and_ties", "boundary", "Single stop, duplicate positions, exact tie choice, and a large TOP request.",
"""ADD only 500 13 57 99 201
BLEND 0
BLEND 500
BLEND 1000
STATS
TOP 50
ADD dup 500 255 255 255 255
ADD aaa 500 0 0 0 0
BLEND 500
TOP 3
LIST
""")
add_case("15_cf_early_exits", "control_flow", "Guard clauses reject short commands before touching state.",
"""ADD
ADD bad 1 2 3 4
ADD ok 250 40 80 120 160
SET ok p
SET ok q 7
DEL
BLEND
TOP
LIST extra
UNDO
BLEND 250
""")
add_case("16_cf_loop_continue_break", "control_flow", "Duplicate positions force scans, exact matches, and deterministic first-id selection.",
"""ADD s1 0 255 0 0 255
ADD s2 0 0 255 0 255
ADD s3 250 0 0 255 128
ADD s4 250 20 30 40 50
ADD s5 500 90 100 110 120
ADD s6 1000 0 0 0 0
ADD s7 1000 255 255 255 255
BLEND 0
BLEND 250
BLEND 500
BLEND 1000
LIST
TOP 7
STATS
""")
add_case("17_err_syntax_args", "error_handling", "Syntax, arity, range, and command errors followed by valid recovery.",
"""ADD
ADD onlyid
ADD id1 1 2 3 4
ADD id2 10 20 30 40 50 60
ADD id3 10 x 20 30 40
ADD id4 10 20 -1 30 40
SET ghost p 5
SET id2 z 9
SET id2 p abc
DEL ghost
TOP 0
TOP 99
BLEND -1
BOGUS hello
STATS
LIST
ADD good 500 1 2 3 4
STATS
""")
add_case("18_err_domain_recovery", "error_handling", "Duplicate, missing-id, range, and empty-history failures recover.",
"""ADD a 0 255 0 0 255
ADD a 1000 0 255 0 255
SET a p 500
SET missing r 7
ADD b 0 0 0 0 0
DEL a
UNDO
UNDO
UNDO
SET b p 1001
SET b p 1000
SET b p -5
SET b p 0
BLEND 250
TOP 2
STATS
ADD b 1000 10 20 30 40
UNDO
ADD c 750 5 6 7 8
TOP 2
""")
add_case("19_stress_scale", "stress", "Deterministic large mixed workload of 680+ commands.",
stress_scale())
add_case("20_stress_adversarial_churn", "stress", "Interleaved add, update, delete, undo, and query churn.",
stress_churn())

manifest = {
    "schema_version": "2.0",
    "task_id": "p289_colorblend",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES_LIST,
}
with open(os.path.join(ROOT, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated", len(CASES_LIST), "cases")
