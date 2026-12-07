"""Deterministic generator for the Color Scheme Designer semantic suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
SEED = 2026
NAMES = ["warm", "cool", "deep", "mint", "rust", "sky", "sand", "lime",
         "plum", "gold", "grey", "aqua", "rose", "moss", "ink", "clay"]


def basic_adds(pairs):
    lines = []
    for index, pair in enumerate(pairs):
        lines.append("ADD %s %d %d %d %s" % (pair[0], pair[1], pair[2], pair[3], pair[4]))
    return lines


def build_functional():
    cases = []
    cases.append(("03_func_add_set", [
        "ADD a1 210 650 550 sea",
        "ADD a2 30 800 700 ember",
        "SET a1 hue 120",
        "SET a1 sat 400",
        "SET a1 bri 900",
        "SET a1 name forest",
        "QUERY 0 200",
        "RANK 3",
        "STATS",
    ]))
    cases.append(("04_func_delete_lookup", [
        "ADD x1 10 500 500 one",
        "ADD x2 20 600 500 two",
        "DEL x1",
        "DEL x1",
        "QUERY 0 359",
        "RANK 5",
        "ADD x1 300 950 250 again",
        "QUERY 100 359 900",
        "DEL x2",
        "STATS",
    ]))
    cases.append(("05_func_query_bounds", [
        "ADD q1 0 100 100 a",
        "ADD q2 45 300 800 b",
        "ADD q3 90 650 550 c",
        "ADD q4 180 900 400 d",
        "ADD q5 270 1000 950 e",
        "ADD q6 359 0 0 f",
        "QUERY 0 90",
        "QUERY 46 359 650",
        "QUERY 270 270 999",
        "QUERY 180 359 0",
        "QUERY 0 0",
    ]))
    cases.append(("06_func_rank_ties", [
        "ADD t3 210 650 550 same",
        "ADD t1 210 650 550 same",
        "ADD t2 210 650 550 same",
        "ADD u1 30 0 0 low",
        "RANK 4",
        "RANK 2",
        "RANK 100",
        "STATS",
    ]))
    cases.append(("07_func_score_extremes", [
        "ADD s0 0 0 0 zero",
        "ADD s1 210 650 550 peak",
        "ADD s2 180 650 550 edge",
        "ADD s3 359 650 550 wrap",
        "ADD s4 359 1000 1000 hot",
        "ADD s5 0 1000 0 cold",
        "RANK 6",
        "QUERY 0 0",
        "QUERY 180 180",
    ]))
    cases.append(("08_func_undo_replay", [
        "ADD u1 200 600 500 one",
        "ADD u2 40 700 600 two",
        "SET u1 sat 100",
        "DEL u2",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY 0 359",
        "STATS",
        "RANK 2",
    ]))
    cases.append(("09_func_stats_aggregate", [
        "ADD g1 10 100 100 a",
        "ADD g2 40 200 300 b",
        "ADD g3 70 900 500 c",
        "ADD g4 100 1000 700 d",
        "ADD g5 130 300 900 e",
        "ADD g6 160 50 550 f",
        "ADD g7 190 650 550 g",
        "ADD g8 220 800 550 h",
        "STATS",
        "QUERY 70 160 300",
        "RANK 3",
    ]))
    cases.append(("10_func_state_across_commands", [
        "ADD c1 300 700 500 alpha",
        "ADD c2 60 200 500 beta",
        "SET c2 hue 300",
        "SET c2 bri 1000",
        "RANK 2",
        "QUERY 250 359",
        "DEL c1",
        "QUERY 0 359",
        "UNDO",
        "RANK 2",
        "STATS",
        "SET c2 name gamma",
        "QUERY 0 359",
    ]))
    cases.append(("21_func_undo_chain", [
        "ADD k1 100 500 500 a",
        "ADD k2 200 600 600 b",
        "SET k1 bri 999",
        "SET k2 hue 5",
        "DEL k1",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "RANK 2",
        "STATS",
    ]))
    cases.append(("22_func_mixed_scan", [
        "ADD m1 359 1000 1000 edge",
        "ADD m2 0 0 0 base",
        "ADD m3 180 650 550 mid",
        "QUERY 0 180",
        "QUERY 181 359 999",
        "SET m3 id_x 5",
        "RANK 3",
        "UNDO",
        "UNDO",
        "QUERY 0 359",
        "STATS",
    ]))
    return cases


def build_basic():
    return [
        ("01_smoke_basic", [
            "ADD sunset 20 800 700 warm",
            "ADD ocean 210 650 550 cool",
            "ADD forest 130 400 600 green",
            "QUERY 0 359",
            "STATS",
        ]),
        ("02_smoke_workflow", [
            "ADD a1 210 650 550 sea",
            "SET a1 sat 900",
            "RANK 3",
            "STATS",
            "UNDO",
            "STATS",
            "DEL a1",
            "STATS",
        ]),
    ]


def build_boundary():
    return [
        ("11_edge_empty", ["", "   ", "\t", "QUIT", "ADD late 1 2 3 x"]),
        ("12_edge_thresholds", [
            "ADD h0 0 649 500 a",
            "ADD h1 359 650 550 b",
            "ADD h2 210 651 549 c",
            "ADD h3 209 900 551 d",
            "ADD h4 211 901 550 e",
            "QUERY 209 211 0",
            "QUERY 209 211 650",
            "QUERY 209 211 900",
            "RANK 1",
            "RANK 100",
        ]),
        ("13_edge_zero_neg_extremes", [
            "ADD z0 0 0 0 null",
            "ADD z1 359 1000 1000 max",
            "ADD z2 -1 500 500 bad",
            "ADD z3 360 500 500 bad",
            "ADD z4 0 1001 500 bad",
            "ADD z5 0 500 -5 bad",
            "ADD z6 0 500 500 toolongname1",
            "ADD z7 abc 500 500 bad",
            "QUERY 0 0 0",
            "QUERY -1 0",
            "QUERY 0 359 1001",
            "RANK 0",
        ]),
        ("14_edge_single_and_ties", [
            "ADD only 210 650 550 solo",
            "RANK 1",
            "STATS",
            "ADD twin 30 100 100 dup",
            "ADD twin2 60 200 120 dup",
            "RANK 2",
            "DEL only",
            "STATS",
        ]),
    ]


def build_control():
    return [
        ("15_cf_early_exits", [
            "ADD k1 210 650 550 keep",
            "SET missing hue 5",
            "ADD k1 1 2 3 dup",
            "RANK 5",
            "QUIT",
            "ADD never 5 5 5 ghost",
            "STATS",
        ]),
        ("16_cf_loop_continue_break", [
            "ADD l1 10 100 100 a",
            "",
            "   ",
            "QUERY 0 359",
            "SET l1 bri 1000",
            "SET l1 bri",
            "ADD l1 20 200 200 dup",
            "UNDO",
            "ADD l2 30 300 300 b",
            "QUERY 0 29",
            "STATS",
        ]),
    ]


def build_errors():
    return [
        ("17_err_syntax_args", [
            "ADD",
            "ADD a1 1 2",
            "ADD a1 1 2 3",
            "ADD a1 1 2 3 name extra",
            "SET a1 hue",
            "SET a1 hue 5 9",
            "DEL",
            "DEL a1 b2",
            "UNDO x",
            "QUERY",
            "QUERY 1",
            "QUERY 1 2 3 4",
            "RANK",
            "RANK 1 2",
            "STATS 1",
            "BOGUS a b",
            "ADD ok1 210 650 550 fine",
            "QUERY 0 359",
            "STATS",
        ]),
        ("18_err_domain_recovery", [
            "ADD d1 1 1 1 one",
            "ADD d1 2 2 2 one",
            "SET d1 saturation 5",
            "SET d1 hue 400",
            "SET d1 name Upper",
            "SET nope hue 5",
            "DEL nope",
            "ADD d2 -5 500 500 neg",
            "ADD d3 5 500 1001 high",
            "RANK 0",
            "RANK abc",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS",
            "RANK 1",
        ]),
    ]


def churn_stream(seed, steps, recycles):
    rand = random.Random(seed)
    alive = []
    seen = 0
    lines = []
    while len(lines) < steps:
        roll = rand.randrange(100)
        if roll < 40 and len(alive) < 30:
            ident = "i%03d" % (seen % recycles)
            seen += 1
            if ident in alive:
                lines.append("SET %s sat %d" % (ident, rand.randrange(1001)))
                continue
            alive.append(ident)
            lines.append("ADD %s %d %d %d %s" % (
                ident, rand.randrange(360), rand.randrange(1001),
                rand.randrange(1001), NAMES[rand.randrange(len(NAMES))]))
        elif roll < 62 and alive:
            ident = alive[rand.randrange(len(alive))]
            field = ["hue", "sat", "bri", "name"][rand.randrange(4)]
            if field == "name":
                lines.append("SET %s name %s" % (ident, NAMES[rand.randrange(len(NAMES))]))
            else:
                limit = 359 if field == "hue" else 1000
                lines.append("SET %s %s %d" % (ident, field, rand.randrange(limit + 1)))
        elif roll < 74 and alive:
            ident = alive.pop(rand.randrange(len(alive)))
            lines.append("DEL %s" % ident)
        elif roll < 84:
            lines.append("UNDO")
        elif roll < 92:
            lo = rand.randrange(360)
            hi = lo + rand.randrange(360 - lo)
            lines.append("QUERY %d %d %d" % (lo, hi, rand.randrange(1001)))
        elif roll < 97:
            lines.append("RANK %d" % rand.randrange(1, 101))
        else:
            lines.append("STATS")
    return lines


def build_stress():
    scale = churn_stream(SEED, 600, 64)
    adversarial = []
    adversarial.extend(churn_stream(SEED + 7, 260, 12))
    rand = random.Random(SEED + 11)
    for step in range(140):
        ident = "z%02d" % (step % 9)
        if step % 3 == 0:
            adversarial.append("ADD %s %d %d %d %s" % (
                ident, rand.randrange(360), rand.randrange(1001),
                rand.randrange(1001), NAMES[step % len(NAMES)]))
        elif step % 3 == 1:
            adversarial.append("SET %s bri %d" % (ident, rand.randrange(1001)))
        else:
            adversarial.append("UNDO")
        if step % 17 == 0:
            adversarial.append("QUERY 0 359 %d" % rand.randrange(1001))
        if step % 23 == 0:
            adversarial.append("RANK %d" % rand.randrange(1, 30))
    return [
        ("19_stress_scale", scale),
        ("20_stress_adversarial_churn", adversarial),
    ]


def write_case(case_id, tag, lines, description):
    text = "\n".join(lines)
    if not text.endswith("\n"):
        text += "\n"
    path = os.path.join(CASE_DIR, case_id + ".in")
    with open(path, "w") as handle:
        handle.write(text)
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    entries = []
    for case_id, lines in build_basic():
        entries.append(write_case(case_id, "smoke", lines, "baseline palette lifecycle"))
    for case_id, lines in build_functional():
        entries.append(write_case(case_id, "functional", lines, "command semantics and state flow"))
    for case_id, lines in build_boundary():
        entries.append(write_case(case_id, "boundary", lines, "edge thresholds and extremes"))
    for case_id, lines in build_control():
        entries.append(write_case(case_id, "control_flow", lines, "guards, exits and interleaving"))
    for case_id, lines in build_errors():
        entries.append(write_case(case_id, "error_handling", lines, "invalid input then recovery"))
    for case_id, lines in build_stress():
        entries.append(write_case(case_id, "stress", lines, "deterministic churn at scale"))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p288_color_scheme_designer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(entries))


if __name__ == "__main__":
    main()
