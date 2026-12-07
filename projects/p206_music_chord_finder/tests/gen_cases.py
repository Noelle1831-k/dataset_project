#!/usr/bin/env python3
"""Deterministic generator for the 20 semantic-preservation cases."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
TASK_ID = "p206_music_chord_finder"


def make_stress():
    rng = random.Random(2026)
    qualities = ["maj", "min", "dim", "aug", "sus4", "dom7", "min7", "maj7"]
    songs = ["st0", "st1", "st2", "st3", "st4"]
    lines = ["SONG {} {} {}".format(song, index * 2 + 1, 88 + index * 9)
             for index, song in enumerate(songs)]
    sizes = {song: 0 for song in songs}
    for step in range(560):
        song = songs[step % len(songs)]
        kind = step % 7
        if kind == 0 or kind == 4 or sizes[song] == 0:
            if sizes[song] < 48:
                lines.append("ADD {} {} {} {}".format(
                    song, rng.randrange(12), rng.choice(qualities),
                    rng.randint(1, 8)
                ))
                sizes[song] += 1
            else:
                lines.append("QUERY {} ANY 1 60".format(song))
        elif kind == 1 or kind == 5:
            position = rng.randint(1, sizes[song])
            lines.append("DEL {} {}".format(song, position))
            sizes[song] -= 1
        elif kind == 2:
            high = max(1, sizes[song] + 3)
            lines.append("QUERY {} {} {} {}".format(
                song, rng.choice(qualities), 1, high
            ))
        elif kind == 3:
            pitches = sorted(rng.sample(range(12), 3))
            lines.append("DETECT {} {},{},{}".format(
                song, pitches[0], pitches[1], pitches[2]
            ))
        else:
            lines.append("STATS " + song)
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def make_churn():
    rng = random.Random(2027)
    qualities = ["maj", "min", "dim", "aug", "sus4", "dom7", "min7", "maj7"]
    lines = ["SONG churn 9 160", "ADD churn 9 maj 4", "ADD churn 0 min 2"]
    for step in range(700):
        kind = step % 8
        if kind == 0 or kind == 5:
            lines.append("ADD churn {} {} {}".format(
                rng.randrange(12), rng.choice(qualities), rng.randint(1, 8)
            ))
        elif kind == 1:
            lines.append("UNDO")
        elif kind == 2:
            lines.append("DEL churn {}".format(rng.randint(1, 20)))
        elif kind == 3:
            lines.append("QUERY churn ANY 1 90")
        elif kind == 4:
            pitches = sorted(rng.sample(range(12), 3))
            lines.append("DETECT churn {},{},{}".format(
                pitches[0], pitches[1], pitches[2]
            ))
        elif kind == 6:
            lines.append("STATS churn")
        else:
            lines.append("QUERY churn {} 1 90".format(rng.choice(qualities)))
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


CASES = [
    ("01_smoke_basic", "smoke", """# basic smoke
SONG s1 0 120
ADD s1 0 maj 4
ADD s1 9 min 2
QUERY s1 ANY 1 4
DETECT s1 0,4,7
STATS s1
""", "create a song, append, inspect, detect, and summarize."),
    ("02_smoke_workflow", "smoke", """SONG demo 2 96
ADD demo 2 min 4
ADD demo 7 maj 4
ADD demo 0 sus4 2
QUERY demo ANY 1 6
UNDO
STATS demo
DETECT demo 2,5,9
""", "workflow across every non-error command family."),
    ("03_func_crud_delete", "functional", """SONG a 5 100
ADD a 5 maj 2
ADD a 7 min 4
ADD a 2 dom7 1
STATS a
DEL a 2
QUERY a ANY 1 5
UNDO
QUERY a ANY 1 5
STATS a
""", "append/delete/undo CRUD with shifted timeline."),
    ("04_func_detect_exact", "functional", """SONG tone 0 80
DETECT tone 0,4,7
DETECT tone 2,5,9
DETECT tone 9,0,4
DETECT tone 0,3,6
""", "exact triads, inversions, and minor template matching."),
    ("05_func_detect_ties", "functional", """SONG t1 0 120
DETECT t1 0,4,7,10
SONG t2 7 120
DETECT t2 0,4,7,10
SONG t3 11 120
DETECT t3 1,5,8
""", "ranking tie-breaks and key/dominant bonuses."),
    ("06_func_query_filters", "functional", """SONG q 3 144
ADD q 3 maj 1
ADD q 0 min 2
ADD q 7 dom7 3
ADD q 5 sus4 4
ADD q 10 maj7 1
QUERY q min 1 5
QUERY q ANY 2 4
QUERY q dim 1 5
QUERY q ANY 5 6
""", "quality filtering, position ranges, and empty result."),
    ("07_func_undo_chain", "functional", """SONG u 0 111
