#!/usr/bin/env python3
"""Deterministic case generator for the FamilyMusicJam CLI (seed 7777)."""
import json
import os
import random

SEED = 7777
HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")

INSTRUMENTS = ["piano", "drums", "guitar", "bass", "flute"]
SORTS = ["score", "tempo", "bars", "id"]
FIELDS = [("tempo", 40, 240), ("bars", 1, 64), ("level", 1, 5)]

ORDER = []
CASES = {}


def add(cid, tag, desc, lines):
    """Register one case in manifest order."""
    ORDER.append(cid)
    CASES[cid] = {"tag": tag, "desc": desc, "lines": lines}


def reg(tid, member, inst, tempo, bars, level):
    """Build a canonical REGISTER line."""
    return "REGISTER id=%s member=%s instrument=%s tempo=%d bars=%d level=%d" % (
        tid, member, inst, tempo, bars, level
    )


def build_smoke():
    add("01_smoke_basic", "smoke", "register, inspect and report a two-part jam",
        [
            reg("a1", "ana", "piano", 90, 8, 3),
            "INSPECT id=a1",
            reg("a2", "ben", "drums", 120, 4, 2),
            "REPORT",
            "EXIT",
        ])
    add("02_smoke_workflow", "smoke", "three-part family jam with filter and leaderboard",
        [
            reg("m1", "mila", "guitar", 100, 12, 4),
            reg("m2", "noah", "bass", 80, 16, 2),
            reg("m3", "olive", "flute", 110, 6, 5),
            "FILTER instrument=bass",
            "LEADERBOARD k=2",
            "REPORT",
            "QUIT",
        ])


