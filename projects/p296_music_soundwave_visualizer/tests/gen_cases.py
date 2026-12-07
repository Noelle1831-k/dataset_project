"""Deterministic generator for the soundwave visualizer conformance suite."""
import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
TASK_ID = "p296_music_soundwave_visualizer"
RNG = random.Random(2026)

CASES = []


def add(cid, tag, description, lines):
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "description": description,
            "lines": list(lines),
        }
    )


def push(tid, values):
    return "PUSH %s %s" % (tid, " ".join(str(v) for v in values))


def push_many(tid, values, size=31):
    """Split a long sample run into legal PUSH batches of at most 31 values."""
    lines = []
    index = 0
    while index < len(values):
        lines.append(push(tid, values[index:index + size]))
        index += size
    return lines


def ramp(n, start, step, low=-10000, high=10000):
    values = []
    value = start
    for _ in range(n):
        value += step
        if value > high:
            value = low
        if value < low:
            value = high
        values.append(value)
    return values


add(
    "01_smoke_basic",
    "smoke",
    "Create one track, append samples, inspect metrics and quit.",
    [
        "DEF t1 Pulse 44100 neon",
        "PUSH t1 0 1500 3000 -7000 10000",
        "SHOW t1",
        "TOP 3",
        "QUIT",
    ],
)

add(
    "02_smoke_workflow",
    "smoke",
    "Two tracks, views, ranking and aggregate stats before EOF.",
    [
        "DEF a1 Intro 22050 mono",
        "DEF b2 Drop 48000 magma",
        push("a1", ramp(12, -6000, 1000)),
        push("b2", ramp(9, 0, 1750)),
        "VIEW a1 250 3 45",
        "VIEW b2 400 6 -90",
        "SHOW a1",
        "SHOW b2",
        "TOP 5",
        "STATS",
        "QUIT",
    ],
)

add(
    "03_func_def_show",
    "functional",
    "Empty track reporting uses zero metrics and the empty wave marker.",
    [
        "DEF zero Silence 8000 ice",
        "SHOW zero",
        "STATS",
        "TOP 1",
        "DEF zero Again 8000 ice",
        "DEF bad/id Title 44100 neon",
        "SHOW zero",
    ],
)

add(
    "04_func_push_metrics",
    "functional",
    "Signed extremes and an even median exercise mean, rms and crest.",
    [
        "DEF m1 Mixed 44100 neon",
        push("m1", [-10000, -3333, 0, 1, 2500, 7999, 10000, -1]),
        "SHOW m1",
        push("m1", [4000, -4000, 4000]),
        "SHOW m1",
        "UNDO",
        "SHOW m1",
    ],
)

add(
    "05_func_view_transform",
    "functional",
    "Zoom, pan and rotation alter the rendered column projection.",
    [
        "DEF v1 Sweep 96000 magma",
        *push_many("v1", ramp(40, -9000, 480)),
        "SHOW v1",
        "VIEW v1 200 0 0",
        "SHOW v1",
        "VIEW v1 500 7 91",
        "SHOW v1",
        "VIEW v1 1600 33 -120",
        "SHOW v1",
        "VIEW v1 100 100000 180",
        "SHOW v1",
    ],
)

add(
    "06_func_top_ranking",
    "functional",
    "Equal energies fall back to peak and then lexicographic id order.",
    [
        "DEF t_a Alpha 44100 neon",
        "DEF t_b Bravo 44100 mono",
        "DEF t_c Charlie 44100 ice",
        "DEF t_d Delta 44100 magma",
        push("t_a", [1000, -1000]),
        push("t_b", [1000, 1000]),
        push("t_c", [500] * 8),
        push("t_d", [0]),
        "TOP 5",
        "TOP 2",
        "TOP 1000",
    ],
)

