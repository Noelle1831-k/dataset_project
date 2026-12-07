#!/usr/bin/env python3
"""Deterministic generator for the 20-case semantic preservation suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(ROOT, "cases")
TIMEOUT = 2000
KINDS = ("IMG", "VID", "AUD")
EXTS = ("jpg", "mp4", "mp3", "png", "wav")

CASES = []


def case(cid, tag, body, desc):
    lines = [ln for ln in body.strip("\n").split("\n") if ln.strip()]
    CASES.append((cid, tag, lines, desc))


case("01_smoke_basic", "smoke", """
ADD m1 sunset.jpg IMG 4200 1800 20230512
ADD m2 launch.mp4 VID 128000 64000 20240107
ADD m3 theme.mp3 AUD 215000 5200 20190719
LIST ALL 0 10485760
STATS
QUIT
""", "three formats added, listed and summarised")

case("02_smoke_workflow", "smoke", """
ADD w1 raw_001.png IMG 900 240 20220301
ADD w2 raw_002.png IMG 1500 480 20220302
ADD w3 trip.mov VID 74000 91000 20220303
RENAME shoot - 1 1 ALL
LIST ALL 0 10485760
UNDO
LIST ALL 0 10485760
QUIT
""", "batch rename then rollback")

case("03_func_add_update", "functional", """
ADD f1 beach.jpg IMG 1200 340 20230105
ADD f2 clip.mp4 VID 90000 8800 20220610
ADD f3 song.mp3 AUD 214000 7200 20200101
UPD f1 size 500
UPD f2 kind IMG
UPD f3 name mix_final.mp3
UPD f1 dur 0
UPD f2 date 21001231
LIST ALL 0 10485760
RANK 3 size
STATS
QUIT
""", "field updates across every mutable column")

case("04_func_delete_undo", "functional", """
ADD a1 x.png IMG 100 100 20210101
ADD a2 y.png IMG 200 200 20210102
ADD a3 z.png IMG 300 300 20210103
DEL a1
LIST ALL 0 10485760
UNDO
DEL a2
DEL a2
UNDO 1
LIST ALL 0 10485760
UNDO 2
STATS
QUIT
""", "delete, failed delete and multi-step undo")

case("05_func_rename_all", "functional", """
ADD r1 photo.one.jpg IMG 10 10 20200101
ADD r2 clip.final.mp4 VID 20 20 20200102
ADD r3 nodot AUD 30 30 20200103
ADD r4 archive.tar.gz IMG 40 40 20200104
RENAME vac - 10 5 ALL
LIST ALL 0 10485760
RENAME - _hq 0 1 ALL
LIST ALL 0 10485760
UNDO
LIST ALL 0 10485760
QUIT
""", "stem/extension split for dotted and undotted names")

case("06_func_rename_kind", "functional", """
ADD t1 day1.jpg IMG 11 110 20200401
ADD t2 day2.jpg IMG 22 220 20200402
ADD t3 reel.mp4 VID 33 330 20200403
ADD t4 voice.mp3 AUD 44 440 20200404
RENAME trip_ 2024 1 2 IMG
RENAME - _hq 100 10 VID
LIST ALL 0 10485760
UNDO 2
LIST ALL 0 10485760
QUIT
""", "kind filtered rename batches and double undo")

case("07_func_conflict", "functional", """
ADD k1 pic.jpg IMG 100 100 20200101
ADD k2 pic_7.jpg VID 200 200 20200102
RENAME - - 7 1 IMG
LIST ALL 0 10485760
RENAME - - 7 1 ALL
LIST ALL 0 10485760
UNDO
LIST ALL 0 10485760
QUIT
""", "conflict against unmatched file then safe whole-set rename")

case("08_func_list_filters", "functional", """
ADD q1 tiny.jpg IMG 5 0 20200101
ADD q2 small.jpg IMG 6 250 20200102
ADD q3 medium.mp4 VID 7 1000 20200103
ADD q4 large.mp4 VID 8 9999 20200104
ADD q5 huge.wav AUD 9 10485760 20200105
LIST ALL 0 10485760
LIST IMG 0 249
LIST VID 1000 9999
LIST AUD 10485760 10485760
LIST ALL 250 250
LIST ALL 1 0
QUIT
""", "kind and size window scans with inverted bounds")

case("09_func_rank_ties", "functional", """
ADD g1 a.jpg IMG 100 500 20200105
ADD g2 b.jpg IMG 200 500 20200101
ADD g3 c.jpg IMG 300 700 20200103
ADD g4 d.jpg IMG 400 700 20200102
ADD g5 e.jpg IMG 500 100 20200104
RANK 10 size
RANK 3 dur
RANK 4 date
RANK 2 name
RANK 0 size
QUIT
""", "descending keys, ascending keys and id tie-breaks")

case("10_func_stats_aggregate", "functional", """
ADD s1 a.jpg IMG 7 101 20200101
ADD s2 b.mp4 VID 11 202 20200202
ADD s3 c.mp4 VID 13 303 20200303
ADD s4 d.mp3 AUD 17 404 20200404
ADD s5 e.mp3 AUD 19 505 20200505
STATS
DEL s5
STATS
RENAME - - 0 1 ALL
STATS
QUIT
""", "floor mean, lower median and per-kind counters")

case("11_edge_empty", "boundary", """
   
