#!/usr/bin/env python3
"""Generate the deterministic 20-case beatmaker regression corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
SOUNDS = ("kick", "snare", "hat", "clap", "tom")
CASES = []


def add(case_id, tag, description, lines):
    CASES.append((case_id, tag, description, list(lines)))


add("01_smoke_basic", "smoke", "Define, place and inspect one pattern.", [
    "DEFINE id=intro sound=kick steps=16",
    "PLACE id=intro step=0 velocity=110",
    "PLACE id=intro step=4",
    "REPORT id=intro",
    "EXIT",
])

add("02_smoke_workflow", "smoke", "Two patterns, config, filter and summary.", [
    "CONFIG bpm=110 swing=35 quantize=4",
    "DEFINE id=verse sound=snare steps=16",
    "DEFINE id=shaker sound=hat steps=16",
    "PLACE id=verse step=0 velocity=120",
    "PLACE id=shaker step=2 velocity=90",
    "FILTER order=id",
    "REPORT mode=leaderboard metric=velocity top=2",
    "REPORT mode=summary",
    "QUIT",
])

add("03_func_define_inspect", "functional", "Optional default velocity and long-grid metrics.", [
    "DEFINE id=wide sound=tom steps=64 velocity=1",
    "PLACE id=wide step=0 velocity=127",
    "PLACE id=wide step=63",
    "REPORT id=wide",
    "DEFINE id=short sound=clap steps=8",
    "PLACE id=short step=7 velocity=60",
    "REPORT id=short",
    "REPORT mode=summary",
    "EXIT",
])

add("04_func_place_remove", "functional", "Replacement, clearing and dense alert transitions.", [
    "DEFINE id=hat16 sound=hat steps=16",
    "PLACE id=hat16 step=0 velocity=127",
    "PLACE id=hat16 step=0 velocity=40",
    "REMOVE id=hat16 step=0",
    "PLACE id=hat16 step=0",
    "PLACE id=hat16 step=1",
    "PLACE id=hat16 step=2",
    "PLACE id=hat16 step=3",
    "PLACE id=hat16 step=4",
    "PLACE id=hat16 step=5",
    "PLACE id=hat16 step=6",
    "PLACE id=hat16 step=7",
    "REMOVE id=hat16 step=3",
    "PLACE id=hat16 step=3",
    "REMOVE id=hat16 step=15",
    "EXIT",
])

add("05_func_filter_orders", "functional", "Sound/range predicates plus all ranking orders.", [
    "DEFINE id=p1 sound=kick steps=16",
    "DEFINE id=p2 sound=snare steps=16",
    "DEFINE id=p3 sound=hat steps=16",
    "DEFINE id=p4 sound=kick steps=16",
    "DEFINE id=p5 sound=tom steps=8",
    "PLACE id=p1 step=0",
    "PLACE id=p1 step=2",
    "PLACE id=p1 step=4",
    "PLACE id=p2 step=0",
    "PLACE id=p2 step=2",
    "PLACE id=p3 step=0",
    "PLACE id=p3 step=1",
    "PLACE id=p3 step=2",
    "PLACE id=p3 step=3",
    "PLACE id=p3 step=4",
    "PLACE id=p3 step=5",
    "PLACE id=p5 step=0",
    "PLACE id=p5 step=1",
    "PLACE id=p5 step=2",
    "PLACE id=p5 step=3",
    "PLACE id=p5 step=4",
    "FILTER sound=all min_hits=2 max_hits=5 order=hits",
    "FILTER sound=kick order=density top=2",
    "FILTER min_hits=0 max_hits=0 order=id",
    "FILTER sound=clap",
    "FILTER order=energy top=3",
    "REPORT mode=leaderboard metric=density top=5",
    "REPORT mode=summary",
    "EXIT",
])

add("06_func_config_energy", "functional", "Config replacement, validation and energy ranking.", [
    "DEFINE id=low sound=kick steps=16",
    "DEFINE id=high sound=snare steps=16",
    "PLACE id=low step=0 velocity=50",
    "PLACE id=high step=0 velocity=120",
    "CONFIG bpm=200 swing=100 quantize=1",
    "REPORT mode=leaderboard metric=energy top=2",
    "REPORT mode=summary",
    "CONFIG bpm=40 swing=0 quantize=8",
    "REPORT mode=leaderboard metric=energy top=2",
    "CONFIG bpm=39 swing=0 quantize=8",
    "CONFIG bpm=90 swing=10 quantize=3",
    "CONFIG bpm=180 swing=20",
    "CONFIG bpm=90 swing=10 quantize=2",
    "EXIT",
])

add("07_func_rollback_chain", "functional", "Nested snapshot restores across edits and config.", [
    "DEFINE id=tape sound=hat steps=16",
    "PLACE id=tape step=0 velocity=80",
    "PLACE id=tape step=1 velocity=90",
    "REMOVE id=tape step=1",
    "CONFIG bpm=150 swing=70 quantize=2",
    "ROLLBACK count=2",
    "REPORT id=tape",
    "REPORT mode=summary",
    "ROLLBACK count=1",
    "REPORT id=tape",
    "ROLLBACK count=2",
    "REPORT id=tape",
    "DEFINE id=tape sound=kick steps=8",
    "PLACE id=tape step=0",
    "REPORT id=tape",
    "EXIT",
])

add("08_func_leaderboard_ties", "functional", "Multi-key tie breaking by id and velocity.", [
    "DEFINE id=gamma sound=hat steps=16",
    "DEFINE id=alpha sound=hat steps=16",
    "DEFINE id=beta sound=hat steps=16",
    "PLACE id=gamma step=0 velocity=110",
    "PLACE id=gamma step=4 velocity=120",
    "PLACE id=alpha step=0 velocity=110",
    "PLACE id=alpha step=4 velocity=100",
    "PLACE id=beta step=0 velocity=100",
    "PLACE id=beta step=4 velocity=100",
    "REPORT mode=leaderboard metric=hits top=3",
    "REPORT mode=leaderboard metric=velocity top=3",
    "REPORT mode=leaderboard metric=density top=3",
    "EXIT",
])

add("09_func_summary_stats", "functional", "Even-count median and nearest-rank percentile.", [
    "DEFINE id=a sound=kick steps=16",
    "DEFINE id=b sound=snare steps=16",
    "DEFINE id=c sound=hat steps=16",
    "DEFINE id=d sound=clap steps=16",
    "PLACE id=b step=0",
    "PLACE id=c step=0",
    "PLACE id=c step=1",
    "PLACE id=d step=0",
    "PLACE id=d step=1",
    "PLACE id=d step=2",
    "REPORT mode=summary",
    "FILTER min_hits=1 max_hits=2 order=hits",
    "EXIT",
])

add("10_func_full_pipeline", "functional", "Cross-command state through edit, rank and undo.", [
    "DEFINE id=intro sound=kick steps=16",
    "DEFINE id=groove sound=snare steps=32",
    "PLACE id=intro step=0 velocity=100",
    "PLACE id=intro step=8 velocity=110",
    "PLACE id=groove step=1 velocity=70",
    "PLACE id=groove step=5 velocity=80",
    "PLACE id=groove step=9 velocity=90",
    "CONFIG bpm=128 swing=65 quantize=4",
    "FILTER order=energy top=2",
    "REPORT mode=leaderboard metric=energy top=2",
    "PLACE id=groove step=13 velocity=120",
    "ROLLBACK count=1",
    "REPORT id=groove",
    "REPORT mode=summary",
    "DEFINE id=outro sound=clap steps=8",
    "PLACE id=outro step=7 velocity=127",
    "REPORT id=outro",
    "EXIT",
])

add("11_edge_empty", "boundary", "Blanks, empty repository and empty rankings.", [
    "",
    "   ",
    "FILTER",
    "REPORT mode=summary",
    "REPORT mode=leaderboard metric=hits top=3",
    "QUIT",
])

add("12_edge_thresholds", "boundary", "Exact half-grid alerts and min/max hit sweeps.", [
    "DEFINE id=hat16 sound=hat steps=16",
    "PLACE id=hat16 step=0",
    "PLACE id=hat16 step=1",
    "PLACE id=hat16 step=2",
    "PLACE id=hat16 step=3",
    "PLACE id=hat16 step=4",
    "PLACE id=hat16 step=5",
    "PLACE id=hat16 step=6",
    "PLACE id=hat16 step=7",
    "REMOVE id=hat16 step=7",
    "PLACE id=hat16 step=8",
    "FILTER sound=hat min_hits=7 max_hits=8 order=hits",
    "DEFINE id=kick8 sound=kick steps=8",
    "PLACE id=kick8 step=0",
    "PLACE id=kick8 step=1",
    "PLACE id=kick8 step=2",
    "PLACE id=kick8 step=3",
    "PLACE id=kick8 step=8",
    "REPORT mode=summary",
    "EXIT",
])

add("13_edge_zero_neg_extremes", "boundary", "Zero, negative and endpoint argument handling.", [
    "CONFIG bpm=40 swing=0 quantize=0",
    "DEFINE id=min sound=clap steps=8",
    "CONFIG bpm=240 swing=100 quantize=8",
    "PLACE id=min step=7 velocity=127",
    "PLACE id=min step=-1 velocity=1",
    "PLACE id=min step=0 velocity=0",
    "DEFINE id=too_small sound=tom steps=7",
    "DEFINE id=too_big sound=tom steps=65",
    "ROLLBACK count=0",
    "FILTER min_hits=-1 max_hits=5",
    "REPORT mode=summary",
    "EXIT",
])

add("14_edge_single_and_ties", "boundary", "Single empty pattern and exact identifier ties.", [
    "DEFINE id=solo sound=tom steps=32",
    "FILTER min_hits=1",
    "REPORT id=solo",
    "REPORT mode=leaderboard metric=density top=1",
    "DEFINE id=twin sound=tom steps=32",
    "PLACE id=solo step=3",
    "PLACE id=twin step=3",
    "REPORT mode=leaderboard metric=hits top=2",
    "FILTER order=velocity",
    "EXIT",
])

add("15_cf_early_exits", "control_flow", "EXIT short-circuits all trailing commands.", [
    "DEFINE id=stop sound=kick steps=8",
    "PLACE id=stop step=0",
    "EXIT",
    "PLACE id=stop step=1",
    "REPORT id=stop",
    "QUIT",
])

add("16_cf_loop_continue_break", "control_flow", "Recoverable loop continues, QUIT breaks the loop.", [
    "DEFINE id=flow sound=snare steps=16",
    "BADCOMMAND",
    "PLACE id=flow step=0",
    "REMOVE id=flow step=0",
    "NOPE x=1",
    "PLACE id=flow step=1 velocity=75",
    "REPORT id=flow",
    "FILTER order=id",
    "QUIT",
    "PLACE id=flow step=15",
])

add("17_err_syntax_args", "error_handling", "Syntax, duplicate keys, types and extra args recover.", [
    "DANCE",
    "DEFINE id=base sound=kick steps=16",
    "DEFINE id=missing",
    "DEFINE id=dup sound=kick steps=16 steps=32",
    "DEFINE id=extra sound=kick steps=8 extra=1",
    "DEFINE id=bad_sound sound=violin steps=16",
    "DEFINE id=bad_int sound=kick steps=sixteen",
    "DEFINE id=bad_id! sound=kick steps=16",
    "PLACE id=base step=-2",
    "PLACE id=base step=abc",
    "REMOVE id=base step=0",
    "REPORT mode=leaderboard metric=hits",
    "REPORT id=base extra=1",
    "FILTER min_hits=5 max_hits=2",
    "DEFINE id=ok sound=kick steps=16",
    "PLACE id=ok step=0",
    "REPORT id=ok",
    "EXIT",
])

add("18_err_domain_recovery", "error_handling", "Duplicates, missing ids and rollback pores recover.", [
    "DEFINE id=dup sound=hat steps=16",
    "DEFINE id=dup sound=hat steps=16",
    "PLACE id=ghost step=0",
    "REMOVE id=dup step=0",
    "ROLLBACK count=1",
    "REPORT id=dup",
    "ROLLBACK count=99",
    "DEFINE id=dup sound=hat steps=16",
    "PLACE id=dup step=0",
    "PLACE id=dup step=1",
    "REMOVE id=ghost step=3",
    "FILTER order=hits",
    "REPORT mode=summary",
    "EXIT",
])

stress_lines = []
rng = random.Random(7777)
for index in range(20):
    stress_lines.append("DEFINE id=bulk{} sound={} steps=32".format(index, SOUNDS[index % 5]))
for index in range(480):
    ident = "bulk{}".format(rng.randrange(20))
    step = rng.randrange(32)
    if rng.randrange(100) < 28:
        stress_lines.append("REMOVE id={} step={}".format(ident, step))
    else:
        stress_lines.append("PLACE id={} step={} velocity={}".format(
            ident, step, rng.randrange(40, 128)))
for index in range(40):
    stress_lines.append("FILTER sound={} min_hits={} max_hits=16 order={} top=5".format(
        SOUNDS[index % 5], index % 5, ("hits", "density", "velocity", "energy")[index % 4]))
for index in range(20):
    stress_lines.append("REPORT mode=leaderboard metric={} top=5".format(
        ("hits", "density", "velocity", "energy")[index % 4]))
for index in range(40):
    stress_lines.append("REPORT id=bulk{}".format(index % 20))
stress_lines.append("REPORT mode=summary")
stress_lines.append("EXIT")
add("19_stress_scale", "stress", "600-command seeded scale run over twenty patterns.", stress_lines)

churn_lines = []
for cycle in range(18):
    ident = "churn{}".format(cycle)
    churn_lines.append("DEFINE id={} sound={} steps=16".format(ident, SOUNDS[cycle % 5]))
    for step in range(8):
        churn_lines.append("PLACE id={} step={} velocity={}".format(
            ident, step, 60 + ((cycle + step * 3) % 60)))
    churn_lines.append("CONFIG bpm={} swing={} quantize=4".format(
        80 + (cycle % 8) * 20, (cycle * 7) % 100))
    churn_lines.append("REPORT id={}".format(ident))
    churn_lines.append("ROLLBACK count=4")
    churn_lines.append("FILTER order=energy top=5")
    for step in (0, 2, 4, 6):
        churn_lines.append("REMOVE id={} step={}".format(ident, step))
    churn_lines.append("REPORT mode=summary")
churn_lines.append("EXIT")
add("20_stress_adversarial_churn", "stress", "Interleaved create/edit/config/undo/query cycles.", churn_lines)


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, description, lines in CASES:
        path = CASES_DIR / (case_id + ".in")
        path.write_text("\n".join(lines) + "\n", encoding="utf-8")
        manifest_cases.append({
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
        "task_id": "p292_music_beatmaker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(manifest_cases)))


if __name__ == "__main__":
    main()
