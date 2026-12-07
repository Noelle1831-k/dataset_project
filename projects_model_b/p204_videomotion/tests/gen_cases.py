#!/usr/bin/env python3
"""Deterministic generator for the VideoMotion conformance corpus (seed 7777)."""
import json
import os
import random

SEED = 7777
HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
DEFAULT_TIMEOUT_MS = 2000
CASES = []


def emit(case_id, tag, description, lines, timeout_ms=DEFAULT_TIMEOUT_MS):
    """Write one .in file and append its manifest record."""
    os.makedirs(CASES_DIR, exist_ok=True)
    path = os.path.join(CASES_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": timeout_ms,
        "description": description,
    })


def clip_block(clip_id, frames, duration_ms, samples):
    """Emit a registration plus its frame samples."""
    lines = ["ADD id=%s frames=%d duration_ms=%d" % (clip_id, frames, duration_ms)]
    for frame, bps in samples:
        lines.append("MARK clip=%s frame=%d bps=%d" % (clip_id, frame, bps))
    return lines


def build_smoke():
    emit(
        "01_smoke_basic", "smoke",
        "Register one clip, sample three frames and read the report.",
        clip_block("clipA", 900, 30000, [(0, 1200), (450, 7400), (899, 300)])
        + ["REPORT clip=clipA", "TRACK clip=clipA start=0 end=899", "EXIT"],
    )
    emit(
        "02_smoke_workflow", "smoke",
        "Two clips, threshold filter, hotspot ranking and empty-clip report.",
        clip_block("drone", 2000, 60000, [(100, 5000), (150, 9100), (151, 9100)])
        + clip_block("dashcam", 500, 20000, [(10, 300)])
        + ["FILTER clip=drone min_bps=4000", "LEADERBOARD clip=drone k=2",
           "REPORT clip=dashcam", "EXIT"],
    )


def build_functional():
    emit(
        "03_func_add_mark", "functional",
        "Duplicate ids, same-frame overwrite and aggregate counter coherence.",
        clip_block("iris", 64, 2000, [(5, 1000), (6, 2000), (5, 3000)])
        + ["ADD id=iris frames=64 duration_ms=2000", "MARK clip=iris frame=6 bps=0",
           "REPORT clip=iris", "EXIT"],
    )
    emit(
        "04_func_track_window", "functional",
        "Inclusive windows, single-frame windows and out-of-window samples.",
        clip_block("wind", 120, 4000, [(10, 100), (11, 2500), (40, 8000), (90, 4200), (119, 60)])
        + ["TRACK clip=wind start=0 end=9", "TRACK clip=wind start=10 end=11",
           "TRACK clip=wind start=11 end=11", "TRACK clip=wind start=12 end=89",
           "TRACK clip=wind start=40 end=119", "EXIT"],
    )
    emit(
        "05_func_filter", "functional",
        "Threshold filtering with and without an explicit window.",
        clip_block("gate", 50, 1000, [(0, 0), (1, 999), (2, 1000), (3, 4999), (4, 5000), (49, 10000)])
        + ["FILTER clip=gate min_bps=5000", "FILTER clip=gate min_bps=0 start=1 end=3",
           "FILTER clip=gate min_bps=10000", "FILTER clip=gate min_bps=5001",
           "FILTER clip=gate min_bps=999 start=3 end=2", "EXIT"],
    )
    emit(
        "06_func_leaderboard_ties", "functional",
        "Top-K ordering with repeated scores resolved by frame ascending.",
        clip_block("rank", 80, 1600, [(2, 9000), (7, 9000), (9, 10000), (12, 100), (70, 9000), (79, 4500)])
        + ["LEADERBOARD clip=rank k=2", "LEADERBOARD clip=rank k=4",
           "LEADERBOARD clip=rank k=50", "LEADERBOARD clip=rank k=51", "EXIT"],
    )
    emit(
        "07_func_report_median", "functional",
        "Median for odd and even counts, p90 rank and coverage rounding.",
        clip_block("pulse", 333, 9999, [(1, 100), (2, 201)])
        + ["REPORT clip=pulse", "MARK clip=pulse frame=3 bps=700", "REPORT clip=pulse",
           "MARK clip=pulse frame=4 bps=10000", "MARK clip=pulse frame=5 bps=0",
           "REPORT clip=pulse", "EXIT"],
    )
    emit(
        "08_func_rollback_chain", "functional",
        "Three-deep undo chain plus an exhausted journal rejection.",
        ["ADD id=chain frames=20 duration_ms=400",
         "MARK clip=chain frame=1 bps=1000", "MARK clip=chain frame=2 bps=2000",
         "MARK clip=chain frame=1 bps=9999", "REPORT clip=chain",
         "ROLLBACK", "REPORT clip=chain", "ROLLBACK", "ROLLBACK", "ROLLBACK",
         "REPORT clip=chain", "ROLLBACK", "ADD id=chain frames=20 duration_ms=400", "EXIT"],
    )
    emit(
        "09_func_cross_state", "functional",
        "Two clips mutated independently; per-clip rollups stay isolated.",
        ["ADD id=left frames=300 duration_ms=12000", "ADD id=right frames=300 duration_ms=12000",
         "MARK clip=left frame=0 bps=100", "MARK clip=right frame=0 bps=9000",
         "MARK clip=left frame=299 bps=200", "MARK clip=right frame=299 bps=1000",
         "REPORT clip=left", "REPORT clip=right", "LEADERBOARD clip=right k=3",
         "ROLLBACK", "REPORT clip=right", "REPORT clip=left", "EXIT"],
    )
    emit(
        "10_func_bounds_update", "functional",
        "Extreme frame indices, overwrite arithmetic and full-range tracking.",
        clip_block("edge", 100000, 86400000, [(0, 1), (99999, 10000)])
        + ["MARK clip=edge frame=99999 bps=2", "MARK clip=edge frame=0 bps=9999",
           "TRACK clip=edge start=0 end=99999", "REPORT clip=edge", "EXIT"],
    )


