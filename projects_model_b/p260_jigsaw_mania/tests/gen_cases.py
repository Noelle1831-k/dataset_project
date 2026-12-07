"""Generate deterministic Jigsaw Mania conformance cases and manifest."""
import json
import random
from pathlib import Path

SEED = 7777
ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
MANIFEST = ROOT / "manifest.json"


def case_lines(case_id):
    """Build the command stream for each named semantic case."""
    if case_id == "01_smoke_basic":
        return ["REGISTER sky 1 9", "UPDATE sky placed=4 moves=8",
                "FILTER status=active", "LEADERBOARD", "EXIT"]
    if case_id == "02_smoke_workflow":
        return ["REGISTER forest 2 12", "UPDATE forest placed=12 moves=20 elapsed=30",
                "FILTER", "LEADERBOARD top=3", "", "EXIT"]
    if case_id == "03_func_register_update":
        return ["REGISTER alpha 1 16", "REGISTER beta 3 25",
                "UPDATE alpha placed=4 moves=5 elapsed=6",
                "UPDATE alpha placed=12 moves=19 elapsed=20 hints=1",
                "UPDATE beta placed=25 moves=40 elapsed=55 hints=2",
                "FILTER difficulty=1", "FILTER status=complete", "EXIT"]
    if case_id == "04_func_filter_ranges":
        return ["REGISTER p1 1 4", "REGISTER p2 2 12", "REGISTER p3 5 80",
                "REGISTER p4 5 1000", "FILTER min_pieces=12 max_pieces=80",
                "FILTER difficulty=5 min_pieces=13", "FILTER status=active",
                "FILTER difficulty=1 max_pieces=4", "EXIT"]
    if case_id == "05_func_leaderboard_ranking":
        return ["REGISTER fast 2 10", "REGISTER slow 2 10", "REGISTER tiny 1 4",
                "UPDATE fast placed=10 moves=4 elapsed=5 hints=0",
                "UPDATE slow placed=10 moves=40 elapsed=50 hints=2",
                "UPDATE tiny placed=4 moves=1 elapsed=1",
                "LEADERBOARD", "LEADERBOARD top=2", "FILTER status=complete", "EXIT"]
    if case_id == "06_func_remove_status":
        return ["REGISTER keep 1 8", "REGISTER drop 2 9", "REGISTER done 3 10",
                "UPDATE done placed=10 moves=3 elapsed=4",
                "REMOVE drop", "FILTER", "LEADERBOARD",
                "REMOVE drop", "FILTER status=active", "EXIT"]
    if case_id == "07_func_rollback_chain":
        return ["REGISTER a 1 8", "REGISTER b 2 9", "UPDATE a placed=4 moves=2",
                "REMOVE b", "ROLLBACK 1", "FILTER",
                "ROLLBACK 2", "FILTER", "LEADERBOARD", "EXIT"]
    if case_id == "08_func_multikey_ties":
        return ["REGISTER zeta 1 10", "REGISTER alpha 1 10", "REGISTER omega 1 10",
                "UPDATE zeta placed=10 moves=10 elapsed=10",
                "UPDATE alpha placed=10 moves=10 elapsed=10",
                "UPDATE omega placed=10 moves=2 elapsed=22",
                "LEADERBOARD top=10", "EXIT"]
    if case_id == "09_func_progress_monotonic":
        return ["REGISTER mono 4 20", "UPDATE mono placed=5 moves=7",
                "UPDATE mono placed=10 moves=14 elapsed=9",
                "UPDATE mono placed=10 moves=15 elapsed=9",
                "FILTER id_bad=1", "FILTER difficulty=4 max_pieces=20", "EXIT"]
    if case_id == "10_func_completion_threshold":
        return ["REGISTER four 1 4", "UPDATE four placed=3 moves=2 elapsed=2",
                "FILTER status=active", "UPDATE four placed=4 moves=3 elapsed=2",
                "FILTER status=complete", "LEADERBOARD", "EXIT"]
    if case_id == "11_edge_empty":
        return ["", "   ", "FILTER", "LEADERBOARD", "   ", "EXIT"]
    if case_id == "12_edge_thresholds":
        return ["REGISTER low 1 4", "REGISTER high 5 1000",
                "UPDATE low placed=3 moves=0 elapsed=0",
                "UPDATE low placed=4 moves=0 elapsed=0",
                "UPDATE high placed=1000 moves=100 elapsed=100 hints=0",
                "FILTER difficulty=1", "FILTER difficulty=5 max_pieces=1000",
                "LEADERBOARD top=1", "LEADERBOARD top=100", "EXIT"]
    if case_id == "13_edge_zero_neg_extremes":
        return ["REGISTER zero 1 4", "UPDATE zero placed=0 moves=0 elapsed=0 hints=0",
                "UPDATE zero placed=4 moves=0 elapsed=0",
                "REGISTER huge 5 1000", "UPDATE huge placed=0 moves=1000000000 elapsed=1000000000",
                "UPDATE huge placed=-1", "UPDATE huge elapsed=-4",
                "FILTER difficulty=0", "FILTER", "LEADERBOARD top=0", "EXIT"]
    if case_id == "14_edge_single_and_ties":
        return ["REGISTER solo 1 4", "UPDATE solo placed=4 moves=3 elapsed=3",
                "FILTER max_pieces=4", "LEADERBOARD top=1",
                "REGISTER tie 1 4", "UPDATE tie placed=4 moves=3 elapsed=3",
                "LEADERBOARD top=2", "EXIT"]
    if case_id == "15_cf_early_exits":
        return ["REGISTER before 1 6", "", "UPDATE before placed=2", "EXIT now",
                "UPDATE before placed=6", "EXIT", "UPDATE before placed=6"]
    if case_id == "16_cf_loop_continue_break":
        return ["", "REGISTER loop 2 8", "FILTER status=active", "",
                "UPDATE loop placed=3", "FILTER status=complete", "BOGUS x",
                "UPDATE loop placed=5 moves=9", "REMOVE loop", "", "ROLLBACK 1",
                "LEADERBOARD", "QUIT"]
    if case_id == "17_err_syntax_args":
        return ["REGISTER", "REGISTER only 1", "REGISTER x 1 4 extra",
                "UPDATE x", "UPDATE x placed=1 broken", "FILTER difficulty",
                "LEADERBOARD top=1 extra", "EXIT fast", "WAT", "", "FILTER", "EXIT"]
    if case_id == "18_err_domain_recovery":
        return ["REGISTER dup 2 8", "REGISTER dup 3 9", "UPDATE missing placed=1",
                "REMOVE missing", "ROLLBACK 1", "ROLLBACK 0",
                "REGISTER ok 3 12", "UPDATE ok placed=13",
                "UPDATE ok placed=12 moves=7 elapsed=8 hints=1",
                "UPDATE ok moves=6", "FILTER", "ROLLBACK 1", "FILTER", "LEADERBOARD", "EXIT"]
    if case_id == "19_stress_scale":
        return stress_scale()
    if case_id == "20_stress_adversarial_churn":
        return stress_churn()
    raise KeyError(case_id)


