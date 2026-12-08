import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = []


def add(cid, tag, description, lines):
    CASES.append({"id": cid, "tag": tag, "description": description, "lines": lines})


def index(ident, name, size, digest, path):
    return "INDEX id=%s name=%s size=%d hash=%s path=%s" % (ident, name, size, digest, path)


add("01_smoke_basic", "smoke", "Index duplicate pair and inspect both reports.", [
    index("F1", "a.txt", 100, "aaaa1111", "/one/a.txt"),
    index("F2", "b.txt", 100, "aaaa1111", "/two/b.txt"),
    index("F3", "c.txt", 100, "bbbb2222", "/two/c.txt"),
    "REPORT top=2", "REPORT mode=stats", "EXIT"])

add("02_smoke_workflow", "smoke", "Break a duplicate group, then restore through rollback.", [
    index("F1", "keep.log", 400, "1234abcd", "/logs/keep.log"),
    index("F2", "copy.log", 400, "1234abcd", "/backup/copy.log"),
    "REPORT", "UPDATE id=F2 hash=9999dead", "REPORT", "ROLLBACK steps=1",
    "FILTER hash=1234abcd limit=5", "EXIT"])

add("03_func_index_update_filter", "functional", "Index paths, update fields, and filter views.", [
    index("A", "same.bin", 32, "aaaa0001", "/x/same.bin"),
    index("B", "same.bin", 32, "aaaa0001", "/y/same.bin"),
    index("C", "draft.bin", 32, "bbbb0002", "/z/draft.bin"),
    "FILTER name=same.bin limit=10", "FILTER prefix=d limit=10",
    "UPDATE id=C name=final.bin size=40", "FILTER min_size=33 limit=10", "EXIT"])

add("04_func_report_sorting", "functional", "Exercise reclaim, size, hash and keep ordering.", [
    index("G1", "z.bin", 50, "99999999", "/a/z.bin"),
    index("G2", "a.bin", 50, "99999999", "/b/a.bin"),
    index("G3", "m.bin", 50, "99999999", "/c/m.bin"),
    index("H1", "h.bin", 100, "aaaaaaaa", "/d/h.bin"),
    index("H2", "i.bin", 100, "aaaaaaaa", "/e/i.bin"),
    index("I1", "i1.bin", 0, "00000000", "/f/i1.bin"),
    index("I2", "i2.bin", 0, "00000000", "/g/i2.bin"),
    "REPORT top=4", "EXIT"])

add("05_func_remove_groups", "functional", "Remove members and observe group extinction.", [
    index("R1", "r1.txt", 20, "abcdabcd", "/r1"),
    index("R2", "r2.txt", 20, "abcdabcd", "/r2"),
    index("R3", "r3.txt", 20, "abcdabcd", "/r3"),
    "REMOVE id=R2", "REPORT", "REMOVE id=R1", "REPORT", "EXIT"])

add("06_func_rollback_chain", "functional", "Undo a multi-step update/remove chain.", [
    index("K1", "k1.txt", 10, "cafecafe", "/k/k1.txt"),
    index("K2", "k2.txt", 10, "cafecafe", "/k/k2.txt"),
    "UPDATE id=K1 name=k1-new.txt", "REMOVE id=K2", "REPORT",
    "ROLLBACK steps=2", "REPORT", "ROLLBACK steps=5", "REPORT", "EXIT"])

add("07_func_stats", "functional", "Compute median, p90, outlier and rate rollups.", [
    index("S1", "s0.txt", 0, "00000000", "/s/s0.txt"),
    index("S2", "s1.txt", 10, "11111111", "/s/s1.txt"),
    index("S3", "s2.txt", 20, "22222222", "/s/s2.txt"),
    index("S4", "s3.txt", 30, "33333333", "/s/s3.txt"),
    index("S5", "big.txt", 900, "44444444", "/s/big.txt"),
    index("S6", "big-copy.txt", 900, "44444444", "/s/copy.txt"),
    "REPORT mode=stats", "EXIT"])

add("08_func_filter_branches", "functional", "Every filter predicate and bounded viewport.", [
    index("Q1", "alpha.log", 1, "1111aaaa", "/q/a/alpha.log"),
    index("Q2", "beta.log", 7, "2222bbbb", "/q/b/beta.log"),
    index("Q3", "gamma.log", 9, "3333cccc", "/q/b/gamma.log"),
    index("Q4", "delta.log", 12, "4444dddd", "/q/c/delta.log"),
    "FILTER min_size=7 max_size=9 limit=10", "FILTER name=delta.log",
    "FILTER prefix=gamma", "FILTER hash=2222bbbb", "FILTER limit=1", "EXIT"])