def build_functional():
    add("03_func_register_inspect", "functional", "every instrument registers and inspects",
        [
            reg("i1", "ana", "piano", 90, 8, 3),
            reg("i2", "ben", "drums", 100, 4, 2),
            reg("i3", "cy", "guitar", 110, 12, 4),
            reg("i4", "dee", "bass", 70, 16, 1),
            reg("i5", "eli", "flute", 130, 6, 5),
            "INSPECT id=i1", "INSPECT id=i2", "INSPECT id=i3",
            "INSPECT id=i4", "INSPECT id=i5",
            "REPORT",
            "EXIT",
        ])
    add("04_func_update_fields", "functional", "tempo, bars and level updates recompute scores",
        [
            reg("u1", "ana", "piano", 90, 8, 3),
            reg("u2", "ben", "guitar", 60, 24, 2),
            "UPDATE id=u1 field=tempo value=140",
            "UPDATE id=u1 field=bars value=32",
            "UPDATE id=u1 field=level value=5",
            "UPDATE id=u2 field=tempo value=240",
            "UPDATE id=u2 field=level value=1",
            "INSPECT id=u1", "INSPECT id=u2",
            "FILTER instrument=piano sort=bars",
            "REPORT",
            "EXIT",
        ])
    add("05_func_remove_flow", "functional", "removal shrinks counters and lookup misses",
        [
            reg("r1", "ana", "piano", 90, 8, 3),
            reg("r2", "ben", "drums", 90, 8, 2),
            reg("r3", "cy", "guitar", 90, 8, 4),
            reg("r4", "dee", "bass", 90, 8, 1),
            "REMOVE id=r2",
            "REMOVE id=r4",
            "INSPECT id=r2",
            "FILTER instrument=drums",
            "REPORT",
            "REMOVE id=r1",
            "FILTER instrument=guitar",
            "EXIT",
        ])
    add("06_func_filter_predicates", "functional", "instrument, minlevel and maxtempo combinations",
        [
            reg("f1", "ana", "piano", 60, 8, 1),
            reg("f2", "ben", "piano", 90, 8, 3),
            reg("f3", "cy", "piano", 150, 8, 5),
            reg("f4", "dee", "drums", 60, 8, 2),
            reg("f5", "eli", "drums", 90, 8, 4),
            reg("f6", "fay", "guitar", 120, 8, 3),
            reg("f7", "gus", "bass", 200, 8, 2),
            reg("f8", "hal", "flute", 75, 8, 5),
            "FILTER instrument=piano minlevel=3",
            "FILTER instrument=piano maxtempo=90",
            "FILTER instrument=drums minlevel=3 maxtempo=90",
            "FILTER instrument=flute",
            "FILTER instrument=piano minlevel=5 maxtempo=60",
            "EXIT",
        ])
    add("07_func_filter_sorts", "functional", "all four canonical sort modes on one cohort",
        [
            reg("s1", "ana", "piano", 120, 6, 2),
            reg("s2", "ben", "piano", 60, 16, 4),
            reg("s3", "cy", "piano", 90, 10, 3),
            reg("s4", "dee", "piano", 240, 4, 5),
            reg("s5", "eli", "piano", 40, 24, 1),
            reg("s6", "fay", "piano", 90, 10, 2),
            "FILTER instrument=piano sort=score",
            "FILTER instrument=piano sort=tempo",
            "FILTER instrument=piano sort=bars",
            "FILTER instrument=piano sort=id",
            "EXIT",
        ])
    add("08_func_leaderboard_ties", "functional", "composite ranking with deterministic tie-breaks",
        [
            reg("t1", "ana", "piano", 85, 8, 3),
            reg("t2", "ben", "flute", 90, 8, 3),
            reg("t3", "cy", "drums", 130, 8, 3),
            reg("t4", "dee", "bass", 90, 8, 3),
            reg("t5", "eli", "guitar", 90, 6, 2),
            reg("t6", "fay", "guitar", 90, 6, 2),
            "LEADERBOARD k=6",
            "LEADERBOARD k=2",
            "LEADERBOARD k=1",
            reg("t7", "gus", "piano", 90, 64, 5),
            "LEADERBOARD k=3",
            "EXIT",
        ])
    add("09_func_rollback_chain", "functional", "stacked rollbacks restore updates and removals",
        [
            reg("b1", "ana", "piano", 90, 8, 3),
            reg("b2", "ben", "drums", 90, 8, 2),
            reg("b3", "cy", "guitar", 90, 8, 4),
            "UPDATE id=b1 field=level value=5",
            "UPDATE id=b2 field=tempo value=180",
            "REMOVE id=b3",
            "ROLLBACK n=1",
            "INSPECT id=b3",
            "INSPECT id=b2",
            "ROLLBACK n=2",
            "INSPECT id=b1",
            "INSPECT id=b2",
            "REPORT",
            "ROLLBACK n=1",
            "REPORT",
            "EXIT",
        ])
    add("10_func_report_stats", "functional", "rollups before and after partial removal",
        [
            reg("p1", "ana", "piano", 60, 8, 1),
            reg("p2", "ben", "drums", 75, 16, 2),
            reg("p3", "cy", "guitar", 90, 24, 3),
            reg("p4", "dee", "bass", 120, 32, 4),
            reg("p5", "eli", "flute", 200, 5, 5),
            reg("p6", "fay", "piano", 40, 64, 2),
            reg("p7", "gus", "drums", 240, 1, 1),
            "REPORT",
            "REMOVE id=p4",
            "REMOVE id=p7",
            "REPORT",
            "LEADERBOARD k=4",
            "EXIT",
        ])


