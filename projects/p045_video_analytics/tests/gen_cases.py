import json
import os
import random
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
KINDS = ["SECURITY", "RETAIL", "SPORTS"]


def seg(vid, action, obj, count, start, end):
    return "ADDSEG %s %s %s %d %d %d" % (vid, action, obj, count, start, end)


def vid(v, cam, kind, dur):
    return "ADDVID %s %s %s %d" % (v, cam, kind, dur)


def build_basic():
    return [
        vid("cam_a", "lobby", "SECURITY", 60000),
        seg("cam_a", "walk", "person", 4, 100, 900),
        seg("cam_a", "stand", "person", 2, 2000, 2600),
        "LIST cam_a",
        "MOVE cam_a 120 -40",
        "STATS cam_a",
        "RANK ALL 3",
    ]


def build_workflow():
    return [
        vid("v1", "gate", "SECURITY", 120000),
        vid("v2", "shelf", "RETAIL", 90000),
        seg("v2", "browse", "person", 7, 500, 2500),
        seg("v2", "pick", "product", 3, 2600, 2800),
        "MOVE v1 10 10",
        "MOVE v1 -5 2",
        "LIST v2",
        "STATS ALL",
        "DELVID v1",
        "UNDO 1",
        "STATS ALL",
        "QUIT",
    ]


def build_register_list():
    return [
        vid("z9", "parking", "SECURITY", 30000),
        vid("a1", "mall", "RETAIL", 45000),
        seg("a1", "look", "person", 2, 1000, 1500),
        seg("a1", "touch", "product", 5, 200, 700),
        seg("a1", "leave", "person", 1, 700, 900),
        "LIST a1",
        "LIST z9",
        "LIST nope",
        "STATS ALL",
    ]


def build_windows():
    return [
        vid("w", "cam", "SPORTS", 10000),
        seg("w", "sprint", "athlete", 9, 0, 1000),
        seg("w", "jump", "athlete", 1, 1000, 1001),
        seg("w", "land", "athlete", 4, 9999, 10000),
        seg("w", "rest", "athlete", 2, 5000, 5000),
        seg("w", "late", "athlete", 2, 9990, 10001),
        "LIST w",
    ]


def build_move_trace():
    lines = [vid("m1", "drone", "SPORTS", 4000)]
    moves = [(0, 0), (5, 7), (-5, -7), (100000, -100000), (-100000, 100000), (3, -4)]
    for dx, dy in moves:
        lines.append("MOVE m1 %d %d" % (dx, dy))
    lines.append("MOVE ghost 1 1")
    lines.append("MOVE m1 -100001 0")
    lines.append("STATS m1")
    return lines


def build_undo_addseg():
    return [
        vid("u", "cam", "RETAIL", 50000),
        seg("u", "a", "person", 3, 100, 200),
        seg("u", "b", "person", 1, 300, 400),
        seg("u", "c", "cart", 6, 500, 700),
        "UNDO 2",
        "LIST u",
        seg("u", "d", "cart", 2, 800, 900),
        "LIST u",
        "STATS u",
    ]


def build_undo_delete():
    return [
        vid("d1", "cam", "SECURITY", 9000),
        seg("d1", "x", "car", 2, 10, 20),
        seg("d1", "y", "car", 3, 30, 60),
        "DELVID d1",
        "STATS ALL",
        "UNDO 1",
        "LIST d1",
        "STATS d1",
        "UNDO 1",
        "STATS ALL",
    ]


def build_rank_tie():
    return [
        vid("b", "c", "RETAIL", 5000),
        vid("a", "c", "RETAIL", 5000),
        vid("c", "c", "RETAIL", 5000),
        vid("s", "c", "SPORTS", 4000),
        seg("a", "p", "o", 5, 0, 100),
        seg("b", "p", "o", 5, 0, 50),
        seg("c", "p", "o", 4, 0, 10),
        seg("c", "q", "o", 1, 20, 30),
        "RANK RETAIL 5",
        "RANK SPORTS 5",
        "RANK ALL 2",
    ]


def build_stats_median():
    return [
        vid("s1", "c", "SECURITY", 20000),
        seg("s1", "a", "o", 1, 0, 100),
        seg("s1", "b", "o", 2, 100, 300),
        seg("s1", "c", "o", 9, 300, 900),
        seg("s1", "d", "o", 4, 900, 1400),
        "STATS s1",
        "STATS ALL",
    ]


def build_rank_all_k():
    lines = []
    for i in range(6):
        lines.append(vid("r%d" % i, "c", KINDS[i % 3], 1000 + i))
        lines.append(seg("r%d" % i, "act", "obj", i + 1, 0, 10 + i))
    lines.append("RANK ALL 4")
    lines.append("RANK ALL 100000")
    lines.append("RANK RETAIL 0")
    lines.append("RANK BAD 2")
    return lines


