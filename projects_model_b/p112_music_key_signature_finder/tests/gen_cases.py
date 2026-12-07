"""Deterministic generator for the Model-B key-finder acceptance corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
NOTE_NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]


def melody(rng, count):
    """Render a reproducible absolute-note sequence."""
    picked = [NOTE_NAMES[rng.randrange(12)] + str(rng.randint(3, 5)) for _ in range(count)]
    return ",".join(picked)


def stress_scale(rng):
    """Build 600 commands exercising scale, queries and undo."""
    lines = []
    for index in range(120):
        track = "s%03d" % index
        lines.append("REGISTER id=%s notes=%s" % (track, melody(rng, 4 + index % 6)))
    for index in range(120):
        lines.append("ANALYZE id=s%03d" % index)
    for index in range(120):
        lines.append("UPDATE id=s%03d notes=%s" % (index, melody(rng, 5 + index % 5)))
    for index in range(120):
        lines.append("ANALYZE id=s%03d" % index)
    for index in range(60):
        mode = "major" if index % 2 == 0 else "minor"
        lines.append("FILTER mode=%s min_confidence=%d" % (mode, (index * 137) % 5001))
    for index in range(30):
        lines.append("LEADERBOARD n=%d mode=%s" % (1 + index % 20,
                                                  "major" if index % 2 else "minor"))
    for _ in range(30):
        lines.append("ROLLBACK steps=1")
    lines.append("FILTER min_confidence=0")
    return "\n".join(lines) + "\n"


def stress_churn(rng):
    """Interleave create, update, analyze, query, undo and remove cycles."""
    lines = []
    active = set()
    for cycle in range(40):
        track = "c%02d" % (cycle % 12)
        if track in active:
            lines.append("UPDATE id=%s notes=%s" % (track, melody(rng, 4 + cycle % 7)))
        else:
            lines.append("REGISTER id=%s notes=%s" % (track, melody(rng, 4 + cycle % 7)))
            active.add(track)
        lines.append("ANALYZE id=" + track)
        lines.append("FILTER mode=%s" % ("major" if cycle % 2 else "minor"))
        lines.append("ROLLBACK steps=1")
        if cycle % 2:
            lines.append("REMOVE id=" + track)
            active.discard(track)
        else:
            lines.append("UPDATE id=%s notes=%s" % (track, melody(rng, 5 + cycle % 6)))
        lines.append("LEADERBOARD n=5")
        lines.append("FILTER min_confidence=%d" % ((cycle * 211) % 6001))
    lines.append("FILTER")
    return "\n".join(lines) + "\n"


def build_cases(rng):
    """Return ordered (id, tag, body, description) tuples."""
    return [
        ("01_smoke_basic", "smoke",
         "REGISTER id=dawn notes=C4,D4,E4,G4,A4,C5\n"
         "ANALYZE id=dawn\nFILTER mode=major\nLEADERBOARD n=2\n"
         "ROLLBACK steps=1\nFILTER min_confidence=0\nEXIT\n",
         "Register, analyze, query, and undo one track."),
        ("02_smoke_workflow", "smoke",
         "REGISTER id=one notes=G3,A3,B3,D4,E4,G4\n"
         "REGISTER id=two notes=D4,F#4,A4,C#5,E5\n"
         "ANALYZE id=one\nANALYZE id=two\nFILTER key=G\nLEADERBOARD n=2\n"
         "UPDATE id=one notes=D4,E4,F#4,A4\nANALYZE id=one\n"
         "ROLLBACK steps=2\nREMOVE id=two\nFILTER mode=minor\nQUIT\n",
         "Two-track cross-command workflow with update and rollback."),
        ("03_func_major_cycle", "functional",
         "REGISTER id=cmaj notes=C4,D4,E4,F4,G4,A4,B4,C5\n"
         "ANALYZE id=cmaj\nREGISTER id=gmaj notes=G3,A3,B3,C4,D4,E4,F#4,G4\n"
         "ANALYZE id=gmaj\nFILTER mode=major\nLEADERBOARD n=2\n"
         "REMOVE id=cmaj\nFILTER key=G\nEXIT\n",
         "Major scale candidates, signature output, filter and removal."),
        ("04_func_minor_color", "functional",
         "REGISTER id=amin notes=A3,B3,C4,D4,E4,F4,G4,A4\n"
         "REGISTER id=amin6 notes=A3,C4,E4,F4,A4\n"
         "REGISTER id=emaj notes=E4,G#4,B4,E5\n"
         "ANALYZE id=amin\nANALYZE id=amin6\nANALYZE id=emaj\n"
         "FILTER mode=minor\nFILTER key=E\nLEADERBOARD n=3 mode=minor\n"
         "ROLLBACK steps=1\nFILTER mode=major\nEXIT\n",
         "Natural-minor inference, accidental spellings, and filters."),
        ("05_func_update_reset", "functional",
         "REGISTER id=muse notes=C4,E4,G4,C5\nANALYZE id=muse\n"
         "UPDATE id=muse notes=A3,C4,E4,A4\nFILTER mode=major\n"
         "FILTER mode=minor\nANALYZE id=muse\nUPDATE id=muse notes=C4,D4,E4,G4,A4\n"
         "ANALYZE id=muse\nLEADERBOARD n=1\nROLLBACK steps=3\n"
         "FILTER count_is_ignored=irrelevant\n",
         "Update clears prior analysis; invalid filter then recovers."),
        ("06_func_filter_matrix", "functional",
         "REGISTER id=a notes=C4,E4,G4,C5\nREGISTER id=b notes=C4,D4,E4,F4,G4,A4,B4,C5\n"
         "REGISTER id=c notes=A3,C4,E4,A4\nREGISTER id=d note=C4\n"
         "ANALYZE id=a\nANALYZE id=b\nANALYZE id=c\n"
         "FILTER\nFILTER key=C\nFILTER mode=major\nFILTER min_confidence=7000\n"
         "FILTER key=A mode=minor\nFILTER key=F# min_confidence=9000\n"
         "FILTER min_confidence=10000\nEXIT\n",
         "Empty and compound predicates across analyzed and unanalyzed tracks."),
        ("07_func_leaderboard_order", "functional",
         "REGISTER id=zeta notes=C4,E4,G4\nREGISTER id=alpha notes=C4,E4,G4\n"
         "REGISTER id=wide notes=C4,D4,E4,F4,G4,A4,B4,C5\n"
         "REGISTER id=amin notes=A3,C4,E4,A4\n"
         "ANALYZE id=zeta\nANALYZE id=alpha\nANALYZE id=wide\nANALYZE id=amin\n"
         "LEADERBOARD n=2\nLEADERBOARD n=20 mode=major\nLEADERBOARD n=1 mode=minor\n"
         "UPDATE id=zeta notes=B3,D4,F#4\nLEADERBOARD n=3\nEXIT\n",
         "Confidence ordering, note-count tie-break, stable IDs, top-K cuts."),
        ("08_func_rollback_chain", "functional",
         "REGISTER id=a notes=C4,E4,G4\nREGISTER id=b notes=D4,F#4,A4\n"
         "ANALYZE id=a\nUPDATE id=b notes=A3,C4,E4,A4\nANALYZE id=b\n"
         "REMOVE id=a\nROLLBACK steps=3\nFILTER\nLEADERBOARD n=5\n"
         "ROLLBACK steps=4\nFILTER\nREGISTER id=c notes=G3,B3,D4\nEXIT\n",
         "Long inverse replay across create, analyze, update and remove."),
        ("09_func_remove_restore", "functional",
         "REGISTER id=keep notes=F4,A4,C5\nREGISTER id=gone notes=E4,G#4,B4\n"
         "ANALYZE id=keep\nANALYZE id=gone\nREMOVE id=gone\nFILTER min_confidence=0\n"
         "ROLLBACK steps=1\nFILTER min_confidence=0\nLEADERBOARD n=2\n"
         "REMOVE id=gone\nREMOVE id=gone\nROLLBACK steps=1\nREMOVE id=keep\nFILTER\nEXIT\n",
         "Removal snapshots, missing-ID recovery, and selective undo."),
        ("10_func_cross_state", "functional",
         "REGISTER id=one notes=C4,E4,G4\nREGISTER id=two notes=A3,C4,E4,A4\n"
         "ANALYZE id=one\nANALYZE id=two\nUPDATE id=one notes=G3,B3,D4,G4\n"
         "ANALYZE id=one\nFILTER mode=major\nROLLBACK steps=2\nFILTER mode=major\n"
         "UPDATE id=one notes=F4,A4,C5\nANALYZE id=one\nREMOVE id=two\n"
         "LEADERBOARD n=5\nROLLBACK steps=2\nREGISTER id=three notes=D4,F#4,A4\n"
         "ANALYZE id=three\nLEADERBOARD n=3\nEXIT\n",
         "Alternating mutations, analyses, filters, undo and fresh inserts."),
        ("11_edge_empty", "boundary",
         "\n   \nFILTER\nLEADERBOARD n=1\nFILTER mode=minor min_confidence=9000\n"
         "REMOVE id=none\nROLLBACK steps=1\nEXIT\n",
         "Queries and undo against an empty repository."),
        ("12_edge_thresholds", "boundary",
         "REGISTER id=alpha notes=C4,E4,G4\nREGISTER id=beta notes=C4,D4,E4,F4,G4,A4,B4,C5\n"
         "REGISTER id=gamma notes=A3,C4,E4,A4\nANALYZE id=alpha\nANALYZE id=beta\n"
         "ANALYZE id=gamma\nFILTER min_confidence=6000\nFILTER min_confidence=6001\n"
         "FILTER min_confidence=7076\nFILTER min_confidence=7077\n"
         "FILTER min_confidence=7317\nFILTER min_confidence=7318\n"
         "LEADERBOARD n=20\nEXIT\n",
         "Inclusive min-confidence sweeps at exact score boundaries."),
        ("13_edge_zero_neg_extremes", "boundary",
         "REGISTER id=chrom notes=C4,C#4,D4,D#4,E4,F4,F#4,G4,G#4,A4,A#4,B4,C5\n"
         "ANALYZE id=chrom\nREGISTER id=single notes=C0\nANALYZE id=single\n"
         "REGISTER id=hi notes=B8\nANALYZE id=hi\nROLLBACK steps=0\n"
         "ROLLBACK steps=999\nROLLBACK steps=1\nFILTER min_confidence=0\n"
         "LEADERBOARD n=20\nREGISTER id=bad notes=C-1\nFILTER\nEXIT\n",
         "Chromatic singleton, octave edges, and out-of-range undo requests."),
        ("14_edge_single_and_ties", "boundary",
         "REGISTER id=zeta notes=C4,E4,G4\nREGISTER id=alpha notes=C4,E4,G4\n"
         "REGISTER id=beta notes=C4,E4,G4,C5\nREGISTER id=one notes=B4\n"
         "ANALYZE id=zeta\nANALYZE id=alpha\nANALYZE id=beta\nANALYZE id=one\n"
         "FILTER mode=major min_confidence=0\nLEADERBOARD n=4\nLEADERBOARD n=2\n"
         "REMOVE id=alpha\nROLLBACK steps=1\nLEADERBOARD n=4\nEXIT\n",
         "Equal-score tie ordering, single note, and filter stability."),
        ("15_cf_early_exits", "control_flow",
         "REGISTER id=first notes=C4,E4,G4\nANALYZE id=first\nEXIT\n"
         "REGISTER id=never notes=D4,F#4,A4\nANALYZE id=never\n",
         "EXIT short-circuits the remaining stdin stream."),
        ("16_cf_loop_continue_break", "control_flow",
         "\nREGISTER id=loop notes=G3,B3,D4,G4\n\nANALYZE id=loop\n"
         "EXIT extra=field\nFILTER mode=major\nLEADERBOARD n=1\n"
         "ROLLBACK steps=1\nFILTER\nQUIT\nROLLBACK steps=1\n",
         "Blank-line continue, guarded EXIT rejection, then QUIT break."),
        ("17_err_syntax_args", "error_handling",
         "BOGUS id=x\nREGISTER id=x\nREGISTER id=x id=y notes=C4\n"
         "REGISTER id=x notes=C4 extra=1\nREGISTER id=bad! notes=C4\n"
         "REGISTER id=ok notes=C4,H4\nREGISTER id=ok notes=C4,E4,G4\n"
         "ANALYZE id=missing\nFILTER mode=lydian\nFILTER min_confidence=10001\n"
         "ROLLBACK steps=abc\nANALYZE id=ok\nEXIT\n",
         "Malformed syntax, duplicate fields, bad values, then valid recovery."),
        ("18_err_domain_recovery", "error_handling",
         "REGISTER id=x notes=C4,E4,G4\nANALYZE id=x\nREGISTER id=x notes=D4,F#4,A4\n"
         "UPDATE id=missing notes=C4\nREMOVE id=x\nREMOVE id=x\n"
         "ROLLBACK steps=99\nROLLBACK steps=2\nFILTER\nANALYZE id=x\n"
         "REMOVE id=x\nROLLBACK steps=1\nLEADERBOARD n=3\nEXIT\n",
         "Conflicts, not-found errors, range failures, and state recovery."),
        ("19_stress_scale", "stress", stress_scale(rng),
         "600 deterministic registrations, analyses, updates, filters and undos."),
        ("20_stress_adversarial_churn", "stress", stress_churn(rng),
         "Interleaved create/update/analyze/filter/undo/remove churn cycles."),
    ]


def main():
    """Write case inputs, manifest metadata and empty oracle placeholders."""
    CASES.mkdir(parents=True, exist_ok=True)
    rng = random.Random(7777)
    entries = []
    for case_id, tag, body, description in build_cases(rng):
        in_path = CASES / (case_id + ".in")
        out_path = CASES / (case_id + ".out")
        in_path.write_text(body, encoding="utf-8")
        out_path.write_text("", encoding="utf-8")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p112_music_key_signature_finder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                        encoding="utf-8")


if __name__ == "__main__":
    main()
