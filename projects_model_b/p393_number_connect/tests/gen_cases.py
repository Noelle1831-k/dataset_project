"""Deterministic case generator for p393_number_connect (seed 7777)."""
import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
SEED = 7777
TASK = "p393_number_connect"

CASES = []


def add_case(cid, tag, desc, lines):
    """Register one case and append its terminating newline."""
    text = "\n".join(lines)
    if not text.endswith("\n"):
        text += "\n"
    CASES.append({"id": cid, "tag": tag, "description": desc, "text": text})


def chain(lines, tid, num, coords):
    """Emit ADD lines for a chain, returning its tile ids."""
    ids = []
    for step, (x, y) in enumerate(coords):
        tid += 1
        ids.append(tid)
        lines.append("ADD {} {} {} {}".format(tid, num + step, x, y))
    return tid, ids


def emit_stress():
    """Scale case: roughly 600 deterministic commands."""
    rng = random.Random(SEED)
    lines = ["INIT 400"]
    tid = 0
    for idx in range(60):
        base = 1 + (idx * 7) % 180
        coords = [(rng.randint(-20, 20), rng.randint(-20, 20)) for _ in range(4)]
        tid, ids = chain(lines, tid, base, coords)
        for pos in range(3):
            lines.append("LINK {} {}".format(ids[pos], ids[pos + 1]))
        if idx % 10 == 9:
            lines.extend(["STATS", "RANK 5", "FILTER {} {} 3".format(base, base + 3),
                          "INSPECT {}".format(ids[1])])
    for idx in range(60):
        tid += 1
        lines.append("ADD {} {} {} {}".format(tid, 1 + idx % 40, rng.randint(-9, 9), rng.randint(-9, 9)))
    while len(lines) < 600:
        lines.append("FILTER 1 300 2")
    return lines


def emit_churn():
    """Adversarial create/link/undo/re-link churn cycle."""
    lines = ["INIT 300"]
    rng = random.Random(SEED)
    tid = 0
    for cycle in range(90):
        tid += 1
        first = tid
        num = 1 + cycle % 30
        lines.append("ADD {} {} {} {}".format(first, num, cycle % 17 - 8, cycle % 23 - 11))
        tid += 1
        second = tid
        lines.append("ADD {} {} {} {}".format(second, num + 1, rng.randint(-5, 5), rng.randint(-5, 5)))
        lines.append("LINK {} {}".format(first, second))
        lines.append("UNDO 1")
        lines.append("LINK {} {}".format(first, second))
        lines.append("UNDO 2")
        lines.append("LINK {} {}".format(first, second))
        if cycle % 5 == 0:
            lines.append("RANK 3")
        if cycle % 7 == 0:
            lines.append("STATS")
        if cycle % 11 == 0:
            lines.append("FILTER 1 999 2")
    lines.extend(["UNDO 4", "STATS", "EXIT"])
    return lines


