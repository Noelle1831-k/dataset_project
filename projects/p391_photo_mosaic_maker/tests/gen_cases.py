"""Generate the deterministic semantic-preservation suite for mosaic maker."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"


def case_01():
    return """CANVAS 6 4
TILE sky 120 2 2 50
PLACE sky 1 1 100
STATS
RANK 2
QUIT
"""


def case_02():
    return """CANVAS 8 6 0
TILE a 200 3 2 80
TILE b 40 2 2 20
PLACE a 0 0 200
PLACE b 2 2 100
STATS
UNDO
STATS
RANK 3
"""


def case_03():
    return """CANVAS 10 7
TILE red 255 3 2 10
TILE blue 0 2 2 90
PLACE red 1 1 200
PLACE blue -1 4 150
STATS
RANK 3
TILE red 255 4 3 20
PLACE red -2 0 100
RANK 4
"""


def case_04():
    return """CANVAS 7 5 1
TILE c1 10 2 2 40
PLACE c1 0 0 200
TILE c2 200 1 1 40
PLACE c2 4 3 300
STATS
CANVAS 7 5 2
TILE d 255 2 2 40
PLACE d 1 1 100
STATS
CANVAS 6 4 0
TILE e 31 3 1 5
PLACE e 0 0 50
STATS
"""


def case_05():
    return """CANVAS 9 6
TILE t1 17 2 2 50
TILE t2 240 3 1 70
PLACE t1 0 0 200
PLACE t2 1 1 200
STATS
ERASE 0 0 2 2
STATS
RANK 2
ERASE 0 0 0 0
STATS
"""


def case_06():
    return """CANVAS 8 5
TILE a 88 2 2 30
PLACE a 0 0 200
PLACE a 2 1 100
STATS
UNDO
STATS
UNDO
STATS
UNDO
"""


def case_07():
    return """CANVAS 6 6
TILE a 12 2 2 20
TILE b 99 1 1 80
PLACE a 0 0 100
PLACE b 3 3 200
PLACE a 2 2 100
STATS
UNDO 2
STATS
UNDO 5
STATS
RANK 2
"""


def case_08():
    return """CANVAS 12 8
TILE a 50 2 2 30
TILE b 60 2 2 30
TILE c 70 2 2 40
PLACE c 0 0 100
PLACE a 4 0 100
PLACE b 8 0 100
RANK 3
PLACE c 0 2 100
RANK 2
RANK 9
"""


def case_09():
    return """CANVAS 9 9
TILE a 10 1 1 10
TILE b 20 1 1 50
PLACE a 1 1 100
PLACE b 2 1 100
RANK 3
TILE a 10 1 1 90
RANK 3
STATS
TILE a 33 2 2 90
PLACE a 4 4 200
RANK 3
"""


def case_10():
    return """CANVAS 10 8 2
TILE a 255 2 2 10
PLACE a 0 0 100
TILE a 128 3 3 80
PLACE a 2 2 200
ERASE 2 2 3 3
STATS
UNDO
STATS
RANK 4
"""


def case_11():
    return """CANVAS 8 8 1
TILE base 200 4 4 50
TILE detail 17 2 2 90
PLACE base 0 0 100
PLACE detail 1 1 200
PLACE base 2 2 100
STATS
RANK 4
UNDO 2
STATS
RANK 3
"""


def case_12():
    return "\n\n   \n# empty canvas protocol\nQUIT\n"


def case_13():
    return """CANVAS 6 6
TILE a 77 1 1 0
PLACE a 0 0 24
PLACE a 0 0 25
PLACE a 5 5 400
PLACE a 6 6 25
PLACE a -1 -1 100
RANK 1
STATS
ERASE 0 0 5 5
STATS
"""


def case_14():
    return """CANVAS 5 4 1
TILE z 0 2 2 0
TILE m 255 2 2 100
PLACE z -1 -1 200
PLACE m 3 2 200
STATS
ERASE 0 0 2 2
STATS
ERASE 0 0 0 0
STATS
RANK 2
"""


def case_15():
    return """CANVAS 1 1