add("09_func_group_ties", "functional", "Tie-break equal reclaim groups and top-K slicing.", [
    index("T1", "t1", 2, "eeeeeeee", "/t/1"),
    index("T2", "t2", 2, "eeeeeeee", "/t/2"),
    index("T3", "t3", 2, "eeeeeeee", "/t/3"),
    index("U1", "u1", 3, "dddddddd", "/t/4"),
    index("U2", "u2", 3, "dddddddd", "/t/5"),
    index("V1", "v1", 6, "cccccccc", "/t/6"),
    index("V2", "v2", 6, "cccccccc", "/t/7"),
    "REPORT top=2", "REPORT top=20", "EXIT"])

add("10_func_cross_state", "functional", "Move a file between groups, remove, rollback, and summarize.", [
    index("X1", "x1.dat", 8, "01010101", "/x/1"),
    index("X2", "x2.dat", 8, "01010101", "/x/2"),
    index("X3", "x3.dat", 8, "02020202", "/x/3"),
    "UPDATE id=X3 hash=01010101", "REPORT", "REMOVE id=X1", "REPORT",
    "ROLLBACK steps=1", "REPORT mode=stats", "EXIT"])

add("11_edge_empty", "boundary", "Empty-state reports and zero/empty rollback behavior.", [
    "REPORT", "REPORT mode=stats", "FILTER", "ROLLBACK steps=0",
    "ROLLBACK steps=1", "FILTER min_size=0 max_size=0", "EXIT"])

add("12_edge_thresholds", "boundary", "Inclusive size thresholds, zero-byte files and limit bounds.", [
    index("E1", "z1", 0, "aaaaaaaa", "/z/1"),
    index("E2", "z2", 0, "aaaaaaaa", "/z/2"),
    index("E3", "one", 1, "bbbbbbbb", "/z/3"),
    "FILTER min_size=0 max_size=0", "FILTER min_size=0 max_size=1 limit=50",
    "FILTER limit=1", "REPORT top=1", "REPORT top=20", "EXIT"])

add("13_edge_extremes", "boundary", "Maximum sizes, rejects, and inverted ranges after recovery.", [
    index("M1", "max1", 2000000000, "ffffffff", "/m/1"),
    index("M2", "max2", 2000000000, "ffffffff", "/m/2"),
    index("M3", "zero", 0, "00000000", "/m/3"),
    index("M4", "zero-copy", 0, "00000000", "/m/4"),
    "FILTER min_size=2000000000 max_size=2000000000",
    "INDEX id=BAD name=x size=2000000001 hash=12345678",
    "INDEX id=NEG name=x size=-1 hash=12345678",
    "FILTER min_size=9 max_size=1", "REPORT mode=stats", "EXIT"])

add("14_edge_single_ties", "boundary", "Single records, equal names, path tie-breaks and removal.", [
    index("N1", "same.txt", 5, "abcdef12", "/b/same.txt"),
    "REPORT", "FILTER limit=5",
    index("N2", "same.txt", 5, "abcdef12", "/a/same.txt"),
    index("N3", "same.txt", 5, "abcdef12", "/c/same.txt"),
    "FILTER name=same.txt", "REPORT top=3", "REMOVE id=N2", "REPORT", "EXIT"])

add("15_cf_early_exits", "control_flow", "Blank lines and EXIT short-circuit trailing commands.", [
    "", "INDEX id=C1 name=a size=1 hash=11111111 path=/a", "",
    "REPORT", "EXIT", "INDEX id=C2 name=b size=2 hash=22222222", "REPORT"])

add("16_cf_loop_continue_break", "control_flow", "Alternating guards, updates, removals and QUIT.", [
    index("L1", "l1", 3, "11111111", "/l1"), index("L2", "l2", 3, "11111111", "/l2"),
    index("L3", "l3", 3, "11111111", "/l3"), index("L4", "l4", 4, "22222222", "/l4"),
    "FILTER min_size=4", "UPDATE id=L4 hash=11111111", "REPORT top=1",
    "REMOVE id=L1", "ROLLBACK steps=1", "FILTER prefix=l limit=2",
    "UPDATE id=L2 size=999", "REMOVE id=L3", "REPORT mode=stats", "QUIT", "REPORT"])

