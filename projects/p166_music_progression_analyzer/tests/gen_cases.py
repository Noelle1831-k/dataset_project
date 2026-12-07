"""Deterministic generator for the 20-case semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")

CHORDS = [
    "C", "G", "A:min", "F", "D:min", "E:min", "B:dim", "Bb", "F#", "C#:dom7",
    "Eb:maj7", "G:dom7", "A:min7", "D:maj7", "B:min7", "G#:dim", "Db", "Ab:aug",
    "E:aug", "F:min7", "C:maj7", "B:maj",
]
KEYS = ["C", "G", "D", "A", "E", "F", "Bb", "Eb", "F#", "C#"]
MODES = ["maj", "min"]


def write_case(cases, name, tag, description, lines):
    """Persist one input file and append its manifest record."""
    rel_in = "cases/%s.in" % name
    path = os.path.join(HERE, rel_in)
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    cases.append(
        {
            "id": name,
            "tag": tag,
            "in_file": rel_in,
            "out_file": "cases/%s.out" % name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def case_basic():
    return [
        "LOAD alpha C maj 120 C A:min F G",
        "ANALYZE alpha",
        "RANK 1",
        "QUIT",
    ]


def case_workflow():
    return [
        "LOAD set1 D min 100 D:min Bb:maj F:maj A:dom7",
        "APPEND set1 D:min G:min7",
        "SET set1 2 C:maj",
        "ANALYZE set1",
        "DEL set1 0 1",
        "UNDO",
        "RANK 5",
        "ANALYZE ALL",
    ]


def case_load_report():
    lines = []
    lines.append("LOAD opus1 C maj 96 C A:min F G E:min A:min D:min G:dom7")
    lines.append("LOAD opus2 A min 132 A:min C:maj D:min E:dom7 F:maj G#:dim")
    lines.append("LOAD opus3 Eb maj 74 Eb:maj7 C:min Ab:maj7 Bb:dom7")
    lines.append("ANALYZE opus1")
    lines.append("ANALYZE opus2")
    lines.append("ANALYZE opus3")
    lines.append("RANK 10")
    lines.append("ANALYZE ALL")
    return lines


def case_append_set():
    lines = [
        "LOAD edit1 G maj 128 G C D:min B:min",
        "APPEND edit1 E:min A:min7",
        "APPEND edit1 D:dom7",
        "SET edit1 0 C:maj7",
        "SET edit1 6 G:maj",
        "APPEND edit1 C:maj",
        "ANALYZE edit1",
        "DEL edit1 2 3",
        "SET edit1 1 F#:dim",
        "ANALYZE edit1",
        "UNDO 3",
        "ANALYZE edit1",
    ]
    return lines


def case_del_undo():
    lines = [
        "LOAD cut1 F maj 110 F G:min A:min Bb C:dom7 D:min G:min C",
        "DEL cut1 1 2",
        "DEL cut1 0 0",
        "DEL cut1 3 4",
        "ANALYZE cut1",
        "UNDO 3",
        "ANALYZE cut1",
        "DEL cut1 5 4",
        "DEL cut1 8 8",
        "UNDO 1",
        "RANK 4",
    ]
    return lines


def case_rank_ties():
    lines = [
        "LOAD r1 C maj 100 C",
        "LOAD r2 C maj 100 C G",
        "LOAD r3 C maj 100 C G A:min",
        "LOAD r0 C maj 100 C G A:min F",
        "LOAD r9 G maj 100 G",
        "RANK 3",
        "RANK 50",
        "ANALYZE ALL",
    ]
    return lines


def case_capacity():
    full = " ".join(["C", "G", "A:min", "F"] * 6)
    lines = [
        "LOAD cap1 C maj 120 " + full,
        "ANALYZE cap1",
        "APPEND cap1 D:min",
        "APPEND cap1 D:min",
        "DEL cap1 10 13",
        "APPEND cap1 E:min F G:dom7 B:dim",
        "ANALYZE cap1",
    ]
    for index in range(30):
        root = KEYS[index % len(KEYS)]
        mode = MODES[index % 2]
        lines.append("LOAD bulk%02d %s %s 100 %s %s" % (index, root, mode, root, CHORDS[index % len(CHORDS)]))
    lines.append("LOAD bulk30 C maj 100 C")
    lines.append("RANK 5")
    return lines


def case_modes():
    lines = [
        "LOAD minor1 A min 88 A:min B:dim C:maj D:min E:dom7 F:maj G#:dim",
        "ANALYZE minor1",
        "LOAD sharp1 F# maj 140 F# B:min C#:dom7 D:maj7 G#:dim",
        "ANALYZE sharp1",
        "LOAD flat1 Bb min 60 Bb:min C:dim Db:maj Eb:min F:dom7 Gb:maj",
        "ANALYZE flat1",
        "SET flat1 3 Ab:maj",
        "ANALYZE flat1",
    ]
    return lines


def case_stats():
    lines = [
        "LOAD s1 C maj 120 C F G C",
        "LOAD s2 G maj 120 G C D G",
        "LOAD s3 A min 120 A:min D:min E:dom7 A:min",
        "ANALYZE ALL",
        "UNDO 1",
        "ANALYZE ALL",
        "UNDO 2",
        "ANALYZE ALL",
        "RANK 2",
    ]
    return lines


def case_undo_chain():
    lines = [
        "LOAD chain1 C maj 90 C G A:min F",
        "APPEND chain1 D:min G:dom7",
        "SET chain1 0 E:min",
        "DEL chain1 2 4",
        "APPEND chain1 A:min F G",
        "ANALYZE chain1",
        "UNDO 1",
        "UNDO 1",
        "ANALYZE chain1",
        "UNDO 4",
        "UNDO 9",
        "ANALYZE ALL",
        "RANK 3",
    ]
    return lines


def case_empty():
    return ["", "   ", "\t", "", "QUIT", "RANK 5"]


def case_thresholds():
    lines = [
        "LOAD th1 C maj 40 C",
        "LOAD th2 C maj 240 C",
        "LOAD th3 C maj 39 C",
        "LOAD th4 C maj 241 C",
        "LOAD th5 C maj 40 " + " ".join(["C"] * 24),
        "APPEND th5 G",
        "APPEND th1 G",
        "SET th1 0 G",
        "SET th1 1 G",
        "SET th1 -1 G",
        "RANK 1",
        "RANK 50",
        "RANK 0",
        "RANK 51",
        "UNDO 64",
        "UNDO 65",
        "UNDO 0",
    ]
    return lines


def case_extremes():
    lines = [
        "ANALYZE ALL",
        "RANK 1",
        "LOAD neg1 C maj 100 C",
        "SET neg1 -5 C",
        "DEL neg1 -1 0",
        "DEL neg1 0 -1",
        "SET neg1 999999999999999 C",
        "APPEND neg1",
        "UNDO 999999999999999",
        "DEL neg1 0 0",
        "UNDO",
        "ANALYZE neg1",
        "LOAD neg1 C maj 100 C G",
        "ANALYZE neg1",
        "RANK 7",
    ]
    return lines


def case_single_ties():
    lines = [
        "LOAD one1 C maj 100 C",
        "LOAD one2 D maj 100 D",
        "LOAD one3 E min 100 E:min",
        "LOAD two1 C maj 100 C G",
        "LOAD two2 C maj 100 G C",
        "ANALYZE one1",
        "ANALYZE two2",
        "RANK 6",
        "ANALYZE ALL",
        "UNDO 2",
        "ANALYZE ALL",
    ]
    return lines


def case_early_exits():
    lines = [
        "LOAD ex1 C maj 100 C G",
        "",
        "BOGUS x y",
        "LOAD",
        "LOAD ex2",
        "LOAD ex2 C major 100 C",
        "LOAD ex2 C maj fast C",
        "LOAD ex2 C maj 100 H",
        "ANALYZE ex1",
        "ANALYZE missing",
        "RANK 2",
        "APPEND ex1 Zz",
        "APPEND ex1 G",
        "ANALYZE ex1",
        "SET ex1 0 A:min",
        "UNDO 2",
        "ANALYZE ex1",
    ]
    return lines


def case_loop_flow():
    lines = []
    for step in range(40):
        if step % 7 == 0:
            lines.append("")
        if step % 5 == 0:
            lines.append("ANALYZE ALL")
        if step % 6 == 0:
            lines.append("LOAD loop1 C maj 100 C G A:min F")
            lines.append("APPEND loop1 D:min G:dom7")
        elif step % 6 == 1:
            lines.append("SET loop1 %d E:min" % (step % 6))
        elif step % 6 == 2:
            lines.append("DEL loop1 1 2")
        elif step % 6 == 3:
            lines.append("UNDO")
        elif step % 6 == 4:
            lines.append("RANK 3")
        else:
            lines.append("load loop1 C maj 100 C")
    lines.append("ANALYZE loop1")
    return lines


def case_err_syntax():
    lines = [
        "LOAD",
        "LOAD a1",
        "LOAD a1 C",
        "LOAD a1 C maj",
        "LOAD a1 C maj 100",
        "load a1 C maj 100 C",
        "Load a1 C maj 100 C",
        "ANALYZE",
        "ANALYZE a1 extra",
        "RANK",
        "RANK 2 3",
        "RANK two",
        "UNDO 1 2",
        "UNDO -1",
        "SET a1 0",
        "DEL a1 0",
        "APPEND a1 C:min:7",
        "APPEND a1 C:major",
        "LOAD b1 C maj 100 C",
        "ANALYZE b1",
    ]
    return lines


def case_err_domain():
    lines = [
        "LOAD d1 C maj 100 C G",
        "LOAD d1 C bogus 100 C",
        "LOAD d1 Q maj 100 C",
        "LOAD d1 C maj 0 C",
        "LOAD d1 C maj 999 C",
        "LOAD d1 C maj 100 C:zzz",
        "LOAD d1 C maj 100 C#b",
        "ANALYZE d1",
        "APPEND d1 H:min",
        "APPEND d1 C:min",
        "SET d1 5 C",
        "SET d1 0 D:min",
        "DEL d1 0 2",
        "DEL d1 1 1",
        "UNDO",
        "UNDO",
        "ANALYZE d1",
        "RANK 1",
    ]
    return lines


def stress_scale():
    rng = random.Random(2026)
    ids = ["st%02d" % i for i in range(8)]
    lengths = {tid: 0 for tid in ids}
    exists = {tid: False for tid in ids}
    lines = []
    for step in range(600):
        pick = rng.randrange(100)
        tid = ids[rng.randrange(len(ids))]
        if pick < 14 or not exists[tid]:
            count = rng.randrange(1, 7)
            key = KEYS[rng.randrange(len(KEYS))]
            mode = MODES[rng.randrange(len(MODES))]
            tempo = rng.randrange(40, 241)
            chords = [CHORDS[rng.randrange(len(CHORDS))] for _ in range(count)]
            lines.append("LOAD %s %s %s %d %s" % (tid, key, mode, tempo, " ".join(chords)))
            lengths[tid] = count
            exists[tid] = True
        elif pick < 34:
            room = 24 - lengths[tid]
            if room <= 0:
                lines.append("APPEND %s C" % tid)
            else:
                count = rng.randrange(1, room + 1)
                chords = [CHORDS[rng.randrange(len(CHORDS))] for _ in range(count)]
                lines.append("APPEND %s %s" % (tid, " ".join(chords)))
                lengths[tid] += count
        elif pick < 50:
            lines.append("SET %s %d %s" % (tid, rng.randrange(lengths[tid]), CHORDS[rng.randrange(len(CHORDS))]))
        elif pick < 64:
            if lengths[tid] > 1:
                lo = rng.randrange(lengths[tid])
                hi = rng.randrange(lo, lengths[tid])
                if hi - lo + 1 >= lengths[tid]:
                    hi = lengths[tid] - 1
                    if lo == 0 and hi == lengths[tid] - 1:
                        lo = 0
                        hi = lengths[tid] - 2
                lines.append("DEL %s %d %d" % (tid, lo, hi))
                lengths[tid] -= hi - lo + 1
            else:
                lines.append("DEL %s 0 0" % tid)
        elif pick < 76:
            lines.append("UNDO %d" % rng.randrange(0, 6))
        elif pick < 86:
            lines.append("ANALYZE %s" % tid)
        elif pick < 94:
            lines.append("RANK %d" % rng.randrange(1, 11))
        elif pick < 98:
            lines.append("ANALYZE ALL")
        else:
            lines.append("SET %s %d C" % (tid, lengths[tid] + 5))
    lines.append("ANALYZE ALL")
    lines.append("RANK 10")
    lines.append("UNDO 64")
    lines.append("ANALYZE ALL")
    return lines


def stress_churn():
    rng = random.Random(2026)
    ids = ["ch1", "ch2", "ch3", "ch4"]
    lines = []
    for step in range(360):
        tid = ids[step % len(ids)]
        if step % 9 == 0:
            chords = [CHORDS[rng.randrange(len(CHORDS))] for _ in range(rng.randrange(1, 5))]
            lines.append("LOAD %s C maj 120 %s" % (tid, " ".join(chords)))
        elif step % 9 == 1:
            lines.append("APPEND %s %s %s" % (tid, CHORDS[rng.randrange(len(CHORDS))], CHORDS[rng.randrange(len(CHORDS))]))
        elif step % 9 == 2:
            lines.append("SET %s %d %s" % (tid, rng.randrange(0, 4), CHORDS[rng.randrange(len(CHORDS))]))
        elif step % 9 == 3:
            lines.append("DEL %s %d %d" % (tid, rng.randrange(0, 2), rng.randrange(2, 4)))
        elif step % 9 == 4:
            lines.append("UNDO %d" % rng.randrange(1, 4))
        elif step % 9 == 5:
            lines.append("ANALYZE %s" % tid)
        elif step % 9 == 6:
            lines.append("RANK %d" % rng.randrange(1, 6))
        elif step % 9 == 7:
            lines.append("SET %s 99 D" % tid)
            lines.append("ANALYZE ALL")
        else:
            lines.append("APPEND %s %s" % (tid, CHORDS[rng.randrange(len(CHORDS))]))
    lines.append("ANALYZE ALL")
    lines.append("RANK 4")
    return lines


def main():
    os.makedirs(CASES, exist_ok=True)
    for stale in os.listdir(CASES):
        if stale.endswith(".in") or stale.endswith(".out"):
            os.remove(os.path.join(CASES, stale))
    cases = []
    write_case(cases, "01_smoke_basic", "smoke", "load, analyze and rank one simple progression", case_basic())
    write_case(cases, "02_smoke_workflow", "smoke", "append, replace, delete and undo across one track", case_workflow())
    write_case(cases, "03_func_load_report", "functional", "three keys with full per-track harmonic reports", case_load_report())
    write_case(cases, "04_func_append_set", "functional", "append batches and in-place chord replacement", case_append_set())
    write_case(cases, "05_func_del_undo", "functional", "range deletions with grouped undo replays", case_del_undo())
    write_case(cases, "06_func_rank_ties", "functional", "ranking with length and id tie-breakers", case_rank_ties())
    write_case(cases, "07_func_capacity", "functional", "24-chord and 32-track capacity boundaries", case_capacity())
    write_case(cases, "08_func_modes", "functional", "minor modes, accidentals and roman numeral casing", case_modes())
    write_case(cases, "09_func_stats", "functional", "global mean, lower median, quality and root histograms", case_stats())
    write_case(cases, "10_func_undo_chain", "functional", "deep mutation chain rolled back in groups", case_undo_chain())
    write_case(cases, "11_edge_empty", "boundary", "blank and whitespace-only stdin", case_empty())
    write_case(cases, "12_edge_thresholds", "boundary", "tempo, capacity, rank and undo threshold sweeps", case_thresholds())
    write_case(cases, "13_edge_zero_neg_extremes", "boundary", "negative indexes, huge integers and missing ids", case_extremes())
    write_case(cases, "14_edge_single_and_ties", "boundary", "single-chord tracks and equal-score ordering", case_single_ties())
    write_case(cases, "15_cf_early_exits", "control_flow", "guard clauses and early returns followed by recovery", case_early_exits())
    write_case(cases, "16_cf_loop_continue_break", "control_flow", "interleaved blanks, skips and alternating branches", case_loop_flow())
    write_case(cases, "17_err_syntax_args", "error_handling", "syntax, arity and token type failures", case_err_syntax())
    write_case(cases, "18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery commands", case_err_domain())
    write_case(cases, "19_stress_scale", "stress", "600 deterministic mixed commands across 8 tracks", stress_scale())
    write_case(cases, "20_stress_adversarial_churn", "stress", "360 interleaved add/update/delete/undo/query commands", stress_churn())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p166_music_progression_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
