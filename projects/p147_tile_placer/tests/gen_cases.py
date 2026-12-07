"""Deterministic 20-case semantic suite for the tile placer engine."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
LETTERS = ("A", "B", "C", "D", "E")
RNG = random.Random(2026)

SPECS = []


def add(cid, tag, desc, lines):
    SPECS.append((cid, tag, desc, lines))


def tile_positions():
    cells = [(r, c) for r in range(7) for c in range(7)]
    RNG.shuffle(cells)
    return cells


add("01_smoke_basic", "smoke", "init, place two tiles, state and query", [
    "INIT 2",
    "PLACE P1 3 3 C",
    "PLACE P2 3 4 B",
    "STATE",
    "QUERY P1",
    "QUIT",
])

add("02_smoke_workflow", "smoke", "two players build pairs then rank", [
    "INIT 2",
    "PLACE P1 2 2 A",
    "PLACE P2 4 4 D",
    "PLACE P1 2 3 A",
    "PLACE P2 4 3 D",
    "PATTERN P1",
    "PATTERN P2",
    "RANK",
    "STATS",
    "STATE",
    "QUIT",
])

add("03_func_adjacency_gain", "functional", "adjacency and completed run bonuses", [
    "INIT 2",
    "PLACE P1 0 0 A",
    "PLACE P1 0 1 A",
    "PLACE P1 0 2 A",
    "PLACE P2 1 2 B",
    "PLACE P2 1 1 B",
    "STATE",
    "QUERY P1",
    "PATTERN P1",
    "STATS",
    "QUIT",
])

add("04_func_pattern_components", "functional", "component labels and best pattern", [
    "INIT 1",
    "PLACE P1 1 1 B",
    "PLACE P1 1 2 B",
    "PLACE P1 1 3 B",
    "PLACE P1 3 3 C",
    "PLACE P1 3 4 C",
    "PLACE P1 4 3 C",
    "PLACE P1 4 4 C",
    "PATTERN P1",
    "QUERY P1",
    "QUERY P1 B",
    "RANK",
    "STATS",
    "STATE",
    "QUIT",
])

add("05_func_remove_penalty", "functional", "penalty depends on component size", [
    "INIT 1",
    "PLACE P1 0 0 C",
    "PLACE P1 0 1 C",
    "PLACE P1 0 2 C",
    "REMOVE P1 0 1",
    "PATTERN P1",
    "REMOVE P1 0 0",
    "STATS",
    "QUERY P1",
    "STATE",
    "QUIT",
])

add("06_func_undo_place", "functional", "LIFO undo of two placements", [
    "INIT 2",
    "PLACE P1 3 3 D",
    "PLACE P1 3 4 D",
    "UNDO",
    "QUERY P1",
    "UNDO",
    "QUERY P1",
    "RANK",
    "STATS",
    "STATE",
    "QUIT",
])

add("07_func_undo_remove", "functional", "undo restores removed tile and delta", [
    "INIT 1",
    "PLACE P1 2 2 B",
    "PLACE P1 2 3 B",
    "PLACE P1 2 4 B",
    "REMOVE P1 2 3",
    "UNDO",
    "QUERY P1",
    "PATTERN P1",
    "STATS",
    "STATE",
    "QUIT",
])

add("08_func_query_filter", "functional", "query full list, tile filter, bad filter", [
    "INIT 2",
    "PLACE P1 0 0 A",
    "PLACE P1 0 2 B",
    "PLACE P1 2 0 A",
    "PLACE P2 0 1 C",
    "PLACE P2 2 2 C",
    "QUERY P1",
    "QUERY P1 A",
    "QUERY P1 Z",
    "QUERY P3",
    "QUERY P2 C",
    "STATE",
    "QUIT",
])

add("09_func_rank_ties", "functional", "equal scores sorted by ascending pid", [
    "INIT 4",
    "PLACE P1 0 0 A",
    "PLACE P2 0 6 A",
    "PLACE P3 6 0 A",
    "PLACE P4 6 6 A",
    "RANK",
    "PLACE P4 3 3 B",
    "RANK",
    "UNDO",
    "RANK",
    "QUIT",
])

add("10_func_stats_mean", "functional", "integer mean tracks mutations and undo", [
    "INIT 3",
    "PLACE P1 0 0 B",
    "PLACE P2 1 1 C",
    "PLACE P3 2 2 D",
    "STATS",
    "REMOVE P1 0 0",
    "STATS",
    "UNDO",
    "STATS",
    "QUIT",
])

add("11_edge_empty", "boundary", "empty and whitespace-only input exits cleanly", [
    "",
    "   ",
    "\t",
    "QUIT",
])

add("12_edge_thresholds", "boundary", "run length three boundary and board corners", [
    "INIT 6",
    "PLACE P6 0 0 A",
    "PLACE P6 0 1 A",
    "PLACE P6 0 2 A",
    "PLACE P6 0 3 A",
    "PATTERN P6",
    "UNDO",
    "PATTERN P6",
    "PLACE P6 6 6 E",
    "PATTERN P1",
    "REMOVE P6 6 6",
    "REMOVE P6 0 3",
    "STATS",
    "QUIT",
])

add("13_edge_zero_neg_extremes", "boundary", "negative scores, empty removal and recovery", [
    "INIT 2",
    "REMOVE P1 0 0",
    "PLACE P1 3 3 A",
    "REMOVE P1 3 3",
    "UNDO",
    "PLACE P1 0 0 A",
    "PLACE P1 0 1 B",
    "PLACE P1 0 2 C",
    "REMOVE P1 0 0",
    "REMOVE P1 0 1",
    "REMOVE P1 0 2",
    "QUERY P1",
    "STATS",
    "UNDO",
    "UNDO",
    "STATS",
    "QUERY P1",
    "QUIT",
])

add("14_edge_single_and_ties", "boundary", "single-cell patterns and mirrored scores", [
    "INIT 2",
    "PLACE P1 2 2 C",
    "PLACE P2 4 4 C",
    "PATTERN P1",
    "PATTERN P2",
    "RANK",
    "PLACE P1 3 2 B",
    "PLACE P2 4 5 B",
    "RANK",
    "QUERY P1",
    "QUERY P2",
    "QUIT",
])

add("15_cf_early_exits", "control_flow", "unknown command and quit before later output", [
    "INIT 1",
    "BOGUS",
    "PLACE P1 0 0 Z",
    "PLACE P1 9 9 A",
    "QUIT",
    "STATE",
])

add("16_cf_loop_continue_break", "control_flow", "blank lines, lowercase and compact coords", [
    "INIT 2",
    "",
    "place p1 0,0 b",
    "PLACE P1 0 1 b",
    "   ",
    "bogus",
    "QUERY P2",
    "query p1",
    "STATE",
    "RANK",
    "UNDO",
    "undo",
    "stats",
    "QUIT trailing",
])

add("17_err_syntax_args", "error_handling", "malformed init and argument counts", [
    "INIT 2",
    "INIT",
    "INIT a b",
    "INIT 0",
    "INIT 7",
    "INIT -2",
    "PLACE",
    "PLACE P1",
    "PLACE P1 0",
    "PLACE P1 0 0 A extra",
    "REMOVE P1 0",
    "QUERY",
    "QUERY P1 A B",
    "PATTERN",
    "PATTERN P1 P2",
    "RANK x",
    "STATS y",
    "STATE z",
    "UNDO 1",
    "QUIT",
])

add("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery", [
    "INIT 2",
    "PLACE P1 0 0 A",
    "PLACE P1 0 0 B",
    "PLACE P3 1 1 A",
    "PLACE P1 7 1 A",
    "PLACE P1 -1 2 A",
    "REMOVE P1 1 1",
    "REMOVE P2 0 0",
    "REMOVE P3 0 0",
    "PATTERN P3",
    "QUERY P3",
    "STATE",
    "PLACE P2 0 1 B",
    "PATTERN P2",
    "RANK",
    "STATS",
    "QUIT",
])


def build_stress_scale():
    """Generate a deterministic four-hundred-plus command workload."""
    lines = ["INIT 3"]
    cells = tile_positions()
    index = 0
    for step in range(620):
        roll = RNG.random()
        if roll < 0.72:
            pid = RNG.randint(1, 3)
            r, c = cells[index % len(cells)]
            index += 1
            letter = RNG.choice(LETTERS)
            lines.append("PLACE P%d %d %d %s" % (pid, r, c, letter))
        elif roll < 0.82:
            lines.append("QUERY P%d" % RNG.randint(1, 3))
        elif roll < 0.88:
            lines.append("PATTERN P%d" % RNG.randint(1, 3))
        elif roll < 0.93:
            lines.append("RANK")
        elif roll < 0.98:
            lines.append("STATS")
        else:
            lines.append("STATE")
    lines.append("QUIT")
    return lines


def build_stress_churn():
    """Interleave creates, removes, undos and reads on a small board."""
    lines = ["INIT 2"]
    for step in range(520):
        roll = RNG.random()
        if roll < 0.34:
            lines.append("PLACE P%d %d %d %s" % (
                RNG.randint(1, 2), RNG.randint(0, 6), RNG.randint(0, 6),
                RNG.choice(LETTERS)))
        elif roll < 0.54:
            lines.append("REMOVE P%d %d %d" % (
                RNG.randint(1, 2), RNG.randint(0, 6), RNG.randint(0, 6)))
        elif roll < 0.74:
            lines.append("UNDO")
        elif roll < 0.84:
            lines.append("QUERY P%d" % RNG.randint(1, 2))
        elif roll < 0.89:
            lines.append("PATTERN P%d" % RNG.randint(1, 2))
        elif roll < 0.94:
            lines.append("RANK")
        elif roll < 0.97:
            lines.append("STATS")
        else:
            lines.append("STATE")
    lines.append("QUIT")
    return lines


add("19_stress_scale", "stress", "620 deterministic mixed-scale commands",
    build_stress_scale())
add("20_stress_adversarial_churn", "stress", "520 interleaved churn mutations and reads",
    build_stress_churn())


def main():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p147_tile_placer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, lines in SPECS:
        text = "\n".join(lines) + "\n"
        with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(SPECS))


if __name__ == "__main__":
    main()