add(
    "07_func_undo_stack",
    "functional",
    "Undo restores previous view settings and earlier push lengths.",
    [
        "DEF u1 Loop 32000 neon",
        push("u1", [100, 200, 300]),
        "VIEW u1 300 5 45",
        push("u1", [-400, -500]),
        "UNDO",
        "SHOW u1",
        "UNDO",
        "SHOW u1",
        "UNDO",
        "SHOW u1",
        "UNDO",
        "STATS",
    ],
)

add(
    "08_func_drop_restore",
    "functional",
    "Dropping then undoing a delete restores samples and view state.",
    [
        "DEF d1 Keeper 44100 magma",
        push("d1", ramp(20, 250, 411)),
        "VIEW d1 350 4 -30",
        "DROP d1",
        "SHOW d1",
        "TOP 1",
        "UNDO",
        "SHOW d1",
        "UNDO",
        "SHOW d1",
    ],
)

add(
    "09_func_stats_aggregate",
    "functional",
    "Aggregates track count, sample total, energy, peak and champion.",
    [
        "DEF s1 Low 8000 mono",
        "DEF s2 High 192000 neon",
        push("s1", [-2, 2, -2, 2]),
        push("s2", [9000, -9000, 0]),
        "STATS",
        "DROP s2",
        "STATS",
        "UNDO",
        "STATS",
        "TOP 2",
    ],
)

add(
    "10_func_cross_state",
    "functional",
    "Interleaved updates keep each track's metrics independent.",
    [
        "DEF x1 A 44100 neon",
        "DEF x2 B 44100 mono",
        push("x1", [10, 20, 30]),
        push("x2", [-10, -20, -30]),
        "SHOW x1",
        "SHOW x2",
        "VIEW x2 700 2 180",
        push("x1", [10000]),
        "TOP 2",
        "DROP x1",
        "STATS",
        "UNDO",
        "SHOW x1",
        "SHOW x2",
    ],
)

add(
    "11_func_wave_render",
    "functional",
    "Wave columns cross every amplitude bucket after downsampling.",
    [
        "DEF w1 Buckets 44100 neon",
        *push_many("w1", ramp(100, -10000, 250)),
        "SHOW w1",
        "VIEW w1 900 0 95",
        "SHOW w1",
        "VIEW w1 100 0 -95",
        "SHOW w1",
        "VIEW w1 50 0 0",
        "SHOW w1",
    ],
)

add(
    "12_edge_empty",
    "boundary",
    "Only blank and whitespace lines arrive, so nothing is printed.",
    ["", "   ", "\t", "  \t  ", ""],
)

add(
    "13_edge_thresholds",
    "boundary",
    "Inclusive limits for rate, amplitude, zoom, pan, rotation and k.",
    [
        "DEF lo RateLow 8000 ice",
        "DEF hi RateHigh 192000 neon",
        "DEF bad1 RateBad 7999 ice",
        "DEF bad2 RateBad 192001 ice",
        push("lo", [-10000, 10000]),
        push("lo", [-10001, 0]),
        push("lo", [10001]),
        "PUSH lo %s" % " ".join(["0"] * 32),
        "PUSH lo 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31 32 33",
        "VIEW lo 100 0 -180",
        "VIEW lo 1600 100000 180",
        "VIEW lo 99 0 0",
        "VIEW lo 1601 0 0",
        "VIEW lo 100 100001 0",
        "VIEW lo 100 0 181",
        "TOP 1",
        "TOP 1000",
        "TOP 0",
        "TOP 1001",
        "SHOW hi",
        "SHOW bad1",
    ],
)

add(
    "14_edge_zero_neg_extremes",
    "boundary",
    "All-zero, all-negative and exact -10000 sample streams.",
    [
        "DEF z Zero 44100 mono",
        push("z", [0] * 12),
        "SHOW z",
        push("z", [-10000, -10000, -10000, -10000]),
        "SHOW z",
        push("z", [-1]),
        "SHOW z",
        "TOP 2",
        "STATS",
    ],
)

