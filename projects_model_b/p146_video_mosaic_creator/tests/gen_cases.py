"""Deterministic case generator for the Video Mosaic Creator CLI (seed 7777)."""

import json
import os
import random

TAGS = ("calm", "travel", "fast", "night")
CASES = []


def add(case_id, tag, description, lines):
    """Queue one case; lines are joined verbatim into the .in file."""
    CASES.append(
        {"id": case_id, "tag": tag, "description": description, "lines": list(lines)}
    )


def reg(clip_id, duration, motion, tag):
    return "REGISTER %s %d %d %s" % (clip_id, duration, motion, tag)


def build_smoke():
    add(
        "01_smoke_basic",
        "smoke",
        "Register three clips, fill a 2x2 grid and render at 1.0x.",
        [
            reg("intro", 2400, 320, "calm"),
            reg("drone", 1800, 610, "travel"),
            reg("burst", 900, 940, "fast"),
            "GRID 2 2",
            "LAYER 0 intro",
            "LAYER 1 drone",
            "LAYER 3 burst",
            "FILTER 0 *",
            "RENDER 10000",
            "EXIT",
        ],
    )
    add(
        "02_smoke_workflow",
        "smoke",
        "Create, layout, render, remove a layered clip, then undo the removal.",
        [
            reg("a1", 3000, 500, "calm"),
            reg("b2", 2200, 880, "fast"),
            "GRID 1 2",
            "LAYER 0 a1",
            "LAYER 1 b2",
            "RENDER 15000",
            "REMOVE b2",
            "FILTER 0 *",
            "ROLLBACK 1",
            "FILTER 600 *",
            "EXIT",
        ],
    )


