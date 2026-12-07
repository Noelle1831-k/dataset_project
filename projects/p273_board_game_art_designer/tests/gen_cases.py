"""Generate the deterministic semantic-preservation case suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
CASE_DIR.mkdir(parents=True, exist_ok=True)
CASES = []


def add_case(case_id, tag, description, body):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "body": body if body.endswith("\n") else body + "\n",
    })


add_case("01_smoke_basic", "smoke", "Add two assets and inspect query output.",
         "ADD 1 board Tavern 2 45 1\n"
         "ADD 2 card Ember 4 70 2\n"
         "QUERY ALL 0 5\n"
         "STATS\n"
         "QUIT")

add_case("02_smoke_workflow", "smoke", "Update, rank, delete, and undo a small studio.",
         "ADD 5 board Kingdom 3 80 3\n"
         "ADD 6 token Lantern 1 30 0\n"
         "UPDATE 5 4 85 2\n"
         "QUERY board 50 5\n"
         "RANK all 2\n"
         "DELETE 6\n"
         "UNDO 1\n"
         "STATS\n"
         "QUIT")

add_case("03_func_crud_lifecycle", "functional", "Duplicate, update, delete, reuse, and rollback.",
         "ADD 10 token Shield 1 20 0\n"
         "ADD 10 card Duplicate 2 30 1\n"
         "UPDATE 10 7 88 4\n"
         "DELETE 10\n"
         "ADD 10 board Relic 3 55 2\n"
         "UNDO 1\n"
         "QUERY ALL 0 5\n"
         "STATS")

add_case("04_func_undo_batch", "functional", "A batch undo walks through several snapshots.",
         "ADD 1 board A 2 40 1\n"
         "ADD 2 card B 3 55 2\n"
         "ADD 3 token C 5 75 3\n"
         "UPDATE 2 6 60 4\n"
         "DELETE 1\n"
         "QUERY ALL 0 5\n"
         "UNDO 3\n"
         "QUERY ALL 0 5\n"
         "UNDO 2\n"
         "STATS")

add_case("05_func_query_filters", "functional", "Inclusive kind, complexity, and layer filters.",
         "ADD 1 board Zero 1 0 0\n"
         "ADD 2 board Peak 8 100 5\n"
         "ADD 3 card Middle 3 50 2\n"
         "ADD 4 card Deep 7 50 3\n"
         "ADD 5 token Nearly 6 99 5\n"
         "ADD 6 token Sparse 2 0 5\n"
         "QUERY board 50 5\n"
         "QUERY card 50 2\n"
         "QUERY ALL 99 5\n"
         "QUERY token 0 5\n"
         "QUERY all 0 0\n"
         "QUERY ALL 100 5")

add_case("06_func_rank_ties", "functional", "Equal scores fall back to ascending identifiers.",
         "ADD 5 card Alpha 1 50 2\n"
         "ADD 4 board Beta 3 50 0\n"
         "ADD 7 token Gamma 8 50 1\n"
         "ADD 6 board Delta 7 50 3\n"
         "RANK all 4\n"
         "RANK card 1\n"
         "RANK board 2\n"
         "RANK token 10\n"
         "RANK ALL 1")

add_case("07_func_stats_mixed", "functional", "Median and basis-point aggregates after deletion.",
         "ADD 1 board P0 2 0 1\n"
         "ADD 2 card P1 5 10 2\n"
         "ADD 3 token P2 5 25 3\n"
         "ADD 4 board P3 7 50 4\n"
         "ADD 5 card P4 7 75 5\n"
         "ADD 6 token P5 8 100 0\n"
         "STATS\n"
         "DELETE 1\n"
         "UPDATE 6 1 0 5\n"
         "STATS\n"
         "UNDO 2\n"
         "STATS")

add_case("08_func_cross_command", "functional", "Mutations, queries, ranks, and stats share one state.",
         "ADD 10 board Atlas 2 33 1\n"
         "ADD 11 card Bolt 4 66 3\n"
         "UPDATE 10 8 90 5\n"
         "RANK all 2\n"
         "QUERY ALL 34 5\n"
         "DELETE 11\n"
         "QUERY ALL 0 5\n"
         "UNDO 1\n"
         "STATS\n"
         "UNDO 2\n"
         "RANK all 5")

add_case("09_func_all_commands", "functional", "Every command type in one coupled sequence.",
         "ADD 21 board Citadel 4 64 2\n"
         "ADD 22 card Spark 2 21 0\n"
         "UPDATE 22 5 44 3\n"
         "QUERY ALL 0 5\n"
         "RANK all 3\n"
         "DELETE 21\n"
         "UNDO 2\n"
         "ADD 23 token Coin 6 70 4\n"
         "STATS\n"
         "QUERY token 0 5\n"
         "UNDO 1\n"
         "RANK all 1")

add_case("10_func_score_extremes", "functional", "Palette, layer, and complexity all affect scores.",
         "ADD 1 board Low 1 0 0\n"
         "ADD 2 card High 8 100 5\n"
         "ADD 3 token Mid 4 50 2\n"
         "ADD 4 board MidTie 3 50 4\n"
         "RANK all 10\n"
         "QUERY board 0 5\n"
         "UPDATE 1 8 25 5\n"
         "RANK all 3")

add_case("11_edge_empty", "boundary", "Whitespace-only stdin produces no output.",
         "   \n\t\n  \n")

add_case("12_edge_thresholds", "boundary", "Inclusive limits and first invalid neighbours.",
         "ADD 1 board Zero 1 0 0\n"
         "ADD 2 card Edge 8 100 5\n"
         "QUERY ALL 0 5\n"
         "QUERY ALL 100 5\n"
         "QUERY ALL 0 0\n"
         "QUERY ALL 101 5\n"
         "QUERY ALL 0 6\n"
         "UPDATE 1 1 100 5\n"
         "UPDATE 1 1 101 5\n"
         "UPDATE 1 1 100 6\n"
         "UPDATE 1 0 100 5\n"
         "UPDATE 1 9 100 5\n"
         "RANK all 128\n"
         "RANK all 129\n"
         "STATS")

add_case("13_edge_zero_neg_extremes", "boundary", "Zero, negative, maximum, and oversized identifiers.",
         "ADD 1000000 token Max 8 100 5\n"
         "ADD 0 board BadZero 1 1 1\n"
         "ADD -1 board BadNeg 1 1 1\n"
         "ADD 1000001 board TooBig 1 1 1\n"
         "ADD 2 board NegName 0 0 0\n"
         "ADD 3 board HighPalette 9 0 0\n"
         "ADD 4 board NegComplex 1 -1 0\n"
         "ADD 5 board HighComplex 1 101 0\n"
         "ADD 6 board HighLayer 1 0 6\n"
         "QUERY ALL -1 5\n"
         "RANK ALL 0\n"
         "UNDO -2\n"
         "STATS")

add_case("14_edge_single_and_ties", "boundary", "Single-record operations and clamped top-K.",
         "ADD 8 token Only 4 60 2\n"
         "STATS\n"
         "RANK all 10\n"
         "QUERY token 60 2\n"
         "UPDATE 8 4 60 2\n"
         "STATS\n"
         "DELETE 8\n"
         "RANK all 5\n"
         "STATS")

add_case("15_cf_early_exits", "control_flow", "Validation guards return before mutation.",
         "ADD 1 board Tavern 2 45\n"
         "ADD 1 board Tavern 2 45 1\n"
         "ADD 1 board Tavern 2 45 1 9\n"
         "ADD 1 board Tavern 2 45 1\n"
         "UPDATE 99 2 20 0\n"
         "UPDATE 1 2 20 0\n"
         "QUERY\n"
         "QUERY ALL 0\n"
         "QUERY ALL 0 5\n"
         "DELETE\n"
         "DELETE 99\n"
         "DELETE 1\n"
         "UNDO 0\n"
         "UNDO 1\n"
         "STATS extra\n"
         "STATS")

add_case("16_cf_loop_continue_break", "control_flow", "Blank lines continue; QUIT breaks immediately.",
         "\n  \nADD 2 card First 2 10 0\n\n"
         "BOGUS command line\n"
         "ADD 3 token Second 3 20 1\n"
         "   \nQUERY ALL 0 5\n"
         "QUIT trailing input is ignored\n"
         "ADD 4 board Hidden 4 30 2\n"
         "STATS")

add_case("17_cf_alternating_paths", "control_flow", "Alternating invalid and valid branches recover cleanly.",
         "ADD 1 board A 1 10 0\n"
         "ADD 1 board A 1 10 0\n"
         "ADD 2 card B 2 20 1\n"
         "UPDATE 2 2 20 1\n"
         "QUERY ALL 0 1\n"
         "QUERY nope 0 1\n"
         "DELETE 1\n"
         "DELETE 1\n"
         "RANK all 2\n"
         "RANK nope 2\n"
         "UNDO 1\n"
         "UNDO 1\n"
         "STATS")

add_case("18_err_syntax_args", "error_handling", "Wrong arity and unknown commands leave state untouched.",
         "ADD\n"
         "ADD 1 board Short 2 45\n"
         "ADD 1 board Long 2 45 1 extra\n"
         "UPDATE\n"
         "UPDATE 1 2 30\n"
         "DELETE\n"
         "DELETE 1 2\n"
         "UNDO\n"
         "UNDO 1 2\n"
         "QUERY\n"
         "QUERY ALL 0\n"
         "RANK\n"
         "RANK ALL\n"
         "STATS 1\n"
         "HELLO world\n"
         "ADD 1 board Valid 2 45 1\n"
         "STATS")

add_case("19_err_domain_recovery", "error_handling", "Domain violations are followed by recovery writes.",
         "ADD 0 board Zero 1 1 1\n"
         "ADD 1 dragon Tavern 2 45 1\n"
         "ADD 1 board Bad!Name 2 45 1\n"
         "ADD 1 board Tavern 0 45 1\n"
         "ADD 1 board Tavern 9 45 1\n"
         "ADD 1 board Tavern 2 -1 1\n"
         "ADD 1 board Tavern 2 101 1\n"
         "ADD 1 board Tavern 2 45 6\n"
         "ADD 1 board Tavern 2 45 1\n"
         "UPDATE 1 0 45 1\n"
         "UPDATE 1 2 45 6\n"
         "QUERY ALL 101 5\n"
         "QUERY ALL 0 6\n"
         "RANK ALL 0\n"
         "UNDO -1\n"
         "QUERY ALL 0 5\n"
         "STATS")

add_case("20_err_malformed_recovery", "error_handling", "Signed forms and overflow parsing are deterministic.",
         "ADD +7 card Plus 8 100 5\n"
         "ADD 0008 board Zero 01 050 05\n"
         "ADD 999999999999 board Huge 1 1 1\n"
         "ADD -0 board MinusZero 1 1 1\n"
         "UPDATE +7 01 0 0\n"
         "DELETE 0008\n"
         "UNDO +1\n"
         "ADD 9 token Recovered 6 66 4\n"
         "QUERY ALL 0 5\n"
         "STATS")

RNG = random.Random(2026)
KINDS = ("board", "card", "token")


def stress_scale():
    lines = []
    for asset_id in range(1, 41):
        kind = KINDS[asset_id % 3]
        lines.append("ADD %d %s S%d %d %d %d" % (
            asset_id, kind, asset_id, 1 + asset_id % 8,
            asset_id % 101, asset_id % 6))
    for step in range(560):
        op = RNG.randint(0, 8)
        asset_id = RNG.randint(1, 170)
        if op <= 1:
            lines.append("ADD %d %s N%d %d %d %d" % (
                asset_id, KINDS[asset_id % 3], asset_id,
                1 + asset_id % 8, asset_id % 101, asset_id % 6))
        elif op == 2:
            lines.append("UPDATE %d %d %d %d" % (
                asset_id, 1 + step % 8, step % 101, step % 6))
        elif op == 3:
            lines.append("DELETE %d" % asset_id)
        elif op == 4:
            lines.append("UNDO %d" % (1 + step % 5))
        elif op == 5:
            lines.append("QUERY %s %d %d" % (
                KINDS[step % 3], step % 100, step % 6))
        elif op == 6:
            lines.append("RANK all %d" % (1 + step % 20))
        elif op == 7:
            lines.append("STATS")
        else:
            lines.append("QUERY ALL 0 %d" % (step % 6))
    lines.append("QUIT")
    return "\n".join(lines)


def stress_churn():
    lines = []
    for asset_id in range(100, 126):
        lines.append("ADD %d token C%d %d %d %d" % (
            asset_id, asset_id, 2 + asset_id % 7,
            asset_id % 101, asset_id % 6))
    for step in range(540):
        target = 100 + RNG.randint(0, 54)
        phase = step % 9
        if phase == 0:
            lines.append("ADD %d board H%d %d %d %d" % (
                target, step, 1 + step % 8, step % 101, step % 6))
        elif phase == 1:
            lines.append("UPDATE %d %d %d %d" % (
                target, 1 + step % 8, (step * 3) % 101, step % 6))
        elif phase == 2:
            lines.append("QUERY %s %d %d" % (
                KINDS[step % 3], (step * 7) % 100, step % 6))
        elif phase == 3:
            lines.append("DELETE %d" % target)
        elif phase == 4:
            lines.append("UNDO %d" % (1 + step % 6))
        elif phase == 5:
            lines.append("RANK token %d" % (1 + step % 12))
        elif phase == 6:
            lines.append("STATS")
        elif phase == 7:
            lines.append("UPDATE %d %d %d %d" % (
                target, 9 - step % 8, 100 - step % 101, 5 - step % 6))
        else:
            lines.append("QUERY ALL %d %d" % (step % 50, step % 6))
    lines.append("QUIT")
    return "\n".join(lines)


add_case("21_stress_scale", "stress",
         "Six hundred mixed deterministic commands at studio scale.",
         stress_scale())
add_case("22_stress_adversarial_churn", "stress",
         "Interleaved writes, deletes, snapshots, and reads stress rollback.",
         stress_churn())


def write_suite():
    for old in CASE_DIR.glob("*.in"):
        old.unlink()
    manifest_cases = []
    for item in CASES:
        in_name = item["id"] + ".in"
        (CASE_DIR / in_name).write_text(item["body"], encoding="utf-8")
        manifest_cases.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p273_board_game_art_designer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(manifest_cases), "cases")


if __name__ == "__main__":
    write_suite()