TILE b 42 1 1 50
TILE a 42 1 1 50
PLACE b 0 0 100
STATS
TILE b 42 1 1 10
TILE a 42 1 1 50
RANK 2
UNDO
STATS
"""


def case_16():
    return """STATS
RANK 1
UNDO
CANVAS 0 5
CANVAS 4 3
TILE t 10 1 1 20
PLACE t 0 0 100
STATS
NOPE
PLACE t 0 0 100
CANVAS 4 3 9
STATS
"""


def case_17():
    return """CANVAS 7 5
TILE a 1 1 1 5
PLACE a -2 -2 400
PLACE a 3 3 400
STATS
ERASE 0 0 6 4
STATS
UNDO
ERASE 1 1 5 3
STATS
ERASE 0 0 6 4
STATS
"""


def case_18():
    return """CANVAS 9 4
TILE a 5 2 1 10
TILE b 6 2 1 10
PLACE a 0 0 100
PLACE a 4 0 100
PLACE a 8 0 100
PLACE b 1 1 200
STATS
ERASE 2 1 2 1
ERASE 3 1 4 1
ERASE 5 1 7 1
STATS
UNDO 2
STATS
RANK 2
"""


def case_19():
    return """CANVAS 5 5
TILE
TILE bad-id 10 1 1 0
TILE t 1.5 1 1 0
TILE t 300 1 1 0
PLACE
PLACE nope 1 1 100
PLACE t -501 0 100
PLACE t 0 0 401
ERASE 1 1 0 0
ERASE 1 1 4 4 extra
RANK
RANK 0
UNDO
STATS extra
TILE t 10 2 2 40
PLACE t 0 0 100
STATS
"""


def case_20():
    return """STATS
