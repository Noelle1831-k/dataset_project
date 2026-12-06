"""Deterministic case generator for the ThreatInspector conformance suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)
CLASSES = ["clean", "pup", "suspicious", "malware", "ransomware"]


def cmd_add(fid, name, score, size, cls, flags):
    return "ADD %s %s %d %d %s %d" % (fid, name, score, size, cls, flags)


def basic_smoke():
    lines = [
        cmd_add("f1", "logon.exe", 72, 900, "malware", 3),
        cmd_add("f2", "notes.txt", 5, 1, "clean", 0),
        cmd_add("f3", "locker.dll", 88, 40, "ransomware", 1),
        "SCAN f1",
        "SCAN f2",
        "TOP 3",
        "LIST ALL 0",
        "STATS",
        "QUIT",
    ]
    return lines


def workflow_smoke():
    lines = [
        cmd_add("a1", "invoice.pdf", 61, 320, "suspicious", 2),
        cmd_add("a2", "driver.sys", 93, 780, "malware", 6),
        "QUARANTINE a2",
        "TOP 2",
        "LIST malware 90",
        "STATS",
        "UNDO",
        "STATS",
        "SCAN a2",
        "QUIT",
    ]
    return lines


def func_add_scan():
    lines = []
    specs = [
        ("c1", "clean.bin", 0, 0, "clean", 0),
        ("p1", "toolbar.exe", 44, 512, "pup", 4),
        ("s1", "helper.js", 58, 128, "suspicious", 5),
        ("m1", "crypt.dll", 77, 1024, "malware", 9),
        ("r1", "holdme.exe", 96, 2048, "ransomware", 15),
    ]
    for spec in specs:
        lines.append(cmd_add(*spec))
    for fid in ["c1", "p1", "s1", "m1", "r1"]:
        lines.append("SCAN " + fid)
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def func_update_remove():
    lines = [
        cmd_add("u1", "first.exe", 30, 100, "pup", 1),
        cmd_add("u2", "second.exe", 65, 900, "suspicious", 2),
        "SCAN u1",
        "UPDATE u1 91 ransomware 8",
        "SCAN u1",
        "UPDATE u2 12 clean 0",
        "SCAN u2",
        "REMOVE u1",
        "SCAN u1",
        "LIST ALL 0",
        "UNDO",
        "SCAN u1",
        "UNDO",
        "SCAN u2",
        "STATS",
        "QUIT",
    ]
    return lines


def func_quarantine_undo():
    lines = [
        cmd_add("q1", "stealer.exe", 90, 600, "malware", 0),
        cmd_add("q2", "adware.exe", 40, 50, "pup", 0),
        "QUARANTINE q1",
        "QUARANTINE q1",
        "QUARANTINE q2",
        "TOP 2",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
        "QUARANTINE q1",
        "SCAN q1",
        "QUIT",
    ]
    return lines


def func_top_ranking():
    lines = [
        cmd_add("k3", "gamma.bin", 70, 256, "malware", 0),
        cmd_add("k1", "alpha.bin", 70, 256, "malware", 0),
        cmd_add("k2", "beta.bin", 70, 256, "malware", 0),
        cmd_add("k0", "omega.bin", 95, 0, "ransomware", 0),
        cmd_add("k4", "delta.bin", 50, 2560, "ransomware", 15),
        "TOP 3",
        "TOP 10",
        "TOP 1",
        "TOP 0",
        "LIST ALL 0",
        "QUIT",
    ]
    return lines


def func_list_filters():
    lines = [
        cmd_add("l1", "a.exe", 10, 10, "clean", 0),
        cmd_add("l2", "b.exe", 55, 10, "pup", 1),
        cmd_add("l3", "c.exe", 62, 10, "suspicious", 2),
        cmd_add("l4", "d.exe", 84, 10, "malware", 3),
        cmd_add("l5", "e.exe", 99, 10, "ransomware", 4),
        "LIST ALL 0",
        "LIST malware 0",
        "LIST clean 100",
        "LIST suspicious 62",
        "LIST ransomware 99",
        "LIST pup 56",
        "LIST bogus 0",
        "LIST ALL 101",
        "QUIT",
    ]
    return lines


def func_stats_aggregates():
    lines = [
        cmd_add("g1", "one.bin", 10, 0, "clean", 0),
        cmd_add("g2", "two.bin", 25, 0, "pup", 0),
        cmd_add("g3", "three.bin", 41, 0, "malware", 0),
        cmd_add("g4", "four.bin", 67, 0, "ransomware", 0),
        cmd_add("g5", "five.bin", 99, 0, "malware", 0),
        "STATS",
        "QUARANTINE g4",
        "STATS",
        "REMOVE g5",
        "STATS",
        "STATS extra",
        "QUIT",
    ]
    return lines


def func_multi_undo():
    lines = [
        cmd_add("h1", "one.bin", 20, 0, "clean", 0),
        cmd_add("h2", "two.bin", 40, 0, "pup", 1),
        cmd_add("h3", "three.bin", 60, 0, "suspicious", 2),
        "UPDATE h1 95 ransomware 15",
        "UPDATE h2 91 malware 7",
        "REMOVE h3",
        "TOP 5",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "TOP 5",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT",
    ]
    return lines


def func_cross_state():
    lines = [
        cmd_add("x1", "gate.exe", 64, 512, "malware", 1),
        "QUARANTINE x1",
        "UPDATE x1 20 clean 0",
        "SCAN x1",
        "REMOVE x1",
        cmd_add("x2", "gate.exe", 64, 512, "malware", 1),
        "ADD x1 gate.exe 30 32 pup 2",
        "TOP 2",
        "LIST ALL 0",
        "UNDO",
        "UNDO",
        "LIST ALL 0",
        "STATS",
        "QUIT",
    ]
    return lines


def edge_empty():
    return ["", "   ", "\t", "", "  \t  ", "QUIT"]


def edge_thresholds():
    lines = [
        cmd_add("t1", "r90.bin", 90, 0, "ransomware", 0),
        cmd_add("t2", "r89.bin", 89, 0, "ransomware", 0),
        cmd_add("t3", "r69.bin", 69, 0, "ransomware", 0),
        cmd_add("t4", "r68.bin", 68, 0, "ransomware", 0),
        cmd_add("t5", "r43.bin", 43, 0, "ransomware", 0),
        cmd_add("t6", "r42.bin", 42, 0, "ransomware", 0),
        cmd_add("t7", "r16.bin", 16, 0, "ransomware", 0),
        cmd_add("t8", "r15.bin", 15, 0, "ransomware", 0),
        "SCAN t1",
        "SCAN t2",
        "SCAN t3",
        "SCAN t4",
        "SCAN t5",
        "SCAN t6",
        "SCAN t7",
        "SCAN t8",
        "QUARANTINE t3",
        "QUARANTINE t4",
        "QUARANTINE t3",
        "TOP 3",
        "STATS",
        "QUIT",
    ]
    return lines


def edge_extremes():
    lines = [
        cmd_add("z1", "zero.bin", 0, 0, "clean", 0),
        cmd_add("z2", "huge.bin", 100, 1000000, "ransomware", 15),
        "SCAN z1",
        "SCAN z2",
        "UPDATE z1 -1 clean 0",
        "ADD z3 x.bin 101 0 malware 0",
        "ADD z4 x.bin 50 -1 malware 0",
        "ADD z5 x.bin 50 1000001 malware 0",
        "ADD z6 x.bin 50 10 clean -1",
        "ADD z7 x.bin 50 10 clean 16",
        "ADD bad!id x.bin 50 10 clean 0",
        "ADD  toolongidentifier_abcdefghijklmnop x.bin 50 10 clean 0",
        "UPDATE z1 100 clean 15",
        "SCAN z1",
        "STATS",
        "QUIT",
    ]
    return lines


def edge_single_ties():
    lines = [
        cmd_add("s1", "only.bin", 80, 0, "malware", 0),
        "SCAN s1",
        "TOP 5",
        "STATS",
        cmd_add("t1", "tie_a.bin", 60, 0, "suspicious", 0),
        cmd_add("t2", "tie_b.bin", 60, 0, "suspicious", 0),
        cmd_add("t3", "tie_c.bin", 60, 0, "suspicious", 0),
        cmd_add("u1", "boost.bin", 60, 0, "suspicious", 1),
        "TOP 4",
        "TOP 1",
        "LIST suspicious 60",
        "QUIT",
    ]
    return lines


def edge_flag_sweep():
    lines = []
    for flags in range(16):
        lines.append(cmd_add("w%02d" % flags, "flag_%d.bin" % flags,
                             60, 0, "ransomware", flags))
    lines.append("TOP 16")
    for size in [0, 1, 255, 256, 257, 2815, 2816, 9000]:
        lines.append(cmd_add("s%d" % size, "size_%d.bin" % size,
                             50, size, "malware", 0))
        lines.append("SCAN s%d" % size)
    lines.append("LIST ALL 50")
    lines.append("QUIT")
    return lines


def cf_early_exits():
    lines = [
        "ADD only five args 50 10",
        "SCAN",
        "UPDATE u9 50 malware",
        "STATS extra",
        "TOP",
        "",
        cmd_add("e1", "guard.exe", 71, 16, "malware", 0),
        "SCAN e1",
        "TOP 1",
        "QUIT",
        "ADD after quit 99 0 ransomware 0",
        "STATS",
    ]
    return lines


def cf_loop_control():
    lines = []
    for i in range(8):
        lines.append(cmd_add("c%d" % i, "mix_%d.bin" % i,
                             10 + i * 11, i * 300, CLASSES[i % 5], i % 16))
    lines.append("LIST malware 0")
    lines.append("LIST ALL 55")
    lines.append("LIST clean 100")
    lines.append("TOP 3")
    lines.append("TOP 100")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def err_syntax_args():
    lines = [
        "HELLO",
        "ADD",
        "ADD e1",
        "ADD e1 name 50 10 malware",
        "ADD e1 name 50 10 malware 0 extra",
        "ADD e1 name abc 10 malware 0",
        "ADD e1 name 50 ten malware 0",
        "ADD e1 name 50 10 virus 0",
        "ADD e1 name 50 10 malware nine",
        "UPDATE e1 50 malware",
        "UPDATE e1 50 malware 0 extra",
        "REMOVE",
        "REMOVE e1 extra",
        "QUARANTINE",
        "TOP one",
        "TOP 1 extra",
        "LIST ALL",
        "LIST ALL x",
        "UNDO now",
        cmd_add("e1", "good.bin", 50, 10, "malware", 0),
        "SCAN e1",
        "STATS",
        "QUIT",
    ]
    return lines


def err_domain_recovery():
    lines = [
        "SCAN ghost",
        "UPDATE ghost 50 malware 0",
        "REMOVE ghost",
        "QUARANTINE ghost",
        cmd_add("d1", "twice.bin", 50, 10, "malware", 0),
        "ADD d1 twice.bin 60 10 malware 0",
        "ADD d2 mild.bin 30 10 " + "pup 0",
        "QUARANTINE d2",
        "QUARANTINE d2",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "UPDATE d1 99 ransomware 15",
        "QUARANTINE d1",
        "SCAN d1",
        "REMOVE d1",
        "UNDO",
        "SCAN d1",
        "STATS",
        "QUIT",
    ]
    return lines


def stress_scale():
    lines = []
    live = []
    for i in range(280):
        fid = "f%03d" % i
        lines.append(cmd_add(fid, "sample_%03d.bin" % i,
                             RNG.randint(0, 100), RNG.randint(0, 4000),
                             RNG.choice(CLASSES), RNG.randint(0, 15)))
        live.append(fid)
    ops = 0
    while ops < 370:
        kind = RNG.randint(0, 6)
        if kind == 0 and live:
            fid = RNG.choice(live)
            lines.append("UPDATE %s %d %s %d" % (fid, RNG.randint(0, 100),
                                                 RNG.choice(CLASSES),
                                                 RNG.randint(0, 15)))
        elif kind == 1 and live:
            lines.append("SCAN " + RNG.choice(live))
        elif kind == 2:
            lines.append("TOP %d" % RNG.randint(1, 12))
        elif kind == 3:
            lines.append("LIST %s %d" % (RNG.choice(CLASSES + ["ALL"]),
                                         RNG.randint(0, 99)))
        elif kind == 4:
            lines.append("STATS")
        elif kind == 5 and live:
            lines.append("QUARANTINE " + RNG.choice(live))
        else:
            lines.append("UNDO")
        ops += 1
    lines.append("TOP 20")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def stress_churn():
    lines = []
    pool = ["p%02d" % i for i in range(12)]
    for fid in pool[:8]:
        lines.append(cmd_add(fid, "churn_%s.bin" % fid,
                             50, 128, "malware", 3))
    for step in range(210):
        kind = RNG.randint(0, 7)
        fid = RNG.choice(pool)
        if kind == 0:
            lines.append("ADD %s churn_%s.bin %d %d %s %d" % (
                fid, fid, RNG.randint(0, 100), RNG.randint(0, 900),
                RNG.choice(CLASSES), RNG.randint(0, 15)))
        elif kind == 1:
            lines.append("UPDATE %s %d %s %d" % (fid, RNG.randint(0, 100),
                                                 RNG.choice(CLASSES),
                                                 RNG.randint(0, 15)))
        elif kind in (2, 3):
            lines.append("REMOVE " + fid)
        elif kind == 4:
            lines.append("UNDO")
        elif kind == 5:
            lines.append("SCAN " + fid)
        elif kind == 6:
            lines.append("TOP 3")
        else:
            lines.append("LIST ALL 40")
    lines.append("STATS")
    lines.append("TOP 5")
    lines.append("QUIT")
    return lines


def table():
    return [
        ("01_smoke_basic", "smoke", "Add three artifacts and read scan/ranking output.", basic_smoke()),
        ("02_smoke_workflow", "smoke", "Quarantine, rank, aggregate and undo one step.", workflow_smoke()),
        ("03_func_add_scan", "functional", "Threat scoring across all five classes and flag masks.", func_add_scan()),
        ("04_func_update_remove", "functional", "Update/remove transitions with inverses replayed by undo.", func_update_remove()),
        ("05_func_quarantine_undo", "functional", "Quarantine guards, duplicate guard and journal replay.", func_quarantine_undo()),
        ("06_func_top_ranking", "functional", "Multi-key ranking with duplicate threats and ids.", func_top_ranking()),
        ("07_func_list_filters", "functional", "Class and score filters including empty results.", func_list_filters()),
        ("08_func_stats_aggregates", "functional", "Floor mean, median and class census over changing sizes.", func_stats_aggregates()),
        ("09_func_multi_undo", "functional", "Five-step journal unwind and re-ranking.", func_multi_undo()),
        ("10_func_cross_state", "functional", "Chained add/quarantine/update/remove/undo state.", func_cross_state()),
        ("11_edge_empty", "boundary", "Whitespace-only stdin produces no output.", edge_empty()),
        ("12_edge_thresholds", "boundary", "Verdict band sweeps at 85/65/40/15 boundaries.", edge_thresholds()),
        ("13_edge_zero_neg_extremes", "boundary", "Zero, maximum and negative literal rejection.", edge_extremes()),
        ("14_edge_single_and_ties", "boundary", "Single record, three-way tie and one-row top.", edge_single_ties()),
        ("15_cf_early_exits", "control_flow", "Guard clauses, arity short-circuits and quit boundary.", cf_early_exits()),
        ("16_cf_loop_continue_break", "control_flow", "Filter continues and top limit break across eight rows.", cf_loop_control()),
        ("17_err_syntax_args", "error_handling", "Syntax/type/arity errors followed by a valid recovery.", err_syntax_args()),
        ("18_err_domain_recovery", "error_handling", "Domain errors, duplicate/quarantine guards, then recovery.", err_domain_recovery()),
        ("19_stress_scale", "stress", "650 deterministic commands over 280 registered artifacts.", stress_scale()),
        ("20_stress_adversarial_churn", "stress", "Interleaved add/update/remove/undo/query churn.", stress_churn()),
        ("21_edge_flag_sweep", "boundary", "All sixteen flag masks plus size-bonus boundaries.", edge_flag_sweep()),
    ]


def write_case(cid, lines):
    path = os.path.join(CASE_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    entries = []
    for cid, tag, desc, lines in table():
        write_case(cid, lines)
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 3000 if tag == "stress" else 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p039_threatinspector",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(entries))


if __name__ == "__main__":
    main()
