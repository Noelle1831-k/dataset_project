#!/usr/bin/env python3
"""Generate deterministic semantic-preservation cases for Traffic Assistant."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
TASK_ID = "p123_traffic_assistant"


def compact(text):
    return text.strip("\n") + "\n"


def stress_scale():
    rng = random.Random(2026)
    active = []
    lines = []
    for step in range(600):
        choice = step % 10
        if choice <= 2:
            if len(active) < 28:
                left = "N" + str(rng.randrange(10))
                right = "N" + str(rng.randrange(10))
                while right == left:
                    right = "N" + str(rng.randrange(10))
                road_id = "R" + str(step).zfill(3)
                lines.append("ROAD %s %s %s %d %d" % (
                    road_id, left, right, rng.randrange(1, 5000), rng.randrange(0, 10001)))
                active.append(road_id)
            else:
                road_id = active[rng.randrange(len(active))]
                lines.append("FLOW %s %d" % (road_id, rng.randrange(0, 100001)))
        elif choice == 3:
            if active:
                road_id = active[rng.randrange(len(active))]
                lines.append("FLOW %s %d" % (road_id, rng.randrange(0, 100001)))
            else:
                lines.append("STATS")
        elif choice == 4:
            if active:
                road_id = active[rng.randrange(len(active))]
                lines.append("ACCIDENT %s %d" % (road_id, rng.randrange(0, 6)))
            else:
                lines.append("TOP 5")
        elif choice == 5:
            if active:
                road_id = active[rng.randrange(len(active))]
                lines.append("QUALITY %s %d" % (road_id, rng.randrange(0, 10001)))
            else:
                lines.append("LIST")
        elif choice == 6:
            start = "N" + str(rng.randrange(10))
            finish = "N" + str(rng.randrange(10))
            mode = ["fast", "safe", "eco"][rng.randrange(3)]
            lines.append("ROUTE %s %s %s" % (start, finish, mode))
        elif choice == 7:
            lines.append("TOP %d" % rng.randrange(1, 8))
        elif choice == 8:
            node = "N" + str(rng.randrange(10))
            lines.append("LIST " + node)
        else:
            if active:
                road_id = active.pop(rng.randrange(len(active)))
                lines.append("DEL " + road_id)
            else:
                lines.append("UNDO")
    lines.append("STATS")
    return "\n".join(lines) + "\n"


def stress_churn():
    rng = random.Random(2026)
    active = []
    lines = []
    for step in range(650):
        choice = step % 8
        if choice == 0:
            if len(active) < 20:
                road_id = "C" + str(step).zfill(3)
                left = "P" + str(rng.randrange(8))
                right = "P" + str(rng.randrange(8))
                while right == left:
                    right = "P" + str(rng.randrange(8))
                lines.append("ROAD %s %s %s %d %d" % (
                    road_id, left, right, rng.randrange(10, 9000), rng.randrange(1000, 10001)))
                active.append(road_id)
            else:
                lines.append("TOP 6")
        elif choice == 1:
            if active:
                road_id = active[rng.randrange(len(active))]
                lines.append("FLOW %s %d" % (road_id, [0, 6999, 7000, 50000][rng.randrange(4)]))
            else:
                lines.append("STATS")
        elif choice == 2:
            if active:
                road_id = active[rng.randrange(len(active))]
                lines.append("ACCIDENT %s %d" % (road_id, [0, 1, 3, 5][rng.randrange(4)]))
            else:
                lines.append("LIST")
        elif choice == 3:
            if active:
                road_id = active[rng.randrange(len(active))]
                lines.append("QUALITY %s %d" % (road_id, [0, 5000, 9999, 10000][rng.randrange(4)]))
            else:
                lines.append("UNDO")
        elif choice == 4:
            start = "P" + str(rng.randrange(8))
            finish = "P" + str(rng.randrange(8))
            mode = ["fast", "safe", "eco"][rng.randrange(3)]
            lines.append("ROUTE %s %s %s" % (start, finish, mode))
        elif choice == 5:
            if active:
                road_id = active.pop(rng.randrange(len(active)))
                lines.append("DEL " + road_id)
            else:
                lines.append("TOP 3")
        elif choice == 6:
            lines.append("UNDO")
        else:
            lines.append("LIST")
    lines.append("STATS")
    return "\n".join(lines) + "\n"


CASES = [
    ("01_smoke_basic", "smoke", compact("""
