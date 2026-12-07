"""Deterministic generator for the p265_texture_maker case corpus."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
MANIFEST = os.path.join(ROOT, "manifest.json")
DEFAULT_TIMEOUT = 2000

CASES_SPEC = []


def emit(case_id, tag, description, lines):
    if not lines:
        text = ""
    else:
        text = "\n".join(lines) + "\n"
    if case_id == "11_edge_empty":
        text = "   \n\n\t\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES_SPEC.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": DEFAULT_TIMEOUT,
        "description": description,
    })


def rect_cmds(rnd, width, height, count):
    lines = []
    for _ in range(count):
        x0 = rnd.randrange(width)
        x1 = rnd.randrange(x0, width)
        y0 = rnd.randrange(height)
        y1 = rnd.randrange(y0, height)
        lines.append("RECT %d %d %d %d %d" % (x0, y0, x1, y1, rnd.randrange(256)))
    return lines


def build_smoke():
    emit("01_smoke_basic", "smoke", "new canvas, set pixel, stats", [
        "NEW 3 3 0",
        "SET 1 1 255",
        "STAT 0 0 2 2",
        "STATS",
        "QUIT",
    ])
    emit("02_smoke_workflow", "smoke", "paint, noise, blend, rank, undo", [
        "NEW 5 4 8",
        "RECT 0 0 4 0 200",
        "NOISE 11 10 2",
        "BLEND MUL 1 1 4 3 180 5000",
        "RANK 2",
        "STATS",
        "UNDO 1",
        "STATS",
        "QUIT",
    ])


def build_functional():
    emit("03_func_new_set", "functional", "canvas creation and single pixel writes", [
        "NEW 6 5 12",
        "SET 0 0 240",
        "SET 5 4 7",
        "SET 2 3 99",
        "STAT 0 0 5 4",
        "RANK 3",
        "QUIT",
    ])
    emit("04_func_rect_fill", "functional", "rect fills and painted counts", [
        "NEW 7 6 0",
        "RECT 0 0 6 0 255",
        "RECT 1 2 5 4 64",
        "RECT 6 5 6 5 128",
        "STAT 1 2 5 4",
        "STATS",
        "QUIT",
    ])
    emit("05_func_noise_sealed", "functional", "cell noise offsets and clamping", [
        "NEW 8 8 128",
        "NOISE 2026 30 1",
        "STATS",
        "NOISE 2026 30 1",
        "STATS",
        "NOISE 7 0 4",
        "STATS",
        "QUIT",
    ])
    emit("06_func_blend_modes", "functional", "all four blend modes and alpha", [
        "NEW 4 4 100",
        "BLEND ADD 0 0 3 3 60 10000",
        "STATS",
        "BLEND MUL 0 0 3 3 200 10000",
        "STATS",
        "BLEND SUB 0 0 3 3 90 10000",
        "STATS",
        "BLEND SET 1 1 2 2 33 2500",
        "STAT 1 1 2 2",
        "QUIT",
    ])
    emit("07_func_stat_range", "functional", "range scans over rectangles", [
        "NEW 9 7 5",
        "RECT 2 2 6 5 200",
        "STAT 0 0 8 6",
        "STAT 2 2 6 5",
        "STAT 0 0 0 0",
        "STAT 7 6 8 6",
        "QUIT",
    ])
    emit("08_func_rank_ties", "functional", "ranking ties broken by ascending value", [
        "NEW 6 6 9",
        "RECT 0 0 5 0 77",
        "RECT 0 1 5 1 33",
        "SET 0 2 77",
        "SET 1 2 33",
        "SET 2 2 201",
        "RANK 16",
        "QUIT",
    ])
    emit("09_func_undo_chain", "functional", "stacked undo replay", [
        "NEW 4 4 10",
        "SET 0 0 250",
        "RECT 1 1 3 3 20",
        "UNDO 1",
        "STATS",
        "UNDO 1",
        "STATS",
        "UNDO 5",
        "STATS",
        "QUIT",
    ])
    emit("10_func_cross_state", "functional", "interleaved mutations share state", [
        "NEW 5 5 40",
        "RECT 0 0 4 1 220",
        "BLEND ADD 0 2 4 4 10 3000",
        "NOISE 5 12 2",
        "RANK 4",
        "STAT 0 2 4 4",
        "UNDO 2",
        "BLEND SUB 0 0 4 0 15 7500",
        "STATS",
        "QUIT",
    ])


def build_boundary():
    emit("11_edge_empty", "boundary", "blank and whitespace-only stdin", [])
    emit("12_edge_thresholds", "boundary", "exact boundary comparisons", [
        "NEW 4 4 0",
        "SET 0 0 1",
        "SET 3 3 254",
        "BLEND SET 0 0 3 3 255 10000",
        "STAT 0 0 3 3",
        "BLEND SET 0 0 0 0 0 0",
        "STAT 0 0 0 0",
        "BLEND ADD 3 3 3 3 1 9999",
        "STAT 3 3 3 3",
        "RANK 1",
        "RANK 16",
        "UNDO 0",
        "STATS",
        "QUIT",
    ])
    emit("13_edge_zero_neg_extremes", "boundary", "zero values, negative args, extremes", [
        "NEW 2 2 0",
        "SET 0 0 0",
        "SET 1 1 255",
        "BLEND SUB 0 0 1 1 255 10000",
        "STAT 0 0 1 1",
        "STATS",
        "SET -1 0 10",
        "SET 0 0 -5",
        "SET 0 0 256",
        "BLEND ADD 0 0 1 1 255 20000",
        "STATS",
        "QUIT",
    ])
    emit("14_edge_single_and_ties", "boundary", "single pixel canvas and tie sweeps", [
        "NEW 1 1 77",
        "STATS",
        "SET 0 0 77",
        "RANK 16",
        "UNDO 1",
        "STATS",
        "NEW 2 2 5",
        "SET 0 0 5",
        "SET 1 1 5",
        "SET 0 1 9",
        "SET 1 0 9",
        "RANK 2",
        "QUIT",
    ])


def build_control_flow():
    emit("15_cf_early_exits", "control_flow", "guard clauses before canvas exists", [
        "SET 0 0 5",
        "RECT 0 0 1 1 5",
        "NOISE 1 5 1",
        "BLEND ADD 0 0 1 1 5 5000",
        "UNDO 1",
        "STAT 0 0 0 0",
        "RANK 2",
        "STATS",
        "NEW 3 3 1",
        "SET 2 2 9",
        "STATS",
        "QUIT",
    ])
    emit("16_cf_loop_continue_break", "control_flow", "masked sweeps, early stop, alternating modes", [
        "NEW 8 6 30",
        "RECT 0 0 7 2 250",
        "RECT 0 3 7 5 20",
        "NOISE 9 20 1",
        "BLEND MUL 0 0 7 1 0 5000",
        "BLEND ADD 0 4 7 5 5 9000",
        "STAT 0 0 7 2",
        "STAT 0 3 7 5",
        "RANK 3",
        "UNDO 1",
        "UNDO 1",
        "STATS",
        "QUIT",
    ])


def build_errors():
    emit("17_err_syntax_args", "error_handling", "bad syntax and argument shapes", [
        "NEW 4 4",
        "NEW 4 4 5 6",
        "NEW abc 4 5",
        "NEW 0 4 5",
        "NEW 65 4 5",
        "SET 0 0",
        "SET x 0 5",
        "RECT 0 0 1",
        "BLEND HUE 0 0 1 1 5 100",
        "UNDO",
        "RANK 0",
        "RANK 99",
        "NOPE 1 2",
        "STAT",
        "QUIT",
    ])
    emit("18_err_domain_recovery", "error_handling", "domain errors followed by recovery", [
        "NEW 5 5 0",
        "SET 5 0 10",
        "SET 0 5 10",
        "RECT 3 3 1 1 10",
        "BLEND ADD 4 4 3 3 10 100",
        "BLEND ADD 0 0 4 4 10 -1",
        "NOISE 1 300 1",
        "NOISE 1 5 0",
        "STAT 0 0 5 5",
        "RECT 0 0 4 4 12",
        "STATS",
        "SET 4 4 255",
        "RANK 2",
        "QUIT",
    ])


def build_stress():
    rnd = random.Random(2027)
    lines = ["NEW 30 30 0"]
    lines += rect_cmds(rnd, 30, 30, 30)
    for i in range(520):
        pick = i % 8
        if pick == 0:
            lines.append("SET %d %d %d" % (rnd.randrange(30), rnd.randrange(30), rnd.randrange(256)))
        elif pick == 1:
            lines += rect_cmds(rnd, 30, 30, 1)
        elif pick == 2:
            lines.append("NOISE %d %d %d" % (rnd.randrange(500), rnd.randrange(0, 40), rnd.randrange(1, 9)))
        elif pick == 3:
            x0 = rnd.randrange(30)
            x1 = rnd.randrange(x0, 30)
            y0 = rnd.randrange(30)
            y1 = rnd.randrange(y0, 30)
            mode = rnd.choice(["SET", "ADD", "MUL", "SUB"])
            lines.append("BLEND %s %d %d %d %d %d %d" % (
                mode, x0, y0, x1, y1, rnd.randrange(256), rnd.randrange(0, 10001)))
        elif pick == 4:
            lines.append("STAT %d %d %d %d" % (0, 0, rnd.randrange(29), rnd.randrange(29)))
        elif pick == 5:
            lines.append("RANK %d" % rnd.randrange(1, 17))
        elif pick == 6:
            lines.append("STATS")
        else:
            lines.append("UNDO %d" % rnd.randrange(1, 4))
    lines.append("STATS")
    lines.append("QUIT")
    emit("19_stress_scale", "stress", "520 mixed mutations and queries", lines)

    rnd2 = random.Random(2028)
    churn = ["NEW 16 16 60"]
    for i in range(620):
        pick = i % 9
        if pick == 0:
            churn.append("SET %d %d %d" % (rnd2.randrange(16), rnd2.randrange(16), rnd2.randrange(256)))
        elif pick == 1:
            x0 = rnd2.randrange(16)
            y0 = rnd2.randrange(16)
            churn.append("RECT %d %d %d %d %d" % (x0, y0, rnd2.randrange(x0, 16), rnd2.randrange(y0, 16), rnd2.randrange(256)))
        elif pick == 2:
            churn.append("NOISE %d %d %d" % (rnd2.randrange(99), rnd2.randrange(0, 60), rnd2.randrange(1, 17)))
        elif pick == 3:
            churn.append("UNDO %d" % rnd2.randrange(1, 5))
        elif pick == 4:
            churn.append("STAT 0 0 %d %d" % (rnd2.randrange(15), rnd2.randrange(15)))
        elif pick == 5:
            churn.append("STATS")
        elif pick == 6:
            churn.append("RANK %d" % rnd2.randrange(1, 9))
        elif pick == 7:
            x0 = rnd2.randrange(16)
            y0 = rnd2.randrange(16)
            churn.append("BLEND %s %d %d %d %d %d %d" % (
                rnd2.choice(["ADD", "MUL", "SUB"]), x0, y0, rnd2.randrange(x0, 16),
                rnd2.randrange(y0, 16), rnd2.randrange(256), rnd2.randrange(0, 10001)))
        else:
            churn.append("SET %d %d %d" % (rnd2.randrange(16), rnd2.randrange(16), rnd2.randrange(256)))
    churn.append("UNDO 40")
    churn.append("STATS")
    churn.append("QUIT")
    emit("20_stress_adversarial_churn", "stress", "churn of mutations, undos and queries", churn)


def build_extra():
    emit("21_edge_tiny_canvas", "boundary", "one-pixel and one-row canvases", [
        "NEW 1 1 0",
        "NOISE 3 5 1",
        "STAT 0 0 0 0",
        "STATS",
        "NEW 4 1 200",
        "BLEND MUL 0 0 3 0 128 10000",
        "STATS",
        "QUIT",
    ])
    emit("22_func_undo_cap", "functional", "undo depth is capped at 64 frames", [
        "NEW 10 10 0",
    ] + ["SET %d %d %d" % (i % 10, i // 10, i % 256) for i in range(70)] + [
        "UNDO 70",
        "STATS",
        "UNDO 70",
        "STATS",
        "QUIT",
    ])


def main():
    os.makedirs(CASES, exist_ok=True)
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    build_extra()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p265_texture_maker",
        "default_timeout_ms": DEFAULT_TIMEOUT,
        "float_tol": None,
        "cases": CASES_SPEC,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d" % len(CASES_SPEC))


if __name__ == "__main__":
    main()
