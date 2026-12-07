import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(2026)
CASE_ROWS = []


def add_case(case_id, tag, lines, description):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    CASE_ROWS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def functional_cases():
    add_case("03_func_all_moves", "functional", [
        "INIT 3 120", "MOVE 1 1 0", "MOVE 1 2 1", "MOVE 1 3 2",
        "MOVE 2 6 0", "MOVE 3 5 3", "STRAT 1", "QUERY ALL", "STATS",
    ], "Every legal movement width plus strategy and reports.")
    add_case("04_func_wrap_lap", "functional", [
        "INIT 2 100", "MOVE 1 6 0", "MOVE 1 6 0", "MOVE 1 6 0",
        "MOVE 1 6 0", "MOVE 1 6 0", "MOVE 2 4 4", "STRAT 1",
        "QUERY 1", "STATS", "UNDO", "QUERY ALL",
    ], "Lap crossing, cumulative score, and undo after the wrap.")
    add_case("05_func_strategy_codes", "functional", [
        "INIT 3 40", "MOVE 1 1 0", "STRAT 1", "MOVE 2 4 3",
        "STRAT 2", "DROP 3", "STRAT 3", "UNDO", "STRAT 3",
        "QUERY SCORE 0",
    ], "Recommendation branches, missing player, and undo recovery.")
    add_case("06_func_ranking_tiebreak", "functional", [
        "INIT 4 150", "MOVE 4 3 1", "MOVE 2 3 1", "MOVE 1 5 0",
        "MOVE 3 2 0", "QUERY ALL", "QUERY TOP 2", "QUERY TOP 6",
    ], "Ranking by score then ascending player id.")
    add_case("07_func_drop_restore", "functional", [
        "INIT 4 90", "MOVE 1 2 0", "MOVE 2 3 0", "DROP 2",
        "QUERY 2", "QUERY ALL", "UNDO", "QUERY 2", "STATS",
    ], "Delete/read/restore cycle with full history replay.")
    add_case("08_func_undo_chain", "functional", [
        "INIT 2 80", "MOVE 1 3 0", "MOVE 2 2 1", "DROP 1",
        "UNDO", "MOVE 2 1 0", "UNDO", "UNDO", "UNDO", "QUERY ALL",
    ], "Multiple inverses and exhaustion of the history stack.")
    add_case("09_func_stats_median", "functional", [
        "INIT 5 200", "MOVE 1 5 0", "MOVE 2 4 2", "MOVE 3 1 0",
        "MOVE 4 6 1", "MOVE 5 2 0", "DROP 3", "STATS", "UNDO",
        "STATS", "QUERY ALL",
    ], "Aggregate median, energy, and completion counts after deletion.")
    add_case("10_func_filters", "functional", [
        "INIT 4 100", "MOVE 1 6 2", "MOVE 2 3 0", "MOVE 3 1 0",
        "MOVE 4 5 1", "QUERY SCORE 0", "QUERY SCORE 5",
        "QUERY SCORE 100", "QUERY TOP 1", "QUERY TOP 6",
    ], "Score filtering at ordinary thresholds and bounded top-k.")


def boundary_cases():
    add_case("11_edge_empty", "boundary", ["", "   ", "\t", ""],
             "Whitespace and blank lines produce no output.")
    add_case("12_edge_thresholds", "boundary", [
        "INIT 1 10", "MOVE 1 0 0", "MOVE 1 7 0", "MOVE 1 6 11",
        "MOVE 1 1 0", "MOVE 1 5 4", "MOVE 1 6 10", "STRAT 1",
        "QUERY SCORE 0", "INIT 0 10", "INIT 7 10", "INIT 1 9",
        "INIT 1 501", "INIT 6 10", "STATS",
    ], "Exact inclusive limits, range rejects, and legal maxima.")
    add_case("13_edge_zero_negative", "boundary", [
        "INIT 1 500", "MOVE 1 5 0", "MOVE 1 3 0", "QUERY SCORE -10",
        "QUERY SCORE -11", "STATS", "MOVE 1 6 0", "QUERY 1",
        "QUERY SCORE -100", "STATS",
    ], "Negative scores, negative filters, and zero-bounded energy.")
    add_case("14_edge_single_ties", "boundary", [
        "INIT 4 200", "MOVE 1 3 2", "MOVE 2 3 2", "MOVE 3 3 2",
        "MOVE 4 3 2", "QUERY ALL", "QUERY TOP 6", "INIT 1 10",
        "QUERY 1", "STATS", "DROP 1", "QUERY ALL", "STATS", "UNDO",
        "QUERY ALL",
    ], "Single-player empty board, identical-score tie-breaks, and drop-all.")


def control_cases():
    add_case("15_cf_early_exit", "control_flow", [
        "INIT 2 50", "MOVE 1 2 0", "QUIT", "MOVE 2 6 1",
        "STATS", "QUERY ALL",
    ], "QUIT stops the loop before any trailing commands execute.")
    add_case("16_cf_loop_paths", "control_flow", [
        "INIT 3 90", "", "MOVE 1 1 0", "MOVE 2 2 0", "MOVE 3 3 0",
        "MOVE 9 2 0", "MOVE 1 4 0", "MOVE 2 6 1", "MOVE 3 5 0",
        "QUERY TOP 2", "MOVE 1 3 1", "UNDO", "MOVE 2 1 0",
        "QUERY SCORE 0", "STATS", "STRAT 3",
    ], "Alternating branches, blank-line continue, and mixed valid paths.")


