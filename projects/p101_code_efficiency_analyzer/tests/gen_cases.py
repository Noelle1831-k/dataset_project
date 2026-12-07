"""Deterministic generator for the Code Efficiency Analyzer test corpus."""

import json
import pathlib
import random

HERE = pathlib.Path(__file__).resolve().parent
CASES_DIR = HERE / "cases"

CASES = []


def emit(case_id, tag, description, lines):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES_DIR / ("%s.in" % case_id)).write_text(text, encoding="utf-8")


def record(cid, name, n, ops, space):
    return "ADD %s %s %d %d %d" % (cid, name, n, ops, space)


emit("01_smoke_basic", "smoke", "Add three snippets, rank them and print stats.",
     [
         record("s1", "linear_scan", 500, 900, 700),
         record("s2", "nested_loop", 500, 250000, 200000),
         record("s3", "hash_probe", 500, 700, 3000),
         "RANK 3",
         "STATS",
     ])

emit("02_smoke_workflow", "smoke", "Create, update, query, delete and undo one record.",
     [
         record("w1", "merge_sort", 1000, 10000, 8500),
         "QUERY ops 5000 20000",
         "UPDATE w1 space 1200",
         "RANK 2",
         "DEL w1",
         "STATS",
         "UNDO",
         "STATS",
     ])

emit("03_func_scoring_matrix", "functional",
     "Scoring matrix across five orders of magnitude of n, ops and space.",
     [
         record("m1", "tiny", 10, 15, 40),
         record("m2", "chatty", 10, 900, 5000),
         record("m3", "quad", 900, 800000, 120000),
         record("m4", "bulk", 1000000, 2000000, 4000000),
         record("m5", "sloppy", 2000, 90000000, 70000000),
         record("m6", "lean", 70000, 70000, 140000),
         "RANK 6 score",
         "STATS",
     ])

emit("04_func_update_transitions", "functional",
     "Every updatable field moves the score and growth band.",
     [
         record("u1", "draft", 250, 250, 500),
         "STATS",
         "UPDATE u1 n 1000",
         "UPDATE u1 ops 4000",
         "UPDATE u1 space 1000",
         "RANK 1",
         "QUERY score 0 10000",
         "UPDATE u1 ops 0",
         "STATS",
     ])

emit("05_func_delete_and_restore", "functional",
     "Deletes collapse the live set and undo restores identical rows.",
     [
         record("d1", "alpha", 300, 300, 600),
         record("d2", "beta", 300, 90000, 90000),
         record("d3", "gamma", 300, 1200, 2400),
         "RANK 3",
         "DEL d2",
         "QUERY score 0 10000",
         "UNDO",
         "QUERY score 0 10000",
         "DEL d1",
         "DEL d3",
         "STATS",
         "UNDO",
         "STATS",
     ])

emit("06_func_query_ranges", "functional",
     "Range queries by score, n, ops and space including empty windows.",
     [
         record("q1", "a", 100, 100, 200),
         record("q2", "b", 400, 400, 800),
         record("q3", "c", 1600, 1600, 3200),
         record("q4", "d", 6400, 6400, 12800),
         "QUERY n 100 400",
         "QUERY n 401 1599",
         "QUERY ops 0 400",
         "QUERY space 900 100000",
         "QUERY score 9000 10000",
         "QUERY score 5000 8999",
     ])

emit("07_func_rank_ties", "functional",
     "Equal scores resolve by lower ops then ascending identifier.",
     [
         record("t1", "same_a", 100, 100, 100),
         record("t2", "same_b", 100, 100, 100),
         record("t3", "same_c", 100, 100, 100),
         record("t4", "cheap", 100, 50, 50),
         record("t5", "costly", 100, 400, 400),
         record("t6", "mid", 100, 200, 200),
         "RANK 4",
         "RANK 6 ops",
         "RANK 2 n",
     ])

emit("08_func_rank_metrics", "functional",
     "Rank command over each metric with k larger than the population.",
     [
         record("r1", "cold", 10, 10, 20),
         record("r2", "warm", 100, 300, 900),
         record("r3", "hot", 1000, 64000, 32000),
         record("r4", "blazing", 1000, 64000, 1000),
         "RANK 9 space",
         "RANK 3 ops",
         "RANK 2 n",
         "RANK 1 score",
     ])

emit("09_func_undo_chain", "functional",
     "Four consecutive undos replay inverse add, update and delete transitions.",
     [
         record("c1", "one", 200, 200, 400),
         record("c2", "two", 200, 4000, 8000),
         "UPDATE c2 ops 500",
         "UPDATE c1 space 900",
         "DEL c1",
         "STATS",
         "UNDO",
         "UNDO",
         "UNDO",
         "UNDO",
         "STATS",
         "QUERY score 0 10000",
     ])

