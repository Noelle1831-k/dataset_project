"""Deterministic high-difficulty case generator (seed 7777)."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
CASES = os.path.join(HERE, "cases")
rng = random.Random(7777)
manifest = []

CATS = ["museum", "landmark", "festival", "gallery", "heritage"]
PLACES = [("France", "Paris"), ("Japan", "Kyoto"), ("Italy", "Rome"),
          ("Egypt", "Cairo"), ("Peru", "Cusco"), ("India", "Jaipur")]

def reg(sid, place, cat, rating, cost):
    return f"REGISTER {sid} {place[0]} {place[1]} {cat} {rating} {cost}"

def add(cid, tag, lines, description):
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="ascii") as handle:
        handle.write("\n".join(lines) + "\n")
    manifest.append({"id": cid, "tag": tag, "in_file": "cases/" + cid + ".in",
                     "out_file": "cases/" + cid + ".out", "expected_exit_code": 0,
                     "timeout_ms": 2000, "description": description})

def base_sites():
    return [reg("s001", PLACES[0], "museum", 88, 25000),
            reg("s002", PLACES[1], "landmark", 92, 18000),
            reg("s003", PLACES[2], "festival", 76, 9000),
            reg("s004", PLACES[0], "gallery", 88, 12000),
            reg("s005", PLACES[3], "heritage", 65, 5000)]

add("01_smoke_basic", "smoke", base_sites() + [
    "INSPECT s001", "LEADERBOARD 3", "REPORT", "EXIT"], "register, inspect, rank and report")

add("02_smoke_workflow", "smoke", base_sites() + [
    "UPDATE s003 rating 81", "UPDATE s003 cost 7000",
    "FILTER country=France sort=rating order=desc limit=5",
    "ROLLBACK 2", "FILTER country=France", "REPORT", "QUIT"], "mixed workflow and rollback")

add("03_func_register_inspect", "functional", base_sites() + [
    "REGISTER s006 Peru Cusco museum 70 3000", "INSPECT s006", "INSPECT s004",
    "FILTER category=museum sort=id order=asc"], "register and inspect paths")

add("04_func_update_chain", "functional", base_sites() + [
    "UPDATE s001 country Italy", "UPDATE s001 city Rome", "UPDATE s001 category heritage",
    "UPDATE s001 rating 55", "UPDATE s001 cost 24000", "INSPECT s001",
    "UPDATE s002 rating 92", "INSPECT s002"], "every mutable field and same-value update")

add("05_func_remove_lookup", "functional", base_sites() + [
    "REMOVE s003", "INSPECT s003", "REMOVE s005", "LEADERBOARD 10",
    "FILTER category=festival", "REMOVE s001", "REPORT"], "remove, missing lookup and counters")

add("06_func_filter_country", "functional", base_sites() + [
    "FILTER country=France", "FILTER country=Japan category=landmark",
    "FILTER category=heritage min_rating=60", "FILTER country=Peru"], "conjunctive filters and empty result")

add("07_func_filter_sort", "functional", base_sites() + [
    "FILTER sort=cost order=asc limit=3", "FILTER sort=cost order=desc limit=3",
    "FILTER sort=id order=desc limit=4", "FILTER sort=rating order=asc min_rating=80"], "sort keys, order and limit")

add("08_func_leaderboard_ties", "functional", base_sites() + [
    "REGISTER s006 France Lyon museum 88 26000",
    "REGISTER s007 Italy Rome gallery 88 10000",
    "LEADERBOARD 6", "LEADERBOARD 2", "LEADERBOARD"], "score ties broken by rating then id")

add("09_func_rollback_chain", "functional", base_sites() + [
    "UPDATE s001 rating 10", "REMOVE s002", "UPDATE s003 cost 1",
    "ROLLBACK 1", "ROLLBACK 2", "FILTER sort=id order=asc",
    "ROLLBACK 0", "ROLLBACK 1", "INSPECT s001"], "nested rollback snapshots and no-op rollback")

add("10_func_report_math", "functional", base_sites() + [
    "REGISTER s006 Egypt Cairo festival 0 1000000",
    "REGISTER s007 India Jaipur heritage 100 0",
    "REPORT", "UPDATE s006 rating 77", "UPDATE s007 category museum", "REPORT"], "even/odd median and p90 rollups")

add("11_edge_empty", "boundary", [
    "REPORT", "FILTER", "FILTER limit=1", "LEADERBOARD", "LEADERBOARD 1",
    "INSPECT absent", "ROLLBACK", "ROLLBACK 0", "REPORT", "EXIT"], "empty registry and zero-step history")

add("12_edge_thresholds", "boundary", [
    reg("e0", PLACES[0], "museum", 0, 0), reg("e1", PLACES[0], "museum", 59, 999999),
    reg("e2", PLACES[1], "landmark", 60, 1000000), reg("e3", PLACES[1], "landmark", 61, 500000),
    reg("e4", PLACES[2], "festival", 100, 1),
    "FILTER min_rating=60", "FILTER min_rating=61", "FILTER min_rating=60 max_cost=1000000",
    "FILTER max_cost=0", "FILTER min_rating=0 max_cost=999999", "REPORT"], "exact rating/cost comparison sweeps")

add("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER x0 France Paris museum -1 10", "REGISTER x1 France Paris museum 101 10",
    "REGISTER x2 France Paris museum 10 -1", "REGISTER x3 France Paris museum 10 1000001",
    "REGISTER x4 France Paris museum 999999999999 0", "REGISTER z0 France Paris museum 0 0",
    "REGISTER z1 Japan Kyoto landmark 100 1000000", "UPDATE z0 rating -2",
    "UPDATE z0 rating 100", "UPDATE z1 cost 0", "FILTER min_rating=100",
    "LEADERBOARD 5", "REPORT"], "signed and upper-bound rejection with recovery")

add("14_edge_single_and_ties", "boundary", [
    reg("t3", PLACES[0], "museum", 50, 100), reg("t1", PLACES[1], "gallery", 50, 100),
    reg("t2", PLACES[2], "festival", 50, 100), "LEADERBOARD 3", "FILTER sort=rating",
    "UPDATE t2 rating 51", "LEADERBOARD 3", "FILTER sort=cost order=asc"], "single key ties and insertion-independent order")

add("15_cf_early_exits", "control_flow", base_sites() + [
    "FILTER country=France min_rating=80 limit=1", "EXIT", "REMOVE s001", "REPORT"],
    "guard and EXIT short-circuit stops remaining input")

add("16_cf_loop_continue_break", "control_flow", [
    "", "   ", "BOGUS", "REGISTER short France", "REGISTER g1 France Paris museum 70 100",
    "", "UPDATE g1 rating 71", "FILTER country=France min_rating=0",
    "UPDATE g1 nope 1", "UPDATE g1 category gallery", "ROLLBACK 1",
    "INSPECT g1", "REPORT", "QUIT", "REPORT"], "blank-line continue, guards and QUIT break")

add("17_err_syntax_args", "error_handling", [
    "REGISTER", "REGISTER a b c museum 1", "REGISTER a b c museum 1 2 extra",
    "REGISTER a b c musical 50 100", "REGISTER a b c museum x 100",
    "REGISTER a b c museum 50 y", "UPDATE nope rating 10", "UPDATE nope nope 10",
    "FILTER sort=name", "FILTER min_rating=-1", "FILTER min_rating=10 min_rating=20",
    "LEADERBOARD 0", "LEADERBOARD 51", "REPORT extra", "INSPECT", "NOPE", "EXIT"], "malformed command families")

add("18_err_domain_recovery", "error_handling", base_sites() + [
    "REGISTER s001 Japan Kyoto museum 50 10", "REMOVE missing",
    "ROLLBACK 99", "UPDATE s001 rating 200", "UPDATE s001 category hall",
    "UPDATE s001 cost 1234", "FILTER country=France min_rating=88",
    "ROLLBACK 1", "REPORT", "LEADERBOARD 3"], "domain failures followed by valid recovery")

lines = []
active = []
for i in range(100):
    sid = "p%03d" % i
    place = PLACES[i % len(PLACES)]
    cat = CATS[i % len(CATS)]
    rating = rng.randint(0, 100)
    cost = rng.randint(0, 1000000)
    lines.append(reg(sid, place, cat, rating, cost))
    active.append(sid)
for step in range(500):
    mode = step % 20
    sid = active[rng.randrange(len(active))] if active else "p000"
    if mode in (1, 4, 7, 10, 13, 16):
        field = ("rating", "cost", "category", "city")[step % 4]
        if field == "rating":
            value = str(rng.randint(0, 100))
        elif field == "cost":
            value = str(rng.randint(0, 1000000))
        elif field == "category":
            value = CATS[rng.randrange(len(CATS))]
        else:
            value = PLACES[rng.randrange(len(PLACES))][1]
        lines.append(f"UPDATE {sid} {field} {value}")
    elif mode in (2, 8, 14):
        cat = CATS[rng.randrange(len(CATS))]
        lines.append(f"FILTER category={cat} sort=cost order=asc limit=12")
    elif mode in (3, 9, 15):
        lines.append("LEADERBOARD %d" % rng.randint(1, 10))
    elif mode in (5, 11, 17):
        lines.append("INSPECT " + active[rng.randrange(len(active))])
    elif mode in (6, 12, 18):
        lines.append("REPORT")
    else:
        lines.append("ROLLBACK %d" % rng.randint(0, 2))
lines += ["FILTER sort=id order=asc min_rating=50 limit=20", "REPORT", "EXIT"]
add("19_stress_scale", "stress", lines, "640+ deterministic register/update/filter/report commands")

churn = [reg("c%03d" % i, PLACES[i % 6], CATS[i % 5], rng.randint(1, 99), rng.randint(0, 900000))
         for i in range(12)]
ids = ["c%03d" % i for i in range(12)]
for step in range(300):
    sid = ids[rng.randrange(len(ids))]
    kind = step % 9
    if kind == 0:
        new_id = "c%03d" % (100 + step // 3)
        churn.append(reg(new_id, PLACES[step % 6], CATS[step % 5], rng.randint(0, 100), rng.randint(0, 1000000)))
        ids.append(new_id)
    elif kind in (1, 4, 7):
        churn.append(f"UPDATE {sid} rating {rng.randint(0, 100)}")
    elif kind == 2:
        churn.append(f"REMOVE {sid}")
    elif kind == 3:
        churn.append("ROLLBACK %d" % rng.randint(1, 3))
    elif kind == 5:
        churn.append("FILTER sort=rating order=desc limit=10")
    elif kind == 6:
        churn.append("LEADERBOARD 5")
    else:
        churn.append("REPORT")
churn += ["FILTER sort=id order=asc limit=25", "REPORT", "EXIT"]
add("20_stress_adversarial_churn", "stress", churn, "interleaved create/update/remove/rollback/query churn")

with open(os.path.join(HERE, "manifest.json"), "w", encoding="ascii") as handle:
    json.dump({"schema_version": "2.0", "task_id": "p485_culture_journey_planner",
               "default_timeout_ms": 2000, "float_tol": None,
               "cases": manifest}, handle, indent=2)
    handle.write("\n")
print("generated", len(manifest), "cases")
