"""Deterministic high-difficulty semantic-preservation case generator."""

import json
import random
from pathlib import Path

TASK_ID = "p240_doodle_designer"
ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
RNG = random.Random(2026)


def color():
    return "#%06X" % RNG.randrange(0, 1 << 24)


def draw_line(sid, lid, x1, y1, x2, y2, width, opacity, tint):
    return f"DRAW {sid} {lid} {x1} {y1} {x2} {y2} {width} {opacity} {tint}"


def stress_scale():
    lines = ["SETUP 800 600"]
    for layer_id in range(1, 9):
        lines.append(f"LAYER ADD {layer_id} layer{layer_id}")
    known = set()
    for step in range(560):
        choice = RNG.randrange(100)
        if choice < 48:
            sid = RNG.randrange(1, 221)
            lid = RNG.randrange(1, 9)
            x1 = RNG.randrange(0, 800)
            y1 = RNG.randrange(0, 600)
            x2 = RNG.randrange(0, 800)
            y2 = RNG.randrange(0, 600)
            lines.append(draw_line(sid, lid, x1, y1, x2, y2,
                                   RNG.randrange(1, 33), RNG.randrange(0, 10001), color()))
            known.add(sid)
        elif choice < 61 and known:
            sid = RNG.choice(sorted(known))
            lines.append(f"ERASE {sid}")
            known.discard(sid)
        elif choice < 70:
            lines.append("UNDO")
        elif choice < 80:
            lines.append(f"LAYER MOVE {RNG.randrange(1, 9)} {RNG.randrange(1, 9)}")
        elif choice < 88:
            lines.append(f"QUERY TOP {RNG.randrange(1, 13)}")
        elif choice < 94:
            lines.append("QUERY STATS")
        elif choice < 98:
            lines.append(f"QUERY HIST {RNG.randrange(1, 9)}")
        else:
            lines.append(f"QUERY GET {RNG.randrange(1, 30)}")
    lines.append("QUERY LIST")
    lines.append("QUIT")
    return lines


def stress_churn():
    lines = ["SETUP 320 240"]
    for layer_id in range(1, 6):
        lines.append(f"LAYER ADD {layer_id} churn{layer_id}")
    for step in range(680):
        choice = RNG.randrange(100)
        sid = RNG.randrange(1, 101)
        if choice < 42:
            lines.append(draw_line(sid, RNG.randrange(1, 6),
                                   RNG.randrange(0, 320), RNG.randrange(0, 240),
                                   RNG.randrange(0, 320), RNG.randrange(0, 240),
                                   RNG.randrange(1, 17), RNG.randrange(0, 10001), color()))
        elif choice < 58:
            lines.append(f"ERASE {sid}")
        elif choice < 78:
            lines.append("UNDO")
        elif choice < 84:
            lines.append(f"LAYER MOVE {RNG.randrange(1, 6)} {RNG.randrange(1, 6)}")
        elif choice < 92:
            lines.append(f"QUERY TOP {RNG.randrange(1, 8)}")
        elif choice < 97:
            lines.append("QUERY STATS")
        else:
            lines.append(f"QUERY LAYER {RNG.randrange(1, 6)}")
    lines.append("QUERY STATS")
    lines.append("QUIT")
    return lines