def build_functional():
    add(
        "03_func_register_remove",
        "functional",
        "Library counters across registrations and removals, including cell cleanup.",
        [
            reg("k1", 800, 120, "calm"),
            reg("k2", 1600, 640, "travel"),
            reg("k3", 2600, 980, "fast"),
            reg("k4", 4000, 300, "night"),
            "GRID 2 2",
            "LAYER 0 k1",
            "LAYER 2 k2",
            "REMOVE k2",
            "FILTER 0 *",
            "REMOVE k4",
            "FILTER 0 *",
            "EXIT",
        ],
    )
    add(
        "04_func_grid_resize",
        "functional",
        "Grid shrinking evicts out-of-range cells and reports dropped counts.",
        [
            "GRID 3 2",
            reg("g1", 1000, 210, "calm"),
            reg("g2", 2000, 420, "travel"),
            reg("g3", 3000, 630, "fast"),
            reg("g4", 4000, 840, "night"),
            "LAYER 0 g1",
            "LAYER 1 g2",
            "LAYER 4 g3",
            "LAYER 5 g4",
            "GRID 2 2",
            "RENDER 10000",
            "GRID 1 1",
            "FILTER 0 *",
            "GRID 4 4",
            "LAYER 15 g2",
            "EXIT",
        ],
    )
    add(
        "05_func_layer_relocate",
        "functional",
        "Cell replacement and clip relocation drive the moved counter.",
        [
            "GRID 2 2",
            reg("ra", 1200, 260, "calm"),
            reg("rb", 2400, 520, "travel"),
            reg("rc", 3600, 780, "night"),
            "LAYER 0 ra",
            "LAYER 0 rb",
            "LAYER 3 ra",
            "LAYER 1 ra",
            "LAYER 1 ra",
            "FILTER 0 *",
            "RENDER 10000",
            "EXIT",
        ],
    )
    add(
        "06_func_filter_tags",
        "functional",
        "Tag and motion predicates plus multi-key ordering with tied motion.",
        [
            reg("t1", 1000, 500, "calm"),
            reg("t2", 1000, 500, "calm"),
            reg("t3", 2000, 500, "calm"),
            reg("t4", 1500, 700, "travel"),
            reg("t5", 2500, 100, "calm"),
            "GRID 3 3",
            "LAYER 2 t5",
            "FILTER 500 calm",
            "FILTER 0 *",
            "FILTER 700 travel",
            "FILTER 1000 *",
            "EXIT",
        ],
    )
    add(
        "07_func_render_metrics",
        "functional",
        "Odd/even render rollups, p90, outliers and extreme speed scaling.",
        [
            "GRID 3 3",
            reg("r1", 1000, 200, "calm"),
            reg("r2", 1200, 320, "calm"),
            reg("r3", 1400, 440, "travel"),
            reg("r4", 1600, 560, "fast"),
            reg("r5", 9000, 700, "night"),
            "LAYER 0 r1",
            "LAYER 1 r2",
            "LAYER 2 r3",
            "LAYER 3 r4",
            "LAYER 4 r5",
            "RENDER 10000",
            "RENDER 40000",
            "RENDER 100",
            "REMOVE r5",
            "RENDER 10000",
            "EXIT",
        ],
    )
    add(
        "08_func_rollback_chain",
        "functional",
        "Chained undos across register, grid and layer snapshots.",
        [
            reg("u1", 1000, 100, "calm"),
            reg("u2", 2000, 200, "travel"),
            "GRID 2 2",
            "LAYER 0 u1",
            "LAYER 1 u2",
            "FILTER 0 *",
            "ROLLBACK 1",
            "FILTER 0 *",
            "ROLLBACK 2",
            "RENDER 10000",
            "ROLLBACK 9",
            "ROLLBACK 2",
            "FILTER 0 *",
            "EXIT",
        ],
    )
    add(
        "09_func_cross_command_state",
        "functional",
        "Removal plus resize drops every placement, then re-layering restores it.",
        [
            "GRID 1 3",
            reg("m1", 500, 300, "calm"),
            reg("m2", 700, 800, "travel"),
            reg("m3", 900, 100, "calm"),
            "LAYER 0 m1",
            "LAYER 1 m2",
            "LAYER 2 m3",
            "REMOVE m2",
            "GRID 3 3",
            "LAYER 8 m1",
            "FILTER 0 *",
            "GRID 1 1",
            "FILTER 0 *",
            "LAYER 0 m3",
            "RENDER 20000",
            "EXIT",
        ],
    )
    add(
        "10_func_top_ranking",
        "functional",
        "Top-3 truncation with motion, duration and id tie-breaks.",
        [
            "GRID 2 3",
            reg("z9", 2000, 600, "calm"),
            reg("a1", 2000, 600, "calm"),
            reg("m5", 1000, 600, "travel"),
            reg("b2", 4000, 900, "fast"),
            reg("c3", 3000, 100, "night"),
            reg("d4", 5000, 600, "calm"),
            "LAYER 0 z9",
            "LAYER 1 a1",
            "LAYER 2 m5",
            "LAYER 3 b2",
            "LAYER 4 c3",
            "LAYER 5 d4",
            "RENDER 25000",
            "RENDER 10000",
            "FILTER 600 *",
            "EXIT",
        ],
    )


