"""Generate 20 deterministic semantic-preservation cases and the manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)

def add(case_id, tag, description, lines):
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }

def stress_scale():
    rng = random.Random(2026)
    lines = []
    for i in range(1, 11):
        ident = "V%02d" % i
        lines.append("VIDEO NEW %s title%02d 36000" % (ident, i))
    for i in range(560):
        ident = "V%02d" % ((i % 10) + 1)
        shot = i // 10
        ts = shot * 600
        bright = rng.randint(0, 100)
        motion = rng.randint(0, 100)
        hue = rng.randint(0, 359)
        lines.append("FRAME PUT %s %d %d %d %d" % (ident, ts, bright, motion, hue))
        if i % 70 == 69:
            lines.append("QUERY VIDEOS 3")
            lines.append("TOP 5 motion")
            lines.append("STATS ALL")
            lines.append("SCENE V%02d 4" % ((i % 10) + 1))
    lines.append("UNDO 3")
    lines.append("STATS ALL")
    return lines

def adversarial_churn():
    rng = random.Random(2026)
    lines = []
    for i in range(1, 10):
        ident = "C%02d" % i
        lines.append("VIDEO NEW %s churn%d 50000" % (ident, i))
    for i in range(432):
        ident = "C%02d" % ((i % 9) + 1)
        ts = (i // 9) * 1000
        br = rng.randint(0, 100)
        mo = rng.randint(0, 100)
        hu = rng.randint(0, 359)
        lines.append("FRAME PUT %s %d %d %d %d" % (ident, ts, br, mo, hu))
        if i % 12 == 11:
            lines.append("QUERY SCENES motion 70 100")
            lines.append("UNDO 2")
            lines.append("VIDEO GET C%02d" % ((i % 9) + 1))
        if i % 24 == 23:
            lines.append("VIDEO SET C%02d renamed%d 50000" % ((i % 9) + 1, i))
            lines.append("QUERY VIDEOS 4")
            lines.append("TOP 4 scenes")
            lines.append("STATS ALL")
            lines.append("SCENE C%02d 3" % ((i % 9) + 1))
    lines.append("UNDO 5")
    lines.append("STATS ALL")
    lines.append("TOP 9 frames")
    return lines

def main():
    cases = []
    cases.append(add("01_smoke_basic", "smoke", "Create a video and inspect recognized scenes.", [
        "VIDEO NEW V1 city 12000",
        "FRAME PUT V1 0 20 10 30",
        "FRAME PUT V1 3000 21 12 32",
        "FRAME PUT V1 6000 40 15 35",
        "FRAME PUT V1 9000 41 20 40",
        "SCENE V1",
        "VIDEO GET V1",
        "STATS V1",
        "QUIT",
    ]))
    cases.append(add("02_smoke_workflow", "smoke", "Multi-video workflow with query, ranking and undo.", [
        "VIDEO NEW A1 harbor 20000",
        "VIDEO NEW B2 forest 18000",
        "FRAME PUT A1 0 15 8 40",
        "FRAME PUT A1 4000 16 9 41",
        "FRAME PUT A1 9000 45 12 90",
        "FRAME PUT B2 0 60 85 200",
        "FRAME PUT B2 5000 58 80 202",
        "QUERY VIDEOS 1",
        "QUERY SCENES motion 80 100",
        "TOP 2 scenes",
        "STATS ALL",
        "UNDO 2",
        "VIDEO GET A1",
        "QUIT",
    ]))
    cases.append(add("03_func_scene_boundaries", "functional", "Brightness, motion and hue boundary recognition.", [
        "VIDEO NEW S1 cuts 30000",
        "FRAME PUT S1 0 10 1 5",
        "FRAME PUT S1 1000 27 2 6",
        "FRAME PUT S1 2000 28 3 7",
        "FRAME PUT S1 3000 28 60 8",
        "FRAME PUT S1 4000 28 59 9",
        "FRAME PUT S1 5000 46 2 10",
        "FRAME PUT S1 6000 46 3 55",
        "FRAME PUT S1 7000 45 4 56",
        "SCENE S1",
        "QUERY SCENES frames 1 2",
        "STATS S1",
        "QUIT",
    ]))
    cases.append(add("04_func_upsert_history", "functional", "Frame replacement followed by repeated undo.", [
        "VIDEO NEW U1 edit 9000",
        "FRAME PUT U1 0 20 10 20",
        "FRAME PUT U1 3000 21 11 21",
        "FRAME PUT U1 6000 50 60 80",
        "FRAME PUT U1 3000 55 70 200",
        "VIDEO GET U1",
        "SCENE U1",
        "UNDO 1",
        "SCENE U1",
        "UNDO 2",
        "VIDEO GET U1",
        "STATS U1",
        "QUIT",
    ]))
    cases.append(add("05_func_delete_restore", "functional", "Frame and video deletion restored by undo.", [
        "VIDEO NEW D1 keep 15000",
        "VIDEO NEW D2 drop 7000",
        "FRAME PUT D1 0 12 5 10",
        "FRAME PUT D1 2000 30 6 12",
        "FRAME PUT D1 5000 31 70 13",
        "FRAME PUT D2 0 80 90 300",
        "FRAME DEL D1 2000",
        "VIDEO DEL D2",
        "QUERY VIDEOS 0",
        "UNDO 1",
        "VIDEO GET D2",
        "UNDO 1",
        "SCENE D1",
        "QUIT",
    ]))
    cases.append(add("06_func_query_ranges", "functional", "Inclusive range scans for all four scene metrics.", [
        "VIDEO NEW Q1 ranges 24000",
        "FRAME PUT Q1 0 10 2 15",
        "FRAME PUT Q1 2000 10 3 16",
        "FRAME PUT Q1 5000 32 4 18",
        "FRAME PUT Q1 8000 33 80 19",
        "FRAME PUT Q1 12000 15 5 30",
        "FRAME PUT Q1 16000 16 6 31",
        "QUERY SCENES brightness 20 40",
        "QUERY SCENES motion 0 60",
        "QUERY SCENES frames 1 2",
        "QUERY SCENES span 1000 4000",
        "SCENE Q1 4",
        "QUIT",
    ]))
    cases.append(add("07_func_video_filter", "functional", "Video listing threshold and lexicographic ordering.", [
        "VIDEO NEW Z9 zero 5000",
        "VIDEO NEW A0 one 6000",
        "VIDEO NEW M5 two 7000",
        "FRAME PUT A0 0 20 1 0",
        "FRAME PUT A0 3000 50 2 1",
        "FRAME PUT M5 0 5 1 0",
        "FRAME PUT M5 2000 6 1 1",
        "FRAME PUT M5 4000 30 2 2",
        "QUERY VIDEOS 0",
        "QUERY VIDEOS 1",
        "QUERY VIDEOS 2",
        "QUERY VIDEOS 3",
        "QUIT",
    ]))
    cases.append(add("08_func_rank_ties", "functional", "Ranking keys and stable ascending id tie breaks.", [
        "VIDEO NEW T1 alpha 8000",
        "VIDEO NEW T2 beta 9000",
        "VIDEO NEW T3 gamma 10000",
        "FRAME PUT T1 0 50 40 10",
        "FRAME PUT T2 0 49 40 11",
        "FRAME PUT T3 0 48 41 12",
        "FRAME PUT T1 3000 20 5 13",
        "FRAME PUT T2 3000 21 6 14",
        "TOP 4 scenes",
        "TOP 4 frames",
        "TOP 4 duration",
        "TOP 4 motion",
        "TOP 2 scenes",
        "QUIT",
    ]))
    cases.append(add("09_func_stats_median", "functional", "Even-count mean and median scene span.", [
        "VIDEO NEW E1 median 20000",
        "FRAME PUT E1 0 10 1 0",
        "FRAME PUT E1 2000 10 2 1",
        "FRAME PUT E1 4000 40 3 2",
        "FRAME PUT E1 8000 40 4 3",
        "FRAME PUT E1 10000 10 5 4",
        "FRAME PUT E1 12000 10 6 5",
        "FRAME PUT E1 14000 10 7 6",
        "STATS E1",
        "STATS ALL",
        "SCENE E1",
        "QUIT",
    ]))
    cases.append(add("10_func_cross_command", "functional", "State changes reflected across scene, query and stats.", [
        "VIDEO NEW X1 cross 16000",
        "VIDEO NEW X2 other 12000",
        "FRAME PUT X1 0 10 3 100",
        "FRAME PUT X1 5000 29 4 101",
        "FRAME PUT X2 0 90 99 300",
        "FRAME PUT X2 4000 70 98 301",
        "VIDEO SET X1 crossed 18000",
        "FRAME PUT X2 8000 20 10 310",
        "SCENE X1",
        "SCENE X2",
        "TOP 2 scenes",
        "QUERY SCENES span 5000 9000",
        "STATS X1",
        "UNDO 1",
        "STATS X2",
        "QUIT",
    ]))
    cases.append(add("11_edge_empty", "boundary", "Empty and whitespace-only stdin yields no output.", [
        "",
        "   ",
        "\t",
    ]))
    cases.append(add("12_edge_thresholds", "boundary", "Exact 18 brightness, 60 motion and 45 hue boundaries.", [
        "VIDEO NEW B1 bright 10000",
        "FRAME PUT B1 0 10 1 0",
        "FRAME PUT B1 1000 27 2 1",
        "FRAME PUT B1 2000 28 3 2",
        "FRAME PUT B1 3000 28 59 3",
        "FRAME PUT B1 4000 28 60 4",
        "FRAME PUT B1 5000 27 61 5",
        "VIDEO NEW H1 hue 5000",
        "FRAME PUT H1 0 20 1 0",
        "FRAME PUT H1 1000 20 2 44",
        "FRAME PUT H1 2000 20 3 89",
        "FRAME PUT H1 3000 20 4 300",
        "SCENE B1",
        "SCENE H1",
        "QUERY SCENES motion 60 60",
        "QUIT",
    ]))
    cases.append(add("13_edge_zero_neg_extremes", "boundary", "Zero timestamps, extreme metrics and negative arguments.", [
        "VIDEO NEW N1 extremes 5000",
        "VIDEO NEW N2 tiny 1000",
        "FRAME PUT N1 0 0 0 0",
        "FRAME PUT N1 4999 100 100 359",
        "FRAME PUT N2 0 0 50 180",
        "FRAME PUT N1 -1 10 10 10",
        "FRAME PUT N1 5000 11 11 11",
        "FRAME PUT N1 0 101 0 0",
        "SCENE N1",
        "SCENE N2",
        "QUERY SCENES brightness 0 0",
        "STATS N2",
        "QUIT",
    ]))
    cases.append(add("14_edge_single_and_ties", "boundary", "Single-frame videos and tied ranking values.", [
        "VIDEO NEW A2 single 4000",
        "VIDEO NEW A1 single 4000",
        "VIDEO NEW A3 single 4000",
        "FRAME PUT A2 0 50 30 20",
        "FRAME PUT A1 0 50 30 20",
        "FRAME PUT A3 0 50 30 20",
        "TOP 5 scenes",
        "TOP 5 frames",
        "TOP 5 duration",
        "TOP 5 motion",
        "STATS A1",
        "QUERY VIDEOS 1",
        "SCENE A1",
        "QUIT",
    ]))
    cases.append(add("15_cf_early_exits", "control_flow", "Guard clauses, invalid early exits and recovery.", [
        "FRAME PUT",
        "VIDEO NEW",
        "VIDEO NEW V1",
        "VIDEO NEW V1 good 1000 extra",
        "VIDEO NEW V! bad 1000",
        "VIDEO NEW V1 good 1000",
        "VIDEO NEW V1 again 2000",
        "FRAME PUT V1 0 10 10 10",
        "FRAME PUT V1 0 11 11 11",
        "FRAME PUT V9 0 12 12 12",
        "VIDEO SET V1 renamed 500",
        "VIDEO SET V1 renamed 1000",
        "VIDEO SET V1 renamed 2000",
        "SCENE V1",
        "STATS V1",
        "QUIT",
    ]))
    cases.append(add("16_cf_loop_continue_break", "control_flow", "Filtered loops, continue style skips and threshold branches.", [
        "VIDEO NEW L1 loops 20000",
        "FRAME PUT L1 0 5 10 10",
        "FRAME PUT L1 1000 6 11 11",
        "FRAME PUT L1 2000 24 12 12",
        "FRAME PUT L1 3000 25 13 13",
        "FRAME PUT L1 4000 26 61 14",
        "FRAME PUT L1 5000 27 62 15",
        "FRAME PUT L1 6000 80 5 60",
        "FRAME PUT L1 7000 81 6 61",
        "FRAME PUT L1 8000 60 7 62",
        "QUERY SCENES brightness 20 70",
        "QUERY SCENES motion 0 59",
        "QUERY SCENES motion 60 100",
        "QUERY VIDEOS 5",
        "TOP 1 frames",
        "QUIT",
    ]))
    cases.append(add("17_err_syntax_args", "error_handling", "Syntax, type, range and lookup errors followed by recovery.", [
        "VIDEO",
        "VIDEO NEW V1",
        "VIDEO NEW V! bad 1000",
        "VIDEO NEW V1 bad 999",
        "VIDEO NEW V1 good 5000",
        "FRAME PUT",
        "FRAME PUT V9 0 10 10 10",
        "FRAME PUT V1 -1 10 10 10",
        "FRAME PUT V1 0 101 1 1",
        "FRAME PUT V1 0 1 101 1",
        "FRAME PUT V1 0 1 1 360",
        "FRAME DEL V1 77",
        "VIDEO GET V404",
        "QUERY SCENES bogus 0 10",
        "QUERY SCENES brightness 9 5",
        "QUERY VIDEOS -1",
        "TOP 0 scenes",
        "TOP 2 bogus",
        "STATS V404",
        "UNDO 0",
        "UNDO 1",
        "FRAME PUT V1 0 10 10 10",
        "VIDEO GET V1",
        "STATS V1",
        "QUIT",
    ]))
    cases.append(add("18_err_domain_recovery", "error_handling", "Domain conflicts, deletes and undo recovery.", [
        "VIDEO NEW R1 first 10000",
        "VIDEO NEW R1 second 12000",
        "FRAME PUT R1 9000 20 10 10",
        "VIDEO SET R1 short 9000",
        "VIDEO SET R1 renamed 10000",
        "FRAME PUT R1 9500 20 10 10",
        "FRAME DEL R1 8999",
        "FRAME DEL R1 9000",
        "FRAME DEL R1 9999",
        "VIDEO DEL R9",
        "UNDO 1",
        "UNDO 3",
        "VIDEO GET R1",
        "FRAME PUT R1 5000 30 70 80",
        "SCENE R1",
        "STATS R1",
        "QUIT",
    ]))
    cases.append(add("19_stress_scale", "stress", "Five hundred deterministic frames across ten videos.", stress_scale()))
    cases.append(add("20_stress_adversarial_churn", "stress", "Interleaved inserts, updates, deletes, undo and queries.", adversarial_churn()))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p172_video_scene_recognition_viewer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(cases), "cases")

if __name__ == "__main__":
    main()