def static_cases():
    return [
        ("01_smoke_basic", "smoke", "canvas, one layer, one stroke, get and stats", """
SETUP 100 80
LAYER ADD 1 base
DRAW 10 1 0 0 20 10 3 8000 #00AAFF
QUERY GET 10
QUERY STATS
QUIT
"""),
        ("02_smoke_workflow", "smoke", "two layers, ranking, undo, ordered list", """
SETUP 200 120
LAYER ADD 1 sketch
LAYER ADD 2 ink
DRAW 5 1 0 0 40 20 2 10000 #112233
DRAW 7 2 10 10 10 50 4 5000 #FF8800
QUERY TOP 5
UNDO
QUERY TOP 5
QUERY LIST
QUIT
"""),
        ("03_func_layers_order", "functional", "absolute layer moves and duplicate guards", """
SETUP 60 60
LAYER ADD 1 bottom
LAYER ADD 2 middle
LAYER ADD 3 top
LAYER MOVE 1 3
LAYER MOVE 3 1
LAYER MOVE 2 2
QUERY LIST
LAYER ADD 1 duplicate
LAYER MOVE 1 4
QUERY LIST
QUIT
"""),
        ("04_func_draw_upsert", "functional", "replace stroke in place including layer change", """
SETUP 120 90
LAYER ADD 1 low
LAYER ADD 2 high
DRAW 4 1 0 0 12 8 2 5000 #ABCDEF
QUERY GET 4
DRAW 4 2 10 10 110 80 5 2500 #123456
QUERY GET 4
QUERY LAYER 1
QUERY LAYER 2
UNDO
QUERY GET 4
QUIT
"""),
        ("05_func_erase_drop", "functional", "erase then drop a layer with many strokes", """
SETUP 50 50
LAYER ADD 1 keep
LAYER ADD 2 remove
DRAW 1 1 0 0 9 9 1 10000 #111111
DRAW 2 2 1 1 20 20 2 10000 #222222
DRAW 3 2 5 5 6 6 3 10000 #333333
ERASE 2
QUERY LIST
LAYER DROP 2
QUERY GET 3
QUERY LAYER 2
QUERY LIST
UNDO
QUERY LIST
QUIT
"""),
        ("06_func_undo_chain", "functional", "nested mutations restored newest first", """
SETUP 80 80
LAYER ADD 1 a
DRAW 1 1 0 0 1 1 1 10000 #010101
LAYER ADD 2 b
DRAW 2 2 2 2 7 7 4 7500 #020202
LAYER MOVE 1 2
UNDO
QUERY LIST
UNDO
QUERY LIST
UNDO
QUERY GET 1
UNDO
UNDO
UNDO
QUERY LIST
QUIT
"""),
        ("07_func_queries_views", "functional", "get, layer view, sorted list and unknown ids", """
SETUP 30 30
LAYER ADD 3 c
LAYER ADD 1 a
LAYER ADD 2 b
DRAW 9 3 0 1 0 4 2 10000 #AA0000
DRAW 2 3 3 3 8 8 1 5000 #00BB00
DRAW 5 1 7 0 7 7 6 10000 #0000CC
QUERY GET 5
QUERY LAYER 3
QUERY LAYER 1
QUERY GET 99
QUERY LAYER 99
QUERY LIST
QUIT
"""),
        ("08_func_ranking_ties", "functional", "ink descending with id tie break and top cutoff", """
SETUP 100 100
LAYER ADD 1 l
DRAW 8 1 0 0 9 9 2 5000 #008800
DRAW 3 1 0 0 9 9 2 5000 #000088
DRAW 12 1 0 0 4 4 5 10000 #880000
DRAW 1 1 0 0 4 4 5 10000 #000000
DRAW 6 1 0 0 1 1 1 0 #FFFFFF
QUERY TOP 2
QUERY TOP 10
QUERY TOP 1
QUERY STATS
QUIT
"""),
        ("09_func_stats_histogram", "functional", "lower median, floor mean and nonuniform buckets", """
SETUP 20 20
LAYER ADD 1 marks
DRAW 1 1 0 0 0 0 1 10000 #000001
DRAW 2 1 0 0 1 0 1 10000 #000002
DRAW 3 1 0 0 2 0 1 10000 #000003
DRAW 4 1 0 0 3 0 1 10000 #000004
QUERY STATS
QUERY HIST 4
QUERY HIST 3
DRAW 5 1 4 4 4 4 1 4999 #000005
QUERY STATS
QUERY HIST 2
ERASE 4
UNDO
QUERY STATS
QUIT
"""),
        ("10_func_cross_command_color", "functional", "layer move changes list order, roles and undo", """
SETUP 64 48
LAYER ADD 1 paper
LAYER ADD 2 marker
DRAW 2 1 0 0 63 47 64 10000 #abcdef
QUERY GET 2
LAYER MOVE 2 1
DRAW 3 2 63 47 0 0 2 3333 #0f0f0f
QUERY LIST
QUERY TOP 2
UNDO
QUERY GET 3
QUERY LAYER 1
QUIT
"""),
    ]


def boundary_cases():
    return [
        ("11_edge_empty", "boundary", "blank and whitespace-only input", """
 \t
   
"""),
        ("12_edge_thresholds", "boundary", "inclusive width opacity coordinates and top bounds", """
SETUP 5 5
LAYER ADD 1 edge
DRAW 1 1 0 0 4 4 64 10000 #ffffff
QUERY GET 1
QUERY TOP 1
QUERY TOP 1000
QUERY HIST 1
QUERY HIST 32
LAYER MOVE 1 1
QUIT
"""),
        ("13_edge_zero_neg_extremes", "boundary", "zero opacity ink versus rejected negative domains", """
SETUP 7 7
LAYER ADD 1 zero
DRAW 1 1 0 0 6 6 1 0 #000000
QUERY STATS
QUERY TOP 1
DRAW 2 1 -1 0 2 2 1 1 #000000
DRAW 3 1 0 0 2 2 -1 1 #000000
DRAW 4 1 0 0 2 2 1 -1 #000000
DRAW 5 1 8 0 2 2 1 1 #000000
DRAW 6 1 0 0 6 6 66 1 #000000
QUERY LIST
QUIT
"""),
        ("14_edge_single_and_ties", "boundary", "one-item canvas and equal-ink id ordering", """
SETUP 1 1
LAYER ADD 1 only
DRAW 30 1 0 0 0 0 8 10000 #123456
DRAW 4 1 0 0 0 0 8 10000 #654321
DRAW 17 1 0 0 0 0 8 10000 #ABCDEF
QUERY TOP 3
QUERY STATS
QUERY HIST 4
QUERY GET 4
QUIT
"""),
        ("15_edge_limits_recovery", "boundary", "large canvas, maximum stroke geometry, repeated undo", """
SETUP 10000 10000
LAYER ADD 1 huge
DRAW 1 1 0 0 9999 9999 64 10000 #FFFFFF
QUERY GET 1
QUERY STATS
QUERY HIST 32
UNDO
UNDO
QUERY STATS
SETUP 2 2
LAYER DROP 99
LAYER ADD 2 tiny
DRAW 2 2 1 1 1 1 1 1 #010203
QUERY TOP 5
QUIT
"""),
    ]