def build_boundary():
    add(
        "11_edge_empty",
        "boundary",
        "Empty queries on a virgin engine stay graceful.",
        [
            "",
            "FILTER 0 *",
            "RENDER 10000",
            "ROLLBACK 1",
            "GRID 1 1",
            "FILTER 900 travel",
            "   ",
            "RENDER 40000",
            "EXIT",
        ],
    )
    add(
        "12_edge_thresholds",
        "boundary",
        "Exact bound sweeps for duration, motion, speed and 12x12 capacity.",
        [
            reg("lo", 100, 0, "calm"),
            reg("hi", 60000, 1000, "fast"),
            reg("al", 1000, 899, "calm"),
            reg("am", 1000, 900, "calm"),
            "GRID 12 12",
            "LAYER 0 lo",
            "LAYER 143 hi",
            "LAYER 144 lo",
            "RENDER 100",
            "RENDER 40000",
            "GRID 12 13",
            "GRID 13 12",
            reg("d0", 99, 0, "calm"),
            reg("d1", 60001, 0, "calm"),
            reg("s0", 100, 1001, "calm"),
            "EXIT",
        ],
    )
    add(
        "13_edge_zero_neg_extremes",
        "boundary",
        "Signed, zero-padded, oversized and zero-valued tokens.",
        [
            reg("zero", 100, 0, "calm"),
            "LAYER 0 zero",
            reg("neg", 1000, -1, "calm"),
            "REGISTER plus 1000 +5 calm",
            "REGISTER pad 0100 5 calm",
            "REGISTER pad2 999999999999 5 calm",
            "REGISTER pad3 9999999999999 5 calm",
            "GRID 0 1",
            "GRID 1 0",
            "RENDER 0",
            "RENDER 40001",
            "ROLLBACK 0",
            "FILTER -1 *",
            "RENDER 100",
            "FILTER 0 *",
            "EXIT",
        ],
    )
    add(
        "14_edge_single_and_ties",
        "boundary",
        "Single-cell capacity, repeated layering and equal-metric ordering.",
        [
            "GRID 1 1",
            reg("solo", 3333, 0, "calm"),
            "LAYER 0 solo",
            "LAYER 0 solo",
            "LAYER 1 solo",
            "RENDER 10000",
            "RENDER 30000",
            reg("twin_a", 2000, 500, "night"),
            reg("twin_b", 2000, 500, "night"),
            reg("twin_c", 2000, 500, "calm"),
            "FILTER 500 *",
            "GRID 2 2",
            "LAYER 0 twin_c",
            "LAYER 1 twin_b",
            "LAYER 2 twin_a",
            "RENDER 10000",
            "EXIT",
        ],
    )


def build_control_flow():
    add(
        "15_cf_early_exits",
        "control_flow",
        "Blank lines, case folding and EXIT stopping the stream early.",
        [
            "",
            "register cf1 1500 250 calm",
            "Filter 0 *",
            "GRID 2 2",
            "  LAYER 0 cf1  ",
            "",
            "render 20000",
            "EXIT",
            "FILTER 0 *",
            "REGISTER after_exit 1000 100 calm",
            "QUIT",
        ],
    )
    add(
        "16_cf_loop_continue_break",
        "control_flow",
        "Alternating invalid and valid lines, QUIT as the loop break.",
        [
            "REGISTER lf1 1200 400 calm",
            "",
            "LAYER 0 lf1",
            "",
            "RENDER 10000",
            "GRID 2 2",
            "",
            "FILTER 0 *",
            "REMOVE ghost",
            "FILTER 0 *",
            "LAYER 3 lf1",
            "FILTER 0 *",
            "RENDER 10000",
            "QUIT",
            "REGISTER ignored 500 500 calm",
        ],
    )


def build_errors():
    add(
        "17_err_syntax_args",
        "error_handling",
        "Arity, lexical, tag and command errors each followed by a valid recovery.",
        [
            "REGISTER",
            "FILTER 0 *",
            "REGISTER only_id",
            "REGISTER x 1000 100",
            "REGISTER x2 1000 100 calm extra",
            "REGISTER X 1000 100 calm",
            "REGISTER x_1 1000 100 CALM",
            "GRID",
            "GRID 2",
            "GRID 2 two",
            "LAYER",
            "LAYER 0",
            "LAYER abc er1",
            "FILTER",
            "FILTER abc calm",
            "FILTER 0 CALM",
            "RENDER",
            "RENDER 10k",
            "NOPE 1 2",
            "REMOVE",
            reg("er1", 1000, 100, "calm"),
            "GRID 2 2",
            "LAYER 0 er1",
            "FILTER 0 *",
            "EXIT",
        ],
    )

    filler = ["REGISTER f%d 500 100 calm" % i for i in range(199)]
    add(
        "18_err_domain_recovery",
        "error_handling",
        "Duplicate, missing, out-of-range and limit errors, then recovery and undo.",
        [
            reg("d1", 1000, 500, "calm"),
            reg("d1", 2000, 600, "fast"),
            "REMOVE ghost",
            "GRID 2 2",
            "LAYER 4 d1",
            "LAYER 0 ghost",
            "LAYER 0 d1",
            "ROLLBACK 5",
            "ROLLBACK zz",
            "ROLLBACK 0",
            "FILTER 0 *",
            "ROLLBACK 2",
            "FILTER 0 *",
        ]
        + filler
        + [
            reg("over", 500, 100, "calm"),
            "REMOVE f198",
            reg("over", 500, 100, "calm"),
            "FILTER 900 *",
            "EXIT",
        ],
    )