ROAD R1 A B 1000 8000
ROAD R2 B C 2000 9000
LIST
ROUTE A C fast
STATS
QUIT
"""), "Two-road network listing, routing, and statistics."),
    ("02_smoke_workflow", "smoke", compact("""
ROAD R1 A B 1200 8500
ROAD R2 B C 1800 7000
FLOW R1 5000
ACCIDENT R2 2
ROUTE A C safe
TOP 2
UNDO
STATS
"""), "Traffic updates, safe route, ranking, and undo."),
    ("03_func_road_crud", "functional", compact("""
ROAD R1 A B 1000 8000
ROAD R2 B C 2000 9000
ROAD R3 C D 1500 7000
LIST
ROUTE A D fast
DEL R2
LIST
ROUTE A D fast
UNDO
ROUTE A D fast
DEL R1
DEL R3
LIST
"""), "Create/delete/restore roads and disconnected routing."),
    ("04_func_flow_quality", "functional", compact("""
ROAD R1 A B 100 10000
FLOW R1 5000
QUALITY R1 5000
ROUTE A B fast
TOP 1
ACCIDENT R1 2
ROUTE A B safe
STATS
UNDO
ROUTE A B safe
"""), "Flow and quality updates change cost and ranking."),
    ("05_func_accident_route_fast", "functional", compact("""
ROAD R1 A B 1000 9000
ROAD R2 B C 1000 9000
ROAD R3 A C 4000 10000
FLOW R1 9000
ACCIDENT R1 4
ROUTE A C fast
ROUTE A C safe
ROUTE A C eco
UNDO
ROUTE A C fast
"""), "Accident penalties and alternate two-edge path."),
    ("06_func_route_modes", "functional", compact("""
ROAD R1 A B 1000 10000
ROAD R2 B C 1000 10000
ROAD R3 A C 1800 0
ROUTE A C fast
ROUTE A C safe
ROUTE A C eco
FLOW R3 10000
ROUTE A C fast
"""), "Preference-dependent shortest paths."),
    ("07_func_ranking_ties", "functional", compact("""
ROAD R3 A B 100 10000
ROAD R1 A C 100 10000
ROAD R2 A D 100 10000
FLOW R1 5000
FLOW R2 5000
FLOW R3 5000
ACCIDENT R1 1
TOP 5
TOP 2
TOP 1
"""), "Equal-score ranking uses ascending ids."),
    ("08_func_list_filter", "functional", compact("""
ROAD Z A B 10 5000
ROAD A B C 20 6000
ROAD M C A 30 7000
ROAD B A D 40 8000
LIST
LIST B
LIST A
LIST Z
"""), "Global and incident filters with id ordering."),
    ("09_func_stats_aggregate", "functional", compact("""
ROAD R1 A B 10 9001
ROAD R2 B C 20 8002
ROAD R3 C D 30 7003
FLOW R1 6999
FLOW R2 7000
FLOW R3 100000
ACCIDENT R1 1
ACCIDENT R2 2
ACCIDENT R3 3
STATS
DEL R3
STATS
UNDO
STATS
TOP 4
"""), "Integer averages, congestion threshold, and busiest id."),
    ("10_func_undo_chain", "functional", compact("""
ROAD R1 A B 100 10000
FLOW R1 1000
ACCIDENT R1 1
QUALITY R1 5000
UNDO
UNDO
UNDO
UNDO
LIST
STATS
UNDO
TOP 3
"""), "Full inverse replay and empty undo response."),
    ("11_func_cross_state", "functional", compact("""
