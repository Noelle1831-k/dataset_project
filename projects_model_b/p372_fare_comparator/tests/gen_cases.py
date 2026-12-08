#!/usr/bin/env python3
"""Generate deterministic Model-B fare comparator cases and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def add(case_id, tag, description, lines):
    """Write one input file and return its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    body = "\n".join(lines) + "\n"
    path = CASES / (case_id + ".in")
    path.write_text(body, encoding="utf-8")
    return {
        "id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    }


def registration(ident, mode, base, km, minute):
    return "REGISTER provider=%s mode=%s base=%d km=%d min=%d" % (
        ident, mode, base, km, minute)


CASES_LIST = []
CASES_LIST.append(add("01_smoke_basic", "smoke", "basic registration and quote", [
    registration("alpha", "taxi", 200, 100, 50),
    registration("beta", "rideshare", 100, 80, 40),
    "QUOTE route=r1 distance_m=5000 duration_s=600",
    "FILTER mode=taxi max_fare=2000",
    "REPORT",
]))
CASES_LIST.append(add("02_smoke_workflow", "smoke", "multi-command workflow", [
    registration("bus1", "bus", 50, 30, 10),
    registration("rail1", "rail", 80, 40, 20),
    registration("cab1", "taxi", 150, 90, 45),
    "UPDATE provider=rail1 discount=500",
    "QUOTE route=city distance_m=12000 duration_s=1800",
    "LEADERBOARD k=3",
    "ROLLBACK steps=1",
    "REPORT",
]))

CASES_LIST.append(add("03_func_register_update", "functional", "registration modes and updates", [
    registration("busA", "bus", 40, 20, 8),
    registration("railA", "rail", 70, 35, 15),
    registration("taxiA", "taxi", 180, 110, 55),
    registration("shareA", "rideshare", 120, 70, 30),
    "UPDATE provider=busA discount=250",
    "UPDATE provider=taxiA discount=1200",
    "UPDATE provider=missing discount=100",
    "FILTER mode=bus max_fare=10000",
    "REPORT",
]))
CASES_LIST.append(add("04_func_quote_tiebreak", "functional", "identical fare tie broken by id", [
    registration("zeta", "rideshare", 100, 50, 20),
    registration("alpha", "rideshare", 100, 50, 20),
    registration("mid", "taxi", 100, 50, 20),
    "QUOTE route=tie distance_m=2000 duration_s=120",
    "LEADERBOARD k=3",
    "FILTER mode=rideshare max_fare=10000",
]))
CASES_LIST.append(add("05_func_filter_modes", "functional", "mode and fare inclusive filter", [
    registration("busB", "bus", 30, 10, 5),
    registration("railB", "rail", 60, 50, 20),
    registration("taxiB", "taxi", 90, 100, 40),
    "QUOTE route=a distance_m=10000 duration_s=900",
    "QUOTE route=b distance_m=2500 duration_s=300",
    "UPDATE provider=taxiB discount=3000",
    "QUOTE route=c distance_m=1000 duration_s=60",
    "FILTER mode=bus max_fare=160",
    "FILTER mode=taxi max_fare=300",
    "FILTER mode=rail max_fare=0",
]))
CASES_LIST.append(add("06_func_leaderboard", "functional", "win aggregation and k cutoff", [
    registration("aa", "bus", 20, 20, 10),
    registration("bb", "rail", 40, 30, 15),
    registration("cc", "taxi", 80, 50, 25),
    "QUOTE route=r1 distance_m=1000 duration_s=60",
    "QUOTE route=r2 distance_m=2000 duration_s=120",
    "UPDATE provider=cc discount=4000",
    "QUOTE route=r3 distance_m=3000 duration_s=180",
    "LEADERBOARD k=1",
    "LEADERBOARD k=20",
]))
CASES_LIST.append(add("07_func_rollback_update", "functional", "promotion rollback chain", [
    registration("one", "taxi", 100, 50, 20),
    registration("two", "rideshare", 90, 45, 18),
    "UPDATE provider=one discount=1000",
    "UPDATE provider=one discount=2500",
    "UPDATE provider=two discount=500",
    "QUOTE route=r distance_m=4000 duration_s=600",
    "ROLLBACK steps=1",
    "QUOTE route=r distance_m=4000 duration_s=600",
    "ROLLBACK steps=2",
    "QUOTE route=r distance_m=4000 duration_s=600",
]))
CASES_LIST.append(add("08_func_rollback_quote", "functional", "quote batch rollback and replay", [
    registration("p1", "bus", 10, 10, 5),
    registration("p2", "rail", 20, 20, 10),
    "QUOTE route=x distance_m=1000 duration_s=60",
    "QUOTE route=y distance_m=2000 duration_s=120",
    "ROLLBACK steps=1",
    "FILTER mode=bus max_fare=10000",
    "ROLLBACK steps=1",
    "REPORT",
    "ROLLBACK steps=1",
    "REPORT",
]))
CASES_LIST.append(add("09_func_report_stats", "functional", "integer mean median percentile", [
    registration("m1", "bus", 10, 11, 3),
    registration("m2", "rail", 21, 13, 7),
    "QUOTE route=q1 distance_m=1000 duration_s=60",
    "QUOTE route=q1 distance_m=2000 duration_s=120",
    "QUOTE route=q2 distance_m=3000 duration_s=180",
    "UPDATE provider=m1 discount=700",
    "QUOTE route=q3 distance_m=4000 duration_s=240",
    "REPORT",
]))
CASES_LIST.append(add("10_func_cross_state", "functional", "providers, filters and undo interact", [
    registration("a1", "taxi", 50, 60, 25),
    "QUOTE route=first distance_m=6000 duration_s=720",
    registration("b1", "bus", 10, 5, 2),
    "QUOTE route=second distance_m=3000 duration_s=300",
    "UPDATE provider=a1 discount=9000",
    "FILTER mode=taxi max_fare=100000",
    "ROLLBACK steps=2",
    "LEADERBOARD k=5",
    "REPORT",
    "QUOTE route=third distance_m=1000 duration_s=60",
]))

CASES_LIST.append(add("11_edge_empty", "boundary", "empty-state commands", [
    "FILTER mode=bus max_fare=0",
    "LEADERBOARD k=1",
    "REPORT",
    "QUOTE route=none distance_m=1 duration_s=1",
    "ROLLBACK steps=1",
    "REPORT",
]))
CASES_LIST.append(add("12_edge_thresholds", "boundary", "inclusive and exact bounds", [
    registration("limit", "taxi", 100, 100, 60),
    "UPDATE provider=limit discount=9000",
    "QUOTE route=max distance_m=1000000 duration_s=86400",
    "FILTER mode=taxi max_fare=100000000",
    "UPDATE provider=limit discount=0",
    "QUOTE route=exact distance_m=1000 duration_s=60",
    "FILTER mode=taxi max_fare=260",
    "FILTER mode=taxi max_fare=259",
    "ROLLBACK steps=1000",
]))
CASES_LIST.append(add("13_edge_zero_neg_extremes", "boundary", "zero tariffs and invalid negatives", [
    registration("free", "bus", 0, 0, 0),
    "UPDATE provider=free discount=9000",
    "QUOTE route=zero distance_m=1 duration_s=1",
    registration("neg", "rail", -1, 0, 0),
    registration("big", "taxi", 100000001, 0, 0),
    "UPDATE provider=free discount=9001",
    "QUOTE route=bad distance_m=-1 duration_s=1",
    "QUOTE route=bad2 distance_m=1 duration_s=0",
    "FILTER mode=bus max_fare=-5",
    "REPORT",
]))
CASES_LIST.append(add("14_edge_single_and_ties", "boundary", "single provider repeated ties", [
    registration("only", "rail", 25, 10, 5),
    "QUOTE route=t1 distance_m=1000 duration_s=60",
    "QUOTE route=t2 distance_m=1000 duration_s=60",
    "QUOTE route=t3 distance_m=1000 duration_s=60",
    "LEADERBOARD k=1",
    "FILTER mode=rail max_fare=40",
    "ROLLBACK steps=2",
    "LEADERBOARD k=20",
]))

CASES_LIST.append(add("15_cf_early_exits", "control_flow", "exit token short-circuits trailing errors", [
    registration("stop", "bus", 12, 8, 3),
    "REPORT",
    "EXIT",
    "THIS IS INVALID",
    "QUOTE route=never distance_m=1 duration_s=1",
]))
CASES_LIST.append(add("16_cf_loop_continue_break", "control_flow", "blank lines, guard recovery and repeated scans", [
    "", "   ",
    "BOGUS command=value",
    registration("loop", "rideshare", 30, 15, 9),
    "BOGUS",
    "QUOTE route=a distance_m=1000 duration_s=60",
    "LEADERBOARD k=1",
    "UPDATE provider=loop discount=1000",
    "QUOTE route=b distance_m=5000 duration_s=300",
    "FILTER mode=rideshare max_fare=46",
    "REPORT",
    "QUIT",
    "IMPOSSIBLE",
]))

CASES_LIST.append(add("17_err_syntax_args", "error_handling", "syntax, type and argument errors with recovery", [
    "REGISTER provider=x mode=taxi",
    "REGISTER provider=y mode=boat base=1 km=1 min=1",
    "REGISTER provider=z mode=bus base=ten km=1 min=1",
    "REGISTER provider=dup mode=bus base=1 km=1 min=1 extra=2",
    registration("ok1", "bus", 10, 10, 10),
    "UPDATE provider=ok1",
    "UPDATE provider=ok1 discount=fast",
    "QUOTE route=r distance_m=1000 duration_s=60 extra=1",
    "FILTER mode=bus max_fare=",
    "LEADERBOARD k=0",
    "ROLLBACK steps=abc",
    "REPORT extra=1",
    "QUOTE route=recover distance_m=1000 duration_s=60",
    "REPORT",
]))
CASES_LIST.append(add("18_err_domain_recovery", "error_handling", "domain errors followed by valid state changes", [
    registration("d1", "bus", 5, 5, 5),
    registration("d1", "taxi", 9, 9, 9),
    "UPDATE provider=ghost discount=100",
    "QUOTE route=a distance_m=1000 duration_s=60",
    "UPDATE provider=d1 discount=9000",
    "QUOTE route=a distance_m=1000 duration_s=60",
    "ROLLBACK steps=1",
    "ROLLBACK steps=1",
    "ROLLBACK steps=1",
    "REGISTER provider=d2 mode=rail base=20 km=20 min=20",
    "UPDATE provider=d2 discount=500",
    "QUOTE route=recovered distance_m=2000 duration_s=120",
    "REPORT",
]))

scale = [registration("s%d" % i, ("bus", "rail", "taxi", "rideshare")[i % 4],
                    20 + i * 7, 10 + i * 3, 5 + i * 2) for i in range(6)]
for step in range(300):
    route = "r" + str(RNG.randint(1, 12))
    scale.append("QUOTE route=%s distance_m=%d duration_s=%d" % (
        route, RNG.randint(200, 20000), RNG.randint(30, 3600)))
    if step % 3 == 0:
        scale.append("UPDATE provider=s%d discount=%d" % (step % 6, RNG.choice([0, 250, 1000, 3000])))
    if step % 10 == 0:
        scale.append("LEADERBOARD k=6")
    if step % 25 == 0:
        scale.append("REPORT")
    if step % 50 == 0:
        scale.append("ROLLBACK steps=2")
CASES_LIST.append(add("19_stress_scale", "stress", "650-command deterministic scale run", scale))

churn = [registration("c%d" % i, ("bus", "rail", "taxi", "rideshare")[i % 4],
                     30 + i * 5, 15 + i * 2, 8 + i) for i in range(4)]
for cycle in range(240):
    churn.append("QUOTE route=cycle%d distance_m=%d duration_s=%d" % (
        cycle % 9, 500 + (cycle * 37) % 8000, 60 + (cycle * 11) % 900))
    churn.append("UPDATE provider=c%d discount=%d" % (
        RNG.randint(0, 3), RNG.choice([0, 100, 900, 1500, 4000])))
    churn.append("ROLLBACK steps=1")
    if cycle % 8 == 0:
        churn.append("FILTER mode=taxi max_fare=%d" % RNG.choice([200, 500, 900]))
    if cycle % 20 == 0:
        churn.append("LEADERBOARD k=4")
    if cycle % 40 == 0:
        churn.append("REPORT")
CASES_LIST.append(add("20_stress_adversarial_churn", "stress", "interleaved quote/update/rollback churn", churn))

MANIFEST = {"schema_version": "2.0", "task_id": "p372_fare_comparator",
            "default_timeout_ms": 2000, "float_tol": None, "cases": CASES_LIST}
(ROOT / "manifest.json").write_text(json.dumps(MANIFEST, indent=2) + "\n", encoding="utf-8")
print("generated", len(CASES_LIST), "cases")
