"""Deterministic generator for the FamilyMusicJam case suite (22 cases)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
INSTS = ["piano", "drums", "guitar", "bass", "flute", "strings"]
CASES = []


def add_case(cid, tag, body, desc, timeout=2000):
    if not body.endswith("\n"):
        body = body + "\n"
    path = os.path.join(CASES_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": timeout,
            "description": desc,
        }
    )


def build_scale(seed=2026):
    rng = random.Random(seed)
    lines = []
    for i in range(300):
        tid = "s%04d" % (i + 1)
        inst = INSTS[i % 6]
        tempo = 40 + (i * 7) % 201
        start = (i * 137) % 60000
        dur = 100 + (i * 89) % 5000
        vol = rng.randint(0, 100)
        muted = 1 if i % 11 == 0 else 0
        lines.append("ADD %s %s %d %d %d %d %d" % (tid, inst, tempo, start, dur, vol, muted))
    for i in range(150):
        tid = "s%04d" % (1 + (i * 2) % 300)
        tempo = 40 + (i * 17) % 201
        lines.append("SET %s tempo %d" % (tid, tempo))
    for i in range(30):
        tid = "s%04d" % (261 + i)
        lines.append("DEL %s" % tid)
        if i % 2 == 0:
            lines.append("UNDO")
    for i in range(15):
        inst = INSTS[i % 6]
        lines.append("LIST %s %s %d" % (inst, ["id", "tempo", "duration", "score"][i % 4], 10 + i))
    for i in range(8):
        lines.append("STATS")
    for i in range(3):
        lines.append("MIX")
    for i in range(10):
        lines.append("ADD z%04d flute %d %d %d" % (i, 40 + i * 5, i * 1000, 1000 + i * 20))
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def build_churn(seed=2026):
    rng = random.Random(seed)
    ids = ["k%03d" % i for i in range(1, 41)]
    lines = []
    for i in range(400):
        op = i % 10
        tid = ids[(i * 11) % 40]
        if op in (0, 1, 2, 3):
            inst = INSTS[(i * 5) % 6]
            tempo = 40 + (i * 23) % 201
            start = (i * 91) % 30000
            dur = 100 + rng.randint(0, 2499)
            lines.append("ADD %s %s %d %d %d" % (tid, inst, tempo, start, dur))
        elif op in (4, 5):
            lines.append("SET %s tempo %d" % (tid, 40 + (i * 19) % 201))
        elif op == 6:
            lines.append("DEL %s" % tid)
        elif op == 7:
            lines.append("UNDO")
        elif op == 8:
            lines.append("LIST * score 4")
        else:
            if i % 50 == 9:
                lines.append("MIX")
            else:
                lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def main():
    os.makedirs(CASES_DIR, exist_ok=True)

    add_case(
        "01_smoke_basic",
        "smoke",
        """ADD a1 piano 120 0 4000
ADD b2 drums 90 2000 3000 55
ADD c3 guitar 140 5000 2000 80 1
LIST
STATS
QUIT""",
        "Three clips, full listing and session statistics.",
    )

    add_case(
        "02_smoke_workflow",
        "smoke",
        """ADD a1 piano 100 0 2000
SET a1 tempo 150
DEL a1
UNDO
UNDO
LIST * score
QUIT""",
        "Create, update, delete and two-step undo restore the original clip.",
    )

    add_case(
        "03_func_add_defaults",
        "functional",
        """ADD p1 piano 60 0 1000
ADD p2 drums 240 0 1000 100
ADD p3 guitar 120 1000 2000 40 1
ADD p4 bass 90 3000 1500
ADD p5 flute 200 4500 500
ADD p6 strings 111 5000 600
LIST
STATS
QUIT""",
        "Optional volume/muted defaults across all six instruments.",
    )

    add_case(
        "04_func_set_fields",
        "functional",
        """ADD q1 piano 100 0 1000
