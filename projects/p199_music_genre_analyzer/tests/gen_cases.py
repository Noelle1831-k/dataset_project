"""Generate deterministic semantic-preservation cases for p199."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
GENRES = ["classical", "electronic", "jazz", "pop", "rock"]


def add_line(track_id, bpm, energy, acoustic, valence, duration):
    return "ADD {} {} {} {} {} {}".format(
        track_id, bpm, energy, acoustic, valence, duration)


def update_line(track_id, bpm, energy, acoustic, valence, duration):
    return "UPDATE {} {} {} {} {} {}".format(
        track_id, bpm, energy, acoustic, valence, duration)


def feature_lines(seed_id):
    return (40 + (seed_id * 17) % 181, (seed_id * 13) % 101,
            (seed_id * 7) % 101, (seed_id * 29) % 101,
            1000 + (seed_id * 9100) % 1199001)


def build_smoke():
    return [
        add_line(1, 118, 70, 30, 75, 210000),
        "PREDICT 1",
        "STATS",
        add_line(2, 90, 25, 90, 45, 320000),
        "RANK ALL 5",
        "UNDO",
        "STATS",
        "QUIT",
    ]


def build_func(which):
    if which == 0:
        return [add_line(10, 128, 80, 10, 65, 180000), "PREDICT 10",
                "STATS", "RANK electronic 3"]
    if which == 1:
        return [add_line(11, 90, 25, 90, 45, 240000),
                update_line(11, 140, 85, 20, 60, 250000),
                "PREDICT 11", "STATS"]
    if which == 2:
        return [add_line(12, 120, 45, 75, 55, 270000),
                add_line(13, 118, 70, 30, 75, 200000),
                "DEL 12", "PREDICT 12", "RANK ALL 5", "PREDICT 13"]
    if which == 3:
        return [add_line(14, 140, 85, 20, 60, 190000),
                update_line(14, 90, 25, 90, 45, 310000),
                "DEL 14", "UNDO", "UNDO", "UNDO", "STATS"]
    if which == 4:
        rows = [add_line(20, 118, 70, 30, 75, 200000),
                add_line(21, 128, 80, 10, 65, 180000),
                add_line(22, 140, 85, 20, 60, 210000)]
        rows += ["RANK ALL 2", "RANK rock 10", "RANK pop 1", "RANK jazz 4"]
        return rows
    if which == 5:
        rows = [add_line(30, 118, 70, 30, 75, 200000),
                add_line(31, 90, 25, 90, 45, 260000)]
        rows += ["STATS", "DEL 30", "STATS", "UNDO", "STATS"]
        return rows
    if which == 6:
        rows = []
        for index, name in enumerate(GENRES):
            profile = [(90, 25, 90, 45), (128, 80, 10, 65),
                       (120, 45, 75, 55), (118, 70, 30, 75),
                       (140, 85, 20, 60)][index]
            rows.append(add_line(40 + index, *profile, 200000 + index * 1000))
        rows += ["PREDICT 40", "PREDICT 41", "PREDICT 42",
                 "PREDICT 43", "PREDICT 44", "RANK ALL 9"]
        return rows
    if which == 7:
        rows = [add_line(50, 118, 70, 30, 75, 200000),
                add_line(51, 118, 70, 30, 75, 200000),
                update_line(50, 120, 45, 75, 55, 230000),
                "RANK ALL 3", "UNDO", "RANK ALL 3", "STATS",
                "DEL 51", "UNDO", "PREDICT 51", "STATS"]
        return rows
    return ["STATS", "RANK ALL 5"]


def build_boundary():
    rows = []
    rows.append(add_line(1, 40, 0, 0, 0, 1000))
    rows.append(add_line(2, 220, 100, 100, 100, 1200000))
    rows.append(add_line(3, 39, 50, 50, 50, 500000))
    rows.append(add_line(4, 221, 50, 50, 50, 500000))
    rows.append(add_line(5, 120, -1, 50, 50, 500000))
    rows.append(add_line(6, 120, 101, 50, 50, 500000))
    rows.append(add_line(7, 120, 50, 50, 50, 999))
    rows.append(add_line(8, 120, 50, 50, 50, 1200001))
    rows.append("PREDICT 1")
    rows.append("PREDICT 2")
    rows.append("RANK ALL 100")
    rows.append("STATS")
    return rows


def build_zero_negative():
    return [
        add_line(0, 120, 50, 50, 50, 500000),
        add_line(-7, 120, 50, 50, 50, 500000),
        add_line(9, -40, 50, 50, 50, 500000),
        add_line(10, 120, -100, -100, -100, -1000),
        update_line(99, 120, 50, 50, 50, 500000),
        "PREDICT -1",
        "RANK ALL -2",
        "RANK ALL 0",
        "UNDO",
        "STATS",
    ]


def build_ties():
    return [
        add_line(8, 118, 70, 30, 75, 200000),
        add_line(3, 118, 70, 30, 75, 200000),
        add_line(5, 118, 70, 30, 75, 200000),
        "PREDICT 8",
        "PREDICT 3",
        "RANK pop 10",
        "STATS",
    ]


def build_cf_early():
    return [
        add_line(1, 128, 80, 10, 65, 200000),
        "QUIT",
        add_line(2, 118, 70, 30, 75, 200000),
        "STATS",
    ]


def build_cf_loop():
    rows = []
    for track_id in range(1, 7):
        rows.append(add_line(track_id, 100 + track_id * 8,
                             track_id * 10, 50, 55, 180000 + track_id))
    rows += ["UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO"]
    rows += ["RANK ALL 100", "STATS", "PREDICT 2", "DEL 2", "UNDO"]
    return rows


def build_errors():
    return [
        "FROB 1 2",
        "ADD",
        "ADD 1 120 50 50",
        "ADD 1 xx 50 50 50 500000",
        "UPDATE 9 120 50 50 50 500000",
        "DEL",
        "DEL 77",
        "UNDO",
        "PREDICT",
        "PREDICT 44",
        "RANK ALL",
        "RANK tango 2",
        "RANK ALL 0",
        "STATS extra",
        add_line(1, 120, 50, 50, 50, 500000),
        "PREDICT 1",
        "STATS",
    ]


def build_domain_recovery():
    return [
        add_line(2, 118, 70, 30, 75, 200000),
        add_line(2, 90, 25, 90, 45, 240000),
        "DEL 2",
        "DEL 2",
        "UNDO",
        "UNDO",
        "PREDICT 2",
        update_line(2, 140, 85, 20, 60, 210000),
        "RANK rock 5",
        add_line(3, 128, 80, 10, 65, 180000),
        "UNDO",
        "RANK ALL 5",
    ]


def stress_add(rng):
    values = feature_lines(rng.randint(1, 120))
    return add_line(rng.randint(1, 120), *values)


def stress_update(rng):
    values = feature_lines(rng.randint(1, 120))
    return update_line(rng.randint(1, 120), *values)


def build_stress(which):
    rng = random.Random(2026 + which)
    rows = []
    for step in range(600):
        roll = rng.randint(0, 100)
        if roll < 34:
            rows.append(stress_add(rng))
        elif roll < 54:
            rows.append(stress_update(rng))
        elif roll < 67:
            rows.append("DEL {}".format(rng.randint(1, 120)))
        elif roll < 80:
            rows.append("UNDO")
        elif roll < 90:
            rows.append("PREDICT {}".format(rng.randint(1, 120)))
        elif roll < 97:
            genre = GENRES[rng.randint(0, len(GENRES) - 1)]
            if rng.randint(0, 7) == 0:
                genre = "ALL"
            rows.append("RANK {} {}".format(genre, rng.randint(1, 12)))
        else:
            rows.append("STATS")
    rows.append("RANK ALL 20")
    rows.append("STATS")
    rows.append("QUIT")
    return rows


def manifest_entry(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    in_path = CASES / (case_id + ".in")
    text = "\n".join(lines)
    if text:
        text += "\n"
    in_path.write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/{}.in".format(case_id),
        "out_file": "cases/{}.out".format(case_id),
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def main():
    cases = []
    cases.append(manifest_entry("01_smoke_basic", "smoke",
                                "Add, classify, and inspect statistics.", build_smoke()))
    cases.append(manifest_entry("02_smoke_workflow", "smoke",
                                "Full add-update-delete-undo workflow.",
                                build_smoke() + build_func(7)))
    funcs = [
        ("03_func_predict_profiles", build_func(0)),
        ("04_func_update_transition", build_func(1)),
        ("05_func_delete_recovery", build_func(2)),
        ("06_func_undo_chain", build_func(3)),
        ("07_func_rank_filters", build_func(4)),
        ("08_func_stats_mutation", build_func(5)),
        ("09_func_genre_branches", build_func(6)),
        ("10_func_mixed_state", build_func(7)),
    ]
    for case_id, lines in funcs:
        cases.append(manifest_entry(case_id, "functional",
                                    "Exercise command branches and cross-command state.", lines))
    cases.append(manifest_entry("11_edge_empty", "boundary",
                                "Empty and whitespace-only input.", ["", "   ", "\t", ""]))
    cases.append(manifest_entry("12_edge_thresholds", "boundary",
                                "Exact inclusive and exclusive feature limits.", build_boundary()))
    cases.append(manifest_entry("13_edge_zero_neg_extremes", "boundary",
                                "Zero, negative, and malformed numeric arguments.",
                                build_zero_negative()))
    cases.append(manifest_entry("14_edge_single_and_ties", "boundary",
                                "Repeated feature ties resolved by ascending id.", build_ties()))
    cases.append(manifest_entry("15_cf_early_exits", "control_flow",
                                "QUIT stops input scanning immediately.", build_cf_early()))
    cases.append(manifest_entry("16_cf_loop_continue_break", "control_flow",
                                "Repeated undo drains history, then ranking resumes.",
                                build_cf_loop()))
    cases.append(manifest_entry("17_err_syntax_args", "error_handling",
                                "Every syntax and argument error code followed by recovery.",
                                build_errors()))
    cases.append(manifest_entry("18_err_domain_recovery", "error_handling",
                                "Duplicate and missing-id domain errors with valid recovery.",
                                build_domain_recovery()))
    cases.append(manifest_entry("19_stress_scale", "stress",
                                "Six hundred deterministic mixed operations.",
                                build_stress(0)))
    cases.append(manifest_entry("20_stress_adversarial_churn", "stress",
                                "Six hundred interleaved churn and rollback operations.",
                                build_stress(1)))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p199_music_genre_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(cases)))


if __name__ == "__main__":
    main()