def build_boundary():
    emit(
        "11_edge_empty", "boundary",
        "Single-frame clip with no samples: every read path reports zeros.",
        ["ADD id=quiet frames=1 duration_ms=0", "TRACK clip=quiet start=0 end=0",
         "FILTER clip=quiet min_bps=0", "LEADERBOARD clip=quiet k=50",
         "REPORT clip=quiet", "EXIT"],
    )
    emit(
        "12_edge_thresholds", "boundary",
        "Exact == / < / <= sweeps at 0, 2500, 5000 and 10000 plus duration edges.",
        ["ADD id=t frames=100 duration_ms=86400000",
         "ADD id=one frames=1 duration_ms=86400001",
         "MARK clip=t frame=0 bps=0", "MARK clip=t frame=1 bps=2499",
         "MARK clip=t frame=2 bps=2500", "MARK clip=t frame=3 bps=5000",
         "MARK clip=t frame=4 bps=9999", "MARK clip=t frame=5 bps=10000",
         "FILTER clip=t min_bps=2500", "FILTER clip=t min_bps=2501",
         "FILTER clip=t min_bps=0", "FILTER clip=t min_bps=10000",
         "LEADERBOARD clip=t k=6", "EXIT"],
    )
    emit(
        "13_edge_zero_neg_extremes", "boundary",
        "Zero, negative and overlong numeric literals are rejected with RANGE/ARG.",
        ["ADD id=zero frames=0 duration_ms=0", "ADD id=negdur frames=5 duration_ms=-1",
         "ADD id=huge frames=100001 duration_ms=0",
         "ADD id=big frames=9999999999999 duration_ms=0",
         "ADD id=sci frames=1e3 duration_ms=0",
         "ADD id=ok frames=5 duration_ms=0", "MARK clip=ok frame=-1 bps=10",
         "MARK clip=ok frame=5 bps=10", "MARK clip=ok frame=0 bps=-1",
         "MARK clip=ok frame=0 bps=10001", "MARK clip=ok frame=+0 bps=+100",
         "REPORT clip=ok", "EXIT"],
    )
    emit(
        "14_edge_single_and_ties", "boundary",
        "One sample, even-count median and full ties across many frames.",
        ["ADD id=solo frames=10 duration_ms=5", "MARK clip=solo frame=9 bps=10000",
         "REPORT clip=solo", "TRACK clip=solo start=9 end=9",
         "ADD id=dup frames=10 duration_ms=5",
         "MARK clip=dup frame=0 bps=4000", "MARK clip=dup frame=1 bps=4000",
         "MARK clip=dup frame=2 bps=4000", "MARK clip=dup frame=3 bps=4000",
         "REPORT clip=dup", "LEADERBOARD clip=dup k=4", "TRACK clip=dup start=0 end=3", "EXIT"],
    )


def build_control_flow():
    emit(
        "15_cf_early_exits", "control_flow",
        "Blank lines, a mid-stream EXIT and a trailing QUIT block later commands.",
        ["", "ADD id=early frames=10 duration_ms=100", "MARK clip=early frame=0 bps=100",
         "EXIT", "MARK clip=early frame=1 bps=200", "REPORT clip=early", "QUIT"],
    )
    emit(
        "16_cf_loop_continue_break", "control_flow",
        "Interleaved malformed lines never break the loop; valid work continues.",
        ["ADD id=loop frames=40 duration_ms=800", "",
         "MARK clip=loop frame=0 bps=1000", "MARK", "MARK clip=loop frame=1 bps=2000",
         "oops a=b=c", "MARK clip=loop frame=2 bps=3000", "TRACK clip=loop start=0 end=2",
         "   ", "FILTER clip=loop min_bps=1500", "LEADERBOARD clip=loop k=2",
         "REPORT clip=loop", "EXIT"],
    )


