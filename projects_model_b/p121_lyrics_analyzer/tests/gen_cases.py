#!/usr/bin/env python3
"""Deterministic corpus generator for the Lyrics Analyzer (seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
GENRES = ("pop", "rock", "rap", "folk", "jazz", "electronic", "classical", "metal")
WORDS = ("love", "night", "fire", "cold", "dream", "light", "pain", "heart",
         "rain", "sky", "burn", "rise", "shadow", "gold", "free", "hope", "lost",
         "loud", "kiss", "moon", "stay", "bright", "warm", "cry", "fear", "hate",
         "break", "alone", "sun", "shine", "stone", "river", "echo", "ghost",
         "silver", "thunder", "wild", "young", "blue", "road")
rng = random.Random(7777)
CASES = []


def reg(sid, title, genre, bpm):
    return "REGISTER id=%s title=%s genre=%s bpm=%d" % (sid, title, genre, bpm)


def line(sid, text):
    return "LINE id=%s text=%s" % (sid, text)


def lyric():
    return " ".join(rng.choice(WORDS) for _ in range(rng.randint(3, 7)))


def emit(cid, tag, desc, commands):
    os.makedirs(CASE_DIR, exist_ok=True)
    body = "\n".join(commands)
    if body and not body.endswith("\n"):
        body += "\n"
    with open(os.path.join(CASE_DIR, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write(body)
    CASES.append({
        "id": cid, "tag": tag, "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid, "expected_exit_code": 0,
        "timeout_ms": 2000, "description": desc,
    })


emit("01_smoke_basic", "smoke", "Register, append two lines, report and rank.", [
    reg("dawn", "Dawn", "folk", 96),
    line("dawn", "love is a fire"),
    line("dawn", "cold night sky"),
    "REPORT id=dawn",
    "LEADERBOARD metric=words top=2",
    "EXIT",
])

emit("02_smoke_workflow", "smoke", "Two-song workflow ending with QUIT.", [
    reg("w1", "Winter", "pop", 120),
    reg("w2", "Ash", "metal", 90),
    line("w1", "love is a fire"),
    line("w1", "burning desire"),
    line("w2", "shadow and thunder"),
    "REPORT id=w2",
    "LEADERBOARD metric=lines top=2",
    "UPDATE id=w1 field=bpm value=140",
    "REMOVE id=w2",
    "LEADERBOARD metric=lines top=3",
    "ROLLBACK steps=1",
    "REPORT id=w2",
    "QUIT",
])

emit("03_func_register_line", "functional", "All four genres, EOF termination, punctuation and case folding.", [
    reg("pop1", "Neon", "pop", 128),
    reg("rock1", "Ember", "rock", 140),
    reg("jazz1", "Blue", "jazz", 88),
    reg("metal1", "Iron", "metal", 200),
    line("pop1", "We dance in the neon light!"),
    line("pop1", "The city sleeps tonight"),
    line("rock1", "Fire burns the sky"),
    line("rock1", "We rise, we fight"),
    line("jazz1", "Blue moon, soft rain"),
    line("jazz1", "Slow dreams drift away"),
    line("metal1", "Shadow and thunder"),
    line("metal1", "Break the silence"),
    line("metal1", "LOUDER than the storm"),
    "REPORT id=metal1",
    "LEADERBOARD metric=words top=4",
])

emit("04_func_report_metrics", "functional", "Sentiment, rhyme, repetition and theme branches.", [
    reg("f1", "Fable", "folk", 72),
    line("f1", "love light hope dream"),
    line("f1", "love light hope dream"),
    line("f1", "pain cold fear rain"),
    line("f1", "love love love love"),
    "REPORT id=f1",
    reg("f2", "Nocturne", "classical", 64),
    line("f2", "night dark shadow cold moon"),
    line("f2", "night dark shadow cold moon"),
    "REPORT id=f2",
    reg("f3", "Charge", "rock", 180),
    line("f3", "fire burn rise fight loud"),
    "REPORT id=f3",
    "LEADERBOARD metric=repetition top=3",
])

emit("05_func_update", "functional", "Every updatable field plus genre/status normalisation.", [
    reg("u1", "Demo", "pop", 100),
    "UPDATE id=u1 field=title value=Remix",
    "UPDATE id=u1 field=genre value=electronic",
    "UPDATE id=u1 field=bpm value=174",
    "UPDATE id=u1 field=status value=ARCHIVED",
    "REPORT id=u1",
    "UPDATE id=u1 field=status value=active",
    "UPDATE id=u1 field=genre value=JAZZ",
    line("u1", "slow blue rain"),
    "REPORT id=u1",
    "UPDATE id=u1 field=bpm value=20",
    "UPDATE id=u1 field=bpm value=300",
    "REPORT id=u1",
])

emit("06_func_remove", "functional", "Removal, lookup failure and same-id re-registration.", [
    reg("r1", "First", "pop", 110),
    reg("r2", "Second", "rap", 130),
    line("r1", "one two three four"),
    line("r2", "five six seven"),
    "REPORT id=r1",
    "REMOVE id=r1",
    "REPORT id=r1",
    "LEADERBOARD metric=words top=2",
    reg("r1", "Reborn", "folk", 75),
    line("r1", "return of the light"),
    "REPORT id=r1",
    "REMOVE id=ghost",
])

emit("07_func_leaderboard_rank", "functional", "Each metric family ranked with multi-key ordering.", [
    reg("k1", "One", "pop", 100),
    reg("k2", "Two", "rock", 120),
    reg("k3", "Three", "jazz", 140),
    reg("k4", "Four", "folk", 160),
    reg("k5", "Five", "metal", 180),
    line("k1", "love light"),
    line("k2", "love light dream"),
    line("k2", "dream dream"),
    line("k3", "pain cold fear rain"),
    line("k3", "rain rain rain"),
    line("k4", "gold sun shine warm"),
    line("k4", "bright hope free"),
    line("k5", "fire burn rise fight loud"),
    line("k5", "burn burn"),
    "LEADERBOARD metric=words top=3",
    "LEADERBOARD metric=unique top=4",
    "LEADERBOARD metric=lexical top=3",
    "LEADERBOARD metric=avg_len top=3",
    "LEADERBOARD metric=sentiment top=3",
    "LEADERBOARD metric=rhyme top=3",
    "LEADERBOARD metric=repetition top=2",
    "LEADERBOARD metric=lines top=5",
])

emit("08_func_filters", "functional", "Genre, status and inclusive min_bpm filter combinations.", [
    reg("g1", "Pop100", "pop", 100),
    reg("g2", "Pop200", "pop", 200),
    reg("g3", "Rock120", "rock", 120),
    reg("g4", "Jazz80", "jazz", 80),
    reg("g5", "Metal300", "metal", 300),
    reg("g6", "Folk60", "folk", 60),
    line("g1", "love light hope"),
    line("g2", "night dark cold moon shadow"),
    line("g3", "fire burn rise fight"),
    line("g4", "blue rain dream"),
    line("g5", "loud thunder break"),
    line("g6", "river road stone"),
    "UPDATE id=g2 field=status value=ARCHIVED",
    "UPDATE id=g4 field=status value=archived",
    "LEADERBOARD metric=words genre=pop top=3",
    "LEADERBOARD metric=words status=ARCHIVED top=3",
    "LEADERBOARD metric=words min_bpm=120 top=3",
    "LEADERBOARD metric=words genre=pop min_bpm=150 top=3",
    "LEADERBOARD metric=lexical genre=metal status=ACTIVE min_bpm=299 top=2",
    "LEADERBOARD metric=rhyme top=5",
    "LEADERBOARD metric=words genre=classical top=2",
])

emit("09_func_rollback_chain", "functional", "Nested rollback chain with zero-step probe.", [
    reg("b1", "B1", "pop", 100),
    line("b1", "first light"),
    reg("b2", "B2", "rock", 120),
    line("b2", "second night"),
    "UPDATE id=b1 field=bpm value=140",
    "REMOVE id=b2",
    "REPORT id=b2",
    "ROLLBACK steps=1",
    "REPORT id=b2",
    "ROLLBACK steps=0",
    "ROLLBACK steps=2",
    "REPORT id=b1",
    "LEADERBOARD metric=words top=3",
    "ROLLBACK steps=3",
    "LEADERBOARD metric=lines top=3",
])

emit("10_func_cross_state", "functional", "Queries and mutations interleaved across two songs.", [
    reg("x1", "X1", "pop", 100),
    line("x1", "alpha beta gamma"),
    reg("x2", "X2", "folk", 80),
    "report id=x1",
    "UPDATE id=x2 field=bpm value=90",
    line("x2", "delta epsilon"),
    "LEADERBOARD metric=words top=2",
    "REMOVE id=x1",
    "LEADERBOARD metric=words top=2",
    "ROLLBACK steps=1",
    line("x1", "after the rollback"),
    "REPORT id=x1",
    "UPDATE id=x2 field=status value=archived",
    line("x2", "zeta eta theta"),
    "LEADERBOARD metric=words status=ARCHIVED top=2",
    "ROLLBACK steps=2",
    "REPORT id=x2",
    "LEADERBOARD metric=lines top=2",
])

emit("11_edge_empty", "boundary", "Empty song aggregates, blank lines and empty lyric text.", [
    "",
    "   ",
    reg("e1", "Empty", "folk", 60),
    "REPORT id=e1",
    "LEADERBOARD metric=avg_len top=3",
    line("e1", "..."),
    line("e1", "   "),
    "REPORT id=e1",
    "REMOVE id=e1",
    "LEADERBOARD metric=unique top=5",
])

emit("12_edge_thresholds", "boundary", "BPM, top-K and rollback boundary sweeps.", [
    reg("b19", "T19", "pop", 19),
    reg("b20", "T20", "pop", 20),
    reg("b21", "T21", "pop", 21),
    reg("b299", "T299", "pop", 299),
    reg("b300", "T300", "pop", 300),
    reg("b301", "T301", "pop", 301),
    "LEADERBOARD metric=words top=0",
    "LEADERBOARD metric=words top=1",
    "LEADERBOARD metric=words top=50",
    "LEADERBOARD metric=words top=51",
    "LEADERBOARD metric=words min_bpm=20 top=50",
    "LEADERBOARD metric=words min_bpm=300 top=50",
    "LEADERBOARD metric=words min_bpm=301 top=50",
    "ROLLBACK steps=0",
    "ROLLBACK steps=5",
    "ROLLBACK steps=6",
])

emit("13_edge_zero_neg_extremes", "boundary", "Negative, zero and oversized integer arguments.", [
    reg("neg", "Neg", "pop", -5),
    reg("zero", "Zero", "pop", 0),
    reg("huge", "Huge", "pop", 999999999),
    "LEADERBOARD metric=words top=-1",
    "LEADERBOARD metric=words top=100000000",
    "LEADERBOARD metric=words top=100000001",
    "ROLLBACK steps=-1",
    "ROLLBACK steps=0",
    reg("dark", "Dark", "rock", 60),
    line("dark", "pain cold fear rain hate break alone lost cry shadow"),
    line("dark", "pain cold fear rain hate break alone lost cry shadow"),
    "REPORT id=dark",
    reg("all", "All", "pop", 61),
    line("all", "love love love"),
    "REPORT id=all",
    "LEADERBOARD metric=sentiment top=3",
    "LEADERBOARD metric=repetition top=3",
])

emit("14_edge_single_and_ties", "boundary", "Single-song aggregates and full tie-break ordering.", [
    reg("z9", "Z", "pop", 100),
    reg("a1", "A", "pop", 100),
    reg("m5", "M", "pop", 100),
    line("z9", "one two three"),
    line("z9", "four five six"),
    line("a1", "one two three"),
    line("a1", "four five six"),
    line("m5", "one two three"),
    line("m5", "four five six"),
    "REPORT id=a1",
    "LEADERBOARD metric=words top=3",
    "LEADERBOARD metric=lexical top=1",
    "LEADERBOARD metric=rhyme top=2",
    reg("single", "Solo", "folk", 80),
    line("single", "alone"),
    "REPORT id=single",
    "LEADERBOARD metric=repetition top=50",
])

emit("15_cf_early_exits", "control_flow", "Blank lines, EXIT short-circuit and ignored trailing input.", [
    "",
    "    ",
    reg("x", "X", "pop", 100),
    line("x", "hello world"),
    "EXIT",
    reg("y", "Y", "pop", 101),
    line("x", "ignored forever"),
])

emit("16_cf_loop_continue_break", "control_flow", "Alternating guard paths with recovery between errors.", [
    reg("c1", "C1", "pop", 100),
    line("c1", "still alive"),
    "BOGUS",
    "LEADERBOARD metric=words top=1",
    "UPDATE id=c1 field=bpm value=abc",
    line("c1", "still alive again"),
    "REPORT id=c1",
    "",
    "UPDATE id=c1 field=genre value=metal",
    "UPDATE id=c1 field=status value=ARCHIVED",
    "LEADERBOARD metric=words status=archived top=3",
    "UPDATE id=c1 field=status value=ACTIVE",
    "LEADERBOARD metric=words status=ACTIVE top=1",
    "UPDATE id=c1 field=title value=Renamed",
    "UPDATE id=c1 field=bpm value=250",
    "REPORT id=c1",
    "LEADERBOARD metric=avg_len top=1",
    "EXIT",
])

emit("17_err_syntax_args", "error_handling", "Malformed verbs, values and ranges followed by recovery.", [
    "REGISTER",
    "REGISTER id",
    "REGISTER id=x1",
    "REGISTER id=x1 title=T genre=pop bpm=abc",
    "REGISTER id=x1 title=T genre=pop bpm=",
    "REGISTER id=x1 title=T genre=pop bpm=1e3",
    "REGISTER id=bad! title=T genre=pop bpm=100",
    "REGISTER id=abcdefghijklmnopq title=T genre=pop bpm=100",
    "REGISTER id=x1 title=Two Words genre=pop bpm=100",
    "REGISTER id=x1 title=Good genre=polka bpm=100",
    reg("x1", "Good", "pop", 100),
    reg("x1", "Again", "pop", 101),
    "UPDATE id=x1 field=tempo value=90",
    "UPDATE id=x1 field=bpm value=301",
    "UPDATE id=x1 field=status value=RETIRED",
    "UPDATE id=nope field=bpm value=90",
    "UPDATE id=nope field=tempo value=90",
    "UPDATE id=x1",
    "LINE id=x1",
    "LINE id=x1 text=",
    "LINE text=hello",
    "LINE id=x1 words=hello",
    "LINE id=nope text=hello",
    "REMOVE",
    "REMOVE id=x1",
    "REMOVE id=x1",
    "REPORT",
    "REPORT id=ghost",
    "REPORT x1",
    "LEADERBOARD",
    "LEADERBOARD metric=tempo top=3",
    "LEADERBOARD metric=words",
    "LEADERBOARD metric=words top=abc",
    "LEADERBOARD metric=words top=3 genre=polka",
    "LEADERBOARD metric=words top=3 status=RETIRED",
    "LEADERBOARD metric=words top=3 min_bpm=abc",
    "ROLLBACK",
    "ROLLBACK steps=abc",
    "ROLLBACK steps=9",
    "NOPE a b c",
    reg("z1", "Zed", "rap", 111),
    line("z1", "back from the errors"),
    "REPORT id=z1",
])

emit("18_err_domain_recovery", "error_handling", "Failed domain mutations with journal-consistent recovery.", [
    reg("d1", "D1", "rap", 95),
    line("d1", "first light"),
    reg("d2", "D2", "rap", 1000),
    line("d1", "second night"),
    "UPDATE id=d1 field=bpm value=999",
    "UPDATE id=d1 field=bpm value=101",
    "REPORT id=d1",
    "REMOVE id=d1",
    "REPORT id=d1",
    reg("d1", "Back", "folk", 70),
    line("d1", "return of the light"),
    "ROLLBACK steps=3",
    "REPORT id=d1",
    "ROLLBACK steps=2",
    "REPORT id=d1",
    "ROLLBACK steps=9",
    reg("d3", "D3", "jazz", 88),
    "LEADERBOARD metric=words top=3",
])

stress = []
ids = []
for index in range(14):
    sid = "s%02d" % (index + 1)
    ids.append(sid)
    stress.append(reg(sid, "Track%d" % (index + 1), GENRES[index % 8],
                      40 + (index * 17) % 260))
    for _ in range(30):
        stress.append(line(sid, lyric()))
for sid in ids:
    stress.append("REPORT id=%s" % sid)
for index, sid in enumerate(ids):
    stress.append("UPDATE id=%s field=bpm value=%d" % (sid, 45 + index * 3))
metrics_list = ["words", "unique", "lexical", "avg_len", "sentiment", "rhyme",
                "repetition", "lines"]
for index in range(70):
    metric = metrics_list[index % 8]
    top = 1 + index % 6
    suffix = ""
    if index % 4 == 0:
        suffix = " genre=%s" % GENRES[index % 8]
    elif index % 5 == 0:
        suffix = " min_bpm=%d" % (60 + index)
    stress.append("LEADERBOARD metric=%s top=%d%s" % (metric, top, suffix))
for index in range(12):
    stress.append("REMOVE id=%s" % ids[index])
for index in range(10):
    stress.append("ROLLBACK steps=%d" % (1 + index % 3))
for index in range(15):
    stress.append("UPDATE id=missing%d field=bpm value=%d" % (index, 60 + index))
stress.append("REPORT id=s14")
stress.append("LEADERBOARD metric=lines top=5")
stress.append("EXIT")
emit("19_stress_scale", "stress", "570-command scale run across 14 songs.", stress)

churn = []
for index in range(6):
    churn.append(reg("c%d" % (index + 1), "Cycle%d" % (index + 1),
                     GENRES[index % 8], 70 + index * 9))
for cycle in range(24):
    sid = "c%d" % (cycle % 6 + 1)
    churn.append(line(sid, lyric()))
    churn.append("UPDATE id=%s field=bpm value=%d" % (sid, 60 + (cycle * 7) % 220))
    if cycle % 3 == 0:
        churn.append("UPDATE id=%s field=status value=ARCHIVED" % sid)
    if cycle % 4 == 0:
        churn.append(reg("n%d" % cycle, "New%d" % cycle,
                         GENRES[cycle % 8], 60 + (cycle * 13) % 230))
    if cycle % 5 == 4:
        churn.append("REMOVE id=%s" % sid)
    churn.append("REPORT id=%s" % sid)
    churn.append("LEADERBOARD metric=%s top=%d" % (
        metrics_list[cycle % 8], 1 + cycle % 4))
    if cycle % 6 == 5:
        churn.append("ROLLBACK steps=2")
    if cycle % 10 == 9:
        churn.append("ROLLBACK steps=70")
    if cycle % 7 == 3:
        churn.append("UPDATE id=%s field=genre value=%s" % (sid, GENRES[cycle % 8]))
churn.append("EXIT")
emit("20_stress_adversarial_churn", "stress", "Create/update/remove/rollback churn cycles.", churn)

manifest = {
    "schema_version": "2.0", "task_id": "p121_lyrics_analyzer",
    "default_timeout_ms": 2000, "float_tol": None, "cases": CASES,
}
with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("cases=%d commands=%d" % (len(CASES), len(stress) + len(churn)))
