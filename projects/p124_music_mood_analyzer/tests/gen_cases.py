"""Deterministic case generator for p124_music_mood_analyzer.

Writes tests/cases/*.in plus tests/manifest.json. Outputs are recorded by
`smoke_runner.py --record-oracle` from the Python reference implementation.
"""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")
TASK_ID = "p124_music_mood_analyzer"

CASES = []


def add_case(case_id, tag, lines, description):
    body = "\n".join(lines)
    if len(lines) > 0:
        body = body + "\n"
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    path = os.path.join(CASES_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)


def feats(tempo, energy, valence, acoustic):
    return "%d %d %d %d" % (tempo, energy, valence, acoustic)


def build_smoke():
    add_case("01_smoke_basic", "smoke", [
        "ADD a1 " + feats(120, 90, 80, 10),
        "ADD b2 " + feats(70, 20, 20, 90),
        "ADD c3 " + feats(95, 55, 55, 45),
        "LIST",
        "STAT",
        "QUIT",
    ], "three adds, list ordering and aggregate stats")

    add_case("02_smoke_workflow", "smoke", [
        "ADD a1 " + feats(120, 90, 80, 10),
        "SET a1 " + feats(100, 50, 50, 60),
        "SHOW a1",
        "RANK 1",
        "UNDO",
        "SHOW a1",
        "QUIT",
    ], "add/set/show/rank/undo round trip")


def build_functional():
    add_case("03_func_add_show", "functional", [
        "ADD low " + feats(30, 0, 0, 100),
        "ADD high " + feats(300, 100, 100, 0),
        "ADD mid " + feats(165, 50, 50, 50),
        "SHOW low",
        "SHOW high",
        "SHOW mid",
        "LIST",
        "HELP",
        "QUIT",
    ], "tempo/feature extremes, show projection and help listing")

    add_case("04_func_update_set", "functional", [
        "ADD k1 " + feats(140, 60, 40, 50),
        "SET k1 " + feats(80, 30, 25, 80),
        "SHOW k1",
        "SET k1 " + feats(80, 30, 25, 80),
        "SHOW k1",
        "STAT",
        "QUIT",
    ], "repeated SET is idempotent in state, never in history")

    add_case("05_func_delete_undo", "functional", [
        "ADD d1 " + feats(100, 40, 35, 60),
        "ADD d2 " + feats(120, 80, 70, 20),
        "ADD d3 " + feats(60, 10, 10, 95),
        "DEL d2",
        "LIST",
        "UNDO",
        "LIST",
        "DEL d2",
        "DEL d2",
        "QUIT",
    ], "delete, undo resurrection and repeated delete rejection")

    add_case("06_func_rank_ties", "functional", [
        "ADD k1 " + feats(165, 60, 40, 50),
        "ADD k2 " + feats(165, 60, 40, 50),
        "ADD k3 " + feats(165, 60, 40, 50),
        "ADD big " + feats(300, 100, 100, 0),
        "ADD tiny " + feats(30, 0, 0, 100),
        "RANK 3",
        "RANK 10",
        "RANK 2 calm",
        "QUIT",
    ], "score ties break by ascending id, rank truncation and mood filter")

    add_case("07_func_list_filter", "functional", [
        "ADD e1 " + feats(200, 95, 90, 5),
        "ADD e2 " + feats(180, 85, 70, 15),
        "ADD c1 " + feats(90, 45, 30, 70),
        "ADD m1 " + feats(60, 15, 20, 90),
        "ADD t1 " + feats(40, 5, 5, 95),
        "LIST euphoric",
        "LIST CALM",
        "LIST Melancholic",
        "LIST gentle",
        "QUIT",
    ], "case-insensitive mood filter and empty filter result")

    add_case("08_func_stat_aggregates", "functional", [
        "ADD s1 " + feats(300, 100, 100, 0),
        "ADD s2 " + feats(30, 0, 0, 100),
        "ADD s3 " + feats(120, 45, 30, 70),
        "ADD s4 " + feats(200, 70, 65, 30),
        "ADD s5 " + feats(90, 20, 15, 85),
        "STAT",
        "DEL s1",
        "STAT",
        "QUIT",
    ], "integer floor mean, extrema and mood counters after delete")

    add_case("09_func_undo_chain", "functional", [
        "ADD u1 " + feats(110, 50, 40, 60),
        "ADD u2 " + feats(130, 70, 60, 40),
        "SET u1 " + feats(200, 95, 90, 10),
        "DEL u2",
        "SHOW u1",
        "UNDO",
        "UNDO",
        "UNDO",
        "SHOW u1",
        "SHOW u2",
        "UNDO",
        "QUIT",
    ], "LIFO undo replay of add/set/del snapshots until stack empties")

    add_case("10_func_cross_command", "functional", [
        "ADD x1 " + feats(170, 80, 75, 20),
        "RANK 2",
        "ADD x2 " + feats(70, 25, 30, 80),
        "STAT",
        "SET x1 " + feats(120, 40, 30, 70),
        "LIST",
        "UNDO",
        "STAT",
        "RANK 1",
        "QUIT",
    ], "interleaved mutations, rankings and aggregates share one state")