CANVAS 3 3
PLACE x 0 0 100
TILE ok 8 2 2 30
PLACE ok 0 0 100
ERASE 3 0 3 0
ERASE 0 0 0 0
PLACE ok 3 3 100
TILE ok 8 2 2 30
PLACE ok 1 1 100
UNDO 3
STATS
RANK 2
"""


def stress_scale():
    rng = random.Random(2026)
    width, height = 40, 30
    lines = ["CANVAS %d %d" % (width, height)]
    tiles = []
    for index in range(28):
        tid = "t%02d" % index
        color = rng.randrange(256)
        tw = rng.randint(1, 4)
        th = rng.randint(1, 4)
        focus = rng.randrange(101)
        tiles.append(tid)
        lines.append("TILE %s %d %d %d %d" % (tid, color, tw, th, focus))
    scales = [25, 50, 75, 100, 150, 200, 300, 400]
    for _ in range(600):
        roll = rng.random()
        if roll < 0.54:
            tid = rng.choice(tiles)
            x = rng.randint(-6, width + 3)
            y = rng.randint(-6, height + 3)
            lines.append("PLACE %s %d %d %d" % (tid, x, y, rng.choice(scales)))
        elif roll < 0.70:
            x1 = rng.randrange(width)
            x2 = rng.randint(x1, width - 1)
            y1 = rng.randrange(height)
            y2 = rng.randint(y1, height - 1)
            lines.append("ERASE %d %d %d %d" % (x1, y1, x2, y2))
        elif roll < 0.80:
            lines.append("UNDO %d" % rng.randint(1, 3))
        elif roll < 0.90:
            tid = rng.choice(tiles)
            color = rng.randrange(256)
            tw = rng.randint(1, 4)
            th = rng.randint(1, 4)
            focus = rng.randrange(101)
            lines.append("TILE %s %d %d %d %d" % (tid, color, tw, th, focus))
        elif roll < 0.97:
            lines.append("RANK %d" % rng.randint(1, 5))
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def stress_churn():
    rng = random.Random(2026 + 391)
    width, height = 20, 15
    lines = ["CANVAS %d %d 2" % (width, height)]
    tiles = []
    for index in range(16):
        tid = "m%02d" % index
        color = rng.randrange(256)
        tw = rng.randint(1, 3)
        th = rng.randint(1, 3)
        focus = rng.randrange(101)
        tiles.append(tid)
        lines.append("TILE %s %d %d %d %d" % (tid, color, tw, th, focus))
    for step in range(230):
        roll = rng.random()
        if roll < 0.45:
            tid = rng.choice(tiles)
            lines.append("PLACE %s %d %d %d" % (
                tid, rng.randint(-3, width), rng.randint(-3, height), rng.choice([50, 100, 200, 300])))
        elif roll < 0.60:
            tid = rng.choice(tiles)
            lines.append("TILE %s %d %d %d %d" % (
                tid, rng.randrange(256), rng.randint(1, 3), rng.randint(1, 3), rng.randrange(101)))
        elif roll < 0.74:
            x1 = rng.randrange(width)
            x2 = rng.randint(x1, width - 1)
            y1 = rng.randrange(height)
            y2 = rng.randint(y1, height - 1)
            lines.append("ERASE %d %d %d %d" % (x1, y1, x2, y2))
        elif roll < 0.86:
            lines.append("UNDO %d" % rng.randint(1, 4))
        elif roll < 0.95:
            lines.append("RANK %d" % rng.randint(1, 4))
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


CASES_DATA = [
    ("01_smoke_basic", "smoke", "Minimal canvas, tile placement, stats and ranking.", case_01),
    ("02_smoke_workflow", "smoke", "End-to-end place, stats, undo and rerank workflow.", case_02),
    ("03_func_canvas_tile_place", "functional", "Tile registration, scaling, negative clipping and update.", case_03),
    ("04_func_styles_effects", "functional", "Normal, invert and dim effects across canvas resets.", case_04),
    ("05_func_erase_query", "functional", "Rectangle erasure, stats transitions and ranking.", case_05),
    ("06_func_undo_basic", "functional", "Single-step undo and no-history recovery.", case_06),
    ("07_func_undo_batch", "functional", "Two-step and over-deep batch rollback.", case_07),
    ("08_func_ranking_ties", "functional", "Area ties broken by focus then identifier.", case_08),
    ("09_func_ranking_focus_update", "functional", "Focus update and tile resize without repainting old cells.", case_09),
    ("10_func_cross_state", "functional", "Cross-command tile update, erase, undo and rank.", case_10),
    ("11_func_complex_overlap", "functional", "Layered overlap, batch undo and partial ranking.", case_11),
    ("12_edge_empty", "boundary", "Whitespace-only stream with no output.", case_12),
    ("13_edge_thresholds", "boundary", "Scale and coordinate threshold sweep around clipping edges.", case_13),
    ("14_edge_zero_neg_extremes", "boundary", "Zero/255 colors, negative origins and zero-change erasure.", case_14),
    ("15_edge_single_ties", "boundary", "One-cell canvas with equal-area tile tie handling.", case_15),
    ("16_cf_early_exits", "control_flow", "Guard clauses, bad resets and valid recovery paths.", case_16),
    ("17_cf_loop_clipping", "control_flow", "Repeated clipped stamps and loop-driven erase scans.", case_17),
    ("18_cf_guarded_scans", "control_flow", "Alternating guarded placements, erases and rollback.", case_18),
    ("19_err_syntax_args", "error_handling", "Syntax, type, domain and arity errors followed by recovery.", case_19),
    ("20_err_domain_recovery", "error_handling", "Missing canvas, unknown tile and invalid rectangle recovery.", case_20),
    ("21_stress_scale", "stress", "Six hundred and thirty deterministic commands on a 40x30 canvas.", stress_scale),
    ("22_stress_adversarial_churn", "stress", "Interleaved placement, update, erase, undo and queries.", stress_churn),
]


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, description, factory in CASES_DATA:
        text = factory()
        input_name = case_id + ".in"
        output_name = case_id + ".out"
        (CASES / input_name).write_text(text, encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + input_name,
            "out_file": "cases/" + output_name,
            "expected_exit_code": 0,
            "timeout_ms": 3000 if tag == "stress" else 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p391_photo_mosaic_maker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
