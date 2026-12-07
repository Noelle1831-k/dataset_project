"""Deterministic generator for the coverage-analyzer semantic test suite.

Writes tests/cases/*.in and tests/manifest.json. Expected outputs are produced
afterwards by `smoke_runner.py --record-oracle` (Python oracle).
"""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
SEED = 2026
CASES_LIST = []


def emit(cid, tag, desc, lines):
    """Persist one case file and append its manifest entry."""
    if isinstance(lines, str):
        body = lines
    else:
        body = "\n".join(lines) + "\n"
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    CASES_LIST.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        }
    )


def gen_smoke():
    emit(
        "01_smoke_basic",
        "smoke",
        "Register one file, one test, then report coverage, gaps and rank",
        [
            "FILE core 120",
            "TEST t1 core 20 44",
            "COVERAGE core",
            "GAPS core",
            "RANK 3",
        ],
    )
    emit(
        "02_smoke_workflow",
        "smoke",
        "Two-file workflow with drop, undo and final rank report",
        [
            "FILE core 100",
            "FILE util 40",
            "TEST t1 core 1 50",
            "TEST t2 util 10 40",
            "COVERAGE core",
            "DROP t1",
            "COVERAGE core",
            "UNDO",
            "COVERAGE core",
            "RANK 5",
            "QUIT",
        ],
    )


def gen_functional():
    emit(
        "03_func_file_registry",
        "functional",
        "File registry validation: duplicate id, zero lines, oversized file, missing id",
        [
            "FILE core 120",
            "FILE util 40",
            "FILE core 10",
            "COVERAGE util",
            "FILE zero 0",
            "FILE big 100001",
            "COVERAGE nope",
            "RANK 4",
        ],
    )
    emit(
        "04_func_test_union",
        "functional",
        "Overlapping and adjacent test ranges must merge before counting lines",
        [
            "FILE core 200",
            "TEST t1 core 10 40",
            "TEST t2 core 30 60",
            "TEST t3 core 61 100",
            "TEST t4 core 100 120",
            "COVERAGE core",
            "GAPS core",
            "TEST t5 core 41 55",
            "COVERAGE core",
            "RANK 2",
        ],
    )
    emit(
        "05_func_drop_rebuild",
        "functional",
        "Dropping an overlapping test forces a rebuild of the whole union",
        [
            "FILE svc 300",
            "TEST a svc 10 90",
            "TEST b svc 50 140",
            "TEST c svc 200 260",
            "COVERAGE svc",
            "DROP b",
            "COVERAGE svc",
            "GAPS svc",
            "DROP a",
            "COVERAGE svc",
            "DROP nope",
            "UNDO",
            "COVERAGE svc",
        ],
    )
    emit(
        "06_func_gaps_scan",
        "functional",
        "Gap complement at head, middle, tail, full coverage and empty file",
        [
            "FILE edge 12",
            "TEST h edge 1 1",
            "TEST m edge 5 6",
            "GAPS edge",
            "TEST tail edge 12 12",
            "GAPS edge",
            "TEST all edge 2 4",
            "TEST all2 edge 7 11",
            "GAPS edge",
            "COVERAGE edge",
            "FILE blank 1",
            "GAPS blank",
        ],
    )
    emit(
        "07_func_rank_ties",
        "functional",
        "Ranking breaks coverage ties by ascending lexicographic file id",
        [
            "FILE zeta 50",
            "FILE alpha 50",
            "FILE mid 50",
            "FILE beta 200",
            "TEST tz zeta 1 10",
            "TEST ta alpha 1 10",
            "TEST tm mid 1 10",
            "TEST tb beta 1 100",
            "RANK 10",
            "RANK 2",
            "RANK 0",
        ],
    )
    emit(
        "08_func_undo_chain",
        "functional",
        "Undo chain across TEST, FILE and DROP plus BUSY refusal",
        [
            "FILE a 50",
            "TEST t1 a 1 10",
            "COVERAGE a",
            "UNDO",
            "COVERAGE a",
            "UNDO",
            "COVERAGE a",
            "UNDO",
            "FILE b 40",
            "TEST t2 b 2 5",
            "DROP t2",
            "UNDO",
            "COVERAGE b",
            "UNDO",
            "COVERAGE b",
            "DROP t2",
            "COVERAGE b",
        ],
    )
    emit(
        "09_func_cross_command",
        "functional",
        "Cross-command consistency of coverage, gaps and rank after churn",
        [
            "FILE a 64",
            "FILE b 32",
            "FILE c 16",
            "TEST x a 8 24",
            "TEST y b 1 32",
            "TEST z c 9 16",
            "COVERAGE a",
            "COVERAGE b",
            "COVERAGE c",
            "GAPS c",
            "RANK 3",
            "DROP y",
            "RANK 3",
            "TEST w a 25 64",
            "COVERAGE a",
            "GAPS b",
            "UNDO",
            "COVERAGE a",
            "UNDO",
            "COVERAGE b",
        ],
    )
    emit(
        "10_func_aggregate_stats",
        "functional",
        "Aggregate statistics: overall bps, integer mean, median, full and empty",
        [
            "FILE f0 10",
            "FILE f1 10",
            "FILE f2 10",
            "FILE f3 10",
            "TEST g0 f0 1 10",
            "TEST g1 f1 1 5",
            "TEST g2 f2 1 1",
            "RANK 4",
            "TEST g3 f3 3 7",
            "RANK 4",
            "COVERAGE f1",
            "COVERAGE f2",
        ],
    )
    emit(
        "11_func_nested_merge",
        "functional",
        "Nested and disjoint ranges exercise repeated union recomputation",
        [
            "FILE n 500",
            "TEST r1 n 100 300",
            "TEST r2 n 120 180",
            "TEST r3 n 90 110",
            "TEST r4 n 400 460",
            "TEST r5 n 461 462",
            "TEST r6 n 40 89",
            "COVERAGE n",
            "GAPS n",
            "DROP r2",
            "COVERAGE n",
            "DROP r4",
            "COVERAGE n",
            "DROP r5",
            "COVERAGE n",
            "RANK 1",
        ],
    )


