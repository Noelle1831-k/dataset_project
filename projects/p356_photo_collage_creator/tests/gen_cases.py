#!/usr/bin/env python3
"""Generate deterministic semantic-preservation cases and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES_DIR = ROOT / "tests" / "cases"
MANIFEST_PATH = ROOT / "tests" / "manifest.json"
TASK_ID = "p356_photo_collage_creator"


def make_lines(text):
    return text.strip("\n") + "\n" if text.strip("\n") else ""


def case_01():
    return make_lines("""
RESET 800 600 15790320
PLACE 1 0 0 300 200 0 5
PLACE 2 310 0 300 200 0 5
SHOW 1
TOP 2
STATS
QUIT
""")


def case_02():
    return make_lines("""
RESET 1000 700 0
PLACE 7 10 20 200 100 0 0
SHOW 7
PLACE 7 50 60 240 120 90 4
SHOW 7
REMOVE 7
SHOW 7
UNDO
SHOW 7
STATS
""")


def case_03():
    return make_lines("""
RESET 500 400 1193046
PLACE 3 10 10 100 50 0 0
PLACE 1 20 30 80 40 90 2
PLACE 3 15 15 110 60 0 3
SHOW 3
SHOW ALL
TOP 10
STATS
""")


def case_04():
    return make_lines("""
RESET 900 900 16777215
PLACE 2 0 0 100 300 0 0
SHOW 2
PLACE 2 0 0 100 300 90 0
SHOW 2
PLACE 2 0 0 100 300 180 7
SHOW 2
PLACE 2 500 500 100 300 270 0
SHOW 2
TOP 5
""")


def case_05():
    return make_lines("""
RESET 600 500 255
PLACE 5 0 0 50 50 0 0
PLACE 6 100 0 50 50 0 0
PLACE 7 200 0 50 50 0 0
REMOVE 6
SHOW ALL
UNDO
SHOW ALL
REMOVE 5
UNDO
UNDO
TOP 10
""")


def case_06():
    return make_lines("""
RESET 700 500 42
PLACE 1 0 0 40 30 0 0
PLACE 1 10 10 60 50 90 1
PLACE 2 200 0 80 80 0 0
REMOVE 1
UNDO
UNDO
SHOW ALL
UNDO
SHOW ALL
UNDO
SHOW ALL
UNDO
STATS
""")


def case_07():
    return make_lines("""
RESET 500 300 0
PLACE 100 0 0 10 10 0 0
PLACE 101 50 0 20 20 0 0
PLACE 102 100 0 10 20 0 2
PLACE 103 200 0 10 10 90 0
SHOW ALL 0
SHOW ALL 100
SHOW ALL 101
SHOW ALL 337
TOP 10 0
TOP 2 336
""")


def case_08():
    return make_lines("""
RESET 500 300 123456
PLACE 9 0 0 10 20 0 0
PLACE 3 30 0 20 10 0 0
PLACE 7 70 0 20 20 0 0
PLACE 1 110 0 100 2 0 0
TOP 10
TOP 2
TOP 3 201
TOP 0
""")


def case_09():
    return make_lines("""
RESET 600 500 0
PLACE 4 10 10 40 20 0 1
SHOW 4
PLACE 4 10 10 40 20 90 3
SHOW 4
PLACE 4 10 10 40 20 180 0
SHOW 4
PLACE 4 10 10 40 20 270 1
SHOW 4
TOP 4
STATS
""")


def case_10():
    return make_lines("""
RESET 100 100 0
PLACE 1 0 0 10 10 0 1
PLACE 2 6 6 20 20 0 0
PLACE 3 24 24 10 10 0 0
STATS
TOP 3
SHOW ALL
""")


def case_11():
    return "\n   \n\t\n\n"


def case_12():
    return make_lines("""
RESET 300 200 0
PLACE 1 0 0 10 10 0 0
PLACE 2 20 0 10 10 0 1
PLACE 3 40 0 10 10 0 2
SHOW ALL 100
SHOW ALL 101
TOP 1 144
TOP 2 144
TOP 3 196
TOP 4 197
""")


def case_13():
    return make_lines("""
RESET +300 200 +0
PLACE 1 +0 +0 10 10 0 0
PLACE 2 -1 0 10 10 0 0
PLACE 3 290 0 20 10 0 0
PLACE 4 0 0 20000 20000 0 0
PLACE 6 0 0 10 10 0 64
SHOW ALL
TOP 256
STATS
TOP 257
""")


def case_14():
    return make_lines("""
RESET 200 200 99
PLACE 44 1 2 3 4 270 5
SHOW 44
TOP 256
STATS
PLACE 45 10 10 20 20 0 0
PLACE 46 30 10 20 20 0 0
TOP 2
STATS
""".replace('PLACE 46 30 10 20 20 0 0\nTOP 2', 'PLACE 46 5 35 20 20 0 0\nTOP 2'))


def case_15():
    return make_lines("""
SHOW ALL
TOP 3
STATS
UNDO
PLACE 1 0 0 10 10 0 0
BOGUS 1
RESET 200 200 0
SHOW 9
TOP 1
QUIT extra
REPEAT
""")


def case_16():
    return make_lines("""
RESET 400 300 0
PLACE 1 0 0 50 50 0 0
PLACE 2 60 0 100 100 0 0
REMOVE 1
REMOVE 1
UNDO
UNDO
UNDO
PLACE 1 0 0 50 50 0 0
UNDO
SHOW ALL
PLACE 3 -1 0 10 10 0 0
SHOW ALL
""")


def case_17():
    return make_lines("""
