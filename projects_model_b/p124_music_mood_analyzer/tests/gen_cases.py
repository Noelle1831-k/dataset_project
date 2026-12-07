"""Deterministic case generator for the Music Mood Analyzer test suite."""
import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
RNG = random.Random(7777)
CASES = []
KEYS = ["C", "D", "E", "F", "G", "A", "B"]


def emit(cid, tag, description, lines):
    """Write one .in file and append its manifest entry."""
    os.makedirs(CASES_DIR, exist_ok=True)
    text = "\n".join(lines)
    if len(text) > 0:
        text += "\n"
    path = os.path.join(CASES_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def reg(ident, tempo, key, instr, harm, loud):
    return "REGISTER id=%s tempo=%d key=%s instr=%d harm=%d loud=%d" % (
        ident, tempo, key, instr, harm, loud)


def upd(ident, **fields):
    parts = ["UPDATE id=" + ident]
    for name in ("tempo", "key", "instr", "harm", "loud"):
        if name in fields:
            parts.append("%s=%s" % (name, fields[name]))
    return " ".join(parts)


def main():
    """Build every case, then write the manifest."""
    emit("01_smoke_basic", "smoke", "Three registers plus inspect, leaderboard, report.",
         [reg("track_a", 1280, "C", 6000, 1000, 3000),
          reg("track_b", 2600, "G", 8000, 4000, 7000),
          reg("calm_c", 400, "F", 500, 2000, 800),
          "INSPECT id=track_a", "LEADERBOARD top=2", "REPORT", "EXIT"])

    emit("02_smoke_workflow", "smoke", "Register, update, filter, remove, rollback, report.",
         [reg("alpha", 900, "C", 2000, 1500, 2000),
          reg("beta", 2200, "A", 7000, 6000, 4000),
          upd("beta", tempo=2400, loud=1000),
          "FILTER minScore=1000",
          "REMOVE id=alpha",
          "FILTER minScore=0 maxScore=10000",
          "ROLLBACK steps=1",
          "REPORT bucket=key",
          "QUIT"])

    emit("03_func_register_update", "functional", "Single and multi-field updates with inspect.",
         [reg("u1", 1000, "D", 3000, 2000, 3000),
          reg("u2", 3000, "E", 1000, 9000, 500),
          upd("u1", tempo=2900),
          upd("u1", key="B", harm=100, loud=9000),
          upd("u2", instr=0, harm=0),
          "INSPECT id=u1", "INSPECT u2", "EXIT"])

    emit("04_func_remove_rollback", "functional", "Removal, empty filter, rollback restore.",
         [reg("gone", 500, "F", 9000, 1000, 1000),
          "REMOVE id=gone",
          "FILTER descriptor=CALM",
          "ROLLBACK steps=1",
          "INSPECT id=gone",
          "ROLLBACK steps=1",
          "FILTER minScore=0",
          "EXIT"])

    emit("05_func_filter_ranges", "functional", "Descriptor, key, score range and inverted range filters.",
         [reg("f1", 2200, "C", 9000, 500, 1000),
          reg("f2", 400, "C", 500, 1000, 500),
          reg("f3", 1500, "G", 3000, 9500, 6000),
          reg("f4", 2800, "A", 6000, 100, 9000),
          "FILTER key=C",
          "FILTER descriptor=CALM minScore=0 maxScore=4000",
          "FILTER minScore=7000 maxScore=2000",
          "FILTER descriptor=SAD",
          "FILTER key=B",
          "EXIT"])

    emit("06_func_leaderboard_ties", "functional", "Metric ties, full ties and truncated top-K.",
         [reg("aa", 2100, "C", 5000, 1000, 1000),
          reg("bb", 2100, "C", 5000, 1000, 1000),
          reg("cc", 2100, "D", 2000, 8000, 6000),
          reg("dd", 300, "E", 500, 4000, 500),
          "LEADERBOARD top=4",
          "LEADERBOARD metric=energy top=2",
          "LEADERBOARD metric=calm top=3",
          "LEADERBOARD top=1",
          "EXIT"])

    emit("07_func_report_buckets", "functional", "Bucket rollups over descriptors and keys.",
         [reg("r1", 2400, "C", 6000, 500, 1000),
          reg("r2", 2400, "C", 6000, 500, 1000),
          reg("r3", 400, "D", 100, 9000, 200),
          reg("r4", 1500, "G", 4000, 3000, 4000),
          reg("r5", 900, "G", 2000, 8000, 9000),
          "REPORT",
          "REPORT bucket=descriptor",
          "REPORT bucket=key",
          "EXIT"])

    emit("08_func_inspect_detail", "functional", "Full INSPECT dumps at low and high feature values.",
         [reg("low", 200, "C", 0, 0, 0),
          reg("high", 3000, "B", 10000, 10000, 10000),
          reg("mid", 1600, "F", 4321, 5678, 2100),
          "INSPECT id=low",
          "INSPECT id=high",
          "INSPECT id=mid",
          "FILTER descriptor=ENERGETIC",
          "EXIT"])

    emit("09_func_rollback_chain", "functional", "Cascading rollbacks past journal exhaustion.",
         [reg("j1", 800, "C", 1000, 1000, 1000),
          upd("j1", tempo=2600),
          upd("j1", instr=9000),
          "REMOVE id=j1",
          "ROLLBACK steps=2",
          "INSPECT id=j1",
          "ROLLBACK steps=2",
          "INSPECT id=j1",
          "ROLLBACK steps=5",
          "ROLLBACK steps=1",
          "FILTER minScore=0 maxScore=10000",
          "EXIT"])

    emit("10_func_cross_command_state", "functional", "State observed across filters before and after mutation.",
         [reg("x1", 2500, "A", 7000, 3000, 9000),
          reg("x2", 500, "B", 400, 8000, 400),
          reg("x3", 1200, "E", 2000, 2000, 5000),
          "FILTER descriptor=ENERGETIC",
          upd("x1", tempo=400, harm=9500),
          "FILTER descriptor=SAD",
          upd("x2", harm=0, loud=10000),
          "REMOVE id=x3",
          "REPORT",
          "LEADERBOARD metric=calm",
          "EXIT"])

    emit("21_func_metric_modes", "functional", "All leaderboard metric modes with explicit top bounds.",
         [reg("m1", 2900, "C", 9000, 200, 3000),
          reg("m2", 1000, "D", 1000, 7000, 8000),
          reg("m3", 2000, "E", 5000, 5000, 5000),
          "LEADERBOARD metric=energy top=3",
          "LEADERBOARD metric=calm top=3",
          "LEADERBOARD metric=score top=32",
          "LEADERBOARD top=1 metric=energy",
          "EXIT"])

    emit("22_func_bucket_modes", "boundary", "Single-track buckets, empty registry report, empty leaderboard.",
         [reg("only", 1234, "G", 2500, 4000, 6000),
          "REPORT bucket=key",
          "REPORT bucket=descriptor",
          "LEADERBOARD top=5",
          "REMOVE id=only",
          "REPORT",
          "LEADERBOARD",
          "FILTER descriptor=HAPPY",
          "EXIT"])

    emit("11_edge_empty", "boundary", "Blank lines only, terminated by EOF.",
         ["", "   ", "\t", "", "  "])

    emit("12_edge_thresholds", "boundary", "Exact energy/instr/calmness/happiness boundary sweeps.",
         [reg("e699", 2099, "C", 5000, 1000, 10000),
          reg("e700", 2100, "C", 5000, 1000, 10000),
          reg("i4999", 2100, "C", 4999, 0, 10000),
          reg("i5000", 2100, "C", 5000, 0, 10000),
          reg("c7000", 400, "C", 3000, 5000, 3000),
          reg("c6999", 400, "C", 3000, 5000, 3001),
          reg("h5500", 400, "C", 5000, 2100, 10000),
          reg("h5499", 400, "C", 5000, 2200, 10000),
          "FILTER descriptor=ENERGETIC",
          "FILTER descriptor=CALM",
          "FILTER descriptor=HAPPY",
          "FILTER descriptor=SAD",
          "REPORT",
          "EXIT"])

    emit("13_edge_zero_neg_extremes", "boundary", "Zero and maximum features plus rejected negatives.",
         [reg("zero", 200, "C", 0, 0, 0),
          reg("maxed", 3000, "B", 10000, 10000, 10000),
          "REGISTER id=neg tempo=-1 key=C instr=0 harm=0 loud=0",
          "REGISTER id=neg2 tempo=200 key=C instr=-5 harm=0 loud=0",
          "REGISTER id=neg3 tempo=200 key=C instr=0 harm=0 loud=10001",
          "REGISTER id=neg4 tempo=199 key=C instr=0 harm=0 loud=0",
          "REGISTER id=neg5 tempo=3001 key=C instr=0 harm=0 loud=0",
          "FILTER minScore=0 maxScore=0",
          "INSPECT id=maxed",
          "LEADERBOARD top=2",
          "EXIT"])

    emit("14_edge_single_and_ties", "boundary", "Complete feature ties and top larger than population.",
         [reg("s1", 1500, "D", 2500, 4500, 6500),
          reg("s2", 1500, "D", 2500, 4500, 6500),
          reg("s3", 1500, "D", 2500, 4500, 6500),
          "LEADERBOARD top=32",
          "LEADERBOARD metric=calm top=1",
          "INSPECT id=s2",
          "ROLLBACK steps=1",
          "LEADERBOARD top=3",
          "EXIT"])

    emit("15_cf_early_exits", "control_flow", "Exit with arguments, continued processing, QUIT termination.",
         [reg("cf1", 700, "F", 1000, 1000, 1000),
          "EXIT now",
          "FILTER minScore=0",
          "ROLLBACK steps=0",
          "INSPECT id=cf1",
          "QUIT",
          reg("cf2", 900, "A", 2000, 2000, 2000),
          "EXIT"])

    emit("16_cf_loop_continue_break", "control_flow", "Guard clauses, continue paths and bounded rollback loop.",
         [reg("g1", 3000, "C", 0, 10000, 0),
          reg("g2", 200, "C", 10000, 0, 10000),
          reg("g3", 1800, "G", 5000, 5000, 5000),
          "FILTER minScore=9999 maxScore=10000",
          "FILTER key=C minScore=0 maxScore=2000",
          "FILTER descriptor=ENERGETIC key=G",
          upd("g3", tempo=2700),
          upd("g3", harm=9999),
          upd("g3", instr=10000),
          "ROLLBACK steps=3",
          "ROLLBACK steps=64",
          "ROLLBACK steps=64",
          "FILTER descriptor=BALANCED",
          "EXIT"])

    emit("17_err_syntax_args", "error_handling", "Malformed pairs, unknown keys, bad types and bad bounds.",
         ["REGISTER id=bad tempo",
          "REGISTER id=bad id=other tempo=1000 key=C instr=0 harm=0 loud=0",
          "REGISTER id=bad foo=1 tempo=1000 key=C instr=0 harm=0 loud=0",
          "REGISTER id=bad tempo=12x key=C instr=0 harm=0 loud=0",
          "REGISTER id=bad tempo=1000 key=c instr=0 harm=0 loud=0",
          "REGISTER id=bad tempo=1000 key=H instr=0 harm=0 loud=0",
          "UPDATE id=bad steps=2",
          "UPDATE id=bad",
          "FILTER minScore=abc",
          "FILTER minScore=10001",
          "LEADERBOARD top=0",
          "LEADERBOARD top=33",
          "LEADERBOARD metric=loud",
          "ROLLBACK steps=0",
          "ROLLBACK steps=-3",
          "REPORT bucket=mood",
          "INSPECT",
          "FROBNICATE id=bad",
          reg("recover", 1000, "C", 1000, 1000, 1000),
          "INSPECT id=recover",
          "EXIT"])

    emit("18_err_domain_recovery", "error_handling", "Duplicate and missing identifiers followed by recovery.",
         [reg("dup", 2000, "C", 3000, 3000, 3000),
          reg("dup", 2100, "D", 3000, 3000, 3000),
          "UPDATE id=ghost tempo=2200",
          "REMOVE id=ghost",
          "INSPECT id=ghost",
          "ROLLBACK steps=1",
          "INSPECT id=dup",
          "UPDATE id=dup tempo=2400 key=B instr=100 harm=9000 loud=100",
          "FILTER descriptor=SAD",
          "REMOVE id=dup",
          "REMOVE id=dup",
          "ROLLBACK steps=2",
          "INSPECT id=dup",
          "REPORT",
          "QUIT"])

    ids = ["t%03d" % i for i in range(220)]
    lines = []
    for ident in ids:
        lines.append(reg(ident, RNG.randrange(200, 3001), RNG.choice(KEYS),
                         RNG.randrange(0, 10001), RNG.randrange(0, 10001),
                         RNG.randrange(0, 10001)))
    for _ in range(160):
        ident = ids[RNG.randrange(0, len(ids))]
        lines.append(upd(ident, tempo=RNG.randrange(200, 3001),
                         instr=RNG.randrange(0, 10001),
                         loud=RNG.randrange(0, 10001)))
    for _ in range(20):
        lines.append("FILTER minScore=%d maxScore=%d" % (RNG.randrange(0, 6000), RNG.randrange(6000, 10001)))
        lines.append("LEADERBOARD top=%d metric=%s" % (RNG.randrange(1, 33), RNG.choice(["score", "energy", "calm"])))
    for ident in ids[:50]:
        lines.append("REMOVE id=" + ident)
    for _ in range(30):
        lines.append("ROLLBACK steps=%d" % RNG.randrange(1, 9))
    for i in range(40):
        lines.append(reg("u%03d" % i, RNG.randrange(200, 3001), RNG.choice(KEYS),
                         RNG.randrange(0, 10001), RNG.randrange(0, 10001),
                         RNG.randrange(0, 10001)))
    lines.extend(["REPORT bucket=descriptor", "REPORT bucket=key", "LEADERBOARD top=10", "EXIT"])
    emit("19_stress_scale", "stress", "Five hundred plus deterministic registry and query commands.", lines)

    churn = []
    for cycle in range(60):
        ident = "cy%03d" % cycle
        churn.append(reg(ident, 300 + (cycle * 37) % 2700, KEYS[cycle % 7],
                         (cycle * 211) % 10001, (cycle * 379) % 10001, (cycle * 577) % 10001))
        churn.append(upd(ident, tempo=200 + (cycle * 53) % 2801, harm=(cycle * 401) % 10001))
        churn.append(upd(ident, instr=(cycle * 97) % 10001, loud=(cycle * 149) % 10001))
        churn.append("FILTER minScore=%d" % ((cycle * 83) % 4000))
        churn.append("LEADERBOARD top=%d metric=%s" % (1 + cycle % 5, ["score", "energy", "calm"][cycle % 3]))
        churn.append("REMOVE id=" + ident)
        churn.append("ROLLBACK steps=%d" % (1 + cycle % 3))
        if cycle % 10 == 0:
            churn.append("REPORT")
    churn.extend(["ROLLBACK steps=64", "FILTER minScore=0 maxScore=10000", "EXIT"])
    emit("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback/query cycles.", churn)

    manifest = {
        "schema_version": "2.0",
        "task_id": "p124_music_mood_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    order = ["id", "tag", "in_file", "out_file", "expected_exit_code", "timeout_ms", "description"]
    manifest["cases"] = [{key: case[key] for key in order} for case in CASES]
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=1)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
