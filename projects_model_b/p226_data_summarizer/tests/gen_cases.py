"""Deterministic case generator for the Data Summarizer conformance suite."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)
MANIFEST = []


def emit(case_id, tag, description, lines, timeout=2000):
    """Write one input case and append its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    rel_in = "cases/%s.in" % case_id
    (CASES / (case_id + ".in")).write_text("\n".join(lines) + "\n", encoding="utf-8")
    MANIFEST.append({
        "id": case_id, "tag": tag, "in_file": rel_in,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0, "timeout_ms": timeout,
        "description": description,
    })


def adds(records):
    """Render ADD commands from (id, group, value, tag) tuples."""
    return ["ADD %d %s %d %s" % row for row in records]


emit("01_smoke_basic", "smoke", "basic add, summary, filter, leaderboard",
     adds([(1, "alpha", 10, "red"), (2, "beta", 20, "blue"),
           (3, "alpha", 30, "red")]) +
     ["SUMMARY", "FILTER sort=value", "LEADERBOARD k=2", "EXIT"])

emit("02_smoke_workflow", "smoke", "mutation workflow and two-step rollback",
     adds([(1, "north", 10, "red"), (2, "south", 40, "blue"),
           (3, "north", 30, "green")]) +
     ["UPDATE 2 south 55 amber", "REMOVE 3", "FILTER group=north",
      "SUMMARY", "ROLLBACK 2", "SUMMARY", "EXIT"])

emit("03_func_add_update_remove", "functional", "all CRUD branches and reinsertion",
     adds([(1, "north", 10, "red"), (2, "south", 20, "blue")]) +
     ["UPDATE 2 south 25 green", "REMOVE 1", "FILTER sort=id", "SUMMARY",
      "ADD 1 north 11 amber", "LEADERBOARD k=2", "EXIT"])

emit("04_func_filter_ranges", "functional", "combined predicates and inclusive ranges",
     adds([(1, "g1", 5, "t1"), (2, "g1", 10, "t2"), (3, "g2", 15, "t1"),
           (4, "g2", 20, "t2"), (5, "g1", 25, "t1")]) +
     ["FILTER min=10 max=20", "FILTER group=g1 min=15",
      "FILTER tag=t2 sort=value", "FILTER min=90", "SUMMARY group=g1", "EXIT"])

emit("05_func_sort_ties", "functional", "ascending sorts with id tie-breaks",
     adds([(5, "b", 7, "x"), (1, "a", 7, "y"), (3, "b", 7, "x"),
           (2, "a", 7, "y")]) +
     ["FILTER sort=value", "FILTER sort=group limit=3",
      "FILTER sort=tag limit=2", "FILTER sort=id", "EXIT"])

emit("06_func_summary_stats", "functional", "overall and grouped integer statistics",
     adds([(1, "g1", 2, "red"), (2, "g1", 4, "blue"), (3, "g1", 4, "red"),
           (4, "g1", 7, "blue"), (5, "g2", 10, "red"), (6, "g2", 12, "amber"),
           (7, "g2", 13, "red"), (8, "g2", 21, "amber")]) +
     ["SUMMARY", "SUMMARY group=g2", "SUMMARY tag=red", "EXIT"])

emit("07_func_median_modes", "functional", "even medians, odd medians, and mode ties",
     adds([(1, "m", 1, "a"), (2, "m", 2, "b"), (3, "m", 9, "a"),
           (4, "m", 10, "b"), (5, "n", 5, "a"), (6, "n", 5, "b"),
           (7, "n", 1, "c")]) +
     ["SUMMARY", "REMOVE 5", "SUMMARY group=n", "EXIT"])

emit("08_func_rollback_chain", "functional", "multi-step rollback and history exhaustion",
     adds([(1, "r", 3, "a"), (2, "r", 6, "b"), (3, "r", 9, "a")]) +
     ["UPDATE 1 r 30 a", "UPDATE 2 r 60 b", "REMOVE 3",
      "ROLLBACK 3", "FILTER", "ROLLBACK 10", "SUMMARY", "ROLLBACK", "EXIT"])

