"""Generate deterministic Travel Tracker cases for all six protocol tags."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def trip(i, dest, year, days, cost, rating, activity, photos):
    return ("ADD id=%s dest=%s year=%d days=%d cost=%d rating=%d activity=%s photos=%d"
            % (i, dest, year, days, cost, rating, activity, photos))


def add_case(items, cid, tag, lines, description):
    path = CASES / (cid + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    items.append({"id": cid, "tag": tag, "in_file": "cases/" + cid + ".in",
                  "out_file": "cases/" + cid + ".out", "expected_exit_code": 0,
                  "timeout_ms": 2000, "description": description})


def build():
    items = []
    add_case(items, "01_smoke_basic", "smoke", [
        trip("paris1", "Paris", 2023, 6, 145000, 8800, "city", 9),
        trip("kyoto2", "Kyoto", 2025, 8, 132000, 9400, "culture", 21),
        "FILTER", "REPORT", "LEADERBOARD key=cost top=2", "EXIT",
    ], "Two adds plus all read-only commands.")
    add_case(items, "02_smoke_workflow", "smoke", [
        trip("t1", "Oslo", 2022, 4, 70000, 8200, "nature", 3),
        trip("t2", "Rome", 2026, 7, 110000, 9100, "food", 12),
        trip("t3", "Bali", 2025, 10, 90000, 8900, "beach", 18),
        "FILTER activity=nature sort=rating order=desc",
        "UPDATE id=t2 days=9 photos=15", "ROLLBACK steps=1",
        "FILTER sort=id", "REPORT scope=all", "REMOVE id=t1",
        "LEADERBOARD key=cost top=2", "EXIT",
    ], "Cross-command smoke with update, undo, remove and queries.")
    add_case(items, "03_func_add_update", "functional", [
        trip("a1", "Lisbon", 2021, 5, 50000, 7000, "city", 2),
        trip("b2", "Denver", 2028, 3, 65000, 6500, "nature", 0),
        trip("c3", "Seoul", 2024, 6, 80000, 8300, "food", 6),
        trip("d4", "Cairo", 2025, 2, 40000, 7500, "culture", 1),
        "UPDATE id=a1 dest=Porto year=2029 activity=beach photos=14",
        "UPDATE id=b2 days=1 rating=0", "UPDATE id=c3 cost=100000000",
        "UPDATE id=d4 rating=10000 activity=food", "FILTER sort=id", "REPORT",
    ], "Repeated partial updates touching every mutable field.")
    add_case(items, "04_func_remove_rollback", "functional", [
        trip("x1", "Quito", 2020, 7, 45000, 7600, "nature", 4),
        trip("x2", "Delhi", 2023, 5, 55000, 8100, "food", 8),
        trip("x3", "Lima", 2027, 9, 95000, 8700, "city", 11),
        "REMOVE id=x2", "ROLLBACK", "FILTER sort=id", "REMOVE id=x1",
        "REMOVE id=x3", "ROLLBACK steps=2", "FILTER", "REPORT",
    ], "Remove and multi-step inverse replay.")
    add_case(items, "05_func_filter_sort", "functional", [
        trip("a", "Ames", 2025, 5, 900, 7000, "city", 2),
        trip("b", "Bonn", 2027, 5, 900, 7000, "city", 3),
        trip("c", "Cork", 2024, 8, 700, 9000, "beach", 0),
        trip("d", "Doha", 2028, 5, 900, 7000, "nature", 1),
        "FILTER sort=cost order=desc", "FILTER sort=rating order=asc top=2",
        "FILTER sort=year order=desc", "FILTER sort=photos",
        "FILTER activity=city sort=days order=desc",
    ], "Primary sort, descending order, id tie-break, and top truncation.")
    add_case(items, "06_func_leaderboard_ties", "functional", [
        trip("zeta", "Zanzibar", 2024, 6, 50000, 9000, "beach", 5),
        trip("alpha", "Athens", 2025, 6, 50000, 9000, "culture", 5),
        trip("mike", "Marrakesh", 2023, 6, 50000, 9000, "food", 5),
        trip("nova", "Nairobi", 2024, 6, 50000, 9000, "nature", 5),
        "LEADERBOARD key=rating top=3", "LEADERBOARD key=cost top=2",
        "LEADERBOARD key=days", "LEADERBOARD key=photos top=100",
    ], "All metrics exercise the ascending id tie-break.")
    add_case(items, "07_func_report_stats", "functional", [
        trip("r1", "Riga", 2020, 1, 100, 0, "city", 0),
        trip("r2", "Reykjavik", 2021, 2, 200, 1000, "nature", 1),
        trip("r3", "Rotterdam", 2022, 3, 300, 5000, "city", 2),
        trip("r4", "Rabat", 2023, 4, 400, 8999, "culture", 3),
        trip("r5", "Rangoon", 2024, 5, 500, 9000, "food", 4),
        trip("r6", "Recife", 2025, 6, 600, 9000, "beach", 5),
        trip("r7", "Reno", 2026, 7, 700, 10000, "nature", 6),
        "REPORT", "REPORT scope=past", "REPORT scope=future",
    ], "Floor average, lower median, nearest-rank p90, and outlier threshold.")
    add_case(items, "08_func_scope_status", "functional", [
        trip("p1", "Prague", 2025, 3, 30000, 8000, "city", 2),
        trip("p2", "Pune", 2026, 4, 40000, 8500, "food", 3),
        trip("p3", "Perth", 2027, 5, 50000, 9000, "beach", 4),
        "FILTER status=past sort=year", "FILTER status=future sort=year",
        "FILTER min_days=4 max_days=5", "FILTER min_rating=8500 max_rating=9000",
        "FILTER year=2026", "REPORT scope=future",
    ], "Fixed reference-year classification and bounded predicates.")
    add_case(items, "09_func_update_changes", "functional", [
        trip("u1", "Utrecht", 2020, 2, 20000, 6000, "city", 0),
        "UPDATE id=u1 dest=Ushuaia year=2030 days=365 cost=99999999 rating=9999 activity=nature photos=999",
        "UPDATE id=u1",
        "FILTER sort=id", "REPORT",
    ], "Broad successful update followed by an empty-change guard.")
    add_case(items, "10_func_rollback_chain", "functional", [
        trip("c1", "Cairo", 2021, 1, 1000, 1000, "culture", 1),
        trip("c2", "Calgary", 2022, 2, 2000, 2000, "nature", 2),
        trip("c3", "Cusco", 2023, 3, 3000, 3000, "nature", 3),
        "UPDATE id=c1 days=9", "REMOVE id=c2", "UPDATE id=c3 rating=9999",
        "ROLLBACK steps=3", "FILTER sort=id", "ROLLBACK steps=99",
        "ROLLBACK steps=2", "FILTER", "REPORT",
    ], "Newest-first replay across add/update/remove records and empty guard.")
    add_case(items, "11_edge_empty", "boundary", [
        "", "   ", "FILTER", "REPORT", "REPORT scope=future",
        "LEADERBOARD key=rating top=1", "ROLLBACK", "", "EXIT",
    ], "Empty registry read paths and blank-line ignoring.")
    add_case(items, "12_edge_thresholds", "boundary", [
        trip("e1", "Erie", 2025, 1, 0, 8999, "city", 0),
        trip("e2", "Ede", 2026, 365, 100000000, 9000, "food", 999),
        trip("e3", "Eger", 2027, 364, 99999999, 9001, "beach", 998),
        "FILTER min_rating=9000 max_rating=9000",
        "FILTER min_days=365 max_days=365", "FILTER max_cost=99999999",
        "FILTER year=2025", "FILTER status=future sort=rating order=desc",
        "REPORT",
    ], "Inclusive bounds and exact past/future, rating, day and cost thresholds.")
    add_case(items, "13_edge_zero_neg_extremes", "boundary", [
        trip("z1", "Zero", 1900, 1, 0, 0, "city", 0),
        trip("z2", "Zenith", 2100, 365, 100000000, 10000, "beach", 999),
        "ADD id=z3 dest=Broken year=-1 days=1 cost=0 rating=0 activity=city",
        "ADD id=z4 dest=Broken year=2000 days=0 cost=0 rating=0 activity=city",
        "ADD id=z5 dest=Broken year=2000 days=1 cost=0 rating=10001 activity=city",
        "REPORT", "LEADERBOARD key=cost top=2", "FILTER sort=year",
    ], "Zero and maximal legal values plus negative/over-bound rejection.")
    add_case(items, "14_edge_single_and_ties", "boundary", [
        trip("zz", "Zurich", 2026, 5, 5000, 9000, "city", 1),
        trip("aa", "Aarhus", 2026, 5, 5000, 9000, "city", 1),
        trip("mm", "Malmo", 2026, 5, 5000, 9000, "city", 1),
        "LEADERBOARD key=rating top=1", "LEADERBOARD key=cost top=3",
        "FILTER sort=rating order=desc top=2", "FILTER sort=id order=desc",
        "REPORT",
    ], "Id tie-breaks in rank and filter paths plus top-K boundaries.")
    add_case(items, "15_cf_early_exits", "control_flow", [
        trip("q1", "Osaka", 2020, 2, 2200, 2200, "food", 2),
        "UPDATE id=missing rating=1", "FILTER sort=id", "", "EXIT",
        "REPORT", "REMOVE id=q1", "FILTER",
    ], "EXIT short-circuits every trailing command.")
    add_case(items, "16_cf_loop_continue_break", "control_flow", [
        "BOGUS x=1", "ADD id=v1 dest=Venice year=2025 days=3 cost=300 rating=3000 activity=culture",
        "UPDATE id=v1 rating=9000", "ADD id=v1 dest=Venice year=2025 days=3 cost=300 rating=3000 activity=culture",
        "FILTER status=past", "ROLLBACK steps=1", "FILTER status=past",
        "ADD id=v2 dest=Vienna year=2027 days=4 cost=400 rating=4000 activity=city",
        "REPORT scope=future", "REMOVE id=v2", "ROLLBACK",
        "LEADERBOARD key=rating top=2", "QUIT", "FILTER",
    ], "Alternating guard failures/recovery and QUIT termination.")
    add_case(items, "17_err_syntax_args", "error_handling", [
        "NO_SUCH_COMMAND a=b", "ADD", "ADD id", "ADD id=x dest=y year=2000 days=2 cost=0 rating=0 activity=city",
        "=bad", "k=", "ADD id=x id=y dest=Z year=2000 days=1 cost=0 rating=0 activity=city",
        "ADD id=x dest=Z year=2000 days=1 cost=0 rating=0 activity=city extra=1",
        "ADD id=x dest=Z year=xx days=1 cost=0 rating=0 activity=city",
        "ADD id=x dest=Z year=2000 days=1 cost=0 rating=0 activity=moon",
        "FILTER bogus=1", "LEADERBOARD key=year", "REPORT scope=now",
    ], "Syntax, duplicate, missing, type, extra-field and choice errors.")
    add_case(items, "18_err_domain_recovery", "error_handling", [
        trip("g1", "Geneva", 2024, 4, 4000, 4000, "city", 4),
        "ADD id=g1 dest=Bern year=2024 days=4 cost=4000 rating=4000 activity=city",
        "UPDATE id=none days=2", "REMOVE id=none", "ROLLBACK steps=2",
        "UPDATE id=g1 bogus=1", "UPDATE id=g1 days=366",
        "ADD id=g2 dest=Gyor year=2026 days=2 cost=2000 rating=8000 activity=food",
        "FILTER sort=id", "ROLLBACK steps=2", "FILTER", "REPORT",
    ], "Domain failures followed by successful recovery mutations.")
    lines = []
    for number in range(1, 181):
        lines.append(trip("s%03d" % number, "Place%02d" % (number % 17),
                          RNG.randint(2018, 2030), RNG.randint(1, 30),
                          RNG.randint(0, 250000), RNG.randint(0, 10000),
                          RNG.choice(["beach", "city", "nature", "food", "culture"]),
                          RNG.randint(0, 99)))
    for number in range(150):
        target = RNG.randint(1, 180)
        field = RNG.choice(["days", "cost", "rating", "photos", "year"])
        if field == "days":
            value = RNG.randint(1, 365)
        elif field == "cost":
            value = RNG.randint(0, 100000000)
        elif field == "rating":
            value = RNG.randint(0, 10000)
        elif field == "photos":
            value = RNG.randint(0, 999)
        else:
            value = RNG.randint(1900, 2100)
        lines.append("UPDATE id=s%03d %s=%d" % (target, field, value))
    for _ in range(80):
        lines.append("FILTER %s" % RNG.choice([
            "sort=rating order=desc top=10", "status=past sort=cost",
            "activity=beach max_cost=100000", "min_days=10 max_days=20 sort=days",
            "sort=year order=desc", "min_rating=5000 max_rating=9500 top=25"]))
    for _ in range(80):
        lines.append("REPORT" if RNG.randint(0, 1) else "REPORT scope=future")
    for _ in range(60):
        lines.append("LEADERBOARD key=%s top=%d" %
                     (RNG.choice(["rating", "cost", "days", "photos"]), RNG.randint(1, 40)))
    for _ in range(20):
        lines.append("REMOVE id=s%03d" % RNG.randint(1, 180))
    for _ in range(10):
        lines.append("ROLLBACK steps=%d" % RNG.randint(1, 3))
    add_case(items, "19_stress_scale", "stress", lines + ["EXIT"],
             "Five hundred eighty scale commands over a changing registry.")
    lines = []
    live = []
    for cycle in range(1, 56):
        ident = "churn%02d" % cycle
        lines.append(trip(ident, "Churn%02d" % (cycle % 9), 2020 + cycle % 11,
                          1 + cycle % 20, cycle * 1234, (cycle * 177) % 10001,
                          ["beach", "city", "nature", "food", "culture"][cycle % 5],
                          cycle % 100))
        live.append(ident)
        lines.append("UPDATE id=%s rating=%d photos=%d" %
                     (ident, (cycle * 999) % 10001, cycle % 1000))
        lines.append("FILTER sort=rating order=desc top=3")
        if cycle % 2 == 0:
            victim = live.pop((cycle // 2) % len(live))
            lines.append("REMOVE id=" + victim)
        if cycle % 3 == 0:
            lines.append("ROLLBACK steps=1")
        if cycle % 4 == 0:
            lines.append("LEADERBOARD key=cost top=5")
        if cycle % 5 == 0:
            lines.append("REPORT scope=all")
    add_case(items, "20_stress_adversarial_churn", "stress", lines + ["QUIT"],
             "Interleaved create/update/remove/undo/query churn with QUIT.")
    manifest = {"schema_version": "2.0", "task_id": "p272_travel_tracker",
                "default_timeout_ms": 2000, "float_tol": None, "cases": items}
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    CASES.mkdir(parents=True, exist_ok=True)
    build()
