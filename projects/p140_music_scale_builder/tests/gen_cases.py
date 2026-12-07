"""Generate the deterministic 20-case semantic suite for the scale builder."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)

CASES = []


def add(cid, tag, lines, description):
    if isinstance(lines, str):
        lines = lines.strip("\n").split("\n")
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
            "lines": lines,
        }
    )


def note(scale_id, semitones):
    rows = ["ADD %s %d" % (scale_id, value) for value in semitones]
    return rows


def stress_scale_commands():
    rows = []
    for index in range(24):
        root = (index * 5 + 3) % 12
        lo = index % 4
        hi = lo + (index % 3)
        rows.append("CREATE scale_%02d %d %d %d" % (index, root, lo, hi))
        for value in range(0, 12, 2 + index % 3):
            rows.append("ADD scale_%02d %d" % (index, (value + index) % 12))
    for step in range(380):
        slot = RNG.randrange(24)
        scale_id = "scale_%02d" % slot
        action = RNG.randrange(10)
        if action < 5:
            rows.append("ADD %s %d" % (scale_id, RNG.randrange(12)))
        elif action == 5:
            rows.append("SET %s %d %d" % (scale_id, RNG.randrange(1, 7), RNG.randrange(12)))
        elif action == 6:
            rows.append("RANGE %s %d %d" % (scale_id, RNG.randrange(0, 4), RNG.randrange(4, 9)))
        elif action == 7:
            rows.append("SHOW %s" % scale_id)
        elif action == 8:
            rows.append("TOP %d" % RNG.randrange(1, 8))
        else:
            rows.append("DEL %s %d" % (scale_id, RNG.randrange(1, 5)))
        if step % 40 == 0:
            rows.append("STATS")
        if step % 55 == 0:
            rows.append("UNDO")
        if step % 70 == 0:
            rows.append("LIST %d" % RNG.randrange(12))
    return rows


def churn_commands():
    rows = []
    for index in range(12):
        rows.append("CREATE churn_%d %d %d %d" % (index, index % 12, 0, 2))
    operations = ["ADD", "SET", "DEL", "UNDO", "RANGE", "SHOW", "TOP", "LIST", "STATS"]
    for step in range(470):
        slot = RNG.randrange(12)
        scale_id = "churn_%d" % slot
        action = operations[RNG.randrange(len(operations))]
        if action == "ADD":
            rows.append("ADD %s %d" % (scale_id, RNG.randrange(13)))
        elif action == "SET":
            rows.append("SET %s %d %d" % (scale_id, RNG.randrange(0, 5), RNG.randrange(13)))
        elif action == "DEL":
            rows.append("DEL %s %d" % (scale_id, RNG.randrange(0, 5)))
        elif action == "UNDO":
            rows.append("UNDO")
        elif action == "RANGE":
            rows.append("RANGE %s %d %d" % (scale_id, RNG.randrange(0, 5), RNG.randrange(5, 9)))
        elif action == "SHOW":
            rows.append("SHOW %s" % scale_id)
        elif action == "TOP":
            rows.append("TOP %d" % RNG.randrange(0, 6))
        elif action == "LIST":
            rows.append("LIST *" if step % 7 == 0 else "LIST %d" % RNG.randrange(12))
        else:
            rows.append("STATS")
        if step % 90 == 0:
            rows.append("CREATE churn_%d %d 1 3" % (slot, RNG.randrange(12)))
    return rows


add(
    "01_smoke_basic",
    "smoke",
    [
        "CREATE major 0 3 5",
        "ADD major 2",
        "ADD major 4",
        "ADD major 7",
        "SHOW major",
        "STATS",
    ],
    "Create a scale, append three degrees and render it.",
)

add(
    "02_smoke_workflow",
    "smoke",
    [
        "CREATE minor 9 3 5",
        "ADD minor 3",
        "ADD minor 5",
        "ADD minor 7",
        "ADD minor 10",
        "LIST *",
        "TOP 2",
        "UNDO",
        "LIST *",
        "QUIT",
    ],
    "Full create/list/top/undo workflow with QUIT exit.",
)

add(
    "03_func_create_list",
    "functional",
    [
        "CREATE ionian 0 2 4",
        "CREATE dorian 2 2 4",
        "CREATE phrygian 4 1 3",
        "CREATE lydian 5 2 4",
        "CREATE ionian 7 2 4",
        "LIST *",
        "LIST 2",
        "LIST 5",
        "LIST 3",
        "LIST *",
    ],
    "Duplicate id rejection plus root filtered listings.",
)

add(
    "04_func_degree_edit",
    "functional",
    ["CREATE minor 9 3 5"]
    + note("minor", [2, 3, 5, 7, 11])
    + [
        "SHOW minor",
        "SET minor 3 1",
        "SHOW minor",
        "SET minor 7 0",
        "DEL minor 1",
        "SHOW minor",
        "DEL minor 9",
        "ADD minor 3",
        "ADD minor 3",
    ],
    "Insert, replace with re-sort, delete and duplicate degree guards.",
)

add(
    "05_func_show_render",
    "functional",
    ["CREATE wide 11 1 4"]
    + note("wide", [1, 4, 6, 8])
    + ["SHOW wide", "CREATE hollow 5 0 2", "SHOW hollow"],
    "Octave rendering of a wide scale and an empty scale.",
)

add(
    "06_func_range_octaves",
    "functional",
    ["CREATE oct 10 0 1"]
    + note("oct", [2, 7])
    + [
        "ADD oct 2",
        "ADD oct 7",
        "SHOW oct",
        "RANGE oct 2 3",
        "SHOW oct",
        "RANGE oct 3 3",
        "SHOW oct",
        "RANGE oct 1 2",
        "TOP 1",
    ],
    "Octave range widening, narrowing and inverted range rejection.",
)

add(
    "07_func_undo_rollback",
    "functional",
    [
        "CREATE base 0 1 2",
        "ADD base 4",
        "ADD base 7",
        "ADD base 11",
        "STATS",
        "RANGE base 2 4",
        "UNDO",
        "UNDO",
        "SHOW base",
        "UNDO",
        "UNDO",
        "UNDO",
        "SHOW base",
        "UNDO",
        "STATS",
    ],
    "Rollback replays exact prior state and empties the history.",
)

add(
    "08_func_top_ranking",
    "functional",
    [
        "CREATE alpha 0 0 2",
        "CREATE beta 5 0 4",
        "CREATE gamma 7 0 2",
        "CREATE delta 0 0 2",
    ]
    + note("alpha", [2, 7])
    + note("beta", [2, 7, 9])
    + note("gamma", [1, 3])
    + note("delta", [2, 7])
    + [
        "TOP 4",
        "TOP 2",
        "TOP 1",
        "LIST 0",
    ],
    "Multi-key ranking with span tie-break and id tie-break.",
)

add(
    "09_func_stats_aggregation",
    "functional",
    [
        "CREATE one 0 0 0",
        "ADD one 0",
        "CREATE two 1 1 2",
        "ADD two 2",
        "ADD two 4",
        "CREATE three 2 2 3",
        "ADD three 5",
        "ADD three 7",
        "ADD three 9",
        "CREATE four 3 3 3",
        "STATS",
        "TOP 4",
        "STATS",
    ],
    "Integer mean, lower median, maximum and degree distribution.",
)

add(
    "10_func_cross_state",
    "functional",
    [
        "CREATE aa 0 1 2",
        "CREATE ba 1 1 2",
        "ADD aa 3",
        "ADD ba 4",
        "ADD aa 8",
        "LIST *",
        "TOP 2",
        "UNDO",
        "LIST *",
        "SHOW aa",
        "ADD aa 3",
        "STATS",
        "UNDO",
        "STATS",
        "RANGE ba 0 3",
        "LIST *",
    ],
    "Interleaved mutations across two scales with undo interaction.",
)

add("11_edge_empty", "boundary", ["", "   ", "\t", ""], "Empty and whitespace-only stdin yields no output.")

add(
    "12_edge_thresholds",
    "boundary",
    [
        "CREATE edge 11 0 0",
        "ADD edge 0",
        "ADD edge 11",
        "SHOW edge",
        "SET edge 1 11",
        "SHOW edge",
        "SET edge 1 0",
        "ADD edge 1",
        "CREATE full 0 0 0",
    ]
    + note("full", list(range(12)))
    + [
        "ADD full 3",
        "ADD full 12",
        "SHOW full",
        "TOP 50",
        "TOP 1",
        "RANGE full 8 8",
        "TOP 3",
    ],
    "Exact boundary sweeps for pitch, degree index, caps and top-K.",
)

add(
    "13_edge_zero_neg_extremes",
    "boundary",
    [
        "CREATE zero 0 0 0",
        "ADD zero 0",
        "ADD zero -0",
        "CREATE negroot -1 0 2",
        "CREATE badrange 3 5 2",
        "CREATE neglo 3 -1 2",
        "CREATE highroot 12 0 2",
        "CREATE id_with_UPPER 0 0 0",
        "RANGE zero -1 1",
        "SET zero 0 6",
        "SET zero -1 6",
        "DEL zero 0",
        "SHOW zero",
        "LIST -1",
        "LIST 99",
        "TOP -5",
        "TOP 0",
        "LIST *",
    ],
    "Zero, negative and out-of-domain scalars with recovery.",
)

add(
    "14_edge_single_and_ties",
    "boundary",
    [
        "CREATE solo 4 2 2",
        "ADD solo 5",
        "SHOW solo",
        "TOP 1",
        "CREATE t1 0 0 1",
        "CREATE t2 0 0 1",
        "CREATE t3 0 0 1",
        "ADD t1 6",
        "ADD t2 6",
        "ADD t3 6",
        "TOP 3",
        "LIST 0",
        "STATS",
    ],
    "Single-element scale, single octave and a three-way tie.",
)

add(
    "15_cf_early_exits",
    "control_flow",
    [
        "CREATE aa 0 0 1",
        "ADD aa 1",
        "LIST",
        "SHOW",
        "TOP",
        "STATS extra",
        "UNDO extra",
        "CREATE ba 2 0 1",
        "ADD aa 2",
        "CREATE ba 3 0 1",
        "QUIT",
        "CREATE ca 1 1 1",
        "ADD ca 4",
    ],
    "Guard clauses, arity short-circuits and QUIT early exit.",
)

add(
    "16_cf_loop_continue_break",
    "control_flow",
    [
        "CREATE loop 0 0 3",
        "ADD loop 1",
        "ADD loop 1",
        "ADD loop 5",
        "ADD loop 8",
        "SET loop 1 5",
        "ADD loop 8",
        "ADD loop 11",
        "DEL loop 5",
        "DEL loop 5",
        "ADD loop 3",
        "TOP 1",
        "SHOW loop",
        "UNDO",
        "SHOW loop",
        "UNDO",
        "SHOW loop",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "SHOW loop",
    ],
    "Repeated guard failures, re-sorting and a drain of the undo stack.",
)

add(
    "17_err_syntax_args",
    "error_handling",
    [
        "CREATE",
        "CREATE onlyid",
        "CREATE bad 0 0",
        "CREATE bad 0 0 0 0",
        "CREATE ok 0 0 2",
        "ADD",
        "ADD ok",
        "ADD ok 1 2",
        "CREATE ok 1 0 2",
        "FOO ok",
        "LIST 1 2",
        "SHOW ok extra",
        "TOP 1 2",
        "ADD ok +",
        "ADD ok -",
        "ADD ok 1.5",
        "ADD ok 12x",
        "ADD ok 999999999999",
        "ADD ok 2",
        "SHOW ok",
        "LIST *",
    ],
    "Malformed arity, identifiers and integers followed by recovery.",
)

add(
    "18_err_domain_recovery",
    "error_handling",
    [
        "CREATE dom 0 0 2",
        "ADD dom 12",
        "ADD dom 11",
        "SHOW dom",
        "RANGE dom 9 9",
        "RANGE dom 2 0",
        "RANGE dom 0 2",
        "SET dom 1 12",
        "SET dom 2 3",
        "DEL dom 2",
        "DEL dom 2",
        "ADD dom 3",
        "SHOW dom",
        "TOP 60",
        "TOP 2",
        "UNDO",
        "SHOW dom",
        "STATS",
    ],
    "Field domain errors leave state untouched, then valid recovery.",
)

add(
    "19_stress_scale",
    "stress",
    stress_scale_commands(),
    "Six hundred plus deterministic commands over twenty-four scales.",
)

add(
    "20_stress_adversarial_churn",
    "stress",
    churn_commands(),
    "Interleaved add/set/del/undo/query churn with injected errors.",
)


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p140_music_scale_builder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for entry in CASES:
        body = "\n".join(entry["lines"])
        if body:
            body += "\n"
        with open(os.path.join(HERE, entry["in_file"]), "w", encoding="utf-8") as handle:
            handle.write(body)
        with open(os.path.join(HERE, entry["out_file"]), "w", encoding="utf-8") as handle:
            handle.write("")
        manifest["cases"].append(
            {
                "id": entry["id"],
                "tag": entry["tag"],
                "in_file": entry["in_file"],
                "out_file": entry["out_file"],
                "expected_exit_code": entry["expected_exit_code"],
                "timeout_ms": entry["timeout_ms"],
                "description": entry["description"],
            }
        )
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
