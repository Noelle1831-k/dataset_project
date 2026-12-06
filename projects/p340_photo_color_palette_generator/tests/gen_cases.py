"""Deterministic generator for the 20 palette semantic-preservation cases."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
HEX = "0123456789abcdef"


def block(lines):
    if not lines:
        return ""
    return "\n".join(lines) + "\n"


def rand_hex(rng):
    parts = []
    for _ in range(6):
        parts.append(rng.choice(HEX))
    return "".join(parts)


def fixed_cases():
    cases = []
    cases.append(("01_smoke_basic", "smoke", "create a poster canvas, paint a strip and read a palette", block([
        "IMG poster 3 2",
        "SET poster 0 0 2 0 ff8800",
        "PALETTE poster 3",
        "STATS poster",
        "QUIT",
    ])))
    cases.append(("02_smoke_workflow", "smoke", "paint, complement, undo and re-read the model", block([
        "IMG hero 4 4",
        "SET hero 0 0 3 3 204080",
        "SET hero 1 1 2 2 ffffff",
        "COMP hero 4",
        "UNDO",
        "PALETTE hero 4",
        "STATS hero",
    ])))
    cases.append(("03_func_canvas_lifecycle", "functional", "duplicate ids, invalid dimensions and empty canvases", block([
        "IMG a 2 2",
        "IMG b 1 3",
        "IMG a 2 2",
        "STATS b",
        "PALETTE b 2",
        "IMG c 0 5",
        "IMG d 300 1",
        "IMG e 100 700",
        "STATS a",
    ])))
    cases.append(("04_func_rect_paint", "functional", "overlapping rectangles and paint counters", block([
        "IMG r 5 5",
        "SET r 0 0 4 4 102030",
        "SET r 1 1 3 3 405060",
        "SET r 2 2 2 2 8090a0",
        "STATS r",
        "PALETTE r 4",
        "SET r 0 0 0 0 102030",
        "SHADE r 4 4 4 4 55",
        "STATS r",
    ])))
    cases.append(("05_func_shade_scaling", "functional", "floor scaling, saturation and unset cells", block([
        "IMG s 3 1",
        "SET s 0 0 2 0 804020",
        "SHADE s 0 0 0 0 50",
        "SHADE s 1 1 2 2 150",
        "SHADE s 0 0 2 0 200",
        "PALETTE s 3",
        "STATS s",
        "SHADE s 0 0 2 0 0",
        "PALETTE s 3",
    ])))
    cases.append(("06_func_palette_ranking", "functional", "bin counts, k truncation and ascending bin ties", block([
        "IMG p 6 3",
        "SET p 0 0 5 0 ff0000",
        "SET p 0 1 2 1 00ff00",
        "SET p 3 1 5 1 0000ff",
        "SET p 0 2 0 2 ffffff",
        "SET p 1 2 1 2 ffffff",
        "SET p 2 2 5 2 123456",
        "PALETTE p 3",
        "PALETTE p 12",
        "STATS p",
    ])))
    cases.append(("07_func_complement", "functional", "channel inversion at both extremes", block([
        "IMG c 2 1",
        "SET c 0 0 0 0 000000",
        "SET c 1 0 1 0 ffffff",
        "COMP c 4",
        "PALETTE c 4",
        "COMP c 1",
        "SET c 0 0 1 0 808080",
        "COMP c 2",
    ])))
    cases.append(("08_func_undo_chain", "functional", "stacked undo across SET, SHADE and IMG", block([
        "IMG u 2 2",
        "SET u 0 0 1 1 336699",
        "SHADE u 0 0 1 1 50",
        "STATS u",
        "UNDO",
        "UNDO",
        "STATS u",
        "UNDO",
        "STATS u",
        "UNDO",
        "PALETTE u 2",
    ])))
    cases.append(("09_func_stats_aggregates", "functional", "integer means, luminance bounds and distinct counts", block([
        "IMG m 3 2",
        "SET m 0 0 0 0 000000",
        "SET m 1 0 1 0 808080",
        "SET m 2 0 2 0 ffffff",
        "SET m 0 1 0 1 ff0000",
        "SET m 1 1 1 1 00ff00",
        "SET m 2 1 2 1 0000ff",
        "STATS m",
        "PALETTE m 6",
        "COMP m 6",
    ])))
    cases.append(("10_func_cross_command_state", "functional", "shade after paint, undo replays the old grid", block([
        "IMG x 4 2",
        "SET x 0 0 3 0 224466",
        "SHADE x 0 0 1 1 200",
        "PALETTE x 2",
        "SET x 2 1 3 1 881100",
        "COMP x 3",
        "STATS x",
        "UNDO",
        "STATS x",
        "UNDO",
        "PALETTE x 2",
    ])))
    cases.append(("11_edge_empty", "boundary", "empty stdin and whitespace-only stdin", ""))
    cases.append(("12_edge_thresholds", "boundary", "dimension, k and pct boundary sweeps", block([
        "IMG tiny 1 1",
        "SET tiny 0 0 0 0 010203",
        "IMG big 256 256",
        "PALETTE tiny 32",
        "PALETTE tiny 1",
        "IMG over 257 1",
        "IMG heavy 256 257",
        "IMG flat 65536 1",
        "PALETTE tiny 0",
        "PALETTE tiny 33",
        "SHADE tiny 0 0 0 0 200",
        "SHADE tiny 0 0 0 0 201",
        "SHADE tiny 0 0 0 0 -1",
        "PALETTE big 1",
        "STATS big",
    ])))
    cases.append(("13_edge_zero_neg_extremes", "boundary", "black white canvases, negative coords, zero shade", block([
        "IMG z 2 2",
        "SET z 0 0 0 0 000000",
        "SET z 1 0 1 0 ffffff",
        "SHADE z 0 0 1 1 0",
        "STATS z",
        "PALETTE z 2",
        "COMP z 2",
        "SET z -1 0 1 1 ffffff",
        "SET z 0 0 2 2 ffffff",
        "IMG z 2 2",
        "SET z 0 0 1 1 000000",
        "STATS z",
    ])))
    cases.append(("14_edge_single_and_ties", "boundary", "single cell canvas and four equal-count bins", block([
        "IMG one 1 1",
        "SET one 0 0 0 0 abcdef",
        "PALETTE one 3",
        "STATS one",
        "IMG ties 4 1",
        "SET ties 0 0 0 0 110000",
        "SET ties 1 0 1 0 001100",
        "SET ties 2 0 2 0 000011",
        "SET ties 3 0 3 0 ff0000",
        "PALETTE ties 4",
        "COMP ties 4",
    ])))
    cases.append(("15_cf_early_exits", "control_flow", "QUIT stops the stream before later mutations", block([
        "IMG q 2 2",
        "SET q 0 0 1 1 334455",
        "QUIT",
        "SET q 0 0 1 1 ffffff",
        "STATS q",
        "PALETTE q 2",
    ])))
    cases.append(("16_cf_loop_continue_break", "control_flow", "EOF token, unset skips inside shade, repeated undo", block([
        "IMG loop 8 8",
        "SET loop 0 0 7 7 7f7f7f",
        "SHADE loop 0 0 7 7 0",
        "SET loop 2 2 5 5 c0c0c0",
        "SHADE loop 0 0 7 0 120",
        "SHADE loop 0 1 7 7 120",
        "PALETTE loop 4",
        "STATS loop",
        "UNDO",
        "UNDO",
        "STATS loop",
    ])))
    cases.append(("17_err_syntax_args", "error_handling", "arity, type and literal defects followed by recovery", block([
        "IMG",
        "IMG a 3",
        "IMG a b c",
        "IMG a 2.5 2",
        "SET a 0 0",
        "SET a 0 0 1 1 GG0000",
        "SET a 0 0 1 1 12345",
        "SET a 0 0 1 1 1234567",
        "SHADE a 0 0 1 1 50x",
        "PALETTE a",
        "PALETTE a 2 3",
        "COMP a 0",
        "STATS",
        "STATS a x",
        "UNDO 1",
        "FOO a",
        "IMG ok 2 2",
        "STATS ok",
    ])))
    cases.append(("18_err_domain_recovery", "error_handling", "unknown ids and ranges then valid work resumes", block([
        "IMG rec 3 3",
        "STATS rec",
        "PALETTE rec 2",
        "SHADE rec 0 0 2 2 100",
        "SET rec 0 0 2 2 123456",
        "STATS rec",
        "PALETTE missing 3",
        "SET rec 0 0 2 2 0",
        "SET rec 0 0 2 2 zz0000",
        "SET rec 3 3 3 3 112233",
        "IMG rec 1 1",
        "IMG new 1 1",
        "STATS new",
        "UNDO",
        "STATS new",
    ])))
    return cases


def stress_scale(rng):
    lines = []
    dims = {}
    for index in range(6):
        ident = "s%d" % index
        width = rng.randint(2, 20)
        height = rng.randint(2, 20)
        dims[ident] = (width, height)
        lines.append("IMG %s %d %d" % (ident, width, height))
    ids = list(dims.keys())
    while len(lines) < 600:
        ident = rng.choice(ids)
        width, height = dims[ident]
        kind = rng.randint(0, 9)
        if kind <= 4:
            x0 = rng.randint(0, width - 1)
            x1 = rng.randint(x0, width - 1)
            y0 = rng.randint(0, height - 1)
            y1 = rng.randint(y0, height - 1)
            lines.append("SET %s %d %d %d %d %s" % (ident, x0, y0, x1, y1, rand_hex(rng)))
        elif kind == 5:
            x0 = rng.randint(0, width - 1)
            x1 = rng.randint(x0, width - 1)
            y0 = rng.randint(0, height - 1)
            y1 = rng.randint(y0, height - 1)
            lines.append("SHADE %s %d %d %d %d %d" % (ident, x0, y0, x1, y1, rng.randint(0, 200)))
        elif kind == 6:
            lines.append("UNDO")
        elif kind == 7:
            lines.append("PALETTE %s %d" % (ident, rng.randint(1, 6)))
        elif kind == 8:
            lines.append("STATS %s" % ident)
        else:
            lines.append("COMP %s %d" % (ident, rng.randint(1, 4)))
    lines.append("QUIT")
    return block(lines)


def stress_churn(rng):
    lines = []
    dims = {}
    for index in range(5):
        ident = "c%d" % index
        width = rng.randint(3, 12)
        height = rng.randint(3, 12)
        dims[ident] = (width, height)
        lines.append("IMG %s %d %d" % (ident, width, height))
    ids = list(dims.keys())
    while len(lines) < 220:
        ident = rng.choice(ids)
        width, height = dims[ident]
        roll = rng.randint(0, 11)
        if roll <= 3:
            x0 = rng.randint(0, width - 1)
            x1 = rng.randint(x0, width - 1)
            y0 = rng.randint(0, height - 1)
            y1 = rng.randint(y0, height - 1)
            lines.append("SET %s %d %d %d %d %s" % (ident, x0, y0, x1, y1, rand_hex(rng)))
        elif roll <= 5:
            x0 = rng.randint(0, width - 1)
            x1 = rng.randint(x0, width - 1)
            y0 = rng.randint(0, height - 1)
            y1 = rng.randint(y0, height - 1)
            lines.append("SHADE %s %d %d %d %d %d" % (ident, x0, y0, x1, y1, rng.randint(0, 200)))
        elif roll == 6:
            lines.append("UNDO")
        elif roll == 7:
            lines.append("UNDO")
        elif roll == 8:
            lines.append("PALETTE %s %d" % (ident, rng.randint(1, 5)))
        elif roll == 9:
            lines.append("COMP %s %d" % (ident, rng.randint(1, 5)))
        elif roll == 10:
            lines.append("STATS %s" % ident)
        else:
            lines.append("SET %s 99 99 99 99 %s" % (ident, rand_hex(rng)))
    return block(lines)


def main():
    rng = random.Random(2026)
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = fixed_cases()
    cases.append(("19_stress_scale", "stress", "600 deterministic mutations and queries", stress_scale(rng)))
    cases.append(("20_stress_adversarial_churn", "stress", "interleaved paint, shade, undo and reports", stress_churn(rng)))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p340_photo_color_palette_generator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, description, content in cases:
        in_name = case_id + ".in"
        path = os.path.join(CASES_DIR, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(content)
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
