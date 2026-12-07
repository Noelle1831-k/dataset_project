#!/usr/bin/env python3
"""Deterministic semantic-preservation corpus for PaintPal."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)

BRUSHES = ("PENCIL", "AIRBRUSH", "MARKER", "SPRAY")
BLENDS = ("NORMAL", "MULTIPLY", "SCREEN", "OVERLAY")
RNG = random.Random(2026)


def stroke(ident, layer, x, y, w, h, color, brush, size, opacity, blend):
    return "STROKE " + " ".join(map(str, [
        ident, layer, x, y, w, h, color, brush, size, opacity, blend
    ]))


def color():
    return "#{:02x}{:02x}{:02x}".format(
        RNG.randint(0, 255), RNG.randint(0, 255), RNG.randint(0, 255)
    )


def stress_commands(total, use_undo, seed):
    rng = random.Random(seed)
    pool = ["s{:03d}".format(i) for i in range(140)]
    active = set()
    actions = []
    lines = ["NEW 240 180"]

    def available():
        for ident in pool:
            if ident not in active:
                return ident
        return None

    while len(lines) < total:
        if use_undo and actions and rng.random() < 0.14:
            kind, ident = actions.pop()
            if kind == "ADD":
                active.discard(ident)
            elif kind == "DELETE":
                active.add(ident)
            lines.append("UNDO")
            continue
        lack = available()
        roll = rng.random()
        if lack is not None and (not active or len(active) < 70) and roll < 0.48:
            layer = rng.randint(0, 9)
            x = rng.randint(0, 220)
            y = rng.randint(0, 160)
            w = rng.randint(2, 30)
            h = rng.randint(2, 30)
            lines.append(stroke(
                lack, layer, x, y, w, h, color(),
                rng.choice(BRUSHES), rng.randint(1, 180),
                rng.randint(0, 100), rng.choice(BLENDS)
            ))
            active.add(lack)
            actions.append(("ADD", lack))
            continue
        if active and roll < 0.76:
            ident = rng.choice(sorted(active))
            field, value = rng.choice([
                ("layer", rng.randint(0, 9)),
                ("x", rng.randint(0, 220)),
                ("y", rng.randint(0, 160)),
                ("w", rng.randint(1, 30)),
                ("h", rng.randint(1, 30)),
                ("color", color()),
                ("brush", rng.choice(BRUSHES)),
                ("size", rng.randint(1, 200)),
                ("opacity", rng.randint(0, 100)),
                ("blend", rng.choice(BLENDS)),
            ])
            lines.append("MODIFY {} {} {}".format(ident, field, value))
            actions.append(("UPDATE", ident))
            continue
        if active:
            ident = rng.choice(sorted(active))
            lines.append("DELETE " + ident)
            active.discard(ident)
            actions.append(("DELETE", ident))
            continue
        if roll < 0.9:
            layer = rng.choice(["ALL", "0", "1", "2", "3"])
            blend = rng.choice(["ALL", "NORMAL", "SCREEN", "MULTIPLY"])
            lines.append("QUERY LIST {} {} {} {}".format(
                layer, blend, rng.randint(0, 50), rng.randint(50, 100)
            ))
        elif roll < 0.96:
            metric = rng.choice(["area", "weight", "opacity", "size"])
            lines.append("QUERY TOP {} {} ALL".format(metric, rng.randint(1, 15)))
        else:
            lines.append("STATS")
    return lines


def build_cases():
    cases = []

    def add(case_id, tag, description, lines):
        cases.append((case_id, tag, description, lines))

    add("01_smoke_basic", "smoke", "Canvas setup, two strokes, listing and statistics", [
        "NEW 40 30",
        stroke("sky", 1, 2, 2, 20, 15, "#aaddff", "AIRBRUSH", 8, 35, "NORMAL"),
        stroke("ink", 2, 5, 5, 10, 10, "#101010", "PENCIL", 2, 100, "NORMAL"),
        "QUERY LIST ALL ALL 0 100",
        "STATS",
    ])
    add("02_smoke_workflow", "smoke", "Edit, remove, undo and query a compact canvas", [
        "NEW 64 48",
        stroke("wash", 3, 4, 6, 20, 12, "#3366aa", "AIRBRUSH", 12, 30, "SCREEN"),
        stroke("line", 1, 1, 2, 50, 2, "#112233", "PENCIL", 3, 90, "MULTIPLY"),
        "MODIFY wash opacity 65",
        "DELETE line",
        "UNDO",
        "QUERY TOP area 5 ALL",
        "STATS",
    ])

    add("03_func_order_listing", "functional", "Lexicographic ID ordering and mixed layers", [
        "NEW 50 40",
        stroke("zeta", 2, 1, 1, 5, 5, "#112233", "PENCIL", 2, 40, "NORMAL"),
        stroke("alpha", 1, 3, 3, 7, 8, "#aabbcc", "MARKER", 4, 80, "MULTIPLY"),
        stroke("mike", 2, 4, 4, 6, 6, "#00ff00", "SPRAY", 9, 80, "SCREEN"),
        "QUERY LIST ALL ALL 0 100",
        "QUERY LIST 2 ALL 40 80",
        "STATS",
    ])
    add("04_func_modify_fields", "functional", "Modify every field and verify the projection", [
        "NEW 80 60",
        stroke("s1", 0, 5, 5, 10, 10, "#010203", "PENCIL", 3, 50, "NORMAL"),
        "MODIFY s1 layer 7",
        "MODIFY s1 opacity 100",
        "MODIFY s1 size 200",
        "MODIFY s1 color #A1B2C3",
        "MODIFY s1 brush AIRBRUSH",
        "MODIFY s1 blend OVERLAY",
        "MODIFY s1 x 0",
        "MODIFY s1 y 0",
        "MODIFY s1 w 80",
        "MODIFY s1 h 60",
        "QUERY LIST ALL ALL 0 100",
        "STATS",
    ])
    add("05_func_delete_undo", "functional", "Delete/undo inverses and repeated undo", [
        "NEW 30 30",
        stroke("a", 0, 0, 0, 10, 10, "#000000", "PENCIL", 1, 20, "NORMAL"),
        stroke("b", 1, 4, 4, 8, 8, "#ffffff", "MARKER", 5, 75, "OVERLAY"),
        "DELETE a",
        "QUERY LIST ALL ALL 0 100",
        "UNDO",
        "QUERY LIST ALL ALL 0 100",
        "DELETE b",
        "UNDO",
    ])
    add("06_func_query_filters", "functional", "Layer, blend and inclusive opacity filters", [
        "NEW 70 70",
        stroke("n0", 0, 0, 0, 10, 10, "#111111", "PENCIL", 3, 0, "NORMAL"),
        stroke("n1", 0, 10, 0, 10, 10, "#222222", "PENCIL", 3, 25, "NORMAL"),
        stroke("s1", 31, 20, 0, 10, 10, "#333333", "SPRAY", 30, 100, "SCREEN"),
        stroke("m1", 4, 30, 0, 10, 10, "#444444", "MARKER", 12, 60, "MULTIPLY"),
        "QUERY LIST 0 ALL 0 25",
        "QUERY LIST ALL NORMAL 25 100",
        "QUERY LIST 31 SCREEN 100 100",
        "QUERY LIST ALL ALL 101 200",
    ])
    add("07_func_rank_ties", "functional", "Metric ordering, tie-breaks and oversized K", [
        "NEW 100 80",
        stroke("c22", 0, 0, 0, 10, 10, "#cccccc", "PENCIL", 4, 50, "NORMAL"),
        stroke("b11", 0, 10, 0, 10, 10, "#bbbbbb", "PENCIL", 4, 50, "NORMAL"),
        stroke("a00", 0, 20, 0, 10, 10, "#aaaaaa", "PENCIL", 4, 50, "NORMAL"),
        stroke("big", 1, 30, 0, 20, 20, "#999999", "SPRAY", 8, 10, "SCREEN"),
        "QUERY TOP area 10 ALL",
        "QUERY TOP weight 3 ALL",
        "QUERY TOP opacity 2 ALL",
        "QUERY TOP size 2 0",
    ])
    add("08_func_stats_median", "functional", "Layer/blend aggregates, median and dominant layer", [
        "NEW 200 100",
        stroke("q1", 2, 0, 0, 5, 5, "#111111", "PENCIL", 1, 10, "NORMAL"),
        stroke("q2", 0, 0, 0, 5, 5, "#222222", "PENCIL", 2, 20, "SCREEN"),
        stroke("q3", 2, 0, 0, 5, 5, "#333333", "PENCIL", 3, 30, "NORMAL"),
        stroke("q4", 0, 0, 0, 5, 5, "#444444", "PENCIL", 4, 40, "SCREEN"),
        "STATS",
    ])
    add("09_func_canvas_clip", "functional", "Clipped areas and zero-coverage strokes", [
        "NEW 10 10",
        stroke("partial", 0, 8, 2, 5, 5, "#abcdef", "MARKER", 7, 80, "NORMAL"),
        stroke("outside", 1, 100, 100, 4, 4, "#fedcba", "SPRAY", 6, 50, "SCREEN"),
        "QUERY LIST ALL ALL 0 100",
        "QUERY TOP area 5 ALL",
        "STATS",
    ])
    add("10_func_undo_cross_state", "functional", "Interleaved modifications and inverse replay", [
        "NEW 120 90",
        stroke("base", 1, 1, 1, 30, 30, "#010101", "PENCIL", 5, 40, "NORMAL"),
        "MODIFY base opacity 70",
        stroke("top", 2, 10, 10, 40, 20, "#020202", "AIRBRUSH", 15, 55, "OVERLAY"),
        "DELETE top",
        "QUERY TOP weight 4 ALL",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY LIST ALL ALL 0 100",
        "STATS",
    ])

    add("11_edge_empty", "boundary", "Whitespace-only stream produces no output", [
        "", "   ", "\t", "  \t  ",
    ])
    add("12_edge_thresholds", "boundary", "Exact zero, one, maximum and inclusive filter bounds", [
        "NEW 100 100",
        stroke("lo", 0, 0, 0, 1, 1, "#000000", "PENCIL", 1, 0, "NORMAL"),
        stroke("hi", 31, 99, 99, 1, 1, "#ffffff", "SPRAY", 200, 100, "OVERLAY"),
        "QUERY LIST 0 NORMAL 0 0",
        "QUERY LIST 31 OVERLAY 100 100",
        "QUERY TOP area 1 ALL",
        "QUERY TOP size 100 ALL",
        "QUERY LIST 0 ALL 1 99",
        "MODIFY lo opacity 1",
        "MODIFY lo opacity 0",
    ])
    add("13_edge_zero_neg_extremes", "boundary", "Zero opacity, far coordinates and negative inputs", [
        "NEW 1 1",
        stroke("origin", 0, 0, 0, 1, 1, "#000000", "PENCIL", 1, 0, "NORMAL"),
        stroke("far", 31, 10000, 10000, 1, 1, "#ffffff", "MARKER", 200, 100, "SCREEN"),
        stroke("neg", -1, 0, 0, 1, 1, "#123456", "PENCIL", 1, 1, "NORMAL"),
        "STROKE bad 0 -1 0 1 1 #123456 PENCIL 1 1 NORMAL",
        "MODIFY origin opacity -1",
        "MODIFY origin opacity 101",
        "MODIFY far w 0",
        "STATS",
        "QUERY TOP weight 5 ALL",
    ])
    add("14_edge_single_ties", "boundary", "Single stroke and K larger than the population", [
        "NEW 25 25",
        stroke("one", 3, 0, 0, 5, 5, "#123456", "PENCIL", 4, 50, "NORMAL"),
        "QUERY TOP area 10 ALL",
        "QUERY TOP weight 10 ALL",
        "QUERY TOP opacity 1 3",
        "STATS",
    ])

    add("15_cf_early_exits", "control_flow", "Guard clauses, duplicate/missing exits and recovery", [
        "QUERY LIST ALL ALL 0 100",
        "STATS",
        "ELIDE 1 2",
        "NEW 40 40",
        stroke("a", 0, 1, 1, 10, 10, "#111111", "PENCIL", 2, 50, "NORMAL"),
        stroke("a", 1, 2, 2, 10, 10, "#222222", "MARKER", 3, 60, "NORMAL"),
        "MODIFY ghost opacity 50",
        "DELETE a",
        "DELETE a",
        "UNDO",
        "UNDO",
        "QUERY LIST ALL ALL 0 100",
    ])
    add("16_cf_loop_continue", "control_flow", "Alternating filters and repeated top-K boundary scans", [
        "NEW 90 90",
        stroke("a", 0, 0, 0, 3, 3, "#100000", "PENCIL", 1, 0, "NORMAL"),
        stroke("b", 1, 0, 0, 4, 4, "#200000", "MARKER", 2, 20, "SCREEN"),
        stroke("c", 2, 0, 0, 5, 5, "#300000", "SPRAY", 3, 40, "MULTIPLY"),
        stroke("d", 3, 0, 0, 6, 6, "#400000", "AIRBRUSH", 4, 60, "OVERLAY"),
        stroke("e", 4, 0, 0, 7, 7, "#500000", "PENCIL", 5, 80, "NORMAL"),
        "QUERY LIST 0 ALL 0 100",
        "QUERY LIST 1 ALL 0 100",
        "QUERY LIST 2 ALL 0 100",
        "QUERY LIST 3 ALL 0 100",
        "QUERY LIST 4 ALL 0 100",
        "MODIFY c layer 9",
        "QUERY LIST 2 ALL 0 100",
        "QUERY TOP area 1 ALL",
        "QUERY TOP area 2 ALL",
        "QUERY TOP area 3 ALL",
        "UNDO",
        "QUERY LIST 9 ALL 0 100",
    ])

    add("17_err_syntax_args", "error_handling", "Wrong arity and malformed tokens before recovery", [
        "STROKE early 0 0 0 1 1 #000000 PENCIL 1 50 NORMAL",
        "NEW",
        "NEW 10",
        "NEW 0 10",
        "NEW 10 10",
        "QUERY",
        "QUERY WAT",
        "QUERY LIST ALL ALL 0",
        "QUERY LIST ALL ALL 0 100 extra",
        "QUERY TOP area 1",
        "UNDO now",
        "STATS extra",
        stroke("ok", 0, 0, 0, 2, 2, "#00ff00", "PENCIL", 1, 50, "NORMAL"),
        "STATS",
    ])
    add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid mutations and queries", [
        "NEW 60 60",
        stroke("good", 0, 0, 0, 10, 10, "#123456", "PENCIL", 2, 30, "NORMAL"),
        "MODIFY good name brush",
        "MODIFY good color 123456",
        "MODIFY good brush CRAYON",
        "MODIFY good blend GLOW",
        "MODIFY good layer 32",
        "MODIFY good w 0",
        "MODIFY missing opacity 10",
        stroke("good", 1, 0, 0, 5, 5, "#654321", "MARKER", 4, 40, "SCREEN"),
        "MODIFY good brush MARKER",
        "MODIFY good color #654321",
        "MODIFY good opacity 75",
        "QUERY LIST 0 ALL 0 100",
        "QUERY TOP weight 4 ALL",
        "UNDO",
        "STATS",
    ])

    add("19_stress_scale", "stress", "Six hundred deterministic adds, edits, deletes and reports",
        stress_commands(600, False, 1901))
    add("20_stress_adversarial_churn", "stress", "Interleaved churn with undo inverse tracking",
        stress_commands(680, True, 2027))

    return cases


def main():
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p285_paintpal",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, description, lines in cases:
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        text = "\n".join(lines)
        if text:
            text += "\n"
        (CASES / in_name).write_text(text, encoding="utf-8")
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated {} cases".format(len(cases)))


if __name__ == "__main__":
    main()
