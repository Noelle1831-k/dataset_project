"""Generate deterministic Animation Creator protocol cases (seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, description, lines):
    """Register one case and write its input file immediately."""
    os.makedirs(CASES_DIR, exist_ok=True)
    path = os.path.join(CASES_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as stream:
        stream.write("\n".join(lines) + "\n")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def basic():
    """Smoke cases: a single track and a small editing workflow."""
    add("01_smoke_basic", "smoke", "Register one track and inspect its keyframes.", [
        "REGISTER track=hero fps=24 duration=120",
        "KEYFRAME track=hero frame=10 value=25 easing=linear",
        "KEYFRAME track=hero frame=80 value=90 easing=ease_in_out",
        "REPORT track=hero",
        "EXIT",
    ])
    add("02_smoke_workflow", "smoke", "Create, filter, undo and rank tracks.", [
        "",
        "REGISTER track=walk fps=12 duration=48",
        "REGISTER track=run fps=30 duration=90",
        "KEYFRAME track=walk frame=0 value=0 easing=linear",
        "KEYFRAME track=walk frame=24 value=70 easing=ease_in",
        "KEYFRAME track=run frame=12 value=55 easing=ease_out",
        "FILTER easing=ease_in sort=frame",
        "ROLLBACK n=1",
        "LEADERBOARD metric=count limit=3",
        "QUIT",
    ])


def functional():
    """Functional cases covering commands, branches, sorting and rollback."""
    add("03_func_register_policy", "functional", "Track registration and duplicate policy.", [
        "REGISTER track=alpha fps=24 duration=100",
        "REGISTER track=alpha fps=24 duration=100",
        "REGISTER track=beta fps=25 duration=100",
        "REGISTER track=no fps=0 duration=10",
        "REGISTER track=alpha fps=24 duration=100",
        "FILTER track=beta",
    ])
    add("04_func_keyframe_ordering", "functional", "Out-of-order keyframe insertion and lookup.", [
        "REGISTER track=hero fps=24 duration=200",
        "KEYFRAME track=hero frame=150 value=20 easing=linear",
        "KEYFRAME track=hero frame=30 value=80 easing=ease_out",
        "KEYFRAME track=hero frame=90 value=50 easing=ease_in",
        "KEYFRAME track=hero frame=30 value=10 easing=linear",
        "FILTER track=hero sort=frame",
        "FILTER track=hero sort=value order=desc",
    ])
    add("05_func_remove_and_empty", "functional", "Removal, empty-track reporting and recovery.", [
        "REGISTER track=solo fps=20 duration=60",
        "KEYFRAME track=solo frame=5 value=10 easing=linear",
        "KEYFRAME track=solo frame=40 value=90 easing=ease_in_out",
        "REMOVE track=solo frame=40",
        "REPORT track=solo",
        "REMOVE track=solo frame=5",
        "REPORT track=solo",
        "KEYFRAME track=solo frame=0 value=33 easing=linear",
        "REPORT track=solo",
    ])
    add("06_func_rollback_chain", "functional", "Multi-step rollback followed by a new mutation.", [
        "REGISTER track=chain fps=24 duration=100",
        "KEYFRAME track=chain frame=10 value=10 easing=linear",
        "KEYFRAME track=chain frame=20 value=20 easing=linear",
        "KEYFRAME track=chain frame=30 value=30 easing=linear",
        "ROLLBACK n=3",
        "REPORT track=chain",
        "KEYFRAME track=chain frame=70 value=70 easing=ease_out",
        "ROLLBACK n=1",
        "LEADERBOARD metric=span",
    ])
    add("07_func_filter_ranges", "functional", "Inclusive range, easing and limit predicates.", [
        "REGISTER track=range fps=24 duration=100",
        "KEYFRAME track=range frame=0 value=0 easing=linear",
        "KEYFRAME track=range frame=25 value=10 easing=ease_in",
        "KEYFRAME track=range frame=50 value=50 easing=ease_out",
        "KEYFRAME track=range frame=75 value=90 easing=ease_in_out",
        "KEYFRAME track=range frame=100 value=100 easing=linear",
        "FILTER frame_min=25 frame_max=75 value_min=10 value_max=90",
        "FILTER easing=linear frame_min=0 frame_max=40 limit=1",
        "FILTER frame_min=101",
        "FILTER frame_min=90 frame_max=20",
    ])
    add("08_func_filter_sorting", "functional", "All sort keys and both directions.", [
        "REGISTER track=zeta fps=24 duration=100",
        "REGISTER track=alpha fps=24 duration=100",
        "KEYFRAME track=zeta frame=10 value=70 easing=linear",
        "KEYFRAME track=zeta frame=80 value=10 easing=linear",
        "KEYFRAME track=alpha frame=20 value=40 easing=linear",
        "KEYFRAME track=alpha frame=60 value=40 easing=linear",
        "FILTER sort=frame order=desc limit=4",
        "FILTER sort=value order=asc limit=4",
        "FILTER sort=track order=desc limit=4",
        "FILTER sort=value order=desc limit=2",
    ])
    add("09_func_report_stats", "functional", "Odd and even count statistics.", [
        "REGISTER track=odd fps=24 duration=80",
        "KEYFRAME track=odd frame=0 value=7 easing=linear",
        "KEYFRAME track=odd frame=20 value=30 easing=linear",
        "KEYFRAME track=odd frame=70 value=95 easing=linear",
        "REPORT track=odd",
        "REGISTER track=even fps=24 duration=80",
        "KEYFRAME track=even frame=10 value=10 easing=linear",
        "KEYFRAME track=even frame=30 value=20 easing=linear",
        "KEYFRAME track=even frame=50 value=60 easing=linear",
        "KEYFRAME track=even frame=70 value=80 easing=linear",
        "REPORT track=even",
    ])
    add("10_func_leaderboard_ties", "functional", "Metric rankings, ties and limit.", [
        "REGISTER track=t1 fps=24 duration=100",
        "REGISTER track=t2 fps=24 duration=100",
        "REGISTER track=t3 fps=24 duration=100",
        "KEYFRAME track=t1 frame=0 value=50 easing=linear",
        "KEYFRAME track=t1 frame=90 value=50 easing=linear",
        "KEYFRAME track=t2 frame=0 value=10 easing=linear",
        "KEYFRAME track=t2 frame=90 value=90 easing=linear",
        "KEYFRAME track=t3 frame=0 value=40 easing=linear",
        "KEYFRAME track=t3 frame=90 value=40 easing=linear",
        "LEADERBOARD metric=span limit=2",
        "LEADERBOARD metric=mean",
        "LEADERBOARD metric=score limit=32",
    ])


def boundary():
    """Boundary cases: empty state, exact limits, extremes and ties."""
    add("11_edge_empty", "boundary", "Empty project filters and rankings.", [
        "",
        "FILTER",
        "LEADERBOARD metric=count limit=1",
        "REPORT track=none",
        "REMOVE track=none frame=0",
        "EXIT",
    ])
    add("12_edge_thresholds", "boundary", "Exact fps, duration, frame and value edges.", [
        "REGISTER track=edge fps=1 duration=1",
        "KEYFRAME track=edge frame=0 value=0 easing=linear",
        "KEYFRAME track=edge frame=1 value=10000 easing=ease_in_out",
        "REPORT track=edge",
        "KEYFRAME track=edge frame=1 value=5 easing=linear",
        "KEYFRAME track=edge frame=2 value=5 easing=linear",
        "REGISTER track=fast fps=120 duration=10000",
        "KEYFRAME track=fast frame=10000 value=10000 easing=linear",
        "REGISTER track=bad fps=121 duration=1",
        "REGISTER track=bad fps=1 duration=10001",
        "FILTER frame_min=10000 frame_max=10000",
    ])
    add("13_edge_zero_neg_extremes", "boundary", "Zero and rejected signed extremes.", [
        "REGISTER track=zero fps=24 duration=200",
        "KEYFRAME track=zero frame=0 value=0 easing=linear",
        "KEYFRAME track=zero frame=200 value=10000 easing=linear",
        "FILTER value_min=0 value_max=0",
        "FILTER value_min=10000 value_max=10000",
        "KEYFRAME track=zero frame=10 value=-1 easing=linear",
        "KEYFRAME track=zero frame=10 value=+5 easing=linear",
        "KEYFRAME track=zero frame=10 value=10001 easing=linear",
        "FILTER value_min=10001",
    ])
    add("14_edge_single_and_ties", "boundary", "Single keyframes and equal metric values.", [
        "REGISTER track=one fps=10 duration=10",
        "KEYFRAME track=one frame=10 value=100 easing=linear",
        "REPORT track=one",
        "REGISTER track=two fps=10 duration=10",
        "KEYFRAME track=two frame=10 value=100 easing=linear",
        "LEADERBOARD metric=count limit=32",
        "LEADERBOARD metric=mean limit=1",
        "FILTER limit=1",
        "FILTER limit=10000 sort=track order=asc",
    ])


def control_flow():
    """Control-flow cases: early exit and interleaved recovery."""
    add("15_cf_early_exits", "control_flow", "EXIT stops before trailing commands.", [
        "REGISTER track=stop fps=24 duration=10",
        "KEYFRAME track=stop frame=5 value=50 easing=linear",
        "EXIT",
        "REGISTER track=after fps=24 duration=10",
        "ERROR never",
    ])
    add("16_cf_loop_continue_break", "control_flow", "Blank lines and recoverable errors do not stop the loop.", [
        "",
        "KEYFRAME track=missing frame=1 value=1 easing=linear",
        "",
        "REGISTER track=loop fps=24 duration=50",
        "FILTER track=loop",
        "FILTER badmin=3",
        "KEYFRAME track=loop frame=2 value=2 easing=linear",
        "REPORT track=loop",
        "ROLLBACK n=99",
        "LEADERBOARD metric=count",
        "",
    ])


def errors():
    """Error cases: syntax and domain failures followed by valid recovery."""
    add("17_err_syntax_args", "error_handling", "Malformed tokens, keys and numeric arguments.", [
        "REGISTER track=x fps=24 duration=10 extra=1",
        "REGISTER track=x fps=24",
        "REGISTER track=x fps=24 duration=10 duration=20",
        "REGISTER track=x fps=2.5 duration=10",
        "REGISTER track=Bad duration=10 fps=24",
        "BOGUS n=1",
        "FILTER frame_min=abc",
        "FILTER frame_min=4 frame_min=8",
        "REGISTER track=recover fps=24 duration=10",
        "KEYFRAME track=recover frame=5 value=30 easing=linear",
        "FILTER track=recover",
    ])
    add("18_err_domain_recovery", "error_handling", "Missing IDs, duplicates and range failures recover.", [
        "KEYFRAME track=ghost frame=0 value=0 easing=linear",
        "REGISTER track=ghost fps=24 duration=20",
        "KEYFRAME track=ghost frame=20 value=100 easing=linear",
        "KEYFRAME track=ghost frame=20 value=50 easing=linear",
        "KEYFRAME track=ghost frame=21 value=10 easing=linear",
        "REMOVE track=ghost frame=19",
        "REMOVE track=ghost frame=20",
        "ROLLBACK n=2",
        "REPORT track=ghost",
        "LEADERBOARD metric=nope",
        "FILTER easing=nope",
        "FILTER track=ghost",
    ])


def stress():
    """Two larger deterministic workloads: scale and adversarial churn."""
    tracks = ["rig", "walk", "run", "jump", "idle", "fx", "mask", "light", "camera", "shadow"]
    lines = ["REGISTER track=%s fps=%d duration=500" % (name, 12 + i * 3)
             for i, name in enumerate(tracks)]
    used = {name: set() for name in tracks}
    for i in range(500):
        name = tracks[i % len(tracks)]
        frame = RNG.randrange(0, 501)
        if frame in used[name]:
            frame = (frame + 1 + i % 37) % 501
            if frame in used[name]:
                continue
        used[name].add(frame)
        value = (i * 37 + RNG.randrange(0, 1000)) % 10001
        easing = ("linear", "ease_in", "ease_out", "ease_in_out")[i % 4]
        lines.append("KEYFRAME track=%s frame=%d value=%d easing=%s" %
                     (name, frame, value, easing))
    for i in range(90):
        name = tracks[(i * 3 + 1) % len(tracks)]
        if i % 9 == 0:
            lines.append("REPORT track=%s" % name)
        elif i % 9 == 4:
            lines.append("LEADERBOARD metric=%s limit=%d" %
                         (("count", "span", "mean", "score")[i % 4], 3 + i % 5))
        else:
            lines.append("FILTER track=%s sort=%s order=%s limit=%d" %
                         (name, ("frame", "value", "track")[i % 3],
                          ("asc", "desc")[i % 2], 1 + i % 7))
    add("19_stress_scale", "stress", "600-command registration, keying and query workload.", lines)

    churn = []
    names = ["c%d" % n for n in range(1, 7)]
    for name in names:
        churn.append("REGISTER track=%s fps=24 duration=300" % name)
    live = {name: set() for name in names}
    for cycle in range(30):
        name = names[cycle % len(names)]
        frame = (cycle * 9 + 4) % 301
        if frame not in live[name]:
            live[name].add(frame)
            churn.append("KEYFRAME track=%s frame=%d value=%d easing=%s" %
                         (name, frame, (cycle * 53) % 10001,
                          ("linear", "ease_in", "ease_out", "ease_in_out")[cycle % 4]))
        if live[name]:
            gone = sorted(live[name])[cycle % len(live[name])]
            live[name].discard(gone)
            churn.append("REMOVE track=%s frame=%d" % (name, gone))
            churn.append("ROLLBACK n=1")
            live[name].add(gone)
        churn.append("FILTER track=%s sort=value order=desc limit=3" % name)
        if cycle % 3 == 0:
            churn.append("REPORT track=%s" % name)
        else:
            churn.append("LEADERBOARD metric=%s limit=4" %
                         ("count", "span", "mean", "score")[cycle % 4])
    churn.append("EXIT")
    add("20_stress_adversarial_churn", "stress", "Interleaved create, remove, rollback and query cycles.", churn)


def main():
    """Build every case and the versioned manifest."""
    basic()
    functional()
    boundary()
    control_flow()
    errors()
    stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p096_animation_creator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as stream:
        json.dump(manifest, stream, indent=2)
        stream.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
