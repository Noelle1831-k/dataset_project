"""Deterministic generator for the ArtRenderer semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK_ID = "p119_art_renderer"
RNG = random.Random(2026)

FILTERS = ("INVERT", "BLUR", "POSTER", "EDGE")
PALETTES = ("MONO", "SEPIA", "COOL", "WARM")


def emit(cid, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    return {
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def build_scale_case():
    lines = []
    ids = ["L%d" % index for index in range(6)]
    for lid in ids:
        size = RNG.randint(2, 6)
        lines.append(
            "CREATE %s %d %d %d %d %d"
            % (lid, size, size, RNG.randint(0, 255), RNG.randint(0, 10000), RNG.randint(1, 16))
        )
    while len(lines) < 620:
        lid = RNG.choice(ids)
        action = RNG.randint(0, 7)
        if action <= 1:
            lines.append("SET %s %d %d %d" % (lid, RNG.randint(0, 1), RNG.randint(0, 1), RNG.randint(0, 255)))
        elif action <= 3:
            lines.append("FILTER %s %s %d" % (lid, RNG.choice(FILTERS), RNG.randint(0, 10000)))
        elif action == 4:
            lines.append("PALETTE %s %s" % (lid, RNG.choice(PALETTES)))
        elif action == 5:
            lines.append("STATS %s" % lid)
        elif action == 6:
            lines.append("RANK %d" % RNG.randint(1, 8))
        else:
            lines.append("UNDO %d" % RNG.randint(1, 4))
    lines.append("RANK 12")
    lines.append("QUIT")
    return lines


def build_churn_case():
    lines = []
    ids = ["p%d" % index for index in range(5)]
    for lid in ids:
        lines.append("CREATE %s 3 2 %d %d %d" % (lid, RNG.randint(0, 255), RNG.randint(0, 9000), RNG.randint(1, 9)))
    for step in range(660):
        lid = RNG.choice(ids)
        mode = step % 7
        if mode == 0:
            lines.append("SET %s %d %d %d" % (lid, RNG.randint(0, 2), RNG.randint(0, 1), RNG.randint(0, 255)))
        elif mode == 1:
            lines.append("FILTER %s %s %d" % (lid, RNG.choice(FILTERS), RNG.randint(0, 10000)))
        elif mode == 2:
            lines.append("PALETTE %s %s" % (lid, RNG.choice(PALETTES)))
        elif mode == 3:
            lines.append("DEL %s" % lid)
        elif mode == 4:
            lines.append("UNDO %d" % RNG.randint(1, 3))
        elif mode == 5:
            lines.append("STATS %s" % lid)
        else:
            lines.append("RANK 4")
    lines.append("UNDO 40")
    lines.append("RANK 6")
    return lines


def main():
    os.makedirs(CASES, exist_ok=True)
    entries = []

    entries.append(emit(
        "01_smoke_basic", "smoke", "create, paint one pixel, stats, rank and undo",
        [
            "CREATE base 4 4 128 0 3",
            "STATS base",
            "SET base 1 1 255",
            "STATS base",
            "RANK 5",
            "UNDO 1",
            "STATS base",
        ],
    ))
    entries.append(emit(
        "02_smoke_workflow", "smoke", "two layers with filter, palette, ranking and rollback",
        [
            "CREATE a 3 3 40 2000 2",
            "CREATE b 2 2 200 0 4",
            "FILTER a BLUR 5000",
            "PALETTE b WARM",
            "STATS a",
            "STATS b",
            "RANK 2",
            "UNDO 1",
            "STATS b",
        ],
    ))
    entries.append(emit(
        "03_func_create_stats", "functional", "layer creation with varied texture and base values",
        [
            "CREATE flat 5 2 0 0 1",
            "CREATE grain 5 2 64 6000 7",
            "STATS flat",
            "STATS grain",
            "RANK 3",
            "CREATE edge 3 3 250 10000 32",
            "STATS edge",
            "RANK 3",
        ],
    ))
    entries.append(emit(
        "04_func_filters", "functional", "all four filter kernels at low, mid and full strength",
        [
            "CREATE f1 4 4 30 2000 4",
            "CREATE f2 4 4 30 2000 4",
            "CREATE f3 4 4 30 2000 4",
            "CREATE f4 4 4 30 2000 4",
            "FILTER f1 INVERT 0",
            "STATS f1",
            "FILTER f1 INVERT 10000",
            "STATS f1",
            "FILTER f2 BLUR 3500",
            "STATS f2",
            "FILTER f3 POSTER 7500",
            "STATS f3",
            "FILTER f4 EDGE 10000",
            "STATS f4",
            "RANK 4",
        ],
    ))
    entries.append(emit(
        "05_func_palettes", "functional", "palette remaps applied twice to show compounding",
        [
            "CREATE p1 3 3 90 1500 3",
            "CREATE p2 3 3 90 1500 3",
            "CREATE p3 3 3 90 1500 3",
            "CREATE p4 3 3 90 1500 3",
            "PALETTE p1 SEPIA",
            "PALETTE p1 SEPIA",
            "STATS p1",
            "PALETTE p2 COOL",
            "STATS p2",
            "PALETTE p3 WARM",
            "PALETTE p3 WARM",
            "STATS p3",
            "PALETTE p4 MONO",
            "STATS p4",
            "RANK 4",
        ],
    ))
    entries.append(emit(
        "06_func_rank_ties", "functional", "identical single-pixel layers must tie and sort by id",
        [
            "CREATE t1 1 1 50 0 5",
            "CREATE t2 1 1 50 0 5",
            "CREATE t3 1 1 50 0 5",
            "CREATE hi 1 1 240 0 9",
            "RANK 4",
            "SET t3 0 0 255",
            "RANK 4",
            "UNDO 1",
            "RANK 4",
        ],
    ))
    entries.append(emit(
        "07_func_undo_chain", "functional", "stacked mutations rolled back in successive steps",
        [
            "CREATE u 3 2 20 0 2",
            "SET u 0 0 200",
            "SET u 1 0 210",
            "SET u 2 0 220",
            "FILTER u INVERT 10000",
            "STATS u",
            "UNDO 1",
            "STATS u",
            "UNDO 2",
            "STATS u",
            "UNDO 9",
            "STATS u",
            "RANK 2",
        ],
    ))
    entries.append(emit(
        "08_func_undo_delete", "functional", "delete then undo restores the removed layer",
        [
            "CREATE keep 2 2 111 3000 4",
            "CREATE gone 3 3 7 8000 6",
            "SET gone 0 0 250",
            "STATS gone",
            "RANK 2",
            "DEL gone",
            "RANK 2",
            "UNDO 1",
            "STATS gone",
            "UNDO 2",
            "STATS keep",
            "RANK 2",
        ],
    ))
    entries.append(emit(
        "09_func_cross_state", "functional", "filter, palette, pixel paint, stats and rank chained",
        [
            "CREATE x 4 2 120 4000 5",
            "FILTER x BLUR 6000",
            "PALETTE x WARM",
            "SET x 3 1 12",
            "STATS x",
            "FILTER x EDGE 4000",
            "STATS x",
            "CREATE y 4 2 120 4000 5",
            "STATS y",
            "RANK 2",
            "UNDO 2",
            "STATS x",
            "RANK 2",
        ],
    ))
    entries.append(emit(
        "10_func_texture_seed", "functional", "texture amplitude drives deterministic pixel seeding",
        [
            "CREATE s0 6 3 100 0 2",
            "CREATE s1 6 3 100 500 2",
            "CREATE s2 6 3 100 5000 2",
            "CREATE s3 6 3 100 10000 2",
            "STATS s0",
            "STATS s1",
            "STATS s2",
            "STATS s3",
            "RANK 4",
            "CREATE s4 6 3 100 10000 2",
            "STATS s4",
            "RANK 5",
        ],
    ))
    entries.append(emit(
        "11_edge_empty", "boundary", "blank and whitespace-only stdin produces no output",
        ["", "   ", "\t", "  \t  ", "", " "],
    ))
    entries.append(emit(
        "12_edge_thresholds", "boundary", "exact bounds for strength, color, dimension and stroke",
        [
            "CREATE lo 1 1 0 0 1",
            "STATS lo",
            "CREATE hi 1 1 255 10000 32",
            "STATS hi",
            "CREATE wide 64 1 128 0 4",
            "STATS wide",
            "CREATE tall 1 64 128 0 4",
            "STATS tall",
            "SET lo 0 0 0",
            "SET hi 0 0 255",
            "FILTER hi INVERT 0",
            "STATS hi",
            "FILTER hi BLUR 9999",
            "STATS hi",
            "FILTER hi BLUR 10000",
            "STATS hi",
            "FILTER lo POSTER 1",
            "STATS lo",
        ],
    ))
    entries.append(emit(
        "13_edge_zero_neg_extremes", "boundary", "negative, zero and oversized numeric arguments",
        [
            "CREATE neg 1 1 -5 10 1",
            "CREATE neg2 1 2 100 -1 1",
            "CREATE zed 0 4 100 0 4",
            "CREATE big 65 1 100 0 4",
            "SET neg2 0 0 -1",
            "SET neg2 0 0 256",
            "SET neg2 -1 0 10",
            "SET neg2 0 2 10",
            "FILTER neg2 BLUR -1",
            "FILTER neg2 BLUR 10001",
            "FILTER neg2 EDGE 999999999",
            "UNDO 0",
            "UNDO 1001",
            "CREATE ok 2 2 0 10000 1",
            "STATS ok",
        ],
    ))
    entries.append(emit(
        "14_edge_single_and_ties", "boundary", "single pixel layers and stable id tie breaking",
        [
            "CREATE a1 1 1 0 0 1",
            "CREATE a2 1 1 0 0 1",
            "CREATE a3 1 1 0 0 1",
            "CREATE b1 1 1 255 0 1",
            "RANK 1",
            "RANK 4",
            "RANK 99",
            "SET a2 0 0 255",
            "RANK 4",
            "PALETTE a3 COOL",
            "RANK 4",
            "UNDO 1",
            "RANK 4",
        ],
    ))
    entries.append(emit(
        "15_cf_early_exits", "control_flow", "QUIT terminates the stream before later commands",
        [
            "CREATE e1 2 2 60 1000 3",
            "RANK 3",
            "STATS e1",
            "QUIT",
            "CREATE ghost 3 3 200 5000 8",
            "STATS ghost",
            "SET e1 0 0 255",
            "quit",
            "RANK 9",
        ],
    ))
    entries.append(emit(
        "16_cf_loop_continue_break", "control_flow", "undo exhaustion, oversized rank and neutral filters",
        [
            "CREATE c1 2 2 15 2500 3",
            "CREATE c2 2 2 200 7000 5",
            "FILTER c1 INVERT 0",
            "STATS c1",
            "PALETTE c1 MONO",
            "STATS c1",
            "UNDO 250",
            "RANK 1",
            "RANK 500",
            "SET c2 1 1 9",
            "UNDO 3",
            "RANK 2",
            "STATS c1",
            "STATS c2",
        ],
    ))
    entries.append(emit(
        "17_err_syntax_args", "error_handling", "unknown commands, wrong arity and malformed tokens",
        [
            "CREATE", "CREATE only", "SET", "STATS", "RANK", "UNDO", "DEL",
            "PAINT c1 0 0 10", "STATSX c1", "create", "Create 1 2 3",
            "CREATE 9bad 2 2 100 0 4", "CREATE bad! 2 2 100 0 4",
            "CREATE ok 2 2 100 0 4",
            "SET ok 0", "SET ok 0 0", "SET ok 0 0 12 extra",
            "SET ok a b c", "SET ok 1x 0 5",
            "FILTER ok ROTATE 4000", "FILTER ok BLUR 4.5",
            "PALETTE ok NEON", "PALETTE ok sepia",
            "STATS ok 1", "RANK -1", "UNDO -1", "DEL ok now",
            "STATS missing", "DEL missing",
        ],
    ))
    entries.append(emit(
        "18_err_domain_recovery", "error_handling", "domain violations followed by valid recovery commands",
        [
            "CREATE layer1 3 2 100 2500 4",
            "CREATE layer1 3 2 10 0 1",
            "CREATE layer2 3 2 10 0 1",
            "SET layer1 3 0 100",
            "SET layer1 0 2 100",
            "SET layer2 0 0 300",
            "FILTER layer2 SAMPLER 5000",
            "FILTER layer2 EDGE 5000",
            "STATS layer2",
            "PALETTE layer2 sepia",
            "STATS layer2",
            "DEL layer1",
            "DEL layer1",
            "RANK 3",
            "UNDO 1",
            "STATS layer1",
            "CREATE layer3 2 3 40 6000 7",
            "FILTER layer3 POSTER 10000",
            "STATS layer3",
            "RANK 5",
        ],
    ))
    entries.append(emit("19_stress_scale", "stress", "620 deterministic mixed operations at scale", build_scale_case()))
    entries.append(emit("20_stress_adversarial_churn", "stress", "interleaved create/set/filter/del/undo churn", build_churn_case()))
    entries.append(emit(
        "21_func_del_rank_recompute", "functional", "ranking recomputes after delete and restore",
        [
            "CREATE r1 2 2 240 0 8",
            "CREATE r2 2 2 120 5000 4",
            "CREATE r3 2 2 60 9000 2",
            "RANK 3",
            "DEL r1",
            "RANK 3",
            "FILTER r3 INVERT 10000",
            "RANK 3",
            "UNDO 2",
            "RANK 3",
            "STATS r1",
        ],
    ))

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
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
