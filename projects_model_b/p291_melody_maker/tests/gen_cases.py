#!/usr/bin/env python3
"""Deterministic case generator for the Melody Maker conformance suite."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CASES = ROOT / "tests" / "cases"
RNG = random.Random(7777)
PITCH_NAMES = ["C0", "D#0", "F0", "G0", "A#0", "C1", "D1", "E1",
               "F#1", "G#1", "A1", "B1", "C2", "D2", "E2", "F2",
               "G2", "A2", "B2", "C3", "D#3", "F#3", "A3", "C4",
               "D#4", "F#4", "A4", "C5", "D5", "E5", "G5", "B5"]
CASES.mkdir(parents=True, exist_ok=True)
MANIFEST = {"schema_version": "2.0", "task_id": "p291_melody_maker",
            "default_timeout_ms": 2000, "float_tol": None, "cases": []}


def add(case_id, tag, lines, description):
    """Write one input case and register its manifest entry."""
    text = "\n".join(lines).strip() + "\n"
    path = CASES / (case_id + ".in")
    path.write_text(text, encoding="utf-8")
    MANIFEST["cases"].append({
        "id": case_id, "tag": tag, "in_file": "cases/" + path.name,
        "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description})


def stress_scale():
    """Build 500+ commands exercising the full edit/search surface."""
    lines = []
    counts = {}
    for number in range(1, 31):
        ident = "s%02d" % number
        style = ("pop", "jazz", "classical", "rock", "folk", "edm")[number % 6]
        inst = ("piano", "guitar", "violin", "flute", "synth", "drums")[number % 6]
        lines.append("REGISTER id=%s style=%s instrument=%s tempo=%d" %
                     (ident, style, inst, 55 + number))
        counts[ident] = 0
        for index in range(10):
            pitch = PITCH_NAMES[(number * 3 + index) % len(PITCH_NAMES)]
            lines.append("APPEND id=%s note=%s dur=%d vel=%d" %
                         (ident, pitch, 1 + (index % 5), 30 + number + index))
            counts[ident] += 1
    for step in range(150):
        ident = "s%02d" % (1 + (step * 7) % 30)
        index = 1 + (step * 5) % counts[ident]
        lines.append("UPDATE id=%s index=%d dur=%d vel=%d" %
                     (ident, index, 1 + step % 8, 20 + (step * 11) % 108))
    for step in range(50):
        ident = "s%02d" % (1 + (step * 9) % 30)
        if counts[ident] <= 0:
            continue
        index = 1 + (step * 13) % counts[ident]
        lines.append("REMOVE id=%s index=%d" % (ident, index))
        counts[ident] -= 1
    for number in range(1, 31):
        lines.append("REPORT id=s%02d" % number)
    for number in range(5):
        lines.append("QUERY sort=beats order=desc limit=%d min_notes=1" % (3 + number))
        lines.append("LEADERBOARD metric=velocity limit=%d" % (2 + number))
    for number in range(5, 0, -1):
        lines.append("ROLLBACK id=s%02d" % number)
    lines.append("EXIT")
    return lines


def stress_churn():
    """Build interleaved create/edit/undo/remove/query cycles."""
    lines = []
    for cycle in range(1, 8):
        for slot in range(1, 11):
            ident = "k%d_%d" % (cycle, slot)
            lines.append("REGISTER id=%s style=pop instrument=synth tempo=120" % ident)
            for note in range(2):
                pitch = PITCH_NAMES[(cycle * 4 + slot + note * 7) % 24]
                lines.append("APPEND id=%s note=%s dur=%d vel=%d" %
                             (ident, pitch, 1 + note, 60 + slot + cycle))
            lines.append("UPDATE id=%s index=1 dur=%d" % (ident, 1 + cycle % 6))
            lines.append("ROLLBACK id=%s" % ident)
            lines.append("QUERY style=pop limit=2")
            lines.append("REMOVE id=%s all=1" % ident)
            lines.append("ROLLBACK id=%s" % ident)
    lines.append("REPORT id=k7_1")
    lines.append("EXIT")
    return lines


add("01_smoke_basic", "smoke", [
    "REGISTER id=lead style=pop instrument=piano tempo=120",
    "APPEND id=lead note=C4 dur=2 vel=90",
    "APPEND id=lead note=E4 dur=1 vel=100",
    "REPORT id=lead",
    "EXIT",
    "QUERY"], "register, append twice, report, then exit")
add("02_smoke_workflow", "smoke", [
    "REGISTER id=bass style=jazz instrument=guitar tempo=96",
    "APPEND id=bass note=C2 dur=4 vel=70",
    "APPEND id=bass note=G2 dur=2 vel=85",
    "UPDATE id=bass index=2 vel=127",
    "ROLLBACK id=bass",
    "QUERY",
    "EXIT"], "small edit and undo workflow")
add("03_func_register_variants", "functional", [
    "REGISTER id=a1 style=pop instrument=piano",
    "REGISTER id=a2 style=jazz instrument=guitar tempo=96",
    "REGISTER id=a3 style=classical instrument=violin tempo=88",
    "REGISTER id=a4 style=rock instrument=drums tempo=140",
    "REGISTER id=a5 style=folk instrument=flute tempo=72",
    "REGISTER id=a6 style=edm instrument=synth tempo=128",
    "REGISTER id=a1 style=pop instrument=piano",
    "REPORT id=a3",
    "EXIT"], "all presets plus duplicate registration")
add("04_func_append_notes", "functional", [
    "REGISTER id=mel style=classical instrument=violin tempo=100",
    "APPEND id=mel note=C0 dur=1 vel=1",
    "APPEND id=mel note=C#0 dur=2 vel=64",
    "APPEND id=mel note=F#4 dur=8 vel=127",
    "APPEND id=mel note=G9 dur=3 vel=90",
    "REPORT id=mel",
    "EXIT"], "canonical pitch decoding and duration range")
add("05_func_update_fields", "functional", [
    "REGISTER id=up style=rock instrument=synth tempo=150",
    "APPEND id=up note=D4 dur=2 vel=50",
    "APPEND id=up note=F4 dur=3 vel=60",
    "APPEND id=up note=A4 dur=1 vel=70",
    "UPDATE id=up index=2 dur=4",
    "UPDATE id=up index=1 vel=127",
    "UPDATE id=up index=3 dur=8 vel=1",
    "REPORT id=up",
    "EXIT"], "independent and combined note field updates")
add("06_func_removes", "functional", [
    "REGISTER id=ed style=folk instrument=guitar tempo=80",
    "APPEND id=ed note=E2 dur=1 vel=40",
    "APPEND id=ed note=G2 dur=2 vel=50",
    "APPEND id=ed note=B2 dur=3 vel=60",
    "REMOVE id=ed index=2",
    "REMOVE id=ed index=1",
    "ROLLBACK id=ed",
    "REMOVE id=ed all=1",
    "REPORT id=ed",
    "EXIT"], "single removal, all removal, and undo after removal")
add("07_func_rollback_chain", "functional", [
    "REGISTER id=rb style=edm instrument=synth tempo=128",
    "APPEND id=rb note=C3 dur=1 vel=80",
    "APPEND id=rb note=E3 dur=2 vel=90",
    "UPDATE id=rb index=1 dur=4",
    "REMOVE id=rb index=1",
    "ROLLBACK id=rb",
    "ROLLBACK id=rb",
    "ROLLBACK id=rb",
    "ROLLBACK id=rb",
    "REPORT id=rb",
    "EXIT"], "three-level undo chain followed by empty journal")
add("08_func_query_filters", "functional", [
    "REGISTER id=q1 style=pop instrument=piano",
    "APPEND id=q1 note=C4 dur=1 vel=60",
    "APPEND id=q1 note=D4 dur=1 vel=70",
    "REGISTER id=q2 style=pop instrument=guitar",
    "APPEND id=q2 note=E4 dur=2 vel=80",
    "REGISTER id=q3 style=jazz instrument=piano",
    "APPEND id=q3 note=F4 dur=1 vel=90",
    "APPEND id=q3 note=G4 dur=1 vel=90",
    "APPEND id=q3 note=A4 dur=1 vel=90",
    "REGISTER id=q4 style=rock instrument=drums",
    "APPEND id=q4 note=B4 dur=4 vel=100",
    "QUERY style=pop",
    "QUERY instrument=piano",
    "QUERY min_notes=2 max_notes=2",
    "QUERY min_notes=0 max_notes=64 limit=2",
    "EXIT"], "style, instrument, count-range, and limit predicates")
add("09_func_query_sorting", "functional", [
    "REGISTER id=z1 style=pop instrument=piano",
    "APPEND id=z1 note=C4 dur=2 vel=10",
    "REGISTER id=z2 style=pop instrument=piano",
    "APPEND id=z2 note=C4 dur=1 vel=20",
    "APPEND id=z2 note=D4 dur=1 vel=20",
    "REGISTER id=z3 style=pop instrument=piano",
    "APPEND id=z3 note=C4 dur=3 vel=30",
    "APPEND id=z3 note=E4 dur=3 vel=30",
    "APPEND id=z3 note=G4 dur=3 vel=30",
    "QUERY sort=notes",
    "QUERY sort=beats order=desc",
    "QUERY sort=avgdur order=desc",
    "QUERY sort=avgdur order=asc limit=2",
    "EXIT"], "stable index tie-breaking across sort keys")
add("10_func_leaderboard", "functional", [
    "REGISTER id=l1 style=pop instrument=piano",
    "APPEND id=l1 note=C4 dur=1 vel=40",
    "REGISTER id=l2 style=pop instrument=piano",
    "APPEND id=l2 note=D4 dur=2 vel=40",
    "APPEND id=l2 note=E4 dur=2 vel=40",
    "REGISTER id=l3 style=rock instrument=guitar",
    "APPEND id=l3 note=F4 dur=1 vel=90",
    "APPEND id=l3 note=G4 dur=1 vel=90",
    "APPEND id=l3 note=A4 dur=1 vel=90",
    "LEADERBOARD metric=beats limit=4",
    "LEADERBOARD metric=notes style=pop",
    "LEADERBOARD metric=velocity limit=2",
    "LEADERBOARD metric=avgdur style=rock",
    "EXIT"], "leaderboard metrics, filtering, limits, and ties")
add("11_edge_empty", "boundary", [
    "QUERY",
    "LEADERBOARD metric=beats",
    "REGISTER id=e0 style=pop instrument=piano",
    "REPORT id=e0",
    "ROLLBACK id=e0",
    "REMOVE id=e0 all=1",
    "REPORT id=e0",
    "QUERY min_notes=0",
    "EXIT"], "empty collection and zero-note track semantics")
add("12_edge_thresholds", "boundary", [
    "REGISTER id=tmin style=folk instrument=flute tempo=40",
    "REGISTER id=tmax style=edm instrument=synth tempo=240",
    "APPEND id=tmin note=C4 dur=1 vel=1",
    "APPEND id=tmin note=C4 dur=8 vel=127",
    "APPEND id=tmax note=G9 dur=1 vel=1",
    "UPDATE id=tmin index=1 dur=8",
    "QUERY min_notes=2",
    "QUERY max_notes=1",
    "REPORT id=tmin",
    "EXIT"], "inclusive tempo, duration, velocity, and count limits")
add("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER id=x0 style=classical instrument=violin tempo=41",
    "APPEND id=x0 note=C0 dur=8 vel=1",
    "APPEND id=x0 note=C#0 dur=1 vel=127",
    "APPEND id=x0 note=G9 dur=8 vel=1",
    "REPORT id=x0",
    "LEADERBOARD metric=beats",
    "QUERY sort=beats order=desc",
    "EXIT"], "MIDI extremes, long durations, and quiet/loud velocities")
add("14_edge_single_and_ties", "boundary", [
    "REGISTER id=u1 style=pop instrument=piano",
    "REGISTER id=u2 style=pop instrument=piano",
    "REGISTER id=u3 style=pop instrument=piano",
    "APPEND id=u1 note=C4 dur=2 vel=50",
    "APPEND id=u2 note=D4 dur=2 vel=50",
    "APPEND id=u3 note=E4 dur=2 vel=50",
    "LEADERBOARD metric=beats limit=3",
    "LEADERBOARD metric=notes limit=2",
    "QUERY sort=avgdur order=desc",
    "QUERY limit=1",
    "EXIT"], "single-note tracks with exact ranking ties")
add("15_cf_early_exits", "control_flow", [
    "REGISTER id=cut style=pop instrument=piano",
    "APPEND id=cut note=C4 dur=1 vel=80",
    "REPORT id=cut",
    "EXIT",
    "APPEND id=cut note=D4 dur=1 vel=80",
    "QUERY",
    "EOF"], "EXIT stops output immediately and ignores trailing lines")
add("16_cf_loop_continue_break", "control_flow", [
    "",
    "REGISTER id=loop style=jazz instrument=guitar tempo=110",
    "BOGUS id=loop",
    "APPEND id=loop note=C3 dur=1 vel=60",
    "APPEND id=loop note=E3 dur=2 vel=70",
    "  ",
    "UPDATE id=loop index=9 vel=1",
    "APPEND id=loop note=G3 dur=3 vel=80",
    "QUERY sort=notes",
    "EXIT",
    "REPORT id=loop"], "blank-line continuation and guarded error recovery")
add("17_err_syntax_args", "error_handling", [
    "REGISTER id=bad style=pop",
    "REGISTER id=bad style=pop instrument=piano tempo=fast",
    "REGISTER id=bad style=pop instrument=piano tempo=39",
    "REGISTER id=bad style=metal instrument=piano",
    "APPEND id=bad note=H4 dur=1 vel=80",
    "APPEND id=bad note=C4 dur=0 vel=80",
    "APPEND id=bad note=C4 dur=1 vel=128",
    "UPDATE id=bad index=1",
    "REMOVE id=bad",
    "REGISTER id=ok style=pop instrument=piano tempo=120",
    "APPEND id=ok note=C4 dur=1 vel=80",
    "EXIT"], "malformed fields followed by a valid recovery")
add("18_err_domain_recovery", "error_handling", [
    "REPORT id=ghost",
    "REGISTER id=dupe style=pop instrument=piano",
    "REGISTER id=dupe style=jazz instrument=guitar",
    "APPEND id=dupe note=C4 dur=1 vel=80",
    "UPDATE id=dupe index=0 dur=2",
    "UPDATE id=dupe index=2 vel=90",
    "ROLLBACK id=dupe",
    "ROLLBACK id=dupe",
    "APPEND id=dupe note=D4 dur=2 vel=90",
    "REPORT id=dupe",
    "EXIT"], "unknown id, duplicate id, index bounds, empty journal")
add("19_stress_scale", "stress", stress_scale(),
    "575-command scale run: 30 tracks, batch edits, reports, and queries")
add("20_stress_adversarial_churn", "stress", stress_churn(),
    "interleaved register/append/update/undo/remove/undo cycles")
(CASES / "manifest.json").write_text(
    json.dumps(MANIFEST, indent=2) + "\n", encoding="utf-8")
print("generated", len(MANIFEST["cases"]), "cases")