def gen_boundary():
    emit("12_edge_empty", "boundary", "Whitespace-only and empty stdin produce no output", "\n   \n\t\n\n")
    emit(
        "13_edge_thresholds",
        "boundary",
        "Exact boundaries: first line, last line, single-line range, inverted range",
        [
            "FILE a 10",
            "TEST s a 1 1",
            "TEST e a 10 10",
            "TEST all a 1 10",
            "COVERAGE a",
            "GAPS a",
            "FILE b 5",
            "TEST inv b 4 2",
            "TEST off b 1 6",
            "TEST zeroline b 0 0",
            "COVERAGE b",
        ],
    )
    emit(
        "14_edge_zero_neg_extremes",
        "boundary",
        "Zero, negative, maximum-size and oversized line counts",
        [
            "FILE z 0",
            "FILE neg -5",
            "FILE min 1",
            "FILE max 100000",
            "FILE huge 100001",
            "TEST t0 min 1 1",
            "TEST tn min 0 1",
            "TEST tm max 99999 100000",
            "COVERAGE min",
            "COVERAGE max",
            "GAPS min",
            "RANK 2",
        ],
    )
    emit(
        "15_edge_single_and_ties",
        "boundary",
        "Single entity, k larger than file count, and id-prefix tie ordering",
        [
            "FILE a 9",
            "TEST only a 5 5",
            "COVERAGE a",
            "RANK 9",
            "FILE aa 9",
            "FILE a1 9",
            "TEST t1 a1 5 5",
            "RANK 4",
            "RANK 1",
            "TEST same a 1 9",
            "COVERAGE a",
            "GAPS a",
        ],
    )


def gen_control_flow():
    emit(
        "16_cf_early_exits",
        "control_flow",
        "QUIT terminates the stream early and guard clauses reject bad rows",
        [
            "FILE core 30",
            "",
            "TEST t1 core 1 15",
            "COVERAGE core",
            "   ",
            "BADCMD one two",
            "COVERAGE core extra",
            "DROP",
            "COVERAGE core",
            "QUIT",
            "FILE late 10",
            "TEST t9 late 1 10",
            "COVERAGE late",
        ],
    )
    emit(
        "17_cf_loop_continue_break",
        "control_flow",
        "Alternating invalid rows are skipped while the valid loop keeps state",
        [
            "FILE w 20",
            "TEST a w 1 5",
            "COVERAGE",
            "COVERAGE w",
            "TEST b w 6 10",
            "TEST c w 11 20",
            "GAPS w",
            "TEST d w 21 21",
            "TEST a w 2 2",
            "COVERAGE w",
            "GAPS w",
            "UNDO",
            "COVERAGE w",
            "DROP b",
            "GAPS w",
            "RANK 1",
        ],
    )
    emit(
        "18_cf_alternating",
        "control_flow",
        "Alternating add/drop/undo branches keep the union consistent",
        [
            "FILE p 100",
            "TEST t1 p 1 20",
            "TEST t2 p 51 70",
            "DROP t1",
            "UNDO",
            "DROP t2",
            "UNDO",
            "TEST t3 p 21 50",
            "COVERAGE p",
            "DROP t1",
            "COVERAGE p",
            "TEST t1 p 100 100",
            "COVERAGE p",
            "GAPS p",
            "RANK 1",
        ],
    )


