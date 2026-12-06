"""Deterministic generator for the TimeMaster semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)
MANIFEST = []


def emit(case_id, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    in_name = case_id + ".in"
    with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
        handle.write(text)
    MANIFEST.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def stress_scale_lines():
    lines = []
    ids = []
    index = 0
    while index < 240:
        task_id = "s%03d" % index
        ids.append(task_id)
        priority = RNG.randint(1, 5)
        duration = RNG.randint(5, 120)
        slot = RNG.randint(0, 1439)
        lines.append("ADD %s load%03d %d %d %d" % (task_id, index, priority, duration, slot))
        index += 1
    for _ in range(150):
        picked = RNG.choice(ids)
        priority = RNG.randint(1, 5)
        duration = RNG.randint(5, 120)
        slot = RNG.randint(0, 1439)
        lines.append("UPDATE %s %d %d %d" % (picked, priority, duration, slot))
    reports = ["SCHEDULE", "STATS", "TOP 10", "LIST 3", "TOP 64", "LIST 1"]
    for _ in range(60):
        lines.append(RNG.choice(reports))
    for _ in range(40):
        lines.append("DEL %s" % RNG.choice(ids))
    for step in (3, 7, 1, 20):
        lines.append("UNDO %d" % step)
        lines.append("STATS")
    for _ in range(30):
        fresh = "x%03d" % RNG.randint(0, 999)
        lines.append("ADD %s extra%03d %d %d %d" % (fresh, RNG.randint(0, 999), RNG.randint(1, 5), RNG.randint(1, 60), RNG.randint(0, 1439)))
        lines.append("TOP 5")
    return lines


def churn_lines():
    lines = []
    for block in range(20):
        task_id = "c%02d" % block
        priority = 1 + (block % 5)
        duration = 10 + block
        slot = (block * 37) % 1440
        lines.append("ADD %s name%02d %d %d %d" % (task_id, block, priority, duration, slot))
        lines.append("ADD %s ghost%02d 3 30 100" % (task_id, block))
        lines.append("UPDATE %s %d %d %d" % (task_id, 6 - priority, duration + 5, (slot + 60) % 1440))
        lines.append("LIST 2")
        lines.append("TOP 3")
        lines.append("UNDO 1")
        lines.append("STATS")
        lines.append("DEL %s" % task_id)
        lines.append("UNDO 2")
        lines.append("STATS")
    lines.append("TOP 64")
    return lines


def build():
    emit(
        "01_smoke_basic",
        "smoke",
        "Insert two tasks, list them and report totals.",
        [
            "ADD a1 design 4 60 480",
            "ADD a2 review 2 30 540",
            "LIST 2",
            "STATS",
        ],
    )
    emit(
        "02_smoke_workflow",
        "smoke",
        "Full add/update/schedule/top/undo workflow.",
        [
            "ADD w1 standup 5 15 540",
            "ADD w2 coding 4 120 600",
            "UPDATE w2 5 90 570",
            "SCHEDULE",
            "TOP 2",
            "UNDO 1",
            "LIST 4",
            "STATS",
        ],
    )
    emit(
        "03_func_add_list",
        "functional",
        "Priority filter keeps the descending priority / ascending id order.",
        [
            "ADD p1 plan 1 20 100",
            "ADD p2 build 5 45 200",
            "ADD p3 test 3 35 300",
            "ADD p4 ship 5 50 400",
            "ADD p5 idle 2 15 500",
            "LIST 1",
            "LIST 3",
            "LIST 5",
        ],
    )
    emit(
        "04_func_update_delete",
        "functional",
        "Updates mutate only priority/duration/slot; deletes shrink the count.",
        [
            "ADD u1 alpha 2 30 100",
            "ADD u2 beta 3 40 200",
            "UPDATE u1 5 90 800",
            "UPDATE u2 2 70 50",
            "LIST 1",
            "DEL u1",
            "LIST 1",
            "STATS",
        ],
    )
    emit(
        "05_func_schedule_packing",
        "functional",
        "Greedy packing pushes late requests behind the running cursor.",
        [
            "ADD g1 early 3 30 100",
            "ADD g2 overlap 5 50 110",
            "ADD g3 far 4 25 900",
            "ADD g4 back 5 20 10",
            "SCHEDULE",
            "TOP 4",
            "STATS",
        ],
    )
    emit(
        "06_func_ranking_ties",
        "functional",
        "Top-K applies priority desc, duration desc then id asc.",
        [
            "ADD r1 tie 4 60 100",
            "ADD r2 tie 4 60 200",
            "ADD r3 tie 4 90 300",
            "ADD r4 tie 4 60 400",
            "ADD r5 high 5 10 500",
            "TOP 3",
            "TOP 6",
            "LIST 4",
        ],
    )
    emit(
        "07_func_undo_replay",
        "functional",
        "Undo replays inverse transitions for add, update and delete.",
        [
            "ADD h1 keep 2 20 100",
            "ADD h2 gone 4 40 200",
            "UPDATE h1 5 55 555",
            "DEL h2",
            "LIST 1",
            "UNDO 1",
            "LIST 1",
            "UNDO 1",
            "LIST 1",
            "UNDO 1",
            "STATS",
        ],
    )
    emit(
        "08_func_stats_aggregate",
        "functional",
        "Median, spread, busiest-slot ties and basis-point load.",
        [
            "ADD a1 one 1 10 100",
            "ADD a2 two 2 20 100",
            "ADD a3 three 3 60 700",
            "ADD a4 four 4 80 900",
            "STATS",
            "DEL a3",
            "STATS",
        ],
    )
    emit(
        "09_func_filter_levels",
        "functional",
        "Every legal minPriority level is scanned against the same store.",
        [
            "ADD f1 low 1 10 10",
            "ADD f2 mid 2 20 20",
            "ADD f3 mid 3 30 30",
            "ADD f4 high 4 40 40",
            "ADD f5 top 5 50 50",
            "LIST 1",
            "LIST 2",
            "LIST 3",
            "LIST 4",
            "LIST 5",
            "TOP 5",
        ],
    )
    emit(
        "10_func_cross_state",
        "functional",
        "Interleaved mutations keep schedule, ranking and analytics coherent.",
        [
            "ADD x1 a 2 30 600",
            "ADD x2 b 5 60 600",
            "SCHEDULE",
            "UPDATE x1 5 45 620",
            "SCHEDULE",
            "TOP 2",
            "DEL x2",
            "STATS",
            "UNDO 1",
            "SCHEDULE",
            "STATS",
        ],
    )
    emit(
        "11_func_topk_overcount",
        "functional",
        "K larger than the store size returns every task exactly once.",
        [
            "ADD k1 solo 3 45 300",
            "TOP 1",
            "TOP 5",
            "TOP 64",
            "LIST 5",
        ],
    )
    emit(
        "12_edge_empty",
        "boundary",
        "Whitespace-only stdin produces no output and exit code 0.",
        ["", "   ", "\t", "  \t  ", ""],
    )
    emit(
        "13_edge_thresholds",
        "boundary",
        "Exact duration/slot/priority/k boundaries and off-by-one rejects.",
        [
            "ADD e1 lo 1 1 0",
            "ADD e2 hi 5 480 1439",
            "ADD e3 bad 0 1 0",
            "ADD e4 bad 6 1 0",
            "ADD e5 bad 1 0 0",
            "ADD e6 bad 1 481 0",
            "ADD e7 bad 1 1 -1",
            "ADD e8 bad 1 1 1440",
            "LIST 5",
            "TOP 1",
            "STATS",
            "UNDO 2",
            "STATS",
        ],
    )
    emit(
        "14_edge_zero_neg_extremes",
        "boundary",
        "Signed tokens, oversized integers and leading zeros.",
        [
            "ADD z1 neg -3 -5 -10",
            "ADD z2 big 6 500 1500",
            "ADD z3 huge 9999999999 10 10",
            "ADD -bad name 1 10 10",
            "ADD z4 ok 01 0007 0000",
            "LIST 1",
            "TOP 0",
            "TOP 65",
            "UNDO 0",
            "UNDO -2",
            "UNDO 999999999",
            "STATS",
        ],
    )
    emit(
        "15_edge_single_and_ties",
        "boundary",
        "One-element median and a fully tied multiset.",
        [
            "ADD s1 only 3 40 250",
            "STATS",
            "ADD s2 t 3 40 250",
            "ADD s3 t 3 40 250",
            "STATS",
            "TOP 3",
            "SCHEDULE",
            "UNDO 3",
            "STATS",
        ],
    )
    emit(
        "16_cf_early_exit_quit",
        "control_flow",
        "QUIT stops the loop immediately; blank lines are skipped.",
        [
            "ADD q1 run 4 25 100",
            "",
            "   ",
            "STATS",
            "QUIT",
            "ADD q2 dead 1 10 10",
            "STATS",
            "LIST 1",
        ],
    )
    emit(
        "17_cf_loop_churn",
        "control_flow",
        "Forty mutations then batched undo drain the history stack.",
        [
            "ADD l01 a 1 10 100",
            "ADD l02 b 2 20 110",
            "ADD l03 c 3 30 120",
            "ADD l04 d 4 40 130",
            "ADD l05 e 5 50 140",
            "ADD l06 f 1 60 150",
            "ADD l07 g 2 70 160",
            "ADD l08 h 3 80 170",
            "ADD l09 i 4 90 180",
            "ADD l10 j 5 100 190",
            "TOP 4",
            "LIST 2",
            "SCHEDULE",
            "UPDATE l01 5 15 500",
            "UPDATE l02 4 25 510",
            "UPDATE l03 3 35 520",
            "DEL l04",
            "DEL l05",
            "DEL l06",
            "UNDO 2",
            "LIST 1",
            "UNDO 3",
            "STATS",
            "TOP 10",
            "UNDO 2",
            "STATS",
        ],
    )
    emit(
        "18_err_syntax_args",
        "error_handling",
        "Wrong arity, unknown commands and malformed words are rejected.",
        [
            "ADD",
            "ADD onlyid",
            "ADD e1 name",
            "ADD e1 name 3 20",
            "ADD e1 name 3 20 100 extra",
            "UPDATE e1 3 20",
            "DEL",
            "DEL e1 e2",
            "LIST",
            "LIST 2 3",
            "TOP",
            "TOP 2 3",
            "SCHEDULE now",
            "STATS extra",
            "UNDO",
            "FROBNICATE e1",
            "ADD bad$id name 1 10 10",
            "ADD e2 bad name 1 10 10",
            "STATS",
        ],
    )
    emit(
        "19_err_domain_recovery",
        "error_handling",
        "Duplicate, missing-id and capacity errors are followed by valid work.",
        [
            "ADD d1 one 3 30 100",
            "ADD d1 two 4 40 200",
            "UPDATE ghost 3 30 100",
            "DEL ghost",
            "UNDO 9",
            "ADD d2 two 4 40 200",
            "LIST 1",
            "UNDO 1",
            "ADD d3 three 5 50 300",
            "TOP 3",
            "STATS",
        ],
    )
    emit(
        "20_stress_scale",
        "stress",
        "Five hundred plus deterministic mutations and reports.",
        stress_scale_lines(),
    )
    emit(
        "21_stress_adversarial_churn",
        "stress",
        "Interleaved add/update/delete/undo/query churn over twenty blocks.",
        churn_lines(),
    )
    emit(
        "22_err_capacity_recovery",
        "error_handling",
        "Capacity ceiling triggers ERR FULL, then deletes and undo recover.",
        [
            "ADD c001 n001 1 10 0",
            "ADD c002 n002 2 20 1",
            "ADD c003 n003 3 30 2",
            "ADD c004 n004 4 40 3",
            "ADD c005 n005 5 50 4",
            "ADD c006 n006 1 60 5",
            "ADD c007 n007 2 70 6",
            "ADD c008 n008 3 80 7",
            "ADD c009 n009 4 90 8",
            "ADD c010 n010 5 100 9",
            "ADD c011 n011 1 110 10",
            "ADD c012 n012 2 120 11",
            "ADD c013 n013 3 130 12",
            "ADD c014 n014 4 140 13",
            "ADD c015 n015 5 150 14",
            "ADD c016 n016 1 160 15",
            "ADD c017 n017 2 170 16",
            "ADD c018 n018 3 180 17",
            "ADD c019 n019 4 190 18",
            "ADD c020 n020 5 200 19",
            "ADD c021 n021 1 210 20",
            "ADD c022 n022 2 220 21",
            "ADD c023 n023 3 230 22",
            "ADD c024 n024 4 240 23",
            "ADD c025 n025 5 250 24",
            "ADD c026 n026 1 260 25",
            "ADD c027 n027 2 270 26",
            "ADD c028 n028 3 280 27",
            "ADD c029 n029 4 290 28",
            "ADD c030 n030 5 300 29",
            "ADD c031 n031 1 310 30",
            "ADD c032 n032 2 320 31",
            "ADD c033 n033 3 330 32",
            "ADD c034 n034 4 340 33",
            "ADD c035 n035 5 350 34",
            "ADD c036 n036 1 360 35",
            "ADD c037 n037 2 370 36",
            "ADD c038 n038 3 380 37",
            "ADD c039 n039 4 390 38",
            "ADD c040 n040 5 400 39",
            "ADD c041 n041 1 410 40",
            "ADD c042 n042 2 420 41",
            "ADD c043 n043 3 430 42",
            "ADD c044 n044 4 440 43",
            "ADD c045 n045 5 450 44",
            "ADD c046 n046 1 460 45",
            "ADD c047 n047 2 470 46",
            "ADD c048 n048 3 480 47",
            "ADD c049 n049 4 10 48",
            "ADD c050 n050 5 20 49",
            "ADD c051 n051 1 30 50",
            "ADD c052 n052 2 40 51",
            "ADD c053 n053 3 50 52",
            "ADD c054 n054 4 60 53",
            "ADD c055 n055 5 70 54",
            "ADD c056 n056 1 80 55",
            "ADD c057 n057 2 90 56",
            "ADD c058 n058 3 100 57",
            "ADD c059 n059 4 110 58",
            "ADD c060 n060 5 120 59",
            "ADD c061 n061 1 130 60",
            "ADD c062 n062 2 140 61",
            "ADD c063 n063 3 150 62",
            "ADD c064 n064 4 160 63",
            "ADD c065 overflow 5 170 64",
            "LIST 4",
            "DEL c064",
            "ADD c065 fresh 5 170 64",
            "UNDO 1",
            "UNDO 1",
            "STATS",
            "TOP 3",
        ],
    )


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    build()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p104_timemaster",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(MANIFEST))


if __name__ == "__main__":
    main()