emit("10_func_stats_aggregates", "functional",
     "Odd and even populations exercise floor means and lower medians.",
     [
         record("g1", "a", 100, 100, 100),
         record("g2", "b", 100, 200, 300),
         record("g3", "c", 100, 300, 600),
         record("g4", "d", 100, 400, 900),
         record("g5", "e", 100, 900, 1500),
         record("g6", "f", 100, 1600, 2400),
         record("g7", "g", 100, 6400, 6400),
         "STATS",
         "DEL g7",
         "STATS",
         "UNDO",
         "STATS",
     ])

emit("11_edge_empty", "boundary", "Empty, whitespace-only and QUIT-only streams.",
     [
         "",
         "   ",
         "\t",
         "QUIT",
     ])

emit("12_edge_thresholds", "boundary",
     "Exact grade cutoffs 8500/7000/5000/2500 and band cutoffs n+8, 4n+16, 64n+64, n*n.",
     [
         record("h1", "grade_a", 400, 1000, 0),
         record("h2", "grade_b", 400, 2000, 0),
         record("h3", "grade_c", 1000, 4000, 6500),
         record("h4", "grade_d", 200, 1300, 1800),
         record("h5", "grade_e", 1000, 3500, 9001),
         record("b1", "band_const", 100, 108, 0),
         record("b2", "band_linear", 100, 109, 0),
         record("b3", "band_nlogn", 100, 417, 0),
         record("b4", "band_quad", 100, 6465, 0),
         record("b5", "band_exp", 100, 10001, 0),
         "RANK 10",
         "STATS",
     ])

emit("13_edge_zero_neg_extremes", "boundary",
     "Zero metrics, maximum metrics, n=1 and negative query bounds.",
     [
         record("z1", "zero_cost", 1000000, 0, 0),
         record("z2", "max_cost", 1, 100000000, 100000000),
         record("z3", "minus_zero", 1, 1, 0),
         "QUERY ops -5 -1",
         "QUERY score -100 0",
         "QUERY n -9 0",
         "RANK 999999",
         "STATS",
     ])

emit("14_edge_single_and_ties", "boundary",
     "Single record plus a fully tied population.",
     [
         record("y1", "solo", 7, 7, 14),
         "STATS",
         "RANK 1",
         record("y2", "tie_a", 50, 50, 50),
         record("y3", "tie_b", 50, 50, 50),
         record("y4", "tie_c", 50, 50, 50),
         "RANK 4",
         "QUERY score 0 10000",
         "DEL y2",
         "RANK 3",
     ])

emit("15_cf_early_exits", "control_flow",
     "Mixed-case commands, blank lines and an early QUIT stop further work.",
     [
         "",
         "add x1 early 80 80 160",
         "  ",
         "Add x2 later 80 900 3000",
         "stats",
         "RANK 2",
         "",
         "quit",
         "DEL x1",
         "STATS",
     ])

emit("16_cf_loop_continue_break", "control_flow",
     "Long alternating loops drive scan, sort and drain paths.",
     [
         record("l1", "lo", 60, 60, 120),
         record("l2", "mid", 60, 600, 1200),
         record("l3", "hi", 60, 30000, 60000),
         "QUERY n 60 60",
         "QUERY ops 61 599",
         "QUERY space 1201 60000",
         "UPDATE l2 ops 900",
         "QUERY ops 900 900",
         "UPDATE l2 ops 60",
         "RANK 2",
         "DEL l1",
         "QUERY score 0 10000",
         "UNDO",
         "RANK 3",
         "STATS",
     ])

emit("17_err_syntax_args", "error_handling",
     "Arity, identifier, field and numeric syntax errors then a clean recovery.",
     [
         "ADD only_three 100 100",
         "ADD",
         "UPDATE u1 ops",
         "DEL",
         "QUERY score 1",
         "RANK",
         "STATS extra",
         "UNDO now",
         "ADD bad*id name 100 100 100",
         "ADD badname this_name_is_far_too_long_for_the_field 100 100 100",
         "ADD ok1 name 12x 100 100",
         "ADD ok2 name 100 -1 100",
         "UPDATE ok1 bogus 5",
         "QUERY bogus 1 2",
         "ADD ok3 good 100 100 100",
         "STATS",
     ])

emit("18_err_domain_recovery", "error_handling",
     "Domain violations and missing identifiers followed by valid recovery commands.",
     [
         record("e1", "first", 10, 10, 20),
         "ADD e2 name 0 100 100",
         "ADD e3 name 1000001 100 100",
         "ADD e4 name 100 -1 100",
         "ADD e5 name 100 100 -5",
         "ADD e1 name 100 100 100",
         "UPDATE missing ops 50",
         "DEL missing",
         "UPDATE e1 n 0",
         "UPDATE e1 n 400",
         "RANK 2",
         "DEL e1",
         "UNDO",
         "QUERY score 0 10000",
         "STATS",
     ])

