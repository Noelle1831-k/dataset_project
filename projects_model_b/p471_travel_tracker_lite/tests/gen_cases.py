"""Deterministic case generator for the Model-B travel tracker suite."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
os.makedirs(CASE_DIR, exist_ok=True)
rng = random.Random(7777)
CASES = []


def add(case_id, tag, description, lines):
    """Write one .in file and register its manifest entry."""
    name = case_id + ".in"
    with open(os.path.join(CASE_DIR, name), "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASES.append({
        "id": case_id, "tag": tag, "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": description,
    })


def stress_scale():
    lines = []
    for index in range(40):
        lines.append("REGISTER id=t%02d dest=City%d days=%d budget=%d mode=%s"
                     % (index, index, rng.randint(1, 45), rng.randint(0, 60000),
                        "PAST" if index % 3 else "PLANNED"))
    ops = ["UPDATE", "FILTER", "LEADERBOARD", "REPORT", "REMOVE", "ROLLBACK"]
    for step in range(560):
        roll = rng.random()
        target = "t%02d" % rng.randrange(40)
        if roll < 0.30:
            lines.append("INTERESTING" if step % 97 == 0 else
                         "REGISTER id=n%03d dest=Spot%d days=%d budget=%d mode=PLANNED"
                         % (step, step % 31, rng.randint(1, 45), rng.randint(0, 60000)))
        elif roll < 0.55:
            lines.append("UPDATE id=%s days=%d budget=%d"
                         % (target, rng.randint(1, 45), rng.randint(0, 60000)))
        elif roll < 0.70:
            lines.append("REMOVE id=%s" % target)
        elif roll < 0.85:
            lines.append("FILTER min_days=%d sort=%s order=%s limit=%d"
                         % (rng.randint(0, 20), rng.choice(["score", "days", "id", "budget"]),
                            rng.choice(["asc", "desc"]), rng.randint(1, 12)))
        elif roll < 0.95:
            lines.append("LEADERBOARD top=%d" % rng.randint(1, 10))
        else:
            lines.append("REPORT")
    lines.append("ROLLBACK n=5")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def churn():
    lines = []
    for cycle in range(18):
        tag = "c%02d" % cycle
        lines.append("REGISTER id=%s dest=Loop%d days=%d budget=%d mode=PLANNED"
                     % (tag, cycle, 3 + cycle % 7, 900 + cycle * 240))
        lines.append("UPDATE id=%s days=%d budget=%d"
                     % (tag, 1 + cycle % 12, 1500 + cycle * 700))
        lines.append("ROLLBACK n=%d" % (1 + cycle % 3))
        lines.append("FILTER mode=PLANNED sort=budget order=desc limit=4")
        lines.append("REMOVE id=%s" % tag)
        lines.append("LEADERBOARD top=3")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


add("01_smoke_basic", "smoke", "register two trips then exit",
    ["REGISTER id=abc1 dest=Kyoto days=4 budget=1600 mode=PLANNED",
     "REPORT", "EXIT"])
add("02_smoke_workflow", "smoke", "register update query report workflow",
    ["REGISTER id=trip01 dest=Rome days=6 budget=1800 mode=PAST",
     "REGISTER id=trip02 dest=Oslo days=3 budget=900 mode=PLANNED",
     "UPDATE id=trip02 days=5 budget=2500",
     "FILTER sort=id", "LEADERBOARD top=2", "REPORT", "EXIT"])
add("03_func_register", "functional", "valid registration variants",
    ["REGISTER id=a_b1 dest=Paris days=1 budget=0 mode=PLANNED",
     "REGISTER id=x-y_2 dest=New_York days=45 budget=60000 mode=PAST",
     "REGISTER id=dup01 dest=Paris days=2 budget=50 mode=PLANNED",
     "REGISTER id=dup01 dest=Lima days=2 budget=50 mode=PAST",
     "FILTER sort=id", "EXIT"])
add("04_func_update", "functional", "update recalculates score and counters",
    ["REGISTER id=u001 dest=Berlin days=2 budget=400 mode=PLANNED",
     "UPDATE id=u001 days=8 budget=1200",
     "UPDATE id=u001 days=1 budget=600",
     "FILTER sort=score order=desc", "REPORT", "EXIT"])
add("05_func_remove", "functional", "remove planned trip and reject past trip",
    ["REGISTER id=r001 dest=Nice days=3 budget=750 mode=PLANNED",
     "REGISTER id=r002 dest=Bern days=4 budget=1000 mode=PAST",
     "REMOVE id=r001", "REMOVE id=r002", "REMOVE id=r001",
     "FILTER", "EXIT"])
add("06_func_filter_sort", "functional", "filter predicates and every sort key",
    ["REGISTER id=f001 dest=Aspen days=2 budget=800 mode=PLANNED",
     "REGISTER id=f002 dest=Banff days=9 budget=900 mode=PLANNED",
     "REGISTER id=f003 dest=Capri days=5 budget=1000 mode=PAST",
     "REGISTER id=f004 dest=Dover days=7 budget=700 mode=PLANNED",
     "FILTER mode=PLANNED min_days=3 max_days=8",
     "FILTER sort=days order=desc limit=2",
     "FILTER sort=budget order=asc",
     "FILTER sort=score order=desc limit=3", "EXIT"])
add("07_func_leaderboard", "functional", "leaderboard ordering with ties",
    ["REGISTER id=l001 dest=Fiji days=4 budget=800 mode=PAST",
     "REGISTER id=l002 dest=Guam days=4 budget=800 mode=PLANNED",
     "REGISTER id=l003 dest=Hanoi days=2 budget=200 mode=PLANNED",
     "LEADERBOARD top=3", "LEADERBOARD top=1", "EXIT"])
add("08_func_report", "functional", "report median p90 and totals",
    ["REGISTER id=m001 dest=Innsbruck days=3 budget=1200 mode=PLANNED",
     "REGISTER id=m002 dest=Jaipur days=6 budget=2400 mode=PAST",
     "REGISTER id=m003 dest=Kobe days=9 budget=900 mode=PAST",
     "REGISTER id=m004 dest=Lima days=12 budget=2400 mode=PLANNED",
     "REPORT", "REMOVE id=m004", "REPORT", "EXIT"])
add("09_func_rollback", "functional", "multi-step rollback restores snapshots",
    ["REGISTER id=b001 dest=Madrid days=3 budget=300 mode=PLANNED",
     "REGISTER id=b002 dest=Nara days=4 budget=800 mode=PAST",
     "UPDATE id=b001 days=10 budget=5000",
     "REMOVE id=b002",
     "ROLLBACK n=3", "FILTER sort=id", "REPORT",
     "ROLLBACK n=1", "FILTER", "EXIT"])
add("10_func_cross_state", "functional", "cross command state and journal depth",
    ["REGISTER id=k001 dest=Oulu days=2 budget=100 mode=PLANNED",
     "UPDATE id=k001 days=20 budget=4000",
     "ROLLBACK n=1", "LEADERBOARD top=5",
     "UPDATE id=k001 days=5 budget=625",
     "REMOVE id=k001", "ROLLBACK n=2", "FILTER sort=score order=desc",
     "REPORT", "EXIT"])
add("11_edge_empty", "boundary", "empty store queries and first mutation errors",
    ["FILTER", "LEADERBOARD top=5", "REPORT", "ROLLBACK n=1",
     "REMOVE id=ghost", "UPDATE id=ghost days=2 budget=10",
     "REGISTER id=e001 dest=Zulu days=2 budget=100 mode=PAST",
     "REPORT", "EXIT"])
add("12_edge_thresholds", "boundary", "score and day boundary sweeps",
    ["REGISTER id=s001 dest=T1A days=1 budget=199 mode=PLANNED",
     "REGISTER id=s002 dest=T2A days=1 budget=200 mode=PLANNED",
     "REGISTER id=s003 dest=T3A days=1 budget=201 mode=PLANNED",
     "REGISTER id=s004 dest=T4A days=1 budget=400 mode=PLANNED",
     "REGISTER id=s005 dest=T5A days=1 budget=401 mode=PLANNED",
     "REGISTER id=s006 dest=T6A days=45 budget=0 mode=PAST",
     "FILTER min_score=4975 max_days=1 sort=score",
     "FILTER min_score=5000 max_days=1", "EXIT"])
add("13_edge_zero_neg", "boundary", "zero values and negative or malformed numbers",
    ["REGISTER id=z001 dest=Zero days=1 budget=0 mode=PAST",
     "UPDATE id=z001 days=1 budget=-5",
     "UPDATE id=z001 days=0 budget=100",
     "UPDATE id=z001 days=46 budget=100",
     "UPDATE id=z001 days=1 budget=60001",
     "FILTER min_score=0", "FILTER limit=0", "REPORT", "EXIT"])
add("14_edge_single_ties", "boundary", "single record ties and exact duplicate scores",
    ["REGISTER id=one1 dest=Solo days=3 budget=600 mode=PLANNED",
     "LEADERBOARD top=1", "LEADERBOARD top=99", "FILTER limit=1",
     "REGISTER id=two2 dest=Duo days=2 budget=400 mode=PAST",
     "LEADERBOARD top=2", "EXIT"])
add("15_cf_early_exits", "control_flow", "exit forms stop processing immediately",
    ["REGISTER id=x001 dest=Yak days=2 budget=50 mode=PAST",
     "REPORT", "EXIT",
     "REGISTER id=late dest=Zed days=2 budget=50 mode=PAST", "REPORT"])
add("16_cf_guards", "control_flow", "guard failures followed by recovery branches",
    ["UPDATE id=missing days=2 budget=100",
     "REGISTER id=g001 dest=Gate days=2 budget=100 mode=PLANNED",
     "REGISTER id=g001 dest=Gate days=3 budget=300 mode=PLANNED",
     "UPDATE id=g001 days=3 budget=300",
     "REMOVE id=g001", "REMOVE id=g001",
     "FILTER max_days=3 min_days=3", "REPORT", "QUIT", "REPORT"])
add("17_err_syntax", "error_handling", "syntax type key errors then valid recovery",
    ["REGISTER id=bad dest=X days=1 budget=10",
     "REGISTER id=bad1 dest=X days=one budget=10 mode=PLANNED",
     "REGISTER id=bad1 dest=X days=1 budget=10 mode=planned",
     "REGISTER id=bad1 dest=X days=1 budget=10 mode=PLANNED extra=1",
     "REGISTER id=ok01 dest=X days=1 budget=10 mode=PLANNED",
     "REGISTER id=ok01 dest=X days=1 budget=10 mode=PLANNED",
     "FILTER sort=name", "FILTER order=sideways",
     "LEADERBOARD top=0", "LEADERBOARD top=101",
     "ROLLBACK n=0", "ROLLBACK n=99",
     "REGISTER id=ok02 dest=Y days=2 budget=20 mode=PAST", "REPORT", "EXIT"])
add("18_err_domain", "error_handling", "policy and range errors then interpretation",
    ["REGISTER id=d001 dest=Past days=2 budget=10 mode=PAST",
     "UPDATE id=d001 days=2 budget=20",
     "REMOVE id=d001",
     "REGISTER id=d002 dest=Plan days=2 budget=10 mode=PLANNED",
     "UPDATE id=d002 days=44 budget=60000",
     "REMOVE id=d002",
     "ROLLBACK n=1", "FILTER", "REPORT", "EXIT"])
add("19_stress_scale", "stress", "560 mixed commands over a seeded id pool", stress_scale())
add("20_stress_churn", "stress", "interleaved create update rollback remove cycles", churn())

os.makedirs(CASE_DIR, exist_ok=True)
manifest = {"schema_version": "2.0", "task_id": "p471_travel_tracker_lite",
            "default_timeout_ms": 2000, "float_tol": None, "cases": CASES}
with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
print("cases:", len(CASES))
