#!/usr/bin/env python3
"""Generate deterministic EventPlanner acceptance cases and manifest."""
import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(ROOT, "cases")
CATS = ("caterer", "decorator", "entertainment", "photographer")
TYPES = ("conference", "party", "wedding")


def profile(i, etype=None, guests=None, budget=None, day=None):
    etype = etype or TYPES[i % 3]
    guests = guests or (20 + i * 7)
    budget = budget or (90000 + i * 17000)
    day = day or (20260601 + i)
    venue = "hall%d" % (i % 7)
    prefs = CATS[i % 4] if i % 5 else "none"
    return "REGISTER e%d TYPE=%s GUESTS=%d BUDGET=%d DATE=%d VENUE=%s PREFS=%s" % (
        i, etype, guests, budget, day, venue, prefs)


def vendor(i, cat=None, fee=None, cap=None, rating=None):
    cat = cat or CATS[i % 4]
    fee = 1200 + i * 37 if fee is None else max(0, fee)
    cap = 15 + i * 5 if cap is None else max(0, cap)
    rating = (45 + i * 7) % 101 if rating is None else max(0, rating)
    return "VENDOR v%d CAT=%s FEE=%d CAP=%d RATING=%d" % (i, cat, fee, cap, rating)


def make_cases():
    cases = []

    def add(name, tag, desc, lines):
        cases.append((name, tag, desc, list(lines) + ["EXIT"]))

    add("01_smoke_basic", "smoke", "Register, rank and report a minimal event.",
        ["REGISTER e1 TYPE=party GUESTS=40 BUDGET=80000 DATE=20260815 VENUE=garden PREFS=caterer,photographer",
         vendor(1, "caterer", 2500, 80, 90), vendor(2, "photographer", 1800, 50, 88),
         "RECOMMEND e1", "REPORT e1"])
    add("02_smoke_workflow", "smoke", "Book across categories then roll back one step.",
        [profile(1, "wedding", 80, 160000, 20260912),
         vendor(3, "caterer", 9000, 100, 95), vendor(4, "decorator", 6000, 120, 90),
         "RECOMMEND e1", "BOOK e1 VENDOR=v3", "BOOK e1 VENDOR=v4",
         "REPORT e1", "FILTER CAT=caterer SORT=rating", "ROLLBACK 1", "REPORT e1"])

    add("03_func_empty_report", "functional", "Empty event rollup uses zero statistics.",
        [profile(2, "conference", 100, 250000, 20261020), "REPORT e2"])
    add("04_func_filter_orders", "functional", "All three FILTER sort modes and ties.",
        [vendor(10, "decorator", 4100, 75, 80), vendor(11, "decorator", 4100, 60, 90),
         vendor(12, "decorator", 3900, 90, 80), vendor(13, "decorator", 4200, 40, 90),
         "FILTER CAT=decorator SORT=fee", "FILTER CAT=decorator SORT=rating",
         "FILTER CAT=decorator SORT=id"])
    add("05_func_recommend_prefs", "functional", "Preference order and category override.",
        [profile(3, "party", 55, 90000, 20260704),
         vendor(20, "entertainment", 3000, 70, 70), vendor(21, "entertainment", 2800, 60, 96),
         vendor(22, "photographer", 2200, 55, 85), "RECOMMEND e3", "RECOMMEND e3 CAT=caterer"])
    add("06_func_book_policy", "functional", "Capacity, duplicate and budget guards.",
        [profile(4, "conference", 90, 30000, 20261105),
         vendor(30, "caterer", 12000, 50, 99), vendor(31, "caterer", 12000, 120, 80),
         "BOOK e4 VENDOR=v30", "BOOK e4 VENDOR=v30", "BOOK e4 VENDOR=v31", "REPORT e4"])
    add("07_func_rollback_chain", "functional", "LIFO rollback restores successive snapshots.",
        [profile(5, "party", 30, 70000, 20261201), vendor(40, "caterer", 2000, 30, 80),
         vendor(41, "decorator", 3000, 30, 81), vendor(42, "entertainment", 1000, 30, 90),
         "BOOK e5 VENDOR=v40", "BOOK e5 VENDOR=v41", "FILTER CAT=decorator",
         "ROLLBACK 1", "FILTER CAT=decorator", "ROLLBACK 2", "FILTER CAT=caterer"])
    add("08_func_filter_bounds", "functional", "Inclusive filter bounds combined.",
        [vendor(50, "photographer", 5000, 40, 70), vendor(51, "photographer", 6000, 80, 90),
         vendor(52, "photographer", 7000, 100, 100),
         "FILTER CAT=photographer MAXFEE=6000 MINRATING=90 MINCAP=80 SORT=fee"])
    add("09_func_cross_state", "functional", "Recommend excludes booked vendors.",
        [profile(6, "wedding", 60, 100000, 20260518),
         vendor(60, "caterer", 2000, 60, 70), vendor(61, "caterer", 5000, 60, 99),
         "BOOK e6 VENDOR=v60", "RECOMMEND e6 CAT=caterer", "REPORT e6"])
    add("10_func_topk_scan", "functional", "Large candidate scan with deterministic ranking.",
        [profile(7, "party", 45, 120000, 20260730)] +
        [vendor(70 + i, "caterer", 1000 + i * 11, 40 + i, 60 + i % 30) for i in range(12)] +
        ["RECOMMEND e7 CAT=caterer", "FILTER CAT=caterer MINRATING=75 SORT=rating"])

    add("11_edge_empty", "boundary", "Blank lines and immediate exit yield no output.", ["", "   ", "\t"])
    add("12_edge_thresholds", "boundary", "Exact inclusive threshold sweeps.",
        [vendor(80, "entertainment", 5000, 50, 50), vendor(81, "entertainment", 5001, 49, 49),
         vendor(82, "entertainment", 4999, 51, 51),
         "FILTER CAT=entertainment MAXFEE=5000", "FILTER CAT=entertainment MINRATING=50",
         "FILTER CAT=entertainment MINCAP=50", "FILTER CAT=entertainment MAXFEE=5000 MINRATING=50 MINCAP=50"])
    add("13_edge_zero_neg_extremes", "boundary", "Zero values, negatives and type errors.",
        [vendor(90, "caterer", 0, 0, 0), vendor(91, "caterer", 100000000, 10000, 100),
         "FILTER CAT=caterer SORT=fee", "FILTER CAT=caterer MAXFEE=-1",
         "REGISTER e9 TYPE=party GUESTS=-5 BUDGET=10 DATE=20260101 VENUE=x",
         "ROLLBACK 1", "EXIT", "REPORT missing"])
    add("14_edge_single_and_ties", "boundary", "Single candidate and equal-ranking tie breaks.",
        [vendor(100, "decorator", 3000, 30, 90), vendor(101, "decorator", 3000, 30, 90),
         "FILTER CAT=decorator SORT=fee", "FILTER CAT=decorator SORT=rating",
         "FILTER CAT=decorator SORT=id"])

    add("15_cf_early_exits", "control_flow", "QUIT stops before later commands; EXIT exits.",
        ["REGISTER e10 TYPE=party GUESTS=10 BUDGET=10000 DATE=20260228 VENUE=a",
         "QUIT", "FILTER CAT=caterer", "EXIT", "REPORT e10"])
    add("16_cf_guard_continue", "control_flow", "Blank lines, unknown commands and guarded flow.",
        ["", "   ", "NOPE", "", profile(11, "conference", 20, 50000, 20260301),
         "RECOMMEND e11", "FILTER CAT=caterer SORT=rating", "EXIT", "REPORT e11"])

    add("17_err_syntax_args", "error_handling", "Bad keys, values and arity errors.",
        ["REGISTER", "REGISTER e12 TYPE=party GUESTS=10 BUDGET=2000 DATE=20260101",
         "VENDOR v1 CAT=caterer FEE=2 CAP=3", "FILTER CAT=caterer MAXFEE=2 EXTRA=9",
         "ROLLBACK 0", "REPORT", "BOOK e12"])
    add("18_err_domain_recovery", "error_handling", "Domain errors followed by successful recovery.",
        [profile(13, "party", 25, 30000, 20260401), vendor(110, "caterer", 5000, 10, 70),
         "BOOK e13 VENDOR=v110", "BOOK e13 VENDOR=nope", "BOOK e13 VENDOR=v110",
         "FILTER CAT=caterer", "REGISTER e14 TYPE=wedding GUESTS=30 BUDGET=90000 DATE=20260501 VENUE=b",
         "RECOMMEND e14 CAT=caterer"])

    rng = random.Random(7777)
    stress = [profile(20, "conference", 100, 400000, 20260615)]
    for i in range(120):
        stress.append(vendor(200 + i, CATS[i % 4], 1000 + rng.randrange(0, 15000),
                            40 + rng.randrange(0, 100), rng.randrange(0, 101)))
    event_ids = ["s1", "s2", "s3", "s4"]
    for j, eid in enumerate(event_ids):
        stress.append("REGISTER %s TYPE=%s GUESTS=%d BUDGET=%d DATE=%d VENUE=stress%d PREFS=%s" % (
            eid, TYPES[j % 3], 20 + j * 15, 80000 + j * 40000, 20260801 + j, j, CATS[j]))
    for i in range(260):
        eid = event_ids[i % 4]
        vid = "v%d" % (200 + (i * 13) % 120)
        choice = i % 5
        if choice == 0:
            stress.append("BOOK %s VENDOR=%s" % (eid, vid))
        elif choice == 1:
            stress.append("RECOMMEND %s CAT=%s" % (eid, CATS[i % 4]))
        elif choice == 2:
            stress.append("FILTER CAT=%s MAXFEE=%d SORT=%s" % (CATS[i % 4], 3000 + i * 17, ("fee", "rating", "id")[i % 3]))
        elif choice == 3:
            stress.append("REPORT %s" % eid)
        else:
            stress.append("BOOK %s VENDOR=%s" % (eid, vid))
    add("19_stress_scale", "stress", "Six hundred deterministic mixed operations.", stress)

    churn = [profile(30, "wedding", 70, 120000, 20260909)]
    for i in range(100):
        churn.append(vendor(400 + i, CATS[i % 4], 2000 + i * 31, 50 + i, (i * 9) % 101))
    for i in range(220):
        eid = "c%d" % (i % 3)
        if i % 18 == 0:
            churn.append("REGISTER %s TYPE=party GUESTS=%d BUDGET=%d DATE=20260701 VENUE=c%d PREFS=%s" % (
                eid, 20 + i % 40, 60000 + i * 100, i, CATS[i % 4]))
        elif i % 7 == 0:
            churn.append("ROLLBACK 1")
        elif i % 5 == 0:
            churn.append("FILTER CAT=%s SORT=id" % CATS[i % 4])
        else:
            churn.append("BOOK %s VENDOR=v%d" % (eid, 400 + (i * 7) % 100))
    add("20_stress_adversarial_churn", "stress", "Interleaved create/book/filter/rollback churn.", churn)
    return cases


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    entries = []
    for name, tag, desc, lines in make_cases():
        in_file = "cases/%s.in" % name
        out_file = "cases/%s.out" % name
        with open(os.path.join(ROOT, in_file), "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        entries.append({
            "id": name, "tag": tag, "in_file": in_file, "out_file": out_file,
            "expected_exit_code": 0, "timeout_ms": 2000, "description": desc,
        })
    manifest = {"schema_version": "2.0", "task_id": "p480_eventplanner",
                "default_timeout_ms": 2000, "float_tol": None, "cases": entries}
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    main()