def stress_scale():
    """Generate a 500-plus command deterministic scale workload."""
    rng = random.Random(SEED)
    lines = []
    boards = []
    for index in range(90):
        board_id = "scale%03d" % index
        pieces = rng.randint(8, 120)
        difficulty = rng.randint(1, 5)
        boards.append({"id": board_id, "pieces": pieces, "placed": 0,
                       "moves": 0, "elapsed": 0, "hints": 0})
        lines.append("REGISTER %s %d %d" % (board_id, difficulty, pieces))
    for board in boards:
        for turn in range(1, 5):
            placed = board["pieces"] * turn // 4
            board["moves"] += rng.randint(2, 30)
            board["elapsed"] += rng.randint(1, 40)
            if turn == 3:
                board["hints"] += 1
            board["placed"] = placed
            lines.append("UPDATE %s placed=%d moves=%d elapsed=%d hints=%d" %
                         (board["id"], placed, board["moves"],
                          board["elapsed"], board["hints"]))
    for _ in range(60):
        choice = rng.randint(0, 3)
        if choice == 0:
            lines.append("FILTER difficulty=%d" % rng.randint(1, 5))
        elif choice == 1:
            lines.append("FILTER status=%s" % ("active", "complete")[rng.randint(0, 1)])
        elif choice == 2:
            low = rng.randint(4, 60)
            lines.append("FILTER min_pieces=%d max_pieces=%d" % (low, low + 40))
        else:
            lines.append("LEADERBOARD top=%d" % rng.randint(1, 30))
    for board in boards[:30]:
        lines.append("REMOVE %s" % board["id"])
    for _ in range(30):
        lines.append("ROLLBACK 1")
    for board in boards[30:60]:
        lines.append("UPDATE %s moves=%d" % (board["id"], board["moves"] + 5))
    lines.append("EXIT")
    return lines