def build_boundary():
    add("11_edge_empty", "boundary", "empty registry responses then first registration",
        [
            "REPORT",
            "FILTER instrument=piano",
            "LEADERBOARD k=3",
            "ROLLBACK n=1",
            "INSPECT id=zz",
            reg("e1", "ana", "piano", 90, 8, 1),
            "REPORT",
            "FILTER instrument=piano",
            "LEADERBOARD k=9",
            "ROLLBACK n=1",
            "ROLLBACK n=1",
            "FILTER instrument=piano",
            "EXIT",
        ])
    add("12_edge_thresholds", "boundary", "inclusive range boundaries and comparison sweeps",
        [
            reg("h1", "ana", "piano", 40, 1, 1),
            reg("h2", "ben", "piano", 240, 64, 5),
            reg("h3", "cy", "piano", 60, 32, 3),
            reg("h4", "dee", "piano", 120, 32, 3),
            "FILTER instrument=piano maxtempo=40",
            "FILTER instrument=piano maxtempo=60",
            "FILTER instrument=piano minlevel=1",
            "FILTER instrument=piano minlevel=5",
            "FILTER instrument=piano minlevel=5 maxtempo=240",
            "UPDATE id=h1 field=tempo value=39",
            "UPDATE id=h1 field=tempo value=40",
            "UPDATE id=h2 field=bars value=65",
            "UPDATE id=h2 field=level value=6",
            "REPORT",
            "EXIT",
        ])
    add("13_edge_zero_neg_extremes", "boundary", "zero, negative and oversized numeric arguments",
        [
            "REGISTER id=z1 member=ana instrument=piano tempo=0 bars=8 level=1",
            "REGISTER id=z2 member=ben instrument=piano tempo=-90 bars=8 level=3",
            "REGISTER id=z3 member=cy instrument=piano tempo=90 bars=0 level=3",
            "REGISTER id=z4 member=dee instrument=piano tempo=90 bars=8 level=0",
            "REGISTER id=z5 member=eli instrument=piano tempo=1000000001 bars=8 level=3",
            "REGISTER id=z6 member=fay instrument=piano tempo=9999999999 bars=8 level=3",
            reg("z7", "gus", "piano", 90, 8, 3),
            "UPDATE id=z7 field=tempo value=-5",
            "UPDATE id=z7 field=bars value=+5",
            "UPDATE id=z7 field=level value=05",
            "ROLLBACK n=0",
            "ROLLBACK n=-1",
            "INSPECT id=z7",
            "EXIT",
        ])
    add("14_edge_single_and_ties", "boundary", "single track, oversized k and duplicate scores",
        [
            reg("o1", "ana", "flute", 90, 8, 3),
            "LEADERBOARD k=1",
            "LEADERBOARD k=1000",
            "FILTER instrument=flute sort=score",
            reg("o2", "ben", "piano", 85, 8, 3),
            reg("o3", "cy", "flute", 90, 6, 3),
            "LEADERBOARD k=3",
            "REPORT",
            "ROLLBACK n=3",
            "REPORT",
            "EXIT",
        ])


def build_control():
    add("15_cf_early_exits", "control_flow", "EXIT stops the stream and QUIT after noise",
        [
            reg("x1", "ana", "piano", 90, 8, 3),
            "REPORT",
            "EXIT",
            "REGISTER id=x2 member=ben instrument=drums tempo=90 bars=8 level=2",
            "REPORT",
            "QUIT",
        ])
    add("16_cf_loop_continue_break", "control_flow", "blank and malformed lines continue the loop",
        [
            "",
            "   ",
            reg("l1", "ana", "piano", 90, 8, 3),
            "REGISTER id=l1 member=ana instrument=piano tempo=90",
            "INSPECT id=l1",
            "",
            "REGISTER id=l2 member=ben instrument=drums tempo=90 bars=8 level=2 extra=1",
            "FILTER instrument=drums",
            "BOGUS",
            "LEADERBOARD k=2",
            "\t",
            "EXIT",
        ])


def build_errors():
    add("17_err_syntax_args", "error_handling", "token shape errors followed by a valid command",
        [
            "REGISTER id=a1 member=ana instrument=piano tempo=90 bars=8 level=3 extra",
            "REGISTER id=a1 member=ana instrument=piano tempo=90 bars=8 level",
            "REGISTER id=a1 member=ana instrument=piano tempo=90 bars=8 level=",
            "REGISTER id=a1 id=a1 member=ana instrument=piano tempo=90 bars=8 level=3",
            "REGISTER id=a1 member=ana instrument=piano tempo=90 bars=8 level=3 bogus=7",
            "=ana",
            "REPORT extra=1",
            "EXIT extra=1",
            "   ",
            "EXIT",
        ])
    add("18_err_domain_recovery", "error_handling", "domain and state errors then healthy recovery",
        [
            reg("d1", "ana", "piano", 90, 8, 3),
            "REGISTER id=d1 member=ben instrument=drums tempo=90 bars=8 level=2",
            "REGISTER id=d2 member=ben instrument=cello tempo=90 bars=8 level=2",
            "REGISTER id=d3 member=ben instrument=piano tempo=90 bars=8 level=9",
            "UPDATE id=nope field=tempo value=100",
            "UPDATE id=d1 field=speed value=100",
            "UPDATE id=d1 field=tempo value=300",
            "REMOVE id=ghost",
            "ROLLBACK n=5",
            "INSPECT id=d1",
            "UPDATE id=d1 field=tempo value=200",
            "INSPECT id=d1",
            "REMOVE id=d1",
            "ROLLBACK n=2",
            "INSPECT id=d1",
            "REPORT",
            "EXIT",
        ])


