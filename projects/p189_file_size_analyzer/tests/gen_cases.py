"""Deterministic generator for the file size analyzer semantic test suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
MANIFEST = os.path.join(BASE, "manifest.json")

ENTRIES = []


def write_case(cid, tag, lines, description):
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + ("\n" if lines else ""))
    ENTRIES.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def add(fid, size, path):
    return "ADD %s %d %s" % (fid, size, path)


def smoke_basic():
    lines = [
        add("f1", 4096, "/data/report.pdf"),
        add("f2", 512, "/data/notes.txt"),
        "GET f1",
        "GET f2",
        "STATS",
        "QUIT",
    ]
    write_case("01_smoke_basic", "smoke", lines, "Add two files, read them back, print stats")


def smoke_workflow():
    lines = [
        add("img1", 2048, "/photos/holiday.JPG"),
        add("doc1", 900, "/docs/spec.md"),
        add("arc1", 1500, "/backup/archive.zip"),
        "UPDATE img1 3000",
        "LIST 1000 4000",
        "TOP 2",
        "EXT",
        "UNDO",
        "STATS",
        "QUIT",
    ]
    write_case("02_smoke_workflow", "smoke", lines, "Full add/update/rank/report workflow")


def func_add_get():
    lines = [
        add("a", 7, "/x/a.bin"),
        add("b", 70, "/x/b.bin"),
        add("c", 700, "/x/sub/c.bin"),
        "GET b",
        "GET c",
        "GET missing",
        "STATS",
        "QUIT",
    ]
    write_case("03_func_add_get", "functional", lines, "Sequential inserts and lookups")


def func_update_del():
    lines = [
        add("u1", 100, "/srv/u1.log"),
        add("u2", 200, "/srv/u2.log"),
        add("u3", 300, "/srv/u3.log"),
        "UPDATE u1 950",
        "UPDATE u2 150",
        "DEL u2",
        "DEL u1",
        "STATS",
        "LIST 0 1000",
        "QUIT",
    ]
    write_case("04_func_update_del", "functional", lines, "Update then delete records")


def func_undo_add():
    lines = [
        add("t1", 11, "/t/1.dat"),
        add("t2", 22, "/t/2.dat"),
        "UNDO",
        "STATS",
        "GET t2",
        "UNDO",
        "STATS",
        "TOP 5",
        "QUIT",
    ]
    write_case("05_func_undo_add", "functional", lines, "Undo removes the newest insertion")


def func_undo_update_del():
    lines = [
        add("k1", 500, "/k/one.txt"),
        add("k2", 800, "/k/two.txt"),
        "UPDATE k1 1200",
        "DEL k2",
        "UNDO 2",
        "GET k1",
        "GET k2",
        "STATS",
        "EXT",
        "QUIT",
    ]
    write_case("06_func_undo_update_del", "functional", lines, "Batch undo restores size and record")


def func_list_range():
    lines = [
        add("r1", 0, "/r/zero"),
        add("r2", 999, "/r/low.dat"),
        add("r3", 1000, "/r/mid.dat"),
        add("r4", 1001, "/r/high.dat"),
        add("r5", 500000, "/r/huge.dat"),
        "LIST 0 1000",
        "LIST 1000 1001",
        "LIST 500001 999999999",
        "LIST 3 2",
        "QUIT",
    ]
    write_case("07_func_list_range", "functional", lines, "Inclusive range filtering")


def func_top_ties():
    lines = [
        add("m3", 4000, "/m/3.bin"),
        add("m1", 4000, "/m/1.bin"),
        add("m2", 4000, "/m/2.bin"),
        add("m0", 9000, "/m/0.bin"),
        add("m9", 12, "/m/9.bin"),
        "TOP 1",
        "TOP 4",
        "TOP 99",
        "QUIT",
    ]
    write_case("08_func_top_ties", "functional", lines, "Ranking with equal-size id tie-breaks")


def func_ext_report():
    lines = [
        add("e1", 100, "/e/alpha.TXT"),
        add("e2", 250, "/e/beta.txt"),
        add("e3", 400, "/e/gamma.TxT"),
        add("e4", 600, "/e/delta.md"),
        add("e5", 5, "/e/Makefile"),
        add("e6", 60, "/e/.profile"),
        "EXT",
        "TOP 3",
        "QUIT",
    ]
    write_case("09_func_ext_report", "functional", lines, "Extension aggregation with lowercase keys")


def func_stats_median():
    lines = [
        add("s1", 10, "/s/1.dat"),
        add("s2", 30, "/s/2.dat"),
        add("s3", 20, "/s/3.dat"),
        "STATS",
        add("s4", 41, "/s/4.dat"),
        "STATS",
        add("s5", 0, "/s/5.dat"),
        "STATS",
        "EXT",
        "QUIT",
    ]
    write_case("10_func_stats_median", "functional", lines, "Integer mean and median for odd/even counts")


def edge_empty():
    lines = ["", "   ", "\t", "", "QUIT"]
    write_case("11_edge_empty", "boundary", lines, "Whitespace-only stdin exits cleanly")


def edge_thresholds():
    lines = [
        add("t0", 0, "/t/zero"),
        add("t1", 1, "/t/one"),
        add("t9", 999, "/t/nine"),
        add("t10", 1000, "/t/ten"),
        add("t11", 1001, "/t/eleven"),
        "LIST 0 0",
        "LIST 999 999",
        "LIST 1000 1000",
        "LIST 1001 1001",
        "LIST 0 1000",
        "TOP 0",
        "TOP 5",
        "TOP 6",
        "CAP 5",
        "CAP 6",
        "STATS",
        "QUIT",
    ]
    write_case("12_edge_thresholds", "boundary", lines, "Exact equality and off-by-one range sweeps")


def edge_zero_neg_extremes():
    lines = [
        add("z0", 0, "/z/zero.dat"),
        "UPDATE z0 1000000000000",
        "STATS",
        add("z1", 1000000000001, "/z/too.big"),
        add("z2", -5, "/z/neg.dat"),
        add("z3", 12, "/"),
        add("z4", 12, "bad path!"),
        "CAP 0",
        add("z5", 3, "/z/five.dat"),
        "CAP 100000",
        add("z5", 3, "/z/five.dat"),
        "STATS",
        "QUIT",
    ]
    write_case("13_edge_zero_neg_extremes", "boundary", lines, "Zero, negative, maximum size and zero capacity")


def edge_single_ties():
    lines = [
        add("solo", 777, "/one/solo.bin"),
        "GET solo",
        "STATS",
        "LIST 777 777",
        "TOP 1",
        "UNDO",
        "STATS",
        "EXT",
        "QUIT",
    ]
    write_case("14_edge_single_and_ties", "boundary", lines, "Single record life cycle and self ties")


def cf_early_exits():
    lines = [
        add("c1", 64, "/c/one.dat"),
        "",
        "GET c1",
        "QUIT",
        add("ignored", 5, "/c/never.dat"),
        "STATS",
    ]
    write_case("15_cf_early_exits", "control_flow", lines, "QUIT stops the loop before later commands")


def cf_loop_continue_break():
    lines = [
        add("g1", 10, "/g/1.bin"),
        add("g2", 20, "/g/2.bin"),
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO 4",
        "TOP 0",
        "LIST 5 1",
        add("g3", 30, "/g/3.bin"),
        "UPDATE g3 31",
        "DEL g2",
        "UNDO 3",
        "STATS",
        "QUIT",
    ]
    write_case("16_cf_loop_continue_break", "control_flow", lines, "Exhausted undo guards and recovery flows")


def err_syntax_args():
    lines = [
        "FROBNICATE 1 2",
        "ADD",
        "ADD onlyid",
        "ADD a1 5 /p/x.dat extra",
        "ADD a1 5.5 /p/x.dat",
        "ADD a1 0x10 /p/x.dat",
        "ADD a1 10 p/x.dat",
        "ADD a1 10 /p/x.dat",
        "GET",
        "GET a1 extra",
        "LIST 10",
        "LIST x 20",
        "TOP",
        "TOP -1",
        "UPDATE",
        "UPDATE a1",
        "DEL",
        "CAP",
        "CAP two",
        "UNDO zero",
        "QUIT",
    ]
    write_case("17_err_syntax_args", "error_handling", lines, "Syntax, arity and numeric parse failures")


def err_domain_recovery():
    lines = [
        "GET ghost",
        "UPDATE ghost 10",
        "DEL ghost",
        "UNDO",
        add("d1", 40, "/d/1.dat"),
        add("d1", 41, "/d/1b.dat"),
        "CAP 1",
        add("d2", 50, "/d/2.dat"),
        "UPDATE d1 77",
        "GET d1",
        "CAP 4",
        add("d2", 50, "/d/2.dat"),
        "DEL d2",
        "UNDO",
        "STATS",
        "QUIT",
    ]
    write_case("18_err_domain_recovery", "error_handling", lines, "Domain errors followed by valid recovery")


def stress_scale():
    rng = random.Random(2026)
    lines = []
    for i in range(180):
        lines.append(add("f%03d" % i, rng.randint(0, 900000), "/bulk/f%03d.dat" % i))
    for i in range(120):
        fid = "f%03d" % rng.randint(0, 179)
        lines.append("UPDATE %s %d" % (fid, rng.randint(0, 900000)))
    for _ in range(120):
        cmd = rng.randint(0, 3)
        if cmd == 0:
            lines.append("TOP %d" % rng.randint(0, 12))
        elif cmd == 1:
            lines.append("LIST %d %d" % (rng.randint(0, 100000), rng.randint(400000, 900000)))
        elif cmd == 2:
            lines.append("STATS")
        else:
            lines.append("EXT")
    for i in range(60):
        lines.append("DEL f%03d" % i)
    for _ in range(60):
        lines.append("UNDO")
    for _ in range(60):
        lines.append(add("n%02d" % rng.randint(0, 99), rng.randint(0, 5000), "/new/n.dat"))
    lines.append("STATS")
    lines.append("QUIT")
    write_case("19_stress_scale", "stress", lines, "700+ deterministic commands over a large record set")


def stress_adversarial_churn():
    rng = random.Random(2026)
    lines = []
    known = []
    for step in range(620):
        pick = rng.randint(0, 99)
        if pick < 40:
            fid = "c%03d" % rng.randint(0, 400)
            size = rng.randint(0, 500000)
            path = "/churn/%s.dat" % fid
            lines.append(add(fid, size, path))
            known.append(fid)
        elif pick < 62:
            if known:
                lines.append("UPDATE %s %d" % (rng.choice(known), rng.randint(0, 500000)))
            else:
                lines.append("UPDATE none 1")
        elif pick < 78:
            if known:
                lines.append("DEL %s" % rng.choice(known))
            else:
                lines.append("DEL none")
        elif pick < 88:
            lines.append("UNDO %d" % rng.randint(1, 3) if rng.random() < 0.3 else "UNDO")
        elif pick < 94:
            lines.append("LIST %d %d" % (rng.randint(0, 2000), rng.randint(2000, 900000)))
        elif pick < 98:
            lines.append("TOP %d" % rng.randint(0, 8))
        else:
            lines.append("EXT")
    lines.append("STATS")
    lines.append("QUIT")
    write_case("20_stress_adversarial_churn", "stress", lines, "Interleaved CRUD, undo, listing and aggregation churn")


def func_cap_full_flow():
    lines = [
        "CAP 3",
        add("h1", 10, "/h/1.dat"),
        add("h2", 20, "/h/2.dat"),
        add("h3", 30, "/h/3.dat"),
        add("h4", 40, "/h/4.dat"),
        "CAP 2",
        "DEL h3",
        "UNDO",
        "STATS",
        "CAP 100000",
        add("h4", 40, "/h/4.dat"),
        "TOP 9",
        "QUIT",
    ]
    write_case("21_func_cap_full_flow", "functional", lines, "Capacity limits, shrinking and restore bypass")


def edge_cap_zero_undo():
    lines = [
        "CAP 0",
        "ADD zz 100 /z/zz.dat",
        add("ok1", 1, "/z/ok.dat"),
        "CAP 2",
        add("ok1", 1, "/z/ok.dat"),
        add("ok2", 2, "/z/ok2.dat"),
        "CAP 0",
        "DEL ok2",
        "UNDO",
        "GET ok2",
        "STATS",
        "QUIT",
    ]
    write_case("22_edge_cap_zero_undo", "boundary", lines, "Zero capacity plus undo restore above the limit")


def main():
    os.makedirs(CASES, exist_ok=True)
    smoke_basic()
    smoke_workflow()
    func_add_get()
    func_update_del()
    func_undo_add()
    func_undo_update_del()
    func_list_range()
    func_top_ties()
    func_ext_report()
    func_stats_median()
    edge_empty()
    edge_thresholds()
    edge_zero_neg_extremes()
    edge_single_ties()
    cf_early_exits()
    cf_loop_continue_break()
    err_syntax_args()
    err_domain_recovery()
    stress_scale()
    stress_adversarial_churn()
    func_cap_full_flow()
    edge_cap_zero_undo()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p189_file_size_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(ENTRIES))


if __name__ == "__main__":
    main()
