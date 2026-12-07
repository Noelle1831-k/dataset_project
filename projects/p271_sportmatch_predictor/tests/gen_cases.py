import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
CASES = []


def add(case_id, tag, description, lines):
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text = text + "\n"
    with open(os.path.join(CASES_DIR, case_id + ".in"), "w", encoding="utf-8") as fh:
        fh.write(text)
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", "Register two teams, one fixture, predict and dump stats.", [
    "TEAM ARS SOCCER 10 4 6 34 26",
    "TEAM CHE SOCCER 8 5 7 29 27",
    "FIXTURE M1 ARS CHE",
    "PREDICT M1",
    "STATS",
    "QUIT",
])

add("02_smoke_workflow", "smoke", "Full create-predict-evaluate-rank-history workflow.", [
    "TEAM ARS SOCCER 12 5 3 40 21",
    "TEAM MCI SOCCER 13 4 3 44 19",
    "FIXTURE F1 ARS MCI",
    "PREDICT F1",
    "EVAL F1 2 1",
    "STATS",
    "RANK 2",
    "HISTORY 3",
    "QUIT",
])

add("03_func_team_crud", "functional", "Create four teams, upsert two, verify ranking and counters.", [
    "TEAM LIV SOCCER 9 6 5 31 24",
    "TEAM TOT SOCCER 14 3 3 46 18",
    "TEAM NEW SOCCER 5 4 11 22 33",
    "TEAM LIV SOCCER 11 6 3 38 22",
    "TEAM EVE SOCCER 7 7 6 27 26",
    "STATS",
    "RANK 4",
    "HISTORY 6",
    "QUIT",
])

add("04_func_fixture_contract", "functional", "Fixture guards: unknown team, same team, sport clash, duplicate id.", [
    "TEAM A1 SOCCER 3 2 5 12 18",
    "TEAM B1 SOCCER 6 1 3 19 12",
    "TEAM C1 BASKET 20 4 8 210 180",
    "FIXTURE X1 A1 Z9",
    "FIXTURE X2 A1 A1",
    "FIXTURE X3 A1 C1",
    "FIXTURE X4 A1 B1",
    "FIXTURE X4 A1 B1",
    "FIXTURE X5 Z9 B1",
    "QUERY SOCCER ALL",
    "STATS",
    "QUIT",
])

add("05_func_predict_model", "functional", "Predictions across five fixtures with different strength profiles.", [
    "TEAM S1 SOCCER 18 4 2 60 15",
    "TEAM S2 SOCCER 3 5 16 20 52",
    "TEAM S3 SOCCER 10 8 6 35 30",
    "TEAM S4 SOCCER 8 6 10 28 34",
    "TEAM S5 SOCCER 12 3 5 41 25",
    "FIXTURE P1 S1 S2",
    "FIXTURE P2 S3 S4",
    "FIXTURE P3 S5 S1",
    "FIXTURE P4 S2 S3",
    "FIXTURE P5 S4 S5",
    "PREDICT P1",
    "PREDICT P2",
    "PREDICT P3",
    "PREDICT P4",
    "PREDICT P5",
    "PREDICT P1",
    "QUERY SOCCER PENDING",
    "STATS",
    "QUIT",
])

add("06_func_eval_skill", "functional", "Evaluate home win, draw and away win; duplicate evaluation guard.", [
    "TEAM H1 SOCCER 15 6 4 48 22",
    "TEAM H2 SOCCER 9 7 9 33 34",
    "FIXTURE E1 H1 H2",
    "FIXTURE E2 H2 H1",
    "FIXTURE E3 H1 H2",
    "PREDICT E1",
    "PREDICT E2",
    "PREDICT E3",
    "EVAL E1 3 0",
    "EVAL E2 1 1",
    "EVAL E3 0 2",
    "EVAL E1 3 0",
    "STATS",
    "EVAL E2 4 0",
    "STATS",
    "QUIT",
])

