"""Deterministic generator for the Tactical Warfare semantic suite (22 cases)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")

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
        "_lines": lines,
    })


def stress_scale():
    rng = random.Random(2026)
    lines = ["INIT 24 24 64"]
    ids = []
    for i in range(40):
        uid = "s%02d" % i
        ids.append(uid)
        side = i % 2
        kind = i % 3
        lines.append("RECRUIT %s %d %d %d %d %d %d %d" % (
            uid, side, kind, i % 24, i // 24, 50 + (i * 13) % 400,
            (i * 7) % 40, 1 + i % 6))
    counter = 0
    for _ in range(600):
        roll = rng.random()
        uid = ids[rng.randrange(len(ids))]
        if roll < 0.26:
            lines.append("MOVE %s %d %d" % (uid, rng.randrange(24), rng.randrange(24)))
        elif roll < 0.46:
            lines.append("ACT %s %s" % (uid, ids[rng.randrange(len(ids))]))
        elif roll < 0.58:
            lines.append("QUERY %s %s %d %d %d %d" % (
                rng.choice(["*", "0", "1"]), rng.choice(["*", "0", "1", "2"]),
                rng.randrange(20), rng.randrange(20),
                rng.randrange(20), rng.randrange(20)))
        elif roll < 0.68:
            lines.append("RANK %d" % rng.randrange(0, 12))
        elif roll < 0.76:
            lines.append("STATS")
        elif roll < 0.86:
            lines.append("UNDO")
        elif roll < 0.94:
            counter += 1
            lines.append("RECRUIT r%03d %d %d %d %d %d %d %d" % (
                counter, rng.randrange(2), rng.randrange(3),
                rng.randrange(24), rng.randrange(24),
                rng.randrange(1, 200), rng.randrange(0, 40), rng.randrange(0, 6)))
        elif roll < 0.98:
            lines.append("MOVE ghost%d 1 1" % counter)
        else:
            lines.append("TICK 3")
    lines.append("QUIT")
    return lines


def stress_churn():
    rng = random.Random(2026)
    lines = ["INIT 10 10 12"]
    live = []
    for i in range(8):
        uid = "c%d" % i
        live.append(uid)
        lines.append("RECRUIT %s %d %d %d %d %d %d %d" % (
            uid, i % 2, i % 3, i % 10, i // 10, 20 + i * 7,
            i % 12, i % 5))
    counter = 0
    for step in range(420):
        roll = rng.random()
        if roll < 0.22 or not live:
            counter += 1
            uid = "n%d" % counter
            live.append(uid)
            lines.append("RECRUIT %s %d %d %d %d %d %d %d" % (
                uid, rng.randrange(2), rng.randrange(3),
                rng.randrange(10), rng.randrange(10),
                rng.randrange(1, 80), rng.randrange(0, 20), rng.randrange(0, 5)))
        elif roll < 0.40:
            uid = live[rng.randrange(len(live))]
            lines.append("MOVE %s %d %d" % (uid, rng.randrange(10), rng.randrange(10)))
        elif roll < 0.58:
            lines.append("ACT %s %s" % (live[rng.randrange(len(live))],
                                        live[rng.randrange(len(live))]))
        elif roll < 0.70:
            lines.append("UNDO")
        elif roll < 0.80:
            lines.append("QUERY * * %d %d %d %d" % (
                rng.randrange(8), rng.randrange(8),
                rng.randrange(8), rng.randrange(8)))
        elif roll < 0.88:
            lines.append("RANK %d" % rng.randrange(0, 8))
        elif roll < 0.94:
            lines.append("STATS")
        else:
            lines.append("ACT %s missing%d" % (
                live[rng.randrange(len(live))], step % 7))
    lines.append("QUIT")
    return lines


emit("01_smoke_basic", "smoke", "INIT, two recruits, wildcard query, stats",
     ["INIT 8 8 8",
      "RECRUIT a1 0 0 1 1 100 20 3",
      "RECRUIT e1 1 1 6 6 90 18 2",
      "QUERY * * 0 0 7 7",
      "STATS",
      "QUERY 0 * 1 1 3 3",
      "QUIT"])

emit("02_smoke_workflow", "smoke", "move, attack, rank, undo and stats cycle",
     ["INIT 8 8 8",
      "RECRUIT hero 0 0 0 0 120 25 3",
      "RECRUIT raider 1 1 2 2 80 15 2",
      "MOVE hero 1 1",
      "ACT hero raider",
      "MOVE raider 1 2",
      "ACT hero raider",
      "RANK 3",
      "UNDO",
      "STATS",
      "QUIT"])

emit("03_func_recruit_query", "functional", "roster creation and filtered range scans",
     ["INIT 10 10 10",
      "RECRUIT alpha 0 0 2 2 150 30 4",
      "RECRUIT bravo 1 1 5 5 90 12 3",
      "RECRUIT charlie 0 2 8 1 60 44 1",
      "RECRUIT delta 1 0 3 7 200 10 2",
      "QUERY * * 2 2 5 5",
      "QUERY 0 0 0 0 9 9",
      "QUERY 1 * 0 0 9 9",
      "QUERY * 2 0 0 9 9",
      "STATS",
      "QUIT"])

emit("04_func_move_limits", "functional", "movement budget, occupancy and bounds",
     ["INIT 10 10 10",
      "RECRUIT m1 0 0 4 4 100 2 2",
      "RECRUIT m2 1 0 6 4 100 20 2",
      "MOVE m1 5 5",
      "MOVE m1 8 8",
      "MOVE m1 6 4",
      "MOVE m1 4 6",
      "MOVE m1 10 4",
      "MOVE ghost 1 1",
      "MOVE m1 -1 0",
      "QUERY * * 0 0 9 9",
      "QUIT"])

emit("05_func_act_kinds", "functional", "infantry, cavalry, artillery reach and damage",
     ["INIT 12 12 10",
      "RECRUIT inf 0 0 2 2 100 20 2",
      "RECRUIT cav 0 1 2 3 100 30 2",
      "RECRUIT art 0 2 4 2 100 25 2",
      "RECRUIT foe 1 0 3 2 500 20 2",
      "RECRUIT weak 1 0 2 1 5 0 0",
      "ACT inf foe",
      "ACT cav foe",
      "ACT art foe",
      "ACT inf weak",
      "STATS",
      "UNDO",
      "STATS",
      "QUIT"])

emit("06_func_undo_chain", "functional", "deep undo replay then exhausted history",
     ["INIT 10 10 10",
      "RECRUIT u1 0 0 3 3 120 20 2",
      "RECRUIT u2 1 0 4 4 100 15 2",
      "ACT u1 u2",
      "MOVE u2 5 3",
      "UNDO",
      "UNDO",
      "UNDO",
      "UNDO",
      "STATS",
      "QUIT"])

emit("07_func_rank_ties", "functional", "score ordering with lexicographic tie break",
     ["INIT 10 10 10",
      "RECRUIT r1 0 0 1 1 50 10 2",
      "RECRUIT r2 1 0 2 2 50 10 2",
      "RECRUIT zz 0 1 3 3 50 10 2",
      "RECRUIT aa 1 2 4 4 50 10 2",
      "RECRUIT top 0 2 5 5 300 40 5",
      "RANK 5",
      "RANK 2",
      "RANK 0",
      "QUIT"])

emit("08_func_stats_aggregate", "functional", "integer aggregate averages and histograms",
     ["INIT 6 6 6",
      "RECRUIT x1 0 0 0 0 7 3 1",
      "RECRUIT x2 0 2 1 1 8 5 2",
      "RECRUIT y1 1 1 2 2 9 4 3",
      "RECRUIT y2 1 0 3 3 100 0 0",
      "STATS",
      "ACT x2 y1",
      "STATS",
      "ACT x2 y1",
      "STATS",
      "QUIT"])

emit("09_func_cross_state", "functional", "kills seen consistently by query, rank and stats",
     ["INIT 8 8 8",
      "RECRUIT a 0 0 0 0 60 12 2",
      "RECRUIT b 0 1 1 0 55 10 2",
      "RECRUIT c 1 0 1 1 40 9 1",
      "RECRUIT d 1 2 2 2 30 7 1",
      "ACT a c",
      "ACT b c",
      "ACT a d",
      "QUERY * * 0 0 7 7",
      "RANK 10",
      "STATS",
      "UNDO",
      "QUERY * * 0 0 7 7",
      "STATS",
      "QUIT"])

emit("10_func_query_wildcards", "functional", "wildcard filters and swapped box corners",
     ["INIT 12 12 12",
      "RECRUIT k0 0 0 1 1 44 6 2",
      "RECRUIT k1 0 1 1 9 55 7 3",
      "RECRUIT k2 0 2 9 1 66 8 4",
      "RECRUIT k3 1 0 9 9 77 9 1",
      "RECRUIT k4 1 1 5 5 88 10 2",
      "RECRUIT k5 1 2 2 2 99 11 3",
      "QUERY * * 9 9 1 1",
      "QUERY 1 1 0 0 11 11",
      "QUERY * 0 0 0 11 2",
      "QUERY 0 2 0 0 0 0",
      "QUERY * * 12 0 12 0",
      "QUIT"])

emit("11_edge_empty", "boundary", "empty stdin produces no output", [])

emit("12_edge_thresholds", "boundary", "exact inclusive limits and off-by-one rejections",
     ["INIT 200 200 64",
      "RECRUIT t1 0 0 0 0 1000 200 9",
      "RECRUIT t2 1 0 1 1 1 0 0",
      "MOVE t1 199 199",
      "RECRUIT bad 0 0 200 0 10 1 1",
      "RECRUIT bad2 0 1 2 2 1001 1 1",
      "RECRUIT bad3 0 1 3 3 10 201 1",
      "RECRUIT bad4 0 1 4 4 10 1 10",
      "RECRUIT bad5 0 1 5 5 0 1 1",
      "ACT t1 t2",
      "STATS",
      "RANK 1000",
      "RANK 1001",
      "INIT 0 5 4",
      "INIT 5 5 0",
      "INIT 5 5 65",
      "QUIT"])

emit("13_edge_zero_neg_extremes", "boundary", "zero damage, negative tokens, restore on undo",
     ["INIT 5 5 4",
      "RECRUIT z0 0 0 0 0 1 0 0",
      "RECRUIT z1 1 0 1 0 1 0 0",
      "MOVE z0 -1 0",
      "RECRUIT neg 0 1 2 2 5 -1 2",
      "RECRUIT negx 0 1 -2 2 5 1 2",
      "ACT z0 z1",
      "UNDO",
      "ACT z1 z0",
      "STATS",
      "QUIT"])

emit("14_edge_single_and_ties", "boundary", "single-unit roster and equal-score ordering",
     ["INIT 3 3 4",
      "RECRUIT solo 0 0 0 0 10 2 1",
      "RANK 1",
      "RANK 0",
      "RANK 1000",
      "STATS",
      "RECRUIT e1 1 0 1 1 10 2 1",
      "RECRUIT e2 0 0 2 2 10 2 1",
      "RECRUIT e3 1 0 0 2 10 2 1",
      "RANK 10",
      "QUERY * * 0 0 2 2",
      "UNDO",
      "RANK 10",
      "QUIT"])

emit("15_cf_early_exits", "control_flow", "pre-init guards, unknown command, QUIT break",
     ["STATS",
      "RECRUIT ghost 0 0 0 0 10 1 1",
      "NOPE 1 2",
      "INIT 5 5 5",
      "QUERY * * 0 0 4 4",
      "QUIT",
      "RECRUIT after 0 0 0 0 10 1 1",
      "ACT after after",
      "STATS"])

emit("16_cf_loop_continue_break", "control_flow", "filtered scans, attack chain, undo drain",
     ["INIT 20 20 20",
      "RECRUIT g00 0 0 0 0 50 8 2",
      "RECRUIT g01 1 0 1 0 50 8 2",
      "RECRUIT g02 0 1 2 0 50 8 2",
      "RECRUIT g03 1 1 3 0 50 8 2",
      "RECRUIT g04 0 2 4 0 50 8 2",
      "RECRUIT g05 1 2 5 0 50 8 2",
      "RECRUIT g06 0 0 6 0 50 8 2",
      "RECRUIT g07 1 0 7 0 50 8 2",
      "QUERY 0 * 0 0 6 0",
      "ACT g00 g01",
      "ACT g02 g03",
      "ACT g04 g05",
      "ACT g06 g07",
      "QUERY * * 0 0 20 0",
      "UNDO",
      "UNDO",
      "UNDO",
      "UNDO",
      "UNDO",
      "STATS",
      "QUERY 0 2 0 0 19 19",
      "RANK 0",
      "QUIT"])

emit("17_err_syntax_args", "error_handling", "arity, type, identifier and enum diagnostics",
     ["INIT 5 5 4",
      "RECRUIT",
      "RECRUIT u 0 0 0 0 10 1",
      "RECRUIT u!bad 0 0 0 0 10 1 1",
      "RECRUIT ok 2 0 0 0 10 1 1",
      "RECRUIT ok2 0 3 0 0 10 1 1",
      "MOVE ok 1",
      "MOVE ok x 1",
      "ACT ok",
      "QUERY 0 0 1 1 1",
      "QUERY 5 0 0 0 1 1",
      "QUERY 0 3 0 0 1 1",
      "QUERY 0 0 -1 0 1 1",
      "RANK -1",
      "RANK abc",
      "FOO BAR",
      "STATS extra",
      "UNDO extra",
      "QUIT"])

emit("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery",
     ["INIT 6 6 4",
      "RECRUIT a 0 0 0 0 40 10 2",
      "RECRUIT a 0 0 1 0 40 10 2",
      "RECRUIT b 1 0 1 1 30 8 1",
      "RECRUIT c 0 0 2 2 30 8 1",
      "RECRUIT d 1 0 3 3 30 8 1",
      "RECRUIT e 0 0 4 4 30 8 1",
      "RECRUIT f 1 0 5 5 30 8 1",
      "MOVE nobody 1 1",
      "ACT a b",
      "ACT a c",
      "ACT e f",
      "MOVE a 0 1",
      "MOVE c 2 2",
      "ACT a b",
      "UNDO",
      "RANK 4",
      "STATS",
      "QUERY * * 0 0 5 5",
      "QUIT"])

emit("19_stress_scale", "stress", "620 deterministic mixed commands on a 24x24 field",
     stress_scale())

emit("20_stress_adversarial_churn", "stress", "capacity pressure with interleaved churn and undo",
     stress_churn())

emit("21_func_terrain_matrix", "functional", "terrain bonus branches 2, 1 and 0",
     ["INIT 5 5 8",
      "RECRUIT a00 0 0 0 0 100 10 1",
      "RECRUIT t00 1 0 1 0 100 0 0",
      "RECRUIT a01 0 0 0 1 100 10 1",
      "RECRUIT t01 1 0 1 1 100 0 0",
      "RECRUIT a12 0 0 1 2 100 10 1",
      "RECRUIT t12 1 0 2 2 100 0 0",
      "RECRUIT a23 0 0 2 3 100 10 1",
      "RECRUIT t23 1 0 3 3 100 0 0",
      "ACT a00 t00",
      "ACT a01 t01",
      "ACT a12 t12",
      "ACT a23 t23",
      "QUERY * * 0 0 4 4",
      "STATS",
      "QUIT"])

emit("22_edge_cap_exhaust", "boundary", "capacity full, kill to free slot, undo restores all",
     ["INIT 4 4 3",
      "RECRUIT a0 0 0 0 0 30 12 1",
      "RECRUIT a1 0 0 1 0 30 12 1",
      "RECRUIT e0 1 0 1 1 30 0 0",
      "RECRUIT over 0 0 2 2 20 5 1",
      "ACT a0 e0",
      "RECRUIT r3 0 0 2 2 20 5 1",
      "UNDO",
      "STATS",
      "UNDO",
      "QUERY * * 0 0 3 3",
      "STATS",
      "QUIT"])


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p145_tactical_warfare",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        text = "".join(line + "\n" for line in case["_lines"])
        with open(os.path.join(HERE, case["in_file"]), "w", encoding="utf-8") as handle:
            handle.write(text)
        entry = {key: case[key] for key in (
            "id", "tag", "in_file", "out_file", "expected_exit_code",
            "timeout_ms", "description")}
        manifest["cases"].append(entry)
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