def build_cross_state():
    return [
        vid("x1", "c", "RETAIL", 8000),
        seg("x1", "enter", "person", 2, 0, 100),
        "MOVE x1 4 4",
        "DELVID x1",
        "UNDO 2",
        "STATS x1",
        seg("x1", "exit", "person", 3, 7000, 8000),
        "UNDO 3",
        "LIST x1",
        "UNDO 5",
        "STATS ALL",
        "RANK ALL 3",
    ]


def build_history_clamp():
    return [
        vid("h", "c", "SPORTS", 3000),
        seg("h", "a", "o", 1, 0, 10),
        seg("h", "b", "o", 2, 10, 30),
        "UNDO 100000",
        "STATS ALL",
        "UNDO 1",
        "UNDO 0",
        "UNDO -3",
        "UNDO abc",
        "LIST h",
    ]


def build_empty():
    return ["", "   ", "\t", "", "QUIT"]


def build_thresholds():
    return [
        vid("t", "c", "RETAIL", 1),
        seg("t", "a", "o", 1, 0, 1),
        seg("t", "b", "o", 1000, 0, 1),
        seg("t", "c", "o", 1001, 0, 1),
        seg("t", "d", "o", 0, 0, 1),
        seg("t", "e", "o", 5, 1, 1),
        seg("t", "f", "o", 5, 0, 2),
        seg("t", "g", "o", 5, -1, 1),
        vid("t0", "c", "RETAIL", 0),
        vid("tmax", "c", "RETAIL", 86400000),
        seg("tmax", "z", "o", 2, 86399999, 86400000),
        "UNDO 1",
    ]


def build_extremes():
    return [
        vid("e", "c", "SPORTS", 86400000),
        seg("e", "a", "o", 1000, 0, 86400000),
        "MOVE e -100000 -100000",
        "MOVE e 100000 100000",
        "MOVE e 0 0",
        "MOVE e 2147483647 0",
        "MOVE e 999999999999 0",
        "MOVE e +12 -0",
        "STATS e",
        "RANK SPORTS 1",
    ]


def build_single_ties():
    return [
        vid("only", "c", "SECURITY", 100),
        seg("only", "a", "o", 1, 0, 10),
        seg("only", "b", "o", 1, 0, 10),
        "LIST only",
        "RANK SECURITY 100000",
        "STATS only",
        "UNDO 100000",
        "STATS ALL",
    ]


def build_early_exits():
    return [
        "   ",
        "NOPE",
        "ADDVID",
        "ADDVID a b SECURITY",
        "ADDSEG a b c",
        "ADDVID a cam SECURITY 100",
        "ADDVID a cam SECURITY 100",
        "QUIT",
        "LIST a",
    ]


def build_loop_control():
    return [
        "LIST x",
        "RANK ALL 5",
        "STATS x",
        "UNDO 5",
        vid("l", "c", "RETAIL", 2000),
        "UNDO 7",
        "RANK ALL 2",
        "LIST l",
        "STATS l",
    ]


def build_err_syntax():
    return [
        "ADDVID bad!name cam SECURITY 100",
        "ADDVID ok cam SECURITY 1.5",
        "ADDVID ok cam SECURITY 0x10",
        "ADDVID ok cam SECURITY 99999999",
        "ADDVID ok cam SECURITY -5",
        "ADDSEG ok a o five 0 10",
        "MOVE ok 1",
        "UNDO",
        "UNDO 1 2",
        "STATS",
        "RANK ALL",
        "LIST a b",
        "ADDVID ok cam SECURITY 100",
        "LIST ok",
    ]


def build_err_domain():
    return [
        "ADDSEG ghost a o 1 0 10",
        "MOVE ghost 1 1",
        "DELVID ghost",
        "STATS ghost",
        "ADDVID ghost cam RETAIL 100",
        "ADDVID ghost cam RETAIL 100",
        seg("ghost", "a", "o", 1, 50, 50),
        seg("ghost", "a", "o", 1, 50, 101),
        seg("ghost", "a", "o", 1, 0, 100),
        "UNDO 1",
        "STATS ghost",
    ]


def gen_stress_scale(rng):
    lines = []
    vids = []
    for i in range(24):
        v = "sv%02d" % i
        vids.append(v)
        lines.append(vid(v, "cam%02d" % (i % 5), KINDS[i % 3], 20000 + i * 100))
    for i in range(540):
        v = vids[rng.randrange(len(vids))]
        choice = rng.randrange(100)
        if choice < 55:
            start = rng.randrange(0, 15000)
            length = rng.randrange(1, 5000)
            end = min(start + length, 20000 + 23 * 100)
            lines.append(seg(v, "act%d" % (i % 7), "obj%d" % (i % 5), rng.randrange(1, 200), start, end))
        elif choice < 72:
            lines.append("MOVE %s %d %d" % (v, rng.randrange(-500, 501), rng.randrange(-500, 501)))
        elif choice < 82:
            lines.append("LIST " + v)
        elif choice < 90:
            lines.append("STATS " + v)
        elif choice < 96:
            lines.append("RANK %s %d" % (KINDS[rng.randrange(3)], rng.randrange(1, 6)))
        else:
            lines.append("UNDO %d" % rng.randrange(1, 4))
    lines.append("STATS ALL")
    lines.append("RANK ALL 10")
    return lines


