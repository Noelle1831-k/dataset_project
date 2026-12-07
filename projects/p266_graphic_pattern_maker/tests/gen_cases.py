"""Deterministic semantic-preservation case generator (seed 2026)."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = []
RNG = random.Random(2026)

CROSS = "DEF cross 3 3 040404040"
TRI = "DEF tri 2 3 123456"
BLOCK = "DEF block 2 2 1122"


def add(case_id, tag, desc, lines):
    text = ""
    if lines:
        text = "\n".join(lines) + "\n"
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": desc,
        "text": text,
    })


add("01_smoke_basic", "smoke", "init, define one pattern, stamp it and read a pixel", [
    "INIT 6 4",
    CROSS,
    "APPLY cross 1 0 1 0 100",
    "PIX 2 1",
    "PIX 0 0",
    "STATS",
])
add("02_smoke_workflow", "smoke", "stamp, fill, undo and report in one session", [
    "INIT 8 6",
    CROSS,
    "APPLY cross 2 1 1 0 100",
    "FILL 0 0 1 1 5",
    "STATS",
    "UNDO 1",
    "STATS",
    "UNDO 1",
    "PIX 2 1",
])
add("03_func_init_def", "functional", "re-init keeps library, resets canvas and history", [
    "INIT 5 5",
    CROSS,
    "APPLY cross 1 1 1 0 100",
    "INIT 4 3",
    "APPLY cross 0 0 1 0 100",
    "STATS",
    "DEF block 2 2 1122",
    "DEF block 2 2 1122",
])
add("04_func_apply_scale", "functional", "integer upscaling of every opaque template cell", [
    "INIT 10 8",
    "DEF dot 1 1 6",
    "APPLY dot 0 0 1 0 100",
    "APPLY dot 2 0 2 0 100",
    "APPLY dot 6 4 3 0 100",
    "PIX 3 0",
    "PIX 2 1",
    "STATS",
])
add("05_func_rotation", "functional", "quarter turns of an asymmetric 2x2 template", [
    "INIT 9 3",
    "DEF q 2 2 1234",
    "APPLY q 0 0 1 0 100",
    "APPLY q 3 0 1 90 100",
    "APPLY q 6 0 1 180 100",
    "STATS",
])
add("06_func_opacity_blend", "functional", "integer blending against existing pixel values", [
    "INIT 5 5",
    "FILL 0 0 4 4 8",
    TRI,
    "APPLY tri 0 0 1 0 50",
    "APPLY tri 2 2 1 90 25",
    "APPLY tri 0 3 1 180 100",
    "STATS",
])
add("07_func_fill_ranges", "functional", "rectangular fills with inclusive bounds", [
    "INIT 7 5",
    "FILL 1 1 3 2 4",
    "FILL 0 4 6 4 9",
    "FILL 5 0 5 1 2",
    "PIX 3 2",
    "PIX 4 2",
    "STATS",
])
add("08_func_undo_replay", "functional", "multi-step rollback replays older snapshots", [
    "INIT 4 4",
    "FILL 0 0 3 3 1",
    "FILL 0 0 1 1 2",
    BLOCK,
    "APPLY block 2 2 1 0 100",
    "UNDO 1",
    "PIX 2 2",
    "UNDO 2",
    "STATS",
    "UNDO 1",
    "STATS",
])
add("09_func_pix_stats", "functional", "pixel probes plus aggregate mean arithmetic", [
    "INIT 6 6",
    "DEF ring 3 3 234343432",
    "APPLY ring 1 1 1 0 100",
    "PIX 0 0",
    "PIX 2 2",
    "PIX 4 4",
    "STATS",
    "RANK",
])
add("10_func_cross_state", "functional", "several templates, ties and ranking order", [
    "INIT 8 8",
    "DEF a 2 2 1111",
    "DEF b 2 2 3333",
    "DEF c 2 2 5555",
    TRI,
    "APPLY a 0 0 1 0 100",
    "APPLY b 3 0 1 0 100",
    "APPLY c 6 0 1 0 100",
    "APPLY tri 0 4 2 270 100",
    "STATS",
])
add("11_edge_empty", "boundary", "blank and whitespace-only input yields no output", [
    "   ",
    "",
    "  \t  ",
])
add("12_edge_thresholds", "boundary", "exact threshold sweeps for opacity, scale and bounds", [
    "INIT 4 4",
    "DEF p 2 2 7777",
    "APPLY p 0 0 1 0 0",
    "APPLY p 0 0 1 0 1",
    "PIX 0 0",
    "APPLY p 0 0 1 0 99",
    "PIX 0 0",
    "APPLY p 0 0 1 0 100",
    "PIX 0 0",
    "APPLY p 0 0 4 0 100",
    "APPLY p 0 0 1 270 30",
    "PIX 3 3",
    "PIX 4 0",
    "UNDO 0",
    "UNDO 1",
])
add("13_edge_zero_neg_extremes", "boundary", "zero, negative and oversized numeric arguments", [
    "INIT 0 0",
    "INIT -3 4",
    "INIT 65 2",
    "INIT 64 65",
    "INIT 1000000001 1",
    "DEF z 0 2 4",
    "DEF z 2 2 99",
    "DEF z 2 2 1234567",
    "FILL -1 0 2 2 3",
    "FILL 0 0 2 2 -4",
    "FILL 2 2 0 0 5",
    "INIT 2 2",
    "FILL 0 0 1 1 9",
    "PIX 0 0",
    "UNDO -2",
])
add("14_edge_single_and_ties", "boundary", "single cell canvas plus equal-count colour ties", [
    "INIT 1 1",
    "DEF one 1 1 3",
    "APPLY one 0 0 1 0 100",
    "PIX 0 0",
    "STATS",
    "INIT 6 6",
    "DEF s 3 3 111111111",
    "APPLY s 0 0 1 0 100",
    "FILL 0 3 2 5 5",
    "FILL 3 0 5 2 7",
    "STATS",
])
add("15_cf_early_exits", "control_flow", "guard clauses fire before init and QUIT halts the stream", [
    "STATS",
    "PIX 0 0",
    "APPLY ghost 0 0 1 0 50",
    "UNDO 2",
    "INIT 3 3",
    "QUIT",
    "INIT 9 9",
    "FILL 0 0 8 8 1",
])
add("16_cf_loop_continue_break", "control_flow", "transparent template cells skip writes, edges clip", [
    "INIT 7 5",
    "DEF sparse 4 4 1000023000004500",
    "APPLY sparse 0 0 1 0 100",
    "APPLY sparse 3 1 2 90 60",
    "APPLY sparse 6 4 1 180 100",
    "PIX 0 0",
    "PIX 6 4",
    "STATS",
    "FILL 0 0 6 4 0",
    "STATS",
])
add("17_err_syntax_args", "error_handling", "arity, type and command-name violations only", [
    "INIT",
    "INIT 4",
    "INIT four 4",
    "DEF",
    "DEF p 2",
    "APPLY p 0 0 1 0",
    "APPLY p a b c d e",
    "FILL 1 2 3",
    "UNDO",
    "PIX 1",
    "PIX x 2",
    "STATS extra",
    "init 3 3",
    "Frobnicate 1",
])
add("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery commands", [
    "INIT 5 4",
    "APPLY missing 0 0 1 0 100",
    "DEF ok 2 2 1020",
    "APPLY ok 0 0 5 0 100",
    "APPLY ok 0 0 1 45 100",
    "APPLY ok 0 0 1 0 101",
    "APPLY ok 5 0 1 0 100",
    "PIX 5 0",
    "UNDO 9",
    "APPLY ok 0 0 1 0 100",
    "PIX 1 1",
    "STATS",
])
add("21_func_rotation_270", "functional", "full quarter-turn sweep including 270 degrees", [
    "INIT 8 4",
    TRI,
    "APPLY tri 0 0 1 0 100",
    "APPLY tri 2 0 1 90 100",
    "APPLY tri 4 0 1 180 100",
    "APPLY tri 6 0 1 270 100",
    "STATS",
])
add("22_edge_max_canvas", "boundary", "largest canvas with a scaled 8x8 template", [
    "INIT 64 64",
    "DEF big 8 8 1234567812345678123456781234567812345678123456781234567812345678",
    "APPLY big 0 0 2 90 40",
    "APPLY big 40 40 4 180 100",
    "FILL 0 63 63 63 9",
    "PIX 63 63",
    "STATS",
])


def stress_scale():
    lines = ["INIT 32 24",
             "DEF dot 1 1 8",
             "DEF dash 3 1 570",
             "DEF box 3 3 444464444",
             "DEF zig 4 2 10203040",
             "DEF tri 2 3 123456"]
    names = ["dot", "dash", "box", "zig", "tri"]
    for step in range(560):
        kind = step % 11
        if kind == 0:
            lines.append("PIX %d %d" % (RNG.randrange(0, 32), RNG.randrange(0, 24)))
        elif kind == 1:
            lines.append("FILL %d %d %d %d %d" % (
                RNG.randrange(0, 20), RNG.randrange(0, 16),
                RNG.randrange(20, 32), RNG.randrange(16, 24), RNG.randrange(0, 10)))
        elif kind == 2:
            lines.append("UNDO %d" % RNG.randrange(1, 3))
        elif kind == 3:
            lines.append("APPLY ghost 1 1 1 0 100")
        elif kind == 4:
            lines.append("STATS")
        else:
            lines.append("APPLY %s %d %d %d %d %d" % (
                RNG.choice(names), RNG.randrange(0, 32), RNG.randrange(0, 24),
                RNG.randrange(1, 5), RNG.choice([0, 90, 180, 270]),
                RNG.choice([0, 10, 35, 60, 85, 100])))
    lines.append("STATS")
    return lines


def stress_churn():
    lines = ["INIT 16 12", "DEF tile 4 4 1200340056007800", "DEF pin 1 1 7"]
    for step in range(420):
        kind = step % 9
        if kind == 3:
            lines.append("UNDO 2")
        elif kind == 5:
            lines.append("FILL 0 0 15 11 0")
        elif kind == 7:
            lines.append("PIX %d %d" % (RNG.randrange(0, 16), RNG.randrange(0, 12)))
        elif kind == 8 and step % 45 == 0:
            lines.append("STATS")
        elif kind == 0:
            lines.append("DEF extra%d 2 2 %d" % (step, RNG.randrange(1000, 9999)))
        else:
            lines.append("APPLY %s %d %d %d %d %d" % (
                RNG.choice(["tile", "pin"]), RNG.randrange(0, 16), RNG.randrange(0, 12),
                RNG.randrange(1, 4), RNG.choice([0, 90, 180, 270]),
                RNG.choice([25, 50, 75, 100])))
    lines.append("STATS")
    return lines


add("19_stress_scale", "stress", "560 deterministic mixed commands on a 32x24 canvas", stress_scale())
add("20_stress_adversarial_churn", "stress", "420 interleaved stamps, clears, undos and probes", stress_churn())


def write_all():
    index = []
    for case in CASES:
        in_name = "cases/%s.in" % case["id"]
        path = os.path.join(BASE, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        index.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": in_name,
            "out_file": "cases/%s.out" % case["id"],
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p266_graphic_pattern_maker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": index,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(index)


if __name__ == "__main__":
    total = write_all()
    print("generated %d cases" % total)