add("07_func_undo_replay", "functional", "Undo chain across team update, fixture, prediction and evaluation.", [
    "TEAM U1 SOCCER 6 3 9 24 33",
    "TEAM U2 SOCCER 11 5 4 36 25",
    "TEAM U1 SOCCER 13 2 3 40 18",
    "UNDO",
    "RANK 2",
    "FIXTURE UF1 U1 U2",
    "PREDICT UF1",
    "EVAL UF1 2 0",
    "UNDO",
    "UNDO",
    "PREDICT UF1",
    "EVAL UF1 1 1",
    "STATS",
    "UNDO",
    "UNDO",
    "FIXTURE UF1 U1 U2",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "QUIT",
])

add("08_func_query_filters", "functional", "Query status filters and ordering by fixture sequence.", [
    "TEAM Q1 SOCCER 5 5 5 20 20",
    "TEAM Q2 SOCCER 7 4 4 25 21",
    "FIXTURE QF9 Q1 Q2",
    "FIXTURE QF3 Q2 Q1",
    "FIXTURE QF5 Q1 Q2",
    "PREDICT QF9",
    "PREDICT QF5",
    "EVAL QF9 1 0",
    "QUERY SOCCER",
    "QUERY SOCCER ALL",
    "QUERY SOCCER PENDING",
    "QUERY SOCCER EVALUATED",
    "QUERY BASKET ALL",
    "QUERY SOCCER MAYBE",
    "STATS",
    "QUIT",
])

add("09_func_rank_order", "functional", "Ranking tie-breaks by points then goal difference then team id.", [
    "TEAM R1 SOCCER 8 3 5 30 26",
    "TEAM R2 SOCCER 9 0 7 30 26",
    "TEAM R3 SOCCER 8 3 5 25 31",
    "TEAM R4 SOCCER 8 3 5 31 25",
    "TEAM A0 SOCCER 6 9 3 24 21",
    "TEAM Z0 SOCCER 9 0 7 29 25",
    "RANK 6",
    "RANK 1",
    "RANK 0",
    "RANK 99",
    "STATS",
    "QUIT",
])

add("10_func_stats_history", "functional", "Aggregate statistics and bounded action history windows.", [
    "TEAM G1 SOCCER 4 2 6 18 24",
    "TEAM G2 SOCCER 6 5 3 22 17",
    "FIXTURE GF1 G1 G2",
    "PREDICT GF1",
    "EVAL GF1 1 2",
    "TEAM G1 SOCCER 5 2 5 21 25",
    "HISTORY 3",
    "HISTORY 1234",
    "HISTORY 0",
    "STATS",
    "QUIT",
])

add("11_edge_empty", "boundary", "Blank, whitespace and tab-only lines must produce no output.", [
    "",
    "   ",
    "\t\t",
    "",
    "   ",
])

add("12_edge_thresholds", "boundary", "Exact zero stats, zero scores, huge ratings and history/rank limits.", [
    "TEAM Z1 SOCCER 0 0 0 0 0",
    "TEAM Z2 SOCCER 1 0 0 0 0",
    "TEAM Z3 SOCCER 0 0 1 0 0",
    "FIXTURE ZF1 Z1 Z2",
    "FIXTURE ZF2 Z3 Z1",
    "PREDICT ZF1",
    "PREDICT ZF2",
    "EVAL ZF1 0 0",
    "EVAL ZF2 0 1",
    "TEAM BIG SOCCER 1000000 1000000 1000000 1000000 1000000",
    "TEAM SMALL SOCCER 0 1 0 0 0",
    "FIXTURE ZF3 BIG SMALL",
    "PREDICT ZF3",
    "RANK 0",
    "HISTORY 0",
    "STATS",
    "QUIT",
])

add("13_edge_zero_extremes", "boundary", "Negative and oversized integers rejected, positive sign and padded zeros accepted.", [
    "TEAM N1 SOCCER -1 0 0 0 0",
    "TEAM N2 SOCCER 1 -2 0 0 0",
    "TEAM N3 SOCCER 1 0 0 -3 0",
    "TEAM N4 SOCCER 1 0 0 0 999999999999",
    "TEAM N5 SOCCER +5 002 0 7 +9",
    "TEAM N6 SOCCER 0 0 0 0 0",
    "FIXTURE NF1 N5 N6",
    "PREDICT NF1",
    "EVAL NF1 007 1",
    "STATS",
    "QUIT",
])

