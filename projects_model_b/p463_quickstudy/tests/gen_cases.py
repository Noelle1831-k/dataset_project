"""Deterministic QuickStudy case generator (seed 7777).

Writes tests/cases/*.in and tests/manifest.json. Expected outputs are recorded
separately by the smoke runner oracle.
"""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)

CATS = ["science", "business", "psychology", "history", "productivity"]
TITLES = ["Atomic_Habits", "Deep_Work", "Sapiens", "Thinking_Fast", "Zero_to_One",
          "The_Lean_Startup", "Grit", "Outliers", "Blink", "Quiet"]

MANIFEST = {"schema_version": "2.0", "task_id": "p463_quickstudy",
            "default_timeout_ms": 2000, "float_tol": None, "cases": []}


def summary_id(index, prefix="b"):
    """Stable identifier for a generated record."""
    return "%s%03d" % (prefix, index)


def add_line(index, prefix="b", category=None, rating=None, minutes=None,
             pages=None, title=None):
    """Render a valid ADD command."""
    sid = summary_id(index, prefix)
    cat = category if category is not None else CATS[index % len(CATS)]
    rate = rating if rating is not None else (index * 137) % 10001
    mins = minutes if minutes is not None else 12 + (index * 7) % 300
    page = pages if pages is not None else 40 + (index * 11) % 4000
    name = title if title is not None else TITLES[index % len(TITLES)]
    return ("ADD id=%s title=%s category=%s pages=%d rating=%d minutes=%d"
            % (sid, name, cat, page, rate, mins))


