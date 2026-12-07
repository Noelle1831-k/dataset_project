#!/usr/bin/env python3
"""Generate the fixed Model-B test corpus and manifest."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
CATS = ["politics", "sports", "entertainment", "technology", "health", "business"]
CASES.mkdir(parents=True, exist_ok=True)


def add(case_id, tag, lines, description):
    """Write one input file and append its manifest entry."""
    text = "\n".join(lines).strip("\n") + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    entries.append({
        "id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0, "timeout_ms": 2000, "description": description,
    })


def track(ident, topic, cat, sentiment, reach, engagement):
    """Build one canonical TRACK line."""
    return (f"TRACK id={ident} topic={topic} category={cat} sentiment={sentiment}"
            f" reach={reach} engagement={engagement}")


def scale_case():
    """500+ deterministic scale commands across all query families."""
    rng = random.Random(7777)
    lines = []
    for i in range(200):
        lines.append(track(f"s{i:03d}", f"topic{i}", CATS[i % len(CATS)],
                           rng.randint(-100, 100), rng.randint(0, 1000000),
                           rng.randint(0, 1000000)))
    for _ in range(395):
        ident = f"s{rng.randrange(200):03d}"
        choice = rng.randrange(5)
        if choice == 0:
            lines.append(f"UPDATE id={ident} reach={rng.randint(0, 1000000)}")
        elif choice == 1:
            lines.append(f"UPDATE id={ident} sentiment={rng.randint(-100, 100)} engagement={rng.randint(0, 1000000)}")
        elif choice == 2:
            lines.append(f"FILTER category={CATS[rng.randrange(len(CATS))]} sort={rng.choice(['score', 'reach', 'sentiment', 'id'])} order={rng.choice(['asc', 'desc'])} limit={rng.randint(1, 25)}")
        elif choice == 3:
            lines.append(f"LEADERBOARD k={rng.randint(1, 10)}")
        else:
            lines.append(f"ROLLBACK steps={rng.randint(1, 3)}")
    lines.extend(["REPORT", "EXIT"])
    add("19_stress_scale", "stress", lines, "597 deterministic commands: 200 tracks plus 397 mixed operations.")


def churn_case():
    """Interleaved create/update/remove/rollback/query churn."""
    rng = random.Random(7777)
    lines = []
    for i in range(500):
        ident = f"c{(i * 7) % 80:02d}"
        slot = i % 10
        if slot < 3:
            lines.append(track(ident, f"story{i}", rng.choice(CATS),
                               rng.randint(-100, 100), rng.randint(0, 1000000),
                               rng.randint(0, 1000000)))
        elif slot < 5:
            lines.append(f"UPDATE id={ident} reach={rng.randint(0, 1000000)} sentiment={rng.randint(-100, 100)}")
        elif slot == 5:
            lines.append(f"REMOVE id={ident}")
        elif slot == 6:
            lines.append(f"ROLLBACK steps={rng.randint(1, 4)}")
        elif slot == 7:
            lines.append(f"FILTER category={rng.choice(CATS)} min_score={rng.randint(0, 900000)} limit={rng.randint(1, 8)}")
        elif slot == 8:
            lines.append(f"LEADERBOARD k={rng.randint(1, 6)}")
        else:
            lines.append("REPORT")
    lines.append("EXIT")
    add("20_stress_adversarial_churn", "stress", lines, "500-cycle churn with mutations, replay and queries.")


entries = []

add("01_smoke_basic", "smoke", [
    track("n1", "budget", "politics", 20, 500, 100),
    track("n2", "playoffs", "sports", 60, 800, 300),
    track("n3", "chip", "technology", -15, 650, 220),
    "FILTER category=sports",
    "LEADERBOARD k=2",
    "REPORT", "EXIT",
], "Three tracks plus filter, leaderboard and report.")

add("02_smoke_workflow", "smoke", [
    track("w1", "storm", "health", 30, 300, 50),
    "UPDATE id=w1 reach=900 sentiment=-10",
    "FILTER id=w1",
    "LEADERBOARD k=3",
    "ROLLBACK steps=1",
    "FILTER id=w1",
    "REPORT", "QUIT",
], "Update, query, undo and report workflow.")

add("03_func_track_inspect", "functional", [
    track("a1", "election", "politics", 10, 700, 90),
    track("a2", "final", "sports", -20, 900, 450),
    track("a3", "launch", "technology", 80, 400, 600),
    "FILTER id=a2",
    "REPORT", "EXIT",
], "Track several categories and inspect one id.")

add("04_func_update_fields", "functional", [
    track("u1", "rally", "politics", 0, 100, 10),
    "UPDATE id=u1 topic=march category=sports sentiment=-100 reach=1000000 engagement=500000",
    "FILTER id=u1",
    "ROLLBACK steps=1",
    "FILTER id=u1", "EXIT",
], "Update every mutable field and restore through rollback.")

add("05_func_remove_restore", "functional", [
    track("d1", "market", "business", 5, 120, 30),
    track("d2", "virus", "health", -50, 800, 100),
    "REMOVE id=d1",
    "FILTER sort=id order=asc",
    "ROLLBACK steps=1",
    "FILTER sort=id order=asc",
    "REPORT", "EXIT",
], "Remove is reversible with a complete snapshot.")

add("06_func_rollback_chain", "functional", [
    track("r1", "protest", "politics", 0, 50, 10),
    "UPDATE id=r1 reach=500 sentiment=40",
    "REMOVE id=r1",
    track("r2", "trade", "business", 14, 90, 20),
    "ROLLBACK steps=3",
    "FILTER sort=id",
    "REPORT", "EXIT",
], "Three-step inverse replay removes newer work and restores older state.")

add("07_func_sort_ties", "functional", [
    track("c", "same3", "sports", 10, 400, 40),
    track("a", "same1", "sports", 10, 400, 40),
    track("b", "same2", "sports", 10, 400, 40),
    "FILTER sort=score order=desc limit=10",
    "FILTER sort=score order=asc limit=10",
    "FILTER sort=sentiment order=desc",
    "LEADERBOARD k=3",
    "REPORT", "EXIT",
], "Equal primary values always break ties by ascending id.")

add("08_func_leaderboard", "functional", [
    track("p1", "senate", "politics", 60, 300, 70),
    track("s1", "tennis", "sports", 20, 950, 500),
    track("s2", "formula", "sports", -10, 600, 100),
    track("t1", "model", "technology", 90, 800, 900),
    "LEADERBOARD category=sports k=1",
    "LEADERBOARD k=2",
    "FILTER sort=reach order=asc limit=2", "EXIT",
], "Category-scoped and global leaderboards plus ascending reach.")

add("09_func_filter_thresholds", "functional", [
    track("f1", "low", "health", 0, 0, 0),
    track("f2", "mid", "health", 0, 500000, 0),
    track("f3", "high", "health", 0, 1000000, 0),
    "FILTER min_reach=500000 max_reach=1000000",
    "FILTER min_score=355000 max_score=705000 limit=1",
    "FILTER sentiment=0 min_score=705000",
    "FILTER max_reach=0", "EXIT",
], "Inclusive min/max thresholds and limit ordering.")

add("10_func_cross_state", "functional", [
    track("x1", "water", "health", 12, 100, 20),
    track("x2", "team", "sports", -30, 600, 80),
    "UPDATE id=x1 reach=900 engagement=300",
    "ROLLBACK steps=1",
    "FILTER id=x1",
    "UPDATE id=x2 category=entertainment",
    "REMOVE id=x1",
    "ROLLBACK steps=2",
    "FILTER sort=id",
    "REPORT", "EXIT",
], "Cross-command state, partial undo and category movement.")

add("11_edge_empty", "boundary", [
    "", "   ",
    "FILTER",
    "REPORT",
    "LEADERBOARD",
    "ROLLBACK steps=1",
    "FILTER category=business",
    "REPORT", "EXIT", "",
], "Empty registry queries and empty-journal rollback.")

add("12_edge_thresholds", "boundary", [
    track("lo", "floor", "health", -100, 0, 0),
    track("mid", "zero", "health", 0, 0, 0),
    track("hi", "ceiling", "health", 100, 1000000, 1000000),
    "FILTER max_score=0",
    "FILTER min_score=5000 max_score=5000",
    "FILTER sentiment=-100",
    "FILTER min_reach=1000000 max_reach=1000000",
    "REPORT", "EXIT",
], "Exact score/reach/sentiment boundary sweeps.")

add("13_edge_zero_neg_extremes", "boundary", [
    track("z1", "none", "business", -100, 0, 0),
    track("z2", "everything", "business", 100, 1000000, 1000000),
    "FILTER max_score=0",
    "FILTER min_score=1010000",
    "LEADERBOARD k=1",
    "REPORT", "EXIT",
], "Zero floor and maximum score extremes.")

add("14_edge_single_and_ties", "boundary", [
    track("one", "solo", "technology", 0, 100, 0),
    track("t1", "tie1", "technology", 25, 400, 400),
    track("t2", "tie2", "technology", 25, 400, 400),
    track("t3", "tie3", "technology", 25, 400, 400),
    "FILTER sort=id order=desc limit=2",
    "LEADERBOARD k=2",
    "REPORT", "EXIT",
], "Single-record metrics and a three-way tie.")

add("15_cf_early_exits", "control_flow", [
    track("e1", "exitstory", "politics", 1, 10, 2),
    "REPORT",
    "EXIT",
    "TRACK id=bad topic=never category=sports sentiment=0 reach=0 engagement=0",
    "FILTER", "REPORT",
], "EXIT must short-circuit all remaining input.")

add("16_cf_loop_continue_break", "control_flow", [
    "", "  ",
    track("l1", "loop", "sports", 5, 50, 5),
    "filter category=sports",
    "TRACK id=broken",
    "",
    "ROLLBACK steps=1",
    "FILTER id=missing",
    "LEADERBOARD k=2",
    "   ",
    "report",
    "EXIT", "FILTER",
], "Blank-line continuation, mixed guards and a late break.")

add("17_err_syntax_args", "error_handling", [
    "TRACK id",
    "TRACK id=a id=b topic=x category=sports sentiment=0 reach=1 engagement=1",
    "TRACK id=a topic=x category=sports sentiment=0 reach=1 engagement=1 extra=1",
    "TRACK id=a topic=x category=sports sentiment=0 reach=1",
    "WIBBLE x=1",
    "UPDATE id=a reach",
    "UPDATE",
    "FILTER",
    "REPORT extra=1",
    "TRACK id= topic=x category=sports sentiment=0 reach=1 engagement=1", "EXIT",
], "Syntax, duplicate and missing/unknown argument rejection.")

add("18_err_domain_recovery", "error_handling", [
    track("n1", "valid", "health", 0, 100, 20),
    track("n1", "again", "health", 0, 0, 0),
    track("n2", "weather", "health", 0, 1, 1),
    "TRACK id=bad! topic=x category=sports sentiment=0 reach=1 engagement=1",
    "TRACK id=n3 topic=x category=sports sentiment=-101 reach=1 engagement=1",
    "TRACK id=n3 topic=x category=sports sentiment=0 reach=1000001 engagement=1",
    "UPDATE id=ghost reach=2",
    "UPDATE id=n1",
    "UPDATE id=n1 sentiment=200",
    "UPDATE id=n1 reach=777",
    "REMOVE id=ghost",
    "REMOVE id=n1",
    "ROLLBACK steps=2",
    "FILTER id=n1",
    "ROLLBACK steps=99",
    track("n9", "recovered", "business", 9, 900, 90),
    "REPORT", "EXIT",
], "Domain errors followed by successful recovery and replay.")

scale_case()
churn_case()

manifest = {
    "schema_version": "2.0", "task_id": "p492_trend_analysis",
    "default_timeout_ms": 2000, "float_tol": None, "cases": entries,
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(entries), "cases")