add("14_edge_single_ties", "boundary", "Identical teams, single fixture and the resulting home edge prediction.", [
    "TEAM D1 SOCCER 4 4 4 20 20",
    "TEAM D2 SOCCER 4 4 4 20 20",
    "FIXTURE DF1 D1 D2",
    "PREDICT DF1",
    "EVAL DF1 2 2",
    "RANK 2",
    "STATS",
    "HISTORY 1",
])

add("15_cf_early_exit", "control_flow", "QUIT terminates the stream, trailing commands must not run.", [
    "TEAM L1 SOCCER 3 3 3 15 15",
    "TEAM L2 SOCCER 5 2 2 18 12",
    "FIXTURE LF1 L1 L2",
    "PREDICT LF1",
    "QUIT",
    "TEAM GHOST SOCCER 9 9 9 99 99",
    "FIXTURE LF2 L1 GHOST",
    "STATS",
])

add("16_cf_loop_control", "control_flow", "Out-of-order fixtures, duplicate guards and mid-stack rollback.", [
    "TEAM C1 SOCCER 9 2 4 28 19",
    "TEAM C2 SOCCER 6 4 5 22 21",
    "TEAM C3 SOCCER 4 3 8 17 27",
    "FIXTURE K5 C2 C3",
    "FIXTURE K2 C1 C2",
    "FIXTURE K8 C3 C1",
    "FIXTURE K5 C2 C3",
    "PREDICT K5",
    "PREDICT K2",
    "PREDICT K8",
    "EVAL K2 2 2",
    "UNDO",
    "EVAL K2 3 0",
    "QUERY SOCCER ALL",
    "RANK 3",
    "STATS",
    "QUIT",
])

add("17_err_syntax_args", "error_handling", "Wrong argument counts, unknown commands and malformed tokens.", [
    "TEAM",
    "TEAM X SOCCER 1 2",
    "TEAM X SOCCER 1 2 3 4 5 6",
    "TEAM X?Y SOCCER 1 0 0 1 0",
    "HELLO WORLD",
    "PREDICT",
    "EVAL F 1",
    "QUERY SOCCER BOGUS",
    "RANK abc",
    "HISTORY -1",
    "UNDO extra",
    "STATS extra",
    "",
    "  ",
    "QUIT",
])

add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands keep state moving.", [
    "PREDICT NOPE",
    "EVAL NOPE 1 0",
    "TEAM RT1 SOCCER 5 3 6 23 24",
    "TEAM RT2 SOCCER 8 2 4 27 19",
    "FIXTURE RF1 RT1 RT2",
    "EVAL RF1 2 0",
    "PREDICT RF1",
    "PREDICT RF1",
    "EVAL RF1 -1 0",
    "EVAL RF1 1 2",
    "EVAL RF1 1 2",
    "RANK 2",
    "STATS",
    "HISTORY 4",
    "QUIT",
])

add("21_func_form_momentum", "functional", "Evaluated results feed recent form and shift later predictions.", [
    "TEAM FM1 SOCCER 4 3 7 20 26",
    "TEAM FM2 SOCCER 7 2 5 24 21",
    "TEAM FM3 SOCCER 5 6 3 18 15",
    "FIXTURE FA1 FM1 FM2",
    "PREDICT FA1",
    "EVAL FA1 4 0",
    "FIXTURE FA2 FM1 FM3",
    "PREDICT FA2",
    "EVAL FA2 1 0",
    "FIXTURE FA3 FM2 FM3",
    "PREDICT FA3",
    "EVAL FA3 0 3",
    "FIXTURE FA4 FM3 FM1",
    "PREDICT FA4",
    "EVAL FA4 2 2",
    "FIXTURE FA5 FM2 FM1",
    "PREDICT FA5",
    "STATS",
    "QUERY SOCCER EVALUATED",
    "RANK 3",
    "QUIT",
])

