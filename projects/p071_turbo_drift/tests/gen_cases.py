#!/usr/bin/env python3
"""Generate 20 deterministic semantic-preservation cases."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(2026)
CASES.mkdir(parents=True, exist_ok=True)
MANIFEST = []


def add(cid, tag, text, description):
    if not text.endswith("\n"):
        text += "\n"
    (CASES / (cid + ".in")).write_text(text, encoding="utf-8")
    MANIFEST.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 3000 if tag == "stress" else 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", """INIT 120 50
CAR comet 250 70
SELECT comet
DRIFT 80 30 2
STATS
QUIT
""", "Initialize, add/select a car, drift and report stats.")

add("02_smoke_workflow", "smoke", """INIT 200 55
CAR apex 220 75
CAR comet 160 65
CAR nova 300 90
SELECT apex
DRIFT 70 40 3
SELECT comet
DRIFT 110 55 2
QUERY 1 9
STATS
UNDO 1
STATS
QUIT
""", "Multi-car workflow with query, ranking and rollback.")

add("03_func_cars", "functional", """INIT 300 60
CAR alpha 200 60
CAR beta 180 55
CAR alpha 260 80
SELECT alpha
CAR beta
CAR alpha
STATS
QUIT
""", "Create, update and delete cars, including active-car guard.")

add("04_func_select_drift", "functional", """INIT 500 42
CAR red 240 72
CAR blue 210 68
SELECT red
DRIFT 90 35 4
SELECT blue
DRIFT 130 50 3
SELECT red
DRIFT 60 25 2
QUERY 1 3
STATS
QUIT
""", "Selection changes and consecutive scored drifts.")

add("05_func_query_filter", "functional", """INIT 800 50
CAR zed 300 80
SELECT zed
DRIFT 80 30 2
DRIFT 120 45 3
DRIFT 160 60 2
QUERY 2 3
QUERY 1 1
QUERY 9 12
QUERY 0 0
STATS
QUIT
""", "Inclusive range scans with populated and empty windows.")

add("06_func_undo_rollback", "functional", """INIT 900 48
CAR one 200 70
CAR two 260 75
SELECT one
DRIFT 70 20 3
DRIFT 100 40 4
SELECT two
DRIFT 150 60 3
UNDO 1
UNDO 2
STATS
DRIFT 90 35 2
UNDO 2
QUERY 0 10
STATS
QUIT
""", "Nested undo snapshots restore score, position, combo, tire and car bests.")

add("07_func_stats_rank", "functional", """INIT 600 70
CAR d 100 40
CAR c 150 50
CAR b 150 50
CAR a 100 40
CAR longname99 260 88
SELECT longname99
DRIFT 140 75 4
UNDO 1
SELECT a
DRIFT 20 10 1
STATS
QUERY 1 1
QUIT
""", "Median, mean, top-three ranking and lexicographic ties.")

add("08_func_update_delete", "functional", """INIT 700 65
CAR x1 100 30
CAR x2 100 30
CAR x3 100 30
SELECT x2
CAR x1 400 95
CAR x2 450 99
DRIFT 90 30 2
CAR x1
SELECT x1
QUIT
""", "Updates preserve car history while removal and selection interact.")

add("09_func_track_end", "functional", """INIT 20 50
CAR sprint 300 100
SELECT sprint
DRIFT 30 30 5
DRIFT 30 30 5
DRIFT 30 30 5
UNDO 1
DRIFT 30 30 5
STATS
QUIT
""", "Exact finish bonus, out-of-track rejection and rollback recovery.")

add("10_func_combo_tire", "functional", """INIT 1000 50
CAR warm 300 90
SELECT warm
DRIFT 300 90 4
DRIFT 300 90 4
DRIFT 300 90 4
DRIFT 300 90 4
DRIFT 300 90 4
DRIFT 300 90 4
DRIFT 300 90 4
DRIFT 300 90 4
STATS
QUERY 1 20
QUIT
""", "Combo growth, tire-wear penalty and event aggregation.")

add("11_edge_empty", "boundary", "   \n\n\t\n", "Whitespace-only input reaches EOF with no output.")

add("12_edge_thresholds", "boundary", """INIT 310 100
CAR abcdefgh 1000 100
SELECT abcdefgh
DRIFT 300 90 20
DRIFT 300 90 20
UNDO 1
DRIFT 1 1 1
INIT 10 1
SELECT abcdefgh
DRIFT 19 90 20
QUERY 0 1
QUIT
""", "Domain endpoints, exact movement fit and one-over limits.")

add("13_edge_zero_neg_extremes", "boundary", """INIT -10 0
CAR -bad 300 80
SELECT ghost
SELECT a
INIT 10000 100
CAR a 1 1
SELECT a
DRIFT 0 0 0
DRIFT -5 30 2
DRIFT 300 90 20
QUERY -1 100
UNDO 0
UNDO 100
STATS
QUIT
""", "Zero, negative and oversized values followed by valid recovery.")

add("14_edge_single_and_ties", "boundary", """INIT 50 50
CAR solo 500 50
STATS
QUERY 0 0
UNDO 1
SELECT solo
DRIFT 50 50 1
UNDO 1
STATS
CAR solo2 500 50
STATS
QUIT
""", "One-car zero state and zero-score ranking ties.")

add("15_cf_early_exits", "control_flow", """SELECT missing
DRIFT 10 10 1
STATS
CAR early 100 50
INIT 100 50
CAR early 100 50
SELECT early
BADCMD 1 2
DRIFT 10 10 1
QUIT extra
STATS
QUIT
""", "Guard clauses, early exits and invalid QUIT arity.")

add("16_cf_loop_continue_break", "control_flow", """INIT 1200 55
CAR a 120 40
CAR b 180 60
CAR c 220 70
SELECT a
DRIFT 60 20 2
SELECT b
DRIFT 90 40 3
SELECT c
DRIFT 120 60 4
QUERY 1 2
QUERY 2 3
QUERY 3 3
QUERY 0 99
UNDO 1
QUERY 1 99
SELECT a
DRIFT 30 10 1
STATS
QUIT
""", "Filter loops, skipped ranges and alternating branches.")

add("17_err_syntax_args", "error_handling", """INIT 100 50 extra
CAR
CAR bad-id 100 50
CAR ok 12x 50
SELECT
DRIFT 1 2
DRIFT 1 2 3 4
QUERY 1
QUERY 1 x
UNDO
NOPE
INIT 100 50
CAR ok 100 50
SELECT ok
DRIFT 20 20 1
STATS
QUIT
""", "Syntax, arity, identifier and parser failures with recovery.")

add("18_err_domain_recovery", "error_handling", """INIT 9 101
INIT 100 50
CAR active 300 80
CAR idle 200 60
SELECT active
CAR active
DRIFT 400 91 21
DRIFT 300 20 20
UNDO 99
QUERY 8 2
QUERY x 2
SELECT idle
UNDO 1
STATS
QUIT
""", "Domain bounds, active deletion, track overflow, undo and range recovery.")

# Stress case 19: twelve controlled cycles of mixed valid traffic.
lines = []
for cycle in range(12):
    lines.append("INIT 10000 60")
    for ci in range(4):
        lines.append("CAR c%d%d %d %d" % (cycle, ci, 120 + 30 * ci, 40 + 10 * ci))
    active = "c%d%d" % (cycle, RNG.randrange(4))
    lines.append("SELECT " + active)
    for _ in range(35):
        op = RNG.randrange(100)
        if op < 58:
            lines.append("DRIFT %d %d %d" % (RNG.randint(10, 220), RNG.randint(5, 85), RNG.randint(1, 8)))
        elif op < 70:
            lines.append("UNDO " + str(RNG.randint(1, 4)))
        elif op < 84:
            lo = RNG.randint(0, 30)
            lines.append("QUERY %d %d" % (lo, lo + RNG.randint(0, 8)))
        elif op < 92:
            lines.append("STATS")
        else:
            nxt = RNG.randrange(4)
            lines.append("SELECT c%d%d" % (cycle, nxt))
lines.append("STATS")
lines.append("QUIT")
add("19_stress_scale", "stress", "\n".join(lines) + "\n",
    "600+ deterministic mixed commands over repeated race cycles.")

# Stress case 20: adversarial churn and recovery traffic.
lines = []
seq = 0
for block in range(8):
    lines.append("INIT %d %d" % (1000 + block * 500, 35 + block * 5))
    ids = ["r%02d" % i for i in range(6)]
    for cid in ids:
        lines.append("CAR %s %d %d" % (cid, 100 + int(cid[1:]) * 40, 35 + int(cid[1:]) * 7))
    lines.append("SELECT " + ids[block % 6])
    for _ in range(78):
        op = RNG.randrange(100)
        if op < 42:
            lines.append("DRIFT %d %d %d" % (RNG.randint(5, 280), RNG.randint(1, 90), RNG.randint(1, 12)))
        elif op < 58:
            lines.append("UNDO " + str(RNG.randint(1, 6)))
        elif op < 70:
            cid = ids[RNG.randrange(6)]
            lines.append("SELECT " + cid)
        elif op < 78:
            cid = ids[RNG.randrange(6)]
            lines.append("CAR " + cid)
        elif op < 86:
            cid = ids[RNG.randrange(6)]
            lines.append("CAR %s %d %d" % (cid, RNG.randint(1, 1000), RNG.randint(1, 100)))
        elif op < 94:
            lo = RNG.randint(0, 50)
            lines.append("QUERY %d %d" % (lo, lo + RNG.randint(0, 15)))
        else:
            lines.append("STATS")
lines.append("INIT 200 50")
lines.append("STATS")
lines.append("QUIT")
add("20_stress_adversarial_churn", "stress", "\n".join(lines) + "\n",
    "Interleaved add/update/delete/select/drift/undo/query churn.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p071_turbo_drift",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("wrote %d cases" % len(MANIFEST))
