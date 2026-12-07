"""Deterministic case generator for the SmartRoutines conformance suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(7777)

MUSCLES = ("legs", "core", "arms", "back", "cardio")
EQUIPS = ("none", "bands", "dumbbell", "bike")
GOALS = ("strength", "cardio", "mobility")

CORE = [
    "ADD e_squat Squat legs 12 3 none",
    "ADD e_lunge Lunge legs 10 2 none",
    "ADD e_push Pushup arms 8 2 none",
    "ADD e_plank Plank core 6 2 none",
    "ADD e_row Row back 12 3 bands",
    "ADD e_bike Bike cardio 20 4 bike",
    "ADD e_burpee Burpee cardio 9 4 none",
    "ADD e_curl Curl arms 7 2 dumbbell",
    "ADD e_bridge Bridge core 5 1 none",
    "ADD e_pull Pullup back 11 5 none",
]


def add(cid, tag, lines, description):
    lines = list(lines) + ["EXIT"]
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")


def case_smoke():
    lines = CORE + [
        "PROFILE u1 3 strength 45 none",
        "GEN u1 r1",
        "FILTER legs 11",
        "LOG u1 r1 30 3",
        "REPORT u1",
        "LEADERBOARD 3",
    ]
    return lines


def case_workflow():
    return [
        "ADD w_row Row back 15 3 bands",
        "ADD w_run Run cardio 25 4 none",
        "ADD w_bench Bench arms 12 3 dumbbell",
        "PROFILE u1 2 cardio 40 bands",
        "PROFILE u2 3 strength 30 none",
        "UPDATE w_run 30 5 none",
        "GEN u1 r1",
        "GEN u2 r2",
        "LOG u1 r1 20 2",
        "LOG u2 r2 30 4",
        "LOG u1 r1 40 3",
        "REPORT u1",
        "REPORT u2",
        "LEADERBOARD 5",
        "ROLLBACK 2",
        "REPORT u1",
        "FILTER cardio 30",
    ]


def case_func_library():
    return CORE + [
        "UPDATE e_squat 15 4 none",
        "UPDATE e_row 9 3 dumbbell",
        "UPDATE e_bike 25 5 bike",
        "UPDATE e_missing 10 2 none",
        "FILTER legs 15",
        "FILTER back 12",
        "FILTER cardio 9",
        "FILTER arms 120",
    ]


def case_func_profiles():
    lines = CORE[:6]
    matrix = [
        ("a1", "1", "strength", "20", "none"),
        ("a2", "2", "strength", "30", "bands"),
        ("a3", "3", "cardio", "45", "none"),
        ("a4", "4", "cardio", "50", "bike"),
        ("a5", "5", "mobility", "60", "dumbbell"),
        ("a6", "5", "mobility", "10", "none"),
    ]
    for idx, row in enumerate(matrix, start=1):
        lines.append("PROFILE %s %s %s %s %s" % row)
        lines.append("GEN %s r%d" % (row[0], idx))
    return lines


def case_func_goals():
    lines = CORE
    for goal in GOALS:
        lines.append("PROFILE g_%s 3 %s 60 none" % (goal, goal))
        lines.append("GEN g_%s r_%s" % (goal, goal))
    lines += ["FILTER core 10", "FILTER cardio 20", "REPORT g_strength"]
    return lines


def case_func_equipment():
    return CORE + [
        "PROFILE q_none 4 strength 50 none",
        "PROFILE q_band 4 strength 50 bands",
        "PROFILE q_dumb 4 strength 50 dumbbell",
        "PROFILE q_bike 4 cardio 50 bike",
        "GEN q_none r_none",
        "GEN q_band r_band",
        "GEN q_dumb r_dumb",
        "GEN q_bike r_bike",
        "LOG q_band r_band 25 3",
        "LOG q_bike r_bike 50 4",
    ]


def case_func_filter():
    return CORE + [
        "FILTER legs 12",
        "FILTER legs 10",
        "FILTER core 6",
        "FILTER cardio 9",
        "FILTER back 11",
        "FILTER arms 8",
        "FILTER arms 7",
        "FILTER cardio 1",
    ]


def case_func_logging():
    lines = [
        "ADD s_short Short cardio 10 2 none",
        "ADD s_long Long legs 40 3 none",
        "PROFILE u1 3 strength 60 none",
        "GEN u1 r1",
        "LOG u1 r1 10 1",
        "LOG u1 r1 20 3",
        "LOG u1 r1 300 5",
        "LOG u1 r1 1 5",
        "LOG u1 r1 30 4",
        "REPORT u1",
    ]
    return lines


def case_func_report():
    lines = [
        "ADD m1 M1 legs 10 2 none",
        "ADD m2 M2 core 10 3 none",
        "PROFILE u1 2 strength 100 none",
        "PROFILE u2 4 cardio 200 none",
        "GEN u1 r1",
        "GEN u2 r2",
        "LOG u1 r1 10 2",
        "LOG u1 r1 20 3",
        "LOG u1 r1 30 4",
        "LOG u1 r1 40 5",
        "REPORT u1",
        "LOG u2 r2 60 1",
        "LOG u2 r2 60 2",
        "LOG u2 r2 60 3",
        "REPORT u2",
        "LEADERBOARD 2",
    ]
    return lines


def case_func_rollback():
    return [
        "ADD b1 B1 legs 10 2 none",
        "ADD b2 B2 arms 8 3 none",
        "PROFILE u1 3 strength 40 none",
        "GEN u1 r1",
        "LOG u1 r1 20 3",
        "REPORT u1",
        "ROLLBACK 2",
        "REPORT u1",
        "GEN u1 r2",
        "ROLLBACK 1",
        "FILTER legs 10",
        "ROLLBACK 4",
        "FILTER legs 10",
        "REPORT u1",
    ]


def case_func_leaderboard():
    return [
        "ADD t1 T1 legs 10 2 none",
        "PROFILE ua 3 strength 100 none",
        "PROFILE ub 3 strength 100 none",
        "PROFILE uc 3 strength 100 none",
        "GEN ua ra",
        "GEN ub rb",
        "GEN uc rc",
        "LOG ua ra 30 2",
        "LOG ub rb 20 3",
        "LOG uc rc 10 5",
        "LEADERBOARD 2",
        "LOG uc rc 30 2",
        "LEADERBOARD 3",
        "LOG ub rb 30 2",
        "LEADERBOARD 1",
    ]


def case_edge_empty():
    return [
        "FILTER legs 10",
        "FILTER cardio 120",
        "LEADERBOARD 5",
        "REPORT ghost",
        "PROFILE p1 1 strength 10 none",
        "GEN p1 r1",
        "GEN p1 r2",
        "REPORT p1",
        "ROLLBACK 1",
    ]


def case_edge_thresholds():
    return [
        "ADD x_min Min legs 1 1 none",
        "ADD x_max Max legs 120 5 none",
        "ADD x_mid Mid core 60 3 none",
        "PROFILE t1 1 strength 10 none",
        "PROFILE t5 5 cardio 600 none",
        "GEN t1 r1",
        "GEN t5 r2",
        "LOG t1 r1 1 1",
        "LOG t1 r1 300 5",
        "FILTER legs 1",
        "FILTER legs 120",
        "LEADERBOARD 10",
        "ROLLBACK 50",
        "ADD x_bad Bad legs 121 5 none",
        "ADD x_bad2 Bad2 legs 5 6 none",
        "PROFILE t6 6 strength 10 none",
        "PROFILE t7 1 strength 9 none",
        "LEADERBOARD 11",
    ]


def case_edge_extremes():
    return [
        "ADD n1 N1 legs -1 2 none",
        "ADD n2 N2 legs 5 -2 none",
        "ADD n3 N3 legs 10 2 none",
        "ADD n4 N4 LEGS 1 1 NONE",
        "PROFILE z1 1 strength 10 none",
        "PROFILE z2 +5 strength 600 NONE",
        "GEN z1 r1",
        "GEN z2 r2",
        "LOG z1 r1 -5 1",
        "LOG z1 r1 1 0",
        "LOG z1 r1 1 6",
        "ROLLBACK -1",
        "ROLLBACK 0",
        "LEADERBOARD 0",
        "LEADERBOARD -2",
        "ADD 12345678901234567 TooLongId legs 5 2 none",
        "ADD n5 N5 legs 007 2 none",
    ]


def case_edge_ties():
    return [
        "ADD s1 S1 legs 10 2 none",
        "PROFILE u1 1 strength 10 none",
        "PROFILE u2 1 strength 10 none",
        "PROFILE u3 1 strength 20 none",
        "GEN u1 ra",
        "GEN u2 rb",
        "GEN u3 rc",
        "LOG u1 ra 10 2",
        "LOG u2 rb 10 2",
        "LOG u3 rc 10 2",
        "LOG u3 rc 10 2",
        "LEADERBOARD 3",
        "FILTER legs 10",
        "REPORT u1",
        "REPORT u3",
        "ROLLBACK 6",
        "LEADERBOARD 3",
    ]


def case_cf_exits():
    return [
        "ADD c1 C1 legs 10 2 none",
        "",
        "   ",
        "FILTER legs 10",
        "EXIT",
        "ADD never Never arms 1 1 none",
        "GEN ghost r",
        "QUIT",
        "REPORT ghost",
    ]


def case_cf_flow():
    return [
        "ADD f_skip Skip legs 40 2 none",
        "ADD f_a A legs 12 3 none",
        "ADD f_b B core 8 1 none",
        "ADD f_c C arms 6 4 none",
        "ADD f_d D back 5 2 none",
        "ADD f_e E cardio 4 5 none",
        "ADD f_f F legs 3 1 none",
        "ADD f_g G arms 2 2 none",
        "PROFILE u1 3 strength 20 none",
        "GEN u1 r1",
        "PROFILE u2 1 mobility 10 bands",
        "GEN u2 r2",
        "FILTER back 4",
        "FILTER back 5",
        "REPORT u2",
        "LEADERBOARD 1",
    ]


def case_err_syntax():
    return [
        "NOPE",
        "ADD only_id",
        "ADD e1 E1 legs ten 2 none",
        "ADD e2 E2 legs 10 two none",
        "ADD e3 E3 legs 10 2 floats",
        "ADD e4 E4 lungs 10 2 none",
        "ADD e5 E5 legs 10 2",
        "PROFILE",
        "PROFILE u1 3 strength",
        "FILTER legs",
        "FILTER legs x",
        "LOG u1 r1 5",
        "REPORT",
        "REPORT u1 extra",
        "ADD e6 E6 legs 10 2 none",
        "PROFILE u1 3 strength 30 none",
        "GEN u1 r1",
        "REPORT u1",
    ]


def case_err_recovery():
    return [
        "ADD d1 D1 legs 10 2 none",
        "ADD d1 Again legs 5 1 none",
        "UPDATE missing 10 2 none",
        "PROFILE u1 2 cardio 30 none",
        "GEN u1 r1",
        "GEN u1 r1",
        "LOG u2 r1 10 2",
        "LOG u1 no_rid 10 2",
        "GEN u2 r2",
        "ROLLBACK 9",
        "FILTER legs 10",
        "LOG u1 r1 15 3",
        "REPORT u1",
        "ROLLBACK 1",
        "REPORT u1",
        "ADD d2 D2 core 8 1 none",
        "LEADERBOARD 2",
    ]


def case_stress_scale():
    lines = []
    for i in range(60):
        lines.append("ADD e%02d Ex%02d %s %d %d %s"
                     % (i, i, MUSCLES[i % 5], 5 + (i * 7) % 50,
                        1 + i % 5, EQUIPS[i % 4]))
    for i in range(12):
        lines.append("PROFILE u%02d %d %s %d %s"
                     % (i, 1 + i % 5, GOALS[i % 3], 60 + (i * 13) % 200,
                        EQUIPS[(i + 1) % 4]))
    pairs = []
    for i in range(40):
        uid = "u%02d" % (i % 12)
        rid = "r%02d" % i
        lines.append("GEN %s %s" % (uid, rid))
        pairs.append((uid, rid))
    for i in range(300):
        uid, rid = pairs[(i * 7) % 40]
        lines.append("LOG %s %s %d %d"
                     % (uid, rid, 2 + (i * 11) % 80, 1 + i % 5))
    for i in range(80):
        lines.append("UPDATE e%02d %d %d %s"
                     % (i % 60, 4 + (i * 3) % 40, 1 + (i + 2) % 5,
                        EQUIPS[(i + 2) % 4]))
    for i in range(60):
        lines.append("FILTER %s %d" % (MUSCLES[i % 5], 10 + (i * 9) % 60))
    for i in range(40):
        lines.append("REPORT u%02d" % (i % 12))
    for i in range(20):
        lines.append("LEADERBOARD %d" % (1 + i % 10))
    for i in range(15):
        lines.append("ROLLBACK %d" % (1 + i % 3))
    return lines


def case_stress_churn():
    lines = []
    for i in range(50):
        lines.append("ADD c%02d C%02d %s %d %d %s"
                     % (i, i, MUSCLES[i % 5], 6 + (i * 5) % 40,
                        1 + (i * 3) % 5, EQUIPS[(i + 3) % 4]))
        lines.append("ADD c%02d Dup%02d %s 5 1 none"
                     % (i, i, MUSCLES[(i + 1) % 5]))
        lines.append("PROFILE p%02d %d %s %d %s"
                     % (i, 1 + (i * 2) % 5, GOALS[(i + 1) % 3],
                        20 + (i * 17) % 90, EQUIPS[(i + 2) % 4]))
        lines.append("GEN p%02d ro%02d" % (i, i))
        lines.append("LOG p%02d ro%02d %d %d"
                     % (i, i, 3 + (i * 7) % 50, 1 + (i * 2) % 5))
        lines.append("UPDATE c%02d %d %d %s"
                     % (i, 6 + (i * 3) % 30, 1 + i % 5, EQUIPS[i % 4]))
        lines.append("FILTER %s %d" % (MUSCLES[(i + 2) % 5], 15 + i % 40))
        lines.append("REPORT p%02d" % (i % 7))
        lines.append("LEADERBOARD %d" % (1 + i % 4))
        lines.append("ROLLBACK %d" % (1 + i % 4))
    lines.append("GEN p00 rfinal")
    lines.append("REPORT p00")
    lines.append("ROLLBACK 50")
    lines.append("FILTER legs 120")
    return lines


case_defs = [
    ("01_smoke_basic", "smoke", case_smoke(),
     "library, profile, generation, filter, single log, report"),
    ("02_smoke_workflow", "smoke", case_workflow(),
     "two users, update, generation, logs, report, leaderboard, rollback"),
    ("03_func_library_update", "functional", case_func_library(),
     "exercise updates and muscle filters"),
    ("04_func_profiles", "functional", case_func_profiles(),
     "profile level matrix driving routine generation"),
    ("05_func_goals", "functional", case_func_goals(),
     "goal-specific candidate ranking for three goals"),
    ("06_func_equipment", "functional", case_func_equipment(),
     "equipment compatibility gates in the generator"),
    ("07_func_filters", "functional", case_func_filter(),
     "filter range boundaries across muscles"),
    ("08_func_logging", "functional", case_func_logging(),
     "session scoring with cap and floor arithmetic"),
    ("09_func_report", "functional", case_func_report(),
     "median, average, adherence and best-score rollups"),
    ("10_func_rollback", "functional", case_func_rollback(),
     "multi-step rollback restoring earlier states"),
    ("11_func_leaderboard", "functional", case_func_leaderboard(),
     "score and minutes tie-breaking in leaderboards"),
    ("12_edge_empty", "boundary", case_edge_empty(),
     "empty library and profile lookups"),
    ("13_edge_thresholds", "boundary", case_edge_thresholds(),
     "inclusive bounds and just-outside values"),
    ("14_edge_extremes", "boundary", case_edge_extremes(),
     "negative, zero, oversized and malformed numbers"),
    ("15_edge_ties", "boundary", case_edge_ties(),
     "identical scores, budgets and rollback of ties"),
    ("16_cf_exits", "control_flow", case_cf_exits(),
     "EXIT/QUIT short circuit and ignored blank lines"),
    ("17_cf_flow", "control_flow", case_cf_flow(),
     "continue/break packing and no-match filters"),
    ("18_err_syntax", "error_handling", case_err_syntax(),
     "bad verbs, arity, enums and non-numeric tokens with recovery"),
    ("19_err_domain", "error_handling", case_err_recovery(),
     "duplicate ids, missing ids and rollback errors then recovery"),
    ("20_stress_scale", "stress", case_stress_scale(),
     "deterministic 600+ command scale run"),
    ("21_stress_churn", "stress", case_stress_churn(),
     "interleaved create/update/rollback/query churn"),
]


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = []
    for cid, tag, lines, description in case_defs:
        add(cid, tag, lines, description)
        cases.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p429_smartroutines",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