def gen_errors():
    emit(
        "19_err_syntax_args",
        "error_handling",
        "Malformed verbs, argument counts, ids and numeric tokens with recovery",
        [
            "file core 10",
            "FILE core",
            "FILE core 10 20",
            "FILE a-b 10",
            "FILE toolongidentifier_that_exceeds_limit 10",
            "FILE ok 25",
            "TEST t1 ok 1",
            "TEST t2 ok 1 2 3",
            "TEST t3 ok 1x 5",
            "TEST t4 ok 1.5 5",
            "TEST t5 ok + 5",
            "COVERAGE ok",
            "GAPS ok",
            "TEST t6 ok 1 25",
            "COVERAGE ok",
        ],
    )
    emit(
        "20_err_domain_recovery",
        "error_handling",
        "Unknown ids, bad ranges and duplicates each followed by valid recovery",
        [
            "COVERAGE ghost",
            "GAPS ghost",
            "DROP ghost",
            "FILE svc 80",
            "TEST t1 ghost 1 10",
            "TEST t2 svc 70 90",
            "TEST t3 svc 0 5",
            "TEST t4 svc 5 0",
            "TEST t5 svc 1 10",
            "TEST t5 svc 11 20",
            "COVERAGE svc",
            "FILE svc 40",
            "RANK 5",
            "UNDO",
            "COVERAGE svc",
        ],
    )
    emit(
        "21_err_busy_and_reuse",
        "error_handling",
        "Undo refusals for in-use files and reused test ids, then clean recovery",
        [
            "FILE b 40",
            "TEST t2 b 2 5",
            "DROP t2",
            "UNDO",
            "UNDO",
            "COVERAGE b",
            "TEST t2 b 6 9",
            "COVERAGE b",
            "UNDO",
            "UNDO",
            "COVERAGE b",
            "UNDO",
            "UNDO",
            "RANK 2",
        ],
    )


def gen_stress(rng):
    files = []
    lines = []
    for i in range(8):
        fid = "svc%02d" % i
        total = 80 + i * 37
        files.append((fid, total))
        lines.append("FILE %s %d" % (fid, total))
    live = []
    created = 0
    for step in range(560):
        pick = rng.random()
        if pick < 0.42 or not live:
            fid, total = files[rng.randrange(len(files))]
            created += 1
            tid = "t%05d" % (1000 + created)
            lo = rng.randint(1, total)
            hi = rng.randint(lo, total)
            lines.append("TEST %s %s %d %d" % (tid, fid, lo, hi))
            live.append(tid)
        elif pick < 0.60:
            tid = live.pop(rng.randrange(len(live)))
            lines.append("DROP %s" % tid)
        elif pick < 0.68:
            lines.append("UNDO")
        elif pick < 0.80:
            fid, _ = files[rng.randrange(len(files))]
            lines.append("COVERAGE %s" % fid)
        elif pick < 0.88:
            fid, _ = files[rng.randrange(len(files))]
            lines.append("GAPS %s" % fid)
        else:
            lines.append("RANK %d" % rng.choice([0, 2, 5, 12]))
    lines.append("RANK 8")
    lines.append("QUIT")
    emit("22_stress_scale", "stress", "600+ deterministic commands over eight files", lines)

    churn = []
    pool = ["k00", "k01", "k02", "k03"]
    for fid in pool:
        churn.append("FILE %s 200" % fid)
    known = []
    counter = 0
    junk = [
        "FILE k00 200",
        "TEST bad",
        "DROP",
        "RANK -1",
        "RANK x",
        "COVERAGE",
        "GAPS k99",
        "UNDO trail",
        "NOPE k00",
        "TEST tn k00 0 4",
        "TEST tp k01 9 3",
    ]
    for step in range(690):
        pick = rng.random()
        if pick < 0.32:
            counter += 1
            tid = "c%04d" % counter
            fid = pool[rng.randrange(len(pool))]
            lo = rng.randint(1, 200)
            hi = rng.randint(lo, 200)
            churn.append("TEST %s %s %d %d" % (tid, fid, lo, hi))
            known.append(tid)
        elif pick < 0.46 and known:
            tid = known.pop(rng.randrange(len(known)))
            churn.append("DROP %s" % tid)
        elif pick < 0.56:
            churn.append(junk[rng.randrange(len(junk))])
        elif pick < 0.70:
            churn.append("UNDO")
        elif pick < 0.80:
            churn.append("COVERAGE %s" % pool[rng.randrange(len(pool))])
        elif pick < 0.88:
            churn.append("GAPS %s" % pool[rng.randrange(len(pool))])
        else:
            churn.append("RANK %d" % rng.choice([1, 4, 9]))
    churn.append("RANK 4")
    churn.append("QUIT")
    emit("23_stress_adversarial_churn", "stress", "Interleaved churn, junk rows and undo storms", churn)


def main():
    os.makedirs(CASES, exist_ok=True)
    gen_smoke()
    gen_functional()
    gen_boundary()
    gen_control_flow()
    gen_errors()
    gen_stress(random.Random(SEED))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p219_unit_test_coverage_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=1)
        handle.write("\n")
    print("generated %d cases" % len(CASES_LIST))


if __name__ == "__main__":
    main()