add(
    "15_edge_single_and_ties",
    "boundary",
    "Single-sample tracks, duplicate energies and a large k request.",
    [
        "DEF one Solo 44100 neon",
        push("one", [1]),
        "SHOW one",
        "DEF two Echo 44100 neon",
        "DEF three Echo2 44100 neon",
        push("two", [0]),
        push("three", [0]),
        "TOP 1000",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "SHOW three",
    ],
)

add(
    "16_edge_capacity",
    "boundary",
    "Track slot limit and the 512 sample limit report ERR FULL.",
    [
        "DEF t%02d Slot%02d 44100 neon" % (i, i) for i in range(1, 66)
    ]
    + ["STATS"]
    + [
        "PUSH t01 %s" % " ".join(["1234"] * 32) for _ in range(16)
    ]
    + [
        push("t01", [7]),
        "SHOW t01",
        "UNDO",
        "SHOW t01",
    ],
)

add(
    "17_cf_early_exits",
    "control_flow",
    "Guard clauses reject malformed prefixes before any state changes.",
    [
        "DEF",
        "PUSH t9",
        "VIEW t9 100",
        "TOP",
        "SHOW",
        "DEF c1 Guard 44100 neon extra",
        push("ghost", [1, 2]),
        "DEF c1 Guard 44100 neon",
        push("c1", [-10001, 5]),
        push("c1", [5, 6]),
        "VIEW ghost 200 0 0",
        "SHOW ghost",
        "TOP 2",
        "STATS",
    ],
)

add(
    "18_cf_loop_continue_break",
    "control_flow",
    "Long push batches, repeated undo and empty-result loops.",
    [
        "DEF l1 Runs 22050 mono",
        *push_many("l1", ramp(200, -5000, 137)),
        "SHOW l1",
        "VIEW l1 120 90 180",
        "SHOW l1",
        "TOP 3",
        "UNDO",
        "UNDO",
        "TOP 3",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
    ]
    + ["DROP l_missing"] * 3
    + [
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "SHOW l1",
    ],
)

add(
    "19_cf_short_circuit",
    "control_flow",
    "Alternating valid and invalid tokens exercise compound guards.",
    [
        "DEF k1 Kick 44100 neon",
        "DEF K1 Kick 44100 neon",
        push("k1", [0, 0]),
        push("k1", ["x", 1]),
        push("k1", [1, 2, 3, 4, 5]),
        "VIEW k1 100 0 0",
        "VIEW k1 100 0 0",
        "VIEW k1 1600 99999 -179",
        "SHOW k1",
        "TOP 1",
        "DROP k1",
        "DROP k1",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
    ],
)

add(
    "20_err_syntax_args",
    "error_handling",
    "Arity, integer syntax, unknown command and lowercase recovery.",
    [
        "DEF",
        "DEF only Two Args",
        "PUSH",
        "PUSH p1",
        "VIEW p1 1 2",
        "DROP",
        "DROP a b",
        "SHOW",
        "SHOW a b",
        "TOP",
        "STATS now",
        "UNDO now",
        "BOGUS command",
        "def good Title 44100 neon",
        "push good 1 -1 2",
        "show good",
        "stats",
        "quit",
    ],
)

add(
    "21_err_domain_recovery",
    "error_handling",
    "Domain errors followed by valid commands that still mutate state.",
    [
        "DEF ok Fine 44100 neon",
        "DEF ok Fine 44100 mono",
        "DEF !bad Title 44100 neon",
        "DEF empty Title 44100 neon extra",
        "PUSH ok -10001",
        "PUSH ok 10001",
        "PUSH ok 1234567890",
        "PUSH ok +10000 -10000",
        "VIEW ok 1601 0 0",
        "VIEW ok 100 100001 0",
        "VIEW ok 100 0 -181",
        "VIEW ok 200 0 180",
        "SHOW ok",
        "TOP 1",
        "STATS",
    ],
)