BOUNDARY_TRACKS = [
    ("b145", 300, 70, 3, 0),
    ("b144", 300, 70, 0, 0),
    ("b105", 300, 30, 23, 0),
    ("b104", 300, 30, 20, 0),
    ("b060", 300, 0, 0, 0),
    ("b059", 30, 49, 1, 100),
]


def build_boundary():
    add_case("11_edge_empty", "boundary", [
        "   ",
        "\t",
        "",
    ], "whitespace-only stdin yields no output and exit 0")

    lines = []
    for name, tempo, energy, valence, acoustic in BOUNDARY_TRACKS:
        lines.append("ADD " + name + " " + feats(tempo, energy, valence, acoustic))
    for name, _, _, _, _ in BOUNDARY_TRACKS:
        lines.append("SHOW " + name)
    lines.append("RANK 6")
    lines.append("STAT")
    add_case("12_edge_thresholds", "boundary", lines + ["QUIT"],
             "exact score boundaries 145/144/105/104/60/59 across mood buckets")

    add_case("13_edge_zero_neg_extremes", "boundary", [
        "ADD z1 " + feats(30, 0, 0, 100),
        "ADD z2 " + feats(300, 100, 100, 0),
        "ADD bad1 " + feats(29, 50, 50, 50),
        "ADD bad2 " + feats(301, 50, 50, 50),
        "ADD bad3 " + feats(120, -1, 50, 50),
        "ADD bad4 " + feats(120, 50, 101, 50),
        "ADD bad5 " + feats(120, 50, 50, 1000),
        "ADD bad6 999999999999999 50 50 50",
        "SHOW z1",
        "SHOW z2",
        "LIST",
        "STAT",
        "QUIT",
    ], "minimum/maximum features plus out-of-domain and oversized integers")

    add_case("14_edge_single_and_ties", "boundary", [
        "ADD solo " + feats(120, 60, 55, 45),
        "LIST",
        "RANK 1",
        "RANK 5",
        "ADD twinA " + feats(120, 60, 55, 45),
        "ADD twinB " + feats(120, 60, 55, 45),
        "RANK 3",
        "RANK 0",
        "QUIT",
    ], "single-track rank clamp, k beyond count and identical-score ties")


def build_control_flow():
    add_case("15_cf_early_exits", "control_flow", [
        "",
        "ADD c1 " + feats(150, 80, 60, 30),
        "   ",
        "QUIT",
        "ADD c2 " + feats(90, 20, 20, 90),
        "STAT",
    ], "blank-line skip and QUIT early exit ignoring later commands")

    add_case("16_cf_loop_continue_break", "control_flow", [
        "ADD a " + feats(300, 100, 100, 0),
        "ADD b " + feats(40, 10, 10, 95),
        "ADD c " + feats(120, 55, 45, 55),
        "LIST tense",
        "LIST mellow",
        "LIST happy",
        "LIST euphoric",
        "RANK 1 mellow",
        "RANK 2 tense",
        "UNDO",
        "UNDO",
        "RANK 4",
        "QUIT",
    ], "filter loops that continue past non-matches and break on truncation")