def emit(case_id, tag, lines, description):
    """Write one .in file and append its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines) + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    MANIFEST["cases"].append({
        "id": case_id, "tag": tag, "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id, "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


def build_static_cases():
    """Explicit smoke, functional, boundary, control-flow and error cases."""
    emit("01_smoke_basic", "smoke", [
        "ADD id=a1 title=Atomic_Habits category=science pages=200 rating=9000 minutes=30",
        "ADD id=b2 title=Deep_Work category=productivity pages=300 rating=8800 minutes=25",
        "FILTER",
        "REPORT",
        "EXIT",
    ], "add two summaries, list them, aggregate the catalog")

    emit("02_smoke_workflow", "smoke", [
        "ADD id=w1 title=Sapiens category=history pages=450 rating=7500 minutes=60",
        "ADD id=w2 title=Quiet category=psychology pages=320 rating=8100 minutes=40",
        "UPDATE id=w1 rating=8600",
        "LEADERBOARD k=2",
        "ROLLBACK",
        "REPORT category=history",
        "EXIT",
    ], "update, rank, roll back and scope a report")

    emit("03_func_catalog_crud", "functional", [
        "ADD id=c1 title=Grit category=psychology pages=280 rating=7200 minutes=35",
        "ADD id=c2 title=Outliers category=business pages=310 rating=8400 minutes=42",
        "ADD id=c3 title=Blink category=science pages=190 rating=6600 minutes=22",
        "FILTER category=business",
        "UPDATE id=c3 pages=220 minutes=26",
        "REMOVE id=c1",
        "FILTER",
        "REMOVE id=c1",
        "EXIT",
    ], "create, read, update, delete including a repeated remove")

    emit("04_func_update_fields", "functional", [
        "ADD id=u1 title=Zero_to_One category=business pages=260 rating=7000 minutes=33",
        "UPDATE id=u1 title=Zero_to_One_Notes category=startup pages=270 rating=7300 minutes=31",
        "FILTER id=u1",
        "UPDATE id=u1 pages=300",
        "FILTER term=Zero",
        "UPDATE id=missing rating=1",
        "UPDATE id=u1 pages=0",
        "EXIT",
    ], "patch every mutable field and reject invalid updates")

    emit("05_func_remove_dup_notfound", "functional", [
        "ADD id=d1 title=Deep_Work category=productivity pages=300 rating=9000 minutes=28",
        "ADD id=d1 title=Deep_Work category=productivity pages=300 rating=9000 minutes=28",
        "REMOVE id=d1",
        "REMOVE id=d1",
        "REPORT",
        "ROLLBACK",
        "FILTER",
        "EXIT",
    ], "duplicate registration, removal, and undo of removal")

    emit("06_func_rollback_chain", "functional", [
        "ADD id=r1 title=Quiet category=psychology pages=320 rating=8100 minutes=40",
        "UPDATE id=r1 rating=8600",
        "UPDATE id=r1 minutes=35",
        "ADD id=r2 title=Blink category=science pages=190 rating=6600 minutes=22",
        "ROllback",
        "rollback",
        "ROLLBACK",
        "FILTER",
        "EXIT",
    ], "three-deep journal unwinds the newest mutation first")

    emit("07_func_filter_term", "functional", [
        "ADD id=f1 title=Atomic_Habits category=science pages=200 rating=9000 minutes=30",
        "ADD id=f2 title=Habit_Stacking category=science pages=240 rating=7100 minutes=33",
        "ADD id=f3 title=Deep_Work category=productivity pages=300 rating=8800 minutes=25",
        "FILTER term=habit",
        "FILTER term=HABIT min_rating=8000",
        "FILTER term=zzz",
        "FILTER category=science max_minutes=32",
        "EXIT",
    ], "case-insensitive title substring filters with extra predicates")

    emit("08_func_filter_ranges_ties", "functional", [
        "ADD id=g1 title=Alpha category=science pages=100 rating=8000 minutes=20",
        "ADD id=g2 title=Beta category=science pages=200 rating=9000 minutes=20",
        "ADD id=g3 title=Gamma category=science pages=300 rating=9000 minutes=20",
        "ADD id=g4 title=Delta category=business pages=400 rating=7000 minutes=50",
        "FILTER min_rating=7000 max_rating=9000 min_minutes=20 max_minutes=50",
        "FILTER min_rating=8000 max_rating=8000",
        "FILTER min_rating=9000 max_rating=10000",
        "FILTER min_rating=8000 max_rating=7000",
        "EXIT",
    ], "inclusive ranges plus rating/minutes/id tie-break ordering")

    emit("09_func_leaderboard_topk", "functional", [
        add_line(0, "t"), add_line(1, "t"), add_line(2, "t"),
        add_line(3, "t"), add_line(4, "t"), add_line(5, "t"),
        "LEADERBOARD k=3",
        "LEADERBOARD k=100",
        "LEADERBOARD k=1 category=science",
        "LEADERBOARD k=0",
        "LEADERBOARD",
        "EXIT",
    ], "top-K truncation, oversized K, category scope and invalid K")

    emit("10_func_report_median", "functional", [
        "ADD id=m1 title=A category=science pages=100 rating=1000 minutes=10",
        "ADD id=m2 title=B category=science pages=200 rating=3000 minutes=20",
        "ADD id=m3 title=C category=science pages=300 rating=5000 minutes=30",
        "ADD id=m4 title=D category=business pages=400 rating=7000 minutes=40",
        "REPORT",
        "REPORT category=business",
        "REMOVE id=m2",
        "REPORT",
        "REMOVE id=m4",
        "REPORT category=science",
        "EXIT",
    ], "floor mean and lower-central median across even and odd sizes")

    emit("11_edge_empty", "boundary", [
        "FILTER",
        "REPORT",
        "LEADERBOARD k=1",
        "ROLLBACK",
        "REMOVE id=none",
        "UPDATE id=none rating=1",
        "REPORT category=history",
        "EXIT",
    ], "empty catalog queries, empty journal and missing identifiers")

    emit("12_edge_thresholds", "boundary", [
        "ADD id=e1 title=Low category=science pages=1 rating=0 minutes=1",
        "ADD id=e2 title=High category=science pages=5000 rating=10000 minutes=1440",
        "ADD id=e3 title=Zero category=science pages=0 rating=9999 minutes=10",
        "ADD id=e4 title=Over category=science pages=10 rating=10001 minutes=10",
        "ADD id=e5 title=Slow category=science pages=10 rating=9000 minutes=1441",
        "FILTER min_rating=0 max_rating=10000",
        "FILTER min_rating=9999 max_rating=10000",
        "FILTER min_minutes=1 max_minutes=1440",
        "LEADERBOARD k=100",
        "EXIT",
    ], "exact page, rating, minutes and K boundaries with off-by-one rejects")

    emit("13_edge_zero_neg_extremes", "boundary", [
        "ADD id=z1 title=Zero_Rating category=science pages=1 rating=0 minutes=1",
        "ADD id=z2 title=Neg category=science pages=100 rating=-1 minutes=10",
        "ADD id=z3 title=Plus category=science pages=+5 rating=100 minutes=10",
        "ADD id=z4 title=Huge category=science pages=999999999 rating=100 minutes=10",
        "UPDATE id=z1 rating=0",
        "UPDATE id=z1 pages=1",
        "FILTER min_rating=0",
        "LEADERBOARD k=1",
        "EXIT",
    ], "zero rating accepted while negatives, signs and overflow are rejected")

    emit("14_edge_single_and_ties", "boundary", [
        "ADD id=s1 title=Single category=science pages=200 rating=5000 minutes=20",
        "REPORT",
        "LEADERBOARD k=1",
        "ROLLBACK",
        "REPORT",
        "ADD id=t1 title=Tie_A category=science pages=100 rating=8000 minutes=25",
        "ADD id=t2 title=Tie_B category=science pages=100 rating=8000 minutes=25",
        "ADD id=t3 title=Tie_C category=science pages=100 rating=8000 minutes=20",
        "FILTER min_rating=8000",
        "LEADERBOARD k=2",
        "EXIT",
    ], "single-record median and identical-rating tie resolution")

    emit("15_cf_early_exits", "control_flow", [
        "",
        "ADD id=x1 title=Exit_Early category=science pages=100 rating=6000 minutes=15",
        "",
        "EXIT",
        "ADD id=never title=Not_Seen category=science pages=1 rating=1 minutes=1",
        "REPORT",
    ], "blank lines skipped and EXIT stops before trailing commands")

    emit("16_cf_loop_continue_break", "control_flow", [
        "ADD id=l1 title=Loop_A category=science pages=100 rating=6000 minutes=15",
        "   ",
        "bogus",
        "FILTER min_rating=10000",
        "UPDATE id=l1 rating=9000",
        "FILTER term=loop",
        "ROLLBACK",
        "ROLLBACK",
        "FILTER",
        "QUIT",
        "REPORT",
    ], "guarded dispatch continues past errors and QUIT breaks the loop")

    emit("17_err_syntax_args", "error_handling", [
        "ADD id=noequals title category=science pages=100 rating=6000 minutes=15",
        "ADD id=bad title=Bad category=science pages=100 rating=6000 minutes=",
        "ADD id=dup title=A id=dup title=B category=science pages=1 rating=1 minutes=1",
        "ADD id=bad title=Bad category=science pages=100 rating=6000 minutes=15 extra=1",
        "ADD id=bad title=Bad category=science pages=100 rating=6000",
        "FILTER min_rating=abc",
        "FILTER min_rating=9000 max_rating=1000",
        "ROLLBACK extra",
        "NOPE",
        "ADD id=ok1 title=Recovered category=science pages=120 rating=5000 minutes=18",
        "REPORT",
        "EXIT",
    ], "malformed tokens, duplicates, unknown keys and recovery")

    emit("18_err_domain_recovery", "error_handling", [
        "ROLLBACK",
        "REMOVE id=ghost",
        "UPDATE id=ghost rating=500",
        "ADD id=h1 title=Ghost category=science pages=100 rating=5000 minutes=15",
        "ADD id=h1 title=Ghost category=science pages=100 rating=5000 minutes=15",
        "UPDATE id=h1 rating=10001",
        "UPDATE id=h1 rating=-5",
        "REMOVE id=h1",
        "REMOVE id=h1",
        "ROLLBACK",
        "FILTER",
        "REPORT",
        "EXIT",
    ], "domain errors precede valid recovery and journal state stays coherent")


def build_stress_cases():
    """Scale and churn cases driven by the fixed RNG."""
    lines = []
    live = []
    for i in range(200):
        lines.append(add_line(i, "s"))
        live.append(summary_id(i, "s"))
    for step in range(140):
        sid = live[RNG.randrange(len(live))]
        lines.append("UPDATE id=%s rating=%d minutes=%d"
                     % (sid, RNG.randrange(0, 10001), RNG.randrange(1, 1441)))
    for step in range(100):
        low = RNG.randrange(0, 9000)
        lines.append("FILTER min_rating=%d max_rating=%d" % (low, low + RNG.randrange(0, 1001)))
    for step in range(50):
        lines.append("REPORT category=%s" % CATS[step % len(CATS)])
    for step in range(50):
        lines.append("LEADERBOARD k=%d" % (1 + step % 20))
    for step in range(30):
        sid = live[RNG.randrange(len(live))]
        lines.append("REMOVE id=%s" % sid)
    for step in range(20):
        lines.append("ROLLBACK")
    lines.append("REPORT")
    lines.append("EXIT")
    emit("19_stress_scale", "stress", lines,
         "600+ mixed mutations, scans, rankings and rollbacks")

    lines = []
    live = []
    for cycle in range(40):
        for slot in range(3):
            sid = summary_id(cycle * 3 + slot, "c")
            lines.append(add_line(cycle * 3 + slot, "c",
                                  category=CATS[(cycle + slot) % len(CATS)]))
            live.append(sid)
        target = live[RNG.randrange(len(live))]
        lines.append("UPDATE id=%s rating=%d" % (target, RNG.randrange(0, 10001)))
        lines.append("FILTER category=%s min_rating=%d" % (CATS[cycle % len(CATS)], cycle % 5000))
        victim = live[RNG.randrange(len(live))]
        lines.append("REMOVE id=%s" % victim)
        live.remove(victim)
        lines.append("ROLLBACK")
        live.append(victim)
        lines.append("LEADERBOARD k=5")
        lines.append("REPORT")
        target = live[RNG.randrange(len(live))]
        lines.append("UPDATE id=%s minutes=%d" % (target, RNG.randrange(1, 1441)))
        lines.append("ROLLBACK")
    lines.append("FILTER min_rating=0")
    lines.append("EXIT")
    emit("20_stress_adversarial_churn", "stress", lines,
         "460 interleaved create, update, remove, undo and query cycles")


def main():
    """Generate every case and the manifest."""
    build_static_cases()
    build_stress_cases()
    manifest_path = ROOT / "manifest.json"
    manifest_path.write_text(json.dumps(MANIFEST, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(MANIFEST["cases"]))


if __name__ == "__main__":
    main()
