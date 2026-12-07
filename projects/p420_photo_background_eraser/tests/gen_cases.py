"""Deterministic case generator for the Photo Background Eraser engine."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
TASK_ID = "p420_photo_background_eraser"
SEED = 2026


def smoke_basic():
    return [
        "INIT 6 4",
        "SET 0 0 0",
        "SET 5 3 0",
        "RECT 2 1 3 2 0",
        "QUERY STATS",
        "QUERY BBOX",
        "QUERY HIST",
        "QUERY RANK 3",
        "QUIT",
    ]


def smoke_workflow():
    return [
        "INIT 8 6",
        "RECT 0 0 7 0 0",
        "RECT 0 5 7 5 0",
        "RECT 0 0 0 5 0",
        "RECT 7 0 7 5 0",
        "QUERY STATS",
        "FLOOD 0 0 1",
        "QUERY BBOX",
        "QUERY RANK 2",
        "SET 3 3 0",
        "QUERY STATS",
        "UNDO",
        "QUERY STATS",
        "QUERY HIST",
        "CROP 1 1 6 4",
        "QUERY STATS",
        "QUERY BBOX",
        "UNDO",
        "QUERY STATS",
        "QUIT",
    ]


def func_flood_regions():
    body = ["INIT 10 6"]
    for y in range(0, 6):
        body.append("RECT 0 %d 9 %d %d" % (y, y, y % 2))
    body.extend([
        "QUERY STATS",
        "QUERY HIST",
        "FLOOD 0 0 1",
        "QUERY STATS",
        "QUERY RANK 4",
        "FLOOD 0 1 0",
        "QUERY STATS",
        "QUERY BBOX",
        "FLOOD 2 3 1",
        "QUERY STATS",
        "QUERY RANK 64",
        "QUIT",
    ])
    return body


def func_rect_and_set():
    return [
        "INIT 7 5",
        "RECT 0 0 6 4 0",
        " QUERY STATS",
        "RECT 1 1 5 3 0",
        "RECT 1 1 5 3 1",
        "RECT 2 2 2 2 1",
        "RECT 3 2 3 2 1",
        "QUERY STATS",
        "SET 0 0 0",
        "SET 6 4 1",
        "SET 3 2 0",
        "SET 3 2 0",
        "QUERY STATS",
        "QUERY BBOX",
        "QUERY HIST",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY STATS",
        "QUERY BBOX",
        "QUIT",
    ]


def func_crop_chain():
    return [
        "INIT 9 7",
        "RECT 0 0 8 0 0",
        "RECT 1 1 7 5 0",
        "QUERY STATS",
        "CROP 1 1 7 5",
        "QUERY STATS",
        "QUERY BBOX",
        "SET 0 0 1",
        "CROP 2 1 5 3",
        "QUERY STATS",
        "QUERY HIST",
        "FLOOD 0 0 1",
        "QUERY STATS",
        "QUERY RANK 2",
        "SET 0 2 0",
        "QUERY STATS",
        "UNDO",
        "UNDO",
        "QUERY STATS",
        "QUERY BBOX",
        "QUIT",
    ]


def func_undo_replay():
    body = ["INIT 5 5", "QUERY STATS"]
    for step in range(9):
        x = step % 5
        y = step // 5
        body.append("SET %d %d 0" % (x, y))
        if step % 3 == 0:
            body.append("QUERY STATS")
    body.append("QUERY BBOX")
    for _ in range(6):
        body.append("UNDO")
    body.append("QUERY STATS")
    body.append("FLOOD 0 0 1")
    body.append("CROP 1 1 3 3")
    body.append("QUERY STATS")
    body.append("UNDO")
    body.append("QUERY STATS")
    body.append("UNDO")
    body.append("QUERY RANK 1")
    body.append("QUIT")
    return body


def func_rank_tiebreak():
    return [
        "INIT 8 8",
        "RECT 0 0 7 7 0",
        "SET 1 1 1",
        "SET 6 1 1",
        "SET 1 6 1",
        "SET 6 6 1",
        "RECT 3 3 3 3 1",
        "RECT 4 4 4 4 1",
        "QUERY RANK 4",
        "SET 0 0 1",
        "QUERY RANK 2",
        "QUERY RANK 6",
        "QUERY BBOX",
        "QUERY STATS",
        "UNDO",
        "UNDO",
        "QUERY RANK 2",
        "QUIT",
    ]


def func_hist_stats():
    return [
        "INIT 5 5",
        "QUERY STATS",
        "QUERY HIST",
        "QUERY RANK 64",
        "RECT 0 0 4 4 0",
        "QUERY STATS",
        "QUERY HIST",
        "QUERY BBOX",
        "RECT 2 0 2 4 1",
        "QUERY STATS",
        "QUERY HIST",
        "RECT 0 2 4 2 1",
        "QUERY STATS",
        "QUERY RANK 8",
        "UNDO",
        "UNDO",
        "QUERY STATS",
        "CROP 0 0 0 0",
        "QUERY STATS",
        "QUERY HIST",
        "QUERY BBOX",
        "QUIT",
    ]


def func_multi_component_rank():
    return [
        "INIT 12 9",
        "RECT 0 0 11 8 0",
        "RECT 1 1 3 2 1",
        "RECT 6 1 6 1 1",
        "RECT 9 2 11 4 1",
        "RECT 2 6 4 8 1",
        "RECT 7 7 8 8 1",
        "QUERY RANK 5",
        "QUERY STATS",
        "QUERY HIST",
        "QUERY BBOX",
        "SET 6 2 1",
        "QUERY RANK 5",
        "QUERY STATS",
        "QUERY BBOX",
        "UNDO",
        "QUERY RANK 5",
        "QUERY STATS",
        "QUIT",
    ]


def func_cross_command_state():
    return [
        "INIT 6 6",
        "FLOOD 0 0 0",
        "QUERY STATS",
        "UNDO",
        "QUERY STATS",
        "CROP 2 2 5 5",
        "QUERY STATS",
        "SET 3 3 0",
        "QUERY STATS",
        "QUERY BBOX",
        "CROP 0 0 1 1",
        "QUERY STATS",
        "SET 2 0 0",
        "QUERY BBOX",
        "UNDO",
        "QUERY BBOX",
        "UNDO",
        "QUERY BBOX",
        "UNDO",
        "QUERY STATS",
        "QUIT",
    ]


def edge_empty():
    return ["   ", "\t", "", "# only comments below", "# INIT 4 4", " "]


def edge_thresholds():
    body = [
        "INIT 4 4",
        "SET 0 0 0",
        "SET 3 3 0",
        "SET 4 0 0",
        "SET 0 4 0",
        "SET 3 4 0",
        "RECT 0 0 3 3 0",
        "RECT 0 0 0 0 1",
        "RECT 3 3 3 3 1",
        "QUERY STATS",
        "QUERY BBOX",
        "QUERY RANK 1",
        "QUERY RANK 64",
        "QUERY RANK 65",
        "QUERY RANK 0",
        "INIT 64 64",
        "RECT 0 0 63 63 0",
        "QUERY STATS",
        "INIT 63 64",
        "QUERY STATS",
        "INIT 64 65",
        "INIT 65 64",
        "INIT 1 4096",
        "INIT 4096 1",
        "INIT 64 64",
        "QUERY STATS",
        "QUIT",
    ]
    return body


def edge_zero_neg_extremes():
    return [
        "INIT 0 0",
        "INIT 0 5",
        "INIT 5 0",
        "INIT -1 5",
        "INIT 5 -1",
        "INIT 1 1",
        "QUERY STATS",
        "SET 0 0 0",
        "SET 0 0 2",
        "SET 0 0 -1",
        "SET -1 0 0",
        "SET 0 -1 0",
        "SET 1 0 0",
        "QUERY STATS",
        "FLOOD -1 -1 1",
        "FLOOD 0 0 999",
        "RECT -1 0 0 0 0",
        "RECT 0 -1 0 0 0",
        "CROP -1 -1 0 0",
        "CROP 0 0 0 0",
        "QUERY STATS",
        "QUERY HIST",
        "QUERY BBOX",
        "INIT 64 64",
        "SET 63 63 0",
        "QUERY STATS",
        "QUERY BBOX",
        "QUERY RANK 3",
        "QUIT",
    ]


def edge_single_and_ties():
    return [
        "INIT 1 1",
        "QUERY STATS",
        "QUERY HIST",
        "QUERY BBOX",
        "QUERY RANK 1",
        "SET 0 0 0",
        "QUERY BBOX",
        "QUERY STATS",
        "QUERY RANK 1",
        "SET 0 0 1",
        "INIT 1 5",
        "QUERY HIST",
        "QUERY RANK 3",
        "INIT 5 1",
        "QUERY HIST",
        "QUERY RANK 3",
        "INIT 3 3",
        "SET 0 0 0",
        "SET 1 0 0",
        "SET 2 0 0",
        "SET 0 2 0",
        "SET 1 2 0",
        "SET 2 2 0",
        "QUERY RANK 4",
        "QUERY STATS",
        "QUERY HIST",
        "QUIT",
    ]


def edge_crop_chain():
    body = ["INIT 7 7", "SET 3 3 0", "QUERY STATS"]
    for step in range(6):
        body.append("CROP 1 1 5 5")
        body.append("QUERY STATS")
    body.append("CROP 0 0 0 0")
    body.append("QUERY STATS")
    body.append("QUERY BBOX")
    for _ in range(4):
        body.append("UNDO")
    body.append("QUERY STATS")
    body.append("QUERY BBOX")
    body.append("QUERY HIST")
    body.append("QUIT")
    return body


def cf_early_exits():
    return [
        "QUERY STATS",
        "UNDO",
        "BOGUS 1 2 3",
        "INIT 5 5",
        "SET 0 0 0",
        "SET 0 0",
        "SET 0 0 0 0",
        "RECT 0 0 4 4",
        "FLOOD 0 0",
        "CROP 0 0 4",
        "QUERY STATS",
        "QUERY BBOX",
        "QUERY HIST",
        "QUERY RANK 2",
        "QUIT 1",
        "QUIT",
        "INIT 9 9",
        "SET 0 0 0",
        "QUERY STATS",
    ]


def cf_loop_continue_break():
    body = ["INIT 9 9"]
    for y in range(9):
        for x in range(9):
            if (x + y) % 3 != 0:
                continue
            body.append("SET %d %d 0" % (x, y))
    body.append("QUERY STATS")
    body.append("FLOOD 0 0 0")
    body.append("QUERY STATS")
    body.append("FLOOD 1 0 0")
    body.append("QUERY STATS")
    body.append("FLOOD 1 1 1")
    body.append("QUERY RANK 6")
    body.append("QUERY STATS")
    body.append("QUERY HIST")
    body.append("RECT 2 2 6 6 0")
    body.append("QUERY RANK 6")
    body.append("QUERY STATS")
    body.append("QUIT")
    return body


def cf_guard_chain():
    return [
        "INIT 5 5",
        "SET 0 0 5",
        "SET -1 0 5",
        "SET 0 5 1",
        "RECT 0 0 4 4 2",
        "RECT 3 3 1 1 0",
        "RECT 0 0 4 5 0",
        "FLOOD 0 0 2",
        "FLOOD 5 0 0",
        "CROP 3 3 1 1",
        "CROP 0 0 4 9",
        "QUERY RANK 99",
        "QUERY RANK -3",
        "QUERY NOPE",
        "QUERY NOPE 3",
        "UNDO",
        "SET 2 2 0",
        "RECT 1 1 3 3 0",
        "QUERY STATS",
        "QUERY BBOX",
        "QUERY RANK 2",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY STATS",
        "QUIT",
    ]


def err_syntax_args():
    return [
        "INIT",
        "INIT 5",
        "INIT 5 5 5",
        "SET",
        "SET 1 1",
        "SET 1 1 0 0",
        "RECT 0 0 1 1",
        "RECT 0 0 1 1 0 0",
        "FLOOD 1",
        "FLOOD 1 1 1 1",
        "CROP 1 2 3",
        "UNDO 1",
        "QUERY",
        "QUERY 1 2 3",
        "INIT 5 5",
        "SET a 1 0",
        "SET 1 b 0",
        "SET 1 1 c",
        "SET 1.0 1 0",
        "SET 1 1 0x1",
        "SET  1 1 0",
        "SET\t1\t1\t0",
        "RECT 0 0 x 1 0",
        "FLOOD 1 1 1.5",
        "CROP 0 0 1 y",
        "QUERY RANK x",
        "QUERY RANK 2 3",
        "QUERY STATS 1",
        "QUERY BBOX 1",
        "QUERY HIST 1",
        "QUIT",
    ]


def err_domain_recovery():
    return [
        "SET 0 0 0",
        "QUERY STATS",
        "INIT 6 6",
        "SET -1 -1 0",
        "RECT 5 5 0 0 0",
        "CROP 9 9 9 9",
        "FLOOD 6 6 0",
        "QUERY STATS",
        "INIT 6 6",
        "SET 1 1 0",
        "QUERY STATS",
        "SET 9 9 0",
        "QUERY STATS",
        "RECT 2 2 4 4 0",
        "ERR_RESERVED 1",
        "QUERY STATS",
        "UNDO",
        "QUERY STATS",
        "CROP 1 1 4 4",
        "QUERY STATS",
        "CROP 0 0 9 9",
        "SET 2 2 0",
        "QUERY BBOX",
        "QUERY HIST",
        "QUERY RANK 2",
        "UNDO",
        "UNDO",
        "QUERY STATS",
        "QUIT",
    ]


def err_arg_syntax_sweep():
    return [
        "INIT 4 4",
        "INIT 1000000001 4",
        "INIT 4 1000000001",
        "INIT +4 +4",
        "INIT 04 04",
        "INIT -0 4",
        "QUERY STATS",
        "SET +0 -0 0",
        "SET 4 0 0",
        "SET 0 4 0",
        "SET 0 0 +1",
        "SET 0 0 -0",
        "SET 0 0 0001",
        "SET 0 0 1,0",
        "SET 0 0 1_0",
        "SET 1 1 0",
        "QUERY STATS",
        "QUERY RANK +2",
        "QUERY RANK 002",
        "QUERY RANK 64",
        "QUERY RANK 1000000001",
        "QUERY RANK -0",
        "QUERY rank 2",
        "query stats",
        "quit",
    ]


def fuzz_scale(rng, steps, width, height):
    out = ["INIT %d %d" % (width, height)]
    for _ in range(steps):
        roll = rng.randrange(0, 100)
        if roll < 36:
            x = rng.randrange(0, width)
            y = rng.randrange(0, height)
            out.append("SET %d %d %d" % (x, y, rng.randrange(0, 2)))
        elif roll < 60:
            x1 = rng.randrange(0, width)
            x2 = rng.randrange(x1, width)
            y1 = rng.randrange(0, height)
            y2 = rng.randrange(y1, height)
            out.append("RECT %d %d %d %d %d" % (x1, y1, x2, y2, rng.randrange(0, 2)))
        elif roll < 78:
            out.append("FLOOD %d %d %d" % (
                rng.randrange(0, width), rng.randrange(0, height), rng.randrange(0, 2)))
        elif roll < 86:
            out.append("UNDO")
        elif roll < 94:
            out.append("QUERY STATS")
        elif roll < 98:
            out.append("QUERY HIST")
        else:
            out.append("QUERY RANK %d" % rng.randrange(1, 6))
    out.append("QUERY STATS")
    out.append("QUERY RANK 4")
    out.append("QUIT")
    return out


def fuzz_churn(rng, steps):
    width = 9
    height = 7
    out = ["INIT %d %d" % (width, height)]
    for index in range(steps):
        roll = rng.randrange(0, 100)
        if roll < 34:
            x1 = rng.randrange(0, width)
            x2 = rng.randrange(x1, width)
            y1 = rng.randrange(0, height)
            y2 = rng.randrange(y1, height)
            out.append("CROP %d %d %d %d" % (x1, y1, x2, y2))
            width = x2 - x1 + 1
            height = y2 - y1 + 1
        elif roll < 52:
            out.append("SET %d %d %d" % (
                rng.randrange(0, width), rng.randrange(0, height), rng.randrange(0, 2)))
        elif roll < 66:
            out.append("RECT %d %d %d %d %d" % (
                rng.randrange(0, width), rng.randrange(0, height),
                rng.randrange(0, width), rng.randrange(0, height), rng.randrange(0, 2)))
        elif roll < 76:
            out.append("FLOOD %d %d %d" % (
                rng.randrange(0, width), rng.randrange(0, height), rng.randrange(0, 2)))
        elif roll < 88:
            out.append("UNDO")
        elif roll < 94:
            out.append("QUERY STATS")
        elif roll < 97:
            out.append("QUERY BBOX")
        else:
            out.append("QUERY RANK %d" % rng.randrange(1, 4))
        if index % 17 == 3:
            out.append("SET %d 0 %d" % (width + 1, rng.randrange(0, 2)))
        if index % 23 == 5:
            out.append("RECT 0 0 %d %d 0" % (width, height + 2))
        if width * height < 6:
            out.append("INIT 9 7")
            width = 9
            height = 7
    out.append("QUERY STATS")
    out.append("QUERY HIST")
    out.append("UNDO")
    out.append("QUERY STATS")
    out.append("QUIT")
    return out


def build_cases():
    rng_scale = random.Random(SEED)
    rng_churn = random.Random(SEED + 7)
    cases = [
        ("01_smoke_basic", "smoke", "basic init/erase/query round trip", smoke_basic()),
        ("02_smoke_workflow", "smoke", "border erase, flood restore, crop and undo", smoke_workflow()),
        ("03_func_flood_regions", "functional", "striped canvas with region flood fills", func_flood_regions()),
        ("04_func_rect_and_set", "functional", "rectangle batches, idempotent writes and undo", func_rect_and_set()),
        ("05_func_crop_chain", "functional", "successive crops then nested undo", func_crop_chain()),
        ("06_func_undo_replay", "functional", "nine edits replayed through the undo stack", func_undo_replay()),
        ("07_func_rank_tiebreak", "functional", "equal-area components and tie-break ordering", func_rank_tiebreak()),
        ("08_func_hist_stats", "functional", "histogram and coverage aggregates on sparse masks", func_hist_stats()),
        ("09_func_multi_component_rank", "functional", "five blobs ranked by area then anchor", func_multi_component_rank()),
        ("10_func_cross_command_state", "functional", "crop resets coordinates, undo restores geometry", func_cross_command_state()),
        ("11_edge_empty", "boundary", "blank, whitespace and comment-only stdin", edge_empty()),
        ("12_edge_thresholds", "boundary", "coordinate and rank boundary sweeps", edge_thresholds()),
        ("13_edge_zero_neg_extremes", "boundary", "zero, negative and maximum-magnitude arguments", edge_zero_neg_extremes()),
        ("14_edge_single_and_ties", "boundary", "1x1, 1xN, Nx1 canvases and full tie sets", edge_single_and_ties()),
        ("15_cf_early_exits", "control_flow", "guard clauses and QUIT short-circuiting trailing input", cf_early_exits()),
        ("16_cf_loop_continue_break", "control_flow", "continue/break driven fills and rect scans", cf_loop_continue_break()),
        ("17_err_syntax_args", "error_handling", "arity and integer syntax rejection sweep", err_syntax_args()),
        ("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery commands", err_domain_recovery()),
        ("19_stress_scale", "stress", "600 mixed commands on a 16x16 canvas", fuzz_scale(rng_scale, 597, 16, 16)),
        ("20_stress_adversarial_churn", "stress", "500 interleaved crops, wipes, undo and queries", fuzz_churn(rng_churn, 496)),
        ("21_edge_crop_chain", "boundary", "repeated 1x1 shrink crops unwound by undo", edge_crop_chain()),
        ("22_cf_guard_chain", "control_flow", "validation precedence across chained guards", cf_guard_chain()),
        ("23_err_arg_syntax_sweep", "error_handling", "signed, padded, lowercase and overflow arguments", err_arg_syntax_sweep()),
    ]
    return cases


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    entries = []
    for case_id, tag, description, body in build_cases():
        text = "\n".join(body)
        if text:
            text = text + "\n"
        in_path = os.path.join(CASE_DIR, case_id + ".in")
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(text)
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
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
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(entries))


if __name__ == "__main__":
    main()