def build_errors():
    long_id = "x" * 25
    add_case("17_err_syntax_args", "error_handling", [
        "ADD",
        "ADD onlyid",
        "ADD onlyid 120 50 50",
        "ADD six 120 50 50 10 extra",
        "ADD " + long_id + " 120 50 50 10",
        "ADD QUIT 120 50 50 10",
        "DEL",
        "DEL a b",
        "UNDO extra",
        "SHOW",
        "RANK zz",
        "RANK",
        "LIST calm happy",
        "STAT extra",
        "NOPE 1 2",
        "ADD good " + feats(140, 70, 60, 40),
        "SHOW good",
        "QUIT",
    ], "syntax, arity, id and integer failures each followed by recovery")

    add_case("18_err_domain_recovery", "error_handling", [
        "UNDO",
        "ADD r1 " + feats(120, 50, 50, 50),
        "ADD r1 " + feats(60, 20, 20, 90),
        "SET ghost " + feats(120, 50, 50, 50),
        "DEL ghost",
        "SHOW ghost",
        "ADD r2 " + feats(20, 50, 50, 50),
        "SET r1 " + feats(120, 50, 50, 101),
        "LIST nope",
        "RANK 2 nope",
        "SET r1 " + feats(90, 30, 20, 80),
        "SHOW r1",
        "UNDO",
        "SHOW r1",
        "QUIT",
    ], "duplicate/unknown ids, empty history, range and mood errors with recovery")


def build_stress():
    rng = random.Random(2026)
    lines = []
    live = []
    serial = 0
    for step in range(600):
        roll = rng.randrange(100)
        if roll < 44 or len(live) == 0:
            serial += 1
            name = "t%03d" % serial
            lines.append("ADD " + name + " " + feats(
                rng.randint(30, 300), rng.randint(0, 100),
                rng.randint(0, 100), rng.randint(0, 100)))
            live.append(name)
        elif roll < 70:
            name = live[rng.randrange(len(live))]
            lines.append("SET " + name + " " + feats(
                rng.randint(30, 300), rng.randint(0, 100),
                rng.randint(0, 100), rng.randint(0, 100)))
        elif roll < 78:
            index = rng.randrange(len(live))
            lines.append("DEL " + live[index])
            live.pop(index)
        elif roll < 84:
            lines.append("UNDO")
        elif roll < 90:
            lines.append("RANK " + str(rng.randint(1, 8)))
        elif roll < 95:
            lines.append("LIST " + rng.choice(
                ["euphoric", "calm", "tense", "happy", "mellow", "melancholic"]))
        elif roll < 98:
            lines.append("STAT")
        else:
            name = live[rng.randrange(len(live))]
            lines.append("SHOW " + name)
    lines.append("STAT")
    lines.append("QUIT")
    add_case("19_stress_scale", "stress", lines,
             "600 deterministic add/set/del/undo/query commands over a live set")

    rng = random.Random(2027)
    lines = []
    for step in range(260):
        roll = step % 7
        name = "c%d" % (step % 23)
        if roll == 0:
            lines.append("ADD " + name + " " + feats(
                30 + (step * 7) % 271, (step * 13) % 101,
                (step * 29) % 101, (step * 11) % 101))
        elif roll == 1:
            lines.append("SET " + name + " " + feats(
                30 + (step * 17) % 271, (step * 3) % 101,
                (step * 41) % 101, (step * 19) % 101))
        elif roll == 2:
            lines.append("DEL " + name)
        elif roll == 3:
            lines.append("UNDO")
        elif roll == 4:
            lines.append("RANK " + str(1 + step % 9))
        elif roll == 5:
            lines.append("LIST " + ["calm", "tense", "euphoric"][step % 3])
        else:
            lines.append("SHOW " + name)
    lines.append("STAT")
    add_case("20_stress_adversarial_churn", "stress", lines,
             "260 interleaved add/set/del/undo/query churn on colliding ids")


def write_manifest():
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


def main():
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    write_manifest()
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
