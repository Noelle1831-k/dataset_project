import json
import random
import textwrap
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(2026)
ROOTS = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]
MODES = ["MAJOR", "MINOR"]
STYLES = ["THIRD", "FIFTH", "SIXTH", "OCTAVE"]


def make_case(case_id, tag, description, text):
    body = textwrap.dedent(text).strip("\n")
    if body:
        body += "\n"
    (CASES / (case_id + ".in")).write_text(body, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def build_stress(prefix, count, seed):
    local = random.Random(seed)
    lines = []
    ids = []
    notes = {}
    for index in range(8):
        track_id = "{}{}".format(prefix, index)
        root = ROOTS[(index * 5 + seed) % len(ROOTS)]
        mode = MODES[index % 2]
        tempo = 60 + (index * 17) % 150
        level = (index * 13) % 101
        lines.append("ADD {} {} {} {} {}".format(track_id, root, mode, tempo, level))
        ids.append(track_id)
        notes[track_id] = 0
    serial = 8
    deleted = set()
    for step in range(count):
        action = local.randrange(100)
        live = [item for item in ids if item not in deleted]
        if not live:
            live = ["fallback"]
        track_id = local.choice(live)
        if action < 8:
            track_id = "{}{}".format(prefix, serial)
            serial += 1
            lines.append(
                "ADD {} {} {} {} {}".format(
                    track_id,
                    ROOTS[serial % 12],
                    MODES[serial % 2],
                    40 + serial % 200,
                    serial % 101,
                )
            )
            ids.append(track_id)
            notes[track_id] = 0
        elif action < 50:
            if notes.get(track_id, 0) < 60:
                pitch = (step * 7 + 60) % 128
                duration = 1 + step % 16
                lines.append("NOTE {} {} {}".format(track_id, pitch, duration))
                notes[track_id] = notes.get(track_id, 0) + 1
            else:
                lines.append("LIST SHOW {}".format(track_id))
        elif action < 68:
            style = STYLES[(step + len(track_id)) % 4]
            lines.append("HARMONIZE {} {}".format(track_id, style))
        elif action < 80:
            if step % 3 == 0:
                lines.append("SET {} TEMPO {}".format(track_id, 30 + step % 211))
            elif step % 3 == 1:
                lines.append("SET {} LEVEL {}".format(track_id, step % 101))
            else:
                lines.append(
                    "SET {} MODE {}".format(track_id, MODES[step % 2])
                )
        elif action < 87:
            if track_id not in deleted:
                lines.append("DEL {}".format(track_id))
                deleted.add(track_id)
            else:
                lines.append("LIST SHOW {}".format(track_id))
        elif action < 92:
            lines.append("UNDO")
        elif action < 96:
            lines.append("LIST TOP {}".format(1 + step % 6))
        elif action < 99:
            lines.append("LIST FILTER {}".format(step % 101))
        else:
            lines.append("LIST STATS")
    lines.append("QUIT")
    return "\n".join(lines)


def build_cases():
    manifest = []
    manifest.append(make_case(
        "01_smoke_basic", "smoke", "Create, note, harmonize and inspect one track.",
        """
        ADD Anthem C MAJOR 120 50
        NOTE Anthem 60 2
        NOTE Anthem 64 2
        NOTE Anthem 67 4
        HARMONIZE Anthem THIRD
        LIST SHOW Anthem
        LIST
        QUIT
        """,
    ))
    manifest.append(make_case(
        "02_smoke_workflow", "smoke", "Two tracks with edit, delete, undo and stats.",
        """
        ADD Alpha D MINOR 90 40
        ADD Beta G MAJOR 140 75
        NOTE Alpha 62 3
        NOTE Alpha 65 3
        NOTE Beta 67 1
        NOTE Beta 71 1
        HARMONIZE Alpha FIFTH
        HARMONIZE Beta OCTAVE
        SET Beta TEMPO 128
        DEL Alpha
        LIST STATS
        UNDO
        LIST ALL
        QUIT
        """,
    ))
    manifest.append(make_case(
        "03_func_add_show", "functional", "Root/mode variants and detail rendering.",
        """
        ADD A1 C MAJOR 100 0
        ADD A2 C# MINOR 101 1
        ADD A3 F# MAJOR 102 2
        NOTE A1 0 1
        NOTE A1 127 16
        NOTE A2 61 4
        NOTE A3 66 8
        LIST SHOW A1
        LIST SHOW A2
        LIST SHOW A3
        LIST ALL
        """,
    ))
    manifest.append(make_case(
        "04_func_note_sequence", "functional", "Note ordering, durations and summaries.",
        """
        ADD Seq E MINOR 88 25
        NOTE Seq 64 1
        NOTE Seq 63 2
        NOTE Seq 67 3
        NOTE Seq 69 4
        NOTE Seq 71 5
        NOTE Seq 72 6
        LIST SHOW Seq
        HARMONIZE Seq SIXTH
        LIST SHOW Seq
        """,
    ))
    manifest.append(make_case(
        "05_func_harmony_styles", "functional", "All styles, modes and harmony levels.",
        """
        ADD T0 C MAJOR 120 0
        ADD T1 C MAJOR 120 1
        ADD T2 A MINOR 120 50
        ADD T3 F MAJOR 120 100
        ADD T4 D MINOR 120 100
        NOTE T0 60 2
        NOTE T1 60 2
        NOTE T2 57 2
        NOTE T3 65 2
        NOTE T4 62 2
        NOTE T0 64 2
        NOTE T1 64 2
        NOTE T2 60 2
        NOTE T3 69 2
        NOTE T4 65 2
        HARMONIZE T0 THIRD
        HARMONIZE T1 FIFTH
        HARMONIZE T2 THIRD
        HARMONIZE T3 SIXTH
        HARMONIZE T4 OCTAVE
        LIST TOP 10
        LIST SHOW T2
        """,
    ))
    manifest.append(make_case(
        "06_func_ranking_ties", "functional", "Multi-key ranking and deterministic tie breaks.",
        """
        ADD Zed C MAJOR 100 50
        ADD Ann C MAJOR 100 50
        ADD Bob C MAJOR 100 50
        NOTE Zed 60 2
        NOTE Ann 60 2
        NOTE Bob 60 2
        HARMONIZE Zed THIRD
        HARMONIZE Ann THIRD
        HARMONIZE Bob THIRD
        LIST TOP 2
        SET Bob LEVEL 75
        HARMONIZE Bob THIRD
        LIST TOP 5
        """,
    ))
    manifest.append(make_case(
        "07_func_set_clear", "functional", "SET preserves or invalidates harmony as appropriate.",
        """
        ADD Mix G MAJOR 160 60
        NOTE Mix 67 2
        NOTE Mix 71 2
        NOTE Mix 74 4
        HARMONIZE Mix FIFTH
        SET Mix TEMPO 180
        LIST SHOW Mix
        SET Mix LEVEL 80
        LIST SHOW Mix
        HARMONIZE Mix SIXTH
        SET Mix ROOT A
        LIST SHOW Mix
        UNDO
        LIST SHOW Mix
        """,
    ))
    manifest.append(make_case(
        "08_func_delete_undo", "functional", "Delete, multi-step undo and history depth.",
        """
        ADD Keep C MAJOR 100 10
        ADD Gone D MINOR 110 20
        NOTE Keep 60 2
        NOTE Gone 62 2
        HARMONIZE Gone THIRD
        DEL Gone
        UNDO
        LIST SHOW Gone
        SET Keep LEVEL 30
        UNDO
        LIST SHOW Keep
        DEL Keep
        UNDO
        UNDO
        LIST SHOW Keep
        UNDO
        LIST STATS
        """,
    ))
    manifest.append(make_case(
        "09_func_cross_state", "functional", "Cross-command state after mode and root changes.",
        """
        ADD Flow E MINOR 125 45
        NOTE Flow 64 2
        NOTE Flow 67 2
        NOTE Flow 70 2
        HARMONIZE Flow THIRD
        SET Flow MODE MAJOR
        HARMONIZE Flow THIRD
        LIST SHOW Flow
        SET Flow LEVEL 100
        HARMONIZE Flow SIXTH
        SET Flow ROOT C
        NOTE Flow 72 2
        UNDO
        LIST SHOW Flow
        """,
    ))
    manifest.append(make_case(
        "10_func_filter_stats", "functional", "Filter boundaries plus aggregate statistics.",
        """
        ADD L0 C MAJOR 30 0
        ADD L1 D MAJOR 60 1
        ADD L50 E MINOR 90 50
        ADD L99 F MAJOR 180 99
        ADD L100 G MINOR 240 100
        NOTE L0 0 1
        NOTE L1 1 2
        NOTE L50 50 3
        NOTE L99 99 4
        NOTE L100 100 5
        HARMONIZE L50 THIRD
        HARMONIZE L99 FIFTH
        HARMONIZE L100 OCTAVE
        LIST FILTER 0
        LIST FILTER 50
        LIST FILTER 100
        LIST STATS
        """,
    ))
    manifest.append(make_case(
        "11_edge_empty", "boundary", "Blank and whitespace-only lines produce no output.",
        "\n   \n\t\n\n",
    ))
    manifest.append(make_case(
        "12_edge_thresholds", "boundary", "Exact acceptance and rejection thresholds.",
        """
        ADD B30 C MAJOR 30 0
        ADD B240 B MINOR 240 100
        ADD Low C MAJOR 29 0
        ADD High C MAJOR 241 0
        NOTE B30 0 1
        NOTE B30 127 16
        NOTE B240 0 16
        HARMONIZE B30 THIRD
        HARMONIZE B240 OCTAVE
        SET B30 TEMPO 29
        SET B30 TEMPO 30
        SET B30 LEVEL 100
        SET B30 LEVEL 101
        LIST FILTER 0
        LIST FILTER 100
        LIST TOP 1
        """,
    ))
    manifest.append(make_case(
        "13_edge_zero_neg_extremes", "boundary", "Signed numbers, leading zeros and extremes.",
        """
        ADD Z C MAJOR +30 0
        ADD N D MINOR 00090 -1
        NOTE Z +0 +1
        NOTE Z -1 1
        NOTE Z 999999 1
        NOTE Z 60 0
        NOTE Z 60 17
        ADD Huge E MAJOR 999999 50
        ADD Tiny F MAJOR 30 -999999
        SET Z LEVEL +0
        HARMONIZE Z THIRD
        HARMONIZE N FIFTH
        LIST STATS
        """,
    ))
    manifest.append(make_case(
        "14_edge_single_and_ties", "boundary", "Single entity, empty tracks and over-sized top K.",
        """
        ADD Solo A MINOR 77 0
        HARMONIZE Solo THIRD
        LIST TOP 1
        LIST TOP 999
        LIST SHOW Solo
        ADD Tie A MINOR 77 100
        NOTE Tie 69 2
        HARMONIZE Tie OCTAVE
        LIST TOP 1
        LIST TOP 2
        LIST STATS
        """,
    ))
    manifest.append(make_case(
        "15_cf_early_exits", "control_flow", "Guard clauses, early returns and recovery commands.",
        """
        NOOP
        ADD
        ADD X C MAJOR 120
        NOTE Missing 60 2
        HARMONIZE Missing THIRD
        SET Missing TEMPO 100
        DEL Missing
        ADD Good C MAJOR 120 50
        NOTE Good 60 2
        HARMONIZE Good BADSTYLE
        HARMONIZE Good THIRD
        LIST TOP
        LIST FILTER
        LIST SHOW Nope
        LIST UNKNOWN
        LIST STATS
        QUIT
        ADD Ignored D MAJOR 100 0
        """,
    ))
    manifest.append(make_case(
        "16_cf_loop_continue_break", "control_flow", "Long note scan, coverage loops and early quit.",
        """
        ADD Loop C MAJOR 100 33
        NOTE Loop 60 1
        NOTE Loop 61 1
        NOTE Loop 62 1
        NOTE Loop 63 1
        NOTE Loop 64 1
        NOTE Loop 65 1
        NOTE Loop 66 1
        NOTE Loop 67 1
        NOTE Loop 68 1
        NOTE Loop 69 1
        NOTE Loop 70 1
        NOTE Loop 71 1
        HARMONIZE Loop THIRD
        SET Loop LEVEL 66
        HARMONIZE Loop FIFTH
        LIST SHOW Loop
        LIST FILTER 33
        LIST FILTER 34
        QUIT
        ADD Never G MAJOR 100 100
        """,
    ))
    manifest.append(make_case(
        "17_err_syntax_args", "error_handling", "Arity, syntax, number and identifier failures.",
        """
        ADD A C MAJOR 120 50 extra
        ADD 1bad C MAJOR 120 50
        ADD A C DORIAN 120 50
        ADD A C MAJOR one 50
        ADD A C MAJOR 120 50x
        NOTE A 60
        NOTE A xx 2
        NOTE A 60 2 extra
        HARMONIZE A
        SET A
        SET A TEMPO 100 extra
        SET A VOLUME 10
        DEL
        UNDO extra
        LIST TOP x
        LIST FILTER 101
        LIST SHOW 9bad
        BLARG
        """,
    ))
    manifest.append(make_case(
        "18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery.",
        """
        ADD Good C MAJOR 120 50
        ADD Good D MAJOR 120 50
        ADD Bad C MAJOR 10 50
        ADD Bad C MAJOR 250 50
        ADD Bad C MAJOR 120 -1
        NOTE Good 128 1
        NOTE Good -1 1
        NOTE Good 60 0
        NOTE Good 60 17
        HARMONIZE Good THIRD
        SET Good TEMPO 241
        SET Good LEVEL -1
        SET Good MODE LYDIAN
        SET Good ROOT H
        NOTE Good 60 2
        NOTE Good 64 2
        HARMONIZE Good THIRD
        LIST SHOW Good
        DEL Good
        DEL Good
        UNDO
        LIST SHOW Good
        UNDO
        LIST SHOW Good
        """,
    ))
    manifest.append(make_case(
        "19_stress_scale", "stress", "616 deterministic mixed operations over many tracks.",
        build_stress("S", 600, 2026),
    ))
    manifest.append(make_case(
        "20_stress_adversarial_churn", "stress", "Adversarial add/update/delete/undo/query churn.",
        build_stress("C", 350, 9091),
    ))
    document = {
        "schema_version": "2.0",
        "task_id": "p227_music_harmonizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(document, indent=2) + "\n", encoding="utf-8"
    )


if __name__ == "__main__":
    CASES.mkdir(parents=True, exist_ok=True)
    build_cases()
    print("generated 20 cases")
