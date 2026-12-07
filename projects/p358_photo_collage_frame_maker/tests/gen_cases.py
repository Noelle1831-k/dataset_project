"""Deterministic case generator for the collage frame engine (22 cases)."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")


def case_basic():
    return [
        "CANVAS 800 600",
        "IMAGE 1 400 300",
        "FRAME 1 12",
        "PLACE 1 1 1 0 0 400 300",
        "LIST",
        "STATS",
        "QUIT",
    ]


def case_workflow():
    return [
        "CANVAS 1000 800",
        "IMAGE 1 320 240",
        "IMAGE 2 500 500",
        "FRAME 10 8",
        "FRAME 20 0",
        "PLACE 1 1 10 0 0 320 240",
        "PLACE 2 2 20 400 100 500 500",
        "GEOM 1 10 20 320 240",
        "LIST",
        "RANK 2",
        "STATS",
        "QUIT",
    ]


def case_registry():
    return [
        "IMAGE 7 100 50",
        "IMAGE 7 10 10",
        "IMAGE 0 100 100",
        "IMAGE 8 200 200",
        "CANVAS 640 480",
        "STATS",
        "LIST",
        "QUIT",
    ]


def case_borders():
    return [
        "CANVAS 500 500",
        "IMAGE 1 300 200",
        "FRAME 1 0",
        "FRAME 2 10",
        "FRAME 3 64",
        "PLACE 1 1 1 0 0 300 200",
        "PLACE 2 1 2 100 100 300 200",
        "PLACE 3 1 3 200 200 64 64",
        "LIST",
        "STATS",
        "QUIT",
    ]


def case_geometry():
    return [
        "CANVAS 400 300",
        "IMAGE 1 100 100",
        "FRAME 5 4",
        "PLACE 1 1 5 0 0 100 100",
        "PLACE 2 1 5 300 200 100 100",
        "GEOM 1 50 50 120 80",
        "GEOM 9 0 0 50 50",
        "GEOM 2 0 0 400 300",
        "LIST",
        "STATS",
        "QUIT",
    ]


def case_drop_undo():
    return [
        "CANVAS 300 300",
        "IMAGE 1 100 100",
        "FRAME 1 2",
        "PLACE 1 1 1 0 0 100 100",
        "PLACE 2 1 1 100 100 100 100",
        "DROP 2",
        "DROP 2",
        "UNDO",
        "LIST",
        "UNDO",
        "LIST",
        "QUIT",
    ]


def case_list_order():
    return [
        "CANVAS 400 400",
        "IMAGE 1 50 50",
        "FRAME 1 1",
        "PLACE 3 1 1 10 10 50 50",
        "PLACE 1 1 1 10 10 50 50",
        "PLACE 2 1 1 0 40 50 50",
        "PLACE 4 1 1 200 0 50 50",
        "LIST",
        "QUIT",
    ]


def case_rank_ties():
    return [
        "CANVAS 900 900",
        "IMAGE 1 30 30",
        "FRAME 1 0",
        "PLACE 4 1 1 0 0 30 30",
        "PLACE 2 1 1 100 100 60 60",
        "PLACE 1 1 1 0 400 30 30",
        "PLACE 3 1 1 300 0 60 60",
        "PLACE 5 1 1 0 200 45 40",
        "RANK 10",
        "RANK 2",
        "RANK 0",
        "QUIT",
    ]


def case_stats():
    return [
        "CANVAS 1000 1000",
        "IMAGE 1 120 80",
        "IMAGE 2 90 90",
        "FRAME 1 3",
        "FRAME 2 0",
        "PLACE 1 1 1 0 0 120 80",
        "PLACE 2 2 2 200 0 90 90",
        "PLACE 3 1 1 0 500 120 80",
        "STATS",
        "QUIT",
    ]


def case_cross_state():
    return [
        "CANVAS 500 500",
        "IMAGE 1 100 100",
        "FRAME 1 5",
        "PLACE 1 1 1 0 0 100 100",
        "PLACE 2 1 1 200 200 100 100",
        "UNDO",
        "UNDO",
        "LIST",
        "UNDO",
        "STATS",
        "CANVAS 200 200",
        "LIST",
        "UNDO",
        "LIST",
        "QUIT",
    ]


def case_empty():
    return ["", "   ", "\t", "  \t  "]


def case_thresholds():
    return [
        "CANVAS 4096 4096",
        "IMAGE 1 2048 2048",
        "FRAME 1 64",
        "PLACE 1 1 1 0 0 2048 2048",
        "PLACE 2 1 1 2048 2048 2048 2048",
        "PLACE 3 1 1 4095 0 1 1",
        "PLACE 4 1 1 0 0 4097 1",
        "PLACE 5 1 1 0 4095 1 1",
        "RANK 3",
        "STATS",
        "QUIT",
    ]


def case_negatives():
    return [
        "CANVAS 10 10",
        "IMAGE 1 -5 100",
        "IMAGE 2 0 0",
        "IMAGE 3 1 1",
        "FRAME 1 -1",
        "FRAME 2 0",
        "PLACE 1 1 2 -1 0 1 1",
        "PLACE 2 1 2 0 0 0 1",
        "PLACE 3 1 2 0 0 1 1",
        "PLACE 4 999999999 2 0 0 1 1",
        "STATS",
        "LIST",
        "QUIT",
    ]


def case_single():
    return [
        "CANVAS 100 100",
        "IMAGE 1 40 40",
        "FRAME 1 2",
        "PLACE 1 1 1 0 0 40 40",
        "RANK 1",
        "RANK 5",
        "LIST",
        "STATS",
        "QUIT",
    ]


def case_early_exit():
    return [
        "CANVAS 200 200",
        "IMAGE 1 50 50",
        "FRAME 1 2",
        "PLACE 1 1 1 0 0 50 50",
        "QUIT",
        "PLACE 2 1 1 100 100 50 50",
        "STATS",
    ]


def case_control_flow():
    return [
        "BOGUS",
        "CANVAS 100 100",
        "PLACE 1 1 1 0 0 10 10",
        "IMAGE 1 10 10",
        "FRAME 1 1",
        "PLACE 1 1 1 0 0 10 10",
        "PLACE 2 1 1 90 90 10 10",
        "GEOM 2 90 90 10 10",
        "IMAGE 2 60 60",
        "PLACE 3 2 1 20 20 60 60",
        "DROP 2",
        "DROP 3",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST",
        "QUIT",
    ]


def case_syntax():
    return [
        "CANVAS",
        "CANVAS 100",
        "CANVAS 100 100 extra",
        "CANVAS 1.5 100",
        "IMAGE abc 10 10",
        "IMAGE 1 10",
        "FRAME 1",
        "FRAME 1 2 3",
        "PLACE 1 1 1 0 0 10 10 9",
        "DROP",
        "UNDO 5",
        "LIST extra",
        "RANK",
        "STATS 1",
        "QUIT",
    ]


def case_domain_recovery():
    return [
        "PLACE 1 1 1 0 0 10 10",
        "IMAGE 1 10 10",
        "FRAME 1 1",
        "PLACE 1 1 1 0 0 10 10",
        "CANVAS 100 100",
        "PLACE 1 1 1 0 0 10 10",
        "PLACE 1 1 1 0 0 10 10",
        "IMAGE 9 10 10",
        "PLACE 2 9 1 0 0 10 10",
        "FRAME 2 3",
        "PLACE 3 1 2 10 10 20 20",
        "LIST",
        "STATS",
        "QUIT",
    ]


def case_matte():
    return [
        "CANVAS 600 600",
        "IMAGE 1 120 90",
        "FRAME 1 0",
        "FRAME 2 1",
        "FRAME 3 30",
        "FRAME 4 64",
        "PLACE 1 1 1 0 0 120 90",
        "PLACE 2 1 2 130 0 120 90",
        "PLACE 3 1 3 260 0 120 90",
        "PLACE 4 1 4 390 0 120 90",
        "LIST",
        "STATS",
        "QUIT",
    ]


def case_capacity():
    lines = ["CANVAS 64 64", "IMAGE 1 8 8", "FRAME 1 0"]
    for pid in range(1, 257):
        x = (pid % 8) * 8
        y = ((pid // 8) % 8) * 8
        lines.append("PLACE %d 1 1 %d %d 8 8" % (pid, x, y))
    lines.extend(["PLACE 300 1 1 0 0 8 8", "STATS", "RANK 1", "QUIT"])
    return lines


def case_scale():
    rng = random.Random(2026)
    lines = ["CANVAS 1024 1024"]
    for iid in range(1, 21):
        lines.append("IMAGE %d %d %d" % (iid, rng.randint(40, 300), rng.randint(40, 300)))
    for fid in range(1, 6):
        lines.append("FRAME %d %d" % (fid, rng.choice([0, 2, 5, 9, 14])))
    count = 0
    while count < 600:
        op = rng.randint(0, 9)
        pid = rng.randint(1, 50)
        iid = rng.randint(1, 20)
        fid = rng.randint(1, 5)
        w = rng.randint(8, 200)
        h = rng.randint(8, 200)
        x = rng.randint(0, 1024 - w)
        y = rng.randint(0, 1024 - h)
        if op == 0:
            lines.append("PLACE %d %d %d %d %d %d %d" % (pid, iid, fid, x, y, w, h))
        elif op == 1:
            lines.append("GEOM %d %d %d %d %d" % (pid, x, y, w, h))
        elif op == 2:
            lines.append("DROP %d" % pid)
        elif op == 3:
            lines.append("UNDO")
        elif op == 4:
            lines.append("LIST")
        elif op == 5:
            lines.append("RANK %d" % rng.randint(1, 20))
        elif op == 6:
            lines.append("STATS")
        elif op == 7:
            lines.append("IMAGE %d %d %d" % (rng.randint(21, 40), rng.randint(20, 400), rng.randint(20, 400)))
        elif op == 8:
            lines.append("FRAME %d %d" % (rng.randint(6, 12), rng.randint(0, 64)))
        else:
            lines.append("GEOM %d 0 0 %d %d" % (pid, w, h))
        count += 1
    lines.extend(["LIST", "STATS", "QUIT"])
    return lines


def case_churn():
    rng = random.Random(777)
    lines = ["CANVAS 512 512"]
    for iid in range(1, 11):
        lines.append("IMAGE %d %d %d" % (iid, rng.randint(30, 200), rng.randint(30, 200)))
    for fid in range(1, 5):
        lines.append("FRAME %d %d" % (fid, rng.choice([0, 3, 7, 12])))
    count = 0
    while count < 400:
        pid = rng.randint(1, 15)
        kind = rng.randint(0, 5)
        w = rng.randint(10, 180)
        h = rng.randint(10, 180)
        x = rng.randint(0, 512 - w)
        y = rng.randint(0, 512 - h)
        if kind < 2:
            lines.append("PLACE %d %d %d %d %d %d %d" % (pid, rng.randint(1, 10), rng.randint(1, 4), x, y, w, h))
        elif kind == 2:
            lines.append("DROP %d" % pid)
        elif kind == 3:
            lines.append("UNDO")
        elif kind == 4:
            lines.append("GEOM %d %d %d %d %d" % (pid, x, y, w, h))
        else:
            lines.append("RANK %d" % rng.randint(1, 15))
        count += 1
    lines.extend(["LIST", "STATS", "QUIT"])
    return lines


CASES_SPEC = [
    ("01_smoke_basic", "smoke", "canvas, one framed placement, list and stats", case_basic),
    ("02_smoke_workflow", "smoke", "two images, two frames, geom update, rank", case_workflow),
    ("03_func_image_registry", "functional", "image registration incl duplicate and zero id", case_registry),
    ("04_func_frame_borders", "functional", "frame border thickness and matte arithmetic", case_borders),
    ("05_func_place_geom", "functional", "placement plus geometry updates and bounds", case_geometry),
    ("06_func_drop_undo", "functional", "drop twice then undo replay", case_drop_undo),
    ("07_func_list_order", "functional", "geometric ordering and pid tie-break", case_list_order),
    ("08_func_rank_ties", "functional", "rank ties, top-k clipping and invalid k", case_rank_ties),
    ("09_func_stats_aggregate", "functional", "aggregate totals, mean, max and min", case_stats),
    ("10_func_cross_state", "functional", "undo across placement and canvas reset", case_cross_state),
    ("11_edge_empty", "boundary", "blank and whitespace-only stdin", case_empty),
    ("12_edge_thresholds", "boundary", "exact canvas/image/border boundary sweep", case_thresholds),
    ("13_edge_zero_neg_extremes", "boundary", "zero, negative and oversized arguments", case_negatives),
    ("14_edge_single_and_ties", "boundary", "single placement, clipped rank, list of one", case_single),
    ("15_cf_early_exits", "control_flow", "QUIT stops processing remaining lines", case_early_exit),
    ("16_cf_loop_continue_break", "control_flow", "invalid lines skipped, recoveries, repeated undo", case_control_flow),
    ("17_err_syntax_args", "error_handling", "arity and number-format errors only", case_syntax),
    ("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery", case_domain_recovery),
    ("19_stress_scale", "stress", "600 deterministic mixed commands", case_scale),
    ("20_stress_adversarial_churn", "stress", "400 interleaved churn commands", case_churn),
    ("21_func_matte_borders", "functional", "matte arithmetic across border widths", case_matte),
    ("22_edge_capacity_limit", "boundary", "placement capacity limit and stats", case_capacity),
]


def main():
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for cid, tag, description, builder in CASES_SPEC:
        lines = builder()
        text = "\n".join(lines) + "\n"
        if cid == "11_edge_empty":
            text = "\n   \n\t\n  \t  \n"
        in_name = "cases/%s.in" % cid
        out_name = "cases/%s.out" % cid
        with open(os.path.join(BASE, in_name), "w", encoding="utf-8") as handle:
            handle.write(text)
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": in_name,
            "out_file": out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p358_photo_collage_frame_maker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
