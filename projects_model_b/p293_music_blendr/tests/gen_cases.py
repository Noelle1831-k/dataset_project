"""Generate the deterministic Model-B suite and its manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
ENTRIES = []


def add(case_id, tag, lines, description):
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / (case_id + ".in")).write_text("\n".join(lines) + "\n", encoding="utf-8")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def track(track_id, bpm, gain, beats):
    return "LOAD id=%s bpm=%d gain=%d beats=%d" % (track_id, bpm, gain, beats)


add("01_smoke_basic", "smoke", [
    "LOAD id=pulse bpm=120 gain=500 beats=16",
    "INSPECT id=pulse",
    "LEADERBOARD metric=energy n=2",
    "EXIT",
], "Load, inspect, rank, and leave cleanly.")

add("02_smoke_workflow", "smoke", [
    track("alpha", 118, 420, 24),
    track("beta", 126, 780, 16),
    "BLEND out=gamma a=alpha b=beta fade=600 shift=1",
    "UPDATE id=alpha bpm=124 gain=500",
    "INSPECT id=gamma",
    "ROLLBACK steps=1",
    "REMOVE id=beta",
    "LEADERBOARD metric=bpm n=3",
    "QUIT",
], "Exercise the primary stateful workflow.")

add("03_func_load_update", "functional", [
    track("one", 90, 300, 8),
    track("two", 140, 900, 32),
    track("three", 200, 100, 64),
    "UPDATE id=two bpm=144 gain=950",
    "INSPECT id=two",
    "UPDATE id=three bpm=72 gain=0",
    "LEADERBOARD metric=gain n=3",
], "Load, update all fields, and inspect derived energy.")

add("04_func_remove_reload", "functional", [
    track("reuse", 96, 250, 12),
    "INSPECT id=reuse",
    "REMOVE id=reuse",
    "INSPECT id=reuse",
    "LOAD id=reuse bpm=150 gain=700 beats=24",
    "UPDATE id=reuse bpm=160 gain=800",
    "LEADERBOARD metric=beats n=2",
], "Removal frees an identifier for a fresh load.")

add("05_func_blend_basic", "functional", [
    track("left", 80, 200, 10),
    track("right", 160, 1000, 30),
    "BLEND out=edge0 a=left b=right fade=0 shift=0",
    "BLEND out=edge1 a=left b=right fade=1000 shift=0",
    "BLEND out=mid a=left b=right fade=250 shift=-2",
    "INSPECT id=edge0",
    "INSPECT id=edge1",
    "INSPECT id=mid",
    "LEADERBOARD metric=energy n=5",
], "Check fade endpoints and weighted blend arithmetic.")

add("06_func_blend_clamp", "functional", [
    track("quiet", 40, 0, 5),
    track("loud", 300, 2000, 512),
    "BLEND out=floor a=quiet b=loud fade=400 shift=-12",
    "BLEND out=ceiling a=quiet b=loud fade=700 shift=12",
    "BLEND out=equal a=quiet b=quiet fade=999 shift=0",
    "INSPECT id=floor",
    "INSPECT id=ceiling",
    "INSPECT id=equal",
], "Verify gain clamping, odd fades, and identical sources.")

add("07_func_rollback_chain", "functional", [
    track("a", 100, 400, 8),
    track("b", 120, 600, 16),
    "UPDATE id=a bpm=110 gain=450",
    "BLEND out=m a=a b=b fade=500 shift=2",
    "REMOVE id=b",
    "UPDATE id=m bpm=130 gain=700",
    "ROLLBACK steps=2",
    "INSPECT id=m",
    "INSPECT id=b",
    "REMOVE id=a",
    "ROLLBACK steps=3",
    "LEADERBOARD metric=bpm n=4",
], "Rollback across update, blend, removal, and redo chains.")

add("08_func_rollback_partial", "functional", [
    track("solo", 128, 800, 16),
    "UPDATE id=solo bpm=132 gain=900",
    "ROLLBACK steps=1",
    "INSPECT id=solo",
    "ROLLBACK steps=80",
    "INSPECT id=solo",
    "LOAD id=solo bpm=140 gain=1000 beats=32",
    "LEADERBOARD metric=beats n=1",
], "Request more history than exists and continue afterward.")

add("09_func_metrics", "functional", [
    track("m1", 60, 100, 4),
    track("m2", 100, 400, 10),
    track("m3", 180, 1200, 24),
    track("m4", 240, 1800, 48),
    "LEADERBOARD metric=bpm n=4",
    "LEADERBOARD metric=gain n=2",
    "LEADERBOARD metric=beats n=3",
    "LEADERBOARD metric=energy n=20",
    "UPDATE id=m4 bpm=60 gain=100",
    "LEADERBOARD metric=energy n=1",
], "Exercise every metric and the global summary rollup.")

add("10_func_ties", "functional", [
    track("zeta", 120, 600, 8),
    track("Alpha", 120, 600, 8),
    track("beta", 120, 600, 8),
    track("a1", 120, 600, 8),
    "LEADERBOARD metric=bpm n=4",
    "LEADERBOARD metric=energy n=2",
    "UPDATE id=beta bpm=121 gain=600",
    "LEADERBOARD metric=bpm n=4",
], "Multi-key ordering: descending value, ascending identifier.")

add("11_edge_empty", "boundary", [
    "",
    "   ",
    "INSPECT id=none",
    "LEADERBOARD metric=energy n=1",
    "ROLLBACK steps=1",
    "REMOVE id=none",
    "EXIT",
], "Empty registry and blank-line suppression.")

add("12_edge_thresholds", "boundary", [
    track("minT", 40, 0, 1),
    track("maxT", 300, 2000, 512),
    track("bad1", 39, 0, 1),
    track("bad2", 301, 2000, 512),
    track("bad3", 40, -1, 1),
    track("bad4", 40, 2001, 1),
    track("bad5", 40, 0, 0),
    track("bad6", 40, 0, 513),
    "UPDATE id=minT bpm=40 gain=0",
    "INSPECT id=minT",
    "INSPECT id=maxT",
    "BLEND out=low a=minT b=maxT fade=0 shift=-12",
    "BLEND out=high a=minT b=maxT fade=1000 shift=12",
    "BLEND out=badF a=minT b=maxT fade=1001 shift=0",
    "BLEND out=badS a=minT b=maxT fade=0 shift=13",
    "LEADERBOARD metric=energy n=20",
], "Exact lower/upper bounds and off-by-one rejection.")

add("13_edge_zero_neg", "boundary", [
    "LOAD id=x bpm=40 gain=0 beats=1",
    "BLEND out=y a=x b=x fade=0 shift=-12",
    "INSPECT id=y",
    "ROLLBACK steps=0",
    "ROLLBACK steps=101",
    "UPDATE id=x bpm=40 gain=-1",
    "LOAD id=12345678901234567 bpm=100 gain=1 beats=2",
    "LOAD id=has space bpm=100 gain=1 beats=2",
    "LEADERBOARD metric=nope n=1",
    "LEADERBOARD metric=bpm n=0",
], "Zero-gain, negative shift, and identifier/argument extremes.")

add("14_edge_single_ties", "boundary", [
    track("only", 77, 777, 11),
    "INSPECT id=only",
    "LEADERBOARD metric=energy n=20",
    "LEADERBOARD metric=beats n=1",
    "ROLLBACK steps=1",
    "INSPECT id=only",
], "Single-track leaderboard, n above count, and one-step rollback.")

add("15_cf_early_exits", "control_flow", [
    "LOAD id=early bpm=100 gain=100 beats=8",
    "LEADERBOARD metric=energy n=1",
    "EXIT",
    "LOAD id=ignored bpm=999 gain=999 beats=999",
    "BOGUS thing=1",
    "QUIT",
    "LOAD id=never bpm=100 gain=100 beats=8",
], "EXIT must short-circuit all following input.")

add("16_cf_loop_continue", "control_flow", [
    "",
    "LOAD id=keep bpm=111 gain=222 beats=3",
    "UNKNOWN arg=1",
    "LOAD id=keep bpm=111 gain=222 beats=3",
    "",
    "INSPECT id=missing",
    "UPDATE id=keep bpm=222 gain=333",
    "ROLLBACK steps=1",
    "INSPECT id=keep",
    "BLEND out=next a=keep b=keep fade=1000 shift=2",
    "LEADERBOARD metric=bpm n=1",
    "QUIT",
], "Blank/no-op/error lines continue while valid branches execute.")

add("17_err_syntax_args", "error_handling", [
    "load id=A bpm=120 gain=1 beats=2",
    "LOAD id=A bpm=120 gain=1",
    "LOAD id=A bpm=120 gain=1 beats=2 extra=3",
    "LOAD id=A id=B bpm=120 gain=1 beats=2",
    "LOAD id=A bpm=12x gain=1 beats=2",
    "LOAD id= bpm=120 gain=1 beats=2",
    "LOAD id=A bpm gain=1 beats=2",
    "LOAD id=A bpm=120 gain=1 beats=2",
    "INSPECT id=A",
    "UPDATE id=A bpm=120 gain=1",
], "Malformed verbs, arity, duplicates, and numeric tokens recover.")

add("18_err_domain_recovery", "error_handling", [
    track("ok", 120, 500, 10),
    "LOAD id=ok bpm=80 gain=200 beats=4",
    "UPDATE id=ghost bpm=90 gain=300",
    "REMOVE id=ghost",
    "INSPECT id=ghost",
    "BLEND out=ok a=ok b=ghost fade=500 shift=0",
    "BLEND out=fresh a=ghost b=ok fade=500 shift=0",
    "BLEND out=ok a=ok b=ok fade=500 shift=0",
    "UPDATE id=ok bpm=131 gain=700",
    "INSPECT id=ok",
    "LEADERBOARD metric=gain n=1",
], "Duplicate/missing/empty domain failures followed by recovery.")

def stress_scale():
    lines = []
    for number in range(1, 101):
        lines.append(track("S%03d" % number, RNG.randint(40, 300),
                           RNG.randint(0, 2000), RNG.randint(1, 512)))
    for _ in range(100):
        ident = "S%03d" % RNG.randint(1, 100)
        lines.append("UPDATE id=%s bpm=%d gain=%d" %
                     (ident, RNG.randint(40, 300), RNG.randint(0, 2000)))
    for number in range(1, 101):
        left = "S%03d" % RNG.randint(1, 100)
        right = "S%03d" % RNG.randint(1, 100)
        lines.append("BLEND out=X%03d a=%s b=%s fade=%d shift=%d" %
                     (number, left, right, RNG.randint(0, 1000), RNG.randint(-12, 12)))
    for _ in range(100):
        lines.append("LEADERBOARD metric=%s n=%d" %
                     (RNG.choice(("bpm", "gain", "beats", "energy")), RNG.randint(1, 20)))
    for _ in range(100):
        ident = RNG.choice(("S", "X")) + "%03d" % RNG.randint(1, 100)
        lines.append("INSPECT id=" + ident)
    for _ in range(80):
        action = RNG.choice(("remove", "update", "rollback", "rank"))
        if action == "remove":
            lines.append("REMOVE id=" + RNG.choice(("X", "S")) + "%03d" % RNG.randint(1, 100))
        elif action == "update":
            lines.append("UPDATE id=S%03d bpm=%d gain=%d" %
                         (RNG.randint(1, 100), RNG.randint(40, 300), RNG.randint(0, 2000)))
        elif action == "rollback":
            lines.append("ROLLBACK steps=%d" % RNG.randint(1, 20))
        else:
            lines.append("LEADERBOARD metric=energy n=%d" % RNG.randint(1, 20))
    lines.append("EXIT")
    return lines


add("19_stress_scale", "stress", stress_scale(), "600 mapped commands over 100 base and 100 blend tracks.")


def stress_churn():
    lines = []
    for number in range(1, 21):
        lines.append(track("C%03d" % number, RNG.randint(40, 300),
                           RNG.randint(0, 2000), RNG.randint(1, 512)))
    for cycle in range(1, 61):
        source = "C%03d" % RNG.randint(1, 20)
        lines.append("LOAD id=N%03d bpm=%d gain=%d beats=%d" %
                     (cycle, RNG.randint(40, 300), RNG.randint(0, 2000), RNG.randint(1, 512)))
        lines.append("UPDATE id=%s bpm=%d gain=%d" %
                     (source, RNG.randint(40, 300), RNG.randint(0, 2000)))
        lines.append("BLEND out=Y%03d a=%s b=C%03d fade=%d shift=%d" %
                     (cycle, source, RNG.randint(1, 20), RNG.randint(0, 1000), RNG.randint(-12, 12)))
        lines.append("INSPECT id=N%03d" % cycle)
        lines.append("REMOVE id=Y%03d" % RNG.randint(1, cycle))
        lines.append("ROLLBACK steps=%d" % RNG.randint(1, 5))
        lines.append("LEADERBOARD metric=%s n=%d" %
                     (RNG.choice(("bpm", "gain", "energy")), RNG.randint(1, 10)))
        lines.append("LOAD id=Z%03d bpm=%d gain=%d beats=%d" %
                     (cycle, RNG.randint(40, 300), RNG.randint(0, 2000), RNG.randint(1, 512)))
        lines.append("UPDATE id=Z%03d bpm=%d gain=%d" %
                     (cycle, RNG.randint(40, 300), RNG.randint(0, 2000)))
        lines.append("BLEND out=W%03d a=Z%03d b=%s fade=%d shift=%d" %
                     (cycle, cycle, source, RNG.randint(0, 1000), RNG.randint(-12, 12)))
        lines.append("REMOVE id=W%03d" % cycle)
        lines.append("ROLLBACK steps=%d" % RNG.randint(1, 8))
    lines.append("QUIT")
    return lines


add("20_stress_adversarial_churn", "stress", stress_churn(),
    "720 interleaved create/update/remove/rollback/query cycles.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p293_music_blendr",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(ENTRIES))