emit("21_func_growth_bands", "functional",
     "Growth band sweep across doubling input sizes with fixed operation counts.",
     [
         record("n1", "k1", 1, 9, 1),
         record("n2", "k2", 4, 40, 8),
         record("n3", "k3", 32, 300, 64),
         record("n4", "k4", 256, 9000, 512),
         record("n5", "k5", 2048, 90000, 4096),
         record("n6", "k6", 16384, 900000, 32768),
         "RANK 6",
         "QUERY score 7000 8500",
         "STATS",
     ])

emit("22_func_recompute_after_undo", "functional",
     "Scores, bands and aggregates recompute after each inverse transition.",
     [
         record("v1", "base", 800, 800, 1600),
         "UPDATE v1 ops 3200",
         "RANK 1",
         "UPDATE v1 space 20000",
         "STATS",
         "UNDO",
         "STATS",
         "UPDATE v1 n 100",
         "RANK 1",
         "UNDO",
         "UNDO",
         "UNDO",
         "STATS",
     ])

emit("23_edge_id_names", "boundary",
     "Identifier and name length limits, separators and duplicate ids.",
     [
         "ADD abcdefghijklmnop nm 100 100 100",
         "ADD abcdefghijklmnopq nm 100 100 100",
         "ADD under_score-1 x 100 100 100",
         "ADD dup_id a 100 100 100",
         "ADD dup_id b 100 100 100",
         "ADD one_char n 100 100 100",
         "ADD name20 abcdefghijklmnopqrst 100 100 100",
         "ADD name21 abcdefghijklmnopqrstu 100 100 100",
         "QUERY n 100 100",
     ])

emit("24_cf_guard_chains", "control_flow",
     "Chained validation guards short-circuit before state lookup.",
     [
         "UPDATE no_such_field n 12",
         "UPDATE absent ops 12",
         "DEL absent",
         "QUERY n 900 100",
         "RANK 0",
         "RANK -3",
         "RANK 4 bogus",
         record("k1", "guard", 500, 500, 1000),
         "UPDATE k1 ops 2000",
         "UPDATE k1 ops 2000",
         "UNDO",
         "RANK 1",
         "DEL k1",
         "UNDO",
         "STATS",
     ])


def build_stress_scale():
    rng = random.Random(11)
    lines = []
    live = []
    for index in range(90):
        cid = "p%03d" % index
        n = rng.choice([10, 100, 1000, 10000, 500000])
        ops = rng.randrange(0, 100000000)
        space = rng.randrange(0, 50000000)
        lines.append(record(cid, "snip%d" % index, n, ops, space))
        live.append(cid)
    for step in range(520):
        pick = rng.randrange(0, 100)
        if pick < 30 and live:
            cid = rng.choice(live)
            field = rng.choice(["n", "ops", "space"])
            if field == "n":
                value = rng.choice([10, 250, 3000, 90000, 1000000])
            elif field == "ops":
                value = rng.randrange(0, 100000000)
            else:
                value = rng.randrange(0, 50000000)
            lines.append("UPDATE %s %s %d" % (cid, field, value))
        elif pick < 46 and live:
            lines.append("DEL %s" % rng.choice(live))
        elif pick < 60:
            lines.append("UNDO")
        elif pick < 76:
            lines.append("QUERY score %d %d" % (rng.randrange(0, 9000), rng.randrange(9000, 10001)))
        elif pick < 90:
            lines.append("RANK %d" % rng.randrange(1, 30))
        else:
            lines.append("STATS")
    lines.append("STATS")
    return lines


emit("19_stress_scale", "stress",
     "640 mixed commands over 90 records with updates, deletes, undos, queries and ranks.",
     build_stress_scale())


def build_churn():
    rng = random.Random(77)
    lines = []
    active = []
    serial = 0
    for step in range(480):
        pick = rng.randrange(0, 100)
        if pick < 42:
            serial += 1
            cid = "x%04d" % serial
            n = rng.choice([1, 20, 500, 4096, 250000])
            ops = rng.randrange(0, 90000000)
            space = rng.randrange(0, 40000000)
            lines.append(record(cid, "c%d" % serial, n, ops, space))
            active.append(cid)
        elif pick < 58 and active:
            cid = active[rng.randrange(0, len(active))]
            field = rng.choice(["n", "ops", "space"])
            value = rng.randrange(1 if field == "n" else 0, 1000000)
            lines.append("UPDATE %s %s %d" % (cid, field, value))
        elif pick < 72 and active:
            cid = active.pop(rng.randrange(0, len(active)))
            lines.append("DEL %s" % cid)
        elif pick < 86:
            lines.append("UNDO")
        else:
            lines.append("QUERY ops %d %d" % (rng.randrange(0, 5000), rng.randrange(5000, 120000)))
    lines.extend(["RANK 10", "STATS", "QUERY score 8000 10000", "STATS"])
    return lines


emit("20_stress_adversarial_churn", "stress",
     "480 interleaved add/update/delete/undo/query operations with adversarial churn.",
     build_churn())

manifest = {
    "schema_version": "2.0",
    "task_id": "p101_code_efficiency_analyzer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}

(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(CASES))