\t
QUIT
""", "blank and whitespace-only stdin")

case("12_edge_thresholds", "boundary", """
ADD e1 edge.jpg IMG 0 0 19700101
ADD e2 edge.mp4 VID 86400000 10485760 21001231
ADD e3 edge.mp3 AUD 86399999 10485759 21001230
ADD e4 low.jpg IMG -1 0 19700101
ADD e5 high.jpg IMG 0 10485761 21001231
ADD e6 old.jpg IMG 0 0 19700100
ADD e7 fut.jpg IMG 0 0 21010101
LIST ALL 0 10485760
LIST IMG 0 0
RANK 1 dur
STATS
QUIT
""", "exact accepted limits and one-step violations")

case("13_edge_zero_neg_extremes", "boundary", """
ADD z1 zero.jpg IMG +0 0 19700101
ADD z2 neg.jpg IMG -5 10 20200101
ADD z3 pad.jpg IMG 0010 0020 20200101
ADD z4 big.jpg IMG 999999999999 10 20200101
ADD z5 bigsize.jpg IMG 10 999999999999 20200101
DEL z1
UNDO 0
UNDO 5
STATS
LIST ALL 0 10485760
QUIT
""", "signed, padded and overflowing integer tokens")

case("14_edge_single_and_ties", "boundary", """
ADD one solo.jpg IMG 1 1 20200101
RANK 100 size
RANK 100 name
STATS
RENAME only - 0 1 ALL
LIST ALL 0 10485760
ADD two solo_0.jpg IMG 1 1 20200101
RENAME twin - 0 1 IMG
UNDO 2
STATS
DEL one
UNDO
UNDO
UNDO
QUIT
""", "single record, ties and undo underflow")

case("15_cf_early_exits", "control_flow", """
ADD bad! name IMG 1 1 20200101
ADD ok badkind XXX 999999999999 1 20200101
UPD ghost size abc
LIST NOPE 10 0
RANK abc size
UNDO 99
RENAME - - -1 1 ALL
STATS extra
ADD ok1 good.jpg IMG 5 5 20200101
STATS
QUIT
""", "guard clauses short-circuit before later validations")

case("16_cf_loop_continue_break", "control_flow", """
add c1 one.jpg IMG 10 10 20200101
Add c2 two.jpg IMG 20 20 20200102
ADD c3 three.mp4 VID 30 30 20200103
LIST ALL 0 15
LIST ALL 16 25
List ALL 100 200
rank 5 size
UPD c2 size 999
LIST ALL 0 15
RENAME - - 0 3 ALL
LIST ALL 0 10485760
undo 3
LIST ALL 0 10485760
QUIT
""", "mixed command casing and skip/continue scan windows")

case("17_err_syntax_args", "error_handling", """
ADD only two
ADD f1 x.jpg IMG abc 10 20200101
ADD f2 x.jpg IMG 10 10
UPD
UPD f1
DEL
DEL a b
UNDO abc
UNDO 0
UNDO 33
LIST ALL 1
LIST ALL 0 1 2
RANK 0 size
RANK 101 size
RANK 5 bogus
STATS extra
NOPE arg
ADD ok1 good.jpg IMG 5 5 20200101
STATS
QUIT
""", "syntax, arity and range errors followed by recovery")

case("18_err_domain_recovery", "error_handling", """
ADD d1 dup.jpg IMG 10 10 20200101
ADD d1 other.jpg IMG 20 20 20200102
ADD d2 dup.jpg IMG 30 30 20200103
UPD ghost size 5
UPD d1 color red
UPD d1 kind GIF
UPD d2 name dup.jpg
ADD k1 pic.jpg IMG 40 40 20200104
ADD k2 pic_3.jpg VID 50 50 20200105
RENAME - - 3 1 IMG
RENAME bad!name - 0 1 ALL
LIST ALL 0 10485760
UPD d1 size 777
RENAME - - 3 1 ALL
DEL d2
UNDO 3
STATS
QUIT
""", "domain rejections leave state intact for later commands")

case("19_stress_scale", "stress", "", "720 mixed operations over a growing catalogue")
case("20_stress_adversarial_churn", "stress", "", "420 churning add/update/delete/undo/rename interleavings")


def build_scale(rng):
    lines = []
    target = 720
    seq = 0
    live = 0
    while len(lines) < target:
        pick = rng.randint(0, 99)
        if pick < 45 or live == 0:
            seq += 1
            kind = rng.choice(KINDS)
            name = "media_%03d.%s" % (seq, rng.choice(EXTS))
            lines.append("ADD s%03d %s %s %d %d %d" % (
                seq, name, kind, rng.randrange(0, 86400001),
                rng.randrange(0, 10485761), rng.randrange(19700101, 21001232)))
            live += 1
        elif pick < 62:
            mid = "s%03d" % rng.randint(1, seq)
            field = rng.choice(("size", "dur", "date", "kind", "name"))
            if field == "kind":
                value = rng.choice(KINDS)
            elif field == "name":
                value = "ren_%03d.%s" % (rng.randint(1, 400), rng.choice(EXTS))
            elif field == "date":
                value = str(rng.randrange(19700101, 21001232))
            else:
                value = str(rng.randrange(0, 10485761))
            lines.append("UPD %s %s %s" % (mid, field, value))
        elif pick < 72:
            lines.append("DEL s%03d" % rng.randint(1, seq))
            live = max(0, live - 1)
        elif pick < 82:
            lines.append("UNDO %d" % rng.randint(1, 3))
        elif pick < 88:
            lines.append("LIST %s %d %d" % (rng.choice(("ALL", "IMG", "VID", "AUD")),
                                            rng.randrange(0, 5000000),
                                            rng.randrange(5000000, 10485761)))
        elif pick < 95:
            lines.append("RANK %d %s" % (rng.randint(1, 20),
                                         rng.choice(("size", "dur", "date", "name"))))
        else:
            lines.append("STATS")
    return lines[:target]


def build_churn(rng):
    lines = []
    target = 420
    seq = 0
    while len(lines) < target:
        step = rng.randint(0, 11)
        if step <= 4:
            seq += 1
            lines.append("ADD c%03d churn_%03d.%s %s %d %d %d" % (
                seq, seq, rng.choice(EXTS), rng.choice(KINDS),
                rng.randrange(0, 5000000), rng.randrange(0, 2000000),
                rng.randrange(19700101, 21001232)))
        elif step <= 6:
            lines.append("UPD c%03d %s %s" % (rng.randint(1, max(1, seq)),
                                              rng.choice(("size", "dur")),
                                              rng.randrange(0, 100000)))
        elif step == 7:
            lines.append("DEL c%03d" % rng.randint(1, max(1, seq)))
        elif step == 8:
            lines.append("UNDO %d" % rng.randint(1, 4))
        elif step == 9:
            lines.append("RENAME churn - %d 1 %s" % (rng.randint(0, 50),
                                                     rng.choice(("ALL", "IMG", "VID", "AUD"))))
        elif step == 10:
            lines.append("LIST ALL 0 %d" % rng.randrange(0, 2000001))
        else:
            lines.append(rng.choice(("RANK 7 size", "RANK 4 name", "STATS", "RANK 1 date")))
    return lines[:target]


def emit():
    os.makedirs(CASE_DIR, exist_ok=True)
    rng = random.Random(2026)
    data = {"scale": build_scale(rng), "churn": build_churn(rng)}
    manifest = []
    for cid, tag, lines, desc in CASES:
        if cid == "19_stress_scale":
            lines = data["scale"]
        elif cid == "20_stress_adversarial_churn":
            lines = data["churn"]
        path = os.path.join(CASE_DIR, cid + ".in")
        with open(path, "w", encoding="utf-8") as fh:
            fh.write("\n".join(lines) + "\n")
        manifest.append({
            "id": cid, "tag": tag, "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out", "expected_exit_code": 0,
            "timeout_ms": TIMEOUT, "description": desc,
        })
    payload = {"schema_version": "2.0", "task_id": "p163_media_file_renamer",
               "default_timeout_ms": TIMEOUT, "float_tol": None, "cases": manifest}
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(payload, fh, indent=2)
        fh.write("\n")
    print("cases=%d stdout=manifest.json" % len(manifest))


if __name__ == "__main__":
    emit()