def build_stress():
    rng = random.Random(SEED)
    lines = []
    ids = []
    for i in range(60):
        tid = "s%02d" % (i + 1)
        ids.append(tid)
        lines.append(reg(tid, "m%d" % (i + 1), INSTRUMENTS[i % 5],
                         40 + rng.randrange(0, 201), 1 + rng.randrange(0, 64),
                         1 + rng.randrange(0, 5)))
    for i in range(360):
        tid = ids[rng.randrange(0, len(ids))]
        field, low, high = FIELDS[i % 3]
        lines.append("UPDATE id=%s field=%s value=%d" % (
            tid, field, low + rng.randrange(0, high - low + 1)))
        if i % 45 == 44:
            lines.append("REPORT")
        if i % 60 == 59:
            lines.append("FILTER instrument=%s sort=%s" % (
                INSTRUMENTS[i % 5], SORTS[i % 4]))
    for i in range(10):
        lines.append("LEADERBOARD k=%d" % (5 + i))
    for i in range(20):
        lines.append("REMOVE id=" + ids[i])
    for i in range(5):
        lines.append("ROLLBACK n=1")
    lines.append("REPORT")
    lines.append("EXIT")
    add("19_stress_scale", "stress", "500+ deterministic commands over a 60-track registry", lines)

    rng = random.Random(SEED + 7)
    churn = []
    base = ["c%02d" % (i + 1) for i in range(8)]
    for i in range(8):
        churn.append(reg(base[i], "k%d" % (i + 1), INSTRUMENTS[i % 5],
                         50 + rng.randrange(0, 150), 1 + rng.randrange(0, 40),
                         1 + rng.randrange(0, 5)))
    for cycle in range(20):
        churn.append(reg("n%02d" % (cycle + 1), "z%d" % (cycle + 1),
                         INSTRUMENTS[cycle % 5], 40 + rng.randrange(0, 201),
                         1 + rng.randrange(0, 64), 1 + rng.randrange(0, 5)))
        field, low, high = FIELDS[cycle % 3]
        churn.append("UPDATE id=%s field=%s value=%d" % (
            base[cycle % 8], field, low + rng.randrange(0, high - low + 1)))
        churn.append("REMOVE id=" + base[cycle % 8])
        churn.append("ROLLBACK n=1")
        churn.append("FILTER instrument=%s sort=%s" % (
            INSTRUMENTS[cycle % 5], SORTS[cycle % 4]))
        churn.append("LEADERBOARD k=%d" % (2 + cycle % 4))
        churn.append("REPORT")
        if cycle % 5 == 4:
            churn.append("ROLLBACK n=2")
    churn.append("EXIT")
    add("20_stress_adversarial_churn", "stress",
        "interleaved create/update/remove/rollback/query cycles", churn)


def write_cases():
    """Materialise .in files and the manifest."""
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p479_familymusicjam",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid in ORDER:
        spec = CASES[cid]
        path = os.path.join(CASE_DIR, cid + ".in")
        body = "\n".join(spec["lines"]) + "\n"
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(body)
        manifest["cases"].append({
            "id": cid,
            "tag": spec["tag"],
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": spec["desc"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return manifest


def main():
    """Build every case, then report a compact summary."""
    build_smoke()
    build_functional()
    build_boundary()
    build_control()
    build_errors()
    build_stress()
    manifest = write_cases()
    summary = {"ok": True, "cases": len(manifest["cases"]), "seed": SEED}
    print(json.dumps(summary))


if __name__ == "__main__":
    main()
