"""Generate deterministic semantic-preservation cases for the key finder."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
SEED = 2026
NOTE_NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]
MANIFEST = {"schema_version": "2.0", "task_id": "p112_music_key_signature_finder",
            "default_timeout_ms": 2000, "float_tol": None, "cases": []}


def note_run(rng, count):
    """Build a realistic pitch-class run with repeated tonic-like anchors."""
    tones = []
    for _ in range(count):
        tones.append(NOTE_NAMES[rng.randrange(12)])
    return " ".join(tones)


def add_case(ident, tag, body, description):
    """Write one input file and append its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    name = ident + ".in"
    path = CASES / name
    if not body.endswith("\n"):
        body += "\n"
    path.write_text(body, encoding="utf-8")
    MANIFEST["cases"].append({
        "id": ident,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + ident + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke",
         "ADD 1 C D E F G A B\nFIND 1\nSTATS\nQUIT\n",
         "Create one collection, identify a key, and read aggregate statistics.")
add_case("02_smoke_workflow", "smoke",
         "ADD 10 C D E\nADD 11 A C E\nFIND 10\nUPDATE 10 C D E F G\n"
         "FIND 10\nRANK 2\nUNDO\nFIND 10\nDELETE 11\nSTATS\nQUIT\n",
         "Two collections with update, rank, undo, delete and stats in sequence.")

add_case("03_func_crud_lifecycle", "functional",
         "ADD 3 C E G\nUPDATE 3 D F A\nDELETE 3\nSTATS\nUNDO\nFIND 3\n"
         "UNDO\nFIND 3\nUNDO\nFIND 3\nSTATS\nQUIT\n",
         "Full add-update-delete lifecycle followed by three inverse undos.")
add_case("04_func_note_spellings", "functional",
         "ADD 4 C# Db F# G# A# B#\nFIND 4\nADD 5 c d e f g a b\n"
         "UPDATE 5 Bb Eb Ab\nFIND 5\nRANK 4\nQUIT\n",
         "Enharmonic sharps, flats, uppercase and lowercase note spellings.")
add_case("05_func_major_candidates", "functional",
         "ADD 6 C C D E F G A B\nADD 7 D D E F G A B C\n"
         "ADD 8 F F G A B C D E\nFIND 6\nFIND 7\nFIND 8\nRANK 3\nQUIT\n",
         "Repeated tonics steer analysis across three major-key candidates.")
add_case("06_func_minor_candidates", "functional",
         "ADD 12 A A B C D E F G\nADD 13 E E F# G A B C D\n"
         "FIND 12\nFIND 13\nUPDATE 12 A C E A\nFIND 12\nRANK 2\nQUIT\n",
         "Natural-minor fits and a sparse minor triad update.")
add_case("07_func_rank_ties", "functional",
         "ADD 9 C D E\nADD 3 C D E\nADD 5 C D E\nRANK 5\nRANK 2\n"
         "UPDATE 5 C D E F G A B\nRANK 3\nQUIT\n",
         "Equal analyses rank by confidence, score and ascending identifier.")
add_case("08_func_rank_limit", "functional",
         "ADD 21 C E G\nADD 22 A C E\nADD 23 D F A\nADD 24 G B D\n"
         "RANK 1\nRANK 2\nRANK 99\nFIND 23\nSTATS\nQUIT\n",
         "Top-k truncation, oversized k, and a filtered single lookup.")
add_case("09_func_undo_replay", "functional",
         "ADD 30 C E G\nUPDATE 30 D F A\nDELETE 30\nUNDO\nFIND 30\n"
         "UNDO\nFIND 30\nUNDO\nFIND 30\nSTATS\nQUIT\n",
         "Undo restores delete, update and add snapshots in reverse order.")
add_case("10_func_cross_command", "functional",
         "ADD 40 C D E\nADD 40 A C E\nADD 41 A C E\nRANK 5\n"
         "UPDATE 40 A B C D E F G\nFIND 40\nUNDO\nFIND 40\n"
         "DELETE 41\nUNDO\nRANK 9\nSTATS\nQUIT\n",
         "Failed mutation stays out of history; later commands see restored state.")

add_case("11_edge_empty", "boundary",
         "\n   \n\t\nQUIT\n",
         "Empty and whitespace-only input produces no protocol output.")
add_case("12_edge_thresholds", "boundary",
         "ADD 1 C\nFIND 1\nADD 2 C C C C C C C C C C C C\nFIND 2\n"
         "RANK 1\nUPDATE 2 B B B B B B B B B B B B\nFIND 2\n"
         "DELETE 2\nFIND 2\nSTATS\nQUIT\n",
         "One-note and twelve-note limits, exact confidence clamp, and k=1.")
add_case("13_edge_zero_neg_extremes", "boundary",
         "ADD 0 0 11\nADD -1 C\nADD 3 0 0 11 11\nFIND 3\n"
         "UPDATE 3 -1 12 13\nFIND 3\nRANK 0\nADD 4 -0 11\nFIND 4\nQUIT\n",
         "Zero, negative ids, pitch 0/11 and out-of-range pitch integers.")
add_case("14_edge_single_and_ties", "boundary",
         "ADD 8 C\nADD 6 C\nFIND 8\nRANK 9\nUNDO\nUNDO\nSTATS\n"
         "ADD 8 A\nADD 6 A\nRANK 2\nQUIT\n",
         "Single-note ties, stable identifier ordering, and repeated undo.")

add_case("15_cf_early_exits", "control_flow",
         "ADD 50 C E G\nFIND 50\nFIND 999\nUPDATE 50 C E G B\n"
         "UNDO\nFIND 50\nBOGUS 1 2\nSTATS\nQUIT\nADD 99 C\nFIND 99\n",
         "Early error returns, recovery, and QUIT suppressing trailing commands.")
add_case("16_cf_loop_continue_break", "control_flow",
         "ADD 60 C D E\n" + "\n".join(
             ["ADD %d C D E" % (61 + i) for i in range(12)]
         ) + "\n" + "\n".join(
             ["FIND %d" % (60 + i) for i in range(13)]
         ) + "\nRANK 7\n" + "\n".join(
             ["UNDO" if i % 3 == 0 else "STATS" for i in range(9)]
         ) + "\nQUIT\n",
         "Alternating commands, continuing after misses, and loop-heavy ranking.")

add_case("17_err_syntax_args", "error_handling",
         "ADD\nADD x C\nADD 1\nADD 2 C H\nUPDATE\nUPDATE 0 C\n"
         "DELETE\nDELETE -2\nFIND\nFIND 0\nRANK\nRANK -1\n"
         "STATS extra\nUNDO extra\nBOGUS\nQUIT\n",
         "Missing, malformed and extra arguments for every command form.")
add_case("18_err_domain_recovery", "error_handling",
         "ADD 70 C E G\nADD 70 D F A\nUPDATE 999 C\nDELETE 999\n"
         "UNDO\nUNDO\nUNDO\nUNDO\nFIND 70\nADD 71 C H\n"
         "ADD 71 C E G\nFIND 71\nUPDATE 71 1 2 99\nUPDATE 71 1 2 11\n"
         "FIND 71\nUNDO\nFIND 71\nSTATS\nQUIT\n",
         "Domain errors, exhausted undo, and valid recovery after each failure.")

rng = random.Random(SEED)
lines = []
for ident in range(1, 201):
    lines.append("ADD %d %s" % (ident, note_run(rng, 4 + ident % 7)))
for _ in range(120):
    lines.append("FIND %d" % rng.randint(1, 200))
for _ in range(80):
    ident = rng.randint(1, 200)
    lines.append("UPDATE %d %s" % (ident, note_run(rng, 5 + ident % 5)))
for _ in range(80):
    lines.append("RANK %d" % rng.randint(1, 30))
for _ in range(60):
    lines.append("STATS")
for _ in range(60):
    lines.append("UNDO")
add_case("19_stress_scale", "stress", "\n".join(lines) + "\nQUIT\n",
         "600 deterministic operations over 200 collections with queries and undo.")

lines = []
current = []
for ident in range(1, 201):
    lines.append("ADD %d %s" % (ident, note_run(rng, 3 + ident % 8)))
    current.append(ident)
for step in range(300):
    selector = step % 8
    if selector == 0:
        ident = 201 + step
        lines.append("ADD %d %s" % (ident, note_run(rng, 4)))
        current.append(ident)
    elif selector == 1 and current:
        ident = rng.choice(current)
        lines.append("UPDATE %d %s" % (ident, note_run(rng, 6)))
    elif selector == 2 and current:
        ident = rng.choice(current)
        lines.append("DELETE %d" % ident)
        current.remove(ident)
    elif selector == 3:
        target = rng.randint(1, 250)
        lines.append("FIND %d" % target)
    elif selector == 4:
        lines.append("RANK %d" % rng.randint(1, 12))
    elif selector == 5:
        lines.append("STATS")
    elif selector == 6:
        lines.append("UNDO")
    else:
        target = rng.randint(1, 240)
        lines.append("FIND %d" % target)
add_case("20_stress_adversarial_churn", "stress", "\n".join(lines) + "\nQUIT\n",
         "500 interleaved adds, updates, deletes, undo, find, rank and stats calls.")

with (HERE / "manifest.json").open("w", encoding="utf-8") as handle:
    json.dump(MANIFEST, handle, indent=2)
    handle.write("\n")
print("generated %d cases" % len(MANIFEST["cases"]))
