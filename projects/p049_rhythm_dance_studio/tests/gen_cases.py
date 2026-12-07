#!/usr/bin/env python3
"""Build the deterministic 20-case semantic-preservation corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 2026

cases = []


def add(case_id, tag, description, lines):
    """Register one case and materialize its input file immediately."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = CASES / (case_id + ".in")
    path.write_text(text, encoding="utf-8")
    cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", "Initialize, hire, open, book, settle and report.",
    ["INIT 10000", "HIRE i1 Ana 80 200", "OPEN c1 Salsa i1 500 3",
     "BOOK c1 s1", "BOOK c1 s2", "RUN c1", "QUERY STATS", "QUIT"])

add("02_smoke_workflow", "smoke", "Multi-session studio workflow with rollback.",
    ["INIT 25000", "HIRE i2 Bo 92 300", "OPEN c2 Tango i2 700 4",
     "BOOK c2 p1", "BOOK c2 p2", "BOOK c2 p3", "RUN c2", "BOOK c2 p4",
     "UNDO", "QUERY SHOW INSTRUCTOR i2", "QUERY TOP INSTRUCTORS 2", "QUIT"])

add("03_func_lifecycle", "functional", "Every primary mutation and exact integer settlement.",
    ["INIT 10000", "HIRE i1 Ana 80 200", "OPEN c1 Salsa i1 500 3",
     "BOOK c1 s1", "BOOK c1 s2", "RUN c1", "QUERY SHOW CLASS c1",
     "QUERY SHOW INSTRUCTOR i1", "QUERY STATS", "QUIT"])

add("04_func_payroll", "functional", "Ceiling payroll tiers and repeated sessions.",
    ["INIT 50000", "HIRE coach Mina 77 100", "OPEN big Ballet coach 300 20",
     "BOOK big a", "BOOK big b", "BOOK big c", "BOOK big d", "BOOK big e",
     "BOOK big f", "RUN big", "BOOK big g", "BOOK big h", "BOOK big i",
     "BOOK big j", "BOOK big k", "BOOK big l", "RUN big", "QUERY STATS",
     "QUERY SHOW CLASS big", "QUIT"])

add("05_func_undo_chain", "functional", "Rollback restores cash, bookings and aggregates.",
    ["INIT 12000", "HIRE i1 Kim 60 150", "OPEN c1 Jazz i1 400 4",
     "BOOK c1 x", "RUN c1", "QUERY STATS", "UNDO", "QUERY SHOW CLASS c1",
     "BOOK c1 y", "UNDO", "UNDO", "QUERY SHOW INSTRUCTOR i1", "QUIT"])

add("06_func_query_filters", "functional", "List filters expose available, full and idle states.",
    ["INIT 30000", "HIRE i2 Z 90 100", "HIRE i1 A 70 100",
     "OPEN c2 Swing i2 250 2", "OPEN c1 Waltz i1 300 1",
     "BOOK c2 u", "BOOK c2 v", "BOOK c1 w", "QUERY LIST CLASSES ALL",
     "QUERY LIST CLASSES FULL", "QUERY LIST CLASSES AVAILABLE",
     "QUERY LIST INSTRUCTORS IDLE", "QUERY LIST INSTRUCTORS ACTIVE", "QUIT"])

add("07_func_ranking_ties", "functional", "Revenue and session ties break by ascending id.",
    ["INIT 40000", "HIRE i2 Bee 50 100", "HIRE i1 Ace 50 100",
     "OPEN c2 Two i2 100 2", "OPEN c1 One i1 100 2",
     "BOOK c2 s", "BOOK c1 t", "RUN c2", "RUN c1",
     "QUERY TOP CLASSES 5", "QUERY TOP INSTRUCTORS 5", "QUIT"])

