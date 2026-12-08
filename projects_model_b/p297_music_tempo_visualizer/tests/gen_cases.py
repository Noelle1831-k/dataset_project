"""Deterministically generate the Model-B protocol case corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
rng = random.Random(7777)
STYLES = ("wave", "bars", "heat")
MANIFEST = []


def add(case_id, tag, lines, description):
    """Write one input case and register its manifest entry."""
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(lines).strip() + "\n", encoding="utf-8")
    MANIFEST.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def make_stress_scale():
    """Build a long valid workload over many symbolic tracks."""
    lines = []
    meta = {}
    for index in range(1, 31):
        track_id = "sc%02d" % index
        bars = rng.randint(4, 32)
        base = rng.randint(40, 240)
        style = rng.choice(STYLES)
        meta[track_id] = bars
        lines.append("LOAD id=%s bpm=%d bars=%d style=%s" % (track_id, base, bars, style))
    while len(lines) < 600:
        track_id = "sc%02d" % rng.randint(1, 30)
        action = rng.randrange(7)
        if action <= 2:
            bar = rng.randrange(meta[track_id])
            bpm = rng.randint(20, 300)
            lines.append("SET id=%s bar=%d bpm=%d" % (track_id, bar, bpm))
        elif action == 3:
            lines.append("REPORT id=%s" % track_id)
        elif action == 4:
            lines.append("VISUALIZE id=%s mode=%s width=%d" % (
                track_id, rng.choice(STYLES), rng.randint(8, 64)))
        elif action == 5:
            low = rng.randint(20, 280)
            lines.append("FILTER min_bpm=%d max_bpm=%d" % (low, rng.randint(low, 300)))
        else:
            lines.append("LEADERBOARD metric=%s k=%d" % (
                rng.choice(("mean", "peak", "variance")), rng.randint(1, 10)))
    lines.append("EXIT")
    add("19_stress_scale", "stress", lines, "600 deterministic mixed commands across thirty tracks")


def make_stress_churn():
    """Build interleaved mutation, rollback, query and recovery cycles."""
    lines = []
    tracks = {}
    for index in range(1, 9):
        track_id = "ch%d" % index
        bars = rng.randint(4, 20)
        tracks[track_id] = bars
        lines.append("LOAD id=%s bpm=%d bars=%d style=%s" % (
            track_id, rng.randint(40, 240), bars, rng.choice(STYLES)))
    track_ids = list(tracks)
    while len(lines) < 600:
        track_id = rng.choice(track_ids)
        action = rng.randrange(10)
        if action <= 3:
            lines.append("SET id=%s bar=%d bpm=%d" % (
                track_id, rng.randrange(tracks[track_id]), rng.randint(20, 300)))
        elif action == 4:
            lines.append("ROLLBACK id=%s" % track_id)
        elif action == 5:
            lines.append("REPORT id=%s" % track_id)
        elif action == 6:
            lines.append("VISUALIZE id=%s mode=%s width=%d" % (
                track_id, rng.choice(STYLES), rng.randint(8, 64)))
        elif action == 7:
            low = rng.randint(20, 260)
            lines.append("FILTER min_bpm=%d max_bpm=%d style=%s" % (
                low, rng.randint(low, 300), rng.choice(STYLES)))
        elif action == 8:
            lines.append("LEADERBOARD metric=%s k=%d" % (
                rng.choice(("mean", "peak", "variance")), rng.randint(1, 10)))
        else:
            flaw = rng.randrange(4)
            if flaw == 0:
                lines.append("SET id=%s bar=99 bpm=0" % track_id)
            elif flaw == 1:
                lines.append("ROLLBACK id=absent")
            elif flaw == 2:
                lines.append("LOAD id=%s bpm=10 bars=2 style=junk" % track_id)
            else:
                lines.append("REPORT id=absent")
            lines.append("REPORT id=%s" % track_id)
    lines.append("QUIT")
    add("20_stress_adversarial_churn", "stress", lines,
        "600 commands with recurring invalid attempts and immediate valid recovery")


add("01_smoke_basic", "smoke", [
    "LOAD id=alpha bpm=120 bars=8 style=wave",
    "REPORT id=alpha",
    "EXIT",
], "load one track, report it, exit")

add("02_smoke_workflow", "smoke", [
    "LOAD id=neon bpm=96 bars=12 style=bars",
    "SET id=neon bar=4 bpm=140",
    "VISUALIZE id=neon mode=bars width=24",
    "FILTER min_bpm=90 max_bpm=150",
    "LEADERBOARD metric=peak k=2",
    "ROLLBACK id=neon",
    "REPORT id=neon",
    "",
    "QUIT",
], "full load-edit-render-filter-rank-undo workflow")

add("03_func_load", "functional", [
    "LOAD id=aurora bpm=88 bars=6 style=wave",
    "LOAD id=bassline bpm=128 bars=16 style=bars",
    "LOAD id=chill bpm=64 bars=4 style=heat",
    "REPORT id=aurora",
    "REPORT id=bassline",
    "EXIT",
], "vary base tempo, bar counts and styles")

add("04_func_set", "functional", [
    "LOAD id=pulse bpm=100 bars=10 style=heat",
    "SET id=pulse bar=0 bpm=220",
    "SET id=pulse bar=9 bpm=20",
    "SET id=pulse bar=5 bpm=300",
    "REPORT id=pulse",
    "EXIT",
], "edit first, last and middle bars at tempo extremes")

add("05_func_visualize", "functional", [
    "LOAD id=spark bpm=110 bars=9 style=wave",
    "SET id=spark bar=2 bpm=40",
    "SET id=spark bar=7 bpm=240",
    "VISUALIZE id=spark mode=wave width=8",
    "VISUALIZE id=spark mode=bars width=17",
    "VISUALIZE id=spark mode=heat width=64",
    "EXIT",
], "exercise all palettes and wide/narrow sampling")

add("06_func_report", "functional", [
    "LOAD id=even bpm=90 bars=8 style=bars",
    "SET id=even bar=3 bpm=200",
    "SET id=even bar=4 bpm=30",
    "REPORT id=even",
    "LOAD id=odd bpm=150 bars=7 style=wave",
    "REPORT id=odd",
    "EXIT",
], "even and odd median branches plus variance")

add("07_func_filter", "functional", [
    "LOAD id=low bpm=60 bars=5 style=heat",
    "LOAD id=mid bpm=100 bars=5 style=wave",
    "LOAD id=high bpm=180 bars=5 style=bars",
    "FILTER min_bpm=70 max_bpm=160",
    "FILTER min_bpm=20 max_bpm=300 style=bars",
    "FILTER min_bpm=250 max_bpm=300",
    "EXIT",
], "inclusive filters, optional style and empty result")

add("08_func_leaderboard", "functional", [
    "LOAD id=peak_a bpm=120 bars=8 style=wave",
    "SET id=peak_a bar=1 bpm=300",
    "LOAD id=peak_b bpm=90 bars=8 style=bars",
    "LOAD id=steady bpm=120 bars=8 style=heat",
    "LEADERBOARD metric=peak k=3",
    "LEADERBOARD metric=mean k=2",
    "LEADERBOARD metric=variance k=10",
    "EXIT",
], "all ranking metrics, clipped top-k and id tie-break")

add("09_func_rollback_chain", "functional", [
    "LOAD id=tape bpm=100 bars=6 style=wave",
    "SET id=tape bar=2 bpm=130",
    "SET id=tape bar=2 bpm=170",
    "SET id=tape bar=2 bpm=210",
    "ROLLBACK id=tape",
    "ROLLBACK id=tape",
    "REPORT id=tape",
    "ROLLBACK id=tape",
    "ROLLBACK id=tape",
    "EXIT",
], "LIFO undo chain followed by exhaustion")

add("10_func_cross_state", "functional", [
    "LOAD id=red bpm=140 bars=8 style=heat",
    "LOAD id=blue bpm=140 bars=8 style=wave",
    "SET id=red bar=3 bpm=40",
    "SET id=blue bar=3 bpm=240",
    "FILTER min_bpm=100 max_bpm=200",
    "LEADERBOARD metric=variance k=2",
    "ROLLBACK id=red",
    "FILTER min_bpm=100 max_bpm=200 style=heat",
    "EXIT",
], "shared mutations alter later filters and rankings")

add("11_edge_empty", "boundary", [
    "",
    "   ",
    "EXIT",
], "blank lines and an empty session")

add("12_edge_thresholds", "boundary", [
    "LOAD id=floor bpm=40 bars=4 style=wave",
    "LOAD id=ceil bpm=240 bars=32 style=bars",
    "SET id=floor bar=0 bpm=20",
    "SET id=ceil bar=31 bpm=300",
    "REPORT id=floor",
    "REPORT id=ceil",
    "VISUALIZE id=ceil mode=heat width=8",
    "FILTER min_bpm=20 max_bpm=20",
    "FILTER min_bpm=300 max_bpm=300",
    "LEADERBOARD metric=mean k=1",
    "EXIT",
], "minimum and maximum accepted bounds")

add("13_edge_zero_neg_extremes", "boundary", [
    "LOAD id=zero bpm=0 bars=4 style=wave",
    "LOAD id=neg bpm=-40 bars=4 style=wave",
    "LOAD id=huge bpm=999 bars=99 style=wave",
    "SET id=zero bar=-1 bpm=120",
    "LOAD id=valid bpm=40 bars=4 style=heat",
    "SET id=valid bar=0 bpm=0",
    "SET id=valid bar=0 bpm=-5",
    "SET id=valid bar=3 bpm=300",
    "REPORT id=valid",
    "EXIT",
], "negative, zero and oversized integers are rejected cleanly")

add("14_edge_single_and_ties", "boundary", [
    "LOAD id=aaa bpm=120 bars=5 style=wave",
    "LOAD id=bbb bpm=120 bars=5 style=wave",
    "LOAD id=ccc bpm=120 bars=5 style=bars",
    "LEADERBOARD metric=mean k=2",
    "FILTER min_bpm=120 max_bpm=120",
    "VISUALIZE id=aaa mode=wave width=8",
    "EXIT",
], "identical metrics resolved by ascending id")

add("15_cf_early_exits", "control_flow", [
    "LOAD id=before bpm=80 bars=5 style=bars",
    "REPORT id=before",
    "EXIT",
    "REPORT id=before",
    "LOAD id=never bpm=100 bars=5 style=wave",
], "EXIT terminates before trailing commands")

add("16_cf_loop_continue_break", "control_flow", [
    "",
    "UNKNOWN id=x",
    "LOAD id=loop bpm=111 bars=7 style=heat",
    "LOAD id=loop bpm=111 bars=7 style=heat",
    "SET id=loop bar=0 bpm=111",
    "REPORT id=loop",
    "FILTER min_bpm=20 max_bpm=300",
    "ROLLBACK id=loop",
    "FILTER min_bpm=20 max_bpm=300",
    "QUIT",
], "blank/unknown/duplicate guards continue the loop until QUIT")

add("17_err_syntax_args", "error_handling", [
    "LOAD id=bad bpm=120 bars=8 style",
    "LOAD id=bad bpm=120 bars=8 style=wave extra=1",
    "LOAD id=bad id=twice bpm=120 bars=8 style=wave",
    "LOAD id=bad bpm=120 bars=8 style=wave",
    "SET id=bogus bar=1 bpm=130",
    "REPORT id=bad extra=1",
    "EXIT now",
    "VISUALIZE id=bad mode=wave width=33",
    "LOAD id=recover bpm=75 bars=6 style=bars",
    "REPORT id=recover",
    "EXIT",
], "syntax faults followed by rejection-free recovery")

add("18_err_domain_recovery", "error_handling", [
    "REPORT id=missing",
    "ROLLBACK id=missing",
    "LOAD id=good bpm=100 bars=6 style=wave",
    "LOAD id=good bpm=110 bars=6 style=wave",
    "SET id=good bar=6 bpm=120",
    "SET id=good bar=2 bpm=301",
    "ROLLBACK id=good",
    "SET id=good bar=2 bpm=130",
    "REPORT id=good",
    "ROLLBACK id=good",
    "REPORT id=good",
    "EXIT",
], "not-found, duplicate and range faults with valid recovery")

make_stress_scale()
make_stress_churn()
manifest = {
    "schema_version": "2.0",
    "task_id": "p297_music_tempo_visualizer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(MANIFEST))
