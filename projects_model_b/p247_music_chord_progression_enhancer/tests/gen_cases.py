"""Generate deterministic Model-B protocol cases for the chord engine."""

import json
import random
from pathlib import Path

TASK_ID = "p247_music_chord_progression_enhancer"
ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
ROOTS = ("C", "D", "E", "F", "G", "A", "B")
QUALITIES = ("maj", "min", "sus4", "min7", "dom7", "dim7")
CASES = []


def add_case(case_id, tag, description, lines):
    """Register one input file and its manifest entry."""
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    filename = case_id + ".in"
    (CASE_DIR / filename).write_text("\n".join(lines) + "\n", encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + filename,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_static_cases():
    add_case("01_smoke_basic", "smoke", "Define one chord, query, and leave via EOF", [
        "DEFINE A C maj 4",
        "FILTER",
        "REPORT",
    ])
    add_case("02_smoke_workflow", "smoke", "Small progression with update and rollback", [
        "DEFINE A C maj 2",
        "DEFINE B G dom7 3",
        "DEFINE C A min7 4",
        "UPDATE B quality min7",
        "SUGGEST A",
        "FILTER quality=min7",
        "REPORT",
        "ROLLBACK 1",
        "FILTER sort=score",
        "QUIT",
    ])
    add_case("03_func_qualities", "functional", "All six qualities and score ordering", [
        "DEFINE P1 C maj 1",
        "DEFINE P2 D min 2",
        "DEFINE P3 E sus4 3",
        "DEFINE P4 F min7 4",
        "DEFINE P5 G dom7 5",
        "DEFINE P6 A dim7 6",
        "FILTER sort=score",
        "REPORT",
    ])
    add_case("04_func_updates", "functional", "Root, quality, and duration updates", [
        "DEFINE A C maj 2",
        "DEFINE B G dom7 4",
        "DEFINE C A min7 3",
        "UPDATE B root E",
        "UPDATE B quality min",
        "UPDATE B beats 8",
        "UPDATE C beats 16",
        "FILTER sort=score",
        "REPORT",
    ])
    add_case("05_func_remove", "functional", "Removal closes the progression gap", [
        "DEFINE A C maj 2",
        "DEFINE B D min 2",
        "DEFINE C E min7 3",
        "DEFINE D G dom7 4",
        "REMOVE B",
        "FILTER",
        "UPDATE C root F",
        "SUGGEST D",
        "REPORT",
    ])
    add_case("06_func_ranges", "functional", "Root, quality, and duration predicates", [
        "DEFINE R1 C maj 1",
        "DEFINE R2 D min 2",
        "DEFINE R3 E min7 3",
        "DEFINE R4 F dom7 4",
        "DEFINE R5 G sus4 5",
        "FILTER min_beats=2 max_beats=4",
        "FILTER root=F",
        "FILTER quality=min7",
        "FILTER root=C min_beats=2",
        "FILTER max_beats=0",
        "FILTER min_beats=8 max_beats=2",
    ])
    add_case("07_func_sort", "functional", "Score ties fall back to ID ordering", [
        "DEFINE A C maj 2",
        "DEFINE B E maj 2",
        "DEFINE C G maj 2",
        "FILTER sort=score",
        "FILTER sort=id",
        "FILTER sort=score limit=2",
        "FILTER limit=1",
    ])
    add_case("08_func_rollback", "functional", "Multi-step rollback followed by new work", [
        "DEFINE A C maj 2",
        "DEFINE B F min 3",
        "DEFINE C G dom7 4",
        "DEFINE D A min7 2",
        "ROLLBACK 2",
        "REPORT",
        "DEFINE E B sus4 5",
        "ROLLBACK 1",
        "FILTER sort=score",
    ])
    add_case("09_func_suggest", "functional", "Enhancement formulas across all qualities", [
        "DEFINE M1 C maj 2",
        "DEFINE M2 D min 3",
        "DEFINE M3 E sus4 4",
        "DEFINE M4 F min7 1",
        "DEFINE M5 G dom7 16",
        "DEFINE M6 A dim7 7",
        "SUGGEST M1",
        "SUGGEST M2",
        "SUGGEST M3",
        "SUGGEST M4",
        "SUGGEST M5",
        "SUGGEST M6",
    ])
    add_case("10_func_report", "functional", "Aggregate refresh after update and removal", [
        "DEFINE A C maj 1",
        "DEFINE B E min 2",
        "DEFINE C G dim7 3",
        "DEFINE D B sus4 4",
        "REPORT",
        "UPDATE C beats 8",
        "REPORT",
        "REMOVE B",
        "REPORT",
        "ROLLBACK 2",
        "REPORT",
    ])
    add_case("11_edge_empty", "boundary", "Queries and rollback against an empty registry", [
        "FILTER",
        "REPORT",
        "SUGGEST Z",
        "ROLLBACK 1",
        "DEFINE Z C maj 1",
        "ROLLBACK 1",
        "FILTER",
        "REPORT",
        "EXIT",
    ])
    add_case("12_edge_thresholds", "boundary", "Exact lower and upper beat boundaries", [
        "DEFINE L1 C maj 1",
        "DEFINE H1 G dom7 16",
        "DEFINE M1 D min 8",
        "FILTER min_beats=1 max_beats=1",
        "FILTER min_beats=16 max_beats=16",
        "FILTER min_beats=2 max_beats=15",
        "UPDATE L1 beats 16",
        "FILTER min_beats=16",
        "FILTER min_beats=17",
        "FILTER max_beats=0",
        "FILTER min_beats=16 max_beats=1",
    ])
    add_case("13_edge_extremes", "boundary", "Zero, negative, oversized, and limit sweeps", [
        "DEFINE X C maj 0",
        "DEFINE X C maj 16",
        "DEFINE Y c MAJ 1",
        "DEFINE Z C maj -1",
        "DEFINE W C maj 17",
        "UPDATE X beats 0",
        "UPDATE X beats 17",
        "UPDATE Y beats 16",
        "FILTER limit=0",
        "FILTER limit=51",
        "FILTER min_beats=0",
        "ROLLBACK 0",
        "ROLLBACK 1001",
        "REMOVE X",
        "REPORT",
    ])
    add_case("14_edge_ties", "boundary", "Single chord, equal scores, and top-K cuts", [
        "DEFINE A C maj 2",
        "FILTER sort=score limit=1",
        "SUGGEST A",
        "REPORT",
        "DEFINE B E maj 2",
        "DEFINE C G maj 2",
        "FILTER sort=score",
        "FILTER sort=id",
        "REMOVE A",
        "FILTER",
        "REPORT",
    ])
    add_case("15_cf_early_exit", "control_flow", "EXIT short-circuits all following input", [
        "DEFINE A C maj 2",
        "",
        "FILTER sort=id",
        "EXIT",
        "DEFINE Z G dom7 4",
        "REPORT",
    ])
    add_case("16_cf_continue", "control_flow", "Blank lines and recoverable errors do not stop the loop", [
        "",
        "DEFINE A C maj 2",
        "",
        "BOGUS",
        "DEFINE B D min 3",
        "DEFINE A E maj 4",
        "UPDATE Q beats 2",
        "FILTER min_beats=2 max_beats=4 sort=score",
        "QUIT",
        "REPORT",
    ])
    add_case("17_err_syntax", "error_handling", "Arity, identifier, root, quality, and field errors", [
        "DEFINE",
        "DEFINE A C maj",
        "DEFINE A C maj 1 extra",
        "DEFINE 12345678901234567 C maj 1",
        "DEFINE A H maj 1",
        "DEFINE A C major 1",
        "DEFINE A C maj x",
        "UPDATE A",
        "UPDATE A mode 2",
        "UPDATE A beats 2 extra",
        "REMOVE",
        "SUGGEST",
        "ROLLBACK",
        "FILTER foo=bar",
        "NOPE arg",
        "REPORT",
    ])
    add_case("18_err_recovery", "error_handling", "Domain failures followed by valid recovery", [
        "DEFINE A C maj 2",
        "DEFINE A D min 3",
        "UPDATE P beats 4",
        "REMOVE P",
        "SUGGEST P",
        "ROLLBACK 9",
        "FILTER root=H",
        "FILTER quality=bad",
        "FILTER min_beats=5 max_beats=2",
        "FILTER limit=99",
        "DEFINE B G dom7 3",
        "FILTER sort=score",
        "SUGGEST B",
        "ROLLBACK 1",
        "REPORT",
        "FILTER",
    ])


def build_scale_case(rng):
    lines = []
    live = []
    for index in range(40):
        cid = "S{:03d}".format(index)
        lines.append("DEFINE {} {} {} {}".format(
            cid, rng.choice(ROOTS), rng.choice(QUALITIES), rng.randint(1, 16)))
        live.append(cid)
    for step in range(600):
        pick = rng.randrange(8)
        if pick < 2:
            cid = "N{:03d}".format(step)
            lines.append("DEFINE {} {} {} {}".format(
                cid, rng.choice(ROOTS), rng.choice(QUALITIES), rng.randint(1, 16)))
            live.append(cid)
        elif pick < 4 and live:
            cid = live[rng.randrange(len(live))]
            field = rng.choice(("root", "quality", "beats"))
            if field == "root":
                value = rng.choice(ROOTS)
            elif field == "quality":
                value = rng.choice(QUALITIES)
            else:
                value = str(rng.randint(1, 16))
            lines.append("UPDATE {} {} {}".format(cid, field, value))
        elif pick == 4 and live:
            cid = live[rng.randrange(len(live))]
            lines.append("REMOVE " + cid)
        elif pick == 5:
            bits = []
            if rng.randrange(3) == 0:
                bits.append("root=" + rng.choice(ROOTS))
            if rng.randrange(3) == 0:
                bits.append("quality=" + rng.choice(QUALITIES))
            if rng.randrange(3) == 0:
                low = rng.randint(1, 12)
                bits.append("min_beats={}".format(low))
                bits.append("max_beats={}".format(rng.randint(low, 16)))
            if rng.randrange(2) == 0:
                bits.append("sort=" + rng.choice(("id", "score")))
            if rng.randrange(3) == 0:
                bits.append("limit={}".format(rng.randint(1, 20)))
            lines.append("FILTER" + (" " + " ".join(bits) if bits else ""))
        elif pick == 6 and live:
            lines.append("SUGGEST " + live[rng.randrange(len(live))])
        elif rng.randrange(2) == 0:
            lines.append("ROLLBACK {}".format(rng.randint(1, 4)))
        else:
            lines.append("REPORT")
    add_case("19_stress_scale", "stress", "640 seeded definitions and interleaved operations", lines + ["EXIT"])


def build_churn_case(rng):
    lines = []
    live = []
    for step in range(700):
        phase = step % 7
        if phase == 0:
            cid = "C{:03d}".format(step)
            lines.append("DEFINE {} {} {} {}".format(
                cid, rng.choice(ROOTS), rng.choice(QUALITIES), rng.randint(1, 16)))
            live.append(cid)
        elif phase == 1 and live:
            cid = live[rng.randrange(len(live))]
            field = rng.choice(("root", "quality", "beats"))
            if field == "root":
                value = rng.choice(ROOTS)
            elif field == "quality":
                value = rng.choice(QUALITIES)
            else:
                value = str(rng.randint(1, 16))
            lines.append("UPDATE {} {} {}".format(cid, field, value))
        elif phase == 2 and live:
            lines.append("SUGGEST " + live[rng.randrange(len(live))])
        elif phase == 3:
            lines.append("FILTER sort=score limit={}".format(rng.randint(1, 8)))
        elif phase == 4 and live:
            index = rng.randrange(len(live))
            lines.append("REMOVE " + live.pop(index))
        elif phase == 5:
            lines.append("ROLLBACK {}".format(rng.randint(1, 3)))
        elif phase == 6:
            lines.append("REPORT")
        else:
            lines.append("FILTER sort=id")
    add_case("20_stress_churn", "stress", "700 interleaved create, mutate, remove, rollback, and query cycles", lines + ["EXIT"])


def main():
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    for old in CASE_DIR.glob("*.in"):
        old.unlink()
    build_static_cases()
    rng = random.Random(7777)
    build_scale_case(rng)
    build_churn_case(rng)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(CASES)))


if __name__ == "__main__":
    main()