SET q1 instrument strings
SET q1 tempo 240
SET q1 start 60000
SET q1 duration 30000
SET q1 volume 100
SET q1 muted 1
LIST
STATS
SET q1 muted 0
STATS
QUIT""",
        "Every mutable field changed once, with score delta on mute toggle.",
    )

    add_case(
        "05_func_delete_and_missing",
        "functional",
        """ADD r1 piano 120 0 1000
ADD r2 bass 130 1000 1000
ADD r3 drums 140 2000 1000
DEL r2
LIST
DEL r2
SET r2 tempo 100
DEL r9
UNDO
LIST
QUIT""",
        "Delete removes a clip; repeated delete and set on it report MISSING.",
    )

    add_case(
        "06_func_undo_chain",
        "functional",
        """ADD u1 piano 100 0 1000
ADD u2 drums 110 0 2000
ADD u3 bass 120 0 3000
SET u1 tempo 200
SET u3 duration 500
DEL u2
UNDO
UNDO
UNDO
UNDO
UNDO
UNDO
UNDO
LIST
STATS
QUIT""",
        "Eight undos walk the mutation stack back to an empty store.",
    )

    add_case(
        "07_func_list_filter",
        "functional",
        """ADD f1 piano 90 0 1000
ADD f2 drums 100 0 1000
ADD f3 guitar 110 0 1000
ADD f4 piano 120 0 2000
ADD f5 bass 130 0 1000 50 1
LIST piano
LIST drums
LIST strings
LIST *
LIST * id 2
QUIT""",
        "Instrument predicate filtering plus unfiltered and limited scans.",
    )

    add_case(
        "08_func_sort_ties",
        "functional",
        """ADD t3 piano 120 0 1000 70
ADD t1 drums 120 0 1000 70
ADD t2 guitar 120 0 1000 70
ADD t9 bass 90 0 1000 70
ADD t5 flute 120 0 2000 70
LIST * tempo
LIST * duration
LIST * score
LIST * score 2
LIST * tempo 3
QUIT""",
        "Equal primary keys must tie-break by ascending clip id.",
    )

    add_case(
        "09_func_mix_packing",
        "functional",
        """ADD m1 piano 120 0 4000
ADD m2 drums 120 1000 3000
ADD m3 bass 120 4000 2000
ADD m4 guitar 120 2000 2000
ADD m5 flute 120 6000 1000
ADD m6 strings 120 6000 1000
MIX
DEL m2
MIX
QUIT""",
        "Greedy first-fit lane packing with exact-touch and equal starts.",
    )

    add_case(
        "10_func_stats_aggregates",
        "functional",
        """ADD g1 piano 100 0 1000
ADD g2 drums 150 0 3000
ADD g3 guitar 200 0 2000
ADD g4 bass 250 0 4000
STATS
DEL g4
STATS
ADD g5 flute 90 0 700 10 1
STATS
QUIT""",
        "Odd/even lower-median, floor mean tempo and muted accounting.",
    )

    add_case("11_edge_empty", "boundary", "\n\n   \n\t\n \n", "Whitespace-only input yields no output.")

    add_case(
        "12_edge_thresholds",
        "boundary",
        """ADD b1 piano 40 0 100
ADD b2 piano 240 120000 30000
ADD b3 piano 39 0 100
ADD b4 piano 241 0 100
ADD b5 piano 40 0 99
ADD b6 piano 40 0 30001
ADD b7 piano 40 -1 100
ADD b8 piano 40 120001 100
ADD b9 piano 40 0 100 0
ADD ba piano 40 0 100 100
ADD bb piano 40 0 100 101
ADD bc piano 40 0 100 50 0
ADD bd piano 40 0 100 50 1
ADD be piano 40 0 100 50 2
LIST
STATS
QUIT""",
        "Exact inclusive bounds versus one-step-out-of-range values.",
    )

    add_case(
        "13_edge_zero_neg_extremes",
        "boundary",
        """ADD n1 piano 0 0 100
