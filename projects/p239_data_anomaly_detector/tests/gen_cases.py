"""Deterministic generator for the Data Anomaly Detector semantic suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK_ID = "p239_data_anomaly_detector"

MANIFEST_CASES = []


def emit(case_id, tag, lines, description):
    """Write one input file and register its manifest entry."""
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    MANIFEST_CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_basic():
    lines = ["ADD s1 10", "ADD s2 25", "ADD s3 25", "LIST", "STATS",
             "ANOM 1000 5", "QUIT"]
    emit("01_smoke_basic", "smoke", lines, "Add three records, list, stats and anomaly scan")


def smoke_workflow():
    lines = ["ADD w1 4", "ADD w2 8", "SET w1 40", "DEL w2", "STATS",
             "UNDO", "UNDO", "LIST", "QUIT"]
    emit("02_smoke_workflow", "smoke", lines, "Full mutation workflow with two undo steps")


def func_add_set_del():
    lines = ["ADD a 1", "ADD b 2", "ADD c 3", "SET b 20", "SET c 3",
             "DEL a", "DEL a", "ADD a 7", "LIST", "STATS"]
    emit("03_func_add_set_del", "functional", lines,
         "Create, overwrite, delete and re-add records")


def func_range_list():
    lines = ["ADD r1 -10", "ADD r2 0", "ADD r3 5", "ADD r4 10", "ADD r5 15",
             "LIST -10 10", "LIST 5 5", "LIST 11 14", "LIST", "LIST -100000 100000"]
    emit("04_func_range_list", "functional", lines,
         "Inclusive range scans including empty windows and full scan")


def func_batch_atomic():
    lines = ["ADD b1 1", "BATCH 3 b1 9 b2 8 b3 7", "STATS", "BATCH 2 b3 70 b4 60",
             "UNDO", "UNDO", "LIST", "BATCH 3 b1 1 b2 2 b3 3", "UNDO", "LIST"]
    emit("05_func_batch_atomic", "functional", lines,
         "Batch upserts and single-frame rollback of whole batches")


def func_undo_replay():
    lines = ["ADD u1 100", "ADD u2 -50", "SET u2 250", "DEL u1",
             "BATCH 2 u1 -7 u3 42", "STATS", "UNDO", "UNDO", "UNDO",
             "UNDO", "UNDO", "LIST", "STATS"]
    emit("06_func_undo_replay", "functional", lines,
         "Undo unwinds add, set, delete and mixed batch frames in reverse")


def func_anom_rank():
    lines = ["ADD n1 10", "ADD n2 10", "ADD n3 10", "ADD n4 10",
             "ADD n5 10", "ADD n6 200", "ADD n7 -180", "ADD n8 500",
             "STATS", "ANOM 1 10", "ANOM 1000 2", "ANOM 50000 5"]
    emit("07_func_anom_rank", "functional", lines,
         "MAD scoring on a tight cluster with three strong outliers")


def func_stats_math():
    lines = ["ADD m1 -9", "ADD m2 4", "ADD m3 7", "ADD m4 12", "ADD m5 30",
             "ADD m6 31", "STATS", "DEL m6", "STATS", "ANOM 800 6"]
    emit("08_func_stats_math", "functional", lines,
         "Even-count median, MAD, p10/p90 and mid-range anomaly bands")


def func_tiebreak():
    lines = ["ADD t4 5", "ADD t3 5", "ADD t2 5", "ADD t1 5", "ADD t0 5",
             "ADD big 100000", "LIST", "ANOM 1000 3", "ANOM 1000 10",
             "STATS"]
    emit("09_func_tiebreak", "functional", lines,
         "Identical values rank by ascending id in list and anomaly output")


def func_cross_command():
    lines = ["ADD x1 3", "ADD x2 9", "BATCH 2 x3 11 x4 15", "SET x1 60",
             "LIST 9 60", "STATS", "ANOM 400 3", "UNDO", "STATS",
             "DEL x2", "LIST", "ANOM 1 100", "UNDO", "STATS"]
    emit("10_func_cross_command", "functional", lines,
         "Mutations, stats and anomaly scans observe shared evolving state")


def edge_empty():
    emit("11_edge_empty", "boundary", ["", "   ", "\t", ""],
         "Whitespace-only input produces no output and exits cleanly")


def edge_thresholds():
    lines = ["ADD h1 0", "ADD h2 0", "ADD h3 0", "ADD h4 1000",
             "ANOM 1000 5", "ANOM 1001 5", "ANOM 999 5",
             "LIST 0 0", "LIST 1 999", "LIST -1 0", "ANOM 1 1", "ANOM 10000 1"]
    emit("12_edge_thresholds", "boundary", lines,
         "Exact score == alpha boundary, inclusive list bounds and k clamp")


def edge_zero_neg_extremes():
    lines = ["ADD z1 -100000", "ADD z2 100000", "ADD z3 0", "ADD z4 -1",
             "ADD z5 1", "STATS", "ANOM 1 10", "LIST -100000 -1",
             "LIST 0 100000", "SET z3 -100000", "STATS", "ADD z6 -100001",
             "ADD z7 100001", "SET z3 100000", "STATS"]
    emit("13_edge_zero_neg_extremes", "boundary", lines,
         "Signed extremes, zero midpoint and out-of-domain value rejection")


def edge_single_and_ties():
    lines = ["STATS", "ANOM 1 3", "ADD only 77", "STATS", "ANOM 1 3",
             "SET only 77", "UNDO", "ADD only 5", "ADD only2 5", "ADD only2 5",
             "LIST", "ANOM 1000 5"]
    emit("14_edge_single_and_ties", "boundary", lines,
         "Empty stats, single-record MAD zero divisor and repeated ids")


def cf_early_exits():
    lines = ["ADD q1 1", "ADD q2 2", "BOGUS", "ADD q1 9", "SET missing 4",
             "STATS", "QUIT", "ADD q3 3", "STATS", "EOF", "ADD q4 4"]
    emit("15_cf_early_exits", "control_flow", lines,
         "QUIT and EOF stop the loop immediately; guard errors do not exit")


def cf_loop_continue_break():
    lines = ["BATCH 1 loop1 5", "BATCH 0", "BATCH 2 l1 1 l2 2", "BATCH 3 l1 1 l2 2",
             "LIST", "ADD l3 3"]
    for i in range(40):
        lines.append("ADD g%02d %d" % (i, (i * 7) % 23 - 11))
    for i in range(0, 40, 3):
        lines.append("ANOM %d 4" % (100 + i * 37))
    lines.append("STATS")
    lines.append("LIST -11 0")
    emit("16_cf_loop_continue_break", "control_flow", lines,
         "Malformed batches short-circuit; long scans and repeated anomaly sweeps")


def err_syntax_args():
    lines = ["ADD", "ADD onlyid", "ADD too many args", "ADD bad$id 5",
             "ADD ok1 5", "STATS extra", "LIST 1", "LIST a 3", "UNDO now",
             "BATCH", "BATCH x", "BATCH 2 a 1", "ANOM", "ANOM 10",
             "ANOM 10 2 3", "QUIT", "STATS"]
    emit("17_err_syntax_args", "error_handling", lines,
         "Token-count, identifier-shape and argument syntax diagnostics")


def err_domain_recovery():
    lines = ["ADD d1 100001", "ADD d2 -100001", "ADD d3 abc", "ADD d4 5",
             "SET d4 3.5", "SET ghost 1", "DEL ghost", "ADD d4 6",
             "ANOM 0 3", "ANOM 10001 3", "ANOM 500 0", "ANOM 500 101",
             "LIST 10 5", "LIST -100001 0", "STATS", "ANOM 500 5", "UNDO",
             "UNDO", "LIST", "STATS"]
    emit("18_err_domain_recovery", "error_handling", lines,
         "Domain/type errors each followed by valid recovery commands")


def stress_scale():
    rng = random.Random(2026)
    lines = []
    live = []
    for i in range(200):
        ident = "s%03d" % i
        value = rng.randint(-900, 900)
        lines.append("ADD %s %d" % (ident, value))
        live.append(ident)
    for _ in range(120):
        ident = rng.choice(live)
        lines.append("SET %s %d" % (ident, rng.randint(-1000, 1000)))
    for _ in range(80):
        lines.append("LIST %d %d" % (rng.randint(-1000, 0), rng.randint(0, 1000)))
    for _ in range(70):
        lines.append("STATS")
    for _ in range(70):
        lines.append("ANOM %d %d" % (rng.randint(1, 4000), rng.randint(1, 30)))
    for _ in range(60):
        lines.append("UNDO")
    for _ in range(30):
        ident = rng.choice(live)
        lines.append("DEL %s" % ident)
    for _ in range(20):
        size = rng.randint(1, 3)
        parts = ["BATCH", str(size)]
        for _ in range(size):
            parts.append("s%03d" % rng.randint(0, 230))
            parts.append(str(rng.randint(-500, 500)))
        lines.append(" ".join(parts))
    lines.append("STATS")
    lines.append("LIST")
    emit("19_stress_scale", "stress", lines,
         "Six hundred plus deterministic commands across every command family")


def stress_churn():
    rng = random.Random(2026)
    lines = []
    for i in range(150):
        lines.append("ADD c%03d %d" % (i, rng.randint(-200, 200)))
    noise = ["ADD c007 5", "SET nope 1", "DEL c004", "UNDO",
             "BATCH 2 c001 4 c002 5", "ANOM 250 6", "LIST -50 50",
             "STATS", "BATCH 0", "ADD bad id 9"]
    step = 0
    while step < 350:
        pick = (step * 7 + 3) % len(noise)
        lines.append(noise[pick])
        if step % 9 == 0:
            lines.append("ADD k%03d %d" % (step, rng.randint(-1000, 1000)))
        if step % 13 == 0:
            lines.append("UNDO")
        step += 1
    lines.append("STATS")
    emit("20_stress_adversarial_churn", "stress", lines,
         "Interleaved valid/invalid churn with frequent rollbacks")


def func_anom_k_limit():
    lines = ["ADD k1 0", "ADD k2 0", "ADD k3 0", "ADD k4 0", "ADD k5 0",
             "ADD k6 0", "ADD k7 0", "ADD k8 300", "ADD k9 -300",
             "ANOM 1 1", "ANOM 1 2", "ANOM 1 100", "ANOM 30000 1", "STATS"]
    emit("21_func_anom_k_limit", "functional", lines,
         "Ranking cut-off k and descending score ordering")


def edge_capacity():
    lines = []
    for i in range(500):
        lines.append("ADD cap%03d %d" % (i, i % 7))
    lines.append("STATS")
    lines.append("ADD over1 1")
    lines.append("ADD over2 2")
    lines.append("LIST 0 1")
    lines.append("DEL cap000")
    lines.append("ADD over1 5")
    lines.append("ADD cap000 0")
    lines.append("BATCH 2 bx1 1 bx2 2")
    lines.append("UNDO")
    lines.append("STATS")
    emit("22_edge_capacity", "boundary", lines,
         "Capacity 500 rejection, delete-then-insert recovery and undo")


def main():
    os.makedirs(CASES, exist_ok=True)
    smoke_basic()
    smoke_workflow()
    func_add_set_del()
    func_range_list()
    func_batch_atomic()
    func_undo_replay()
    func_anom_rank()
    func_stats_math()
    func_tiebreak()
    func_cross_command()
    edge_empty()
    edge_thresholds()
    edge_zero_neg_extremes()
    edge_single_and_ties()
    cf_early_exits()
    cf_loop_continue_break()
    err_syntax_args()
    err_domain_recovery()
    stress_scale()
    stress_churn()
    func_anom_k_limit()
    edge_capacity()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST_CASES,
    }
    out_path = os.path.join(HERE, "manifest.json")
    with open(out_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases:", len(MANIFEST_CASES))


if __name__ == "__main__":
    main()
