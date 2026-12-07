"""Deterministic case generator for the Picture Perfect engine (seed 2026)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RECORDS = []


def piece(pid, trow, tcol, rot, tone):
    return "ADD %s %d %d %d %d" % (pid, trow, tcol, rot, tone)


def add_case(cid, tag, desc, lines):
    RECORDS.append((cid, tag, desc, lines))


def build_curated():
    add_case("01_smoke_basic", "smoke", "Four tiles placed on a 2x2 board, scored and listed.", [
        "INIT 2 2",
        piece("a1", 0, 0, 1, 10),
        piece("b2", 0, 1, 0, 20),
        piece("c3", 1, 0, 2, 20),
        piece("d4", 1, 1, 3, 30),
        "PLACE a1 0 0", "PLACE b2 0 1", "PLACE c3 1 0", "PLACE d4 1 1",
        "FIT a1", "EVAL", "STATS", "LIST PLACED", "QUIT",
    ])
    add_case("02_smoke_workflow", "smoke", "Add, rotate, place, undo and rank on a 3x2 board.", [
        "INIT 3 2",
        piece("t1", 0, 0, 0, 5),
        piece("t2", 0, 1, 1, 7),
        piece("t3", 1, 0, 2, 7),
        piece("t4", 1, 1, 3, 0),
        piece("t5", 2, 0, 0, 99),
        "PLACE t1 0 0", "TURN t2 -1", "PLACE t2 0 1", "FIT t2",
        "STATS", "UNDO 2", "LIST ALL", "EVAL", "RANK 3", "QUIT",
    ])
    add_case("03_func_init_reset", "functional", "A second INIT wipes pieces, slots and history.", [
        "INIT 2 2", piece("x", 0, 0, 0, 1), "PLACE x 0 0",
        "INIT 3 3", "LIST ALL", "STATS", "QUERY SLOT 0 0", "EVAL",
        piece("y", 2, 2, 1, 50), "PLACE y 2 2", "FIT y", "QUIT",
    ])
    add_case("04_func_add_list", "functional", "Identifier ordering across ALL/PLACED/UNPLACED.", [
        "INIT 3 3",
        piece("zeta", 2, 1, 0, 40), piece("Alpha", 0, 2, 1, 41),
        piece("mid_1", 1, 1, 2, 42), piece("beta", 2, 2, 3, 43),
        piece("9lives", 0, 0, 0, 44),
        "LIST ALL", "PLACE beta 2 2", "PLACE Alpha 0 2",
        "LIST PLACED", "LIST UNPLACED", "TURN mid_1 2", "LIST ALL", "QUIT",
    ])
    add_case("05_func_place_move", "functional", "A placed tile moves, freeing its old slot.", [
        "INIT 3 3", piece("k1", 0, 0, 0, 10), piece("k2", 2, 2, 0, 10),
        "PLACE k1 1 1", "PLACE k1 2 0", "PLACE k2 1 1", "PLACE k2 2 0",
        "PLACE k2 1 1", "QUERY SLOT 1 1", "QUERY SLOT 2 0",
        "UNDO 3", "LIST PLACED", "FIT k1", "QUERY SLOT 1 1", "QUIT",
    ])
    add_case("06_func_turn_rotation", "functional", "Signed quarter turns wrap modulo four.", [
        "INIT 2 2", piece("r1", 0, 0, 0, 40), piece("r2", 1, 1, 3, 90),
        "TURN r1 1", "TURN r1 1", "TURN r1 1", "TURN r1 1", "TURN r1 -3",
        "FIT r1", "TURN r2 -3", "PLACE r2 1 1", "FIT r2",
        "TURN r1 3", "FIT r1", "STATS", "RANK 2", "QUIT",
    ])
    add_case("07_func_fit_neighbors", "functional", "Neighbour tone bonuses on a 3x3 cluster.", [
        "INIT 3 3",
        piece("c", 1, 1, 0, 50), piece("up", 0, 1, 0, 50),
        piece("down", 2, 1, 0, 55), piece("left", 1, 0, 0, 70),
        piece("right", 1, 2, 0, 52), piece("corner", 2, 2, 0, 50),
        "PLACE c 1 1", "PLACE up 0 1", "PLACE down 2 1",
        "PLACE left 1 0", "PLACE right 1 2",
        "FIT c", "FIT up", "FIT down", "FIT left", "FIT right",
        "PLACE corner 2 2", "FIT corner", "STATS", "EVAL", "QUIT",
    ])
    add_case("08_func_eval_total", "functional", "Mixed exact, drifted and unplaced tiles.", [
        "INIT 3 3",
        piece("e1", 0, 0, 0, 10), piece("e2", 0, 2, 1, 10),
        piece("e3", 2, 2, 2, 10), piece("e4", 1, 1, 3, 80),
        piece("e5", 2, 0, 0, 80),
        "PLACE e1 0 1", "PLACE e2 0 2", "PLACE e3 2 2",
        "PLACE e4 1 1", "FIT e1", "FIT e2", "FIT e3", "FIT e4",
        "EVAL", "STATS", "RANK 9", "QUIT",
    ])
    add_case("09_func_undo_chain", "functional", "Undo replays remove, place and turn inverses.", [
        "INIT 2 2", piece("u1", 0, 0, 0, 1), piece("u2", 0, 1, 1, 2),
        piece("u3", 1, 0, 2, 60),
        "PLACE u1 0 0", "PLACE u2 0 1", "REMOVE u1",
        piece("u4", 1, 1, 1, 2), "PLACE u4 1 1",
        "UNDO 1", "UNDO 1", "UNDO 1", "LIST ALL", "UNDO 9", "LIST ALL",
        "UNDO 1", "STATS", "QUIT",
    ])
    add_case("10_func_query_modes", "functional", "TONE, ROW, FIT and SLOT queries together.", [
        "INIT 4 4",
        piece("q1", 0, 0, 0, 5), piece("q2", 0, 3, 1, 19),
        piece("q3", 3, 0, 2, 20), piece("q4", 3, 3, 3, 99),
        piece("q5", 1, 1, 0, 19),
        "PLACE q1 0 0", "PLACE q4 3 3", "PLACE q5 0 1",
        "QUERY TONE 19 20", "QUERY TONE 0 99", "QUERY ROW 3",
        "QUERY FIT 0", "QUERY FIT 80", "QUERY SLOT 0 1", "QUERY SLOT 2 2",
        "QUIT",
    ])
    add_case("11_func_rank_ties", "functional", "Top-K truncation and id tie-breaking.", [
        "INIT 3 3",
        piece("m3", 0, 0, 0, 30), piece("m1", 0, 1, 0, 30),
        piece("m2", 1, 1, 0, 30), piece("m0", 2, 2, 0, 30),
        "PLACE m1 0 0", "PLACE m3 0 1", "RANK 2", "RANK 10",
        "FIT m1", "FIT m3", "PLACE m2 1 1", "PLACE m0 2 0",
        "RANK 3", "RANK 1", "TURN m2 2", "RANK 4", "QUIT",
    ])
    add_case("12_edge_empty", "boundary", "Blank and whitespace-only input then QUIT.", [
        "", "   ", "\t", "QUIT",
    ])
    add_case("13_edge_thresholds", "boundary", "Exact range endpoints for tone, rotation and K.", [
        "INIT 1 1", piece("z", 0, 0, 0, 0), "PLACE z 0 0", "FIT z",
        "TURN z 3", "FIT z", "TURN z 3", "FIT z", "TURN z 3", "FIT z",
        "TURN z 3", "TURN z 4", "TURN z -4", "TURN z -3", "FIT z",
        piece("w", 0, 0, 0, 99), "QUERY TONE 0 0", "QUERY TONE 0 99",
        "QUERY ROW 0", "RANK 1", "RANK 999", "STATS", "EVAL", "QUIT",
    ])
    add_case("14_edge_zero_neg_extremes", "boundary", "Zero coordinates, negative turns and huge K.", [
        "INIT 12 1",
        piece("p01", 0, 0, 0, 0), piece("p02", 1, 0, 1, 5),
        piece("p03", 2, 0, 2, 10), piece("p04", 3, 0, 3, 15),
        piece("p05", 4, 0, 0, 20), piece("p06", 5, 0, 1, 25),
        piece("p07", 6, 0, 2, 30), piece("p08", 7, 0, 3, 35),
        piece("p09", 8, 0, 0, 40), piece("p10", 9, 0, 1, 45),
        piece("p11", 10, 0, 2, 50), piece("p12", 11, 0, 3, 55),
        "PLACE p12 11 0", "PLACE p01 0 0", "PLACE p06 5 0",
        "FIT p06", "QUERY FIT 0", "RANK 12", "RANK 1000000000",
        "TURN p12 -3", "FIT p12", "STATS", "UNDO 100", "LIST ALL", "QUIT",
    ])
    add_case("15_edge_single_and_ties", "boundary", "Single-slot board and equal-fitness ordering.", [
        "INIT 1 1", piece("only", 0, 0, 0, 50), "PLACE only 0 0",
        "FIT only", "TURN only 2", "FIT only", "TURN only 2", "EVAL",
        "STATS", piece("twin", 0, 0, 0, 50), "UNDO 2", "FIT only", "QUIT",
    ])
    add_case("16_cf_early_exits", "control_flow", "Guard clauses reject early, then recovery paths.", [
        "ADD a 0 0 0 10", "INIT 2 2", "ADD a 0 0 0", "ADD a 0 0 0 10",
        "ADD a 1 1 0 10", "PLACE ghost 0 0", "PLACE a 0 0", "PLACE a 0 0",
        "TURN ghost 1", "TURN a 99", "REMOVE ghost", "UNDO 0", "UNDO 5",
        "FIT a", "QUERY SLOT 0 0", piece("b", 1, 1, 0, 10),
        "PLACE b 1 1", "EVAL", "STATS", "QUIT",
    ])
    add_case("17_cf_loop_scan", "control_flow", "Edge scans skip absent and off-board neighbours.", [
        "INIT 4 4",
        piece("tl", 0, 0, 0, 10), piece("tr", 0, 3, 0, 10),
        piece("bl", 3, 0, 0, 10), piece("br", 3, 3, 0, 10),
        piece("mid", 1, 1, 0, 10),
        "PLACE tl 0 0", "PLACE br 3 3", "PLACE mid 1 1", "FIT tl",
        "FIT br", "FIT mid", "PLACE tr 0 2", "PLACE bl 2 0",
        "FIT tr", "FIT bl", "STATS", "EVAL", "QUIT",
    ])
    add_case("18_cf_alternating", "control_flow", "Valid and invalid commands alternate, EOF exit.", [
        "INIT 3 3", "ADD a 0 0 0 10", "ADD b 0 1", "ADD b 0 1 1 10",
        "PLACE a 0 0", "PLACE b x 1", "PLACE b 0 1", "TURN a 2",
        "TURN a 9", "TURN b -2", "FIT a", "REMOVE nope", "REMOVE b",
        "UNDO 1", "LIST ALL", "QUERY TONE 0 10", "STATS",
    ])
    add_case("19_err_syntax_args", "error_handling", "Malformed arity, ids, numbers and commands.", [
        "INIT", "INIT 2", "INIT two 2", "INIT 2 2",
        "ADD", "ADD a 0 0 0", "ADD a b 0 0 10", "ADD $bad 0 0 0 10",
        "ADD a 0 0 0 10", "ADD a 1 1 1 10", "PLACE", "PLACE a 0",
        "PLACE a 0 0", "TURN", "TURN a", "TURN a x", "REMOVE", "UNDO",
        "FIT", "LIST", "QUERY", "RANK", "STATS extra", "EVAL extra",
        "DROP TABLE", "QUIT",
    ])
    add_case("20_err_domain_recovery", "error_handling", "Domain errors each followed by a valid op.", [
        "INIT 2 2", piece("a", 0, 0, 0, 10), piece("b", 1, 1, 1, 20),
        "ADD c 2 0 0 10", "ADD c 0 0 4 10", "ADD c 0 0 0 100",
        "PLACE a 0 0", "PLACE b 0 0", "TURN a -4", "TURN a 4",
        "QUERY TONE 30 10", "QUERY TONE -1 10", "QUERY ROW 2",
        "QUERY SLOT 2 2", "RANK 0", "UNDO 0", "UNDO 1",
        "ADD c 1 0 2 50", "PLACE c 1 0", "FIT c", "EVAL", "STATS",
        "REMOVE c", "UNDO 1", "REMOVE c", "UNDO 1", "QUIT",
    ])


def stress_scale():
    rng = random.Random(2026)
    out = ["INIT 8 8"]
    ids = []
    for row in range(8):
        for col in range(8):
            pid = "p%02d%02d" % (row, col)
            ids.append(pid)
            out.append(piece(pid, row, col, (row + col) % 4, (row * 7 + col * 11) % 100))
    for _ in range(560):
        pick = rng.randrange(100)
        if pick < 30:
            out.append("PLACE %s %d %d" % (rng.choice(ids), rng.randrange(8), rng.randrange(8)))
        elif pick < 42:
            out.append("TURN %s %d" % (rng.choice(ids), rng.randint(-3, 3)))
        elif pick < 50:
            out.append("REMOVE %s" % rng.choice(ids))
        elif pick < 58:
            out.append("UNDO %d" % rng.randint(1, 6))
        elif pick < 70:
            out.append("FIT %s" % rng.choice(ids))
        elif pick < 78:
            out.append("EVAL")
        elif pick < 85:
            out.append("STATS")
        elif pick < 92:
            out.append("RANK %d" % rng.randint(1, 20))
        else:
            out.append("QUERY FIT %d" % rng.randint(0, 90))
    out.append("QUIT")
    return out


def stress_churn():
    rng = random.Random(2026)
    out = ["INIT 6 6"]
    ids = []
    for index in range(30):
        pid = "x%02d" % index
        ids.append(pid)
        out.append(piece(pid, index // 6, index % 6, index % 4, (index * 9) % 100))
    for step in range(590):
        pick = rng.randrange(100)
        if pick < 18:
            pid = "n%02d" % rng.randrange(40)
            out.append(piece(pid, rng.randrange(6), rng.randrange(6),
                             rng.randrange(4), rng.randrange(100)))
        elif pick < 40:
            out.append("PLACE %s %d %d" % (rng.choice(ids), rng.randrange(6), rng.randrange(6)))
        elif pick < 52:
            out.append("TURN %s %d" % (rng.choice(ids), rng.randint(-3, 3)))
        elif pick < 62:
            out.append("REMOVE %s" % rng.choice(ids))
        elif pick < 74:
            out.append("UNDO %d" % rng.randint(1, 4))
        elif pick < 80:
            out.append("QUERY FIT %d" % rng.randint(0, 70))
        elif pick < 86:
            out.append("QUERY TONE %d %d" % (rng.randint(0, 40), rng.randint(40, 99)))
        elif pick < 90:
            out.append("LIST %s" % rng.choice(["ALL", "PLACED", "UNPLACED"]))
        elif pick < 94:
            out.append("RANK %d" % rng.randint(1, 8))
        elif pick < 97:
            out.append("STATS")
        else:
            out.append("EVAL")
    out.append("QUIT")
    return out


def main():
    build_curated()
    add_case("21_stress_scale", "stress", "560 mixed operations over 64 seeded tiles.", stress_scale())
    add_case("22_stress_adversarial_churn", "stress", "590 churn operations with adds, removes and undo.",
             stress_churn())
    os.makedirs(CASES, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p243_picture_perfect",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, lines in RECORDS:
        text = "\n".join(lines)
        if text:
            text += "\n"
        path = os.path.join(CASES, cid + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(RECORDS))


if __name__ == "__main__":
    main()
