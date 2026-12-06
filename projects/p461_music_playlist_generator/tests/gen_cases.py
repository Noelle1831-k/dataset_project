"""Generate the 22 deterministic semantic-preservation cases for p461."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
TASK_ID = "p461_music_playlist_generator"

GENRES = ["pop", "rock", "hip-hop", "folk", "jazz", "edm"]
MOODS = ["happy", "sad", "energetic", "calm", "angry"]


def song(sid, title, genre, mood, energy, dur, pop):
    return f"ADD {sid} {title} {genre} {mood} {energy} {dur} {pop}"


def add_many(count, prefix="s"):
    rows = []
    for i in range(count):
        sid = "%s%03d" % (prefix, i)
        rows.append(
            song(
                sid,
                "T%d" % i,
                GENRES[i % len(GENRES)],
                MOODS[i % len(MOODS)],
                (i * 7) % 101,
                60 + (i * 13) % 3500,
                (i * 11) % 101,
            )
        )
    return rows


def stress_scale():
    rng = random.Random(2026)
    rows = add_many(300)
    playlist_id = 0
    for step in range(300):
        pick = rng.randrange(100)
        if pick < 30:
            genre = GENRES[rng.randrange(len(GENRES))]
            low = rng.randrange(0, 60)
            high = low + rng.randrange(0, 41)
            rows.append(f"LIST {genre} any {low} {high}")
        elif pick < 55:
            rows.append("STATS")
        elif pick < 75:
            sid = "s%03d" % rng.randrange(300)
            field = ["energy", "pop", "dur"][rng.randrange(3)]
            if field == "dur":
                value = rng.randrange(1, 3601)
            else:
                value = rng.randrange(0, 101)
            rows.append(f"UPD {sid} {field} {value}")
        elif pick < 90:
            playlist_id += 1
            mood = MOODS[rng.randrange(len(MOODS))]
            genre = "any" if rng.randrange(2) == 0 else GENRES[rng.randrange(6)]
            rows.append(
                f"GEN p{playlist_id:03d} Mix{step} {mood} {genre} "
                f"{rng.randrange(1, 21)}"
            )
        else:
            rows.append("UNDO")
    rows.append("STATS")
    return rows


def stress_churn():
    rng = random.Random(2026)
    rows = []
    live = []
    playlist_id = 0
    for step in range(500):
        pick = rng.randrange(100)
        if pick < 34 and len(live) < 220:
            sid = "c%03d" % step
            rows.append(
                song(
                    sid,
                    "C%d" % step,
                    GENRES[rng.randrange(6)],
                    MOODS[rng.randrange(5)],
                    rng.randrange(0, 101),
                    rng.randrange(1, 3601),
                    rng.randrange(0, 101),
                )
            )
            live.append(sid)
        elif pick < 48 and live:
            sid = live[rng.randrange(len(live))]
            field = ["energy", "pop", "dur"][rng.randrange(3)]
            if field == "dur":
                value = rng.randrange(1, 3601)
            else:
                value = rng.randrange(0, 101)
            rows.append(f"UPD {sid} {field} {value}")
        elif pick < 61 and live:
            sid = live.pop(rng.randrange(len(live)))
            rows.append(f"DEL {sid}")
        elif pick < 75:
            playlist_id += 1
            rows.append(
                f"GEN q{playlist_id:03d} Churn{step} any any "
                f"{rng.randrange(1, 13)}"
            )
        elif pick < 88:
            genre = "any" if rng.randrange(3) == 0 else GENRES[rng.randrange(6)]
            rows.append(f"LIST {genre} any 0 100")
        else:
            rows.append("UNDO")
    rows.append("STATS")
    return rows


def build_cases():
    cases = []

    def add(cid, tag, description, lines, timeout_ms=2000):
        if isinstance(lines, list):
            body = "\n".join(lines) + "\n"
        else:
            body = lines
        cases.append(
            {
                "id": cid,
                "tag": tag,
                "in_file": f"cases/{cid}.in",
                "out_file": f"cases/{cid}.out",
                "expected_exit_code": 0,
                "timeout_ms": timeout_ms,
                "description": description,
                "body": body,
            }
        )

    add(
        "01_smoke_basic",
        "smoke",
        "Three adds, filtered listing and integer stats.",
        [
            song("s1", "Sunrise", "pop", "happy", 70, 210, 80),
            song("s2", "Storm", "rock", "angry", 90, 240, 60),
            song("s3", "Bloom", "pop", "calm", 40, 180, 75),
            "LIST pop any 0 100",
            "STATS",
        ],
    )
    add(
        "02_smoke_workflow",
        "smoke",
        "Generate, inspect, update, filter and undo in one flow.",
        [
            song("a1", "Amber", "pop", "happy", 65, 200, 70),
            song("a2", "Bassline", "hip-hop", "energetic", 85, 190, 88),
            song("a3", "Cedar", "folk", "calm", 35, 220, 55),
            "GEN m1 MorningMix happy any 5",
            "SHOW m1",
            "UPD a1 energy 90",
            "LIST any happy 0 100",
            "UNDO",
            "STATS",
        ],
    )
    add(
        "03_func_add_show",
        "functional",
        "Add six songs across genres and inspect a generated playlist.",
        add_many(6, "a")
        + [
            "GEN best BestMix any any 4",
            "SHOW best",
            "GEN calm CalmMix calm any 3",
            "SHOW calm",
        ],
    )
    add(
        "04_func_update_fields",
        "functional",
        "Every mutable field is updated and reflected by query output.",
        [
            song("u1", "Old", "pop", "happy", 50, 100, 50),
            song("u2", "Second", "rock", "sad", 20, 400, 10),
            "UPD u1 title NewName",
            "UPD u1 genre rock",
            "UPD u1 mood energetic",
            "UPD u1 energy 100",
            "UPD u1 dur 3600",
            "UPD u1 pop 0",
            "LIST any any 0 100",
            "STATS",
            "SHOW none",
            "UNDO",
            "UPD u1 pop 99",
            "STATS",
        ],
    )
    add(
        "05_func_delete_cascade",
        "functional",
        "Delete removes every playlist reference and undo repairs it.",
        [
            song("d1", "One", "pop", "happy", 80, 200, 90),
            song("d2", "Two", "pop", "happy", 60, 210, 70),
            song("d3", "Three", "rock", "sad", 40, 220, 50),
            "GEN listA Mix happy any 3",
            "GEN listB Mix any any 3",
            "DEL d2",
            "SHOW listA",
            "SHOW listB",
            "LIST any any 0 100",
            "UNDO",
            "SHOW listA",
            "SHOW listB",
            "STATS",
        ],
    )
    add(
        "06_func_gen_ranking",
        "functional",
        "Score ties resolved by popularity then ascending id, plus top-K cut.",
        [
            song("r1", "TieA", "pop", "happy", 50, 60, 50),
            song("r2", "TieB", "pop", "happy", 70, 60, 20),
            song("r3", "TieC", "pop", "happy", 50, 60, 50),
            song("r4", "Top", "edm", "energetic", 80, 120, 30),
            song("r5", "Low", "folk", "calm", 10, 300, 10),
            "GEN three TrioMix any any 3",
            "SHOW three",
            "GEN all AllMix any any 10",
            "SHOW all",
            "GEN one SingleMix any any 1",
            "SHOW one",
        ],
    )
    add(
        "07_func_query_filters",
        "functional",
        "Genre, mood and energy range combinations including empty results.",
        add_many(12, "q")
        + [
            "LIST pop any 0 100",
            "LIST any happy 0 100",
            "LIST rock sad 0 50",
            "LIST any any 100 100",
            "LIST jazz calm 0 0",
            "LIST pop happy 60 90",
            "LIST any any 0 100",
        ],
    )
    add(
        "08_func_undo_chain",
        "functional",
        "Five mutations unwound in reverse order with verification queries.",
        [
            song("h1", "First", "pop", "happy", 30, 100, 40),
            "GEN hp HpMix happy any 2",
            song("h2", "Second", "jazz", "calm", 55, 500, 65),
            "UPD h1 energy 95",
            "DEL h2",
            "SHOW hp",
            "UNDO",
            "SHOW hp",
            "UNDO",
            "UNDO",
            "SHOW hp",
            "UNDO",
            "STATS",
            "UNDO",
            "STATS",
            "UNDO",
        ],
    )
    add(
        "09_func_stats_report",
        "functional",
        "Even/odd medians, floored mean and a lexicographic genre tie-break.",
        [
            song("t1", "Alpha", "pop", "happy", 10, 100, 10),
            song("t2", "Beta", "rock", "sad", 20, 200, 20),
            song("t3", "Gamma", "pop", "calm", 30, 301, 30),
            song("t4", "Delta", "rock", "angry", 40, 400, 40),
            "STATS",
            "UPD t3 dur 300",
            "STATS",
            "DEL t1",
            "DEL t2",
            "STATS",
            "DEL t3",
            "STATS",
            "DEL t4",
            "STATS",
        ],
    )
    add(
        "10_func_genre_matrix",
        "functional",
        "Wildcard matrix across genres and moods with ascending id ordering.",
        add_many(18, "m")
        + [
            "GEN g1 PopHappy pop happy 6",
            "GEN g2 RockAny rock any 4",
            "GEN g3 AnyCalm any calm 5",
            "GEN g4 All any any 50",
            "SHOW g1",
            "SHOW g2",
            "SHOW g3",
            "SHOW g4",
        ],
    )
    add(
        "11_edge_empty",
        "boundary",
        "Whitespace-only stdin produces no output and exits zero.",
        "\n   \n\t\n \n\n",
    )
    add(
        "12_edge_thresholds",
        "boundary",
        "Exact numeric boundaries and just-outside values on both ends.",
        [
            song("e1", "Zero", "pop", "happy", 0, 1, 0),
            song("e2", "Hundred", "pop", "happy", 100, 3600, 100),
            song("e3", "Edge", "rock", "sad", 1, 2, 1),
            "LIST any any 0 0",
            "LIST any any 100 100",
            "LIST any any 0 100",
            "UPD e1 energy 100",
            "UPD e1 dur 3600",
            "UPD e1 pop 100",
            "LIST pop happy 100 100",
            song("e4", "High", "jazz", "calm", 101, 3600, 50),
            song("e5", "LowDur", "jazz", "calm", 50, 0, 50),
            song("e6", "HighPop", "jazz", "calm", 50, 60, 101),
            "GEN t1 Threshold any any 1",
            "GEN t2 Threshold any any 50",
            "STATS",
        ],
    )
    add(
        "13_edge_zero_neg",
        "boundary",
        "Negative numerics, zero counts and oversized integers are rejected.",
        [
            song("n1", "Neg", "pop", "happy", -1, 100, 50),
            song("n2", "NegDur", "pop", "happy", 50, -5, 50),
            song("n3", "NegPop", "pop", "happy", 50, 100, -20),
            "GEN neg NegMix any any 0",
            "GEN neg2 NegMix any any -3",
            "LIST any any -1 50",
            "LIST any any 50 -1",
            "LIST any any -5 200",
            "UPD n1 energy -5",
            "UPD n1 dur 9999999999",
            "ADD big Big pop happy 2147483648 100 50",
            "ADD z1 Zero pop happy 0 60 0",
            "LIST any any 0 0",
            "STATS",
        ],
    )
    add(
        "14_edge_single_ties",
        "boundary",
        "Single-song library, repeated generation and duplicate ids.",
        [
            song("only", "Solo", "pop", "happy", 50, 60, 50),
            "GEN one Mix happy any 5",
            "SHOW one",
            "GEN two Mix happy any 1",
            "SHOW two",
            "GEN three Mix any pop 3",
            "SHOW three",
            "ADD only Again pop happy 1 1 1",
            "LIST any any 0 100",
            "DEL only",
            "SHOW one",
            "UNDO",
            "SHOW one",
        ],
    )
    add(
        "15_cf_early_exits",
        "control_flow",
        "Early exits, ignored trailing commands and quit token handling.",
        [
            song("x1", "Keep", "pop", "happy", 10, 100, 10),
            "STATS",
            "SHOW missing",
            "STATS",
            "DEL x1",
            "DEL x1",
            "UNDO",
            "QUIT now",
            song("x2", "After", "pop", "happy", 20, 100, 20),
            "QUIT",
            "STATS",
            "ADD x3 Late pop happy 30 100 30",
        ],
    )
    add(
        "16_cf_loop_paths",
        "control_flow",
        "Filter continues, repeated generation, deletion and undo loops.",
        add_many(10, "f")
        + [
            "GEN f1 First happy any 10",
            "GEN f2 Second any calm 10",
            "GEN f3 Third any any 3",
            "LIST edm any 0 100",
            "LIST any angry 0 100",
            "DEL f002",
            "LIST any any 0 100",
            "GEN f4 Fourth happy any 10",
            "UNDO",
            "UNDO",
            "GEN f5 Fifth any any 10",
            "SHOW f5",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS",
        ],
    )
    add(
        "17_err_syntax_args",
        "error_handling",
        "Malformed arity, unknown commands and recovery afterwards.",
        [
            "NOPE whatever",
            "ADD s1 Title pop happy 50 100",
            "ADD s2 T pop happy 50 100 50 extra",
            "UPD s1 energy",
            "DEL",
            "DEL s1 extra",
            "SHOW",
            "SHOW p1 extra",
            "GEN p1 Name any any",
            "GEN p1 Name any any 5 extra",
            "LIST any any 0",
            "LIST any any 0 100 extra",
            "STATS extra",
            "UNDO extra",
            "",
            song("ok1", "Recover", "pop", "happy", 50, 100, 50),
            "STATS",
            "GEN good GoodMix happy any 2",
            "SHOW good",
        ],
    )
    add(
        "18_err_domain_recovery",
        "error_handling",
        "Duplicate, missing, field, range and empty-domain errors then recovery.",
        [
            song("g1", "Base", "pop", "happy", 50, 100, 50),
            song("g1", "Again", "pop", "happy", 60, 100, 60),
            "UPD g9 energy 10",
            "DEL g9",
            "SHOW g9",
            "UPD g1 tempo 120",
            "UPD g1 energy 101",
            "UPD g1 dur 0",
            "UPD g1 pop -1",
            "GEN g1 DupMix any any 3",
            "GEN empty NoneMix jazz calm 4",
            "LIST any any 80 20",
            "UNDO",
            "SHOW g1",
            song("g2", "Second", "rock", "sad", 40, 200, 40),
            "GEN valid ValidMix any any 5",
            "SHOW valid",
            "UPD g1 title Renamed",
            "LIST pop happy 0 100",
            "STATS",
        ],
    )
    add(
        "19_stress_scale",
        "stress",
        "Six hundred deterministic adds, filters, stats, updates and generations.",
        stress_scale(),
    )
    add(
        "20_stress_adversarial_churn",
        "stress",
        "Five hundred interleaved add/update/delete/generate/list/undo steps.",
        stress_churn(),
    )
    add(
        "21_func_multi_playlist",
        "functional",
        "Overlapping playlists, update propagation and delete rollback.",
        [
            song("p1", "Air", "pop", "happy", 30, 180, 40),
            song("p2", "Beat", "edm", "energetic", 90, 200, 95),
            song("p3", "Cloud", "folk", "calm", 20, 240, 30),
            song("p4", "Drive", "rock", "angry", 70, 210, 65),
            "GEN mixA MixA any any 4",
            "GEN mixB MixB happy any 3",
            "GEN mixC MixC any energetic 2",
            "SHOW mixA",
            "SHOW mixB",
            "SHOW mixC",
            "UPD p2 energy 10",
            "SHOW mixA",
            "SHOW mixC",
            "DEL p1",
            "SHOW mixA",
            "SHOW mixB",
            "UNDO",
            "SHOW mixA",
            "SHOW mixB",
            "STATS",
        ],
    )
    add(
        "22_boundary_capacity",
        "boundary",
        "Library and playlist capacity limits with reuse after deletion.",
        add_many(512, "cap")
        + [
            song("cap512", "Overflow", "pop", "happy", 50, 100, 50),
            "DEL cap000",
            song("cap000", "Reuse", "pop", "happy", 50, 100, 50),
            "STATS",
        ]
        + [f"GEN p{i:03d} Cap{i} any any 5" for i in range(64)]
        + ["GEN p064 TooMany any any 5", "SHOW p000", "SHOW p063"],
        timeout_ms=5000,
    )
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    for old in CASES.glob("*.in"):
        old.unlink()
    cases = build_cases()
    manifest_cases = []
    for case in cases:
        body = case["body"]
        path = CASES / f"{case['id']}.in"
        path.write_text(body, encoding="utf-8")
        manifest_cases.append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": case["in_file"],
                "out_file": case["out_file"],
                "expected_exit_code": case["expected_exit_code"],
                "timeout_ms": case["timeout_ms"],
                "description": case["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
