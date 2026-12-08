"""Deterministic generator for the Model-B mosaic protocol cases."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
SEED = 7777


def emit_case(cases, cid, tag, description, lines):
    rel_in = "cases/%s.in" % cid
    body = "\n".join(lines).rstrip("\n") + "\n"
    path = os.path.join(HERE, rel_in)
    with open(path, "w", encoding="utf-8") as fh:
        fh.write(body)
    cases.append({
        "id": cid,
        "tag": tag,
        "in_file": rel_in,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_basic():
    return [
        "TILE a 10 20 30 5",
        "TILE b 250 240 230 3",
        "MOSAIC m1 4 3 RGB",
        "PLACE m1 0 a",
        "PLACE m1 5 b",
        "REPORT m1",
        "FILTER 0 0 0 255 255 255 2",
        "EXIT",
    ]


def smoke_workflow():
    return [
        "TILE sky 120 170 210 6",
        "TILE grass 60 140 55 4",
        "TILE sand 220 200 150 2",
        "MOSAIC beach 3 3 MIX",
        "PLACE beach 0 sky",
        "PLACE beach 4 grass",
        "PLACE beach 8 sand",
        "PLACE beach 4 sky",
        "REPORT beach",
        "CLEAR beach 8",
        "ROLLBACK beach 2",
        "REPORT beach",
        "QUIT",
        "TILE ignored 1 1 1 1",
    ]


def func_tile_registry():
    return [
        "TILE r1 0 0 0 1",
        "TILE r2 255 255 255 2",
        "TILE r1 64 128 192 9",
        "REPORT nope",
        "FILTER 0 0 0 255 255 255 10",
        "TILE r1 7 8 9 0",
        "PLACE nope 0 r1",
        "MOSAIC reg 2 2 LUMA",
        "PLACE reg 0 r1",
        "FILTER 0 0 0 0 0 0 10",
        "REPORT reg",
    ]


def func_place_overwrite():
    return [
        "TILE w1 10 10 10 6",
        "TILE w2 20 20 20 4",
        "MOSAIC ov 3 2 RGB",
        "PLACE ov 0 w1",
        "PLACE ov 0 w2",
        "PLACE ov 0 w1",
        "PLACE ov 1 w1",
        "PLACE ov 1 w1",
        "PLACE ov 2 w1",
        "PLACE ov 3 w1",
        "PLACE ov 4 w2",
        "PLACE ov 5 w2",
        "PLACE ov 5 w2",
        "PLACE ov 5 w2",
        "REPORT ov",
        "FILTER 0 0 0 30 30 30 5",
        "ROLLBACK ov 3",
        "REPORT ov",
    ]


def func_clear_stock():
    return [
        "TILE c1 90 120 150 2",
        "TILE c2 200 30 40 1",
        "MOSAIC cl 2 3 MIX",
        "PLACE cl 0 c1",
        "PLACE cl 3 c2",
        "CLEAR cl 0",
        "CLEAR cl 0",
        "PLACE cl 0 c2",
        "PLACE cl 3 c2",
        "REPORT cl",
        "CLEAR cl 3",
        "ROLLBACK cl 4",
        "REPORT cl",
    ]


def func_filter_window():
    return [
        "TILE f1 128 128 128 1",
        "TILE f2 100 100 100 2",
        "TILE f3 150 150 150 3",
        "TILE f4 130 120 125 4",
        "TILE f5 0 0 0 5",
        "TILE f6 255 255 255 6",
        "FILTER 120 120 120 140 140 140",
        "FILTER 0 0 0 255 255 255 1",
        "FILTER 0 0 0 255 255 255 20",
        "FILTER 128 128 128 128 128 128 4",
        "FILTER 240 240 240 255 255 255 2",
        "FILTER 100 0 0 200 255 255 3",
    ]


def func_report_modes():
    lines = []
    for tid, rgb in (("p0", (10, 40, 200)), ("p1", (200, 180, 60)),
                     ("p2", (0, 0, 0)), ("p3", (255, 255, 255))):
        lines.append("TILE %s %d %d %d 9" % (tid, rgb[0], rgb[1], rgb[2]))
    for mid, mode in (("luma", "LUMA"), ("rgbm", "RGB"), ("mixm", "MIX")):
        lines.append("MOSAIC %s 2 2 %s" % (mid, mode))
        for cell in range(4):
            lines.append("PLACE %s %d p%d" % (mid, cell, cell))
        lines.append("REPORT %s" % mid)
    return lines


def func_rollback_chain():
    return [
        "TILE k1 30 60 90 5",
        "TILE k2 200 100 0 5",
        "MOSAIC rb 3 3 MIX",
        "PLACE rb 0 k1",
        "PLACE rb 1 k2",
        "CLEAR rb 0",
        "PLACE rb 0 k2",
        "PLACE rb 2 k1",
        "REPORT rb",
        "ROLLBACK rb 1",
        "REPORT rb",
        "ROLLBACK rb 2",
        "REPORT rb",
        "ROLLBACK rb 99",
        "REPORT rb",
        "ROLLBACK rb 1",
        "MOSAIC rb2 2 2 RGB",
        "PLACE rb2 3 k1",
        "ROLLBACK rb2 1",
        "PLACE rb2 3 k1",
        "REPORT rb2",
    ]


def func_leaderboard_multi():
    return [
        "TILE q1 5 5 5 10",
        "TILE q2 250 250 250 10",
        "TILE q3 128 128 128 10",
        "MOSAIC top1 1 1 LUMA",
        "MOSAIC top2 1 1 RGB",
        "MOSAIC top3 1 1 MIX",
        "PLACE top1 0 q1",
        "PLACE top2 0 q2",
        "PLACE top3 0 q3",
        "REPORT top1",
        "REPORT top2",
        "REPORT top3",
        "MOSAIC top4 2 2 MIX",
        "PLACE top4 0 q2",
        "PLACE top4 1 q2",
        "PLACE top4 2 q3",
        "REPORT top4",
        "FILTER 120 120 120 136 136 136 3",
    ]


def func_cross_state():
    return [
        "TILE x1 70 80 90 1",
        "MOSAIC xa 2 2 LUMA",
        "MOSAIC xb 2 2 LUMA",
        "PLACE xa 0 x1",
        "PLACE xb 1 x1",
        "ROLLBACK xb 1",
        "PLACE xb 2 x1",
        "REPORT xa",
        "REPORT xb",
        "ROLLBACK xa 1",
        "PLACE xa 3 x1",
        "PLACE xb 3 x1",
        "REPORT xa",
        "REPORT xb",
        "CLEAR xa 3",
        "PLACE xa 3 x1",
        "REPORT xa",
    ]


def edge_empty():
    return [
        "MOSAIC empty 3 3 RGB",
        "REPORT empty",
        "FILTER 0 0 0 255 255 255",
        "REPORT empty",
        "MOSAIC empty2 1 1 LUMA",
        "CLEAR empty2 0",
        "ROLLBACK empty2 1",
        "REPORT empty2",
        "REPORT empty2",
    ]


def edge_thresholds():
    return [
        "TILE e1 128 128 128 5",
        "TILE e2 0 0 0 5",
        "MOSAIC eth 2 2 RGB",
        "PLACE eth 0 e1",
        "PLACE eth 0 e1",
        "PLACE eth 3 e1",
        "PLACE eth 4 e1",
        "PLACE eth 1 e1",
        "PLACE eth 2 e2",
        "REPORT eth",
        "FILTER 128 128 128 128 128 128 1",
        "FILTER 128 128 128 128 128 128 50",
        "PLACE eth 2 e1",
        "REPORT eth",
        "CLEAR eth 0",
        "REPORT eth",
    ]


def edge_zero_neg_extremes():
    return [
        "TILE z0 0 0 0 0",
        "TILE z1 255 255 255 900000",
        "TILE z2 255 0 255 7",
        "MOSAIC zb 64 64 MIX",
        "REPORT zb",
        "PLACE zb 4095 z1",
        "PLACE zb 4095 z2",
        "PLACE zb 4095 z1",
        "PLACE zb 4094 z2",
        "REPORT zb",
        "FILTER 255 255 255 255 255 255 50",
        "FILTER 255 255 255 0 0 0",
        "MOSAIC zb2 1 1 RGB",
        "TILE z3 255 255 256 4",
        "TILE z4 256 0 0 4",
        "PLACE zb2 0 z1",
        "ROLLBACK zb2 1000",
        "REPORT zb2",
    ]


def edge_single_and_ties():
    return [
        "TILE tie_a 128 128 128 3",
        "TILE tie_b 128 128 128 3",
        "TILE tie_c 128 128 128 3",
        "TILE tie_d 127 128 129 3",
        "MOSAIC solo 1 1 RGB",
        "PLACE solo 0 tie_a",
        "REPORT solo",
        "FILTER 128 128 128 128 128 128 5",
        "FILTER 128 128 128 128 128 128 1",
        "CLEAR solo 0",
        "REPORT solo",
    ]


def cf_early_exits():
    return [
        "TILE f1 1 2 3 4",
        "",
        "   ",
        "MOSAIC f 2 2 RGB",
        "PLACE f 0 f1",
        "REPORT f",
        "EXIT",
        "PLACE f 1 f1",
        "REPORT f",
        "QUIT",
    ]


def cf_loop_continue_break():
    lines = ["TILE loop 40 50 60 8", "MOSAIC lp 4 4 LUMA"]
    for cell in range(9):
        lines.append("PLACE lp %d loop" % cell)
        if cell % 3 == 0:
            lines.append("CLEAR lp %d" % cell)
            lines.append("CLEAR lp %d" % cell)
        if cell % 4 == 0:
            lines.append("ROLLBACK lp 1")
    lines.append("REPORT lp")
    lines.append("FILTER 0 0 0 255 255 255")
    lines.append("FILTER 0 0 0 255 255 255 1")
    lines.append("REPORT lp")
    lines.append("QUIT")
    return lines


def err_syntax_args():
    return [
        "TILE",
        "TILE t 1 2 3 4 5",
        "TILE t 1 2 3",
        "TILE bad@id 1 2 3 4",
        "TILE t +1 2 3 4",
        "TILE t -1 2 3 4",
        "TILE t 1 2 3 1000000",
        "TILE t 1 2 3",
        "MOSAIC",
        "MOSAIC mm 0 4 RGB",
        "MOSAIC mm 65 65 RGB",
        "MOSAIC mm 4 4 SEPIA",
        "MOSAIC mm 64 64 LUMA",
        "MOSAIC mm 64 65 LUMA",
        "PLACE",
        "PLACE mm",
        "PLACE mm x t",
        "PLACE mm -1 t",
        "REPORT",
        "REPORT mm extra",
        "FILTER 0 0 0 255 255",
        "FILTER 0 0 0 255 255 255 0",
        "FILTER 0 0 0 255 255 255 51",
        "FILTER 0 0 0 255 255 255 -2",
        "ROLLBACK",
        "ROLLBACK mm",
        "ROLLBACK mm 0",
        "ROLLBACK mm 1001",
        "BOGUS 1 2 3",
        "TILE ok 9 8 7 6",
        "MOSAIC mm2 2 2 RGB",
        "PLACE mm2 0 ok",
        "REPORT mm2",
    ]


def err_domain_recovery():
    return [
        "PLACE ghost 0 nothing",
        "REPORT ghost",
        "CLEAR ghost 0",
        "ROLLBACK ghost 1",
        "MOSAIC dup 2 2 RGB",
        "MOSAIC dup 3 3 LUMA",
        "PLACE dup 0 missing",
        "PLACE dup 0 nothing",
        "TILE nothing 10 20 30 0",
        "PLACE dup 0 nothing",
        "PLACE dup 4 nothing",
        "CLEAR dup 0",
        "ROLLBACK dup 1",
        "TILE nothing 10 20 30 2",
        "PLACE dup 0 nothing",
        "PLACE dup 3 nothing",
        "CLEAR dup 0",
        "REPORT dup",
        "TILE rec 200 100 50 3",
        "MOSAIC rec 2 2 MIX",
        "PLACE rec 0 rec",
        "REPORT rec",
        "ROLLBACK rec 1",
        "PLACE rec 1 rec",
        "REPORT rec",
    ]


def build_scale(rng):
    lines = []
    tids = ["s%d" % i for i in range(10)]
    for tid in tids:
        lines.append("TILE %s %d %d %d %d" % (
            tid, rng.randrange(256), rng.randrange(256),
            rng.randrange(256), rng.randrange(2, 40)))
    mids = []
    grids = {}
    for i in range(5):
        mid = "sm%d" % i
        cols = rng.randrange(2, 10)
        rows = rng.randrange(2, 10)
        mode = rng.choice(["LUMA", "RGB", "MIX"])
        grids[mid] = cols * rows
        mids.append(mid)
        lines.append("MOSAIC %s %d %d %s" % (mid, cols, rows, mode))
    while len(lines) < 760:
        pick = rng.randrange(100)
        mid = rng.choice(mids)
        tid = rng.choice(tids)
        cells = grids[mid]
        if pick < 45:
            lines.append("PLACE %s %d %s" % (mid, rng.randrange(cells), tid))
        elif pick < 55:
            lines.append("CLEAR %s %d" % (mid, rng.randrange(cells)))
        elif pick < 65:
            lines.append("ROLLBACK %s %d" % (mid, rng.randrange(1, 6)))
        elif pick < 80:
            lines.append("REPORT %s" % mid)
        elif pick < 90:
            low = rng.randrange(0, 200)
            lo = [low, rng.randrange(0, 200), rng.randrange(0, 200)]
            hi = [min(255, lo[i] + rng.randrange(0, 56)) for i in range(3)]
            lines.append("FILTER %d %d %d %d %d %d %d" % (
                lo[0], lo[1], lo[2], hi[0], hi[1], hi[2],
                rng.randrange(1, 8)))
        elif pick < 96:
            lines.append("TILE %s %d %d %d %d" % (
                tid, rng.randrange(256), rng.randrange(256),
                rng.randrange(256), rng.randrange(0, 12)))
        elif pick < 99:
            mid = "sx%d" % len(mids)
            cols = rng.randrange(2, 7)
            rows = rng.randrange(2, 7)
            grids[mid] = cols * rows
            mids.append(mid)
            lines.append("MOSAIC %s %d %d %s" % (
                mid, cols, rows, rng.choice(["LUMA", "RGB", "MIX"])))
        else:
            lines.append("PLACE %s -1 %s" % (mid, tid))
    lines.append("EXIT")
    return lines


def build_churn(rng):
    lines = []
    tids = ["c%d" % i for i in range(6)]
    for idx, tid in enumerate(tids):
        lines.append("TILE %s %d %d %d %d" % (
            tid, rng.randrange(256), rng.randrange(256),
            rng.randrange(256), rng.randrange(4, 20)))
    mids = ["cm0", "cm1", "cm2"]
    for idx, mid in enumerate(mids):
        lines.append("MOSAIC %s 4 4 %s" % (
            mid, ["LUMA", "RGB", "MIX"][idx]))
    while len(lines) < 700:
        step = len(lines)
        mid = mids[step % 3]
        phase = step % 10
        tid = rng.choice(tids)
        if phase in (0, 1, 2, 8):
            lines.append("PLACE %s %d %s" % (mid, rng.randrange(16), tid))
        elif phase == 3:
            lines.append("REPORT %s" % mid)
        elif phase == 4:
            lines.append("ROLLBACK %s %d" % (mid, rng.randrange(1, 5)))
        elif phase == 5:
            lines.append("CLEAR %s %d" % (mid, rng.randrange(16)))
        elif phase == 6:
            low = rng.randrange(0, 180)
            lo = [low, rng.randrange(0, 180), rng.randrange(0, 180)]
            hi = [min(255, lo[i] + rng.randrange(0, 76)) for i in range(3)]
            lines.append("FILTER %d %d %d %d %d %d 3" % (
                lo[0], lo[1], lo[2], hi[0], hi[1], hi[2]))
        elif phase == 7:
            lines.append("TILE %s %d %d %d %d" % (
                tid, rng.randrange(256), rng.randrange(256),
                rng.randrange(256), rng.randrange(1, 14)))
        else:
            lines.append("REPORT %s" % mid)
    lines.append("QUIT")
    return lines


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    rng = random.Random(SEED)
    cases = []
    emit_case(cases, "01_smoke_basic", "smoke",
              "register two tiles, place and report", smoke_basic())
    emit_case(cases, "02_smoke_workflow", "smoke",
              "end-to-end mosaic workflow with undo", smoke_workflow())
    emit_case(cases, "03_func_tile_registry", "functional",
              "tile upsert, restock and filter registry", func_tile_registry())
    emit_case(cases, "04_func_place_overwrite", "functional",
              "overwrite accounting and rollback of placements",
              func_place_overwrite())
    emit_case(cases, "05_func_clear_stock", "functional",
              "clear restores stock and blocks double clear", func_clear_stock())
    emit_case(cases, "06_func_filter_window", "functional",
              "colour window filtering, top-K and distance order",
              func_filter_window())
    emit_case(cases, "07_func_report_modes", "functional",
              "same layout scored under LUMA, RGB and MIX", func_report_modes())
    emit_case(cases, "08_func_rollback_chain", "functional",
              "stacked rollbacks across two mosaics", func_rollback_chain())
    emit_case(cases, "09_func_leaderboard_multi", "functional",
              "multi-mosaic ranking via reports and filters",
              func_leaderboard_multi())
    emit_case(cases, "10_func_cross_state", "functional",
              "shared tile stock across mosaics", func_cross_state())
    emit_case(cases, "11_edge_empty", "boundary",
              "empty canvases, filters and no-history undo", edge_empty())
    emit_case(cases, "12_edge_thresholds", "boundary",
              "stock and cell index boundaries plus exact fits",
              edge_thresholds())
    emit_case(cases, "13_edge_zero_neg_extremes", "boundary",
              "zero, maximum, out-of-range and huge grid extremes",
              edge_zero_neg_extremes())
    emit_case(cases, "14_edge_single_and_ties", "boundary",
              "single cell plus equal-distance tie ordering",
              edge_single_and_ties())
    emit_case(cases, "15_cf_early_exits", "control_flow",
              "blank lines, EXIT/QUIT short circuit", cf_early_exits())
    emit_case(cases, "16_cf_loop_continue_break", "control_flow",
              "alternating place/clear/undo sweep", cf_loop_continue_break())
    emit_case(cases, "17_err_syntax_args", "error_handling",
              "arity, numeric, ident and range errors then recovery",
              err_syntax_args())
    emit_case(cases, "18_err_domain_recovery", "error_handling",
              "missing ids, empty cells, duplicates and recovery",
              err_domain_recovery())
    emit_case(cases, "19_stress_scale", "stress",
              "760 deterministic mixed commands over five mosaics",
              build_scale(rng))
    emit_case(cases, "20_stress_adversarial_churn", "stress",
              "700 interleaved create/place/clear/undo/query cycles",
              build_churn(rng))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p391_photo_mosaic_maker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
