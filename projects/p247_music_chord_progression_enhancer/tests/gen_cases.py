"""Deterministic generator for the chord-progression CLI test corpus (22 cases)."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(ROOT, "cases")
TASK_ID = "p247_music_chord_progression_enhancer"
RNG = random.Random(2026)

MAJOR_DEGREES = ["I", "ii", "iii", "IV", "V", "vi", "vii"]
MINOR_DEGREES = ["i", "ii", "III", "iv", "v", "VI", "VII"]
EXTS = ["", "", "", "", "7", "9", "6", "sus4", "dim", "aug"]
KEYS = ["C", "Db", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B"]

CASES = []
OS = os


def chord(mode, allow_bass=True):
    pool = MAJOR_DEGREES if mode == "major" else MINOR_DEGREES
    body = RNG.choice(pool) + RNG.choice(EXTS)
    if allow_bass and RNG.random() < 0.15:
        body = body + "/" + str(RNG.randint(1, 3))
    return body


def progression(mode, n):
    return ",".join(chord(mode) for _ in range(n))


def add(name, tag, description, lines):
    text = "\n".join(lines)
    if len(text) > 0:
        text += "\n"
    path = os.path.join(CASE_DIR, name + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_basic():
    add("01_smoke_basic", "smoke", "load a I-IV-V-I progression, show, analyze and print stats",
        ["LOAD p1 C major I,IV,V,I", "SHOW p1", "ANALYZE p1", "STATS", "QUIT"])


def smoke_workflow():
    add("02_smoke_workflow", "smoke", "two progressions, extension insert, suggest, rank and undo",
        ["LOAD a G major I,V,vi,IV", "LOAD b A minor i,iv,V,i",
         "ADD a 5 V7", "SUGGEST a 5 EXT", "SUGGEST a 1 SUB", "RANK 2",
         "ANALYZE b", "UNDO", "ANALYZE a", "STATS", "QUIT"])


def func_load_show():
    lines = ["LOAD m1 C major I,vi,IV,V", "LOAD m2 F minor i,iv,V,VII",
             "LOAD m3 Eb major iii,vi,ii,V7/2", "SHOW m1", "SHOW m1 TONIC",
             "SHOW m2 DOMINANT", "SHOW m3", "SHOW m3 NOSUCH", "SHOW m4", "STATS"]
    add("03_func_load_show", "functional", "load variants plus SHOW function filters and range scan", lines)


def func_add_set():
    lines = ["LOAD s1 D major I,V", "ADD s1 1 IV", "ADD s1 3 vi", "ADD s1 5 ii",
             "SHOW s1", "SET s1 2 V7", "SET s1 5 ii9/2", "SET s1 1 iii",
             "SHOW s1", "ANALYZE s1", "STATS"]
    add("04_func_insert_replace", "functional", "insert at head/middle/tail then replace chords", lines)


def func_del():
    lines = ["LOAD d1 A minor i,iv,v,VI,VII", "DEL d1 4", "SHOW d1",
             "DEL d1 1", "DEL d1 3", "SHOW d1", "DEL d1 1", "DEL d1 1", "DEL d1 1",
             "SHOW d1", "STATS", "ADD d1 1 V7", "SHOW d1"]
    add("05_func_delete_drain", "functional", "delete middle/head/tail and drain to empty then refill", lines)


def func_suggest_ext():
    lines = ["LOAD e1 C major I,V7,ii9,vi,Vdim",
             "SUGGEST e1 1 EXT", "SUGGEST e1 2 EXT", "SUGGEST e1 3 EXT",
             "SUGGEST e1 4 EXT", "SUGGEST e1 5 EXT", "SUGGEST e1 6 EXT",
             "SUGGEST e1 1 BAD"]
    add("06_func_suggest_extensions", "functional", "extension candidates for triads, 7/9 chords and diminished", lines)


def func_suggest_sub_inv():
    lines = ["LOAD h1 D major I,vi,IV,V7/1", "LOAD h2 B minor i,III,iv,V",
             "SUGGEST h1 1 SUB", "SUGGEST h1 2 SUB", "SUGGEST h1 4 SUB",
             "SUGGEST h2 1 SUB", "SUGGEST h2 3 SUB",
             "SUGGEST h1 4 INV", "SUGGEST h2 2 INV", "SUGGEST h2 4 INV",
             "SUGGEST h1 4 SUB/2"]
    add("07_func_suggest_sub_inv", "functional", "substitution and inversion candidates across modes and inversions", lines)


def func_analyze():
    lines = ["LOAD a1 C major I,IV,V,I", "LOAD a2 C major I,vi,IV,V,vi",
             "LOAD a3 G major I,V,vi,IV", "LOAD a4 F major I,IV,V,IV,I",
             "ANALYZE a1", "ANALYZE a2", "ANALYZE a3", "ANALYZE a4",
             "LOAD a5 E minor i", "ANALYZE a5", "STATS"]
    add("08_func_analyze_cadence", "functional", "authentic/deceptive/plagal cadence bonuses and tension totals", lines)


def func_rank():
    lines = ["LOAD t1 C major I,V,I", "LOAD t2 C major ii,IV,V",
             "LOAD t3 C major I,IV,V,I", "LOAD t0 C major I,IV,V,I",
             "RANK 4", "RANK 10", "RANK 1", "RANK 2", "STATS"]
    add("09_func_rank_tiebreak", "functional", "score ordering with identical scores resolved by ascending id", lines)


def func_undo():
    lines = ["LOAD u1 C major I,IV,V", "ADD u1 4 V7", "SET u1 1 vi",
             "DEL u1 2", "ADD u1 1 ii", "SHOW u1",
             "UNDO", "SHOW u1", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
             "SHOW u1", "STATS"]
    add("10_func_undo_chain", "functional", "deep undo chain restores every intermediate chord list", lines)


def func_cross_state():
    lines = ["LOAD x1 C major I,IV,V,I", "LOAD x2 G major I,V,vi,IV",
             "ADD x2 5 V7", "RANK 2", "UNDO", "RANK 2",
             "LOAD x3 A minor i,iv,v", "ANALYZE x3", "SUGGEST x3 1 EXT",
             "DEL x1 1", "SHOW x1", "STATS", "UNDO", "STATS"]
    add("11_func_cross_command_state", "functional", "multi-progression state survives interleaved rank/undo/analyze", lines)


def edge_empty():
    add("12_edge_empty_stdin", "boundary", "blank and whitespace-only lines ignored, EOF exit",
        ["", "   ", "\t", "  STATS  ", "", "QUIT"])


def edge_thresholds():
    lines = ["LOAD b1 C major I,IV,V", "SET b1 3 V7", "SET b1 1 I",
             "SET b1 4 V", "ADD b1 4 vi", "ADD b1 5 ii",
             "SET b1 4 IV", "ADD b1 1 iii", "ADD b1 6 V", "ADD b1 7 V",
             "SHOW b1", "ADD b1 0 V", "SET b1 0 V", "DEL b1 0",
             "DEL b1 6", "DEL b1 5", "STATS"]
    add("13_edge_position_thresholds", "boundary", "exact len, len+1, len-1 and zero position sweeps", lines)


def edge_negatives():
    lines = ["LOAD z1 C major I,V", "ADD z1 -1 V", "ADD z1 -0 V",
             "SET z1 -2 I", "DEL z1 -3", "ADD z1 +1 V",
             "RANK 0", "RANK -5", "RANK 99999999",
             "LOAD z2 Db minor i,VII", "SUGGEST z2 1 EXT",
             "DEL z2 2", "DEL z2 1", "ANALYZE z2", "STATS"]
    add("14_edge_zero_negative_extremes", "boundary", "negative and zero positions, zero/huge rank limits, empty progression", lines)


def edge_single_ties():
    lines = ["LOAD c C major I", "LOAD b C major I", "LOAD a C major I",
             "RANK 3", "ANALYZE c", "SHOW b",
             "LOAD s C major V", "ADD s 1 I", "RANK 2",
             "DEL c 1", "SHOW c", "STATS", "ADD c 1 vi", "SHOW c", "RANK 4"]
    add("15_edge_single_and_ties", "boundary", "single-chord progressions, equal scores and empty-progression refill", lines)


def cf_early_exits():
    lines = ["STATS extra junk", "SHOW nonexistent", "LOAD a C major I,IV,V",
             "SET a 9 V", "ADD a 9 V7", "ANALYZE", "RANK x",
             "LOAD a C major I", "LOAD a C major I,IV", "SHOW a",
             "QUIT", "STATS", "RANK 1"]
    add("16_cf_early_exits", "control_flow", "guard clauses, duplicate id exit and QUIT stopping the stream", lines)


def cf_loop_continue():
    lines = ["LOAD q C major I,IV,V,vi,ii,V7,I"]
    lines.append("SHOW q TONIC")
    lines.append("SHOW q SUBDOMINANT")
    lines.append("SHOW q DOMINANT")
    for _ in range(4):
        lines.append("DEL q 2")
    lines.append("SHOW q")
    lines.append("RANK 1")
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("SHOW q")
    add("17_cf_loop_continue_break", "control_flow", "filter skips (continue), rank cut-off loop and repeated deletes", lines)


def err_syntax():
    lines = ["LOAD", "LOAD a", "LOAD a C", "LOAD a C major",
             "LOAD a C major I,IV,V stray", "ADD a", "ADD a 1",
             "SET a 1", "DEL", "DEL a", "SUGGEST a 1", "SUGGEST a 1 2 3",
             "SHOW", "SHOW a b c", "RANK", "RANK 1 2",
             "STATS extra", "UNDO now", "LOAD a C major I,,V",
             "LOAD a C major ,I", "LOAD a C major I,",
             "LOAD ok C major I,IV,V", "STATS"]
    add("18_err_syntax_args", "error_handling", "arity and tokenizer syntax errors followed by valid recovery", lines)


def err_domain():
    lines = ["LOAD a H major I,V", "LOAD a C dorian I,V", "LOAD a C major VIII",
             "LOAD a C major Isus", "LOAD a C major 1,4,5", "LOAD a C major I#",
             "LOAD a-b C major I,V", "LOAD a C major V//1", "LOAD a C major V/4",
             "LOAD dup C major I,V", "LOAD dup C major I,V",
             "ADD nope 1 V", "SET nope 1 V", "DEL nope 1", "SUGGEST nope 1 EXT",
             "ANALYZE nope", "FOO bar", "load a C major I,V",
             "LOAD dup2 C major I,IV,V,V7", "SET dup2 3 vi", "SHOW dup2",
             "ANALYZE dup2", "UNDO", "ANALYZE dup2", "STATS"]
    add("19_err_domain_recovery", "error_handling", "domain validation errors each followed by successful commands", lines)


def err_limits():
    lines = []
    for i in range(66):
        lines.append("LOAD p" + str(i) + " C major I,V")
    lines.append("STATS")
    long_prog = ",".join(["I"] * 33)
    lines.append("LOAD big C major " + long_prog)
    lines.append("LOAD p0 C major I,IV,V")
    lines.append("LOAD tiny C major I")
    for _ in range(6):
        lines.append("ADD p1 2 V7")
    lines.append("SHOW p1")
    lines.append("SUGGEST p1 2 EXT")
    lines.append("RANK 3")
    add("20_err_capacity_limits", "error_handling", "progression count cap, chord cap, duplicate ids and recovery", lines)


def stress_scale():
    ids = ["alpha", "beta", "gamma", "delta", "epsilon", "zeta"]
    modes = {}
    lengths = {}
    lines = []
    for pid in ids:
        mode = RNG.choice(["major", "minor"])
        modes[pid] = mode
        n = RNG.randint(3, 7)
        lengths[pid] = n
        lines.append("LOAD " + pid + " " + RNG.choice(KEYS) + " " + mode + " " + progression(mode, n))
    count = len(lines)
    while count < 600:
        pid = RNG.choice(ids)
        mode = modes[pid]
        n = lengths[pid]
        roll = RNG.random()
        if roll < 0.20:
            n = RNG.randint(1, 9)
            lengths[pid] = n
            lines.append("LOAD " + pid + " " + RNG.choice(KEYS) + " " + mode + " " + progression(mode, n))
        elif roll < 0.45:
            pos = RNG.randint(1, n + 1)
            lines.append("ADD " + pid + " " + str(pos) + " " + chord(mode))
            lengths[pid] = n + 1
            if RNG.random() < 0.05:
                lines.append("ADD " + pid + " " + str(n + 5) + " " + chord(mode))
                count += 1
        elif roll < 0.62:
            pos = RNG.randint(1, max(1, n))
            lines.append("SET " + pid + " " + str(pos) + " " + chord(mode))
        elif roll < 0.76:
            if n > 0:
                pos = RNG.randint(1, n)
                lines.append("DEL " + pid + " " + str(pos))
                lengths[pid] = n - 1
            else:
                lines.append("DEL " + pid + " 1")
        elif roll < 0.84:
            lines.append("UNDO")
        elif roll < 0.90:
            lines.append("SHOW " + pid + " " + RNG.choice(["TONIC", "SUBDOMINANT", "DOMINANT"]))
        elif roll < 0.95:
            lines.append("ANALYZE " + pid)
        else:
            lines.append("RANK " + str(RNG.randint(1, 6)))
        count += 1
    lines.append("STATS")
    lines.append("RANK 4")
    add("21_stress_scale", "stress", "600 deterministic mixed mutations and queries over six progressions", lines)


def stress_churn():
    ids = ["k1", "k2", "k3", "k4"]
    modes = {"k1": "major", "k2": "minor", "k3": "major", "k4": "minor"}
    lengths = {}
    lines = []
    for pid in ids:
        n = RNG.randint(2, 5)
        lengths[pid] = n
        lines.append("LOAD " + pid + " " + RNG.choice(KEYS) + " " + modes[pid] + " " + progression(modes[pid], n))
    count = len(lines)
    while count < 560:
        pid = RNG.choice(ids)
        mode = modes[pid]
        n = lengths[pid]
        roll = RNG.random()
        if roll < 0.24:
            pos = RNG.randint(1, n + 1)
            lines.append("ADD " + pid + " " + str(pos) + " " + chord(mode))
            lengths[pid] = n + 1
        elif roll < 0.44:
            if n > 0:
                lines.append("DEL " + pid + " " + str(RNG.randint(1, n)))
                lengths[pid] = n - 1
            else:
                lines.append("ADD " + pid + " 1 " + chord(mode))
                lengths[pid] = 1
        elif roll < 0.60:
            if n > 0:
                lines.append("SET " + pid + " " + str(RNG.randint(1, n)) + " " + chord(mode, False))
        elif roll < 0.76:
            lines.append("UNDO")
        elif roll < 0.84:
            lines.append("SUGGEST " + pid + " " + str(RNG.randint(1, max(1, n)) + RNG.choice([0, 0, 0, 8])) + " " + RNG.choice(["EXT", "SUB", "INV"]))
        elif roll < 0.92:
            lines.append("SHOW " + pid)
        else:
            lines.append("RANK " + str(RNG.randint(1, 5)))
        count += 1
    lines.append("STATS")
    lines.append("ANALYZE k1")
    lines.append("RANK 4")
    add("22_stress_adversarial_churn", "stress", "560 interleaved add/del/set/undo/suggest operations with stale positions", lines)


def edge_keys_modes():
    lines = []
    for i in range(len(KEYS)):
        mode = "major" if i % 2 == 0 else "minor"
        pid = "km" + str(i)
        body = progression(mode, 6)
        lines.append("LOAD " + pid + " " + KEYS[i] + " " + mode + " " + body)
    lines.append("STATS")
    lines.append("RANK 5")
    for i in range(0, len(KEYS), 3):
        lines.append("ANALYZE km" + str(i))
        lines.append("SHOW km" + str(i))
    add("23_edge_keys_modes", "boundary", "every key signature in both modes with mixed extensions", lines)


def main():
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    smoke_basic()
    smoke_workflow()
    func_load_show()
    func_add_set()
    func_del()
    func_suggest_ext()
    func_suggest_sub_inv()
    func_analyze()
    func_rank()
    func_undo()
    func_cross_state()
    edge_empty()
    edge_thresholds()
    edge_negatives()
    edge_single_ties()
    cf_early_exits()
    cf_loop_continue()
    err_syntax()
    err_domain()
    err_limits()
    stress_scale()
    stress_churn()
    edge_keys_modes()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, ensure_ascii=False)
        handle.write("\n")
    print("generated", len(CASES), "cases")


if __name__ == "__main__":
    main()
