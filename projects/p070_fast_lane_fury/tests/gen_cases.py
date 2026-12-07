"""Deterministic generator for the Fast Lane Fury semantic-preservation suite."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)
TRACKS = ["MONZA", "SPA", "SUZUKA", "DAYTONA", "IMOLA", "GILLESPIE"]

CASES = []


def case(cid, tag, desc, lines):
    CASES.append({"id": cid, "tag": tag, "description": desc, "lines": lines})


def add(cid, name, speed, grip, rel):
    return "ADD %s %s %d %d %d" % (cid, name, speed, grip, rel)


def build_smoke():
    case("01_smoke_basic", "smoke", "register, list, race and stat a single car",
         [add("S1", "fury", 320, 70, 95), "LIST 0", "RACE MONZA S1", "STATS", "QUIT"])


def build_smoke_workflow():
    lines = [add("A1", "blitz", 280, 55, 80), add("A2", "nova", 310, 65, 92),
             "RACE SPA A1", "RACE SPA A2", "RANK SPA", "UPD A1 speed 340",
             "RACE SPA A1", "RANK SPA 2", "STATS", "UNDO", "STATS", "QUIT"]
    case("02_smoke_workflow", "smoke", "add/race/rank/update/undo round trip", lines)


def build_add_list():
    lines = [add("C1", "alpha", 200, 40, 60), add("C2", "beta", 250, 45, 70),
             add("C3", "gamma", 300, 50, 80), add("C4", "delta", 350, 55, 90),
             "LIST 0", "LIST 250", "LIST 300", "LIST 400", "LIST 999", "QUIT"]
    case("03_func_add_list", "functional", "registry growth and min-speed filtering", lines)


def build_update():
    lines = [add("U1", "run", 120, 20, 30), "LIST 0",
             "UPD U1 speed 400", "UPD U1 grip 100", "UPD U1 reliability 1",
             "LIST 0", "UPD U1 speed 50", "UPD U1 grip 10", "UPD U1 reliability 100",
             "LIST 0", "UPD U1 speed 51", "STATS", "QUIT"]
    case("04_func_update_fields", "functional", "three mutable fields at both bounds", lines)


def build_delete():
    lines = [add("D1", "one", 210, 33, 44), add("D2", "two", 220, 34, 45),
             add("D3", "three", 230, 35, 46), "DEL D2", "LIST 0",
             "RACE IMOLA D2", "DEL D2", "DEL D1", "LIST 0", "RACE IMOLA D3",
             "STATS", "QUIT"]
    case("05_func_delete", "functional", "delete removes entity and blocks later races", lines)


def build_race():
    lines = []
    for i in range(1, 7):
        lines.append(add("R%d" % i, "car%d" % i, 90 + i * 40, 15 + i * 9, 100))
    for track in ("MONZA", "SUZUKA", "DAYTONA"):
        for i in range(1, 7):
            lines.append("RACE %s R%d" % (track, i))
    lines.append("RANK MONZA 4")
    lines.append("STATS")
    lines.append("QUIT")
    case("06_func_race_timing", "functional", "integer lap model across tracks and cars", lines)


def build_rank_ties():
    lines = [add("T3", "same", 260, 60, 100), add("T1", "same", 260, 60, 100),
             add("T2", "same", 260, 60, 100), add("T0", "same", 260, 60, 100),
             "RACE SPA T3", "RACE SPA T1", "RACE SPA T2", "RACE SPA T0",
             "RANK SPA", "RANK SPA 1", "RANK SPA 100", "RANK GILLESPIE 5", "QUIT"]
    case("07_func_rank_ties", "functional", "equal times fall back to ascending car id", lines)


def build_undo():
    lines = [add("H1", "keep", 200, 40, 100), add("H2", "gone", 300, 70, 100),
             "RACE MONZA H1", "RACE MONZA H2", "STATS",
             "UPD H1 speed 390", "RACE SUZUKA H1",
             "UNDO", "UNDO", "STATS", "DEL H2", "UNDO", "LIST 0",
             "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "QUIT"]
    case("08_func_undo_rollback", "functional", "nested rollback restores cars, races and seq", lines)


def build_stats():
    lines = []
    for i in range(1, 9):
        lines.append(add("G%d" % i, "grid%d" % i, 100 + i * 30, 20 + i * 8, 100))
        lines.append("RACE MONZA G%d" % i)
    lines.append("STATS")
    for i in range(1, 5):
        lines.append("RACE SPA G%d" % i)
    lines.append("STATS")
    lines.append("DEL G1")
    lines.append("DEL G2")
    lines.append("DEL G3")
    lines.append("STATS")
    lines.append("QUIT")
    case("09_func_stats_aggregate", "functional", "mean and median over odd and even sample counts", lines)


def build_cross_state():
    lines = [add("X1", "vector", 340, 88, 100), add("X2", "comet", 210, 25, 40),
             "RACE MONZA X1", "RACE MONZA X2", "RANK MONZA",
             "UPD X2 grip 95", "RACE MONZA X2", "RANK MONZA",
             "DEL X1", "RACE MONZA X1", "LIST 200",
             "UNDO", "UNDO", "LIST 0", "RANK MONZA 2", "STATS", "QUIT"]
    case("10_func_cross_state", "functional", "interleaved lifecycle keeps rank and stats coherent", lines)


def build_boundary():
    case("11_edge_empty", "boundary", "blank and whitespace-only lines emit nothing",
         ["", "   ", "\t", "  \t  ", "", "QUIT"])


def build_thresholds():
    lines = [add("B50", "lo", 50, 10, 1), add("B400", "hi", 400, 100, 100),
             "ADD B49 low 49 10 1", "ADD B401 high 401 100 99",
             "UPD B50 speed 400", "UPD B50 speed 401", "UPD B50 speed 49",
             "UPD B400 grip 101", "UPD B400 reliability 0", "UPD B400 reliability 101",
             "UPD B400 reliability 100", "LIST 400", "LIST 401",
             "RANK MONZA 0", "RANK MONZA 1", "RANK MONZA 100", "RANK MONZA 101",
             "QUIT"]
    case("12_edge_thresholds", "boundary", "inclusive bound sweeps for values and rank k", lines)


def build_extremes():
    lines = [add("Z0", "zero", 50, 10, 1), "LIST 0", "LIST -1", "LIST -999999",
             "ADD E1 big 999999999999 10 1", "ADD E2 big 50 999999999999 1",
             "ADD E3 big 50 10 999999999999", "UPD Z0 speed -50", "UPD Z0 grip 0",
             "UPD Z0 reliability -1", "RACE MONZA Z0", "RANK MONZA 1",
             "STATS", "LIST -1", "QUIT"]
    case("13_edge_zero_neg_extremes", "boundary", "zero, negative and oversized integers", lines)


def build_single():
    lines = [add("Q1", "solo", 275, 63, 100), "RACE IMOLA Q1", "RANK IMOLA 1",
             "RANK IMOLA 10", "STATS", "DEL Q1", "RANK IMOLA 1", "STATS",
             "ADD Q1 solo 275 63 100", "RACE IMOLA Q1", "RANK IMOLA 2",
             "STATS", "QUIT"]
    case("14_edge_single_and_ties", "boundary", "one entity, empty ranking and re-registration", lines)


def build_early_exits():
    lines = ["BOGUS", "add", "ADD A", "ADD A b", "ADD A b 300",
             add("A", "b", 300, 60, 90), "RACE", "RACE MONZA", "RACE MONZA A extra",
             "UPD A", "UPD A speed", "UPD A nosuch 10",
             "DEL", "DEL A B", "STATS extra", "UNDO extra",
             "RANK", "LIST 0 1", "RACE MONZA A", "STATS", "QUIT"]
    case("15_cf_early_exits", "control_flow", "arity guards short-circuit before state lookup", lines)


def build_loop_break():
    lines = []
    for i in range(1, 13):
        lines.append(add("L%02d" % i, "loop%d" % i, 60 + (i % 5) * 70, 20 + i, 100))
    lines.append("LIST 130")
    lines.append("LIST 200")
    lines.append("LIST 340")
    for i in range(1, 13):
        lines.append("RACE SUZUKA L%02d" % i)
    lines.append("RANK SUZUKA 3")
    lines.append("RANK SUZUKA 2")
    for _ in range(20):
        lines.append("UNDO")
    lines.append("LIST 0")
    lines.append("STATS")
    lines.append("QUIT")
    case("16_cf_loop_continue_break", "control_flow", "filter continues, rank truncation and undo drain", lines)


def build_err_syntax():
    lines = ["ADD", "ADD !bad name 300 60 90", "ADD bad!name name 300 60 90",
             "ADD ok_name bad!name 300 60 90",
             "ADD N1 name abc 60 90", "ADD N2 name 300 6x 90",
             "ADD N3 name 300 60 9.5",
             "ADD A_very_long_identifier_here name 300 60 90",
             "RACE MONZA!", "UPD", "STATS x y", "UNDO x", "RANK too_long_track_code_here",
             add("N4", "ok", 300, 60, 90), "RACE MONZA N4", "STATS", "QUIT"]
    case("17_err_syntax_args", "error_handling", "malformed tokens and numeric types", lines)


def build_err_recovery():
    lines = ["RACE NOPE X9", "DEL X9", "UPD X9 speed 300", "RANK NOPE",
             add("V1", "valid", 300, 60, 100),
             "UPD V1 nosuch 5", "UPD V1 speed 1", "ADD V1 other 200 40 50",
             "RACE SPA V1", "RACE SPA V1",
             "DEL V1", "RACE SPA V1", "LIST 0",
             add("V1", "valid", 300, 60, 100), "RACE SPA V1", "RANK SPA",
             "STATS", "QUIT"]
    case("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery", lines)


def make_stress_scale():
    lines = []
    ids = []
    for i in range(45):
        cid = "S%02d" % (i + 1)
        ids.append(cid)
        lines.append(add(cid, "team%d" % (i % 7), 55 + (i * 13) % 340, 12 + (i * 7) % 85, 5 + (i * 11) % 90))
    for i in range(520):
        cid = RNG.choice(ids)
        track = RNG.choice(TRACKS)
        lines.append("RACE %s %s" % (track, cid))
        if i % 9 == 0:
            lines.append("RANK %s %d" % (track, 1 + RNG.randint(0, 9)))
        elif i % 17 == 0:
            lines.append("UPD %s speed %d" % (cid, 50 + RNG.randint(0, 350)))
        elif i % 23 == 0:
            lines.append("STATS")
        elif i % 29 == 0:
            lines.append("LIST %d" % RNG.randint(0, 400))
        elif i % 41 == 0:
            lines.append("UNDO")
    lines.append("STATS")
    lines.append("RANK MONZA 10")
    lines.append("QUIT")
    case("19_stress_scale", "stress", "large deterministic workload over six tracks", lines)


def make_churn():
    lines = []
    pool = ["K%02d" % i for i in range(1, 21)]
    for cid in pool:
        lines.append(add(cid, "churn", RNG.randint(60, 390), RNG.randint(12, 96), RNG.randint(2, 99)))
    for i in range(260):
        cid = RNG.choice(pool)
        op = RNG.randint(0, 9)
        if op == 0:
            lines.append("DEL %s" % cid)
        elif op == 1:
            lines.append(add(cid, "churn", RNG.randint(60, 390), RNG.randint(12, 96), RNG.randint(2, 99)))
        elif op == 2:
            lines.append("UPD %s grip %d" % (cid, RNG.randint(10, 100)))
        elif op == 3:
            lines.append("UNDO")
        elif op == 4:
            lines.append("RANK %s %d" % (RNG.choice(TRACKS), 1 + RNG.randint(0, 6)))
        elif op == 5:
            lines.append("STATS")
        elif op == 6:
            lines.append("LIST %d" % RNG.randint(0, 300))
        else:
            lines.append("RACE %s %s" % (RNG.choice(TRACKS), cid))
    lines.append("LIST 0")
    lines.append("STATS")
    lines.append("QUIT")
    case("20_stress_adversarial_churn", "stress", "add/update/delete/undo churn against queries", lines)


def build_alt_branch():
    lines = []
    for i in range(0, 9):
        speed = 50 + i * 44
        lines.append(add("F%02d" % i, "alt%d" % i, speed, 10 + i * 11, 1 + i * 12))
    for i in range(0, 9, 2):
        lines.append("LIST %d" % (50 + i * 44))
        lines.append("RACE DAYTONA F%02d" % i)
    for i in range(1, 9, 2):
        lines.append("UPD F%02d speed %d" % (i, 400 - i * 7))
        lines.append("RACE DAYTONA F%02d" % i)
    lines.append("RANK DAYTONA")
    lines.append("STATS")
    lines.append("QUIT")
    case("21_cf_alternating_branch", "control_flow", "even/odd branches diverge then reconverge", lines)


def build_missing_ids():
    lines = ["DEL MISSING", "UPD MISSING speed 300", "RACE MONZA MISSING",
             "UNDO", add("M1", "present", 300, 60, 100),
             "UPD M1 grip 99", "DEL M1", "UPD M1 grip 50", "DEL M1",
             "RACE MONZA M1", "RANK MONZA 5", "UNDO", "UNDO", "UNDO",
             "LIST 0", "RANK MONZA 5", "STATS", "QUIT"]
    case("22_err_missing_ids", "error_handling", "missing identifiers across every command", lines)


def main():
    build_smoke()
    build_smoke_workflow()
    build_add_list()
    build_update()
    build_delete()
    build_race()
    build_rank_ties()
    build_undo()
    build_stats()
    build_cross_state()
    build_boundary()
    build_thresholds()
    build_extremes()
    build_single()
    build_early_exits()
    build_loop_break()
    build_err_syntax()
    build_err_recovery()
    make_stress_scale()
    make_churn()
    build_alt_branch()
    build_missing_ids()
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    entries = []
    for item in CASES:
        name = item["id"] + ".in"
        with open(os.path.join(CASE_DIR, name), "w") as handle:
            handle.write("\n".join(item["lines"]))
            handle.write("\n")
        entries.append({"id": item["id"], "tag": item["tag"],
                        "in_file": "cases/" + name,
                        "out_file": "cases/" + item["id"] + ".out",
                        "expected_exit_code": 0, "timeout_ms": 2000,
                        "description": item["description"]})
    manifest = {"schema_version": "2.0", "task_id": "p070_fast_lane_fury",
                "default_timeout_ms": 2000, "float_tol": None, "cases": entries}
    with open(os.path.join(HERE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