def build_errors():
    emit(
        "17_err_syntax_args", "error_handling",
        "Missing values, duplicate keys, unknown keys and absent arguments.",
        ["ADD id=x frames=10", "ADD id=x frames=10 duration_ms=0 extra=1",
         "ADD id=x id=y frames=10 duration_ms=0", "ADD =x frames=10 duration_ms=0",
         "ADD id=x frames=10 duration_ms=0", "MARK clip=x frame=0",
         "MARK clip=x frame=0 bps=0 bps=1", "REPORT clip=", "REPORT",
         "FILTER clip=x min_bps=0 min_bps=1", "LEADERBOARD clip=x k=-1", "EXIT"],
    )
    emit(
        "18_err_domain_recovery", "error_handling",
        "NO_CLIP / DUP_ID / EMPTY_JOURNAL rejections followed by valid recovery.",
        ["REPORT clip=ghost", "MARK clip=ghost frame=0 bps=1", "ROLLBACK",
         "ADD id=ghost frames=8 duration_ms=16", "ADD id=ghost frames=8 duration_ms=16",
         "MARK clip=ghost frame=7 bps=10000", "ROLLBACK", "ROLLBACK",
         "REPORT clip=ghost", "FILTER clip=ghost min_bps=10001", "EXIT"],
    )


def build_stress():
    rng = random.Random(SEED)
    lines = ["ADD id=cam_alpha frames=100000 duration_ms=3600000",
             "ADD id=cam_beta frames=100000 duration_ms=3600000",
             "ADD id=cam_gamma frames=100000 duration_ms=3600000"]
    clips = ["cam_alpha", "cam_beta", "cam_gamma"]
    for _ in range(650):
        pick = rng.randrange(100)
        clip = clips[rng.randrange(3)]
        if pick < 42:
            frame = rng.randrange(0, 100000)
            lines.append("MARK clip=%s frame=%d bps=%d" % (clip, frame, rng.randrange(0, 10001)))
        elif pick < 56:
            start = rng.randrange(0, 99000)
            lines.append("TRACK clip=%s start=%d end=%d" % (clip, start, start + rng.randrange(0, 1200)))
        elif pick < 70:
            lines.append("FILTER clip=%s min_bps=%d start=%d end=%d" % (
                clip, rng.randrange(0, 10001), rng.randrange(0, 5000), rng.randrange(90000, 100000)))
        elif pick < 82:
            lines.append("LEADERBOARD clip=%s k=%d" % (clip, rng.randrange(1, 11)))
        elif pick < 93:
            lines.append("REPORT clip=%s" % clip)
        else:
            lines.append("ROLLBACK")
    lines.append("REPORT clip=cam_gamma")
    lines.append("TRACK clip=cam_alpha start=0 end=99999")
    lines.append("EXIT")
    emit("19_stress_scale", "stress", "650 deterministic operations across three 100k-frame clips.",
         lines, timeout_ms=4000)

    churn = random.Random(SEED + 1)
    lines = []
    base = ["add", "mark", "report", "rollback", "leaderboard", "addtmp", "deltmp", "track"]
    for step in range(360):
        action = base[churn.randrange(len(base))]
        if action == "add":
            lines.append("ADD id=seg_%d frames=%d duration_ms=%d" % (
                step, churn.randrange(10, 5000), churn.randrange(0, 900000)))
        elif action == "addtmp":
            lines.append("ADD id=tmp_%d frames=64 duration_ms=1000" % step)
        elif action == "deltmp":
            lines.append("ADD id=tmp_%d frames=64 duration_ms=1000" % step)
            lines.append("MARK clip=tmp_%d frame=0 bps=%d" % (step, churn.randrange(0, 10001)))
            lines.append("ROLLBACK")
            lines.append("ROLLBACK")
        elif action == "mark":
            lines.append("MARK clip=seg_%d frame=%d bps=%d" % (
                churn.randrange(0, 360), churn.randrange(0, 4000), churn.randrange(0, 10001)))
        elif action == "report":
            lines.append("REPORT clip=seg_%d" % churn.randrange(0, 360))
        elif action == "leaderboard":
            lines.append("LEADERBOARD clip=seg_%d k=%d" % (churn.randrange(0, 360), churn.randrange(1, 6)))
        elif action == "track":
            start = churn.randrange(0, 2000)
            lines.append("TRACK clip=seg_%d start=%d end=%d" % (
                churn.randrange(0, 360), start, start + churn.randrange(0, 500)))
        else:
            lines.append("ROLLBACK")
    lines.append("EXIT")
    emit("20_stress_adversarial_churn", "stress",
         "360-step create/update/delete/rollback churn with interleaved queries.", lines,
         timeout_ms=4000)


def main():
    """Generate every case file and the manifest."""
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p204_videomotion",
        "default_timeout_ms": DEFAULT_TIMEOUT_MS,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