RESET 500 400 7
PLACE 1 0 0 30 30 0 0
PLACE 2 50 0 60 40 0 0
SHOW ALL
REMOVE 1
SHOW 1
UNDO
SHOW 1
PLACE 2 50 0 60 40 90 3
TOP 2
REMOVE 2
UNDO
UNDO
STATS
""")


def case_18():
    return make_lines("""
RESET 100
RESET 100 100 nope
RESET 100 100 0
PLACE
PLACE 1 0 0 10 10 0
PLACE a 0 0 10 10 0 0
SHOW
SHOW ALL extra extra
TOP
TOP x
STATS extra
UNDO extra
SHOW x
STATS
""")


def case_19():
    return make_lines("""
RESET 600 400 0
PLACE 0 0 0 10 10 0 0
PLACE 1000000 0 0 10 10 0 0
PLACE 1 -1 0 10 10 0 0
PLACE 1 0 0 0 10 0 0
PLACE 1 0 0 10 10 45 0
PLACE 1 0 0 10 10 0 65
PLACE 1 0 0 10 10 0 0
TOP 257
SHOW ALL 1000000001
PLACE 1 550 0 60 10 0 0
PLACE 1 10 10 60 40 0 2
SHOW 1
TOP 1
STATS
RESET 0 100 0
SHOW 1
""")


def case_20():
    rng = random.Random(2026)
    lines = ["RESET 800 600 123456"]
    for step in range(640):
        pick = rng.randrange(100)
        tile_id = rng.randrange(1, 51)
        if pick < 54:
            x = rng.randrange(0, 501)
            y = rng.randrange(0, 401)
            width = rng.randrange(10, 141)
            height = rng.randrange(10, 101)
            rotation = rng.choice([0, 90, 180, 270])
            border = rng.randrange(0, 5)
            lines.append("PLACE {} {} {} {} {} {} {}".format(
                tile_id, x, y, width, height, rotation, border))
        elif pick < 69:
            lines.append("REMOVE {}".format(rng.randrange(1, 51)))
        elif pick < 80:
            lines.append("UNDO")
        elif pick < 90:
            if step % 6 == 0:
                lines.append("SHOW ALL 0")
            else:
                lines.append("SHOW {}".format(tile_id))
        elif pick < 97:
            lines.append("TOP 5")
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def case_21():
    rng = random.Random(2026)
    lines = ["RESET 900 700 654321"]
    for step in range(560):
        pick = rng.randrange(100)
        tile_id = rng.randrange(1, 13)
        if pick < 42:
            x = rng.randrange(0, 650)
            y = rng.randrange(0, 500)
            width = rng.randrange(12, 121)
            height = rng.randrange(12, 121)
            rotation = rng.choice([0, 90, 180, 270])
            border = rng.randrange(0, 6)
            lines.append("PLACE {} {} {} {} {} {} {}".format(
                tile_id, x, y, width, height, rotation, border))
        elif pick < 62:
            lines.append("REMOVE {}".format(rng.randrange(1, 16)))
        elif pick < 76:
            lines.append("UNDO")
        elif pick < 87:
            lines.append("SHOW {}".format(tile_id))
        elif pick < 94:
            lines.append("TOP 4")
        elif pick < 98:
            lines.append("SHOW ALL 0")
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


CASES = [
    ("01_smoke_basic", "smoke", case_01, "Canvas setup, two tiles, lookup, ranking."),
    ("02_smoke_workflow", "smoke", case_02, "Create/update/remove/undo with rotation."),
    ("03_func_place_show", "functional", case_03, "Upsert ordering and all listing."),
    ("04_func_update_geometry", "functional", case_04, "Rotation and border updates."),
    ("05_func_remove_undo", "functional", case_05, "Removal and inverse restore."),
    ("06_func_replay_undo_chain", "functional", case_06, "Nested snapshots replay correctly."),
    ("07_func_filtering", "functional", case_07, "Inclusive area filters and ranking filters."),
    ("08_func_ranking_ties", "functional", case_08, "Area ties broken by ascending ID."),
    ("09_func_rotation_border", "functional", case_09, "Effective footprint under rotations."),
    ("10_func_stats_overlap", "functional", case_10, "Pairwise overlap and aggregates."),
    ("11_edge_empty", "boundary", case_11, "Whitespace-only input reaches clean EOF."),
    ("12_edge_thresholds", "boundary", case_12, "Equality at filter and rank thresholds."),
    ("13_edge_zero_neg_extremes", "boundary", case_13, "Signed zeros, negatives, capacity limits."),
    ("14_edge_single_and_ties", "boundary", case_14, "Single tile and equal-area candidates."),
    ("15_cf_early_exits", "control_flow", case_15, "Guard order before reset and QUIT variants."),
    ("16_cf_guard_recovery", "control_flow", case_16, "Repeated remove, undo drain, bad place."),
    ("17_cf_alternating_state", "control_flow", case_17, "Alternating mutations and snapshots."),
    ("18_err_syntax_args", "error_handling", case_18, "Malformed arity/types then recovery."),
    ("19_err_domain_recovery", "error_handling", case_19, "Domain, bounds, capacity, then recovery."),
    ("20_stress_scale", "stress", case_20, "640 deterministic mixed operations."),
    ("21_stress_adversarial_churn", "stress", case_21, "560 churn operations with undo/search."),
]


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    entries = []
    for name, tag, builder, description in CASES:
        input_text = builder()
        input_path = CASES_DIR / (name + ".in")
        input_path.write_text(input_text, encoding="utf-8")
        entries.append({
            "id": name,
            "tag": tag,
            "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    MANIFEST_PATH.parent.mkdir(parents=True, exist_ok=True)
    MANIFEST_PATH.write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(entries)))


if __name__ == "__main__":
    main()
