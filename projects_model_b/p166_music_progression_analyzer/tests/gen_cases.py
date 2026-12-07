"""Deterministic 20-case corpus generator for the Model-B CLI contract."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
NOTES = ["C", "G", "A", "F", "D", "E", "B", "Bb", "F#", "Eb", "Ab", "C#"]
QUALITIES = ["maj", "min", "7", "maj7", "min7", "dim", "aug"]
CASES_LIST = []


def progression(rng, length=None):
    """Compose a valid comma-separated symbolic progression."""
    count = length if length is not None else rng.randint(1, 16)
    picked = []
    for _ in range(count):
        picked.append(rng.choice(NOTES) + ":" + rng.choice(QUALITIES))
    return ",".join(picked)


def add_case(case_id, tag, description, commands):
    """Write one .in file and register its manifest record."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(commands) + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    CASES_LIST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def define(ident, key="C", mode="major", chords="C:maj,G:maj"):
    """Build a canonical DEFINE command."""
    return "DEFINE id=%s key=%s mode=%s chords=%s" % (ident, key, mode, chords)


add_case("01_smoke_basic", "smoke", "Blank-line tolerance, defines, filter, report, exit.", [
    "",
    define("BASIC1", "C", "major", "C:maj,A:min,F:maj,G:7"),
    "",
    define("BASIC2", "A", "minor", "A:min,C:maj,E:7"),
    "FILTER sort=id",
    "REPORT top=2",
    "EXIT",
])

add_case("02_smoke_workflow", "smoke", "Mutation, query and rollback in one cross-command flow.", [
    define("FLOW1", "G", "major", "G:maj,C:maj,D:7"),
    "UPDATE id=FLOW1 mode=minor key=E",
    "FILTER id=FLOW1",
    "ROLLBACK n=1",
    "FILTER id=FLOW1",
    "REPORT top=1",
    "QUIT",
])

add_case("03_func_define_inspect", "functional", "Every quality, single-track inspection and quality scan.", [
    define("QALL", "C", "major", "C:maj,D:min,E:dim,F:aug,G:7,A:maj7,B:min7"),
    define("QONE", "F#", "minor", "F#:dim"),
    "FILTER id=QALL",
    "FILTER quality=dim",
    "FILTER quality=min7 sort=tension order=desc",
    "REPORT top=3",
    "EXIT",
])

add_case("04_func_update_atomic", "functional", "Each update field, no-op detection and replay.", [
    define("U1", "D", "major", "D:maj,F#:min,A:7"),
    "UPDATE id=U1 key=Bb",
    "FILTER id=U1",
    "UPDATE id=U1 mode=minor",
    "UPDATE id=U1 chords=Bb:min,Db:maj7,F:aug",
    "UPDATE id=U1 key=Bb",
    "FILTER id=U1",
    "ROLLBACK n=2",
    "FILTER id=U1",
    "EXIT",
])

add_case("05_func_remove_filter", "functional", "Removal, missing-id errors and empty exact lookup.", [
    define("R1", "C", "major", "C:maj,F:maj"),
    define("R2", "A", "minor", "A:min,D:min"),
    define("R3", "G", "major", "G:7,C:maj"),
    "REMOVE id=R2",
    "FILTER sort=id",
    "REMOVE id=R2",
    "FILTER id=R2",
    "REMOVE id=R1",
    "REPORT top=2",
    "EXIT",
])

add_case("06_func_rollback_chain", "functional", "Nested snapshot chain and exhausted-history diagnostic.", [
    define("A1", "C", "major", "C:maj"),
    define("B1", "G", "major", "G:maj"),
    "UPDATE id=A1 chords=C:min,F:dim",
    define("C1", "F", "major", "F:maj,A:7"),
    "REMOVE id=B1",
    "ROLLBACK n=2",
    "FILTER sort=id",
    "ROLLBACK n=1",
    "FILTER sort=id",
    "REPORT top=2",
    "ROLLBACK n=3",
    "EXIT",
])

add_case("07_func_filter_predicates", "functional", "Conjunctive key/mode/quality/length predicates.", [
    define("F1", "C", "major", "C:maj,F:maj,G:7"),
    define("F2", "C", "minor", "C:min,Eb:maj7,G:min"),
    define("F3", "G", "major", "G:maj,C:maj,D:7,E:min"),
    define("F4", "A", "minor", "A:min,D:dim,E:7"),
    define("F5", "Bb", "major", "Bb:maj7,Eb:maj"),
    define("F6", "C", "major", "C:aug"),
    "FILTER key=C",
    "FILTER mode=minor",
    "FILTER quality=maj7",
    "FILTER key=C mode=major min_len=2 max_len=4",
    "FILTER min_len=4 sort=length order=desc top=2",
    "EXIT",
])

