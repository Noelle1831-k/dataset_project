"""Generate deterministic Drift Legends protocol cases and manifest."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = []


def add(case_id, tag, description, lines):
    CASES.append((case_id, tag, description, "\n".join(lines).strip("\n") + "\n"))


add("01_smoke_basic", "smoke", "Empty-state report and board plus explicit exit", [
    "REPORT",
    "LEADERBOARD top=3",
    "EXIT",
])
add("02_smoke_workflow", "smoke", "Register, report, rank and filter in one session", [
    "REGISTER driver=racer1 car=ae86 speed=150 angle=30 combo=3",
    "REGISTER driver=racer2 car=s15 speed=120 angle=40 combo=2",
    "REPORT",
    "LEADERBOARD top=2",
    "FILTER car=all min_score=0",
    "EXIT",
])
add("03_func_scoring_matrix", "functional", "Every car family and grade path", [
    "REGISTER driver=alpha car=ae86 speed=180 angle=35 combo=3",
    "REGISTER driver=bravo car=s15 speed=120 angle=40 combo=2",
    "REGISTER driver=charlie car=rx7 speed=90 angle=25 combo=1",
    "REPORT",
    "QUIT",
])
add("04_func_update_recompute", "functional", "Updates replace inputs and rescore", [
    "REGISTER driver=ace car=ae86 speed=100 angle=30 combo=2",
    "UPDATE driver=ace speed=200 angle=40 combo=5",
    "UPDATE driver=ace speed=0 angle=0 combo=1",
    "FILTER car=ae86 min_score=0",
    "EXIT",
])
add("05_func_remove_readd", "functional", "Remove then register the same driver again", [
    "REGISTER driver=ace car=rx7 speed=140 angle=35 combo=4",
    "REMOVE driver=ace",
    "REPORT",
    "REGISTER driver=ace car=s15 speed=90 angle=20 combo=2",
    "LEADERBOARD top=1",
    "EXIT",
])
add("06_func_rollback_chain", "functional", "Multi-step rollback across three mutations", [
    "REGISTER driver=a car=ae86 speed=100 angle=20 combo=1",
    "REGISTER driver=b car=s15 speed=120 angle=30 combo=2",
    "REGISTER driver=c car=rx7 speed=160 angle=40 combo=3",
    "ROLLBACK steps=1",
    "FILTER car=all min_score=0",
    "UPDATE driver=a speed=200 angle=45 combo=5",
    "ROLLBACK steps=2",
    "REPORT",
    "EXIT",
])
add("07_func_filter_threshold", "functional", "Car and inclusive score filtering", [
    "REGISTER driver=a car=ae86 speed=100 angle=40 combo=2",
    "REGISTER driver=b car=ae86 speed=99 angle=40 combo=2",
    "REGISTER driver=c car=rx7 speed=150 angle=50 combo=4",
    "FILTER car=ae86 min_score=8130",
    "FILTER car=all min_score=10000",
    "FILTER car=rx7 min_score=999999",
    "EXIT",
])
add("08_func_leaderboard_ties", "functional", "Top-K cut and alphabetical tie break", [
    "REGISTER driver=zed car=ae86 speed=100 angle=40 combo=2",
    "REGISTER driver=amy car=ae86 speed=100 angle=40 combo=2",
    "REGISTER driver=bob car=rx7 speed=100 angle=40 combo=3",
    "LEADERBOARD top=2",
    "LEADERBOARD top=20",
    "EXIT",
])
add("09_func_report_mixed", "functional", "Odd and even median plus grade counts", [
    "REGISTER driver=p1 car=ae86 speed=80 angle=20 combo=1",
    "REGISTER driver=p2 car=s15 speed=120 angle=35 combo=3",
    "REGISTER driver=p3 car=rx7 speed=200 angle=40 combo=5",
    "REPORT",
    "REMOVE driver=p2",
    "REPORT",
    "EXIT",
])
add("10_func_cross_state", "functional", "Duplicates, updates and history interact", [
    "REGISTER driver=x car=ae86 speed=90 angle=30 combo=2",
    "REGISTER driver=x car=rx7 speed=300 angle=90 combo=20",
    "UPDATE driver=x speed=150 angle=35 combo=4",
    "REGISTER driver=y car=s15 speed=150 angle=35 combo=4",
    "ROLLBACK steps=1",
    "FILTER car=all min_score=0",
    "REMOVE driver=y",
    "ROLLBACK steps=3",
    "LEADERBOARD top=3",
    "EXIT",
])
add("11_edge_empty", "boundary", "Empty aggregate and empty-history guards", [
    "",
    "REPORT",
    "FILTER car=all min_score=0",
    "LEADERBOARD top=20",
    "ROLLBACK steps=1",
    "",
    "EXIT",
])
add("12_edge_thresholds", "boundary", "Class and filter boundaries at 8000 and 15000", [
    "REGISTER driver=rookie car=ae86 speed=98 angle=40 combo=2",
    "REGISTER driver=pro car=ae86 speed=100 angle=40 combo=2",
    "REGISTER driver=four car=ae86 speed=100 angle=40 combo=4",
    "REGISTER driver=five car=ae86 speed=150 angle=20 combo=5",
    "FILTER car=all min_score=8130",
    "UPDATE driver=rookie speed=150 angle=20 combo=5",
    "FILTER car=all min_score=15205",
    "EXIT",
])
add("13_edge_zero_neg_extremes", "boundary", "Zero, maxima and out-of-range rejection", [
    "REGISTER driver=zero car=ae86 speed=0 angle=0 combo=1",
    "REGISTER driver=max car=rx7 speed=300 angle=90 combo=20",
    "REGISTER driver=neg car=ae86 speed=-1 angle=30 combo=2",
    "REGISTER driver=hot car=ae86 speed=301 angle=30 combo=2",
    "REGISTER driver=wide car=ae86 speed=100 angle=91 combo=2",
    "REGISTER driver=long car=ae86 speed=100 angle=30 combo=21",
    "REPORT",
    "EXIT",
])
add("14_edge_single_and_ties", "boundary", "Single record and exact score ties", [
    "REGISTER driver=only car=s15 speed=111 angle=33 combo=3",
    "REPORT",
    "REGISTER driver=zed car=ae86 speed=100 angle=40 combo=2",
    "REGISTER driver=amy car=ae86 speed=100 angle=40 combo=2",
    "LEADERBOARD top=3",
    "FILTER car=all min_score=8130",
    "EXIT",
])
add("15_cf_early_exits", "control_flow", "QUIT stops the loop before later commands", [
    "",
    "REGISTER driver=early car=ae86 speed=180 angle=45 combo=5",
    "QUIT",
    "REPORT",
    "REMOVE driver=early",
    "EXIT",
])
add("16_cf_loop_continue_break", "control_flow", "Malformed iterations continue into recovery", [
    "BOGUS",
    "REGISTER driver=x",
    "REGISTER driver=good car=rx7 speed=150 angle=35 combo=3",
    "",
    "REGISTER driver=good car=ae86 speed=100 angle=20 combo=2 extra=1",
    "UPDATE driver=good speed=200 angle=45 combo=5",
    "FILTER car=all min_score=0",
    "REMOVE driver=missing",
    "REPORT",
    "EXIT",
])
add("17_err_syntax_args", "error_handling", "Syntax and argument-shape failures", [
    "REGISTER",
    "REGISTER driver",
    "REGISTER driver=a car=ae86 speed=100 angle=30 combo=2 extra=1",
    "FILTER car=all",
    "LEADERBOARD top=0",
    "REPORT x=1",
    "WHATEVER",
    "EXIT",
])
add("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery", [
    "REGISTER driver=bad car=mustang speed=100 angle=30 combo=2",
    "REGISTER driver=bad-name car=ae86 speed=100 angle=30 combo=2",
    "REGISTER driver=neg car=ae86 speed=-5 angle=30 combo=2",
    "REGISTER driver=ace car=ae86 speed=100 angle=40 combo=2",
    "REGISTER driver=ace car=rx7 speed=100 angle=40 combo=2",
    "UPDATE driver=ghost speed=120 angle=30 combo=2",
    "REMOVE driver=ghost",
    "ROLLBACK steps=1",
    "UPDATE driver=ace speed=150 angle=20 combo=5",
    "FILTER car=ae86 min_score=8130",
    "REPORT",
    "EXIT",
])

rng = random.Random(7777)
drivers = ["d%02d" % index for index in range(40)]
cars = ["ae86", "s15", "rx7"]
stress = []
while len(stress) < 650:
    action = rng.randrange(100)
    driver = rng.choice(drivers)
    car = rng.choice(cars)
    if action < 34:
        stress.append("REGISTER driver=%s car=%s speed=%d angle=%d combo=%d" % (
            driver, car, rng.randrange(0, 301), rng.randrange(0, 91), rng.randrange(1, 21)))
    elif action < 55:
        stress.append("UPDATE driver=%s speed=%d angle=%d combo=%d" % (
            driver, rng.randrange(0, 301), rng.randrange(0, 91), rng.randrange(1, 21)))
    elif action < 66:
        stress.append("REMOVE driver=" + driver)
    elif action < 77:
        stress.append("ROLLBACK steps=" + str(rng.randrange(1, 9)))
    elif action < 87:
        stress.append("FILTER car=%s min_score=%d" % (rng.choice(cars + ["all"]), rng.randrange(0, 50000)))
    elif action < 94:
        stress.append("LEADERBOARD top=" + str(rng.randrange(1, 21)))
    elif action < 98:
        stress.append("REPORT")
    else:
        stress.append("REGISTER driver=%s car=bogus speed=999 angle=99 combo=0" % driver)
stress += ["REPORT", "LEADERBOARD top=10", "EXIT"]
add("19_stress_scale", "stress", "650 deterministic mixed commands", stress)

churn = []
for index in range(500):
    driver = rng.choice(drivers)
    code = rng.randrange(100)
    if code < 28:
        churn.append("REGISTER driver=%s car=%s speed=%d angle=%d combo=%d" % (
            driver, rng.choice(cars), rng.randrange(20, 301), rng.randrange(5, 91), rng.randrange(1, 21)))
    elif code < 52:
        churn.append("UPDATE driver=%s speed=%d angle=%d combo=%d" % (
            driver, rng.randrange(0, 301), rng.randrange(0, 91), rng.randrange(1, 21)))
    elif code < 68:
        churn.append("REMOVE driver=" + driver)
    elif code < 81:
        churn.append("ROLLBACK steps=" + str(rng.randrange(1, 6)))
    elif code < 90:
        churn.append("FILTER car=%s min_score=%d" % (rng.choice(cars + ["all"]), rng.randrange(0, 20000)))
    elif code < 97:
        churn.append("LEADERBOARD top=" + str(rng.randrange(1, 8)))
    else:
        churn.append("UPDATE driver=ghost speed=100 angle=20 combo=1")
churn += ["REPORT", "EXIT"]
add("20_stress_adversarial_churn", "stress", "500 interleaved mutations and rollbacks", churn)

CASES_DIR = BASE / "cases"
CASES_DIR.mkdir(parents=True, exist_ok=True)
manifest_cases = []
for index, (case_id, tag, description, content) in enumerate(CASES, 1):
    in_path = "cases/%s.in" % case_id
    out_path = "cases/%s.out" % case_id
    (CASES_DIR / (case_id + ".in")).write_text(content, encoding="utf-8")
    manifest_cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": in_path,
        "out_file": out_path,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
manifest = {
    "schema_version": "2.0",
    "task_id": "p073_drift_legends",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(manifest_cases), "cases")
