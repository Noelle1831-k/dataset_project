#!/usr/bin/env python3
"""Deterministic case generator for the Model-B Video Stitcher contract."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
rng = random.Random(7777)
entries = []

def clip(cid, duration=1000, fps=30, width=1920, height=1080, bitrate=8000, quality=800):
    return "REGISTER id=%s duration=%d fps=%d width=%d height=%d bitrate=%d quality=%d" % (
        cid, duration, fps, width, height, bitrate, quality)

def add(name, tag, lines, description, timeout=2000):
    CASES.mkdir(exist_ok=True)
    text = "\n".join(lines) + "\n"
    (CASES / (name + ".in")).write_text(text, encoding="utf-8")
    entries.append({"id": name, "tag": tag, "in_file": "cases/" + name + ".in",
                    "out_file": "cases/" + name + ".out", "expected_exit_code": 0,
                    "timeout_ms": timeout, "description": description})

add("01_smoke_basic", "smoke", [
    clip("c1", 1200, 30, 1920, 1080, 8000, 900),
    clip("c2", 800, 30, 1920, 1080, 8000, 880),
    "STITCH project=p1 clips=c1,c2 mode=fade overlap=300",
    "INSPECT project=p1", "EXIT"], "Two-clip fade plan and inspection.")
add("02_smoke_workflow", "smoke", [
    clip("a", 900, 24, 1280, 720, 5000, 700), clip("b", 1400, 30, 1920, 1080, 9000, 850),
    clip("c", 700, 30, 1920, 1080, 9000, 950),
    "STITCH project=show clips=a,b,c mode=wipe overlap=200",
    "UPDATE id=b duration=1500", "INSPECT project=show",
    "QUERY mode=filter min_quality=800 sort=duration order=desc",
    "ROLLBACK steps=1", "INSPECT project=show", "REMOVE id=c", "EXIT"],
    "Workflow update, query, rollback and in-use guard.")

add("03_func_register_update", "functional", [
    clip("a", 1000, 25, 1280, 720, 4000, 600), clip("b", 2000, 60, 3840, 2160, 20000, 950),
    "UPDATE id=a duration=1600 fps=30 quality=750", "INSPECT clip=a",
    "REMOVE id=b", "REGISTER id=b duration=500 fps=24 width=640 height=360 bitrate=1200 quality=400",
    "INSPECT history", "EXIT"], "Register, partial update, remove and re-register.")
add("04_func_stitch_modes", "functional", [
    clip("a", 1000, 30, 1920, 1080, 8000, 800), clip("b", 600, 25, 1280, 720, 6000, 900),
    clip("c", 900, 60, 3840, 2160, 16000, 700),
    "STITCH project=cut1 clips=a,b,c mode=cut overlap=0",
    "STITCH project=fade1 clips=a,b,c mode=fade overlap=400",
    "STITCH project=wipe1 clips=a,b,c mode=wipe overlap=500",
    "INSPECT project=cut1", "INSPECT project=fade1", "INSPECT project=wipe1",
    "STITCH project=fade1 clips=c,b,a mode=fade overlap=100", "INSPECT project=fade1", "EXIT"],
    "All transition modes plus project replacement.")
add("05_func_remove_guard", "functional", [
    clip("a", 500, 30, 1280, 720, 5000, 800), clip("b", 500, 30, 1280, 720, 5000, 800),
    "STITCH project=p clips=a,b mode=fade overlap=100",
    "REMOVE id=a", "REMOVE id=b", "INSPECT project=p",
    "ROLLBACK steps=2", "REMOVE id=b", "INSPECT history", "EXIT"],
    "Referenced clips are protected; rollback releases one reference.")
add("06_func_filter_ranges", "functional", [
    clip("a", 300, 24, 640, 360, 1200, 300), clip("b", 700, 30, 1280, 720, 4500, 650),
    clip("c", 1100, 30, 1920, 1080, 8000, 900), clip("d", 1800, 60, 3840, 2160, 22000, 1000),
    "QUERY mode=filter min_duration=700 max_duration=1800",
    "QUERY mode=filter min_quality=650 max_quality=900 fps=30 sort=quality order=desc",
    "QUERY mode=filter min_duration=2000", "QUERY mode=filter min_duration=500 max_duration=100 limit=2", "EXIT"],
    "Inclusive duration, quality, fps filters and empty result.")
add("07_func_sort_ties", "functional", [
    clip("z", 1000, 30, 1280, 720, 7000, 800), clip("a", 1000, 30, 1280, 720, 7000, 800),
    clip("m", 2000, 30, 1280, 720, 7000, 600),
    "QUERY mode=filter sort=duration order=desc limit=3",
    "QUERY mode=filter sort=id order=desc", "QUERY mode=filter sort=fps order=asc",
    "STITCH project=q1 clips=z,a,m mode=cut overlap=0",
    "QUERY mode=rank metric=total limit=1", "EXIT"],
    "Multi-key sorting with ascending id tie-breaks.")
add("08_func_rank", "functional", [
    clip("a", 1200, 30, 1920, 1080, 8000, 880), clip("b", 900, 24, 1280, 720, 5000, 700),
    clip("c", 1500, 60, 3840, 2160, 18000, 950),
    "STITCH project=long clips=a,b,c mode=cut overlap=0",
    "STITCH project=short clips=b,a mode=fade overlap=200",
    "STITCH project=third clips=c,a mode=wipe overlap=400",
    "QUERY mode=rank metric=total limit=3", "QUERY mode=rank metric=smooth limit=2",
    "QUERY mode=rank metric=clips limit=5", "EXIT"], "Top-K ranking across three metrics.")
add("09_func_stats", "functional", [
    clip("a", 100, 24, 640, 360, 1000, 100), clip("b", 300, 30, 1280, 720, 3000, 500),
    clip("c", 500, 30, 1920, 1080, 5000, 700), clip("d", 900, 60, 3840, 2160, 9000, 900),
    "STITCH project=p1 clips=a,b mode=fade overlap=50",
    "STITCH project=p2 clips=c,d mode=wipe overlap=200",
    "QUERY mode=stats scope=clips metric=duration", "QUERY mode=stats scope=clips metric=quality",
    "QUERY mode=stats scope=projects metric=total", "QUERY mode=stats scope=projects metric=smooth", "EXIT"],
    "Even-count median, p90 and MAD outlier rollups.")
add("10_func_rollback_chain", "functional", [
    clip("a", 800, 30, 1280, 720, 5000, 800), clip("b", 900, 30, 1280, 720, 5000, 800),
    clip("c", 1000, 30, 1280, 720, 5000, 800),
    "STITCH project=p clips=a,b,c mode=fade overlap=200",
    "UPDATE id=a duration=2000", "REMOVE id=c", "INSPECT history",
    "ROLLBACK steps=3", "INSPECT history", "INSPECT project=p",
    "STITCH project=p clips=a,c mode=cut overlap=0", "ROLLBACK steps=1", "FINAL", "EXIT"],
    "Multi-step rollback replay and recovery after unknown command.")

add("11_edge_empty", "boundary", [
    "INSPECT history", "QUERY mode=filter", "QUERY mode=rank metric=total",
    "QUERY mode=stats scope=projects metric=smooth", "ROLLBACK steps=1",
    "UPDATE id=ghost duration=100", "REMOVE id=ghost", "EXIT"],
    "Empty repository branches and absent-id errors.")
add("12_edge_thresholds", "boundary", [
    clip("a", 90000, 30, 1920, 1080, 8000, 600), clip("b", 90000, 30, 1920, 1080, 8000, 600),
    clip("c", 90001, 30, 1920, 1080, 8000, 600), clip("d", 90000, 30, 1920, 1080, 8000, 599),
    "STITCH project=exactlong clips=a,b mode=cut overlap=0",
    "STITCH project=overlong clips=a,c mode=cut overlap=0",
    "STITCH project=exactsmooth clips=a,b mode=cut overlap=0",
    "STITCH project=lowsmooth clips=a,d mode=cut overlap=0",
    "STITCH project=clampfade clips=c,d mode=fade overlap=2000",
    "STITCH project=clampwipe clips=c,d mode=wipe overlap=2000",
    "INSPECT project=exactlong", "INSPECT project=overlong", "INSPECT project=clampwipe", "EXIT"],
    "Exact long-form and smoothness thresholds plus overlap caps.")
add("13_edge_zero_neg_extremes", "boundary", [
    clip("min", 100, 1, 16, 16, 100, 0), clip("max", 600000, 240, 7680, 4320, 200000, 1000),
    "REGISTER id=x duration=-1 fps=30 width=1920 height=1080 bitrate=8000 quality=800",
    "REGISTER id=y duration=600001 fps=0 width=0 height=1080 bitrate=8000 quality=800",
    "REGISTER id=z duration=100 fps=30 width=1920 height=1080 bitrate=8000 quality=1001",
    "QUERY mode=filter sort=quality order=desc", "QUERY mode=stats scope=clips metric=duration",
    "STITCH project=p clips=min,max mode=wipe overlap=0", "INSPECT project=p", "EXIT"],
    "Zero and maximum component bounds plus negative validation.")
add("14_edge_single_and_ties", "boundary", [
    clip("a", 600, 30, 1280, 720, 5000, 700), clip("b", 600, 30, 1280, 720, 5000, 700),
    clip("c", 600, 30, 1280, 720, 5000, 700),
    "QUERY mode=filter min_duration=600 max_duration=600 sort=duration",
    "STITCH project=single clips=a,b mode=cut overlap=0",
    "STITCH project=single clips=a,b mode=cut overlap=0", "INSPECT project=single",
    "QUERY mode=stats scope=clips metric=duration", "QUERY mode=rank metric=total limit=1", "EXIT"],
    "Single-junction plan, duplicate quality ties, singleton rank.")
add("15_cf_early_exits", "control_flow", [
    clip("a", 1000, 30, 1920, 1080, 8000, 800),
    "", "REGISTER id=b duration=1000 fps=30 width=1920 height=1080 bitrate=8000 quality=800",
    "INSPECT clip=a", "EXIT", "THIS_MUST_NOT_RUN id=bad", "REGISTER id=b"], "EXIT short-circuits the input loop.")
add("16_cf_loop_continue_break", "control_flow", [
    clip("a", 1000, 30, 1280, 720, 5000, 700), "", "BROKEN", "INSPECT clip=a",
    "UPDATE id=missing duration=10", "QUERY mode=filter min_duration=999",
    "STITCH project=p clips=a,a mode=cut overlap=0", "STITCH project=p clips=a,b mode=cut overlap=0",
    "INSPECT history", "QUIT", "REGISTER id=late duration=100 fps=1 width=16 height=16 bitrate=1 quality=1"],
    "Blank-line continuation, guards and QUIT break.")

add("17_err_syntax_args", "error_handling", [
    "UNKNOWN x=1", "REGISTER id=a duration", "REGISTER id=a id=b duration=100 fps=30 width=16 height=16 bitrate=100 quality=1",
    "REGISTER id=a foo=1", "REGISTER id= duration=100 fps=30 width=16 height=16 bitrate=100 quality=1",
    "UPDATE id=a", "QUERY mode=filter limit=0", "STITCH project=p clips=a,b mode=cut overlap=50",
    "ROLLBACK steps=0", clip("a", 500, 24, 640, 360, 1200, 500), "INSPECT clip=a", "EXIT"],
    "Malformed assignments, missing fields and invalid arguments.")
add("18_err_domain_recovery", "error_handling", [
    clip("a", 500, 24, 640, 360, 1200, 500), clip("b", 600, 30, 1280, 720, 4000, 700),
    "REGISTER id=a duration=500 fps=24 width=640 height=360 bitrate=1200 quality=500",
    "UPDATE id=ghost duration=100", "STITCH project=p clips=a,b mode=cut overlap=0",
    "REMOVE id=a", "STITCH project=p clips=a,ghost mode=fade overlap=100",
    "ROLLBACK steps=99", "UPDATE id=a duration=700", "INSPECT project=p",
    "QUERY mode=rank metric=smooth limit=1", "EXIT"],
    "Domain errors followed by state-preserving valid recovery.")

stress = []
for i in range(1, 25):
    stress.append(clip("s%d" % i, 400 + (i * 137) % 2500, [24, 30, 30, 60][i % 4],
                       [640, 1280, 1920, 3840][i % 4], [360, 720, 1080, 2160][i % 4],
                       1200 + i * 700, (i * 37) % 1001))
for k in range(620):
    pick = rng.randrange(100)
    cid = "s%d" % (1 + rng.randrange(24))
    if pick < 22:
        stress.append("UPDATE id=%s duration=%d quality=%d" % (cid, 300 + rng.randrange(4000), rng.randrange(1001)))
    elif pick < 58:
        ids = rng.sample(range(1, 25), 2 + rng.randrange(3))
        mode = ["cut", "fade", "wipe"][rng.randrange(3)]
        overlap = 0 if mode == "cut" else rng.randrange(0, 1200)
        stress.append("STITCH project=p%d clips=%s mode=%s overlap=%d" % (
            rng.randrange(1, 31), ",".join("s%d" % i for i in ids), mode, overlap))
    elif pick < 67:
        stress.append("REMOVE id=%s" % cid)
    elif pick < 79:
        stress.append("QUERY mode=filter min_duration=%d max_duration=%d sort=%s order=%s limit=%d" % (
            rng.randrange(0, 1500), rng.randrange(2000, 5000),
            ["id", "duration", "fps", "quality"][rng.randrange(4)],
            ["asc", "desc"][rng.randrange(2)], 1 + rng.randrange(20)))
    elif pick < 88:
        stress.append("QUERY mode=rank metric=%s limit=%d" % (
            ["total", "smooth", "clips"][rng.randrange(3)], 1 + rng.randrange(10)))
    elif pick < 95:
        stress.append("QUERY mode=stats scope=%s metric=%s" % (
            ["clips", "projects"][rng.randrange(2)], ["duration", "quality", "total", "smooth"][rng.randrange(4)]))
    elif pick < 98:
        stress.append("INSPECT project=p%d" % rng.randrange(1, 31))
    else:
        stress.append("ROLLBACK steps=%d" % (1 + rng.randrange(8)))
add("19_stress_scale", "stress", stress + ["INSPECT history", "EXIT"],
    "645-line deterministic mixed workload with seeded churn.", 3000)

churn = [clip("v%d" % i, 300 + i * 90, [24, 30, 60][i % 3], 1280, 720, 3000 + i * 500, 400 + i * 20)
         for i in range(1, 13)]
for k in range(140):
    mode = k % 7
    if mode == 0:
        churn.append("STITCH project=cut%d clips=v%d,v%d mode=cut overlap=0" % (k, 1 + k % 11, 2 + k % 11))
    elif mode == 1:
        churn.append("UPDATE id=v%d duration=%d" % (1 + k % 12, 350 + k * 11))
    elif mode == 2:
        churn.append("QUERY mode=filter min_duration=%d sort=duration order=desc limit=5" % (k * 3))
    elif mode == 3:
        churn.append("ROLLBACK steps=%d" % (1 + k % 4))
    elif mode == 4:
        churn.append("STITCH project=fade%d clips=v%d,v%d,v%d mode=fade overlap=%d" % (
            k, 1 + k % 9, 2 + k % 9, 3 + k % 9, 100 + k))
    elif mode == 5:
        churn.append("QUERY mode=rank metric=smooth limit=3")
    else:
        churn.append("INSPECT history")
add("20_stress_adversarial_churn", "stress", churn + ["EXIT"],
    "Interleaved create, update, stitch, query and rollback cycles.", 3000)

manifest = {"schema_version": "2.0", "task_id": "p424_video_stitcher", "default_timeout_ms": 2000,
            "float_tol": None, "cases": entries}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(entries))
