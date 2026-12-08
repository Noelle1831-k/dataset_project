"""Deterministic generator for TransportTracker conformance cases (seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
SEED = 7777
MODES = ("bus", "train", "taxi")


def case(cid, tag, lines, desc):
    return {"id": cid, "tag": tag, "lines": lines, "desc": desc}


def smoke_cases():
    return [
        case("01_smoke_basic", "smoke", [
            "REGISTER BUS-101 bus R10 60",
            "REGISTER TRN-7 train L2 180",
            "REGISTER TX-9 taxi D4 4",
            "UPDATE BUS-101 3 90 25",
            "UPDATE TRN-7 5 45 120",
            "REPORT",
            "EXIT",
        ], "three modes registered, two updated, one report"),
        case("02_smoke_workflow", "smoke", [
            "REGISTER B-1 bus 42 50",
            "REGISTER T-1 train 7 150",
            "UPDATE B-1 2 0 10",
            "UPDATE T-1 4 600 90",
            "LEADERBOARD 2",
            "FILTER status=DELAYED",
            "REMOVE B-1",
            "ROLLBACK 1",
            "REPORT",
            "QUIT",
        ], "end-to-end register/update/rank/filter/remove/rollback/report"),
    ]


def functional_cases():
    return [
        case("03_func_register_update", "functional", [
            "REGISTER A-1 bus 11 30",
            "UPDATE A-1 0 0 0",
            "UPDATE A-1 7 299 0",
            "UPDATE A-1 8 301 12",
            "UPDATE A-1 9 450 30",
            "UPDATE A-1 10 120 0",
            "REPORT",
            "EXIT",
        ], "status transitions IDLE/ACTIVE/DELAYED/FULL on one vehicle"),
        case("04_func_remove_rollback", "functional", [
            "REGISTER R1 bus X1 40",
            "REGISTER R2 train X2 80",
            "REGISTER R3 taxi X3 4",
            "REMOVE R1",
            "REMOVE R3",
            "FILTER mode=bus",
            "ROLLBACK 2",
            "FILTER status=IDLE",
            "ROLLBACK 1",
            "REPORT",
            "EXIT",
        ], "remove then multi-step rollback restores vehicles"),
        case("05_func_filter_predicates", "functional", [
            "REGISTER F1 bus 5 40",
            "REGISTER F2 bus 6 40",
            "REGISTER F3 train 5 120",
            "REGISTER F4 taxi 9 4",
            "UPDATE F1 4 0 40",
            "UPDATE F2 5 900 10",
            "UPDATE F3 6 120 60",
            "UPDATE F4 2 0 0",
            "FILTER mode=bus",
            "FILTER route=5",
            "FILTER status=FULL",
            "FILTER min_score=5000 max_score=9000",
            "FILTER max_score=4000 min_score=9000",
            "EXIT",
        ], "every filter key and an inverted score range yielding no hits"),
        case("06_func_leaderboard_ranking", "functional", [
            "REGISTER K1 bus K 30",
            "REGISTER K2 bus K 30",
            "REGISTER K3 bus K 30",
            "REGISTER K4 train K 30",
            "UPDATE K1 1 0 15",
            "UPDATE K2 1 0 15",
            "UPDATE K3 1 0 15",
            "UPDATE K4 1 0 15",
            "LEADERBOARD 4",
            "UPDATE K1 2 60 15",
            "LEADERBOARD 4",
            "UPDATE K2 2 60 15",
            "LEADERBOARD 4",
            "EXIT",
        ], "score ties settled by delay then lexicographic id"),
        case("07_func_report_stats", "functional", [
            "REGISTER S1 bus A 50",
            "REGISTER S2 train B 100",
            "REGISTER S3 taxi C 4",
            "REGISTER S4 bus D 60",
            "UPDATE S1 3 -120 20",
            "UPDATE S2 4 0 50",
            "UPDATE S3 5 1800 4",
            "UPDATE S4 6 640 30",
            "REPORT",
            "EXIT",
        ], "even-count median, p90 and outlier detection with negative delay"),
        case("08_func_rollback_chain", "functional", [
            "REGISTER C1 taxi Z 4",
            "UPDATE C1 1 30 1",
            "UPDATE C1 2 60 2",
            "ROLLBACK 1",
            "ROLLBACK 2",
            "UPDATE C1 3 0 3",
            "ROLLBACK 2",
            "REGISTER D2 train R 50",
            "UPDATE D2 4 400 50",
            "REPORT",
            "EXIT",
        ], "nested rollback chains with re-mutation between them"),
        case("09_func_cross_state", "functional", [
            "REGISTER X1 bus 1 25",
            "REGISTER X2 train 2 90",
            "REGISTER X3 taxi 3 4",
            "REGISTER X4 bus 4 45",
            "REGISTER X5 train 5 150",
            "UPDATE X1 2 45 12",
            "UPDATE X2 4 360 70",
            "UPDATE X3 3 0 4",
            "UPDATE X4 5 120 40",
            "REMOVE X5",
            "FILTER status=FULL",
            "LEADERBOARD 3",
            "ROLLBACK 1",
            "FILTER mode=train",
            "REPORT",
            "EXIT",
        ], "cross-command state sharing between filter, rank and report"),
        case("10_func_mode_matrix", "functional", [
            "REGISTER M1 bus 1 1",
            "REGISTER M2 bus 2 200",
            "REGISTER M3 train 3 120",
            "REGISTER M4 train 4 60",
            "REGISTER M5 taxi 5 4",
            "REGISTER M6 taxi 6 2",
            "UPDATE M1 1 0 1",
            "UPDATE M2 2 300 200",
            "UPDATE M3 3 700 120",
            "UPDATE M4 4 0 0",
            "UPDATE M5 5 45 4",
            "UPDATE M6 6 -30 1",
            "REPORT",
            "FILTER mode=taxi",
            "EXIT",
        ], "all three modes across capacity extremes"),
    ]


def boundary_cases():
    return [
        case("11_edge_empty", "boundary", [
            "",
            "   ",
            "\t",
            "REPORT",
            "LEADERBOARD 3",
            "FILTER mode=bus",
            "ROLLBACK 1",
            "REMOVE ghost",
            "UPDATE ghost 0 0 0",
            "EXIT",
        ], "empty registry commands and blank line handling"),
        case("12_edge_thresholds", "boundary", [
            "REGISTER E1 bus T 10",
            "UPDATE E1 0 300 0",
            "UPDATE E1 1 301 0",
            "UPDATE E1 2 300 10",
            "UPDATE E1 3 301 10",
            "FILTER min_score=6296 max_score=6296",
            "FILTER min_score=6297 max_score=10000",
            "LEADERBOARD 1",
            "LEADERBOARD 200",
            "FILTER status=DELAYED",
            "FILTER status=FULL",
            "EXIT",
        ], "delay 300 vs 301, passenger capacity-1 vs capacity, exact score bounds"),
        case("13_edge_zero_neg_extremes", "boundary", [
            "REGISTER Z1 taxi Q 1",
            "REGISTER Z2 bus Q 200",
            "UPDATE Z1 0 -600 0",
            "UPDATE Z1 1 3600 1",
            "UPDATE Z2 999 3600 0",
            "UPDATE Z2 0 -600 200",
            "REPORT",
            "FILTER min_score=3500 max_score=3500",
            "FILTER min_score=3501 max_score=10000",
            "EXIT",
        ], "capacity 1, stop 999 and delay extremes -600 / 3600"),
        case("14_edge_single_and_ties", "boundary", [
            "REGISTER ONE bus S 10",
            "LEADERBOARD 200",
            "UPDATE ONE 1 0 5",
            "LEADERBOARD 1",
            "REGISTER T1 taxi S 10",
            "REGISTER T2 bus S 10",
            "UPDATE T1 1 0 5",
            "UPDATE T2 1 0 5",
            "LEADERBOARD 3",
            "FILTER min_score=8750 max_score=8750",
            "EXIT",
        ], "single record, oversized k, and full three-way score ties"),
    ]


def control_flow_cases():
    return [
        case("15_cf_early_exits", "control_flow", [
            "REGISTER Q1 bus A 20",
            "UPDATE Q1 1 0 5",
            "EXIT",
            "REMOVE ghost",
            "REPORT",
            "LEADERBOARD 1",
        ], "EXIT short-circuits the loop; trailing garbage is never read"),
        case("16_cf_loop_continue_break", "control_flow", [
            "",
            "REGISTER  L1   train   B   30",
            "   ",
            "NOPE arg",
            "UPDATE L1 1 0 0",
            "JUNK",
            "UPDATE L1 2 400 30",
            "LEADERBOARD 50",
            "REMOVE L1",
            "REPORT",
            "LEADERBOARD 1",
            "REPORT",
            "REGISTER L2 taxi B 3",
            "QUIT",
            "FILTER mode=taxi",
        ], "blank lines, error continue, leaderboard break, QUIT early exit"),
    ]


def error_cases():
    return [
        case("17_err_syntax_args", "error_handling", [
            "JUMP 4",
            "REGISTER",
            "REGISTER A bus R",
            "REGISTER A bus R 40 extra",
            "REGISTER A hover R 40",
            "REGISTER A bus R 0",
            "REGISTER A bus R 201",
            "REGISTER A bus R 40",
            "UPDATE A 1 0",
            "UPDATE A x 0 0",
            "UPDATE A 1000 0 0",
            "UPDATE A 1 3601 0",
            "UPDATE A 1 0 -1",
            "FILTER mode",
            "FILTER mode=bus",
            "FILTER mode=bus mode=bus",
            "FILTER mode=bus foo=bar",
            "FILTER mode=plane",
            "LEADERBOARD 0",
            "LEADERBOARD 201",
            "LEADERBOARD two",
            "ROLLBACK 0",
            "ROLLBACK 1",
            "REPORT extra",
            "REPORT",
            "EXIT",
        ], "syntax, arity, type, range and unknown-mode errors followed by recovery"),
        case("18_err_domain_recovery", "error_handling", [
            "REGISTER D1 bus R 10",
            "REGISTER D1 bus R 10",
            "UPDATE ghost 1 0 0",
            "UPDATE D1 1 0 11",
            "REMOVE ghost",
            "ROLLBACK 5",
            "ROLLBACK 1",
            "FILTER route=R",
            "UPDATE D1 2 0 10",
            "FILTER status=FULL",
            "ROLLBACK 2",
            "REGISTER D2 train R 50",
            "UPDATE D2 4 400 50",
            "REPORT",
            "EXIT",
        ], "duplicate id, over-capacity load, missing ids recover to valid state"),
    ]


def stress_cases(rng):
    caps = {}
    lines = []
    for i in range(100):
        mode = MODES[i % 3]
        cap = 10 + (i * 7) % 190
        caps["V{0:03d}".format(i)] = cap
        lines.append("REGISTER V{0:03d} {1} R{2} {3}".format(i, mode, i % 12, cap))
    for i in range(120):
        vid = "V{0:03d}".format(i % 100)
        cap = caps[vid]
        lines.append("UPDATE {0} {1} {2} {3}".format(
            vid, (i * 5) % 40, (i * 13) % 900 - 150, (i * 37) % (cap + 1)))
    for i in range(120):
        vid = "V{0:03d}".format(i % 100)
        cap = caps[vid]
        lines.append("UPDATE {0} {1} {2} {3}".format(
            vid, (i * 11) % 32, 300 + (i * 19) % 600, (i * 29) % (cap + 1)))
    for i in range(60):
        lines.append("FILTER mode={0} route=R{1}".format(MODES[i % 3], i % 12))
    for i in range(40):
        lines.append("LEADERBOARD {0}".format(1 + (i * 3) % 20))
    for i in range(25):
        lines.append("REPORT")
    for i in range(30):
        vid = "V{0:03d}".format((i * 7) % 100)
        lines.append("REMOVE " + vid)
        lines.append("ROLLBACK 1")
    lines.append("REPORT")
    lines.append("EXIT")
    return [case("19_stress_scale", "stress", lines,
                 "roughly 600 deterministic bulk register/update/query commands")]


def churn_cases(rng):
    lines = []
    live = []
    for i in range(10):
        vid = "S{0:02d}".format(i)
        live.append(vid)
        lines.append("REGISTER {0} {1} R{2} {3}".format(
            vid, MODES[i % 3], i % 5, 8 + i * 3))
    for cycle in range(40):
        fresh = "N{0:02d}{1}".format(cycle, rng.randint(0, 9))
        lines.append("REGISTER {0} {1} CH 12".format(fresh, MODES[cycle % 3]))
        live.append(fresh)
        target = rng.choice(live)
        lines.append("UPDATE {0} {1} {2} {3}".format(
            target, rng.randint(0, 30), rng.randint(-200, 900), rng.randint(0, 6)))
        victim = rng.choice(live)
        lines.append("REMOVE " + victim)
        if victim in live:
            live.remove(victim)
        lines.append("ROLLBACK {0}".format(1 + cycle % 3))
        lines.append("FILTER mode={0} status={1}".format(
            MODES[cycle % 3], ("ACTIVE", "DELAYED", "FULL", "IDLE")[cycle % 4]))
        lines.append("LEADERBOARD {0}".format(1 + cycle % 7))
        if cycle % 5 == 0:
            lines.append("REPORT")
        if cycle % 7 == 0:
            lines.append("ROLLBACK {0}".format(1 + cycle % 2))
    lines.append("REPORT")
    lines.append("EXIT")
    return [case("20_stress_adversarial_churn", "stress", lines,
                 "interleaved create/update/remove/rollback/query churn cycles")]


def main():
    rng = random.Random(SEED)
    cases = smoke_cases() + functional_cases() + boundary_cases()
    cases += control_flow_cases() + error_cases()
    cases += stress_cases(rng) + churn_cases(rng)
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for item in cases:
        name = item["id"]
        in_path = os.path.join(CASES_DIR, name + ".in")
        with open(in_path, "w", encoding="utf-8") as fh:
            fh.write("\n".join(item["lines"]) + "\n")
        manifest_cases.append({
            "id": name,
            "tag": item["tag"],
            "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["desc"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p423_transporttracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    out_path = os.path.join(HERE, "manifest.json")
    with open(out_path, "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("wrote {0} cases".format(len(manifest_cases)))


if __name__ == "__main__":
    main()