add("08_func_invalid_no_mutation", "functional", "Rejected operations leave all observable state intact.",
    ["INIT 5000", "HIRE i1 Nia 70 100", "OPEN c1 Tap i1 200 2",
     "HIRE i1 Dup 80 100", "OPEN c1 Again i1 200 2", "BOOK missing s",
     "BOOK c1 s", "BOOK c1 s", "RUN c1", "QUERY SHOW INSTRUCTOR i1",
     "QUERY SHOW CLASS c1", "QUERY STATS", "QUIT"])

add("09_func_cross_command", "functional", "Ranking changes after later sessions and undo.",
    ["INIT 60000", "HIRE i1 Low 40 50", "HIRE i2 High 99 500",
     "OPEN c1 Cheap i1 100 5", "OPEN c2 Rich i2 900 2",
     "BOOK c1 a", "BOOK c2 b", "BOOK c2 c", "RUN c2", "RUN c1",
     "QUERY TOP INSTRUCTORS 2", "UNDO", "QUERY TOP INSTRUCTORS 2",
     "QUERY STATS", "QUIT"])

add("10_func_zero_quality", "functional", "Quality clamps at zero and median handles even counts.",
    ["INIT 100000", "HIRE i1 Solo 0 1000",
     "OPEN c1 Expensive i1 100000 20", "OPEN c2 Cheap i1 100 1",
     "BOOK c1 a", "BOOK c1 b", "BOOK c1 c", "BOOK c1 d", "BOOK c1 e",
     "BOOK c1 f", "BOOK c1 g", "BOOK c1 h", "BOOK c1 i", "BOOK c1 j",
     "BOOK c1 k", "BOOK c1 l", "BOOK c1 m", "BOOK c1 n", "BOOK c1 o",
     "BOOK c1 p", "RUN c1", "QUERY SHOW CLASS c1", "QUERY STATS", "QUIT"])

add("11_edge_empty", "boundary", "Whitespace-only input exits cleanly at EOF.",
    [])

add("12_edge_thresholds", "boundary", "Capacity, skill, price and top-k boundaries.",
    ["INIT 10", "HIRE i0 Zero 0 1", "HIRE i1 Full 100 100000",
     "OPEN c0 Edge i0 1 1", "BOOK c0 only", "BOOK c0 extra",
     "RUN c0", "QUERY TOP CLASSES 1", "QUERY TOP INSTRUCTORS 20",
     "QUERY LIST CLASSES FULL", "QUERY STATS", "QUIT"])

add("13_edge_zero_neg_extremes", "boundary", "Zero cash, negative numbers and extreme clamps.",
    ["INIT 0", "HIRE i0 Free 0 0", "HIRE i1 Paid 100 1", "OPEN c1 X i1 -1 1",
     "OPEN c1 X i1 1 21", "BOOK c1 s", "RUN c1", "HIRE i1 Paid 100 1",
     "HIRE i1 Paid 100 1", "QUERY STATS", "QUIT"])

add("14_edge_single_and_ties", "boundary", "Single entity, exact tie and empty ranking behavior.",
    ["INIT 1000", "HIRE only One 100 1", "OPEN c1 Solo only 1 1",
     "BOOK c1 a", "RUN c1", "QUERY TOP CLASSES 3", "QUERY TOP INSTRUCTORS 3",
     "UNDO", "QUERY TOP CLASSES 3", "QUERY LIST CLASSES AVAILABLE", "QUIT"])

add("15_cf_early_exits", "control_flow", "Guard clauses, short-circuit checks and QUIT.",
    ["", "INIT 8000", "HIRE i1 G 88 100", "OPEN c1 G i1 250 2",
     "NOPE arg", "QUIT", "BOOK c1 ignored", "RUN c1"])

shared_lines = ["INIT 9000", "HIRE i1 Flow 65 100", "OPEN c1 A i1 120 2",
                "OPEN c2 B i1 80 3", "BOOK c1 x", "BOOK c1 y", "BOOK c2 z",
                "QUERY LIST CLASSES AVAILABLE", "QUERY LIST CLASSES FULL",
                "QUERY LIST INSTRUCTORS IDLE", "QUERY LIST INSTRUCTORS ACTIVE",
                "QUERY TOP CLASSES 4", "UNDO", "QUERY TOP CLASSES 4", "QUIT"]
