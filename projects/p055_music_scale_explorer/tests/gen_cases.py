"""Deterministic case generator for the Music Scale Explorer test suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = []


def add_case(case_id, tag, description, lines):
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "description": description,
            "lines": list(lines),
        }
    )


def degree_pick(rng, count, top):
    """Sorted distinct degree list starting at zero."""
    chosen = [0]
    while len(chosen) < count:
        candidate = rng.randint(1, top)
        if candidate not in chosen:
            chosen.append(candidate)
    chosen.sort()
    return chosen


def scale_line(sid, name, root, degrees):
    body = ",".join(str(v) for v in degrees)
    return "ADD " + sid + " " + name + " " + str(root) + " " + body


def build_smoke():
    add_case(
        "01_smoke_basic",
        "smoke",
        "Minimal add/list/quit flow",
        [
            "ADD ion Ionian 0 0,2,4,5,7,9,11",
            "ADD dor Dorian 2 0,2,3,5,7,9,10",
            "LIST 7 7",
            "STATS",
            "QUIT",
        ],
    )
    add_case(
        "02_smoke_workflow",
        "smoke",
        "Add, play, rank, delete and undo in one session",
        [
            "ADD pen Pentatonic 0 0,2,4,7,9",
            "ADD blues Blues 3 0,3,5,6,7,10",
            "PLAY pen 6",
            "PLAY blues 4",
            "PLAY pen 3",
            "TOP 2",
            "LIST 5 7",
            "DEL blues",
            "UNDO 1",
            "STATS",
        ],
    )


def build_functional():
    add_case(
        "03_func_add_list",
        "functional",
        "Populate a mixed registry then scan several degree windows",
        [
            "ADD maj Major 0 0,2,4,5,7,9,11",
            "ADD nat NaturalMinor 9 0,2,3,5,7,8,10",
            "ADD penta MajorPentatonic 5 0,2,4,7,9",
            "ADD blues HeptBlues 6 0,3,5,6,7,10",
            "ADD whole WholeTone 1 0,2,4,6,8,10",
            "ADD tri MinorTriad 8 0,3,7",
            "LIST 3 8",
            "LIST 5 5",
            "LIST 7 7",
            "LIST 3 3",
            "STATS",
        ],
    )
    add_case(
        "04_func_play_notes",
        "functional",
        "Playback wraps through the degree cycle for many note counts",
        [
            "ADD hex Hexatonic 11 0,2,4,5,7,9",
            "ADD oct Octatonic 4 0,1,3,4,6,7,9,10",
            "PLAY hex 1",
            "PLAY hex 7",
            "PLAY hex 8",
            "PLAY hex 12",
            "PLAY oct 22",
            "PLAY oct 32",
            "TOP 2",
        ],
    )
    add_case(
        "05_func_transpose",
        "functional",
        "Transpose a scale up, down, by zero and by both extremes",
        [
            "ADD mix Mixolydian 7 0,2,4,5,7,9,10",
            "TRANSPOSE mix 5",
            "PLAY mix 4",
            "TRANSPOSE mix -7",
            "TRANSPOSE mix 0",
            "TRANSPOSE mix 11",
            "TRANSPOSE mix -11",
            "PLAY mix 3",
            "STATS",
        ],
    )
    add_case(
        "06_func_top_ranking",
        "functional",
        "Ranking places the most played scale first and breaks ties by id",
        [
            "ADD aaa Alpha 0 0,2,4",
            "ADD bbb Beta 1 0,3,7",
            "ADD ccc Gamma 2 0,4,7",
            "ADD ddd Delta 3 0,5,7",
            "PLAY aaa 3",
            "PLAY bbb 3",
            "PLAY ccc 3",
            "PLAY ddd 3",
            "PLAY aaa 3",
            "PLAY ddd 3",
            "TOP 1",
            "TOP 3",
            "TOP 10",
        ],
    )
    add_case(
        "07_func_undo_chain",
        "functional",
        "Chained undo repairs deletion, transposition and playback",
        [
            "ADD one First 0 0,2,4,5,7",
            "ADD two Second 5 0,3,5,7,10",
            "ADD three Third 10 0,2,3,7,9",
            "DEL two",
            "TRANSPOSE one 9",
            "PLAY three 9",
            "PLAY one 4",
            "UNDO 1",
            "STATS",
            "UNDO 3",
            "LIST 3 8",
            "STATS",
            "UNDO 6",
            "STATS",
        ],
    )
    add_case(
        "08_func_stats",
        "functional",
        "Integer aggregates over a registry with uneven play counts",
        [
            "ADD s1 Small 0 0,3,7",
            "ADD s2 Mid 4 0,2,4,6,8",
            "ADD s3 Big 11 0,1,2,3,4,5,6,7",
            "PLAY s2 5",
            "PLAY s2 5",
            "PLAY s3 8",
            "STATS",
            "DEL s1",
            "STATS",
            "TOP 5",
        ],
    )
    add_case(
        "09_func_sort_tiebreak",
        "functional",
        "Listing resolves equal degree counts by name then identifier",
        [
            "ADD z9 Zebra 0 0,2,5",
            "ADD a1 Zebra 1 0,3,5",
            "ADD m5 Aardvark 2 0,4,5",
            "ADD b2 Aardvark 3 0,5,6",
            "LIST 3 3",
            "ADD q7 Quartal 4 0,5,10,3",
            "ADD q8 Quartal 5 0,5,10,4",
            "LIST 4 4",
            "LIST 3 4",
        ],
    )
    add_case(
        "10_func_cross_state",
        "functional",
        "Delete and re-add the same identifier across commands",
        [
            "ADD loop Cycle 0 0,2,4,7,9",
            "PLAY loop 5",
            "DEL loop",
            "STATS",
            "ADD loop Cycle2 7 0,1,4,7,10",
            "LIST 5 5",
            "TOP 2",
            "UNDO 2",
            "STATS",
            "LIST 3 8",
        ],
    )
    add_case(
        "22_func_spans",
        "functional",
        "Span column honours the largest degree offset",
        [
            "ADD wide Wide 0 0,1,2,3,4,5,10,11",
            "ADD narrow Narrow 0 0,1,2",
            "ADD mid Mid 6 0,2,4,5,7",
            "ADD odd Odd 9 0,3,6,9",
            "LIST 3 8",
            "TOP 4",
            "STATS",
        ],
    )


def build_boundary():
    add_case(
        "11_edge_empty",
        "boundary",
        "Whitespace-only input terminates cleanly with no output",
        ["", "   ", "\t\t", ""],
    )
    add_case(
        "12_edge_thresholds",
        "boundary",
        "Exact threshold values for every bounded argument",
        [
            "ADD lo Low 0 0,1,2",
            "ADD hi High 11 0,1,2,3,4,5,10,11",
            "TRANSPOSE lo -11",
            "TRANSPOSE hi 11",
            "PLAY lo 1",
            "PLAY hi 32",
            "LIST 3 8",
            "TOP 1",
            "TOP 10",
            "UNDO 64",
            "STATS",
        ],
    )
    add_case(
        "13_edge_zero_neg_extremes",
        "boundary",
        "Zero roots, negative deltas and dense degrees stay exact",
        [
            "ADD z ZeroRoot 0 0,1,2,3,4,5,6,7",
            "ADD n NegRoot 0 0,7,8,9,10,11",
            "TRANSPOSE n -1",
            "TRANSPOSE n -11",
            "TRANSPOSE z 0",
            "PLAY z 8",
            "PLAY n 6",
            "TOP 2",
            "STATS",
        ],
    )
    add_case(
        "14_edge_single_and_ties",
        "boundary",
        "A single scale with duplicate play counts and k beyond the size",
        [
            "ADD only Solo 3 0,2,4,6",
            "PLAY only 4",
            "TOP 5",
            "LIST 4 4",
            "STATS",
            "UNDO 5",
            "STATS",
        ],
    )
    add_case(
        "21_edge_capacity",
        "boundary",
        "Registry capacity is exactly 64 scales",
        [scale_line("s%02d" % i, "N%02d" % i, i % 12, [0, 2, 4, 6][0:4])
         for i in range(64)]
        + [
            "STATS",
            "ADD over Overflow 0 0,2,4",
            "TOP 3",
            "UNDO 1",
            "STATS",
        ],
    )


def build_control_flow():
    add_case(
        "15_cf_early_exits",
        "control_flow",
        "QUIT stops the stream immediately and trailing lines never run",
        [
            "ADD a A 0 0,2,4",
            "STATS",
            "QUIT",
            "ADD b B 1 0,3,7",
            "DEL a",
            "STATS",
        ],
    )
    add_case(
        "16_cf_loop_continue_break",
        "control_flow",
        "Blank lines and rejected commands never abort the read loop",
        [
            "",
            "BOGUS one",
            "",
            "ADD keep Keep 2 0,2,5,7",
            "ADD keep Dup 2 0,2,5,7",
            "PLAY keep 4",
            "",
            "STATS",
            "LIST 4 4",
            "UNDO 1",
            "",
            "PLAY keep 2",
            "TOP 3",
            "QUIT",
        ],
    )


def build_errors():
    add_case(
        "17_err_syntax_args",
        "error_handling",
        "Arity and type errors are rejected without stopping the engine",
        [
            "ADD",
            "ADD onlyid",
            "ADD a A 0",
            "ADD a A 0 0,2,4 extra",
            "DEL",
            "DEL a b",
            "LIST 3",
            "LIST 3 5 7",
            "TOP",
            "TOP 1 2",
            "UNDO",
            "STATS now",
            "ADD aa A x 0,2,4",
            "ADD bb B 0 0,2,4x",
            "ADD cc C 0 0,,2",
            "ADD d_ D 0 0,2,4",
            "ADD e! E 0 0,2,4",
            "ADD toolongidentifier F 0 0,2,4",
            "LIST x 5",
            "TOP yy",
            "PLAY zz q",
            "TRANSPOSE zz q",
            "UNDO q",
            "ADD ok Fine 3 0,2,7",
            "STATS",
        ],
    )
    add_case(
        "18_err_domain_recovery",
        "error_handling",
        "Domain violations followed by valid recovery commands",
        [
            "ADD r12 Bad 12 0,2,4",
            "ADD rneg Bad -1 0,2,4",
            "TRANSPOSE missing 5",
            "DEL missing",
            "ADD two Twice 0 0,3,6",
            "ADD two Again 1 0,3,6",
            "ADD rev Reversed 0 0,5,3",
            "ADD first NonZero 0 2,3,5",
            "ADD short Short 0 0,5",
            "ADD long Long 0 0,1,2,3,4,5,6,7,8",
            "ADD out Out 0 0,2,14",
            "TRANSPOSE two 12",
            "TRANSPOSE two -12",
            "PLAY two 0",
            "PLAY two 33",
            "LIST 2 5",
            "LIST 8 3",
            "TOP 0",
            "TOP 11",
            "UNDO 0",
            "UNDO 65",
            "TRANSPOSE two 4",
            "PLAY two 5",
            "STATS",
            "LIST 3 8",
            "UNDO 2",
            "STATS",
        ],
    )


def build_stress():
    rng = random.Random(2026)
    lines = []
    for i in range(30):
        sid = "sc%02d" % i
        name = "Name%02d" % i
        lines.append(scale_line(sid, name, i % 12, degree_pick(rng, 3 + i % 6, 11)))
    ids = ["sc%02d" % i for i in range(30)]
    ops = 0
    while ops < 560:
        pick = rng.random()
        target = ids[rng.randrange(0, len(ids))]
        if pick < 0.42:
            lines.append("PLAY " + target + " " + str(rng.randint(1, 32)))
        elif pick < 0.62:
            lines.append("TRANSPOSE " + target + " " + str(rng.randint(-11, 11)))
        elif pick < 0.75:
            lines.append("LIST " + str(rng.randint(3, 6)) + " " + str(rng.randint(6, 8)))
        elif pick < 0.85:
            lines.append("TOP " + str(rng.randint(1, 10)))
        elif pick < 0.93:
            lines.append("UNDO " + str(rng.randint(1, 8)))
        else:
            lines.append("STATS")
        ops += 1
    lines.append("STATS")
    add_case(
        "19_stress_scale",
        "stress",
        "Sustained mixed workload of more than six hundred commands",
        lines,
    )

    churn = []
    live = []
    for i in range(24):
        sid = "k%02d" % i
        live.append(sid)
        churn.append(scale_line(sid, "K%02d" % i, rng.randint(0, 11), degree_pick(rng, rng.randint(3, 8), 11)))
    steps = 0
    while steps < 480:
        action = rng.randrange(0, 10)
        sid = "k%02d" % rng.randrange(0, 26)
        if action < 3:
            root = rng.randint(0, 11)
            churn.append(scale_line(sid, "C%02d" % rng.randrange(0, 99), root, degree_pick(rng, rng.randint(3, 8), 11)))
            if sid not in live:
                live.append(sid)
        elif action < 5:
            churn.append("DEL " + sid)
        elif action < 7:
            churn.append("UNDO " + str(rng.randint(1, 6)))
        elif action < 8:
            churn.append("TRANSPOSE " + sid + " " + str(rng.randint(-11, 11)))
        elif action < 9:
            churn.append("LIST " + str(rng.randint(3, 8)) + " " + str(rng.randint(3, 8)))
        else:
            churn.append("PLAY " + sid + " " + str(rng.randint(1, 32)))
        steps += 1
    churn.extend(["TOP 6", "STATS", "LIST 3 8", "STATS"])
    add_case(
        "20_stress_adversarial_churn",
        "stress",
        "Interleaved create, delete, transpose, undo and query churn",
        churn,
    )


def write_cases():
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    seen = set()
    manifest_cases = []
    for case in CASES:
        case_id = case["id"]
        if case_id in seen:
            raise ValueError("duplicate case id " + case_id)
        seen.add(case_id)
        in_rel = "cases/" + case_id + ".in"
        out_rel = "cases/" + case_id + ".out"
        with open(os.path.join(BASE, in_rel), "w", encoding="utf-8") as handle:
            for line in case["lines"]:
                handle.write(line + "\n")
        manifest_cases.append(
            {
                "id": case_id,
                "tag": case["tag"],
                "in_file": in_rel,
                "out_file": out_rel,
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": case["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p055_music_scale_explorer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")
    return len(manifest_cases)


if __name__ == "__main__":
    total = write_cases()
    print("generated", total, "cases")