add("22_func_multisport", "functional", "Multiple sports keep separate fixture views over a shared ranking table.", [
    "TEAM SC1 SOCCER 11 3 5 33 20",
    "TEAM SC2 SOCCER 7 5 7 25 24",
    "TEAM BK1 BASKET 25 4 9 240 210",
    "TEAM BK2 BASKET 18 3 17 205 199",
    "TEAM TN1 TENNIS 14 2 8 40 30",
    "TEAM TN2 TENNIS 9 1 14 33 41",
    "FIXTURE MS1 SC1 SC2",
    "FIXTURE MS2 BK1 BK2",
    "FIXTURE MS3 TN1 TN2",
    "PREDICT MS1",
    "PREDICT MS2",
    "PREDICT MS3",
    "EVAL MS1 2 1",
    "EVAL MS2 101 99",
    "QUERY SOCCER ALL",
    "QUERY BASKET PENDING",
    "QUERY TENNIS EVALUATED",
    "RANK 6",
    "STATS",
    "QUIT",
])

rng = random.Random(2026)


def stress_scale():
    lines = []
    teams = []
    buckets = {0: [], 1: [], 2: []}
    sports = ["SOCCER", "BASKET", "TENNIS"]
    for i in range(60):
        tid = "T%03d" % i
        sport = sports[i % 3]
        wins = rng.randint(0, 18)
        draws = rng.randint(0, 9)
        losses = rng.randint(0, 14)
        gf = rng.randint(0, 70)
        ga = rng.randint(0, 70)
        teams.append(tid)
        buckets[i % 3].append(tid)
        lines.append("TEAM %s %s %d %d %d %d %d" % (tid, sport, wins, draws, losses, gf, ga))
    for i in range(150):
        slot = i % 3
        pool = buckets[slot]
        home = pool[rng.randrange(len(pool))]
        away = pool[rng.randrange(len(pool))]
        if home == away:
            away = pool[(pool.index(home) + 1) % len(pool)]
        fid = "M%03d" % i
        lines.append("FIXTURE %s %s %s" % (fid, home, away))
        lines.append("PREDICT %s" % fid)
        if i % 2 == 0:
            hs = rng.randint(0, 6)
            as_ = rng.randint(0, 6)
            lines.append("EVAL %s %d %d" % (fid, hs, as_))
    for i in range(20):
        lines.append("RANK %d" % (i + 1))
        lines.append("RANK %d" % (i + 1))
        lines.append("STATS")
    lines.append("RANK 60")
    lines.append("HISTORY 40")
    return lines


add("19_stress_scale", "stress", "600+ deterministic commands: 60 teams, 150 fixtures, predictions and evaluations.", stress_scale())


def stress_churn():
    lines = []
    sports = ["SOCCER", "BASKET"]
    pool = ["S1", "S2", "S3", "S4", "S5", "S6"]
    lines.append("TEAM S1 SOCCER 9 4 5 31 25")
    lines.append("TEAM S2 SOCCER 6 6 6 26 27")
    lines.append("TEAM S3 SOCCER 12 3 3 39 19")
    lines.append("TEAM B1 BASKET 22 5 10 210 195")
    for step in range(90):
        choice = rng.randrange(10)
        if choice < 3:
            tid = "S%d" % rng.randint(1, 6)
            sport = "SOCCER"
            w = rng.randint(0, 20)
            d = rng.randint(0, 10)
            l = rng.randint(0, 12)
            gf = rng.randint(0, 60)
            ga = rng.randint(0, 60)
            lines.append("TEAM %s %s %d %d %d %d %d" % (tid, sport, w, d, l, gf, ga))
        elif choice < 5:
            fid = "C%02d" % step
            home = pool[rng.randrange(6)]
            away = pool[rng.randrange(6)]
            if home == away:
                away = pool[(pool.index(home) + 1) % 6]
            lines.append("FIXTURE %s %s %s" % (fid, home, away))
        elif choice < 7:
            lines.append("UNDO")
        elif choice < 8:
            lines.append("PREDICT C%02d" % rng.randrange(step + 1))
        elif choice < 9:
            lines.append("QUERY SOCCER %s" % ["ALL", "PENDING", "EVALUATED"][rng.randrange(3)])
        else:
            lines.append("STATS")
    lines.append("RANK 6")
    lines.append("HISTORY 25")
    lines.append("STATS")
    return lines


add("20_stress_churn", "stress", "Interleaved upserts, fixture creation, undo churn, prediction and status queries.", stress_churn())

manifest = {
    "schema_version": "2.0",
    "task_id": "p271_sportmatch_predictor",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}

with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as fh:
    json.dump(manifest, fh, indent=2)
    fh.write("\n")

print("generated %d cases" % len(CASES))
