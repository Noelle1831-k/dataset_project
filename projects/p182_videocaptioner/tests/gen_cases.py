"""Deterministic generator for the VideoCaptioner semantic test corpus."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
WORDS = ["alpha", "beta", "gamma", "delta", "echo", "foxtrot", "golf", "hotel"]
ENTRIES = []


def emit(cid, tag, desc, lines):
    os.makedirs(CASES, exist_ok=True)
    body = "\n".join(lines)
    if body:
        body += "\n"
    with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write(body)
    ENTRIES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def caption_text(rng):
    return " ".join(rng.sample(WORDS, rng.randrange(1, 4)))


def stress_scale():
    rng = random.Random(2026)
    durations = {"v1": 90000, "v2": 45000, "v3": 120000, "v4": 30000}
    lines = ["VIDEO v1 alpha 90000", "VIDEO v2 beta 45000",
             "VIDEO v3 gamma 120000", "VIDEO v4 delta 30000"]
    while len(lines) < 600:
        roll = rng.randrange(100)
        vid = "v%d" % rng.randrange(1, 5)
        limit = durations[vid]
        if roll < 42:
            start = rng.randrange(0, limit - 4000)
            start = (start // 100) * 100
            end = start + rng.randrange(200, 4000)
            lines.append("CAP %s %d %d %s" % (vid, start, end, caption_text(rng)))
        elif roll < 54:
            lines.append("DROP %d" % rng.randrange(1, 220))
        elif roll < 66:
            lines.append("LIST %s" % vid)
        elif roll < 76:
            lines.append("STATS %s" % vid)
        elif roll < 84:
            lines.append("RANK %s %d" % (vid, rng.randrange(1, 9)))
        elif roll < 90:
            lines.append("FIND %s %s" % (vid, rng.choice(WORDS)))
        elif roll < 94:
            lines.append("EXPORT %s %s" % (vid, rng.choice(["srt", "vtt", "mp4"])))
        elif roll < 97:
            lines.append("STYLE %s mono %d navy" % (vid, rng.randrange(8, 97)))
        else:
            lines.append("UNDO")
    lines.append("STATS v3")
    lines.append("QUIT")
    return lines


def stress_churn():
    rng = random.Random(777)
    durations = {"c1": 20000, "c2": 15000, "c3": 60000}
    lines = ["VIDEO c1 one 20000", "VIDEO c2 two 15000", "VIDEO c3 three 60000"]
    while len(lines) < 380:
        roll = rng.randrange(100)
        vid = "c%d" % rng.randrange(1, 4)
        limit = durations[vid]
        if roll < 38:
            start = rng.randrange(0, limit - 2500)
            start = (start // 50) * 50
            end = start + rng.randrange(100, 2500)
            lines.append("CAP %s %d %d %s" % (vid, start, end, caption_text(rng)))
        elif roll < 52:
            lines.append("UNDO")
        elif roll < 64:
            lines.append("DROP %d" % rng.randrange(1, 140))
        elif roll < 74:
            lines.append("LIST %s" % vid)
        elif roll < 82:
            lines.append("RANK %s %d" % (vid, rng.randrange(1, 6)))
        elif roll < 90:
            lines.append("STATS %s" % vid)
        elif roll < 96:
            lines.append("STYLE %s serif %d gold" % (vid, rng.randrange(8, 97)))
        else:
            lines.append("EXPORT %s srt" % vid)
    lines.append("EXPORT c3 vtt")
    lines.append("QUIT")
    return lines


def batch_block():
    out = []
    for index in range(30):
        out.append("CAP a %d %d batch%d" % (index * 300, index * 300 + 250, index))
    return out


def main():
    emit("01_smoke_basic", "smoke", "Create a video, add two captions, list and stats.",
         ["VIDEO v1 demo 60000", "CAP v1 0 2000 Hello world",
          "CAP v1 2000 4500 second cue here", "LIST v1", "STATS v1"])
    emit("02_smoke_workflow", "smoke", "Two videos with style, search, rank and export.",
         ["VIDEO v1 demo 120000", "VIDEO v2 talk 30000",
          "CAP v1 0 1500 Opening line", "CAP v1 1500 3000 main topic",
          "CAP v2 0 1000 guest intro", "STYLE v1 serif 32 gold",
          "FIND v1 main", "RANK v1 2", "EXPORT v1 vtt", "QUIT"])
    emit("03_func_caption_crud", "functional", "Add, list, delete and double-delete captions.",
         ["VIDEO a alpha 30000", "CAP a 0 1000 one", "CAP a 1000 2000 two",
          "CAP a 2000 4000 three", "LIST a", "DROP 2", "LIST a", "DROP 2"])
    emit("04_func_style_updates", "functional", "Style sweeps with valid and invalid sizes.",
         ["VIDEO a alpha 20000", "STYLE a mono 8 red", "STYLE a serif 96 blue",
          "LIST a", "STATS a", "STYLE a mono 7 red", "STYLE a mono 97 red"])
    emit("05_func_search", "functional", "Case-insensitive substring search and a miss.",
         ["VIDEO a alpha 40000", "CAP a 0 1000 The Quick Brown Fox",
          "CAP a 1000 2500 quick silver", "CAP a 3000 5000 slow turtle",
          "FIND a QUICK", "FIND a brown", "FIND a missing"])
    emit("06_func_ranking", "functional", "Score ranking with equal-score tie-breaks.",
         ["VIDEO a alpha 30000", "CAP a 0 1000 alpha beta gamma",
          "CAP a 1000 3000 alpha", "CAP a 3000 5000 beta gamma",
          "CAP a 5000 9000 a b c d", "RANK a 3", "RANK a 9"])
    emit("07_func_stats", "functional", "Aggregate stats before and after a small cue.",
         ["VIDEO a alpha 10000", "CAP a 0 1500 aa", "CAP a 1500 3500 bb",
          "CAP a 3500 7500 cc", "STATS a", "CAP a 7500 8000 dd", "STATS a"])
    emit("08_func_export", "functional", "SRT and VTT timestamp formatting.",
         ["VIDEO a alpha 5000000", "CAP a 0 1500 Hello", "CAP a 61000 62500 World",
          "CAP a 3661234 3662234 late", "EXPORT a srt", "EXPORT a vtt"])
    emit("09_func_undo", "functional", "Undo chain restores drops, adds, style and video.",
         ["VIDEO a alpha 20000", "STYLE a mono 30 red", "CAP a 0 1000 one",
          "CAP a 1000 2000 two", "DROP 2", "UNDO", "LIST a", "UNDO", "LIST a",
          "UNDO", "STATS a", "UNDO", "LIST a", "UNDO"])
    emit("10_func_cross_state", "functional", "Drop then re-add uses a fresh id; undo retracts it.",
         ["VIDEO a alpha 10000", "VIDEO b beta 5000", "CAP a 0 1000 x",
          "CAP a 1000 2000 y", "DROP 1", "CAP a 0 1000 z", "LIST a", "UNDO",
          "LIST a", "STATS a"])
    emit("11_edge_empty", "boundary", "Whitespace-only stdin with an explicit quit.",
         ["   ", "", "\t  ", "QUIT"])
    emit("12_edge_thresholds", "boundary", "Exact size and text-length boundaries.",
         ["VIDEO a alpha 100", "CAP a 0 100 " + ("x" * 60),
          "STYLE a f 8 c", "STYLE a f 96 c", "STYLE a f 7 c", "STYLE a f 97 c",
          "CAP a 0 50 " + ("y" * 61), "VIDEO b beta 1", "CAP b 0 1 z", "LIST b"])
    emit("13_edge_zero_neg_extremes", "boundary", "Zero, negative and overflowing integers.",
         ["VIDEO a alpha 5000", "CAP a -1 100 x", "CAP a 0 0 x", "CAP a 100 50 x",
          "CAP a 0 -5 x", "CAP a 0 5001 x", "CAP a 9999999999999 100 x",
          "VIDEO b beta 0", "VIDEO c gamma -5", "VIDEO d delta 7200000",
          "VIDEO d again 10"])
    emit("14_edge_single_and_ties", "boundary", "Single cue, empty video stats, clamped k.",
         ["VIDEO a alpha 1000", "CAP a 0 1000 solo", "STATS a", "RANK a 1",
          "RANK a 5", "VIDEO e empty 500", "STATS e", "LIST e", "RANK e 2"])
    emit("15_cf_early_exits", "control_flow", "Quit short-circuits trailing commands.",
         ["LIST v1", "VIDEO v1 a 1000", "CAP v1 0 1000 hi", "QUIT",
          "CAP v1 0 500 ignored", "LIST v1"])
    emit("16_cf_loop_continue_break", "control_flow", "Guard clauses, empty needles and repeated undo.",
         ["VIDEO a alpha 10000", "CAP a 0 1000 one two", "CAP a 1000 2000 three",
          "CAP a 2000 3000 four five six", "FIND a", "FIND a one", "RANK a 0",
          "RANK a -3", "RANK a 100", "DROP 999", "STATS a", "UNDO", "UNDO",
          "UNDO", "UNDO", "LIST a"])
    emit("17_err_syntax_args", "error_handling", "Malformed commands and argument types.",
         ["BOGUS", "VIDEO", "VIDEO a", "VIDEO a t", "VIDEO 1x t 100",
          "VIDEO a t 0", "CAP", "CAP a", "CAP a 0", "CAP a x 100 txt",
          "CAP v 0 100 txt", "DROP", "DROP abc", "DROP 0", "RANK a",
          "RANK a x", "EXPORT", "EXPORT a zip", "STYLE a f", "STYLE a f 10",
          "UNDO"])
    emit("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery.",
         ["VIDEO a alpha 5000", "VIDEO a dup 10", "CAP a 0 1000 ok",
          "CAP a 500 2000 allowed", "CAP a 2000 1000 bad", "CAP a 0 6000 beyond",
          "DROP 99", "EXPORT a mp4", "FIND a nothing", "STYLE a f 200 c",
          "STYLE a f 12 c", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO", "LIST a",
          "CAP a 0 1000 again", "STATS a"])
    emit("21_func_overlap", "functional", "Overlapping cues counted by the stats query.",
         ["VIDEO a alpha 10000", "CAP a 0 3000 one", "CAP a 1000 4000 two",
          "CAP a 3500 6000 three", "STATS a", "EXPORT a srt"])
    emit("22_func_batch_ids", "functional", "Batch adds, id continuity and rank after undo.",
         ["VIDEO a alpha 20000"] + batch_block() +
         ["DROP 7", "DROP 7", "CAP a 9000 9300 after", "LIST a", "UNDO",
          "RANK a 4", "STATS a"])
    emit("19_stress_scale", "stress", "600 deterministic commands across four videos.",
         stress_scale())
    emit("20_stress_adversarial_churn", "stress", "Interleaved add/drop/undo/query churn.",
         stress_churn())

    manifest = {
        "schema_version": "2.0",
        "task_id": "p182_videocaptioner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": sorted(ENTRIES, key=lambda item: item["id"]),
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(ENTRIES))


if __name__ == "__main__":
    main()