ADD n2 piano -5 0 100
ADD n3 piano 40 -0 100
ADD n4 piano 40 0 -1
ADD n5 piano 40 0 100 -1
ADD n6 piano 40 0 100 +5
ADD n7 piano 40 0 100 007
ADD n8 piano 40 0 100 1e3
ADD n9 piano 40 0 100 1234567890
ADD na piano 40 0 100 -2147483648
LIST
STATS
QUIT""",
        "Zero, negative, signed and over-long numeric tokens.",
    )

    add_case(
        "14_edge_single_and_ties",
        "boundary",
        """ADD o1 piano 40 0 100
LIST
STATS
MIX
LIST * score
ADD o1 piano 40 0 100
UNDO
LIST
QUIT""",
        "Single-clip store, duplicate add then undo of the rejected add.",
    )

    add_case(
        "15_cf_early_exits",
        "control_flow",
        """LIST
STATS
MIX
UNDO
ADD z1 piano 10 0 100
LIST *
ADD z2 drums 40 0 100 0 0
LIST
QUIT
ADD z3 bass 100 0 100
LIST
DEL z1
LIST
QUIT""",
        "Empty-state early exits, then QUIT must stop the session immediately.",
    )

    add_case(
        "16_cf_loop_continue_break",
        "control_flow",
        """ADD v1 piano 40 0 100
SET v1 tempo 41
SET v2 tempo 42
SET v1 volume 0
SET v1 volume 1
DEL v9
DEL v1
ADD v1 piano 240 0 30000
SET v1 muted 1
SET v1 muted 0
SET v1 duration 100
LIST * score
UNDO
UNDO
LIST * duration
ADD v2 drums 100 500 500 10 1
ADD v3 strings 100 1000 500 20 1
LIST
STATS
QUIT""",
        "Alternating present/missing targets force continue/break guard paths.",
    )

    add_case(
        "17_err_syntax_args",
        "error_handling",
        """ADD
ADD x1 piano 100 0
ADD 1bad piano 100 0 100
ADD bad!id piano 100 0 100
ADD abcdefghijklmnopq piano 100 0 100
ADD x2 trumpet 100 0 100
SET x1 nope 5
SET x1 tempo abc
LIST trumpet
LIST * nope
LIST * id -1
UNDO 1
MIX 1
STATS 1
HELLO
QUIT""",
        "Arity, identifier, instrument, field and sort-key syntax errors.",
    )

    add_case(
        "18_err_domain_recovery",
        "error_handling",
        """ADD w1 piano 500 0 100
ADD w2 piano 40 0 50000
ADD w1 piano 40 0 100
SET w9 tempo 100
SET w1 volume 500
DEL w9
ADD w2 piano 40 20000 2000
LIST
UNDO
STATS
SET w2 tempo 100
DEL w2
LIST
QUIT""",
        "Domain errors followed by valid recovery commands that change state.",
    )

    add_case(
        "21_func_cross_state",
        "functional",
        """ADD x1 piano 120 0 2000 70 0
LIST * score
SET x1 muted 1
LIST * score
SET x1 volume 100
LIST * score
DEL x1
ADD x1 bass 200 3000 1000
LIST
STATS
UNDO
UNDO
LIST
MIX
QUIT""",
        "Score recomputation across mute/volume changes and re-used clip id.",
    )

    add_case(
        "22_func_limit_window",
        "functional",
        """ADD w1 piano 60 0 500 10
ADD w2 drums 80 0 500 20
ADD w3 bass 100 0 500 30
ADD w4 guitar 120 0 500 40
ADD w5 flute 140 0 500 50
LIST * score 0
LIST * score 1
LIST * score 2
LIST * score 5
LIST * score 9
LIST * tempo 3
LIST drums id 0
QUIT""",
        "Limit window sweeps including zero, exact fit and overshoot.",
    )

    add_case(
        "19_stress_scale",
        "stress",
        build_scale(2026),
        "300 adds, 150 updates, delete/undo churn, scans and three mix passes.",
        4000,
    )

    add_case(
        "20_stress_adversarial_churn",
        "stress",
        build_churn(2026),
        "400 interleaved add/set/del/undo/list/stats operations on 40 ids.",
        4000,
    )

    manifest = {
        "schema_version": "2.0",
        "task_id": "p479_familymusicjam",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(CASES), "cases")


if __name__ == "__main__":
    main()
