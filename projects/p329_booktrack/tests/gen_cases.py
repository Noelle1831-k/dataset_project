#!/usr/bin/env python3
"""Generate deterministic BookTrack semantic-preservation cases and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 2026

CASES_DATA = []


def add(case_id, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    CASES_DATA.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")


add(
    "01_smoke_basic", "smoke", "Create, progress, list, and summarize two books.",
    [
        "ADD b1 Alpha 100 fiction 50",
        "ADD b2 Beta 200 history 20",
        "LOG b1 40",
        "LOG b2 200",
        "LIST",
        "LIST TOP 2",
        "STATS",
    ],
)

add(
    "02_smoke_workflow", "smoke", "End-to-end workflow with edit, delete, goal, and undo.",
    [
        "ADD w1 Atlas 300 reference 80",
        "ADD w2 Beacon 160 memoir 35",
        "LOG w1 120",
        "LOG w2 160",
        "EDIT w2 PRIORITY 90",
        "STATS GOAL 500",
        "LIST STATUS read",
        "DEL w1",
        "UNDO",
        "LIST",
    ],
)

add(
    "03_func_crud_and_progress", "functional", "Exercise add, progress, edit, delete, and restore.",
    [
        "ADD c1 Cedar 220 nature 55",
        "ADD c2 Delta 350 science 75",
        "LOG c1 40",
        "LOG c1 180",
        "LOG c1 7",
        "EDIT c1 TITLE CedarRevised",
        "EDIT c1 GENRE ecology",
        "EDIT c1 TOTAL 120",
        "LIST c1",
        "DEL c2",
        "UNDO",
        "LIST",
    ],
)

add(
    "04_func_status_paths", "functional", "All three derived statuses and repeated progress.",
    [
        "ADD p1 First 90 poetry 10",
        "ADD p2 Second 500 biography 60",
        "ADD p3 Third 75 essays 30",
        "LOG p2 1",
        "LOG p2 249",
        "LOG p2 250",
        "LOG p3 75",
        "LIST STATUS all",
        "LIST STATUS unread",
        "LIST STATUS reading",
        "LIST STATUS read",
    ],
)

add(
    "05_func_ranking_ties", "functional", "Ranking by progress, then priority, then id.",
    [
        "ADD r1 Rookie 100 sports 99",
        "ADD r2 Runner 200 sports 80",
        "ADD r3 Racer 200 sports 80",
        "ADD r4 Read 50 classic 5",
        "LOG r1 25",
        "LOG r2 50",
        "LOG r3 50",
        "LOG r4 50",
        "LIST TOP 4",
        "LIST TOP 2",
    ],
)

add(
    "06_func_undo_chain", "functional", "Nested undo snapshots restore progressively older states.",
    [
        "ADD u1 U1 100 art 40",
        "ADD u2 U2 200 art 60",
        "LOG u1 30",
        "EDIT u2 PRIORITY 95",
        "DEL u1",
        "STATS GOAL 1000",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST",
    ],
)

add(
    "07_func_edit_goal", "functional", "Edit each field, clamp progress, and replace goals.",
    [
        "ADD e1 Edit 400 drama 12",
        "LOG e1 390",
        "EDIT e1 TOTAL 300",
        "LIST e1",
        "EDIT e1 PRIORITY 100",
        "EDIT e1 GENRE theatre",
        "EDIT e1 TITLE Edited",
        "STATS GOAL 600",
        "STATS",
        "STATS GOAL 0",
        "STATS",
    ],
)

add(
    "08_func_filters", "functional", "Genre and status filters intersect command state.",
    [
        "ADD f1 F1 120 scifi 70",
        "ADD f2 F2 90 scifi 20",
        "ADD f3 F3 200 history 50",
        "ADD f4 F4 300 scifi 90",
        "LOG f1 120",
        "LOG f3 50",
        "LOG f4 15",
        "LIST GENRE scifi",
        "LIST STATUS reading",
        "LIST STATUS read",
        "LIST STATUS unread",
        "LIST GENRE missing",
    ],
)

add(
    "09_func_recommend", "functional", "Recommendation weights favor finished reading volume.",
    [
        "ADD a1 A1 100 scifi 1",
        "ADD a2 A2 600 history 90",
        "ADD a3 A3 80 scifi 4",
        "ADD a4 A4 50 poetry 2",
        "LOG a1 100",
        "LOG a2 300",
        "LOG a3 80",
        "EDIT a4 PRIORITY 100",
        "STATS",
        "STATS GOAL 1000",
    ],
)

add(
    "10_func_cross_state", "functional", "Interleaved commands preserve identities and derived values.",
    [
        "ADD x1 X1 250 fiction 25",
        "ADD x2 X2 250 fiction 25",
        "LOG x1 125",
        "EDIT x2 GENRE mystery",
        "LOG x2 125",
        "DEL x1",
        "ADD x1 X1B 400 mystery 70",
        "LOG x1 200",
        "LIST",
        "LIST TOP 5",
        "STATS",
        "UNDO",
        "LIST TOP 5",
    ],
)

add(
    "11_edge_empty", "boundary", "Empty and whitespace-only input exits cleanly.",
    ["", "   ", "\t", "QUIT"],
)

add(
    "12_edge_thresholds", "boundary", "Exact range and status thresholds, including just-over errors.",
    [
        "ADD t1 One 1 z 0",
        "LOG t1 1",
        "ADD t2 Near 100 z 100",
        "LOG t2 99",
        "LOG t2 1",
        "LOG t2 1",
        "ADD t3 Max 1000000 y 100",
        "LOG t3 1000000",
        "LIST TOP 1000",
        "STATS GOAL 10000000",
        "EDIT t2 PRIORITY 0",
        "EDIT t2 TOTAL 1",
        "LIST t2",
    ],
)

add(
    "13_edge_zero_neg_extremes", "boundary", "Zero and negative values are rejected, then valid extremes recover.",
    [
        "ADD z1 Zero 0 zero 0",
        "ADD z2 Neg -5 zero 0",
        "ADD z3 Bad 50 zero -1",
        "ADD z4 Good 50 zero 0",
        "LOG z4 0",
        "LOG z4 -3",
        "LOG z4 1",
        "EDIT z4 PRIORITY 101",
        "EDIT z4 TOTAL 0",
        "STATS GOAL -1",
        "ADD max Maximum 1000000 genre 100",
        "LOG max 999999",
        "STATS GOAL 10000000",
        "LIST TOP 1",
    ],
)

add(
    "14_edge_single_and_ties", "boundary", "One-book state and fully tied ranking keys.",
    [
        "ADD s1 Solo 100 same 50",
        "LOG s1 50",
        "LIST",
        "LIST TOP 1",
        "STATS",
        "ADD s2 Solo2 100 same 50",
        "ADD s3 Solo3 100 same 50",
        "ADD s4 Solo4 100 same 50",
        "LOG s2 50",
        "LOG s3 50",
        "LOG s4 50",
        "LIST TOP 4",
    ],
)

add(
    "15_cf_early_exits", "control_flow", "Guard clauses reject malformed commands before state changes.",
    [
        "ADD q1 Valid 100 genre 10",
        "ADD q2",
        "LOG q1",
        "LOG missing 5",
        "LIST STATUS bad",
        "EDIT q1 FIELD value",
        "STATS GOAL",
        "UNDO",
        "STATS",
        "LOG q1 100",
        "LOG q1 1",
        "LIST",
    ],
)

add(
    "16_cf_loop_continue_break", "control_flow", "Many alternating updates exercise loops and status branching.",
    [
        "ADD l1 A 10 g 1",
        "ADD l2 B 20 g 2",
        "ADD l3 C 30 h 3",
        "ADD l4 D 40 h 4",
        "LOG l1 1",
        "LOG l2 19",
        "LOG l3 30",
        "LOG l4 1",
        "LOG l1 9",
        "LOG l2 1",
        "LIST STATUS unread",
        "LIST STATUS reading",
        "LIST STATUS read",
        "LIST GENRE g",
        "LIST TOP 3",
        "STATS GOAL 50",
        "UNDO",
        "STATS",
        "UNDO",
        "LIST TOP 4",
    ],
)

add(
    "17_err_syntax_args", "error_handling", "Syntax and numeric parse failures followed by valid recovery.",
    [
        "BOGUS",
        "ADD",
        "ADD e1 Only 100 genre",
        "ADD e2 Title abc genre 10",
        "ADD e3 Title 100 genre ten",
        "LOG e1",
        "LOG e1 1x",
        "EDIT e1 TOTAL 2 3",
        "LIST TOP",
        "LIST STATUS",
        "STATS GOAL x",
        "ADD ok Okay 100 genre 10",
        "LOG ok 10",
        "LIST",
    ],
)

add(
    "18_err_domain_recovery", "error_handling", "Duplicate, missing, finished, field, and status domain errors.",
    [
        "ADD d1 Dup 100 genre 10",
        "ADD d1 Again 200 genre 20",
        "DEL missing",
        "LOG missing 5",
        "LOG d1 100",
        "LOG d1 1",
        "EDIT d1 UNKNOWN value",
        "EDIT missing PRIORITY 5",
        "EDIT d1 PRIORITY 200",
        "ADD d2 Fine 200 genre 50",
        "LOG d2 60",
        "EDIT d2 TOTAL 30",
        "LIST",
        "UNDO",
        "LIST",
    ],
)

rng = random.Random(SEED)
stress = []
genres = ["fiction", "history", "science", "poetry", "reference", "art"]
for index in range(180):
    stress.append(
        "ADD s%03d T%03d %d %s %d"
        % (index, index, 60 + (index * 37) % 941, genres[index % len(genres)], index % 101)
    )
for index in range(160):
    stress.append("LOG s%03d %d" % (index % 180, 1 + (index * 11) % 220))
for index in range(110):
    book = rng.randrange(180)
    stress.append("EDIT s%03d PRIORITY %d" % (book, rng.randrange(101)))
for index in range(60):
    stress.append(
        ["LIST", "LIST STATUS reading", "LIST STATUS read", "LIST GENRE scifi", "LIST TOP 8"][index % 5]
    )
for index in range(40):
    stress.append("STATS" if index % 4 else "STATS GOAL %d" % (1000 + index * 25))
for index in range(80):
    stress.append("UNDO")
add("19_stress_scale", "stress", "Six hundred thirty deterministic commands over 180 books.", stress)

rng = random.Random(SEED + 1)
churn = []
for index in range(70):
    churn.append(
        "ADD c%03d C%03d %d %s %d"
        % (index, index, 50 + (index * 29) % 451, genres[index % len(genres)], (index * 7) % 101)
    )
for index in range(460):
    book = rng.randrange(100)
    kind = index % 11
    if kind in (0, 1, 2):
        churn.append("LOG c%03d %d" % (book, 1 + rng.randrange(90)))
    elif kind == 3:
        churn.append("EDIT c%03d PRIORITY %d" % (book, rng.randrange(101)))
    elif kind == 4:
        churn.append("EDIT c%03d TOTAL %d" % (book, 40 + rng.randrange(600)))
    elif kind == 5:
        churn.append("DEL c%03d" % book)
    elif kind == 6:
        churn.append("UNDO")
    elif kind == 7:
        churn.append("LIST TOP %d" % (1 + rng.randrange(9)))
    elif kind == 8:
        churn.append("LIST STATUS %s" % ["all", "unread", "reading", "read"][rng.randrange(4)])
    elif kind == 9:
        churn.append("STATS GOAL %d" % (rng.randrange(1, 5000)))
    else:
        churn.append("LIST GENRE %s" % genres[rng.randrange(len(genres))])
add("20_stress_adversarial_churn", "stress", "Five hundred thirty churn commands mix mutations, undo, and queries.", churn)


manifest = {
    "schema_version": "2.0",
    "task_id": "p329_booktrack",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES_DATA,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(CASES_DATA))