def main():
    """Build every case input and the manifest."""
    add_case("01_smoke_basic", "smoke", "tiny board, one chain, every read command",
             ["INIT 8", "ADD 1 1 0 0", "ADD 2 2 1 0", "ADD 3 3 2 0",
              "LINK 1 2", "LINK 2 3", "STATS", "INSPECT 2", "RANK 2",
              "FILTER 1 5 3", "EXIT"])
    add_case("02_smoke_workflow", "smoke", "two chains, undo tail, inspect and quit",
             ["INIT 12", "ADD 10 5 -2 1", "ADD 11 6 -1 1", "ADD 12 7 0 1",
              "LINK 10 11", "LINK 11 12", "ADD 20 9 5 -3", "ADD 21 10 5 -2",
              "LINK 20 21", "RANK 4", "UNDO 1", "STATS", "INSPECT 21", "QUIT"])
    add_case("03_func_add_link", "functional", "duplicate, chain mismatch, used, self, state guards",
             ["INIT 5", "ADD 1 1 0 0", "ADD 1 1 0 0", "ADD 2 3 1 0", "LINK 1 2",
              "ADD 3 2 1 0", "LINK 1 3", "LINK 3 9", "LINK 3 3", "ADD 4 3 2 0",
              "LINK 4 2", "LINK 1 2", "ADD 5 3 3 0", "LINK 3 5", "ADD 6 2 4 0",
              "LINK 1 6", "STATS", "EXIT"])
    add_case("04_func_chain_scores", "functional", "gap arithmetic, zero-score pair, long chain",
             ["INIT 20", "ADD 1 1 0 0", "ADD 2 2 10 10", "ADD 3 3 10 11",
              "ADD 4 4 -5 11", "LINK 1 2", "LINK 2 3", "LINK 3 4",
              "ADD 5 1 -500 500", "ADD 6 2 500 -500", "LINK 5 6",
              "ADD 7 9 0 0", "ADD 8 10 0 0", "LINK 7 8", "STATS", "RANK 3", "EXIT"])
    add_case("05_func_undo_replay", "functional", "multi-frame undo, over-undo, empty undo",
             ["INIT 10", "ADD 1 1 0 0", "ADD 2 2 0 0", "LINK 1 2", "UNDO 3",
              "STATS", "ADD 1 4 0 0", "ADD 2 5 0 0", "LINK 1 2", "UNDO 1",
              "STATS", "UNDO 9", "INSPECT 1", "EXIT"])
    add_case("06_func_filter_window", "functional", "window inclusivity and min length sweeps",
             ["INIT 30", "ADD 1 3 0 0", "ADD 2 4 0 0", "ADD 3 5 -4 0", "ADD 4 6 -4 0",
              "ADD 5 7 -4 0", "LINK 1 2", "LINK 3 4", "LINK 4 5",
              "ADD 10 3 6 6", "ADD 11 4 6 6", "LINK 10 11",
              "FILTER 3 3 2", "FILTER 3 5 2", "FILTER 4 7 3", "FILTER 1 999 1",
              "FILTER 7 3 1", "EXIT"])
    add_case("07_func_rank_ties", "functional", "score ties broken by head id and length",
             ["INIT 40", "ADD 1 1 0 0", "ADD 2 2 0 0", "LINK 1 2",
              "ADD 3 5 0 0", "ADD 4 6 0 0", "LINK 3 4",
              "ADD 5 9 0 0", "ADD 6 10 0 0", "LINK 5 6",
              "ADD 7 5 0 0", "ADD 8 6 0 0", "ADD 9 7 0 0", "LINK 7 8", "LINK 8 9",
              "RANK 1", "RANK 2", "RANK 4", "RANK 5", "EXIT"])
    add_case("08_func_stats_rollup", "functional", "odd/even length mean median p90 rollup",
             ["INIT 40", "ADD 1 1 0 0", "ADD 2 2 0 0", "LINK 1 2",
              "ADD 3 3 0 0", "ADD 4 4 0 0", "ADD 5 5 0 0", "LINK 3 4", "LINK 4 5",
              "ADD 6 7 0 0", "ADD 7 8 0 0", "ADD 8 9 0 0", "ADD 9 10 0 0",
              "ADD 10 11 0 0", "LINK 6 7", "LINK 7 8", "LINK 8 9", "LINK 9 10",
              "ADD 11 20 0 0", "ADD 12 21 0 0", "ADD 13 22 0 0", "ADD 14 23 100 0",
              "ADD 15 24 100 0", "ADD 16 25 200 0", "LINK 11 12", "LINK 12 13",
              "LINK 13 14", "LINK 14 15", "LINK 15 16", "STATS", "EXIT"])
    add_case("09_func_inspect_membership", "functional", "inspect free, head, middle, tail and absent tiles",
             ["INIT 20", "ADD 1 1 0 0", "ADD 2 2 1 0", "ADD 3 3 2 0",
              "ADD 4 4 3 0", "LINK 1 2", "LINK 2 3", "LINK 3 4",
              "INSPECT 5", "INSPECT 1", "INSPECT 2", "INSPECT 4", "STATS", "EXIT"])
    add_case("10_func_cross_state", "functional", "init clears journal, undo frees ids for reuse",
             ["INIT 10", "ADD 4 8 0 0", "ADD 5 9 0 0", "LINK 4 5",
              "UNDO 1", "INSPECT 5", "ADD 6 9 1 1", "LINK 4 6",
              "UNDO 3", "ADD 4 2 0 0", "ADD 7 3 0 0", "LINK 4 7",
              "INIT 6", "STATS", "UNDO 1", "ADD 1 1 0 0", "FILTER 1 9 1", "EXIT"])
    add_case("11_edge_empty", "boundary", "empty board reads and undo",
             ["INIT 16", "STATS", "RANK 1", "FILTER 1 999 1", "UNDO 1",
              "INSPECT 5", "UNDO 64", "STATS", "EXIT"])
    add_case("12_edge_thresholds", "boundary", "capacity one, numeric bounds, 64 vs 65 sweeps",
             ["INIT 1", "ADD 1 1 -500 500", "ADD 2 999 500 -500", "ADD 3 0 0 0",
              "ADD 4 1000 0 0", "ADD 5 1 501 0", "ADD 6 1 -501 0",
              "ADD 7 2 0 0", "UNDO 64", "UNDO 65", "ADD 8 2 0 0",
              "ADD 9 3 0 0", "LINK 8 9", "RANK 64", "RANK 65",
              "FILTER 1 999 64", "FILTER 1 999 65", "FILTER 999 1 1", "EXIT"])
    add_case("13_edge_zero_neg_extremes", "boundary", "negative coords, 998->999 chain, zero score pair",
             ["INIT 32", "ADD 1 998 -500 -500", "ADD 2 999 500 500", "LINK 1 2",
              "ADD 3 1 -500 500", "ADD 4 2 500 -500", "LINK 3 4",
              "ADD 5 1 -500 -500", "ADD 6 2 -500 -500", "LINK 5 6",
              "ADD 7 40 -1 -1", "ADD 8 41 0 -1", "LINK 7 8",
              "STATS", "RANK 3", "INSPECT 2", "EXIT"])
    add_case("14_edge_single_and_ties", "boundary", "lonely tiles ignored, equal-score tie order",
             ["INIT 30", "ADD 1 1 0 0", "ADD 2 2 0 0", "ADD 3 1 0 0",
              "ADD 4 2 0 0", "ADD 5 9 0 0", "ADD 6 10 0 0", "ADD 7 9 0 0",
              "ADD 8 10 0 0", "ADD 9 8 0 0", "LINK 1 2", "LINK 3 4", "LINK 5 6",
              "LINK 7 8", "RANK 1", "RANK 2", "RANK 3", "STATS", "EXIT"])
    add_case("15_cf_early_exits", "control_flow", "EXIT short-circuits trailing garbage",
             ["INIT 6", "ADD 1 1 0 0", "RANK 1", "EXIT", "ADD 2 2 0 0",
              "LINK 1 2", "STATS", "NONSENSE 1 2 3"])
    add_case("16_cf_loop_continue_break", "control_flow", "blank lines, tabs, lowercase, guard clauses",
             ["INIT 12", "", "add 1 1 0 0", "   ", "\tADD 2 2 0 0",
              "LINK 1 2", "filter 1 999 2", "", "FILTER 9 3 1",
              "stats", "inspect 2", "UNDO 1", "STATS", "EXIT"])
    add_case("17_err_syntax_args", "error_handling", "arity, type and token errors followed by recovery",
             ["INIT", "INIT 5 6", "ADD 1 2 3", "ADD a 1 0 0", "ADD 1 x 0 0",
              "LINK 1", "LINK 1 2 3", "UNDO", "UNDO x", "FILTER 1 2",
              "RANK", "RANK x", "INSPECT", "INSPECT x", "STATS 1",
              "BOGUS 1 2", "INIT 5", "ADD 1 1 0 0", "STATS", "EXIT"])
    add_case("18_err_domain_recovery", "error_handling", "dup, full, noent, chain, used, self, state recovery",
             ["INIT 3", "ADD 1 1 0 0", "ADD 1 1 0 0", "ADD 2 2 0 0",
              "ADD 3 3 0 0", "ADD 4 4 0 0", "LINK 1 2", "LINK 9 8",
              "LINK 1 1", "ADD 5 3 0 0", "LINK 2 5", "LINK 5 1",
              "ADD 6 2 0 0", "LINK 1 6", "LINK 3 6", "STATS",
              "INSPECT 9", "UNDO 1", "STATS", "EXIT"])
    add_case("19_stress_scale", "stress", "600 command scale run with periodic queries", emit_stress())
    add_case("20_stress_adversarial_churn", "stress", "interleaved create/link/undo churn cycles", emit_churn())
    add_case("21_edge_capacity", "boundary", "full board, undo frees slot, refill and duplicate checks",
             ["INIT 3", "ADD 1 1 0 0", "ADD 2 2 0 0", "ADD 3 3 0 0",
              "ADD 4 4 0 0", "UNDO 1", "ADD 5 4 0 0", "ADD 1 1 0 0",
              "LINK 1 2", "LINK 2 5", "STATS", "EXIT"])
    add_case("22_func_cross_state", "functional", "journal depth interacting with filters and reinit",
             ["INIT 20", "ADD 1 1 0 0", "ADD 2 2 1 0", "ADD 3 3 2 0",
              "LINK 1 2", "ADD 4 4 3 0", "LINK 2 3", "LINK 3 4",
              "UNDO 2", "ADD 9 4 2 0", "LINK 2 9", "ADD 10 5 2 0",
              "LINK 9 10", "FILTER 1 9 3", "RANK 2", "UNDO 4",
              "FILTER 1 9 1", "INIT 50", "ADD 1 6 0 0", "ADD 2 7 0 0",
              "LINK 1 2", "STATS", "EXIT"])

    cases_dir = os.path.join(BASE, "cases")
    os.makedirs(cases_dir, exist_ok=True)
    manifest = {"schema_version": "2.0", "task_id": TASK,
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for item in CASES:
        stem = item["id"]
        with open(os.path.join(cases_dir, stem + ".in"), "w", encoding="utf-8") as handle:
            handle.write(item["text"])
        manifest["cases"].append({
            "id": stem,
            "tag": item["tag"],
            "in_file": "cases/" + stem + ".in",
            "out_file": "cases/" + stem + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated {} cases".format(len(CASES)))


if __name__ == "__main__":
    main()