emit("09_func_leaderboard", "functional", "mean ranking, minimum counts, and name ties",
     adds([(1, "a", 10, "x"), (2, "a", 20, "x"), (3, "b", 30, "y"),
           (4, "b", 10, "y"), (5, "c", 40, "z"), (6, "d", 5, "x")]) +
     ["LEADERBOARD", "LEADERBOARD k=2", "LEADERBOARD min_count=2",
      "LEADERBOARD k=1 min_count=2", "EXIT"])

emit("10_func_tag_distribution", "functional", "tag basis-point shares under filters",
     adds([(1, "g", 4, "red"), (2, "g", 5, "red"), (3, "g", 6, "blue"),
           (4, "g", 7, "green"), (5, "g", 8, "red"), (6, "g", 9, "blue")]) +
     ["SUMMARY", "SUMMARY tag=red", "FILTER tag=blue sort=value",
      "LEADERBOARD k=3", "EXIT"])

emit("11_func_cross_state", "functional", "interleaved mutations, queries, and rollback",
     adds([(1, "x", 10, "a"), (2, "x", 20, "b"), (3, "y", 30, "a")]) +
     ["UPDATE 1 x 12 a", "REMOVE 2", "FILTER", "ROLLBACK 2",
      "UPDATE 3 y 33 c", "ADD 4 z 40 a", "SUMMARY",
      "LEADERBOARD k=3", "FILTER group=x", "EXIT"])

emit("12_func_rollback_update", "functional", "repeated updates restored one at a time",
     ["ADD 1 g 1 a", "UPDATE 1 g 2 b", "UPDATE 1 g 3 c",
      "UPDATE 1 g 4 d", "ROLLBACK 2", "SUMMARY", "ROLLBACK 1",
      "FILTER", "ROLLBACK 1", "EXIT"])

emit("13_edge_empty", "boundary", "empty-state queries and failed mutations",
     ["SUMMARY", "FILTER", "LEADERBOARD", "ROLLBACK", "REMOVE 1",
      "UPDATE 1 g 1 t", "ADD 1 g 1 t", "SUMMARY", "EXIT"])

emit("14_edge_thresholds", "boundary", "inclusive threshold and option-bound sweeps",
     adds([(1, "g", 0, "t"), (2, "g", 1, "t"), (3, "g", 999999, "t"),
           (4, "g", 1000000, "t")]) +
     ["FILTER min=0 max=0", "FILTER min=1 max=999999",
      "FILTER min=1000000 max=1000000", "FILTER min=2 max=1",
      "FILTER limit=0", "LEADERBOARD k=100", "EXIT"])

emit("15_edge_zero_neg_extremes", "boundary", "zero, maximum, and rejected extremes",
     ["ADD 1 g 0 t", "ADD 2 g 1000000 t", "ADD 3 g 1000001 t",
      "ADD -1 g 4 t", "ADD 4 g -5 t", "ADD 5 g 5 t",
      "SUMMARY", "FILTER max=0", "LEADERBOARD min_count=100", "EXIT"])

emit("16_edge_single_and_ties", "boundary", "single record, even-pair median, mode ties",
     ["ADD 1000000 z 7 q", "SUMMARY", "FILTER sort=value", "LEADERBOARD k=1",
      "ADD 1 a 7 q", "ADD 2 a 7 q", "SUMMARY tag=q",
      "LEADERBOARD min_count=3", "EXIT"])

emit("17_cf_early_exits", "control_flow", "QUIT stops the loop and later work is ignored",
     adds([(1, "g", 8, "a"), (2, "g", 12, "b")]) +
     ["SUMMARY", "QUIT", "ADD 99 g 99 a", "FILTER", "EXIT"])

emit("18_cf_loop_continue_break", "control_flow", "empty scans, zero limits, and guarded branches",
     adds([(1, "a", 5, "x"), (2, "a", 15, "y"), (3, "b", 25, "x")]) +
     ["FILTER group=missing", "FILTER min=20 max=10", "FILTER limit=0",
      "SUMMARY group=missing", "LEADERBOARD min_count=99",
      "FILTER group=a min=5 max=15 sort=value limit=1",
      "SUMMARY tag=x", "EXIT"])