add_case("08_func_sort_ties", "functional", "Primary ordering with deterministic id tie-breaks.", [
    define("T3", "C", "major", "C:maj,G:maj"),
    define("T1", "G", "major", "G:maj,D:maj"),
    define("T2", "D", "major", "D:maj,A:maj"),
    "FILTER sort=complexity order=desc",
    "FILTER sort=tension order=asc",
    "FILTER sort=length order=desc top=2",
    "FILTER sort=density order=desc",
    "FILTER sort=id order=desc top=1",
    "REPORT top=3",
    "EXIT",
])

add_case("09_func_report_stats", "functional", "Mean, median, extrema, quality histogram and leaders.", [
    define("M1", "C", "major", "C:maj"),
    define("M2", "G", "major", "G:maj,C:min"),
    define("M3", "A", "minor", "A:min,D:dim,E:7"),
    define("M4", "F", "major", "F:maj,A:min,C:7,Eb:maj7,G:min"),
    "REPORT",
    "REPORT top=0",
    "REPORT top=10",
    "EXIT",
])

add_case("10_func_quality_scan", "functional", "Per-quality membership and density ordering.", [
    define("K1", "C", "major", "C:maj,G:maj"),
    define("K2", "C", "major", "C:min,G:min"),
    define("K3", "C", "major", "C:7,G:7"),
    define("K4", "C", "major", "C:dim,G:dim"),
    define("K5", "C", "major", "C:aug,G:aug"),
    "FILTER quality=min sort=id",
    "FILTER quality=dim",
    "FILTER quality=aug sort=density order=desc",
    "FILTER min_len=2 max_len=2 top=3",
    "EXIT",
])

add_case("11_edge_empty", "boundary", "Empty registry report, filter and rollback guard.", [
    "",
    "REPORT",
    "FILTER",
    "FILTER top=0",
    "ROLLBACK",
    "FILTER id=GHOST",
    "EXIT",
])

add_case("12_edge_thresholds", "boundary", "Length boundaries, inverted ranges and top limits.", [
    define("E1", "C", "major", "C:maj"),
    define("E2", "C", "major", "C:maj,G:maj"),
    define("E8", "C", "major", progression(RNG, 8)),
    define("E16", "C", "major", progression(RNG, 16)),
    "FILTER min_len=1 max_len=1",
    "FILTER min_len=2 max_len=2",
    "FILTER min_len=8 max_len=16 sort=length",
    "FILTER min_len=9 max_len=9",
    "FILTER min_len=2 max_len=1",
    "FILTER top=64 sort=length order=desc",
    "FILTER top=0",
    "REPORT top=10",
    "EXIT",
])

add_case("13_edge_zero_neg_extremes", "boundary", "Zero, negative and maximum integer arguments.", [
    "FILTER top=-1",
    "ROLLBACK n=0",
    "REPORT top=-3",
    define("Z16", "C", "major", progression(RNG, 16)),
    "FILTER min_len=0",
    "FILTER max_len=17",
    "UPDATE id=Z16 chords=" + progression(RNG, 17),
    "REPORT top=0",
    "FILTER id=Z16 sort=density order=desc",
    "FILTER id=Z16 sort=tension order=asc",
    "EXIT",
])

add_case("14_edge_single_and_ties", "boundary", "Single-chord tracks and equal-score ordering.", [
    define("S1", "C", "major", "C:maj"),
    define("S2", "C", "major", "C:min"),
    define("S3", "C", "major", "C:7"),
    define("S4", "C", "major", "C:aug"),
    "FILTER sort=tension",
    "FILTER sort=complexity order=desc top=2",
    "REPORT top=4",
    "FILTER quality=maj",
    "EXIT",
])

add_case("15_cf_early_exits", "control_flow", "Blank guards, invalid exit arguments and QUIT break.", [
    "",
    define("CF1", "C", "major", "C:maj"),
    "EXIT extra=1",
    "",
    "FILTER id=CF1",
    "REPORT top=1",
    "QUIT",
    "DEFINE id=NEVER key=C mode=major chords=C:maj",
    "EXIT",
])

add_case("16_cf_loop_continue_break", "control_flow", "Errors continue the loop; guards short-circuit later work.", [
    "REPORT",
    "FILTER min_len=10",
    define("CF2", "G", "major", "G:maj,C:7"),
    "BOGUS id=CF2",
    "UPDATE id=CF2 mode=major",
    "FILTER top=0",
    "FILTER top=1 sort=complexity order=desc",
    "FILTER id=CF2 max_len=9",
    "REPORT top=0",
    "EXIT",
])

