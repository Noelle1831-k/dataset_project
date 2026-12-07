"""Generate deterministic semantic-preservation cases for the maze engine."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)


def case(name, tag, lines, description):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = CASES / (name + ".in")
    path.write_text(text, encoding="utf-8")
    return {
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def build():
    entries = []

    entries.append(case("01_smoke_basic", "smoke", [
        "INIT A 4 5 P...E .#... ..*.. .....",
        "STATE A",
        "MOVE A R 1",
        "STATE A",
        "MOVE A R 4",
        "STATE A",
        "STATS",
        "QUIT",
    ], "Create, inspect, slide to the exit and print totals."))

    entries.append(case("02_smoke_workflow", "smoke", [
        "INIT L1 3 5 P.*.E ####. .....",
        "MOVE L1 R 2",
        "STATE L1",
        "UNDO L1",
        "MOVE L1 R 4",
        "STATE L1",
        "RANK 5",
        "QUIT",
    ], "Basic star collection, undo and ranking workflow."))

    entries.append(case("03_func_state_transitions", "functional", [
        "INIT T 3 5 P.T.E .#... ...*.",
        "MOVE T R 2",
        "STATE T",
        "MOVE T L 2",
        "MOVE T D 2",
        "STATE T",
        "MOVE T R 2",
        "STATE T",
        "STATS",
        "QUIT",
    ], "Alternating valid moves, trap stop and later star pickup."))

    entries.append(case("04_func_star_collection", "functional", [
        "INIT S 1 5 P***E",
        "MOVE S R 5",
        "STATE S",
        "RANK 1",
        "STATS",
        "QUIT",
    ], "A single slide collects three stars and solves the maze."))

    entries.append(case("05_func_trap_penalty", "functional", [
        "INIT P 1 6 P.T..E",
        "MOVE P R 3",
        "STATE P",
        "UNDO P",
        "STATE P",
        "MOVE P R 5",
        "RANK 2",
        "STATS",
        "QUIT",
    ], "Trap penalty, rollback and a successful retry."))

    entries.append(case("06_func_undo_chain", "functional", [
        "INIT U 3 6 P*...E #..... ......",
        "MOVE U R 2",
        "MOVE U D 2",
        "MOVE U L 1",
        "STATE U",
        "UNDO U",
        "STATE U",
        "UNDO U",
        "STATE U",
        "UNDO U",
        "STATE U",
        "STATS",
        "QUIT",
    ], "Three-level undo replay restores score, grid and counters."))

    entries.append(case("07_func_ranking_ties", "functional", [
        "INIT A 1 2 PE",
        "MOVE A R 1",
        "INIT B 1 3 P.E",
        "MOVE B R 2",
        "INIT C 1 3 P*E",
        "MOVE C R 1",
        "INIT D 1 3 P*E",
        "MOVE D R 2",
        "RANK 10",
        "STATS",
        "DELETE B",
        "RANK 10",
        "QUIT",
    ], "Solved-first ranking, score and ID tie-breaking, deletion."))

    entries.append(case("08_func_stats_aggregate", "functional", [
        "INIT A 1 3 P*E",
        "MOVE A R 2",
        "INIT B 1 4 P.TE",
        "MOVE B R 3",
        "MOVE B R 1",
        "INIT C 1 3 P.E",
        "STATS",
        "RANK 5",
        "QUIT",
    ], "Mixed solved and playing levels feed integer aggregates."))

    entries.append(case("09_func_solve_bonus", "functional", [
        "INIT S 3 4 P..E T... ..*.",
        "MOVE S R 3",
        "STATE S",
        "MOVE S D 1",
        "UNDO S",
        "STATE S",
        "MOVE S D 2",
        "STATE S",
        "STATS",
        "QUIT",
    ], "Completion bonus, solved rejection and undo back to play."))

    entries.append(case("10_func_delete_history", "functional", [
        "INIT D 2 3 P.E ...",
        "MOVE D R 2",
        "UNDO D",
        "DELETE D",
        "STATE D",
        "INIT D 1 2 PE",
        "MOVE D R 1",
        "STATE D",
        "STATS",
        "QUIT",
    ], "Deletion discards history and allows clean recreation."))

    entries.append(case("11_edge_empty", "boundary", [
        "   ",
        "",
        "\t",
        "QUIT",
    ], "Blank and whitespace-only input produces no output."))

    entries.append(case("12_edge_thresholds", "boundary", [
        "INIT Z 1 3 P.E",
        "MOVE Z R 0",
        "MOVE Z R 1",
        "STATE Z",
        "MOVE Z R 99",
        "MOVE Z R 100",
        "RANK 0",
        "RANK 1",
        "RANK 100",
        "RANK 101",
        "QUIT",
    ], "Step and top-K limits are exercised on both sides."))

    entries.append(case("13_edge_zero_neg_extremes", "boundary", [
        "INIT N 1 5 P.T.E",
        "MOVE N R 2",
        "STATE N",
        "STATS",
        "RANK 1",
        "UNDO N",
        "STATE N",
        "QUIT",
    ], "Negative intermediate score and truncating negative average."))

    entries.append(case("14_edge_single_and_ties", "boundary", [
        "INIT A 1 2 PE",
        "MOVE A R 1",
        "INIT B 1 3 P*E",
        "MOVE B R 1",
        "INIT C 1 3 P*E",
        "MOVE C R 1",
        "INIT D 1 4 P*TE",
        "MOVE D R 3",
        "RANK 10",
        "STATS",
        "QUIT",
    ], "Minimum dimensions, equal scores and lexicographic ties."))

    entries.append(case("15_cf_early_exits", "control_flow", [
        "NOPE",
        "MOVE",
        "MOVE G R 1",
        "INIT G 1 2 PE",
        "MOVE G R 1",
        "MOVE G U 5",
        "UNDO G",
        "STATE G",
        "MOVE G R 1",
        "STATE G",
        "QUIT",
    ], "Guard clauses reject bad commands before valid recovery."))

    entries.append(case("16_cf_loop_continue_break", "control_flow", [
        "INIT W 1 8 P***T**E",
        "MOVE W R 8",
        "STATE W",
        "MOVE W R 8",
        "STATE W",
        "INIT V 1 7 P.#...E",
        "MOVE V R 9",
        "STATE V",
        "MOVE V D 1",
        "STATE V",
        "UNDO V",
        "STATE V",
        "QUIT",
    ], "Slide loops stop on traps, exits, walls and boundaries."))

    entries.append(case("17_err_syntax_args", "error_handling", [
        "INIT",
        "INIT bad$id 1 2 PE",
        "INIT E1 1 2 PE",
        "INIT E1 1 2 PE",
        "INIT E2 1 1 P",
        "INIT E3 1 3 P.EX",
        "INIT E4 1 2 PP",
        "INIT E5 1 2 .E",
        "MOVE E1",
        "MOVE E1 X 1",
        "MOVE E1 R 0",
        "MOVE E1 R 100",
        "MOVE GONE R 1",
        "UNDO E1",
        "UNDO E1 extra",
        "STATE",
        "RANK",
        "RANK x",
        "STATS extra",
        "DELETE",
        "DELETE GONE",
        "WHAT",
        "INIT OK 1 2 PE",
        "MOVE OK R 1",
        "STATE OK",
        "QUIT",
    ], "Malformed syntax and invalid domains followed by recovery."))

    entries.append(case("18_err_domain_recovery", "error_handling", [
        "INIT R 3 4 P..E T... ..*.",
        "MOVE R R 9",
        "MOVE R D 1",
        "UNDO R",
        "STATE R",
        "MOVE R D 2",
        "STATE R",
        "MOVE R L 1",
        "STATE R",
        "UNDO R",
        "STATE R",
        "RANK 3",
        "STATS",
        "QUIT",
    ], "Solved and out-of-bounds domains recover through undo."))

    scale = [
        "INIT L%02d 5 5 P..*E .#... ..T.. ..... ....." % i for i in range(20)
    ]
    for i in range(600):
        level = "L%02d" % (i % 20)
        pick = i % 13
        if pick == 0:
            scale.append("RANK 3")
        elif pick == 1:
            scale.append("STATS")
        elif pick == 2:
            scale.append("STATE " + level)
        elif pick == 3:
            scale.append("UNDO " + level)
        else:
            direction = "UDLR"[(i * 7 + pick) % 4]
            steps = 1 + (i % 4)
            scale.append("MOVE %s %s %d" % (level, direction, steps))
    scale.append("QUIT")
    entries.append(case("19_stress_scale", "stress", scale,
                       "620 commands across twenty levels with repeated queries."))

    churn = [
        "INIT C%02d 4 6 P.*..E #..... ..T... T....." % i
        for i in range(12)
    ]
    for i in range(500):
        level = "C%02d" % (i % 12)
        phase = i % 37
        if phase == 0:
            churn.append("DELETE " + level)
        elif phase == 1:
            churn.append("INIT %s 4 6 P.*..E #..... ..T... T....." % level)
        elif phase == 2:
            churn.append("UNDO " + level)
        elif phase == 3:
            churn.append("STATE " + level)
        elif phase == 4:
            churn.append("RANK 5")
        elif phase == 5:
            churn.append("STATS")
        elif phase == 6:
            churn.append("MOVE NOPE R 1")
        else:
            direction = "UDLR"[(i * 5 + phase) % 4]
            churn.append("MOVE %s %s %d" % (level, direction, 1 + i % 5))
    churn.append("STATS")
    churn.append("QUIT")
    entries.append(case("20_stress_adversarial_churn", "stress", churn,
                       "512 alternating create/delete/move/undo/query commands."))

    return entries


def main():
    entries = build()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p342_slide_maze_challenge",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    path = ROOT / "manifest.json"
    path.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(entries), "cases")


if __name__ == "__main__":
    main()
