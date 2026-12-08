#!/usr/bin/env python3
"""Generate the deterministic Turbo Drift Extreme conformance corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)
CASES.mkdir(exist_ok=True)
MANIFEST_CASES = []


def add(case_id, tag, lines, description, timeout=2000):
    """Write one input file and append its manifest descriptor."""
    CASES.mkdir(exist_ok=True)
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    MANIFEST_CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    })


def reg(ident, car, grip, power, style):
    """Build a canonical registration command."""
    return "REGISTER id=%s car=%s grip=%d power=%d style=%d" % (
        ident, car, grip, power, style)


add("01_smoke_basic", "smoke", [
    "REGISTER id=alpha car=COMET grip=70 power=65 style=80",
    "RUN id=alpha track=COAST entry=100 angle=30 combo=2 clean=1",
    "LEADERBOARD n=2",
    "STATS",
    "EXIT",
], "registration, one run, leaderboard and aggregate smoke")

add("02_smoke_workflow", "smoke", [
    reg("d01", "VIPER", 72, 81, 63),
    reg("d02", "NOVA", 88, 55, 91),
    "TUNE id=d01 grip=75 power=80 style=66",
    "RUN id=d01 track=HARBOR entry=120 angle=42 combo=3 clean=1",
    "RUN id=d02 track=NIGHT entry=90 angle=55 combo=5 clean=0",
    "FILTER",
    "LEADERBOARD",
    "STATS",
    "QUIT",
], "two-driver command workflow with named quit")

lines = [reg("r01", "ZEPHYR", 50, 50, 50),
         "TUNE id=r01 grip=60 power=70 style=40",
         "TUNE id=r01 grip=60 power=70 style=40",
         "RUN id=r01 track=COAST entry=80 angle=25 combo=1 clean=0",
         "TUNE id=r01 grip=10 power=90 style=20",
         "FILTER car=ZEPHYR min_score=1",
         "LEADERBOARD n=1", "EXIT"]
add("03_func_tune_register", "functional", lines,
    "repeated tuning, registration and tuned run scoring")

lines = [
    reg("score1", "BOLT", 80, 70, 60),
    "RUN id=score1 track=CANYON entry=200 angle=90 combo=10 clean=1",
    "RUN id=score1 track=CANYON entry=10 angle=5 combo=0 clean=0",
    "RUN id=score1 track=COAST entry=120 angle=45 combo=4 clean=1",
    "TUNE id=score1 grip=0 power=0 style=0",
    "RUN id=score1 track=COAST entry=120 angle=45 combo=4 clean=1",
    "STATS", "EXIT",
]
add("04_func_run_scoring", "functional", lines,
    "high, low and tuned score branches with cumulative best")

lines = [reg("tour", "DRIFTER", 65, 75, 85)]
for track in ("COAST", "HARBOR", "CANYON", "NIGHT"):
    lines.append("RUN id=tour track=%s entry=150 angle=60 combo=6 clean=1" % track)
lines.extend(["LEADERBOARD n=1", "STATS", "EXIT"])
add("05_func_tracks", "functional", lines,
    "all four track multipliers and score accumulation")

lines = [
    "REGISTER id=chain car=ECHO grip=40 power=40 style=40",
    "TUNE id=chain grip=70 power=60 style=50",
    "RUN id=chain track=HARBOR entry=130 angle=35 combo=2 clean=1",
    "UNDO", "UNDO", "UNDO",
    "FILTER", "STATS",
    "RUN id=chain track=COAST entry=100 angle=20 combo=1 clean=0",
    "EXIT",
]
add("06_func_undo_chain", "functional", lines,
    "three-step undo replay including registration removal")

lines = [
    reg("a1", "KITE", 90, 90, 90),
    reg("b2", "KITE", 20, 20, 20),
    reg("c3", "ARROW", 55, 45, 65),
    "RUN id=a1 track=CANYON entry=160 angle=70 combo=5 clean=1",
    "RUN id=b2 track=CANYON entry=160 angle=70 combo=5 clean=0",
    "RUN id=c3 track=COAST entry=80 angle=40 combo=2 clean=1",
    "FILTER car=KITE",
    "FILTER min_score=1000",
    "FILTER car=ARROW min_score=999999",
    "EXIT",
]
add("07_func_filter", "functional", lines,
    "car, minimum-score and impossible filter predicates")

lines = [
    "REGISTER id=tie_b car=SAME grip=60 power=60 style=60",
    "REGISTER id=tie_a car=SAME grip=60 power=60 style=60",
    "REGISTER id=tie_c car=SAME grip=60 power=60 style=60",
    "RUN id=tie_c track=COAST entry=100 angle=30 combo=2 clean=1",
    "RUN id=tie_a track=COAST entry=100 angle=30 combo=2 clean=1",
    "RUN id=tie_b track=COAST entry=100 angle=30 combo=2 clean=1",
    "LEADERBOARD n=2",
    "LEADERBOARD",
    "EXIT",
]
add("08_func_leaderboard_ties", "functional", lines,
    "descending score and ascending identifier tie-breaks")

lines = [reg("m1", "ONE", 20, 30, 40), reg("m2", "TWO", 25, 35, 45),
         reg("m3", "THREE", 30, 40, 50)]
for index, ident in enumerate(("m1", "m2", "m3"), 1):
    lines.append("RUN id=%s track=HARBOR entry=%d angle=%d combo=%d clean=1" %
                 (ident, 60 + index * 10, 20 + index * 5, index))
lines.extend(["LEADERBOARD", "STATS", "EXIT"])
add("09_func_stats", "functional", lines,
    "odd population mean, median, p90 and maximum rollup")

lines = [
    reg("x1", "ALPHA", 10, 20, 30), reg("x2", "BETA", 80, 70, 60),
    "RUN id=x1 track=NIGHT entry=10 angle=5 combo=0 clean=0",
    "FILTER min_score=0", "RUN id=x2 track=CANYON entry=200 angle=90 combo=10 clean=1",
    "TUNE id=x1 grip=90 power=90 style=90",
    "RUN id=x1 track=CANYON entry=200 angle=90 combo=10 clean=1",
    "UNDO", "LEADERBOARD n=3", "STATS", "EXIT",
]
add("10_func_cross_state", "functional", lines,
    "query visibility and cross-command state after undo")

add("11_edge_empty", "boundary", [
    "", "   ", "STATS", "", "FILTER", "LEADERBOARD n=1", "UNDO", "", "EXIT", "",
], "empty registry queries, blank lines and empty undo")

lines = [
    reg("lo", "ZERO", 0, 0, 0), reg("hi", "MAX", 100, 100, 100),
    "RUN id=lo track=COAST entry=10 angle=5 combo=0 clean=0",
    "RUN id=hi track=CANYON entry=200 angle=90 combo=10 clean=1",
    "RUN id=lo track=NIGHT entry=10 angle=5 combo=0 clean=1",
    "FILTER min_score=0", "FILTER min_score=1", "LEADERBOARD n=2", "STATS", "EXIT",
]
add("12_edge_thresholds", "boundary", lines,
    "attribute, entry, angle, combo and score threshold sweeps")

lines = [
    "REGISTER id=neg car=BAD grip=-1 power=50 style=50",
    "RUN id=neg track=COAST entry=-1 angle=30 combo=1 clean=1",
    reg("zero", "ZED", 0, 0, 0),
    "RUN id=zero track=COAST entry=10 angle=5 combo=0 clean=0",
    "RUN id=zero track=NIGHT entry=200 angle=90 combo=10 clean=1",
    "FILTER min_score=-5", "STATS", "EXIT",
]
add("13_edge_zero_neg_extremes", "boundary", lines,
    "negative rejection followed by zero and extreme valid values")

lines = [
    reg("solo", "SOLO", 33, 44, 55),
    "RUN id=solo track=HARBOR entry=77 angle=33 combo=3 clean=1",
    "RUN id=solo track=COAST entry=77 angle=33 combo=3 clean=0",
    "RUN id=solo track=HARBOR entry=77 angle=33 combo=3 clean=1",
    "LEADERBOARD n=1", "FILTER min_score=999999999", "STATS", "EXIT",
]
add("14_edge_single_and_ties", "boundary", lines,
    "single-driver repeated best and impossible score guard")

add("15_cf_early_exits", "control_flow", [
    "REGISTER id=exitcar car=STOP grip=1 power=2 style=3",
    "RUN id=exitcar track=COAST entry=50 angle=20 combo=1 clean=1",
    "EXIT",
    "RUN id=exitcar track=COAST entry=200 angle=90 combo=10 clean=1",
    "LEADERBOARD n=9",
], "EXIT short-circuits the remaining invalid commands")

lines = ["STATS", "", "register id=lower car=QUIET grip=40 power=40 style=40",
         "", "run id=lower track=harbor entry=90 angle=20 combo=1 clean=1",
         "filter car=quiet", "", "leaderboard n=1", "QUIT", "BAD trailing"]
add("16_cf_loop_continue_break", "control_flow", lines,
    "blank-line continue, lowercase routing and QUIT break")

lines = [
    "REGISTER id=bad car=X grip=10 power=20",
    "REGISTER id=bad car=X grip=10 power=20 style=30 extra=1",
    "REGISTER id=bad bad car=X grip=10 power=20 style=30",
    "REGISTER id=bad car=X grip=ten power=20 style=30",
    "REGISTER id=bad car=X grip=10 power=20 style=30",
    "TUNE id=missing grip=1 power=2 style=3",
    "FILTER unknown=1",
    "RUN id=bad track=SPACE entry=100 angle=30 combo=1 clean=1",
    "RUN id=bad track=COAST entry=100 angle=30 combo=1",
    "LEADERBOARD n=0",
    "LEADERBOARD n=99",
    "EXIT",
]
add("17_err_syntax_args", "error_handling", lines,
    "missing, duplicate, unknown and untyped fields followed by errors")

lines = [
    "TUNE id=ghost grip=10 power=10 style=10",
    "RUN id=ghost track=COAST entry=100 angle=30 combo=1 clean=1",
    reg("live", "LIVE", 30, 40, 50),
    "REGISTER id=live car=COPY grip=1 power=2 style=3",
    "RUN id=live track=VOID entry=100 angle=30 combo=1 clean=1",
    "RUN id=live track=COAST entry=100 angle=30 combo=1 clean=2",
    "RUN id=live track=COAST entry=100 angle=30 combo=1 clean=1",
    "RUN id=live track=NIGHT entry=200 angle=90 combo=10 clean=1",
    "FILTER", "LEADERBOARD", "STATS", "EXIT",
]
add("18_err_domain_recovery", "error_handling", lines,
    "not-found, duplicate and domain errors followed by valid recovery")

# Scale workload: 18 registrations plus 600 mixed successful operations.
stress = []
active = []
for i in range(18):
    ident = "s%02d" % i
    active.append(ident)
    stress.append(reg(ident, "CAR%02d" % (i % 6), RNG.randint(10, 100),
                      RNG.randint(10, 100), RNG.randint(10, 100)))
tracks = ("COAST", "HARBOR", "CANYON", "NIGHT")
for _ in range(600):
    ident = RNG.choice(active)
    action = RNG.randrange(6)
    if action <= 2:
        stress.append("RUN id=%s track=%s entry=%d angle=%d combo=%d clean=%d" % (
            ident, RNG.choice(tracks), RNG.randint(10, 200), RNG.randint(5, 90),
            RNG.randint(0, 10), RNG.randint(0, 1)))
    elif action == 3:
        stress.append("TUNE id=%s grip=%d power=%d style=%d" % (
            ident, RNG.randint(0, 100), RNG.randint(0, 100), RNG.randint(0, 100)))
    elif action == 4:
        stress.append("FILTER min_score=%d" % RNG.randint(0, 6000))
    else:
        stress.append(RNG.choice(["LEADERBOARD n=7", "STATS", "LEADERBOARD n=64"]))
stress.extend(["STATS", "EXIT"])
add("19_stress_scale", "stress", stress,
    "618 deterministic mixed successful commands", timeout=5000)

# Adversarial churn: repeated journal growth, replay and failed lookups.
churn = [reg("base%02d" % i, "CHURN%d" % (i % 3), 40 + i, 50 + i, 60 + i)
         for i in range(6)]
for cycle in range(24):
    ident = "c%02d" % cycle
    churn.extend([
        reg(ident, "C%02d" % (cycle % 5), 30 + cycle, 40 + cycle, 50 + cycle),
        "TUNE id=%s grip=%d power=%d style=%d" %
        (ident, 60 + cycle, 55 + cycle, 70 + cycle),
        "RUN id=%s track=%s entry=%d angle=%d combo=%d clean=%d" % (
            ident, tracks[cycle % 4], 80 + cycle, 20 + cycle, cycle % 11, cycle % 2),
        "UNDO", "UNDO", "UNDO",
        "LEADERBOARD n=%d" % (1 + cycle % 6),
        "FILTER min_score=%d" % (cycle * 25),
        "RUN id=%s track=COAST entry=150 angle=45 combo=3 clean=1" % ident,
        "STATS",
    ])
churn.extend(["UNDO", "UNDO", "STATS", "EXIT"])
add("20_stress_adversarial_churn", "stress", churn,
    "interleaved create/tune/run/undo/query churn cycles", timeout=4000)

add("21_func_register_undo_replay", "functional", [
    "REGISTER id=again car=REPLAY grip=20 power=30 style=40",
    "RUN id=again track=CANYON entry=140 angle=50 combo=4 clean=1",
    "UNDO", "UNDO", "FILTER", "REGISTER id=again car=REPLAY grip=20 power=30 style=40",
    "RUN id=again track=NIGHT entry=140 angle=50 combo=4 clean=0",
    "LEADERBOARD n=1", "STATS", "EXIT",
], "undo registration then re-register and run with clean replay state")

lines = [
    "REGISTER id=n1 car=N1 grip=60 power=50 style=40",
    "RUN id=n1 track=HARBOR entry=110 angle=35 combo=2 clean=1",
    "LEADERBOARD n=1", "LEADERBOARD n=2", "LEADERBOARD n=64",
    "FILTER min_score=0", "STATS", "EXIT",
]
add("22_boundary_limits", "boundary", lines,
    "leaderboard limits and minimum filter bound behavior")

manifest = {
    "schema_version": "2.0",
    "task_id": "p074_turbo_drift_extreme",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST_CASES,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(MANIFEST_CASES))