add("16_cf_loop_continue_break", "control_flow", "Filter loops continue past excluded rows and break at QUIT.", shared_lines)

add("17_err_syntax_args", "error_handling", "Malformed arity, identifiers and numeric tokens.",
    ["INIT", "INIT x", "INIT -1", "HIRE", "HIRE bad! Name 10 20",
     "HIRE i1 Name 101 20", "HIRE i1 Name 10 nope", "OPEN c1 T missing 10 2",
     "QUERY", "QUERY SHOW CLASS", "QUERY TOP CLASSES zero", "UNDO extra", "QUIT"])

add("18_err_domain_recovery", "error_handling", "Domain errors followed by successful recovery commands.",
    ["INIT 300", "HIRE rich R 50 1000", "HIRE i1 A 50 10",
     "OPEN c1 C i1 10 20", "OPEN c1 C i1 10 2", "BOOK c1 s", "BOOK c1 s",
     "RUN c1", "HIRE i2 B 75 20", "OPEN c2 D i2 200 2",
     "BOOK c2 q", "QUERY STATS", "QUIT"])

stress = ["INIT 250000"]
for idx in range(6):
    stress.append("HIRE st%d Teacher%d %d %d" % (idx, idx, 45 + idx * 7, 80 + idx * 10))
for idx in range(6):
    stress.append("OPEN sc%d Class%d st%d %d %d" % (idx, idx, idx, 150 + idx * 25, 4 + idx % 3))
rng = random.Random(SEED)
for step in range(590):
    pick = rng.randrange(12)
    cid = "sc%d" % rng.randrange(6)
    if pick < 5:
        stress.append("BOOK %s r%d" % (cid, step))
    elif pick < 8:
        stress.append("RUN " + cid)
    elif pick == 8:
        stress.append("QUERY STATS")
    elif pick == 9:
        stress.append("UNDO")
    elif pick == 10:
        stress.append("QUERY LIST CLASSES AVAILABLE")
    else:
        stress.append("QUERY TOP INSTRUCTORS 3")
stress.extend(["QUERY LIST CLASSES ALL", "QUERY TOP CLASSES 6",
               "QUERY TOP INSTRUCTORS 6", "QUERY STATS", "QUIT"])
add("19_stress_scale", "stress", "Six-hundred-command mixed workload with queries.", stress)

churn = ["INIT 500000", "HIRE c1 Alpha 60 50", "HIRE c2 Beta 90 200",
         "OPEN k1 First c1 200 5", "OPEN k2 Second c2 500 3"]
rng2 = random.Random(SEED + 1)
for step in range(520):
    pick = step % 10
    if pick in (0, 1, 2, 3):
        churn.append("BOOK k%d ch%d" % (1 + step % 2, step))
    elif pick == 4:
        churn.append("RUN k%d" % (1 + step % 2))
    elif pick == 5:
        churn.append("UNDO")
    elif pick == 6:
        churn.append("QUERY SHOW CLASS k%d" % (1 + step % 2))
    elif pick == 7:
        churn.append("QUERY LIST CLASSES FULL")
    elif pick == 8:
        churn.append("HIRE h%d H%d %d %d" % (step, step, 50 + step % 40, 40 + step % 80))
    else:
        if step % 20 == 9:
            churn.append("OPEN z%d Z%d c%d %d %d" % (step, step, 1 + step % 2, 100 + step % 400, 2 + step % 4))
        else:
            churn.append("QUERY STATS")
churn.extend(["QUERY TOP CLASSES 5", "QUERY TOP INSTRUCTORS 5",
              "QUERY LIST INSTRUCTORS ACTIVE", "QUERY STATS", "QUIT"])
add("20_stress_adversarial_churn", "stress", "Interleaved bookings, runs, undo, opens and ranking.", churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p049_rhythm_dance_studio",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(cases))