add_case("17_err_syntax_args", "error_handling", "Malformed tokens, duplicate keys, unknown keys and bad values.", [
    "DEFINE id=P1 key=C mode=major chords=C:maj junk",
    "DEFINE id=P2 key=C key=D mode=major chords=C:maj",
    "DEFINE id=P3 key=H mode=major chords=C:maj",
    "DEFINE id=1P key=C mode=major chords=C:maj",
    "DEFINE id=P4 key=C mode=Major chords=C:maj",
    "DEFINE id=P5 key=C mode=major chords=C:Major",
    "UPDATE id=P6",
    "DEFINE id=P7 key=C mode=major chords=C:maj top=1",
    "FILTER sort=tempo",
    "ROLLBACK n=abc",
    "EXIT foo=1",
    define("GOOD", "C", "major", "C:maj"),
    "FILTER id=GOOD",
    "EXIT",
])

add_case("18_err_domain_recovery", "error_handling", "Domain failures followed by successful recovery operations.", [
    define("D1", "C", "major", "C:maj"),
    define("D1", "G", "major", "G:maj"),
    "UPDATE id=MISSING key=G",
    "REMOVE id=MISSING",
    "ROLLBACK n=2",
    define("D2", "A", "minor", "A:min,E:7"),
    "FILTER sort=id",
    "UPDATE id=D1 chords=C:dim,F:aug",
    "ROLLBACK n=2",
    "REPORT top=1",
    "REMOVE id=GHOST",
    "FILTER",
    "EXIT",
])

lines = ["REPORT top=0"]
active = []
next_id = 0
for step in range(600):
    roll = RNG.randrange(12)
    if not active or roll < 4:
        if len(active) >= 24:
            victim = active.pop(0)
            lines.append("REMOVE id=" + victim)
        ident = "S%03d" % next_id
        next_id += 1
        lines.append(define(ident, RNG.choice(NOTES), RNG.choice(["major", "minor"]),
                            progression(RNG)))
        active.append(ident)
    elif roll < 7:
        ident = RNG.choice(active)
        lines.append("UPDATE id=%s chords=%s" % (ident, progression(RNG)))
    elif roll == 7:
        ident = active.pop(RNG.randrange(len(active)))
        lines.append("REMOVE id=" + ident)
    elif roll == 8:
        lines.append("ROLLBACK n=%d" % RNG.randint(1, 4))
    elif roll == 9:
        lines.append("FILTER mode=%s min_len=2 max_len=12 sort=%s order=%s top=3" % (
            RNG.choice(["major", "minor"]), RNG.choice(["id", "length", "complexity", "density"]),
            RNG.choice(["asc", "desc"])))
    elif roll == 10:
        lines.append("FILTER quality=%s sort=tension order=desc" % RNG.choice(QUALITIES))
    else:
        lines.append("REPORT top=%d" % RNG.randint(0, 5))
lines.append("FILTER sort=id top=5")
add_case("19_stress_scale", "stress", "600 deterministic mixed registry commands at scale.", lines)

lines = []
active = []
for step in range(700):
    phase = step % 12
    if phase <= 2:
        if len(active) >= 28:
            victim = active.pop(0)
            lines.append("REMOVE id=" + victim)
        ident = "X%03d" % step
        lines.append(define(ident, RNG.choice(NOTES), RNG.choice(["major", "minor"]),
                            progression(RNG)))
        active.append(ident)
    elif phase <= 5 and active:
        ident = RNG.choice(active)
        lines.append("UPDATE id=%s chords=%s" % (ident, progression(RNG)))
    elif phase == 6 and active:
        ident = active.pop(RNG.randrange(len(active)))
        lines.append("REMOVE id=" + ident)
    elif phase == 7:
        lines.append("ROLLBACK n=%d" % RNG.randint(1, 3))
    elif phase == 8:
        lines.append("FILTER key=%s sort=complexity order=desc top=2" % RNG.choice(NOTES))
    elif phase == 9:
        lines.append("FILTER mode=%s quality=%s top=4" % (
            RNG.choice(["major", "minor"]), RNG.choice(QUALITIES)))
    elif phase == 10:
        lines.append("REPORT top=%d" % RNG.randint(0, 4))
    else:
        lines.append("REMOVE id=GHOST%d" % step)
lines.append("FILTER sort=id top=3")
add_case("20_stress_adversarial_churn", "stress", "700 interleaved create/update/remove/rollback/query cycles.", lines)

manifest = {
    "schema_version": "2.0",
    "task_id": "p166_music_progression_analyzer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES_LIST,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(CASES_LIST))