def stress_churn():
    """Generate interleaved create, update, remove, rollback and query cycles."""
    rng = random.Random(SEED)
    lines = []
    live = []
    for index in range(70):
        board_id = "churn%03d" % index
        pieces = rng.randint(4, 60)
        live.append({"id": board_id, "pieces": pieces, "placed": 0,
                     "moves": 0, "elapsed": 0, "hints": 0})
        lines.append("REGISTER %s %d %d" % (board_id, rng.randint(1, 5), pieces))
        if index % 3 == 0:
            lines.append("FILTER difficulty=%d" % rng.randint(1, 5))
        if index % 7 == 0:
            lines.append("LEADERBOARD top=5")
    for board in live:
        for turn in range(1, 5):
            board["placed"] = board["pieces"] * turn // 4
            board["moves"] += rng.randint(1, 12)
            board["elapsed"] += rng.randint(0, 15)
            if turn == 2:
                board["hints"] += 1
            lines.append("UPDATE %s placed=%d moves=%d elapsed=%d hints=%d" %
                         (board["id"], board["placed"], board["moves"],
                          board["elapsed"], board["hints"]))
        if board["id"].endswith(("0", "4", "8")):
            lines.append("REMOVE %s" % board["id"])
        if board["id"].endswith(("2", "6")):
            lines.append("ROLLBACK 1")
    for step in range(80):
        lines.append("FILTER difficulty=%d" % rng.randint(1, 5))
        if step % 4 == 0:
            lines.append("LEADERBOARD top=%d" % rng.randint(1, 20))
            lines.append("ROLLBACK 1")
        if step % 5 == 0:
            lines.append("REMOVE churn%03d" % (step % 70))
    lines.append("EXIT")
    return lines


CASES = [
    ("01_smoke_basic", "smoke", "Basic registration, progress and one query."),
    ("02_smoke_workflow", "smoke", "End-to-end register, complete, filter and rank."),
    ("03_func_register_update", "functional", "Multiple boards and staged updates."),
    ("04_func_filter_ranges", "functional", "All filter dimensions and empty subsets."),
    ("05_func_leaderboard_ranking", "functional", "Score ordering and top-k truncation."),
    ("06_func_remove_status", "functional", "Removal affects queries and duplicate removal fails."),
    ("07_func_rollback_chain", "functional", "One- and two-step rollback across commands."),
    ("08_func_multikey_ties", "functional", "Tie-breaking by elapsed and identifier."),
    ("09_func_progress_monotonic", "functional", "Monotone updates and unknown filter key."),
    ("10_func_completion_threshold", "functional", "Exact completion boundary at pieces."),
    ("11_edge_empty", "boundary", "Blank input plus empty filter and leaderboard."),
    ("12_edge_thresholds", "boundary", "Difficulty, pieces and top-k bounds."),
    ("13_edge_zero_neg_extremes", "boundary", "Zero counters, huge values and negatives."),
    ("14_edge_single_and_ties", "boundary", "Single board and equal-score tie."),
    ("15_cf_early_exits", "control_flow", "EXIT validation and early termination."),
    ("16_cf_loop_continue_break", "control_flow", "Blank skipping, recovery and QUIT break."),
    ("17_err_syntax_args", "error_handling", "Malformed arity and syntax followed by recovery."),
    ("18_err_domain_recovery", "error_handling", "Duplicate, missing, range errors then valid state."),
    ("19_stress_scale", "stress", "Five-hundred-plus command scale workload."),
    ("20_stress_adversarial_churn", "stress", "Interleaved churn, queries and rollback cycles."),
]


def main():
    """Write .in files and a schema-2 manifest for the oracle recorder."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest = {"schema_version": "2.0", "task_id": "p260_jigsaw_mania",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case_id, tag, description in CASES:
        lines = case_lines(case_id)
        path = CASES_DIR / (case_id + ".in")
        path.write_text("\n".join(lines) + "\n", encoding="utf-8")
        manifest["cases"].append({
            "id": case_id, "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": description,
        })
    MANIFEST.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