def error_cases():
    add_case("17_err_syntax_args", "error_handling", [
        "NOPE", "INIT", "INIT 2", "INIT 2 100 extra", "INIT x 100",
        "INIT 2 1.5", "MOVE 1 x 0", "MOVE 1 1", "MOVE 1 1 0 extra",
        "DROP", "DROP 0", "STRA 1", "QUERY", "QUERY SCORE",
        "QUERY TOP 0", "QUERY 1 extra", "STATS extra", "UNDO extra",
        "INIT 2 100", "MOVE 1 2 0", "STATS",
    ], "Malformed syntax and arguments followed by a valid recovery.")
    add_case("18_err_domain_recovery", "error_handling", [
        "QUERY ALL", "STATS", "STRAT 1", "MOVE 1 1 0", "DROP 1",
        "UNDO", "INIT 2 20", "MOVE 9 1 0", "STRAT 9", "DROP 9",
        "MOVE 1 6 10", "MOVE 1 6 10", "MOVE 1 1 0", "UNDO",
        "QUERY 2", "STATS",
    ], "Pre-init commands, absent ids, energy rejection, and recovery.")


def stress_scale():
    lines = ["INIT 4 250"]
    for index in range(720):
        slot = index % 12
        pid = (index % 4) + 1
        if index % 80 == 0 and index > 0:
            lines.append("INIT 4 250")
        elif slot == 0:
            lines.append("MOVE %d 4 1" % pid)
        elif slot == 1:
            lines.append("MOVE %d 3 2" % pid)
        elif slot == 2:
            lines.append("STRAT %d" % pid)
        elif slot == 3:
            lines.append("QUERY TOP 3")
        elif slot == 4:
            lines.append("MOVE %d 6 0" % pid)
        elif slot == 5:
            lines.append("STATS")
        elif slot == 6:
            lines.append("MOVE %d 2 2" % pid)
        elif slot == 7:
            lines.append("UNDO")
        elif slot == 8:
            lines.append("QUERY SCORE 10")
        elif slot == 9:
            lines.append("MOVE %d 5 1" % pid)
        elif slot == 10:
            lines.append("QUERY ALL")
        else:
            lines.append("STATS")
    lines.append("QUIT")
    add_case("19_stress_scale", "stress", lines,
             "Seven hundred twenty deterministic mixed operations.")


def stress_churn():
    lines = ["INIT 6 120"]
    for index in range(600):
        pid = RNG.randint(1, 6)
        slot = index % 24
        if index % 100 == 0 and index > 0:
            lines.append("INIT 6 120")
        elif slot == 0:
            lines.append("MOVE %d %d %d" % (pid, RNG.randint(1, 6), RNG.randint(0, 3)))
        elif slot == 1:
            lines.append("STRAT %d" % pid)
        elif slot == 2:
            lines.append("DROP %d" % pid)
        elif slot == 3:
            lines.append("QUERY %d" % pid)
        elif slot == 4:
            lines.append("UNDO")
        elif slot == 5:
            lines.append("MOVE %d %d %d" % (pid, RNG.randint(1, 6), RNG.randint(0, 4)))
        elif slot == 6:
            lines.append("QUERY TOP %d" % RNG.randint(1, 6))
        elif slot == 7:
            lines.append("STRAT %d" % pid)
        elif slot == 8:
            lines.append("DROP %d" % pid)
        elif slot == 9:
            lines.append("UNDO")
        elif slot == 10:
            lines.append("MOVE %d %d %d" % (pid, RNG.randint(1, 6), RNG.randint(0, 2)))
        elif slot == 11:
            lines.append("QUERY ALL")
        elif slot == 12:
            lines.append("STATS")
        elif slot == 13:
            lines.append("UNDO")
        elif slot == 14:
            lines.append("MOVE %d %d %d" % (pid, RNG.randint(1, 6), RNG.randint(0, 1)))
        elif slot == 15:
            lines.append("QUERY SCORE %d" % RNG.randint(-10, 30))
        elif slot == 16:
            lines.append("DROP %d" % pid)
        elif slot == 17:
            lines.append("UNDO")
        elif slot == 18:
            lines.append("STRAT %d" % pid)
        elif slot == 19:
            lines.append("MOVE %d 1 0" % pid)
        elif slot == 20:
            lines.append("QUERY TOP 3")
        elif slot == 21:
            lines.append("UNDO")
        elif slot == 22:
            lines.append("STATS")
        else:
            lines.append("MOVE %d %d 0" % (pid, RNG.randint(1, 6)))
    lines.append("QUIT")
    add_case("20_stress_adversarial_churn", "stress", lines,
             "Six hundred interleaved mutations, deletes, inverses, and queries.")


def build_manifest():
    return {
        "schema_version": "2.0",
        "task_id": "p258_board_game_strategy_assistant",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASE_ROWS,
    }


def main():
    add_case("01_smoke_basic", "smoke", [
        "INIT 2 80", "MOVE 1 3 1", "MOVE 2 2 0", "QUERY ALL",
        "STATS", "QUIT",
    ], "Minimal initialization, two moves, and core reports.")
    add_case("02_smoke_workflow", "smoke", [
        "INIT 3 60", "MOVE 1 4 2", "STRAT 2", "DROP 3", "UNDO",
        "QUERY TOP 2", "STATS", "QUIT",
    ], "All command families in one short workflow.")
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_scale()
    stress_churn()
    manifest = build_manifest()
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated", len(CASE_ROWS), "cases")


if __name__ == "__main__":
    main()