def control_cases():
    return [
        ("16_cf_early_exits", "control_flow", "guard-clause failures followed by a clean workflow", """
SETUP 10 10
ERASE 1
UNDO
LAYER MOVE 1 1
QUERY GET 1
LAYER ADD 1 okay
DRAW 1 1 0 0 2 2 1 5000 #111111
QUERY STATS
UNDO
QUERY STATS
QUIT
"""),
        ("17_cf_loop_continue_break", "control_flow", "many zero-count scans and zero-ink bucket loops", """
SETUP 9 9
QUERY LIST
QUERY STATS
QUERY HIST 1
QUERY HIST 7
QUERY TOP 1
LAYER ADD 1 layer
DRAW 1 1 0 0 0 0 1 0 #000000
DRAW 2 1 8 8 8 8 2 0 #000000
QUERY HIST 5
QUERY LAYER 1
QUERY LIST
ERASE 1
QUERY HIST 5
UNDO
QUERY STATS
QUIT
"""),
        ("18_cf_short_circuit", "control_flow", "mixed validity gates and recovery branches", """
SETUP 40 40
LAYER ADD 1 first
LAYER ADD 1 again
LAYER MOVE 1 0
LAYER MOVE 1 2
DRAW 1 2 0 0 3 3 2 10000 #00FF00
DRAW 1 1 0 0 3 3 0 10000 #00FF00
DRAW 1 1 39 39 0 0 3 10000 #0000FF
QUERY TOP 0
QUERY HIST 33
QUERY NOPE
QUERY GET -1
UNDO
QUERY LIST
QUIT
"""),
    ]


def error_cases():
    return [
        ("19_err_syntax_args", "error_handling", "bad token counts, malformed integers and unknown verbs", """
SETUP
SETUP ten 10
SETUP 10 x
BOGUS 1 2
LAYER
LAYER ADD
LAYER ADD 1
DRAW 1 1 0 0 1 1 1 1
ERASE
UNDO extra
QUERY
QUERY GET
QUERY WHAT 1
SETUP 20 20
LAYER ADD 1 live
DRAW 1 1 0 0 2 2 1 1 #AABBCC
QUERY STATS
QUIT
"""),
        ("20_err_domain_recovery", "error_handling", "domain rejects followed by valid state recovery", """
SETUP 10 10
LAYER ADD 1 paint
DRAW 1 2 0 0 2 2 1 1 #FFFFFF
DRAW 2 1 -1 0 2 2 1 1 #FFFFFF
DRAW 3 1 0 0 10 2 1 1 #FFFFFF
DRAW 4 1 0 0 2 2 0 1 #FFFFFF
DRAW 5 1 0 0 2 2 65 1 #FFFFFF
DRAW 6 1 0 0 2 2 1 10001 #FFFFFF
DRAW 7 1 0 0 2 2 1 1 #GG0000
LAYER ADD 1 duplicate
LAYER MOVE 9 1
LAYER MOVE 1 2
ERASE 88
QUERY GET 88
LAYER DROP 9
DRAW 8 1 0 0 9 9 2 5000 #123456
QUERY TOP 4
UNDO
QUERY STATS
QUIT
"""),
    ]


def main():
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    entries = static_cases() + boundary_cases() + control_cases() + error_cases()
    entries.append(("21_stress_scale", "stress", "560 mixed deterministic scale commands plus full list",
                    "\n".join(stress_scale()) + "\n"))
    entries.append(("22_stress_adversarial_churn", "stress",
                    "680 interleaved add/update/erase/undo/query commands",
                    "\n".join(stress_churn()) + "\n"))
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, description, text in entries:
        payload = text.lstrip("\n")
        path = CASE_DIR / f"{case_id}.in"
        path.write_text(payload, encoding="utf-8")
        timeout = 4000 if tag == "stress" else 2000
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": timeout,
            "description": description,
        })
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(entries)} cases")


if __name__ == "__main__":
    main()