add(
    "22_err_history_empty",
    "error_handling",
    "Undo exhaustion reports history_empty and later mutations recover.",
    [
        "UNDO",
        "DEF h1 History 44100 ice",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "DEF h2 More 44100 neon",
        "PUSH h2 7 7 7",
        "UNDO",
        "UNDO",
        "SHOW h2",
        "UNDO",
        "TOP 2",
        "UNDO",
        "STATS",
    ],
)

stress_lines = []
tracks = []
for i in range(1, 17):
    tid = "st%02d" % i
    tracks.append(tid)
    stress_lines.append(
        "DEF %s Track%02d %d %s"
        % (tid, i, RNG.choice([8000, 11025, 22050, 44100, 48000, 96000, 192000]),
           RNG.choice(["neon", "mono", "magma", "ice"]))
    )
counts = {tid: 0 for tid in tracks}
for _ in range(300):
    tid = RNG.choice(tracks)
    size = RNG.randint(1, 32)
    if counts[tid] + size > 480:
        size = 1
    values = [RNG.randint(-10000, 10000) for _ in range(size)]
    counts[tid] += size
    stress_lines.append(push(tid, values))
for _ in range(150):
    tid = RNG.choice(tracks)
    stress_lines.append(
        "VIEW %s %d %d %d"
        % (tid, RNG.randint(100, 1600), RNG.randint(0, 400), RNG.randint(-180, 180))
    )
for _ in range(100):
    stress_lines.append("SHOW " + RNG.choice(tracks))
for _ in range(60):
    stress_lines.append("TOP %d" % RNG.randint(1, 1000))
for _ in range(30):
    stress_lines.append("STATS")
for _ in range(40):
    stress_lines.append("UNDO")
stress_lines.append("STATS")
stress_lines.append("QUIT")

add(
    "23_stress_scale",
    "stress",
    "Seven hundred mixed commands over sixteen tracks at scale.",
    stress_lines,
)

churn = [
    "DEF ch1 Churn 44100 neon",
    "DEF ch2 Churn 44100 mono",
    "DEF ch3 Churn 44100 ice",
]
for step in range(300):
    target = "ch%d" % RNG.randint(1, 3)
    kind = RNG.randint(0, 8)
    if kind == 0:
        churn.append(push(target, [RNG.randint(-10000, 10000) for _ in range(RNG.randint(1, 8))]))
    elif kind == 1:
        churn.append("VIEW %s %d %d %d" % (target, RNG.randint(100, 1600), RNG.randint(0, 50), RNG.randint(-180, 180)))
    elif kind == 2:
        churn.append("SHOW " + target)
    elif kind == 3:
        churn.append("UNDO")
    elif kind == 4:
        churn.append("DROP " + target)
    elif kind == 5:
        churn.append("DEF ch%d Churn 44100 magma" % RNG.randint(1, 6))
    elif kind == 6:
        churn.append("TOP %d" % RNG.randint(1, 6))
    elif kind == 7:
        churn.append("STATS")
    else:
        churn.append(push(target, [RNG.choice([-10001, 10001, 999999999])]))
churn.append("STATS")
churn.append("TOP 10")

add(
    "24_stress_adversarial_churn",
    "stress",
    "Interleaved create/push/view/drop/undo plus invalid payloads.",
    churn,
)

os.makedirs(CASE_DIR, exist_ok=True)
manifest_cases = []
for case in CASES:
    in_name = case["id"] + ".in"
    in_path = os.path.join(CASE_DIR, in_name)
    with open(in_path, "w", encoding="utf-8", newline="\n") as handle:
        handle.write("\n".join(case["lines"]))
        if case["lines"]:
            handle.write("\n")
    manifest_cases.append(
        {
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        }
    )

manifest = {
    "schema_version": "2.0",
    "task_id": TASK_ID,
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}

with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8", newline="\n") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")

print("generated %d cases" % len(manifest_cases))
