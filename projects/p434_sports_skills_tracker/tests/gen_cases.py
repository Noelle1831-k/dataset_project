"""Deterministic generator for the 20-case semantic preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
SEED = 2026


def blankish():
    return ["", "   ", "\t\t", "  \t  "]


def smoke_basic():
    return [
        "ADD srv1 serve tennis 4 120",
        "ADD srv2 backhand tennis 6 90",
        "LOG srv1 12 35",
        "LOG srv2 8 20",
        "LIST",
        "STATS",
    ]


def smoke_workflow():
    return [
        "ADD jump longjump track 5 150",
        "LOG jump 20 45",
        "SET jump target 60",
        "LOG jump 10 30",
        "TOP 2",
        "LIST track",
        "SEARCH jump",
        "UNDO",
        "STATS",
        "DEL jump",
        "UNDO",
        "STATS",
        "QUIT",
    ]


def func_add_list():
    return [
        "ADD b01 dribble soccer 3 80",
        "ADD b02 sprint fitness 2 40",
        "ADD a01 putt golf 4 60",
        "ADD a02 chip golf 7 25",
        "LIST",
        "LIST golf",
        "LIST tennis",
        "STATS",
        "SEARCH golf",
        "ADD a02 chip golf 1 25",
        "STATS",
    ]


def func_log_progress():
    return [
        "ADD p1 aims archery 3 37",
        "LOG p1 12 9",
        "LOG p1 5 7",
        "LOG p1 2 21",
        "STATS",
        "LIST",
        "ADD p2 serve tennis 1 1000",
        "LOG p2 60 333",
        "LOG p2 40 667",
        "TOP 2",
        "ADD p3 tiny core 2 1",
        "LOG p3 1 1",
        "LOG p3 1 0",
        "LIST",
        "STATS",
    ]


def func_set_fields():
    return [
        "ADD s1 push core 2 50",
        "ADD s2 pull core 5 80",
        "ADD s3 squat legs 8 30",
        "SET s1 difficulty 9",
        "SET s2 target 25",
        "SET s3 status paused",
        "SET s1 status done",
        "LOG s2 7 10",
        "LIST",
        "STATS",
        "SET s3 target 10",
        "LOG s3 4 25",
        "TOP 5",
        "LIST legs",
        "STATS",
    ]


def func_top_tiebreak():
    lines = [
        "ADD aa alpha core 3 100",
        "ADD bb bravo core 3 100",
        "ADD cc charlie core 3 100",
        "ADD dd delta core 3 100",
    ]
    lines.append("LOG cc 5 40")
    lines.append("LOG cc 2 10")
    lines.append("LOG aa 6 35")
    lines.append("LOG aa 3 15")
    lines.append("LOG bb 4 30")
    lines.append("LOG bb 6 20")
    lines.append("LOG dd 7 25")
    lines.append("LOG dd 5 25")
    lines.append("TOP 10")
    lines.append("TOP 2")
    return lines


def func_top_category():
    return [
        "ADD m1 serve tennis 2 45",
        "ADD m2 smash tennis 5 60",
        "ADD f1 pass soccer 3 60",
        "ADD f2 tackle soccer 6 30",
        "LOG m1 5 20",
        "LOG m2 4 30",
        "LOG f1 8 25",
        "LOG f2 6 20",
        "TOP 3 tennis",
        "TOP 100",
        "TOP 2 soccer",
        "TOP 1 cycling",
        "TOP 1 zzz",
        "LIST soccer",
    ]


def func_undo_replay():
    return [
        "ADD u1 vault gym 4 40",
        "LOG u1 6 12",
        "SET u1 target 20",
        "DEL u1",
        "LIST",
        "UNDO",
        "LIST",
        "UNDO",
        "LOG u1 1 9",
        "TOP 2",
        "UNDO",
        "UNDO",
        "LIST",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
    ]


def func_search_categories():
    return [
        "ADD t1 tennis_serve tennis 3 50",
        "ADD t2 tennis_smash tennis 7 40",
        "ADD c1 cardio_run fitness 2 30",
        "ADD c2 core_hold fitness 4 30",
        "ADD x1 agility_ladder agility 5 20",
        "SEARCH tennis",
        "SEARCH _",
        "SEARCH fitness",
        "SEARCH Tennis",
        "SEARCH ladder",
        "SEARCH nomatch",
        "SEARCH core",
    ]


def func_stats_median():
    return [
        "ADD q1 one core 1 100",
        "ADD q2 two core 1 100",
        "ADD q3 three core 1 100",
        "ADD q4 four core 1 100",
        "LOG q1 1 10",
        "LOG q2 1 20",
        "LOG q3 1 30",
        "LOG q4 1 45",
        "STATS",
        "SET q2 status paused",
        "SET q4 status done",
        "STATS",
        "ADD q5 five core 1 100",
        "LOG q5 1 60",
        "STATS",
        "DEL q1",
        "STATS",
        "DEL q5",
        "STATS",
        "TOP 100",
    ]


def edge_empty():
    return blankish() + ["QUIT"] + blankish()


def edge_thresholds():
    return [
        "ADD d1 drill core 1 1",
        "LOG d1 1 0",
        "LOG d1 1 1",
        "ADD d9 drill core 9 999999",
        "ADD d10 drill core 10 1000000",
        "ADD d11 drill core 11 1000000",
        "ADD d0 drill core 0 1000000",
        "ADD t1 drill core 1 0",
        "ADD t2 drill core 1 1000001",
        "LOG d1 1000 1000",
        "LOG d1 1001 1000",
        "LOG d1 1000 1001",
        "LOG d1 0 5",
        "TOP 1",
        "TOP 100",
        "TOP 101",
        "TOP 0",
        "TOP -2",
        "SET d1 difficulty 10",
        "SET d1 difficulty 11",
        "SET d1 target 1000000",
        "SET d1 target 1000001",
        "LOG d9 1 99",
        "LOG d9 1 1",
        "ADD e1 exact core 1 100",
        "LOG e1 1 99",
        "LOG e1 1 1",
        "LOG e1 1 0",
        "LIST",
    ]


def edge_zero_neg_extremes():
    return [
        "ADD z1 zero core 1 100",
        "LOG z1 1 0",
        "LOG z1 5 0",
        "STATS",
        "ADD n1 neg core -1 50",
        "LOG n1 -5 10",
        "LOG n1 5 -10",
        "SET n1 target -3",
        "SET n1 target -0",
        "LOG z1 -0 7",
        "LOG z1 007 8",
        "LOG z1 +5 8",
        "LOG z1 1e3 8",
        "SET z1 target 007",
        "LOG z1 5 9999999999999999",
        "ADD big1 bigvalue bigcat 9999999999999999 10",
        "ADD a123456789012345678901234567890 name cat 2 10",
        "ADD a1234567890123456789012345678901 name cat 2 10",
        "LOG z1 3 7",
        "TOP 100",
        "LIST",
        "STATS",
    ]


def edge_single_and_ties():
    return [
        "ADD solo alone core 5 40",
        "LOG solo 3 40",
        "STATS",
        "TOP 100",
        "ADD Zed tie core 4 100",
        "ADD alpha tie core 4 100",
        "ADD a_b tie core 4 100",
        "ADD A_1 tie core 4 100",
        "LOG Zed 2 15",
        "LOG alpha 2 15",
        "LOG a_b 2 15",
        "LOG A_1 2 15",
        "TOP 4",
        "TOP 2",
        "STATS",
        "SEARCH tie",
        "LIST",
    ]


def cf_early_exits():
    return [
        "QUIT now",
        "ADD e1 alpha core 2 20",
        "LOG e1 3 7",
        "BOGUS",
        "LOG e1 2 6",
        "TOP 1",
        "QUIT",
        "ADD ghost ghost core 1 1",
        "LOG ghost 1 1",
        "LIST",
    ]


def cf_loop_continue_break():
    lines = ["ADD c1 drill core 2 30"]
    good = 0
    for i in range(1, 25):
        if i % 4 == 0:
            lines.append("LOG c1 bad 2")
        elif i % 4 == 1:
            lines.append("LOG c1 0 2")
        elif i % 4 == 2:
            lines.append("LOG c1 %d %d" % (i, i % 3))
            good += 1
        else:
            lines.append("LOG c1 %d %d" % (i, i))
            good += 1
    lines.extend(
        [
            "SET c1 nope 5",
            "SET c2 target 10",
            "LOG c1 1 1",
            "LIST",
            "TOP 3",
            "STATS",
            "SEARCH drill",
            "ADD c2 drill core 1 10",
            "LOG c2 2 3",
            "STATS",
        ]
    )
    return lines


def err_syntax_args():
    return [
        "BOGUS",
        "add x y z 1 1",
        "ADD",
        "ADD a b 1 2",
        "ADD a b c d 5",
        "LOG",
        "LOG a 5",
        "LOG a 5 5 5",
        "DEL",
        "DEL bad-id!",
        "SET",
        "SET a",
        "UNDO 1",
        "TOP",
        "TOP x",
        "TOP 0",
        "TOP 101",
        "LIST a b",
        "SEARCH",
        "STATS 1",
        "ADD ok1 name cat 2 30",
        "LOG ok1 4 12",
        "STATS",
        "QUIT",
    ]


def err_domain_recovery():
    return [
        "ADD d1 drill core 5 50",
        "ADD d1 other core 2 10",
        "LOG nope 3 4",
        "SET nope difficulty 3",
        "SET d1 weight 4",
        "SET d1 status idle",
        "SET d1 target 0",
        "UNDO",
        "UNDO",
        "LOG d1 5 10",
        "ADD d1 drill core 5 50",
        "LOG d1 5 10",
        "DEL d1",
        "DEL d1",
        "UNDO",
        "UNDO",
        "STATS",
        "ADD d2 drill core 3 20",
        "SET d2 status done",
        "SET d2 status paused",
        "SET d2 status ACTIVE",
        "LIST",
    ]


def stress_scale():
    rnd = random.Random(SEED)
    cats = ["tennis", "soccer", "fitness", "track", "golf", "gym"]
    lines = []
    for i in range(1, 141):
        lines.append(
            "ADD k%03d skill%03d %s %d %d"
            % (i, i, cats[i % len(cats)], 1 + (i % 10), 20 + (i % 9) * 70)
        )
    for i in range(1, 141):
        rows = rnd.randint(1, 5)
        for r in range(rows):
            reps = rnd.randint(1, 1000)
            pts = rnd.randint(0, 1000)
            lines.append("LOG k%03d %d %d" % (i, reps, pts))
    for i in range(0, 60):
        target = 1 + rnd.randint(0, 3000)
        lines.append("SET k%03d target %d" % (1 + (i % 140), target))
        lines.append("SET k%03d status %s" % (1 + ((i * 3) % 140), ["active", "paused", "done"][i % 3]))
    lines.append("TOP 25")
    lines.append("TOP 10 fitness")
    lines.append("LIST")
    lines.append("LIST soccer")
    lines.append("SEARCH skill1")
    lines.append("STATS")
    lines.append("TOP 100")
    lines.append("LIST track")
    lines.append("STATS")
    return lines


def stress_churn():
    rnd = random.Random(SEED + 1)
    lines = []
    live = []
    for i in range(1, 41):
        lines.append("ADD c%02d churn%02d core %d %d" % (i, i, 1 + i % 10, 50 + i * 10))
        live.append("c%02d" % i)
    for step in range(430):
        pick = rnd.randint(0, 9)
        sid = "c%02d" % rnd.randint(1, 60)
        if pick <= 2:
            lines.append("LOG %s %d %d" % (sid, rnd.randint(1, 200), rnd.randint(0, 300)))
        elif pick == 3:
            lines.append("SET %s target %d" % (sid, rnd.randint(1, 900)))
        elif pick == 4:
            lines.append("DEL %s" % sid)
        elif pick == 5:
            lines.append("UNDO")
        elif pick == 6:
            lines.append("TOP %d" % rnd.randint(1, 12))
        elif pick == 7:
            lines.append("LIST")
        elif pick == 8:
            lines.append("STATS")
        else:
            lines.append("SEARCH churn")
        if step % 11 == 0:
            lines.append("UNDO")
    lines.append("TOP 20")
    lines.append("STATS")
    lines.append("LIST")
    lines.append("STATS")
    return lines


CASES = [
    ("01_smoke_basic", "smoke", "Two adds, two logs, list and stats.", smoke_basic),
    ("02_smoke_workflow", "smoke", "Add, log, set, rank, search, undo, delete journey.", smoke_workflow),
    ("03_func_add_list", "functional", "Cross-category adds and filtered lists.", func_add_list),
    ("04_func_log_progress", "functional", "Progress floors and 100 percent clamp.", func_log_progress),
    ("05_func_set_fields", "functional", "Difficulty, target and status transitions.", func_set_fields),
    ("06_func_top_tiebreak", "functional", "Multi-key ranking with reps and id ties.", func_top_tiebreak),
    ("07_func_top_category", "functional", "Top-K with category filters and empty filter.", func_top_category),
    ("08_func_undo_replay", "functional", "Undo replay of add, log, set and delete.", func_undo_replay),
    ("09_func_search_categories", "functional", "Case-sensitive substring search.", func_search_categories),
    ("10_func_stats_median", "functional", "Lower median, floor averages and active counts.", func_stats_median),
    ("11_edge_empty", "boundary", "Blank and whitespace-only input with quit.", edge_empty),
    ("12_edge_thresholds", "boundary", "Exact ranges for difficulty, target, reps, points and K.", edge_thresholds),
    ("13_edge_zero_neg_extremes", "boundary", "Zero, negative, oversized and odd numeric tokens.", edge_zero_neg_extremes),
    ("14_edge_single_and_ties", "boundary", "Single entity plus ASCII id tie ordering.", edge_single_and_ties),
    ("15_cf_early_exits", "control_flow", "Quit early exit with ignored trailing commands.", cf_early_exits),
    ("16_cf_loop_continue_break", "control_flow", "Alternating invalid and valid log lines keep looping.", cf_loop_continue_break),
    ("17_err_syntax_args", "error_handling", "Syntax and arity errors followed by recovery.", err_syntax_args),
    ("18_err_domain_recovery", "error_handling", "Domain errors with undo and re-add recovery.", err_domain_recovery),
    ("19_stress_scale", "stress", "140 skills, layered logs, sets and aggregate scans.", stress_scale),
    ("20_stress_adversarial_churn", "stress", "Interleaved logging, deletion, undo and reporting.", stress_churn),
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p434_sports_skills_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, builder in CASES:
        lines = builder()
        body = "\n".join(lines)
        if body != "":
            body += "\n"
        with open(os.path.join(CASES_DIR, cid + ".in"), "w", encoding="utf-8") as fh:
            fh.write(body)
        timeout = 4000 if tag == "stress" else 2000
        manifest["cases"].append(
            {
                "id": cid,
                "tag": tag,
                "in_file": "cases/%s.in" % cid,
                "out_file": "cases/%s.out" % cid,
                "expected_exit_code": 0,
                "timeout_ms": timeout,
                "description": desc,
            }
        )
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
