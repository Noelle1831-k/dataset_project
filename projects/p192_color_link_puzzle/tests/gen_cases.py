import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
CASES = []


def add_case(name, tag, description, lines):
    text = "\n".join(lines).strip("\n") + "\n"
    path = os.path.join(CASE_DIR, name + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def stress_scale():
    rng = random.Random(2026)
    lines = ["INIT 8 8"]
    for i in range(600):
        pick = rng.randrange(100)
        if pick < 42:
            lines.append("ADD %d %d %d" % (rng.randint(1, 8), rng.randint(1, 8), rng.randint(1, 6)))
        elif pick < 56:
            lines.append("LINK %d %d %d %d" % (rng.randint(1, 8), rng.randint(1, 8),
                                                rng.randint(1, 8), rng.randint(1, 8)))
        elif pick < 65:
            lines.append("QUERY CELL %d %d" % (rng.randint(1, 8), rng.randint(1, 8)))
        elif pick < 73:
            lines.append("QUERY COLOR %d" % rng.randint(1, 6))
        elif pick < 80:
            lines.append("RANK %d" % rng.randint(1, 6))
        elif pick < 88:
            lines.append("UNDO")
        elif pick < 95:
            lines.append("STATS")
        else:
            lines.append("QUERY FREE")
    lines.append("QUIT")
    return lines


def stress_churn():
    rng = random.Random(4242)
    lines = ["INIT 5 5"]
    for i in range(500):
        if i % 19 == 0:
            size = rng.randint(3, 8)
            lines.append("INIT %d %d" % (size, rng.randint(3, 8)))
        elif i % 13 == 0:
            lines.append("STATS")
        elif i % 11 == 0:
            lines.append("UNDO")
        elif i % 7 == 0:
            lines.append("LINK %d %d %d %d" % (rng.randint(1, 5), rng.randint(1, 5),
                                               rng.randint(1, 5), rng.randint(1, 5)))
        elif i % 3 == 0:
            lines.append("QUERY CELL %d %d" % (rng.randint(1, 5), rng.randint(1, 5)))
        else:
            lines.append("ADD %d %d %d" % (rng.randint(1, 5), rng.randint(1, 5), rng.randint(1, 4)))
    lines.append("RANK 8")
    lines.append("QUIT")
    return lines


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    add_case("01_smoke_basic", "smoke", "Init, add, link, query and stats on a small board", [
        "INIT 5 5", "ADD 1 1 1", "ADD 1 3 1", "LINK 1 1 1 3",
        "QUERY CELL 1 1", "QUERY FREE", "STATS", "QUIT"])
    add_case("02_smoke_workflow", "smoke", "A complete round with ranking and rollback", [
        "INIT 6 6", "ADD 2 2 2", "ADD 2 5 2", "ADD 5 2 2", "ADD 5 5 2",
        "ADD 3 3 4", "LINK 2 2 2 5", "QUERY COLOR 2", "QUERY CELL 2 2",
        "RANK 4", "UNDO", "STATS", "QUIT"])
    add_case("03_func_init_add", "functional", "Placement, occupied errors and board reset", [
        "INIT 4 4", "ADD 1 1 1", "ADD 1 2 2", "ADD 1 3 3", "ADD 1 4 4",
        "ADD 4 1 9", "QUERY CELL 1 2", "QUERY CELL 2 2", "ADD 1 1 2",
        "QUERY CELL 1 1", "INIT 3 3", "QUERY FREE", "QUIT"])
    add_case("04_func_link_paths", "functional", "Shortest paths, blocked endpoints and adjacent links", [
        "INIT 3 3", "ADD 1 1 3", "ADD 1 2 1", "ADD 2 1 1", "ADD 2 2 1",
        "ADD 3 3 3", "ADD 2 3 1", "ADD 3 2 1", "LINK 1 1 3 3",
        "INIT 2 2", "ADD 1 1 4", "ADD 1 2 4", "LINK 1 1 1 2",
        "QUERY CELL 1 1", "STATS", "QUIT"])
    add_case("05_func_undo_replay", "functional", "Repeated undo restores earlier board snapshots", [
        "INIT 4 4", "ADD 1 1 1", "ADD 1 2 1", "LINK 1 1 1 2", "UNDO",
        "STATS", "LINK 1 1 1 2", "UNDO", "UNDO", "UNDO",
        "QUERY CELL 1 1", "QUERY FREE", "QUIT"])
    add_case("06_func_query_filters", "functional", "Cell, color and free-space queries", [
        "INIT 4 4", "ADD 1 1 1", "ADD 1 2 1", "ADD 2 1 2", "ADD 3 3 2",
        "ADD 4 4 9", "QUERY CELL 1 1", "QUERY CELL 1 2", "QUERY CELL 2 2",
        "QUERY COLOR 1", "QUERY COLOR 2", "QUERY COLOR 9", "QUERY COLOR 8",
        "QUERY FREE", "QUIT"])
    add_case("07_func_rank_ties", "functional", "Deterministic ranking with equal-gain ties", [
        "INIT 4 4", "ADD 1 1 1", "ADD 1 3 1", "ADD 3 1 1", "ADD 3 3 1",
        "RANK 6", "LINK 1 1 1 3", "RANK 3", "QUERY FREE", "STATS", "QUIT"])
    add_case("08_func_stats_hist", "functional", "Histogram shares and rollback of statistics", [
        "INIT 4 4", "ADD 1 1 1", "ADD 1 2 1", "ADD 1 3 1", "ADD 2 1 2",
        "ADD 2 2 2", "ADD 3 1 3", "LINK 1 1 1 3", "STATS", "UNDO", "STATS",
        "QUIT"])
    add_case("09_func_cross_state", "functional", "Commands before init and state resets", [
        "QUERY FREE", "ADD 1 1 1", "INIT 2 2", "STATS", "ADD 1 1 1",
        "INIT 10 10", "QUERY FREE", "RANK 3", "STATS", "QUIT"])
    add_case("10_func_batch_links", "functional", "Several links followed by undo and re-ranking", [
        "INIT 6 6", "ADD 1 1 1", "ADD 1 3 1", "ADD 3 1 2", "ADD 3 3 2",
        "ADD 5 1 3", "ADD 5 5 3", "LINK 1 1 1 3", "LINK 3 1 3 3",
        "LINK 5 1 5 5", "UNDO", "STATS", "RANK 4", "QUIT"])
    add_case("11_edge_empty", "boundary", "Blank and whitespace-only input exits cleanly", [
        "", "   ", "\t", "", "QUIT", ""])
    add_case("12_edge_thresholds", "boundary", "Minimum and maximum board dimensions", [
        "INIT 1 1", "ADD 1 1 1", "LINK 1 1 1 1", "ADD 1 1 9", "UNDO",
        "ADD 1 1 9", "INIT 1 10", "ADD 1 1 1", "ADD 1 10 1",
        "LINK 1 1 1 10", "RANK 20", "INIT 10 1", "ADD 1 1 1",
        "ADD 10 1 1", "LINK 1 1 10 1", "INIT 10 10", "RANK 1", "STATS", "QUIT"])
    add_case("13_edge_zero_neg_extremes", "boundary", "Zero, negative and oversized arguments", [
        "INIT 0 3", "INIT -1 5", "INIT 3 0", "INIT 11 1", "INIT 1 11",
        "INIT 1 1", "ADD 0 1 1", "ADD -1 1 1", "ADD 1 0 1",
        "ADD 1 1 0", "ADD 1 1 10", "ADD 1 1 9", "QUERY COLOR 0",
        "QUERY COLOR 10", "RANK 0", "RANK 21", "LINK 0 1 1 1",
        "UNDO", "STATS", "QUIT"])
    add_case("14_edge_single_and_ties", "boundary", "One-cell board and symmetric link choices", [
        "INIT 1 1", "ADD 1 1 5", "LINK 1 1 1 1", "QUERY CELL 1 1",
        "INIT 2 2", "ADD 1 1 1", "ADD 1 2 1", "ADD 2 1 1", "ADD 2 2 1",
        "RANK 4", "LINK 1 1 1 2", "UNDO", "QUERY COLOR 1", "QUIT"])
    add_case("15_cf_early_exits", "control_flow", "Guarded commands before init and early QUIT", [
        "UNDO", "RANK 2", "QUERY COLOR 1", "STATS", "INIT 2 2",
        "ADD 1 1 1", "QUERY CELL 1 1", "QUIT", "ADD 2 2 2"])
    add_case("16_cf_loop_continue_break", "control_flow", "Blocked scans, absent colors and bounded ranks", [
        "INIT 4 4", "ADD 2 2 1", "ADD 2 3 1", "ADD 3 2 2", "ADD 3 3 2",
        "LINK 2 2 2 3", "RANK 5", "QUERY COLOR 9", "ADD 4 4 1",
        "RANK 20", "LINK 2 2 3 2", "STATS", "QUIT"])
    add_case("17_err_syntax_args", "error_handling", "Malformed arity and numeric tokens with recovery", [
        "INIT", "INIT 3", "INIT 3 3 extra", "INIT x 3", "INIT 3 2.5",
        "ADD 1 1", "ADD 1 1 x", "ADD 1 1 1 extra", "LINK 1 1 1",
        "UNDO extra", "QUERY", "QUERY CELL 1", "QUERY COLOR", "QUERY FREE extra",
        "RANK", "RANK x", "FOO", "INIT 3 3", "ADD 2 2 4",
        "QUERY CELL 2 2", "STATS", "QUIT"])
    add_case("18_err_domain_recovery", "error_handling", "Occupied, empty, mismatch, blocked and recovery", [
        "INIT 3 3", "ADD 1 1 1", "ADD 1 2 2", "ADD 2 1 2", "ADD 2 2 1",
        "ADD 3 3 1", "ADD 1 1 2", "LINK 1 1 1 2", "LINK 1 1 3 3",
        "LINK 1 1 3 1", "UNDO", "UNDO", "ADD 3 3 1", "QUERY FREE",
        "RANK 4", "STATS", "QUIT"])
    add_case("19_stress_scale", "stress", "Six hundred deterministic mixed commands", stress_scale())
    add_case("20_stress_adversarial_churn", "stress", "Five hundred interleaved resets, churn and queries", stress_churn())
    add_case("21_func_cross_state", "functional", "Independent resets and query persistence", [
        "INIT 5 5", "ADD 1 1 1", "ADD 1 5 1", "LINK 1 1 1 5",
        "INIT 3 4", "ADD 3 4 9", "QUERY COLOR 9", "UNDO",
        "QUERY CELL 3 4", "INIT 4 3", "ADD 2 2 8", "RANK 2",
        "STATS", "QUIT"])
    add_case("22_func_undo_chain", "functional", "Alternate long links and exact snapshot reversal", [
        "INIT 4 4", "ADD 1 1 2", "ADD 1 4 2", "ADD 4 1 2", "ADD 4 4 2",
        "LINK 1 1 1 4", "UNDO", "LINK 1 1 4 4", "UNDO",
        "LINK 1 4 4 1", "UNDO", "STATS", "RANK 5", "QUIT"])

    manifest = {
        "schema_version": "2.0",
        "task_id": "p192_color_link_puzzle",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    main()
