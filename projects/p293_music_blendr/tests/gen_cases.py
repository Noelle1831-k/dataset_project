"""Deterministic case generator for p293_music_blendr (22 cases, 6 tags)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK = "p293_music_blendr"


def body(lines):
    return "\n".join(lines) + "\n"


def load(tid, bpm, pitch, gain, dur):
    return "LOAD %s %d %d %d %d" % (tid, bpm, pitch, gain, dur)


def make_cases():
    cases = []

    cases.append(("01_smoke_basic", "smoke", body([
        load("alpha", 120, 0, 8000, 60000),
        load("beta", 128, -3, 7000, 45000),
        load("gamma", 90, 5, 9000, 30000),
        "LIST 0 1000",
        "RANK 3",
        "STATS",
    ]), "Three loads followed by list, rank and stats."))

    cases.append(("02_smoke_workflow", "smoke", body([
        load("a", 110, 0, 7000, 40000),
        load("b", 130, -2, 8500, 50000),
        "BLEND mix a b 5000",
        "SET mix gain 9000",
        "RANK 3",
        "STATS",
        "UNDO 1",
        "STATS",
        "QUIT",
    ]), "Load, blend, update, rank, stats and one undo."))

    cases.append(("03_func_load_set", "functional", body([
        load("t1", 40, -24, 0, 100),
        load("t2", 300, 24, 10000, 3600000),
        "SET t1 bpm 120",
        "SET t1 pitch -12",
        "SET t1 gain 5000",
        "SET t1 dur 250000",
        "SET t2 gain 0",
        "LIST 0 1000",
        "RANK 2",
        "STATS",
    ]), "Every track field updated on min/max seeds."))

    cases.append(("04_func_delete", "functional", body([
        load("one", 100, 0, 6000, 30000),
        load("two", 110, 2, 7000, 40000),
        load("three", 120, -2, 8000, 50000),
        "DEL two",
        "LIST 0 1000",
        "STATS",
        load("two", 140, 0, 6500, 35000),
        "BLEND pair one missing 1000",
        "DEL one",
        "UNDO 2",
        "LIST 0 1000",
        "RANK 3",
    ]), "Delete then reload an id and roll back two transitions."))

    cases.append(("05_func_blend_math", "functional", body([
        load("a", 127, 1, 5123, 33333),
        load("b", 93, -5, 9876, 77777),
        "BLEND ab a b 0",
        "LIST 0 1000",
        "RANK 3",
        load("c", 60, 0, 0, 5000),
        load("d", 300, 24, 10000, 100),
        "BLEND cd c d 600000",
        "STATS",
        "UNDO 2",
        "LIST 0 1000",
    ]), "Weighted blend arithmetic and duration clamping."))

    cases.append(("06_func_list_filter", "functional", body([
        load("l040", 40, 0, 1000, 1000),
        load("l060", 60, 1, 2000, 2000),
        load("l120", 120, -1, 3000, 3000),
        load("l200", 200, 2, 4000, 4000),
        load("l300", 300, -2, 5000, 5000),
        "LIST 40 40",
        "LIST 40 120",
        "LIST 300 300",
        "LIST 121 199",
        "LIST 0 1000",
        "DEL l120",
        "LIST 100 250",
        "STATS",
    ]), "Inclusive range scans including empty windows."))

    cases.append(("07_func_rank_ties", "functional", body([
        load("zeta", 120, 0, 9000, 30000),
        load("alpha", 120, 0, 9000, 30000),
        load("mike", 120, 0, 9000, 30000),
        "RANK 3",
        "SET alpha pitch 4",
        "RANK 3",
        "SET mike gain 9500",
        "RANK 3",
        "RANK 1",
        "RANK 9",
    ]), "Score ties broken by ascending id, then updates reorder."))

    cases.append(("08_func_stats_median", "functional", body([
        load("b80", 80, 0, 9000, 1000),
        load("b100", 100, 0, 7000, 1000),
        load("b120", 120, 0, 5000, 1000),
        load("b140", 140, 0, 9000, 1000),
        "STATS",
        load("b130", 130, 0, 6000, 1000),
        "STATS",
        "DEL b100",
        "STATS",
    ]), "Even and odd medians, floored mean and gain tie-break."))

    cases.append(("09_func_undo_stack", "functional", body([
        load("u1", 120, 0, 5000, 10000),
        "SET u1 bpm 130",
        "SET u1 gain 6000",
        "DEL u1",
        "UNDO 3",
        "LIST 0 1000",
        "STATS",
        "UNDO 2",
        load("u2", 90, 3, 4000, 8000),
        "UNDO 1",
        "STATS",
    ]), "Multi-step undo restores delete and field values."))

    cases.append(("10_func_cross_command", "functional", body([
        load("a", 100, 0, 6000, 20000),
        load("b", 140, 4, 8000, 30000),
        load("c", 90, -4, 4000, 40000),
        load("d", 200, 0, 9000, 50000),
        "BLEND ab a b 1000",
        "BLEND cd c d 2000",
        "BLEND all ab cd 3000",
        "SET all bpm 100",
        "RANK 4",
        "LIST 0 1000",
        "DEL a",
        "UNDO 1",
        "LIST 0 1000",
    ]), "Blends derived from blends, then cross-command rollback."))

    cases.append(("11_edge_empty", "boundary", body([
        "   ",
        "",
        "\t\t",
        "  \r",
    ]), "Whitespace-only input terminates with no output."))

    cases.append(("12_edge_thresholds", "boundary", body([
        load("lo", 40, -24, 0, 100),
        load("hi", 300, 24, 10000, 3600000),
        "LIST 40 40",
        "LIST 300 300",
        "LIST 40 300",
        "BLEND edge lo hi 0",
        load("s1", 100, 0, 5000, 1000),
        load("s2", 100, 0, 5000, 1000),
        "BLEND clamp s1 s2 1900",
        "BLEND clamp2 s1 s2 1999",
        "RANK 6",
        "STATS",
    ]), "Exact inclusive bounds and clamp-to-100 fade edges."))

    cases.append(("13_edge_zero_neg_extremes", "boundary", body([
        load("z1", 40, -24, 0, 100),
        load("z2", 300, -24, 0, 3600000),
        load("z3", 200, -1, 10000, 500),
        "LIST 0 1000",
        "RANK 3",
        "STATS",
        "BLEND zeros z1 z2 0",
        "SET z3 pitch -24",
        "SET z3 gain 0",
        "RANK 4",
        "STATS",
    ]), "Zero gain, negative pitch extremes and zero-basis blend."))

    cases.append(("14_edge_single_and_ties", "boundary", body([
        load("solo", 120, 7, 10000, 100),
        "LIST 0 1000",
        "LIST 40 119",
        "RANK 5",
        "STATS",
        "UNDO 1",
        "STATS",
        "DEL solo",
        "LIST 0 1000",
        "RANK 1",
    ]), "Single-entity store, oversized k and emptied state."))

    cases.append(("15_cf_early_exits", "control_flow", body([
        load("q1", 100, 0, 5000, 1000),
        "STATS",
        "QUIT",
        load("q2", 200, 0, 5000, 1000),
        "RANK 5",
        "QUIT trailing",
        "STATS",
    ]), "QUIT stops the loop before later commands run."))

    cases.append(("16_cf_loop_continue_break", "control_flow", body([
        "",
        load("c1", 118, 1, 4000, 9000),
        "   ",
        "BADCMD here",
        "SET c1 gain 7000",
        load("c1", 118, 1, 4000, 9000),
        "LIST 0 1000",
        "RANK 1",
        "DEL c1",
        "UNDO 1",
        load("c2", 96, -3, 8000, 12000),
        "STATS",
        "LIST 0 1000",
        "BLEND mix c2 c1 0",
        "UNDO 1",
        "STATS",
    ]), "Blank-line continue, failure continue and guard exits."))

    cases.append(("17_err_syntax_args", "error_handling", body([
        "LOAD",
        "LOAD onlyid",
        "LOAD x 120 0 5000 1000 extra",
        "SET x bpm",
        "SET x 120",
        "DEL",
        "DEL x y",
        "BLEND a b",
        "LIST",
        "LIST 100",
        "RANK",
        "STATS extra",
        "UNDO 1 2",
        "unknowncmd arg",
        "load x 120 0 5000 1000",
        load("ok", 120, 0, 5000, 1000),
        "STATS",
    ]), "Malformed arity and unknown commands followed by recovery."))

    cases.append(("18_err_domain_recovery", "error_handling", body([
        "LOAD Bad 120 0 5000 1000",
        "LOAD toolong_identifier_x 120 0 5000 1000",
        "LOAD a1 39 0 5000 1000",
        "LOAD a1 301 0 5000 1000",
        "LOAD a1 120 -25 5000 1000",
        "LOAD a1 120 25 5000 1000",
        "LOAD a1 120 0 -1 1000",
        "LOAD a1 120 0 10001 1000",
        "LOAD a1 120 0 5000 99",
        "LOAD a1 120 0 5000 3600001",
        "LOAD a1 abc 0 5000 1000",
        load("a1", 120, 0, 5000, 1000),
        load("a1", 120, 0, 5000, 1000),
        "SET a1 tempo 130",
        "SET a1 bpm -5",
        "SET ghost bpm 120",
        "DEL ghost",
        "BLEND x a1 ghost 0",
        "BLEND x a1 a1 -1",
        "BLEND x a1 a1 600001",
        "RANK 0",
        "RANK 201",
        "RANK x",
        "UNDO 33",
        "UNDO 1",
        "UNDO 1",
        "LIST 200 100",
        "LIST -1 100",
        "LIST 0 1001",
        "LIST x 100",
        load("rec", 90, 0, 4000, 5000),
        "STATS",
    ]), "Domain violations each followed by working state."))

    cases.append(("19_stress_scale", "stress", make_stress(), "540+ mixed commands over 170 tracks."))

    cases.append(("20_stress_adversarial_churn", "stress", make_churn(), "Interleaved churn of writes, blends and undos."))

    cases.append(("21_edge_capacity", "boundary", make_capacity(), "Capacity limit at 200 tracks, delete and reload."))

    cases.append(("22_func_replay_equivalence", "functional", make_replay(), "Repeated deterministic replay with nested undo."))
    return cases


def make_stress():
    rng = random.Random(2026)
    lines = []
    ids = []
    for i in range(150):
        tid = "t%03d" % i
        ids.append(tid)
        lines.append(load(tid, rng.randint(40, 300), rng.randint(-24, 24),
                          rng.randint(0, 10000), rng.randint(100, 60000)))
    for i in range(120):
        tid = ids[rng.randrange(len(ids))]
        field, value = rng.choice([
            ("bpm", rng.randint(40, 300)),
            ("pitch", rng.randint(-24, 24)),
            ("gain", rng.randint(0, 10000)),
            ("dur", rng.randint(100, 120000)),
        ])
        lines.append("SET %s %s %d" % (tid, field, value))
    for i in range(80):
        lo = rng.randint(0, 400)
        hi = lo + rng.randint(0, 600)
        if hi > 1000:
            hi = 1000
        lines.append("LIST %d %d" % (lo, hi))
    for i in range(60):
        lines.append("RANK %d" % rng.randint(1, 25))
    for i in range(40):
        lines.append("STATS")
    doomed = [ids[i] for i in range(0, 150, 5)]
    for tid in doomed:
        lines.append("DEL %s" % tid)
    for i in range(30):
        lines.append("UNDO 1")
    for i in range(20):
        lines.append("BLEND m%03d t%03d t%03d %d" % (
            i, i * 2, i * 2 + 1, rng.randint(0, 20000)))
    for i in range(40):
        lines.append("RANK %d" % rng.randint(1, 40))
    lines.append("STATS")
    return body(lines)


def make_churn():
    rng = random.Random(2026)
    lines = []
    ids = []
    for i in range(24):
        tid = "c%02d" % i
        ids.append(tid)
        lines.append(load(tid, rng.randint(70, 180), rng.randint(-12, 12),
                          rng.randint(1000, 10000), rng.randint(2000, 90000)))
    mix = 0
    for step in range(18):
        for repeat in range(4):
            tid = ids[(step * 4 + repeat) % len(ids)]
            field = ("bpm", "pitch", "gain", "dur")[(step + repeat) % 4]
            if field == "bpm":
                value = rng.randint(40, 300)
            elif field == "pitch":
                value = rng.randint(-24, 24)
            elif field == "gain":
                value = rng.randint(0, 10000)
            else:
                value = rng.randint(100, 120000)
            lines.append("SET %s %s %d" % (tid, field, value))
        for repeat in range(2):
            tid = ids[(step * 7 + repeat * 3) % len(ids)]
            lines.append("DEL %s" % tid)
        lines.append("LIST %d %d" % (rng.randint(0, 120), rng.randint(121, 400)))
        lines.append("BLEND mix%02d %s %s %d" % (
            mix, ids[step % len(ids)], ids[(step * 3 + 1) % len(ids)],
            rng.randint(0, 30000)))
        mix += 1
        lines.append("STATS")
        if step % 2 == 0:
            lines.append("UNDO 2")
        else:
            lines.append("UNDO 1")
        lines.append("RANK %d" % rng.randint(1, 8))
    for i in range(60):
        tid = ids[rng.randrange(len(ids))]
        lines.append("SET %s gain %d" % (tid, rng.randint(0, 10000)))
    for i in range(20):
        lines.append("LIST 0 1000")
    for i in range(20):
        lines.append("STATS")
    return body(lines)


def make_capacity():
    lines = []
    for i in range(200):
        lines.append(load("cap%03d" % i, 40 + (i % 200), i % 25, i % 10000,
                          100 + i * 100))
    lines.append(load("cap200", 120, 0, 5000, 1000))
    lines.append("STATS")
    lines.append("RANK 5")
    lines.append("DEL cap007")
    lines.append(load("cap200", 121, 1, 6000, 2000))
    lines.append("LIST 39 40")
    lines.append("STATS")
    return body(lines)


def make_replay():
    lines = []
    for round_no in range(3):
        for i in range(6):
            tid = "r%d%d" % (round_no, i)
            lines.append(load(tid, 60 + i * 20, i - 3, (i + 1) * 1000,
                              1000 * (i + 2)))
        lines.append("BLEND b%d r%d0 r%d5 500" % (round_no, round_no, round_no))
        lines.append("SET r%d2 gain 9999" % round_no)
        lines.append("DEL r%d4" % round_no)
        lines.append("UNDO 2")
        lines.append("LIST 0 1000")
        lines.append("RANK 4")
        lines.append("STATS")
    for i in range(10):
        lines.append("UNDO 1")
    lines.append("STATS")
    return body(lines)


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = make_cases()
    manifest_cases = []
    for case_id, tag, text, description in cases:
        with open(os.path.join(CASES, case_id + ".in"), "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