add("17_err_syntax_args", "error_handling", "Syntax and argument failures followed by valid recovery.", [
    "BOGUS", "REPORT top", "INDEX id=Z id=Y name=z size=1 hash=11111111",
    "INDEX id=! name=z size=1 hash=11111111",
    "INDEX id=Z name=z", "INDEX id=Z name=z size=x hash=11111111",
    "INDEX id=Z name=z size=1 hash=xyz",
    "UPDATE id=Z", "UPDATE name=z", "REPORT mode=no", "EXIT"])

add("18_err_domain_recovery", "error_handling", "Duplicate, missing, empty and range errors then recovery.", [
    index("D1", "d1", 4, "abcdabcd", "/d/1"),
    "INDEX id=D1 name=d1b size=4 hash=abcdabcd",
    "UPDATE id=NOPE size=4", "REMOVE id=NOPE", "ROLLBACK steps=1",
    "ROLLBACK steps=2", "REPORT top=0", "FILTER limit=0",
    "REPORT top=1", "REPORT mode=stats", "EXIT"])


def stress_scale():
    rng = random.Random(7777)
    sizes = [0, 1, 64, 128, 512, 4096, 8192]
    digests = ["00000000", "11111111", "22222222", "33333333", "abcdef12"]
    lines = []
    for i in range(450):
        name = "f%02d.dat" % (i % 37)
        lines.append(index("S%04d" % i, name, rng.choice(sizes),
                           rng.choice(digests), "/pool%d/%s" % (i % 9, name)))
    for i in range(150):
        op = rng.randrange(6)
        ident = "S%04d" % rng.randrange(450)
        if op == 0:
            lines.append("UPDATE id=%s size=%d" % (ident, rng.choice(sizes)))
        elif op == 1:
            lines.append("REMOVE id=%s" % ident)
        elif op == 2:
            lines.append("REPORT top=3")
        elif op == 3:
            lines.append("FILTER min_size=%d max_size=%d limit=5" % (
                rng.choice(sizes), rng.choice(sizes)))
        elif op == 4:
            lines.append("ROLLBACK steps=%d" % rng.randrange(0, 4))
        else:
            lines.append("REPORT mode=stats")
    return lines + ["EXIT"]


def stress_churn():
    rng = random.Random(7777)
    lines = []
    active = set()
    for i in range(80):
        active.add("C%04d" % i)
        lines.append(index("C%04d" % i, "c%02d" % (i % 11), rng.randrange(0, 100),
                           "%08x" % (i % 7), "/c/%d" % i))
    next_id = 80
    for cycle in range(420):
        active_list = sorted(active)
        op = rng.randrange(8)
        if op <= 1:
            ident = "C%04d" % next_id
            next_id += 1
            active.add(ident)
            lines.append(index(ident, "n%02d" % (cycle % 17), rng.randrange(0, 200),
                               "%08x" % rng.randrange(9), "/new/%d" % cycle))
        elif op == 2 and active_list:
            ident = rng.choice(active_list)
            lines.append("UPDATE id=%s size=%d" % (ident, rng.randrange(0, 300)))
        elif op == 3 and active_list:
            ident = rng.choice(active_list)
            active.discard(ident)
            lines.append("REMOVE id=%s" % ident)
        elif op == 4:
            lines.append("ROLLBACK steps=%d" % rng.randrange(0, 3))
        elif op == 5:
            lines.append("FILTER prefix=n limit=5")
        elif op == 6:
            lines.append("REPORT top=4")
        else:
            lines.append("REPORT mode=stats")
    return lines + ["QUIT"]


add("19_stress_scale", "stress", "Six hundred deterministic mixed operations at scale.", stress_scale())
add("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback/query churn.", stress_churn())

os.makedirs(os.path.join(BASE, "cases"), exist_ok=True)
manifest_cases = []
for case in CASES:
    filename = case["id"] + ".in"
    path = os.path.join(BASE, "cases", filename)
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(case["lines"]) + "\n")
    manifest_cases.append({
        "id": case["id"], "tag": case["tag"],
        "in_file": "cases/" + filename, "out_file": "cases/" + case["id"] + ".out",
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": case["description"],
    })

manifest = {"schema_version": "2.0", "task_id": "p302_duplicate_file_finder",
            "default_timeout_ms": 2000, "float_tol": None, "cases": manifest_cases}
with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated %d cases" % len(manifest_cases))