emit("19_err_syntax_args", "error_handling", "bad syntax and arguments followed by recovery",
     ["BOGUS", "ADD 1 g 2", "ADD 1 g 2 t extra", "ADD zero g 2 t",
      "ADD 1 bad-group 2 t", "ADD 2 g -2 t", "ADD 3 g 2 t",
      "ADD 3 g 2 t", "UPDATE 4 g 2 t", "REMOVE 4",
      "ROLLBACK 0", "FILTER group", "FILTER min=2 max=1",
      "FILTER sort=unknown", "LEADERBOARD k=0",
      "ADD 4 h 8 u", "SUMMARY", "EXIT"])

emit("20_err_domain_recovery", "error_handling", "domain errors followed by valid state queries",
     ["ADD 1 g 10 a", "ADD 1 g 10 a", "UPDATE 2 g 10 a",
      "REMOVE 2", "ADD 2 g 20 b", "UPDATE 2 g 30 c",
      "FILTER group=g tag=a", "FILTER group=x tag=missing",
      "SUMMARY group=g", "LEADERBOARD k=0",
      "ROLLBACK 101", "ROLLBACK 1", "SUMMARY",
      "ADD 7 ok 77 pass", "FILTER sort=tag", "EXIT"])

stress = []
for oid in range(1, 121):
    stress.append("ADD %d %s %d %s" % (
        oid, "g%d" % (oid % 7), RNG.randrange(0, 1000001), "t%d" % (oid % 5)))
for _ in range(120):
    oid = RNG.randrange(1, 121)
    stress.append("UPDATE %d %s %d %s" % (
        oid, "g%d" % RNG.randrange(0, 7), RNG.randrange(0, 1000001),
        "t%d" % RNG.randrange(0, 5)))
for oid in range(1, 51):
    stress.append("REMOVE %d" % oid)
for _ in range(100):
    stress.append("FILTER group=g%d min=%d limit=%d" % (
        RNG.randrange(0, 7), RNG.randrange(0, 500000), RNG.randrange(0, 10)))
for _ in range(100):
    stress.append("SUMMARY group=g%d" % RNG.randrange(0, 7))
for _ in range(100):
    stress.append("LEADERBOARD k=%d min_count=%d" % (
        RNG.randrange(1, 8), RNG.randrange(1, 4)))
for _ in range(10):
    stress.append("ROLLBACK %d" % RNG.randrange(1, 6))
stress.append("EXIT")
emit("21_stress_scale", "stress", "601-command mixed scale workload", stress, 4000)

churn = []
next_id = 1
live = []
for _ in range(10):
    churn.append("ADD %d %s %d %s" % (
        next_id, "g%d" % RNG.randrange(5), RNG.randrange(1000001),
        "t%d" % RNG.randrange(4)))
    live.append(next_id)
    next_id += 1
for _ in range(36):
    for _ in range(5):
        churn.append("ADD %d %s %d %s" % (
            next_id, "g%d" % RNG.randrange(5), RNG.randrange(1000001),
            "t%d" % RNG.randrange(4)))
        live.append(next_id)
        next_id += 1
    for _ in range(3):
        if live:
            oid = RNG.choice(live)
            churn.append("UPDATE %d %s %d %s" % (
                oid, "g%d" % RNG.randrange(5), RNG.randrange(1000001),
                "t%d" % RNG.randrange(4)))
    for _ in range(2):
        if live:
            oid = RNG.choice(live)
            churn.append("REMOVE %d" % oid)
            live.remove(oid)
    for _ in range(2):
        churn.append("ROLLBACK %d" % RNG.randrange(1, 4))
    for _ in range(2):
        churn.append("FILTER group=g%d sort=value limit=3" % RNG.randrange(5))
    churn.append("SUMMARY")
    churn.append("LEADERBOARD k=3")
churn.append("EXIT")
emit("22_stress_adversarial_churn", "stress", "586-command churn with rollback cycles", churn, 4000)

manifest = {
    "schema_version": "2.0", "task_id": "p226_data_summarizer",
    "default_timeout_ms": 2000, "float_tol": None, "cases": MANIFEST,
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
assert len(MANIFEST) == 22
assert 500 <= len(stress) <= 800 and 500 <= len(churn) <= 800
print("generated %d cases: scale=%d churn=%d" % (len(MANIFEST), len(stress), len(churn)))