ROAD R1 A B 1000 8000
ROAD R2 B C 1000 9000
ROAD R3 A C 5000 10000
FLOW R1 8000
ROUTE A C fast
DEL R1
ROUTE A C fast
UNDO
ROUTE A C fast
QUALITY R2 1000
ROUTE A C eco
TOP 3
STATS
"""), "Cross-command state, deletion, restore, and rerouting."),
    ("12_edge_empty", "boundary", "\n   \n\t\n", "Whitespace-only input produces no output."),
    ("13_edge_thresholds", "boundary", compact("""
ROAD R0 A B 1 0
ROAD R1 B C 100000 10000
ROAD R2 C D 5000 5000
ROAD R3 D E 10 9999
FLOW R0 0
FLOW R1 100000
FLOW R2 7000
FLOW R3 6999
QUALITY R0 10000
ACCIDENT R0 5
TOP 5
STATS
ROUTE A C fast
"""), "Exact length, quality, and congestion boundaries."),
    ("14_edge_zero_neg_extremes", "boundary", compact("""
ROAD R0 A B 1 0
FLOW R0 -1
ACCIDENT R0 -2
QUALITY R0 10001
ROAD NEG A B 0 100
ROAD X A B -5 100
ROAD U A A 10 10
ROAD BIG A B 100001 50
FLOW R0 0
QUALITY R0 0
ACCIDENT R0 0
TOP 50
STATS
"""), "Zero values, negatives, and overflow guards recover."),
    ("15_edge_single_and_ties", "boundary", compact("""
ROAD ONLY A B 50 10000
LIST
LIST A
LIST GHOST
TOP 50
ROUTE A A safe
ROUTE A B eco
STATS
"""), "Single edge, self-route, unknown filter, and oversized top."),
    ("16_cf_early_exits", "control_flow", compact("""
ROAD R1 A B 100 10000
FLOW R1 4000
STATS
QUIT
DEL R1
STATS
"""), "QUIT stops processing immediately."),
    ("17_cf_loop_continue_break", "control_flow", compact("""
ROAD R1 A B 10 10000
ROAD R2 B C 20 9000
ROAD R3 C D 30 8000
ROAD R4 D A 40 7000
ROAD R5 A C 25 9500
FLOW R1 100
FLOW R2 200
ACCIDENT R3 1
QUALITY R4 6000
ROUTE A D fast
ROUTE A D safe
ROUTE A D eco
LIST C
TOP 3
UNDO
UNDO
ROUTE A D fast
STATS
"""), "Cyclic graph exercises relaxation loops and filtered scans."),
    ("18_err_syntax_args", "error_handling", compact("""
BOGUS
ROAD
ROAD R1 A
ROAD R1 A B x 100
ROAD R1 A B 100 x
ROAD R1 A B 100 10000 extra
ROAD bad!id A B 100 100
ROUTE A B race
ROUTE A B fast extra
TOP
TOP 0
TOP x
LIST A B
UNDO extra
ROAD R1 A B 100 10000
LIST
"""), "Bad arity, numeric tokens, ids, and modes then recovery."),
    ("19_err_domain_recovery", "error_handling", compact("""
ROAD R1 A B 100 8000
ROAD R1 A B 100 8000
ROAD R2 A A 10 10
FLOW R9 100
FLOW R1 100001
ACCIDENT R1 6
QUALITY R1 -1
UNDO
STATS
UNDO
ROAD R2 B C 200 9000
DEL R2
ROUTE B C fast
UNDO
ROUTE B C fast
STATS
"""), "Duplicate/self/range failures followed by undo recovery."),
    ("20_stress_scale", "stress", stress_scale(), "600 deterministic mixed commands at scale."),
    ("21_stress_adversarial_churn", "stress", stress_churn(), "650 interleaved mutations, deletes, and undos."),
]


def main():
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, text, description in CASES:
        in_name = case_id + ".in"
        (CASE_DIR / in_name).write_text(text, encoding="utf-8")
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(manifest["cases"]), "cases")


if __name__ == "__main__":
    main()
