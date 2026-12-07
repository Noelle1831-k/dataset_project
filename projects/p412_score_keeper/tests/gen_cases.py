"""Deterministic semantic-preservation case generator for Score Keeper."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(2026)
ENTRIES = []


def emit(case_id, tag, lines, description):
    text = ""
    if len(lines) > 0:
        text = "\n".join(lines) + "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    ENTRIES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def stress_scale():
    lines = ["INIT hawks bears 100000"]
    tick = 0
    for step in range(600):
        tick += RNG.randint(1, 40)
        team = "hawks" if step % 3 != 2 else "bears"
        points = RNG.choice([0, 1, 2, 3, 5, 7, 10, 100, 250, 1000])
        lines.append("SCORE %s %d %d" % (team, points, tick))
        if step % 10 == 9:
            lines.append("QUERY TOTAL")
        if step % 25 == 24:
            lines.append("STATS")
        if step % 40 == 39:
            lines.append("RANK 2")
        if step % 60 == 59:
            lines.append("STATE")
        if step % 100 == 99:
            lines.append("UNDO 3")
    lines.append("QUERY LAST")
    lines.append("STATS")
    return lines


def churn():
    lines = ["INIT Comets Meteors 500"]
    tick = 0
    for step in range(180):
        tick += RNG.randint(1, 9)
        choice = RNG.randint(0, 9)
        team = "comets" if RNG.randint(0, 1) == 0 else "meteors"
        if choice <= 5:
            lines.append("SCORE %s %d %d" % (team, RNG.randint(0, 60), tick))
        elif choice == 6:
            lines.append("UNDO %d" % RNG.randint(1, 4))
        elif choice == 7:
            lines.append("QUERY SCORE %s" % team)
        elif choice == 8:
            low = RNG.randint(0, tick)
            lines.append("QUERY RANGE %d %d" % (low, low + RNG.randint(0, 30)))
        else:
            lines.append("QUERY LAST")
        if step % 17 == 16:
            lines.append("STATS")
        if step % 23 == 22:
            lines.append("RANK")
    lines.append("STATE")
    lines.append("UNDO 1000")
    lines.append("STATE")
    lines.append("STATS")
    return lines


def main():
    os.makedirs(CASES, exist_ok=True)

    emit("01_smoke_basic", "smoke", [
        "INIT tigers lions 60",
        "SCORE tigers 2 5",
        "QUERY SCORE tigers",
        "QUERY TOTAL",
        "STATE",
    ], "init, one score, two queries and state")

    emit("02_smoke_workflow", "smoke", [
        "INIT eagles sharks 120",
        "TEAM AWAY dolphins",
        "SCORE eagles 3 10",
        "SCORE dolphins 7 25",
        "SCORE eagles 2 40",
        "QUERY TOTAL",
        "RANK",
        "STATS",
        "QUERY LAST",
    ], "full happy path with rename, three events, rank and stats")

    emit("03_func_init_team", "functional", [
        "INIT Raptors Nuggets 400",
        "TEAM HOME Volcanoes",
        "TEAM away Icebergs",
        "QUERY SCORE volcanoes",
        "QUERY SCORE ICEBERGS",
        "STATE",
    ], "case-insensitive team rename and score lookup")

    emit("04_func_score_flow", "functional", [
        "INIT alpha beta 90",
        "SCORE alpha 4 2",
        "SCORE beta 6 3",
        "SCORE alpha 1 7",
        "SCORE beta 2 9",
        "SCORE alpha 9 14",
        "QUERY SCORE alpha",
        "QUERY SCORE beta",
        "QUERY TOTAL",
        "QUERY LAST",
    ], "alternating scoring accumulates both totals")

    emit("05_func_undo", "functional", [
        "INIT red blue 50",
        "SCORE red 5 1",
        "SCORE blue 3 2",
        "SCORE red 2 3",
        "UNDO 3",
        "QUERY TOTAL",
        "UNDO",
        "UNDO 1000",
        "UNDO",
        "STATE",
        "STATS",
    ], "undo drains the log then keeps reporting zeros")

    emit("06_func_query_variants", "functional", [
        "INIT north south 80",
        "SCORE north 5 4",
        "SCORE south 2 6",
        "SCORE north 1 11",
        "SCORE south 8 13",
        "QUERY RANGE 5 12",
        "QUERY RANGE 0 100",
        "QUERY RANGE 14 20",
        "QUERY LAST",
        "QUERY TOTAL",
    ], "range scans include and exclude boundary ticks")

    emit("07_func_rank_ties", "functional", [
        "INIT zulu alpha 30",
        "SCORE zulu 3 1",
        "SCORE alpha 3 2",
        "RANK 1",
        "RANK 2",
        "SCORE alpha 0 3",
        "RANK 1",
        "RANK 64",
        "RANK 0",
    ], "tie on score and events falls back to name order")

    emit("08_func_stats_buckets", "functional", [
        "INIT cats dogs 70",
        "SCORE cats 3 2",
        "SCORE dogs 3 4",
        "SCORE cats 0 6",
        "SCORE dogs 7 9",
        "SCORE cats 7 12",
        "STATS",
        "SCORE dogs 1 15",
        "STATS",
    ], "mean, lower median, max and ascending buckets")

    emit("09_func_state_clock", "functional", [
        "INIT homex awayx 33",
        "SCORE homex 1 5",
        "SCORE awayx 1 6",
        "STATE",
        "SCORE homex 1 30",
        "STATE",
        "UNDO 2",
        "STATE",
    ], "clock reports last surviving tick after undo")

    emit("10_func_cross_state", "functional", [
        "INIT wave stone 25",
        "SCORE wave 4 1",
        "SCORE stone 4 1",
        "SCORE wave 4 1",
        "RANK 1",
        "QUERY TOTAL",
        "UNDO 1",
        "QUERY TOTAL",
        "RANK 2",
        "STATS",
        "STATE",
    ], "cross-command agreement after partial rollback")

    emit("11_edge_empty", "boundary", ["", "   ", "\t", ""], "blank and whitespace-only lines")

    emit("12_edge_thresholds", "boundary", [
        "INIT edge edge2 100000",
        "SCORE edge 0 0",
        "SCORE edge 1000 100000",
        "SCORE edge 1001 100001",
        "SCORE edge 5 100001",
        "UNDO 1000",
        "UNDO 1001",
        "UNDO 0",
        "RANK 1",
        "RANK 64",
        "RANK 65",
        "QUERY RANGE 0 100000",
        "QUERY RANGE 100001 100001",
        "QUERY RANGE 5 4",
    ], "exact bounds accepted, one past bounds rejected")

    emit("13_edge_zero_neg_extremes", "boundary", [
        "INIT nnnnnnnnnnnnnnnn bbbbbbbbbbbbbbbb 7",
        "SCORE nnnnnnnnnnnnnnnn 0 0",
        "SCORE nnnnnnnnnnnnnnnn -1 1",
        "SCORE nnnnnnnnnnnnnnnn +5 2",
        "SCORE nnnnnnnnnnnnnnnn 5 -1",
        "QUERY TOTAL",
        "QUERY RANGE 0 0",
        "SCORE bbbbbbbbbbbbbbbb 1000 7",
        "QUERY TOTAL",
        "STATS",
    ], "zero points, negative rejects, signed plus token and 16-char names")

    emit("14_edge_single_and_ties", "boundary", [
        "INIT zeta alpha 10",
        "SCORE zeta 0 1",
        "QUERY LAST",
        "QUERY TOTAL",
        "RANK 1",
        "STATS",
        "SCORE alpha 0 2",
        "RANK 2",
        "QUERY RANGE 1 2",
        "STATE",
    ], "zero-score single events and name tie-breaks")

    emit("15_cf_early_exits", "control_flow", [
        "STATE",
        "SCORE nope 1 1",
        "QUERY TOTAL",
        "INIT a b 10",
        "INIT c d 10",
        "SCORE a 1 0",
        "SCORE a 1 0",
        "SCORE a 1 1",
        "TEAM HOME b",
        "TEAM AWAY a",
        "QUERY TOTAL",
    ], "guard clauses reject before mutating, then recover")

    emit("16_cf_loop_continue_break", "control_flow", [
        "INIT loop sw 20",
        "SCORE loop 5 2",
        "SCORE sw 5 4",
        "SCORE loop 6 7",
        "SCORE sw 6 9",
        "QUERY RANGE 4 4",
        "QUERY RANGE 5 6",
        "QUERY RANGE 2 9",
        "QUERY RANGE 10 20",
        "QUERY RANGE 3 3",
        "QUERY RANGE 7 7",
        "UNDO 2",
        "QUERY RANGE 0 20",
        "QUERY LAST",
    ], "sparse range windows exercise skip/continue logic")

    emit("17_err_syntax_args", "error_handling", [
        "BOGUS",
        "INIT",
        "INIT onlyone",
        "INIT a b",
        "INIT a b c",
        "INIT a a 10",
        "INIT a b 0",
        "INIT q w 12",
        "score q 1 x",
        "score q x 1",
        "score q 1 1 extra",
        "QUERY",
        "QUERY BOGUS",
        "QUERY SCORE",
        "QUERY LAST extra",
        "QUERY RANGE 1",
        "RANK 2 extra",
        "STATS extra",
        "STATE extra",
        "TEAM",
        "TEAM SIDE x",
        "quit",
        "STATE",
    ], "syntax, arity and unknown verb errors then recovery")

    emit("18_err_domain_recovery", "error_handling", [
        "INIT falcons ravens 40",
        "SCORE ghosts 3 5",
        "SCORE falcons 3 5",
        "SCORE falcons 3 4",
        "SCORE falcons 3 5",
        "SCORE ravens -2 6",
        "SCORE ravens 1001 6",
        "SCORE ravens 2 41",
        "UNDO 0",
        "UNDO 1001",
        "QUERY SCORE phantoms",
        "QUERY RANGE -1 10",
        "QUERY RANGE 9 8",
        "SCORE ravens 2 6",
        "QUERY TOTAL",
        "UNDO 1",
        "STATE",
        "RANK 1",
    ], "domain errors leave state intact and valid commands still apply")

    emit("19_stress_scale", "stress", stress_scale(), "600+ deterministic scoring, query and rollback commands")

    emit("20_stress_adversarial_churn", "stress", churn(), "180 churn steps mixing score, undo and queries")

    manifest = {
        "schema_version": "2.0",
        "task_id": "p412_score_keeper",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    main()
