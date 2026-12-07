"""Deterministic generation of the SimuChem semantic-preservation case suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
RNG = random.Random(2026)


def species_line(sid, atoms, bond, entropy, barrier):
    return "SPECIES %s %d %d %d %d" % (sid, atoms, bond, entropy, barrier)


def run_line(rid, cid, temp, pressure, factor):
    return "RUN %s %s %d %d %d" % (rid, cid, temp, pressure, factor)


def join(lines):
    return "\n".join(lines) + "\n"


def build_smoke_basic():
    lines = [
        species_line("h2", 2, 40000, 500, 30000),
        species_line("o2", 2, 20000, 300, 15000),
        run_line("h2", "o2", 500, 101, 500),
        "SHOW 1",
        "STATS",
        "QUIT",
    ]
    return join(lines)


def build_smoke_workflow():
    lines = [
        species_line("n2", 2, 55000, 800, 42000),
        species_line("co", 2, 61000, 640, 51000),
        species_line("no", 2, 32000, 410, 22000),
        run_line("n2", "co", 300, 200, 250),
        run_line("co", "no", 900, 5000, 750),
        "LIST",
        "TOP 2 YIELD",
        "UNDO",
        "STATS",
        "",
        "QUIT",
    ]
    return join(lines)


def build_func_species_registry():
    lines = ["SPECIES h2 2 40000 500 30000"]
    lines.append("SPECIES o2 2 20000 300 15000")
    lines.append("SPECIES n2 2 55000 800 42000")
    lines.append("SPECIES ar 1 900 120 5000")
    lines.append("LIST")
    lines.append("STATS")
    lines.append("QUIT")
    return join(lines)


def build_func_run_model():
    lines = [
        species_line("a1", 3, 90000, 1200, 80000),
        species_line("b1", 4, 10000, 200, 5000),
        species_line("c1", 1, 0, 0, 0),
        run_line("a1", "b1", 0, 1, 0),
        run_line("a1", "c1", 2000, 10000, 1000),
        run_line("b1", "c1", 750, 2500, 300),
        run_line("c1", "c1", 100, 100, 100),
        "LIST",
        "STATS",
        "QUIT",
    ]
    return join(lines)


def build_func_show_list():
    lines = [
        species_line("fe", 1, 70000, 900, 60000),
        species_line("cu", 1, 20000, 300, 25000),
        species_line("zn", 1, 45000, 600, 35000),
        run_line("fe", "cu", 400, 900, 200),
        run_line("cu", "zn", 1200, 4000, 900),
        run_line("zn", "fe", 20, 50, 10),
        "SHOW 1",
        "SHOW 3",
        "SHOW 9",
        "LIST EXERGIC",
        "LIST endergic",
        "LIST NEUTRAL",
        "LIST BOGUS",
        "QUIT",
    ]
    return join(lines)


def build_func_top_ties():
    lines = [
        species_line("x1", 2, 30000, 400, 20000),
        species_line("x2", 2, 30000, 400, 20000),
        species_line("x3", 2, 40000, 500, 30000),
    ]
    for idx in range(6):
        lines.append(run_line("x1", "x2", 100 + idx * 10, 500, 200))
    lines.append(run_line("x3", "x2", 300, 600, 400))
    lines.append("TOP 10 RATE")
    lines.append("TOP 3 YIELD")
    lines.append("TOP 4 ACTIVATION")
    lines.append("TOP 1 DELTA")
    lines.append("TOP 0 RATE")
    lines.append("TOP 3 NOPE")
    lines.append("QUIT")
    return join(lines)


def build_func_stats_report():
    lines = [
        species_line("p1", 5, 100000, 10000, 100000),
        species_line("p2", 1, 0, 0, 0),
        run_line("p1", "p2", 2000, 10000, 0),
        run_line("p2", "p1", 0, 1, 1000),
        run_line("p1", "p1", 1000, 5000, 500),
        run_line("p2", "p2", 15, 20, 15),
    ]
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("STATS")
    lines.append("QUIT")
    return join(lines)


def build_func_undo_chain():
    lines = ["SPECIES q1 2 30000 400 20000"]
    lines.append("UNDO")
    lines.append("LIST")
    lines.append("SPECIES q1 3 31000 450 21000")
    lines.append("UNDO")
    lines.append("SPECIES q2 2 60000 700 50000")
    lines.append("RUN q1 q1 200 300 100")
    lines.append("RUN q1 q2 800 1500 600")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("STATS")
    lines.append("QUIT")
    return join(lines)


def build_func_cross_state():
    lines = [
        species_line("m1", 2, 25000, 300, 18000),
        species_line("m2", 3, 70000, 900, 60000),
        run_line("m1", "m2", 600, 300, 400),
        run_line("m2", "m1", 1100, 6000, 800),
        "SPECIES m1 2 90000 1500 95000",
        "RUN m1 m2 200 700 50",
        "TOP 2 DELTA",
        "LIST",
        "UNDO",
        "LIST",
        "SPECIES m1 2 25000 300 18000",
        "RUN m1 m2 600 300 400",
        "STATS",
        "QUIT",
    ]
    return join(lines)


def build_func_species_replace():
    lines = [
        species_line("r1", 1, 1000, 100, 500),
        species_line("r2", 1, 2000, 200, 700),
        run_line("r1", "r2", 100, 100, 100),
        species_line("r1", 1, 9000, 900, 8000),
        "LIST",
        "UNDO",
        "LIST",
        "SHOW 1",
        "STATS",
        "QUIT",
    ]
    return join(lines)


def build_edge_empty():
    return "\n\n   \n\t\n\nQUIT\n"


def build_edge_thresholds():
    lines = [
        species_line("t1", 1, 0, 0, 0),
        species_line("t2", 999, 100000, 10000, 100000),
        run_line("t1", "t2", 0, 1, 0),
        run_line("t1", "t2", 2000, 10000, 1000),
        run_line("t1", "t2", 2001, 1, 0),
        run_line("t1", "t2", 0, 10001, 0),
        run_line("t1", "t2", 0, 1, 1001),
        "TOP 1 RATE",
        "TOP 1000 RATE",
        "STATS",
        "QUIT",
    ]
    return join(lines)


def build_edge_zero_neg():
    lines = [
        species_line("z1", 1, 0, 0, 0),
        species_line("z2", 1, 100000, 10000, 100000),
        species_line("z3", 999, 0, 0, 0),
        run_line("z1", "z2", 0, 1, 0),
        run_line("z2", "z1", 0, 1, 0),
        run_line("z3", "z1", 0, 1, 0),
        "SHOW 1",
        "SHOW 2",
        "SHOW 3",
        "STATS",
        "TOP 2 DELTA",
        "QUIT",
    ]
    return join(lines)


def build_edge_ties():
    lines = [
        species_line("k1", 2, 50000, 500, 40000),
        species_line("k2", 2, 50000, 500, 40000),
        run_line("k1", "k2", 500, 500, 500),
        run_line("k1", "k2", 500, 500, 500),
        run_line("k1", "k2", 500, 500, 500),
        run_line("k1", "k2", 501, 500, 500),
        "TOP 4 RATE",
        "TOP 4 ACTIVATION",
        "STATS",
        "SHOW 1",
        "SHOW 4",
        "QUIT",
    ]
    return join(lines)


def build_edge_limits():
    lines = []
    for idx in range(64):
        lines.append(species_line("c%02d" % idx, 1, idx * 100, idx * 10, idx * 20))
    lines.append(species_line("zz", 1, 100, 10, 20))
    lines.append("UNDO")
    lines.append(species_line("c00", 1, 200, 20, 40))
    lines.append("RUN c01 c02 500 500 500")
    lines.append("STATS")
    lines.append("QUIT")
    return join(lines)


def build_cf_early_exits():
    lines = [
        "SPECIES a 2 30000 400 20000",
        "RUN a b 500 500 500",
        "RUN a a 500 500 500",
        "SHOW 1",
        "SHOW 2",
        "LIST EXERGIC",
        "TOP 2 RATE",
        "UNDO",
        "STATS",
        "QUIT",
    ]
    return join(lines)


def build_cf_loop_break():
    lines = [species_line("w1", 1, 20000, 200, 10000),
             species_line("w2", 1, 40000, 400, 30000),
             species_line("w3", 1, 60000, 600, 50000)]
    for idx in range(12):
        rid = "w%d" % (1 + idx % 3)
        cid = "w%d" % (1 + (idx + 1) % 3)
        lines.append(run_line(rid, cid, 100 + idx * 50, 100 + idx * 40, idx * 20))
        if idx % 3 == 0:
            lines.append("TOP 2 YIELD")
        elif idx % 3 == 1:
            lines.append("UNDO")
        else:
            lines.append("LIST")
    lines.append("STATS")
    lines.append("QUIT")
    return join(lines)


def build_err_syntax():
    lines = [
        "SPECIES",
        "SPECIES h2",
        "SPECIES h2 2 40000 500",
        "SPECIES h2 2 40000 500 30000 extra",
        "SPECIES H2 2 40000 500 30000",
        "SPECIES 2h 2 40000 500 30000",
        "SPECIES h2 0 40000 500 30000",
        "SPECIES h2 1000 40000 500 30000",
        "SPECIES h2 2 -5 500 30000",
        "SPECIES h2 2 40000 500 30000x",
        "SPECIES h2x_ 2 40000 500 30000",
        "RUN h2 o2 5 5",
        "RUN h2 o2 -1 500 500",
        "RUN h2 o2 500 0 500",
        "RUN h2 o2 500 500 1001",
        "SHOW",
        "SHOW x",
        "LIST A B",
        "TOP 2",
        "TOP 2 RATE extra",
        "STATS extra",
        "RESET extra",
        "BOGUS 1 2",
        "QUIT now",
        "STATS",
        "QUIT",
    ]
    return join(lines)


def build_err_domain_recovery():
    lines = [
        "RUN h2 o2 500 500 500",
        "SHOW 7",
        "UNDO",
        "TOP 1 RATE",
        "STATS",
        species_line("h2", 2, 40000, 500, 30000),
        species_line("o2", 2, 20000, 300, 15000),
        "RUN h2 o2 500 500 500",
        "RUN h2 zz 500 500 500",
        "SHOW 1",
        "SHOW 01",
        "SHOW 0",
        "RUN h2 o2 500 500 500",
        "UNDO",
        "TOP 3 YIELD",
        "LIST NEUTRAL",
        "STATS",
        "QUIT",
    ]
    return join(lines)


def build_stress_scale():
    lines = []
    for idx in range(20):
        lines.append(species_line("s%d" % idx, 1 + (idx % 9),
                                  5000 + idx * 4500,
                                  200 + idx * 400,
                                  4000 + idx * 4600))
    for idx in range(490):
        rid = "s%d" % RNG.randrange(20)
        cid = "s%d" % RNG.randrange(20)
        temp = RNG.randrange(0, 2001)
        pressure = RNG.randrange(1, 10001)
        factor = RNG.randrange(0, 1001)
        lines.append(run_line(rid, cid, temp, pressure, factor))
    for idx in range(6):
        lines.append("STATS")
        lines.append("TOP %d %s" % (1 + idx, ("RATE", "YIELD", "ACTIVATION", "DELTA")[idx % 4]))
        lines.append("SHOW %d" % (1 + idx * 17))
        if idx % 2 == 0:
            lines.append("LIST EXERGIC")
    for idx in range(30):
        lines.append("UNDO")
    for idx in range(40):
        rid = "s%d" % RNG.randrange(20)
        cid = "s%d" % RNG.randrange(20)
        lines.append(run_line(rid, cid, RNG.randrange(0, 1200), RNG.randrange(1, 6000), RNG.randrange(0, 800)))
    lines.append("STATS")
    lines.append("TOP 10 DELTA")
    lines.append("QUIT")
    return join(lines)


def build_stress_churn():
    lines = [species_line("a", 1, 1000, 100, 500), species_line("b", 1, 2000, 200, 600)]
    ops = ("RUN", "RUN", "RUN", "UNDO", "SHOW", "LIST", "TOP", "STATS", "SPECIES", "BAD")
    for idx in range(600):
        op = ops[idx % len(ops)]
        if op == "RUN":
            rid = "a" if idx % 2 == 0 else "b"
            cid = "b" if idx % 2 == 0 else "a"
            lines.append(run_line(rid, cid, idx % 1500, 1 + idx % 9000, idx % 1001))
        elif op == "UNDO":
            lines.append("UNDO")
        elif op == "SHOW":
            lines.append("SHOW %d" % (1 + idx % 90))
        elif op == "LIST":
            lines.append("LIST " + ("EXERGIC", "ENDERGIC", "NEUTRAL")[idx % 3])
        elif op == "TOP":
            lines.append("TOP %d %s" % (1 + idx % 12, ("RATE", "YIELD", "ACTIVATION", "DELTA")[idx % 4]))
        elif op == "STATS":
            lines.append("STATS")
        elif op == "SPECIES":
            lines.append(species_line("a" if idx % 2 == 0 else "b", 1 + idx % 9,
                                      1000 + idx * 7, 100 + idx % 500, 500 + idx % 4000))
        else:
            lines.append("RUN nope a 5 5 5")
    lines.append("STATS")
    lines.append("TOP 20 RATE")
    lines.append("QUIT")
    return join(lines)


CASES = [
    ("01_smoke_basic", "smoke", "Minimal species registration, one run, show and stats.", build_smoke_basic),
    ("02_smoke_workflow", "smoke", "Two runs, listing, top ranking, undo and stats.", build_smoke_workflow),
    ("03_func_species_registry", "functional", "Register four species and observe empty run statistics.", build_func_species_registry),
    ("04_func_run_model", "functional", "Exercise rate, yield and verdict computation across extremes.", build_func_run_model),
    ("05_func_show_list_filter", "functional", "SHOW lookups and verdict-filtered LIST including an invalid filter.", build_func_show_list),
    ("06_func_top_ties", "functional", "Ranking with identical primary keys and run id tie-breaking.", build_func_top_ties),
    ("07_func_stats_report", "functional", "Aggregate statistics before and after an undo.", build_func_stats_report),
    ("08_func_undo_chain", "functional", "Long undo chain across species and run mutations plus empty undo.", build_func_undo_chain),
    ("09_func_cross_state", "functional", "Species replacement changes downstream run numerics.", build_func_cross_state),
    ("10_func_species_replace", "functional", "Replacing species parameters then undoing the replacement.", build_func_species_replace),
    ("11_edge_empty", "boundary", "Only whitespace lines and an explicit QUIT.", build_edge_empty),
    ("12_edge_thresholds", "boundary", "Boundary sweeps at exact command argument limits.", build_edge_thresholds),
    ("13_edge_zero_neg", "boundary", "Zero and maximum parameter extremes with negative deltas.", build_edge_zero_neg),
    ("14_edge_single_and_ties", "boundary", "Single-value ties and a one-unit difference breaking them.", build_edge_ties),
    ("15_cf_early_exits", "control_flow", "Guard clauses bail out before lookups and validation.", build_cf_early_exits),
    ("16_cf_loop_continue_break", "control_flow", "Interleaved listing, ranking and undo drives the scan loops.", build_cf_loop_break),
    ("17_err_syntax_args", "error_handling", "Arity, type and domain violations followed by valid queries.", build_err_syntax),
    ("18_err_domain_recovery", "error_handling", "Missing entities and domain errors interleaved with recovery.", build_err_domain_recovery),
    ("19_stress_scale", "stress", "490 runs, ranking batch, undo burst and continued simulation.", build_stress_scale),
    ("20_stress_adversarial_churn", "stress", "600 interleaved churn operations over two species.", build_stress_churn),
    ("21_edge_species_capacity", "boundary", "Fill the 64 species registry, overflow, then undo.", build_edge_limits),
]


def main():
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    entries = []
    for cid, tag, desc, builder in CASES:
        text = builder()
        in_path = os.path.join(CASES_DIR, cid + ".in")
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(text)
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p361_simuchem",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