def gen_stress_churn(rng):
    lines = [vid("c1", "cam", "SECURITY", 30000), vid("c2", "cam", "RETAIL", 30000)]
    for i in range(390):
        vid_name = "c1" if i % 2 == 0 else "c2"
        choice = (i * 7 + rng.randrange(11)) % 12
        if choice < 3:
            start = rng.randrange(0, 25000)
            lines.append(seg(vid_name, "s%d" % (i % 4), "o%d" % (i % 3), rng.randrange(1, 50), start, start + rng.randrange(1, 4000)))
        elif choice < 5:
            lines.append("MOVE %s %d %d" % (vid_name, rng.randrange(-999, 1000), rng.randrange(-999, 1000)))
        elif choice < 7:
            lines.append("UNDO %d" % rng.randrange(1, 5))
        elif choice == 7:
            lines.append("DELVID " + vid_name)
            lines.append("ADDVID %s cam %s 30000" % (vid_name, "SECURITY" if vid_name == "c1" else "RETAIL"))
        elif choice == 8:
            lines.append("LIST " + vid_name)
        elif choice == 9:
            lines.append("STATS " + vid_name)
        elif choice == 10:
            lines.append("RANK ALL 4")
        else:
            lines.append("UNDO 2")
    return lines


CASE_DEFS = [
    ("01_smoke_basic", "smoke", "Register one video with two segments, list it, move and rank.", build_basic()),
    ("02_smoke_workflow", "smoke", "Two videos, segments, movement, delete and undo restore.", build_workflow()),
    ("03_func_register_and_list", "functional", "Registration and LIST ordering across multiple videos.", build_register_list()),
    ("04_func_segment_windows", "functional", "Segment window validation and duration reporting.", build_windows()),
    ("05_func_move_trace", "functional", "Signed movement accumulation and path length.", build_move_trace()),
    ("06_func_undo_addseg", "functional", "Partial undo of added segments keeps later segment ids.", build_undo_addseg()),
    ("07_func_undo_delete", "functional", "Delete then undo restores the full segment set.", build_undo_delete()),
    ("08_func_rank_tiebreak", "functional", "Multi-key ranking with equal totals and durations.", build_rank_tie()),
    ("09_func_stats_median", "functional", "Integer mean and lower median over odd/even counts.", build_stats_median()),
    ("10_func_rank_all_k", "functional", "Kind filter, top-k clamp and invalid rank arguments.", build_rank_all_k()),
    ("11_edge_empty", "boundary", "Whitespace-only stdin exits cleanly with no output.", build_empty()),
    ("12_edge_thresholds", "boundary", "Exact duration/count/time boundaries and just-over cases.", build_thresholds()),
    ("13_edge_zero_neg_extremes", "boundary", "Signed extremes, zero deltas and overflow rejection.", build_extremes()),
    ("14_edge_single_and_ties", "boundary", "Single video with tied segments and full undo.", build_single_ties()),
    ("15_cf_early_exits", "control_flow", "Guard clauses, duplicate guard and QUIT early exit.", build_early_exits()),
    ("16_cf_loop_continue_break", "control_flow", "Empty-store scans, clamped undo loops and topped rank.", build_loop_control()),
    ("17_err_syntax_args", "error_handling", "Bad tokens, floats, overflow and wrong arity followed by recovery.", build_err_syntax()),
    ("18_err_domain_recovery", "error_handling", "Missing/duplicate ids and range errors then valid recovery.", build_err_domain()),
    ("21_func_cross_state", "functional", "Interleaved mutate/delete/undo keeps cross-command state.", build_cross_state()),
    ("22_func_history_clamp", "functional", "Undo clamping at empty history and invalid undo args.", build_history_clamp()),
]


def main():
    rng = random.Random(2026)
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for cid, tag, desc, lines in CASE_DEFS:
        in_file = "cases/%s.in" % cid
        path = os.path.join(CASES, cid + ".in")
        text = "\n".join(lines)
        if text:
            text = text + "\n"
        with open(path, "w", encoding="utf-8", newline="\n") as handle:
            handle.write(text)
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": in_file,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    stress = [
        ("19_stress_scale", "stress", "640 deterministic valid commands across 24 videos.", gen_stress_scale(rng)),
        ("20_stress_adversarial_churn", "stress", "392 interleaved add/segment/move/delete/undo queries.", gen_stress_churn(rng)),
    ]
    for cid, tag, desc, lines in stress:
        path = os.path.join(CASES, cid + ".in")
        with open(path, "w", encoding="utf-8", newline="\n") as handle:
            handle.write("\n".join(lines) + "\n")
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    entries.sort(key=lambda item: item["id"])
    manifest = {
        "schema_version": "2.0",
        "task_id": "p045_video_analytics",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    sys.exit(main())
