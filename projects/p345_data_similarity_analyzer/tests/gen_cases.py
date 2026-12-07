"""Deterministic generator for the 22-case similarity semantic suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")

POOL = [
    "alpha", "beta", "gamma", "delta", "epsilon", "zeta", "eta", "theta",
    "iota", "kappa", "lambda", "mu", "nu", "xi", "omicron", "pi", "rho",
    "sigma", "tau", "upsilon", "phi", "chi", "psi", "omega",
]


def add_case(cases, cid, tag, body, desc):
    """Register one case; bodies are deterministic literal command streams."""
    cases.append({"id": cid, "tag": tag, "body": body, "desc": desc})


def build_smoke(cases):
    add_case(cases, "01_smoke_basic", "smoke", "\n".join([
        "ADD alpha red blue red",
        "ADD beta blue green",
        "GET alpha",
        "GET beta",
        "SIM alpha beta jaccard",
        "SIM alpha beta cosine",
        "SIM alpha beta dice",
        "LIST",
        "STATS",
    ]) + "\n", "basic create, inspect and score two small datasets")
    add_case(cases, "02_smoke_workflow", "smoke", "\n".join([
        "ADD docs apple banana apple",
        "ADD logs banana cherry",
        "MERGE logs docs",
        "GET logs",
        "GET docs",
        "SIM docs logs cosine",
        "SIM docs logs jaccard",
        "NEAR logs 2 dice",
        "UNDO",
        "GET logs",
        "UNDO",
        "GET logs",
        "DEL logs",
        "LIST",
        "STATS",
    ]) + "\n", "merge, rank, double undo and delete in one workflow")


def build_functional(cases):
    add_case(cases, "03_func_add_get", "functional", "\n".join([
        "ADD set_a x y z x",
        "ADD set_b x x",
        "GET set_a",
        "GET set_b",
        "ADD set_a y",
        "GET set_a",
        "ADD set_a z z",
        "GET set_a",
    ]) + "\n", "append semantics and top-token reporting")
    add_case(cases, "04_func_list_order", "functional", "\n".join([
        "ADD zeta 1",
        "ADD Alpha 2",
        "ADD alpha 3",
        "ADD b2 4",
        "ADD _x 5",
        "LIST",
        "DEL Alpha",
        "LIST",
        "GET b2",
        "STATS",
    ]) + "\n", "ASCII id ordering across upper, underscore and lower case")
    add_case(cases, "05_func_merge_growth", "functional", "\n".join([
        "ADD base a b c",
        "ADD extra d e a",
        "MERGE base extra",
        "GET base",
        "GET extra",
        "MERGE extra base",
        "GET extra",
        "SIM base extra jaccard",
        "SIM base extra dice",
        "UNDO",
        "GET extra",
    ]) + "\n", "bidirectional merges, score shifts and rollback")
    add_case(cases, "06_func_jaccard", "functional", "\n".join([
        "ADD j1 a b c d",
        "ADD j2 b c",
        "ADD j3 e f",
        "ADD j4 a b c d e f",
        "SIM j1 j2 jaccard",
        "SIM j1 j3 jaccard",
        "SIM j1 j1 jaccard",
        "SIM j1 j4 jaccard",
        "SIM j2 j3 jaccard",
    ]) + "\n", "subset, disjoint, identical and superset Jaccard scores")
    add_case(cases, "07_func_cosine", "functional", "\n".join([
        "ADD c1 a a a b",
        "ADD c2 a b b",
        "ADD c3 a a a a",
        "ADD c4 b b b b",
        "SIM c1 c2 cosine",
        "SIM c1 c3 cosine",
        "SIM c1 c4 cosine",
        "SIM c3 c3 cosine",
        "SIM c3 c4 cosine",
    ]) + "\n", "term-frequency cosine with duplicate weight vectors")
    add_case(cases, "08_func_dice", "functional", "\n".join([
        "ADD d1 a b c",
        "ADD d2 b c d",
        "ADD d3 a",
        "SIM d1 d2 dice",
        "SIM d1 d3 dice",
        "SIM d2 d3 dice",
        "SIM d3 d3 dice",
    ]) + "\n", "Dice coefficient on overlapping and singleton sets")
    add_case(cases, "09_func_near_ties", "functional", "\n".join([
        "ADD n_a x y",
        "ADD n_b y z",
        "ADD n_c x z",
        "ADD n_d x y z",
        "ADD n_e q",
        "NEAR n_a 3 jaccard",
        "NEAR n_a 5 dice",
        "NEAR n_e 2 cosine",
        "NEAR n_d 64 cosine",
    ]) + "\n", "ranking truncation with deterministic score ties")
    add_case(cases, "10_func_undo_replay", "functional", "\n".join([
        "ADD u1 a b",
        "ADD u2 b c d",
        "ADD u1 d",
        "MERGE u2 u1",
        "GET u1",
        "GET u2",
        "UNDO",
        "GET u2",
        "UNDO",
        "GET u1",
        "DEL u2",
        "UNDO",
        "GET u2",
        "UNDO",
        "UNDO",
        "GET u1",
    ]) + "\n", "undo stack replays add, merge and delete snapshots")
    add_case(cases, "11_func_stats_cross", "functional", "\n".join([
        "ADD s1 p p q",
        "ADD s2 q r",
        "ADD s3",
        "ADD s4 p r s",
        "LIST",
        "STATS",
        "GET s1",
        "GET s3",
        "DEL s2",
        "STATS",
        "UNDO",
        "STATS",
    ]) + "\n", "aggregate statistics after empty dataset and undo")


def build_boundary(cases):
    add_case(cases, "12_edge_empty", "boundary", "\n \n\t\n\n   \n",
             "empty and whitespace-only stdin produces no output")
    add_case(cases, "13_edge_thresholds", "boundary", "\n".join([
        "ADD full " + " ".join("t%d" % i for i in range(1, 21)),
        "ADD full " + " ".join("t%d" % i for i in range(1, 21)),
        "ADD full " + " ".join("t%d" % i for i in range(1, 21)),
        "ADD full t1 t2 t3 t4",
        "ADD full t5",
        "GET full",
        "ADD d01 x",
        "ADD d02 x",
        "ADD d03 x",
        "ADD d04 x",
        "ADD d05 x",
        "ADD d06 x",
        "ADD d07 x",
        "ADD d08 x",
        "ADD d09 x",
        "ADD d10 x",
        "ADD d11 x",
        "ADD d12 x",
        "ADD d13 x",
        "ADD d14 x",
        "ADD d15 x",
        "ADD d16 x",
        "LIST",
        "NEAR full 64 jaccard",
        "NEAR full 65 jaccard",
        "DEL d15",
        "ADD wide " + " ".join("w%d" % i for i in range(1, 22)),
        "ADD wide " + " ".join("w%d" % i for i in range(1, 21)),
        "GET wide",
    ]) + "\n", "exact 64-token, 16-dataset, 20-token-arg and k limits")
    add_case(cases, "14_edge_zero_neg_extremes", "boundary", "\n".join([
        "STATS",
        "LIST",
        "UNDO",
        "NEAR ghost 1 jaccard",
        "SIM ghost ghost jaccard",
        "ADD zero",
        "ADD zero2",
        "SIM zero zero2 cosine",
        "SIM zero zero jaccard",
        "ADD neg -1",
        "ADD bad_id_that_is_way_too_long x",
        "NEAR zero 0 jaccard",
        "NEAR zero -1 jaccard",
        "SIM zero zero 0",
        "GET zero2",
    ]) + "\n", "empty store, empty datasets, zero k and malformed args")
    add_case(cases, "15_edge_single_and_ties", "boundary", "\n".join([
        "ADD solo m m n n n",
        "GET solo",
        "NEAR solo 3 jaccard",
        "STATS",
        "ADD solo n n m",
        "GET solo",
        "ADD tie b a b a",
        "GET tie",
        "LIST",
    ]) + "\n", "single-dataset ranking and lexicographic frequency ties")
    add_case(cases, "16_edge_duplicates", "boundary", "\n".join([
        "ADD u1 a a a b b",
        "ADD u2 a b b b b",
        "GET u1",
        "GET u2",
        "SIM u1 u2 jaccard",
        "SIM u1 u2 cosine",
        "SIM u1 u2 dice",
        "SIM u1 u1 cosine",
        "ADD u3 a a",
        "SIM u3 u1 cosine",
    ]) + "\n", "multiset duplicates split set metrics from cosine")


def build_control(cases):
    add_case(cases, "17_cf_early_exits", "control_flow", "\n".join([
        "BADCMD",
        "ADD a x",
        "ADD a",
        "GET a",
        "quit",
        "QUIT",
        "ADD a y",
        "GET a",
    ]) + "\n", "validation guards then QUIT aborts the remaining stream")
    add_case(cases, "18_cf_loop_skip", "control_flow", "\n".join([
        "ADD l1 a b c",
        "SIM l1 l2 jaccard",
        "MERGE l1 l1",
        "ADD l2 b c d",
        "MERGE l1 l2",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "GET l1",
        "DEL l1",
        "DEL l1",
        "GET l1",
        "LIST",
        "STATS",
        "NEAR l1 2 cosine",
    ]) + "\n", "failed commands are skipped while the loop keeps draining")


def build_errors(cases):
    add_case(cases, "19_err_syntax_args", "error_handling", "\n".join([
        "ADD " + " ".join("v%d" % i for i in range(1, 22)),
        "ADD ok good",
        "DEL",
        "DEL ok extra",
        "GET",
        "GET ok extra",
        "LIST extra",
        "MERGE ok",
        "MERGE ok ok",
        "SIM ok missing jaccard",
        "SIM ok ok",
        "SIM ok ok bogus",
        "SIM ok ok jaccard extra",
        "NEAR ok",
        "NEAR ok abc jaccard",
        "NEAR ok 65 dice",
        "NEAR ok 1 bogus",
        "UNDO extra",
        "STATS extra",
        "GET ok",
    ]) + "\n", "arity and domain errors followed by an intact dataset")
    add_case(cases, "20_err_domain_recovery", "error_handling", "\n".join([
        "ADD r1 " + " ".join("q%d" % i for i in range(1, 21)),
        "ADD r1 " + " ".join("q%d" % i for i in range(1, 21)),
        "ADD r1 " + " ".join("q%d" % i for i in range(1, 21)),
        "ADD r1 q1 q2 q3 q4",
        "ADD r1 q5",
        "GET r1",
        "SIM r1 nowhere dice",
        "MERGE r1 r1",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "GET r1",
        "DEL r1",
        "DEL r1",
        "UNDO",
        "GET r1",
        "STATS",
    ]) + "\n", "capacity and same-id rejection leave state recoverable")


def build_stress(cases):
    rng = random.Random(2026)
    lines = []
    counts = {}
    for index in range(16):
        ds_id = "d%02d" % index
        amount = 6 + (index % 5)
        tokens = [POOL[(index * 5 + step) % len(POOL)] for step in range(amount)]
        lines.append("ADD %s %s" % (ds_id, " ".join(tokens)))
        counts[ds_id] = amount
    for step in range(300):
        left = "d%02d" % rng.randrange(16)
        right = "d%02d" % rng.randrange(16)
        metric = ("jaccard", "cosine", "dice")[step % 3]
        lines.append("SIM %s %s %s" % (left, right, metric))
    for step in range(90):
        ds_id = "d%02d" % rng.randrange(16)
        limit = 1 + rng.randrange(8)
        metric = ("jaccard", "cosine", "dice")[step % 3]
        lines.append("NEAR %s %d %s" % (ds_id, limit, metric))
    for step in range(50):
        ds_id = "d%02d" % (step % 16)
        lines.append("GET %s" % ds_id)
        if step % 10 == 0:
            lines.append("LIST")
            lines.append("STATS")
    for step in range(70):
        ds_id = "d%02d" % rng.randrange(16)
        amount = 1 + rng.randrange(3)
        if counts.get(ds_id, 0) + amount <= 64:
            tokens = [POOL[rng.randrange(len(POOL))] for _ in range(amount)]
            lines.append("ADD %s %s" % (ds_id, " ".join(tokens)))
            counts[ds_id] = counts.get(ds_id, 0) + amount
        else:
            lines.append("UNDO")
    lines.append("LIST")
    lines.append("STATS")
    add_case(cases, "21_stress_scale", "stress", "\n".join(lines) + "\n",
             "16 datasets, 300 scores, 90 rankings and guarded growth")

    rng = random.Random(2026)
    lines = []
    counts = {}
    for step in range(540):
        roll = rng.random()
        ds_id = "c%02d" % rng.randrange(10)
        if roll < 0.34:
            amount = rng.randrange(0, 4)
            if counts.get(ds_id, 0) + amount <= 64:
                tokens = [POOL[rng.randrange(len(POOL))] for _ in range(amount)]
                line = "ADD %s" % ds_id
                if tokens:
                    line = line + " " + " ".join(tokens)
                lines.append(line)
                counts[ds_id] = counts.get(ds_id, 0) + amount
            else:
                lines.append("UNDO")
        elif roll < 0.46:
            lines.append("DEL %s" % ds_id)
            counts.pop(ds_id, None)
        elif roll < 0.58:
            other = "c%02d" % rng.randrange(10)
            lines.append("MERGE %s %s" % (ds_id, other))
        elif roll < 0.76:
            other = "c%02d" % rng.randrange(10)
            metric = ("jaccard", "cosine", "dice")[step % 3]
            lines.append("SIM %s %s %s" % (ds_id, other, metric))
        elif roll < 0.87:
            lines.append("NEAR %s %d dice" % (ds_id, 1 + rng.randrange(5)))
        elif roll < 0.94:
            lines.append("UNDO")
            if counts:
                counts[ds_id] = max(0, counts.get(ds_id, 0) - 2)
        else:
            lines.append("GET %s" % ds_id)
    lines.append("LIST")
    lines.append("STATS")
    add_case(cases, "22_stress_churn", "stress", "\n".join(lines) + "\n",
             "540 interleaved mutations, scores, rankings and undos")


def build_cases():
    cases = []
    build_smoke(cases)
    build_functional(cases)
    build_boundary(cases)
    build_control(cases)
    build_errors(cases)
    build_stress(cases)
    return cases


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = build_cases()
    manifest_cases = []
    for entry in cases:
        in_name = entry["id"] + ".in"
        out_name = entry["id"] + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(entry["body"])
        manifest_cases.append({
            "id": entry["id"],
            "tag": entry["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": entry["desc"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p345_data_similarity_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
