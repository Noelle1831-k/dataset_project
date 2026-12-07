"""Deterministic ShapeMaster case generator (22 cases, fixed seed 2026)."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
TYPES = ("rect", "circle", "tri", "poly")
RNG = random.Random(2026)


def make_case(cid, tag, body, desc, timeout=2000):
    return {
        "id": cid,
        "tag": tag,
        "body": body,
        "desc": desc,
        "timeout": timeout,
    }


def add(sid, kind, x, y, w, h, color):
    return "ADD %d %s %d %d %d %d %d" % (sid, kind, x, y, w, h, color)


def basic_cases():
    smoke = [
        make_case(
            "01_smoke_basic",
            "smoke",
            "\n".join(
                [
                    add(1, "rect", 0, 0, 10, 5, 3),
                    add(2, "circle", 5, 5, 8, 8, 4),
                    add(3, "tri", 2, 2, 6, 6, 2),
                    "LIST",
                    "STATS",
                    "RANK 2",
                    "QUIT",
                ]
            )
            + "\n",
            "Three shapes, listing, statistics and top-2 ranking, then QUIT.",
        ),
        make_case(
            "02_smoke_workflow",
            "smoke",
            "\n".join(
                [
                    add(10, "rect", 1, 1, 12, 4, 5),
                    add(11, "poly", 3, 3, 9, 7, 6),
                    add(12, "circle", 4, 2, 6, 6, 1),
                    "GROUP 4 10 11",
                    "ALIGN y 20 10 11",
                    "LIST 4",
                    "RANK 3",
                    "UNDO",
                    "STATS 4",
                ]
            )
            + "\n",
            "Group two shapes, align them, rank, undo the alignment and summarize.",
        ),
    ]
    return smoke


def functional_cases():
    cases = []
    cases.append(
        make_case(
            "03_func_add_all_types",
            "functional",
            "\n".join(
                [
                    add(1, "rect", -4, -4, 7, 6, 0),
                    add(2, "circle", 0, 0, 9, 9, 15),
                    add(3, "tri", 2, -3, 8, 5, 7),
                    add(4, "poly", -6, 4, 5, 11, 9),
                    "LIST",
                    "STATS",
                ]
            )
            + "\n",
            "Every shape type contributes its exact integer area.",
        )
    )
    cases.append(
        make_case(
            "04_func_move_style",
            "functional",
            "\n".join(
                [
                    add(1, "rect", 0, 0, 4, 3, 1),
                    "MOVE 1 -3 7",
                    "MOVE 1 2 -2",
                    "STYLE 1 12",
                    "LIST",
                    "UNDO",
                    "LIST",
                ]
            )
            + "\n",
            "Repeated translations and restyle, with undo reverting the last style.",
        )
    )
    cases.append(
        make_case(
            "05_func_group_assign",
            "functional",
            "\n".join(
                [
                    add(1, "rect", 0, 0, 5, 5, 1),
                    add(2, "rect", 10, 0, 4, 4, 2),
                    add(3, "rect", 20, 0, 3, 3, 3),
                    "GROUP 8 1 2 3",
                    "GROUP 9 2",
                    "LIST 8",
                    "LIST 9",
                    "STATS 8",
                ]
            )
            + "\n",
            "Shapes are reassigned to groups; filtered listings and stats follow.",
        )
    )
    cases.append(
        make_case(
            "06_func_align_both_axes",
            "functional",
            "\n".join(
                [
                    add(1, "rect", 0, 0, 6, 6, 3),
                    add(2, "tri", 30, 40, 6, 6, 4),
                    add(3, "circle", 70, 90, 8, 8, 5),
                    "ALIGN x -15 1 2 3",
                    "ALIGN y 77 1 3",
                    "LIST",
                    "STATS",
                    "UNDO",
                    "STATS",
                ]
            )
            + "\n",
            "Alignment on both axes changes the bounding box; undo restores it.",
        )
    )
    cases.append(
        make_case(
            "07_func_list_group_filter",
            "functional",
            "\n".join(
                [
                    add(5, "rect", 1, 2, 9, 4, 6),
                    add(6, "tri", -2, 3, 7, 8, 7),
                    add(7, "poly", 4, -5, 11, 2, 8),
                    "GROUP 3 5 7",
                    "GROUP 4 6",
                    "LIST 3",
                    "LIST 4",
                    "LIST 0",
                    "LIST 99",
                ]
            )
            + "\n",
            "Group 0 means all shapes; empty groups list zero rows.",
        )
    )
    cases.append(
        make_case(
            "08_func_rank_ties",
            "functional",
            "\n".join(
                [
                    add(9, "rect", 0, 0, 5, 4, 1),
                    add(3, "rect", 1, 1, 4, 5, 1),
                    add(7, "rect", 2, 2, 10, 2, 1),
                    add(11, "tri", 3, 3, 8, 8, 1),
                    "RANK 10",
                    "RANK 2",
                    "RANK 1",
                ]
            )
            + "\n",
            "Equal 20-area shapes tie and order by ascending id; k is capped.",
        )
    )
    cases.append(
        make_case(
            "09_func_stats_aggregate",
            "functional",
            "\n".join(
                [
                    add(1, "rect", -10, -10, 10, 10, 2),
                    add(2, "circle", 5, 5, 16, 16, 2),
                    add(3, "tri", 20, -5, 9, 13, 3),
                    "GROUP 6 1 2",
                    "GROUP 7 3",
                    "STATS 6",
                    "STATS 7",
                    "STATS 0",
                    "STATS 44",
                ]
            )
            + "\n",
            "Aggregates per group: count, sum, floored mean, extrema, bounding box.",
        )
    )
    cases.append(
        make_case(
            "10_func_undo_chain",
            "functional",
            "\n".join(
                [
                    add(1, "rect", 0, 0, 4, 4, 1),
                    add(2, "rect", 8, 0, 4, 4, 2),
                    "DEL 1",
                    "MOVE 2 10 10",
                    "STYLE 2 9",
                    "GROUP 5 2",
                    "UNDO",
                    "UNDO",
                    "LIST",
                    "UNDO",
                    "LIST",
                    "UNDO",
                    "UNDO",
                    "UNDO",
                ]
            )
            + "\n",
            "Mixed mutations unwind one snapshot at a time, including deletion.",
        )
    )
    return cases


def boundary_cases():
    cases = []
    cases.append(
        make_case(
            "11_edge_empty",
            "boundary",
            "\n   \n\t\n\n",
            "Whitespace-only stdin produces no output and exits zero.",
        )
    )
    cases.append(
        make_case(
            "12_edge_thresholds",
            "boundary",
            "\n".join(
                [
                    add(1, "rect", -100000, -100000, 10000, 10000, 0),
                    add(2, "circle", 100000, 100000, 1, 1, 15),
                    "MOVE 1 0 0",
                    "MOVE 1 1 0",
                    "MOVE 2 0 0",
                    "ALIGN y 100000 1 2",
                    "ALIGN x -100000 1 2",
                    "STYLE 2 15",
                    "RANK 1000",
                    "RANK 1",
                    "STATS",
                ]
            )
            + "\n",
            "Exact coordinate, size, color and k limits plus the first overflow.",
        )
    )
    cases.append(
        make_case(
            "13_edge_zero_neg_extremes",
            "boundary",
            "\n".join(
                [
                    add(1, "rect", -1, -1, 1, 1, 0),
                    add(2, "tri", -50000, 50000, 10000, 2, 15),
                    add(0, "rect", 0, 0, 1, 1, 1),
                    add(3, "rect", 0, 0, 0, 5, 1),
                    add(4, "rect", 0, 0, -3, 5, 1),
                    add(5, "rect", 0, 0, 5, 5, -1),
                    "MOVE 1 -99999 -99999",
                    "MOVE 2 99999 99999",
                    "MOVE 2 1 0",
                    "DEL -4",
                    "RANK 3",
                    "STATS",
                ]
            )
            + "\n",
            "Zero, negative and extreme fields are rejected without corrupting state.",
        )
    )
    cases.append(
        make_case(
            "14_edge_single_and_ties",
            "boundary",
            "\n".join(
                [
                    add(42, "circle", 0, 0, 5, 5, 7),
                    "LIST",
                    "RANK 1",
                    "STATS",
                    add(2, "rect", 0, 0, 5, 5, 1),
                    add(9, "rect", 9, 9, 5, 5, 1),
                    add(1, "rect", -5, -5, 5, 5, 1),
                    "RANK 5",
                    "LIST 0",
                ]
            )
            + "\n",
            "Single-shape state and a three-way area tie ordered by id.",
        )
    )
    history_lines = [add(i, "rect", i, i, 2, 3, i % 16) for i in range(1, 35)]
    history_lines += ["LIST", "UNDO"] * 0
    history_lines += ["UNDO" for _ in range(33)]
    history_lines += ["LIST", "STATS", "UNDO"]
    cases.append(
        make_case(
            "15_edge_history_capacity",
            "boundary",
            "\n".join(history_lines) + "\n",
            "34 mutations exceed the 32-frame undo cap; the oldest frames are dropped.",
        )
    )
    return cases


def control_cases():
    cases = []
    cases.append(
        make_case(
            "16_cf_early_exits",
            "control_flow",
            "\n".join(
                [
                    "ADD",
                    "ADD 1 rect 0 0 5 5",
                    "ADD x rect 0 0 5 5 1",
                    "ADD 1 rect 0 0 5 5 1",
                    "MOVE 1",
                    "RANK",
                    "STATS 1 2",
                    "LIST 1 2",
                    add(2, "tri", 3, 3, 8, 8, 4),
                    "RANK 1",
                    "QUIT",
                    "ADD 3 rect 0 0 1 1 1",
                ]
            )
            + "\n",
            "Guard clauses exit early on malformed argument counts; QUIT stops input.",
        )
    )
    cases.append(
        make_case(
            "17_cf_loop_continue_break",
            "control_flow",
            "\n".join(
                [
                    add(1, "rect", 0, 0, 10, 10, 1),
                    add(2, "rect", 0, 0, 9, 9, 1),
                    add(3, "rect", 0, 0, 8, 8, 1),
                    add(4, "rect", 0, 0, 7, 7, 1),
                    add(5, "rect", 0, 0, 6, 6, 1),
                    "GROUP 2 1 3 5",
                    "RANK 2 2",
                    "RANK 3 2",
                    "RANK 9 77",
                    "STATS 2",
                    "LIST 77",
                ]
            )
            + "\n",
            "Ranking stops after k rows while filters skip non-matching shapes.",
        )
    )
    return cases


def error_cases():
    cases = []
    cases.append(
        make_case(
            "18_err_syntax_args",
            "error_handling",
            "\n".join(
                [
                    "ADD 1 rect 0 0 5 5 1 extra",
                    "ADD 1 rect 0 0 5 five 1",
                    "ADD 1 rect 0 0 +5 -5 1",
                    "MOVE 1 2",
                    "MOVE one 2 3",
                    "STYLE 1",
                    "STYLE 1 1 2",
                    "GROUP",
                    "GROUP 3",
                    "ALIGN z 1 1",
                    "ALIGN x 1",
                    "UNDO now",
                    "LIST 1 2",
                    "RANK 1 2 3",
                    "STATS x",
                    "NOPE 1",
                    add(1, "rect", 0, 0, 5, 5, 1),
                    "LIST",
                ]
            )
            + "\n",
            "Every malformed arity or token shape yields ERR SYNTAX and recovery works.",
        )
    )
    cases.append(
        make_case(
            "19_err_domain_recovery",
            "error_handling",
            "\n".join(
                [
                    add(1, "rect", 0, 0, 5, 5, 1),
                    add(1, "tri", 1, 1, 2, 2, 2),
                    add(2, "hex", 0, 0, 5, 5, 1),
                    add(2, "rect", 0, 0, 5, 5, 16),
                    "MOVE 99 1 1",
                    "STYLE 99 2",
                    "GROUP 0 1",
                    "GROUP 4 1 99",
                    "ALIGN x 200000 1",
                    "ALIGN x 5 1 99",
                    "DEL 99",
                    "STATS 0",
                    "DEL 1",
                    "LIST",
                    "UNDO",
                    "LIST",
                ]
            )
            + "\n",
            "Duplicate ids, bad types, ranges and missing ids fail atomically, then undo.",
        )
    )
    cases.append(
        make_case(
            "20_err_undo_empty",
            "error_handling",
            "\n".join(
                [
                    "UNDO",
                    "UNDO",
                    "STATS",
                    add(1, "poly", -3, -3, 8, 8, 6),
                    "UNDO",
                    "UNDO",
                    add(2, "rect", 0, 0, 2, 2, 2),
                    "MOVE 2 1 1",
                    "UNDO",
                    "UNDO",
                    "LIST",
                ]
            )
            + "\n",
            "Undo on an empty history errors; exhausted stacks recover with new commands.",
        )
    )
    return cases


def stress_cases():
    scale = []
    live = []
    next_id = 1
    for step in range(620):
        roll = RNG.randrange(100)
        if roll < 46 and next_id <= 280:
            kind = TYPES[RNG.randrange(4)]
            line = add(
                next_id,
                kind,
                RNG.randint(-20000, 20000),
                RNG.randint(-20000, 20000),
                RNG.randint(1, 900),
                RNG.randint(1, 900),
                RNG.randint(0, 15),
            )
            scale.append(line)
            live.append(next_id)
            next_id += 1
        elif roll < 62 and live:
            sid = RNG.choice(live)
            scale.append(
                "MOVE %d %d %d" % (sid, RNG.randint(-300, 300), RNG.randint(-300, 300))
            )
        elif roll < 70 and live:
            scale.append("STYLE %d %d" % (RNG.choice(live), RNG.randint(0, 15)))
        elif roll < 78 and len(live) >= 2:
            picked = RNG.sample(live, min(len(live), RNG.randint(2, 4)))
            scale.append("GROUP %d %s" % (RNG.randint(1, 6), " ".join(map(str, picked))))
        elif roll < 85 and live:
            picked = RNG.sample(live, min(len(live), RNG.randint(1, 3)))
            scale.append(
                "ALIGN %s %d %s"
                % (
                    "x" if RNG.randrange(2) == 0 else "y",
                    RNG.randint(-1000, 1000),
                    " ".join(map(str, picked)),
                )
            )
        elif roll < 90 and live:
            sid = RNG.choice(live)
            scale.append("DEL %d" % sid)
            live.remove(sid)
        elif roll < 95:
            scale.append("RANK %d" % RNG.randint(1, 12))
        elif roll < 98:
            scale.append("STATS %d" % RNG.randint(0, 6))
        else:
            scale.append("UNDO")
    cases = [
        make_case(
            "21_stress_scale",
            "stress",
            "\n".join(scale) + "\n",
            "620 deterministic mixed commands over a large shape population.",
            timeout=4000,
        )
    ]

    churn = []
    live = []
    next_id = 100
    for cycle in range(130):
        sid = next_id
        churn.append(add(sid, TYPES[cycle % 4], cycle, -cycle, 3 + cycle % 17, 4 + cycle % 13, cycle % 16))
        live.append(sid)
        next_id += 1
        churn.append("MOVE %d %d %d" % (sid, cycle % 7 - 3, 2 - cycle % 5))
        if len(live) >= 3:
            churn.append("GROUP %d %s" % (1 + cycle % 5, " ".join(map(str, RNG.sample(live, 2)))))
        if cycle % 3 == 0:
            churn.append("ALIGN %s %d %s" % ("x" if cycle % 2 else "y", cycle % 21, RNG.choice(live)))
        if cycle % 4 == 1 and len(live) > 4:
            victim = RNG.choice(live)
            churn.append("DEL %d" % victim)
            live.remove(victim)
        if cycle % 2 == 0:
            churn.append("UNDO")
        churn.append("RANK %d" % (1 + cycle % 5))
        if cycle % 5 == 0:
            churn.append("STATS %d" % (cycle % 6))
        if cycle % 7 == 0:
            churn.append("LIST 0")
    cases.append(
        make_case(
            "22_stress_adversarial_churn",
            "stress",
            "\n".join(churn) + "\n",
            "Interleaved add/move/group/align/del/undo/rank churn with rollbacks.",
            timeout=4000,
        )
    )
    return cases


def build_manifest(cases):
    entries = []
    for case in cases:
        rel_in = "cases/%s.in" % case["id"]
        rel_out = "cases/%s.out" % case["id"]
        entries.append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": rel_in,
                "out_file": rel_out,
                "expected_exit_code": 0,
                "timeout_ms": case["timeout"],
                "description": case["desc"],
            }
        )
    return {
        "schema_version": "2.0",
        "task_id": "p143_shapemaster",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }


def main():
    cases = []
    cases += basic_cases()
    cases += functional_cases()
    cases += boundary_cases()
    cases += control_cases()
    cases += error_cases()
    cases += stress_cases()
    os.makedirs(CASES_DIR, exist_ok=True)
    for case in cases:
        path = os.path.join(CASES_DIR, case["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["body"])
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(build_manifest(cases), handle, indent=2)
        handle.write("\n")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