def stress_scale(rng):
    """503 lines: register 118 clips, then 380 mixed mutations and queries."""
    lines = ["GRID 4 4"]
    ids = []
    for i in range(118):
        clip_id = "s%03d" % i
        lines.append(
            reg(clip_id, rng.randrange(100, 60001), rng.randrange(0, 1001), rng.choice(TAGS))
        )
        ids.append(clip_id)
    for _ in range(380):
        op = rng.randrange(0, 100)
        if op < 40:
            lines.append("LAYER %d %s" % (rng.randrange(0, 16), rng.choice(ids)))
        elif op < 58:
            lines.append(
                "FILTER %d %s" % (rng.choice([0, 200, 400, 700, 900]), rng.choice(TAGS + ("*",)))
            )
        elif op < 76:
            lines.append("RENDER %d" % rng.choice([100, 5000, 10000, 17500, 40000]))
        elif op < 86:
            lines.append("REMOVE %s" % rng.choice(ids))
        elif op < 94:
            lines.append("GRID %d %d" % (rng.choice([1, 2, 3, 4, 5]), rng.choice([1, 2, 3, 4, 6])))
        else:
            lines.append("ROLLBACK %d" % rng.choice([1, 2, 3]))
    lines.extend(["FILTER 0 *", "RENDER 10000", "ROLLBACK 5", "EXIT"])
    return lines


def stress_churn(rng):
    """645 lines: create/update/remove/rollback/query churn with bad batches."""
    lines = ["GRID 3 3"]
    live = []
    seq = 0
    for step in range(320):
        seq += 1
        clip_id = "c%03d" % seq
        lines.append(
            reg(clip_id, rng.randrange(100, 30001), rng.randrange(0, 1001), rng.choice(TAGS))
        )
        live.append(clip_id)
        kind = step % 6
        if kind == 0:
            lines.append("LAYER %d %s" % (rng.randrange(0, 9), live[-1]))
        elif kind == 1:
            lines.append("REMOVE %s" % rng.choice(live))
        elif kind == 2:
            lines.append("FILTER %d *" % rng.choice([0, 500, 900]))
        elif kind == 3:
            lines.append("RENDER %d" % rng.choice([2500, 10000, 30000]))
        elif kind == 4:
            lines.append("ROLLBACK %d" % rng.choice([1, 2, 4]))
            lines.append("GRID %d %d" % (rng.choice([2, 3]), rng.choice([2, 3])))
        else:
            lines.append("LAYER 12 %s" % rng.choice(live))
            lines.append("REGISTER %s -5 400 calm" % clip_id)
    lines.extend(["FILTER 0 *", "RENDER 12000", "ROLLBACK 1", "EXIT"])
    return lines


def build_stress():
    rng = random.Random(7777)
    scale = stress_scale(rng)
    churn = stress_churn(rng)
    add(
        "19_stress_scale",
        "stress",
        "503-line deterministic sweep of registers, layers, filters and renders.",
        scale,
    )
    add(
        "20_stress_adversarial_churn",
        "stress",
        "751-line churn of creates, removals, rollbacks and rejected batches.",
        churn,
    )


def write_all():
    base = os.path.dirname(os.path.abspath(__file__))
    cases_dir = os.path.join(base, "cases")
    os.makedirs(cases_dir, exist_ok=True)
    entries = []
    for case in CASES:
        in_name = "cases/%s.in" % case["id"]
        out_name = "cases/%s.out" % case["id"]
        with open(os.path.join(base, in_name), "w", encoding="utf-8", newline="\n") as handle:
            handle.write("\n".join(case["lines"]) + "\n")
        entries.append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": in_name,
                "out_file": out_name,
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": case["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p146_video_mosaic_creator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(base, "manifest.json"), "w", encoding="utf-8", newline="\n") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(entries)


def main():
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    total = write_all()
    print("cases=%d" % total)


if __name__ == "__main__":
    main()