ADD u 0 maj 2
ADD u 5 min 3
DEL u 1
QUERY u ANY 1 4
UNDO
QUERY u ANY 1 4
UNDO
QUERY u ANY 1 4
UNDO
STATS u
UNDO
""", "inverse replay through delete, append, create, and empty history."),
    ("08_func_ranking_key", "functional", """SONG r0 0 90
SONG r5 5 90
SONG r7 7 90
DETECT r0 5,9,0
DETECT r5 5,9,0
DETECT r7 5,9,0
""", "same pitch set ranked under three different song keys."),
    ("09_func_cross_song", "functional", """SONG x 2 100
SONG y 9 140
ADD x 2 min 4
ADD y 9 maj 2
ADD x 7 maj 4
ADD y 4 dim 2
QUERY x ANY 1 9
QUERY y ANY 1 9
DEL y 1
STATS x
UNDO
STATS y
""", "two independent song states with isolated undo."),
    ("10_func_stats_aggregate", "functional", """SONG st 6 120
ADD st 6 maj 3
ADD st 6 min7 1
ADD st 6 maj 2
ADD st 1 dim 7
ADD st 6 maj7 4
STATS st
""", "aggregate counts, floor average, and common-root tie rule."),
    ("11_edge_empty", "boundary", "\n   \n# only a comment\n\t\n", "empty and comment-only input produces no output."),
    ("12_edge_thresholds", "boundary", """SONG low 0 40
SONG high 11 240
ADD low 0 maj 1
ADD high 11 aug 8
ADD low 11 min 8
QUERY low ANY 1 2
SONG badk 12 120
SONG badt 0 39
SONG badt2 0 241
ADD low 12 maj 1
ADD low -1 maj 1
ADD low 0 maj 0
ADD low 0 maj 9
DEL low 3
QUERY low ANY 0 2
QUERY low ANY 2 1
""", "inclusive and exclusive bounds for key, tempo, root, beats, and query."),
    ("13_edge_zero_neg_extremes", "boundary", """SONG z 0 120
ADD z 0 maj 1
ADD z -1 min 1
ADD z 12 maj 1
DEL z 0
DEL z -2
QUERY z ANY -1 2
QUERY z ANY 1 -1
DETECT z -1,0
DETECT z 0,12
SONG neg -1 120
SONG zero 0 0
DEL missing 1
""", "negative, zero, and out-of-domain scalar extremes."),
    ("14_edge_single_ties", "boundary", """SONG one 0 100
ADD one 6 min 4
QUERY one ANY 1 1
QUERY one ANY 2 4
QUERY one min 1 1
DETECT one 6
DETECT one 0
DETECT one 0,0
STATS one
""", "single chord, single pitch, empty range, and duplicate pitch class."),
    ("15_cf_early_exits", "control_flow", """BOGUS
SONG live 1 120
ADD live 1 maj 2
QUIT
ADD live 2 min 2
STATS live
DEL live 1
""", "unknown-command guard plus QUIT early exit ignoring trailing lines."),
    ("16_cf_loop_continue_break", "control_flow", """SONG loop 0 128
ADD loop 0 maj 1
ADD loop 1 min 2
ADD loop 2 dim 3
ADD loop 3 aug 1
ADD loop 4 sus4 2
ADD loop 5 dom7 1
ADD loop 6 min7 4
ADD loop 7 maj7 2
QUERY loop maj 1 12
QUERY loop dim 1 12
DEL loop 3
QUERY loop ANY 1 12
ADD loop 11 dim 8
QUERY loop ANY 10 20
DEL loop 10
UNDO
QUERY loop dim 1 12
""", "filtered scans continue over misses and short-circuit empty ranges."),
    ("17_err_syntax_args", "error_handling", """HELP
SONG
SONG bad!id 0 120
SONG s 0
SONG s zero 120
ADD s 0 maj
ADD s x maj 1
DEL s
QUERY s ANY 1
DETECT s
STATS
UNDO extra
""", "unknown commands, arity errors, bad identifier, and malformed numbers."),
    ("18_err_domain_recovery", "error_handling", """STATS ghost
SONG s 0 120
SONG s 1 120
ADD ghost 0 maj 1
ADD s 0 maj 1
DEL s 5
QUERY ghost ANY 1 2
DETECT ghost 0,4
DETECT s 0,4,7
ADD s 12 maj 1
UNDO
UNDO
STATS s
SONG s 2 100
ADD s 2 min 4
QUERY s ANY 1 2
""", "missing IDs, duplicate ID, bad index/pitch, undo rollback, and recovery."),
    ("19_stress_scale", "stress", make_stress(), "565 mixed commands across five songs and repeated aggregation."),
    ("20_stress_adversarial_churn", "stress", make_churn(), "703 interleaved add/delete/undo/query/detect/stat commands."),
]


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest_cases = []
    for case_id, tag, text, description in CASES:
        in_name = "cases/" + case_id + ".in"
        out_name = "cases/" + case_id + ".out"
        with open(os.path.join(BASE, in_name), "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": in_name,
            "out_file": out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(manifest_cases), "cases")


if __name__ == "__main__":
    main()
