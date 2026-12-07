#!/usr/bin/env python3
"""Generate the deterministic City Mapper conformance corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
ENTRIES = []


def add(case_id, tag, body, description):
    """Write one input file and append its manifest metadata."""
    assert not any(entry["id"] == case_id for entry in ENTRIES)
    if not body or body[-1] not in ("EXIT", "QUIT"):
        body = list(body) + ["EXIT"]
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / (case_id + ".in")).write_text("\n".join(body) + "\n", encoding="utf-8")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def station(sid, zone=1, hub=0):
    return "REGISTER entity=station id=%s zone=%d hub=%d" % (sid, zone, hub)


def route(rid, src, dst, mode, minutes, distance, fare, emission, traffic=0):
    return ("REGISTER entity=route id=%s from=%s to=%s mode=%s minutes=%d "
            "distance=%d fare=%d emission=%d traffic=%d" %
            (rid, src, dst, mode, minutes, distance, fare, emission, traffic))


# --- smoke ----------------------------------------------------------------
add("01_smoke_basic", "smoke", [
    "",
    station("S1", 1, 0), station("S2", 2, 1),
    route("R1", "S1", "S2", "bus", 18, 4200, 250, 600, 300),
    "PLAN from=S1 to=S2 preference=fast",
    "FILTER limit=2",
    "REPORT scope=network",
    "EXIT",
], "Minimal station/route registration, plan, filter, report, and exit.")

add("02_smoke_workflow", "smoke", [
    station("A", 1, 0), station("B", 2, 0),
    route("AB", "A", "B", "rail", 12, 3000, 180, 400),
    "UPDATE id=AB minutes=15 status=closed",
    "FILTER status=closed",
    "UPDATE id=AB status=open traffic=1000",
    "PLAN from=A to=B preference=green",
    "ROLLBACK steps=1",
    "PLAN from=A to=B preference=green",
    "QUIT",
], "Mutation, status filtering, planning, snapshot rollback, and quit.")

# --- functional -----------------------------------------------------------
add("03_func_register_update", "functional", [
    station("S1", 1, 0), station("S2", 3, 1), station("S3", 5, 0),
    route("R1", "S1", "S2", "bus", 25, 5000, 250, 700),
    "UPDATE id=R1 minutes=12 traffic=250 status=closed fare=300 distance=4000 emission=200",
    "FILTER id=R1",
    "UPDATE id=R1 status=open",
    "FILTER id=R1 sort=fare",
    "UPDATE id=R1 emission=999",
], "Registration followed by every mutable route field and canonical filters.")

add("04_func_remove_cascade", "functional", [
    station("S1"), station("S2"), station("S3"), station("S4"),
    route("R1", "S1", "S2", "walk", 9, 900, 0, 10),
    route("R2", "S2", "S3", "bus", 14, 2200, 120, 300),
    route("R3", "S3", "S4", "rail", 8, 1800, 200, 250),
    "REMOVE id=S2",
    "FILTER",
    "REPORT scope=network",
    "ROLLBACK steps=1",
    "FILTER",
    "REPORT scope=network",
], "Station removal cascades incident routes and rollback restores them.")

add("05_func_route_modes", "functional", [
    station("S1"), station("S2"),
    route("RW", "S1", "S2", "walk", 40, 2500, 0, 50),
    route("RC", "S1", "S2", "cycle", 20, 3000, 0, 20),
    route("RB", "S1", "S2", "bus", 15, 4500, 220, 500),
    route("RR", "S1", "S2", "rail", 8, 5200, 400, 300),
    "FILTER mode=walk",
    "FILTER mode=cycle sort=distance",
    "FILTER mode=bus sort=minutes",
    "FILTER mode=rail sort=fare order=desc",
    "REPORT mode=bus",
    "PLAN from=S1 to=S2 preference=cheap",
], "All four modes, mode filters, and a zero-fare cheapest path.")

add("06_func_filter_sort", "functional", [
    station("S1"), station("S2"), station("S3"), station("S4"),
    route("R01", "S1", "S2", "bus", 20, 4000, 500, 800),
    route("R02", "S1", "S3", "rail", 20, 9000, 100, 400),
    route("R03", "S2", "S4", "bus", 35, 6000, 50, 900),
    route("R04", "S3", "S4", "walk", 20, 1000, 0, 0),
    route("R05", "S1", "S4", "cycle", 45, 8000, 30, 100),
    "FILTER sort=fare limit=3",
    "FILTER sort=minutes order=desc limit=4",
    "FILTER min_minutes=20 max_minutes=20 sort=id",
    "FILTER min_fare=50 max_fare=500 sort=distance order=desc",
], "Stable multi-key sort, descending order, ranges, and top-K truncation.")

add("07_func_plan_preferences", "functional", [
    station("S1"), station("S2"), station("S3"), station("S4"),
    route("R_fast1", "S1", "S2", "bus", 10, 2000, 800, 2000),
    route("R_fast2", "S2", "S4", "rail", 20, 6000, 400, 600),
    route("R_cheap1", "S1", "S3", "bus", 30, 8000, 100, 5000),
    route("R_cheap2", "S3", "S4", "rail", 10, 5000, 500, 100),
    route("R_green", "S1", "S4", "cycle", 50, 9000, 300, 50),
    "PLAN from=S1 to=S4 preference=fast",
    "PLAN from=S1 to=S4 preference=cheap",
    "PLAN from=S1 to=S4 preference=green",
    "UPDATE id=R_fast2 status=closed",
    "PLAN from=S1 to=S4 preference=fast",
], "Three preference objectives and replanning after a route closure.")

add("08_func_report_metrics", "functional", [
    station("S1"), station("S2"), station("S3"), station("S4"),
    route("M1", "S1", "S2", "bus", 10, 1000, 100, 200),
    route("M2", "S1", "S3", "rail", 20, 2000, 200, 300),
    route("M3", "S2", "S4", "walk", 31, 3000, 0, 50),
    route("M4", "S3", "S4", "cycle", 50, 4000, 50, 100),
    "REPORT scope=network",
    "REPORT mode=rail",
    "REPORT sort=minutes limit=3",
    "REPORT min_minutes=21 max_minutes=50",
], "Integer mean, lower median, nearest-rank p90, totals, and filtered reports.")

add("09_func_rollback_chain", "functional", [
    station("S1"), station("S2"), station("S3"),
    route("R1", "S1", "S2", "bus", 10, 1000, 100, 100),
    route("R2", "S2", "S3", "rail", 10, 2000, 200, 200),
    "UPDATE id=R1 minutes=30",
    "REMOVE id=R1",
    "ROLLBACK steps=1",
    "FILTER id=R1",
    "ROLLBACK steps=2",
    "FILTER",
    "ROLLBACK steps=5",
    "REPORT scope=network",
    "ROLLBACK steps=1",
], "Rollback chain restores update, route, and eventually the empty network.")

add("10_func_cross_state", "functional", [
    station("S1", 2, 0), station("S2", 4, 1), station("S3", 6, 0),
    route("X1", "S1", "S2", "bus", 14, 3100, 210, 330),
    route("X2", "S2", "S3", "rail", 9, 2900, 350, 120),
    "UPDATE id=X1 traffic=1200 fare=180",
    "PLAN from=S1 to=S3 preference=fast",
    "REPORT scope=network",
    "UPDATE id=X2 status=closed",
    "FILTER status=open sort=fare",
    "ROLLBACK steps=2",
    "PLAN from=S1 to=S3 preference=cheap",
    "REPORT mode=rail",
], "Cross-command state, traffic arithmetic, closure, and two-step recovery.")

# --- boundary -------------------------------------------------------------
add("11_edge_empty", "boundary", [
    "",
    "FILTER",
    "REPORT",
    "PLAN from=NOPE to=ALSO preference=fast",
    "ROLLBACK steps=1",
    "REMOVE id=GHOST",
    "FILTER limit=1",
    "EXIT",
], "Empty registry queries and missing-entity operations remain graceful.")

add("12_edge_thresholds", "boundary", [
    station("T1", 1, 0), station("T2", 10, 1),
    route("TMIN", "T1", "T2", "walk", 1, 1, 0, 0, 5000),
    route("TMAX", "T2", "T1", "rail", 1440, 100000, 100000, 100000, 0),
    "FILTER min_minutes=1440 max_minutes=1440",
    "FILTER min_fare=0 max_fare=0",
    "FILTER min_minutes=1 max_minutes=1",
    "UPDATE id=TMIN minutes=2 traffic=0",
    "FILTER min_minutes=2 max_minutes=2",
    "PLAN from=T1 to=T2 preference=fast",
    "REGISTER entity=route id=BAD0 from=T1 to=T2 mode=bus minutes=0 distance=2 fare=0 emission=0",
    "REGISTER entity=route id=BAD1 from=T1 to=T2 mode=bus minutes=1441 distance=2 fare=0 emission=0",
], "Inclusive range boundaries plus minute, traffic, fare, and zone limits.")

add("13_edge_zero_neg_extremes", "boundary", [
    station("S1", 10, 1), station("S2", 1, 0),
    route("RZ", "S1", "S2", "cycle", 1, 1, 0, 0, 0),
    route("RNA", "S2", "S1", "walk", 2, 2, 10, 10, 1),
    "REGISTER entity=route id=NEG from=S1 to=S2 mode=bus minutes=-5 distance=3 fare=0 emission=0",
    "REGISTER entity=route id=LOOP from=S1 to=S1 mode=bus minutes=5 distance=3 fare=0 emission=0",
    "UPDATE id=RZ traffic=-1",
    "UPDATE id=RZ fare=999999999999999",
    "REGISTER entity=station id=S3 zone=-2 hub=0",
    "REGISTER entity=station id=S4 zone=9 hub=7",
    "FILTER min_fare=0 max_fare=0 sort=id",
    "PLAN from=S1 to=S2 preference=green",
], "Zero-valued metrics are legal while negatives, loops, and extremes fail.")

add("14_edge_single_and_ties", "boundary", [
    station("S1"), station("S2"), station("S3"),
    "PLAN from=S1 to=S1 preference=cheap",
    route("R1", "S1", "S2", "bus", 12, 3000, 90, 100),
    route("R2", "S1", "S3", "rail", 12, 3000, 90, 100),
    "FILTER sort=minutes limit=1",
    "FILTER sort=minutes order=desc limit=2",
    "FILTER sort=id order=desc limit=1",
    "REPORT sort=minutes limit=1",
    "PLAN from=S1 to=S3 preference=cheap",
], "Single-node planning and deterministic id tie-breaks for equal routes.")

# --- control flow ---------------------------------------------------------
add("15_cf_early_exits", "control_flow", [
    "",
    "FILTER",
    "NOPE",
    "REGISTER entity=station id=E1 zone=1 hub=0",
    "FILTER id=E1",
    "REPORT",
    "ROLLBACK steps=1",
    "PLAN from=E1 to=E1 preference=fast",
    "REPORT scope=network",
], "Blank lines, unknown verbs, and an immediate single-node plan branch.")

add("16_cf_loop_continue_break", "control_flow", [
    "",
    "FILTER id=NONE",
    "FILTER mode=bus from=S9 to=S8 id=ABSENT",
    "FILTER min_minutes=1440 max_minutes=1",
    station("S1"), station("S2"), station("S3"),
    route("C1", "S1", "S2", "bus", 10, 1000, 100, 100),
    route("C2", "S1", "S3", "bus", 20, 2000, 50, 200),
    route("C3", "S2", "S3", "rail", 15, 1500, 150, 50),
    "FILTER mode=bus sort=minutes limit=1",
    "FILTER mode=rail min_fare=1 max_fare=200",
    "FILTER id=GHOST mode=rail from=S2 to=S3",
    "FILTER limit=0",
    "FILTER limit=2",
    "QUIT",
], "Short-circuit predicates, invalid guards, continue paths, and bounded loops.")

# --- error handling -------------------------------------------------------
add("17_err_syntax_args", "error_handling", [
    "register entity=station id=S1 zone=1 hub=0",
    "REGISTER entity=station id=S1 zone=1 hub",
    "REGISTER entity=station id=S1 zone=1 hub=0 hub=1",
    "REGISTER entity=station id=S1 zone=1 hub=0 extra=9",
    "REGISTER entity=station id=S1 zone=2x hub=0",
    station("S1"), station("S2"),
    "FILTER sort=warp",
    "FILTER min_minutes=0",
    "PLAN from=S1 to=S2 preference=teleport",
    "UPDATE id=R1",
    "FILTER limit=1",
], "Malformed keys, duplicates, bad numbers, unknown enums, then recovery.")

add("18_err_domain_recovery", "error_handling", [
    station("S1"), station("S2"), station("S3"),
    route("R1", "S1", "S2", "bus", 10, 1000, 100, 100),
    "REGISTER entity=route id=R1 from=S1 to=S2 mode=bus minutes=10 distance=1000 fare=100 emission=100",
    "REGISTER entity=route id=R2 from=S2 to=S9 mode=rail minutes=10 distance=1000 fare=100 emission=100",
    "UPDATE id=MISSING minutes=3",
    "REMOVE id=MISSING",
    "ROLLBACK steps=9",
    "PLAN from=S1 to=S3 preference=fast",
    "REGISTER entity=route id=R3 from=S2 to=S3 mode=walk minutes=7 distance=500 fare=0 emission=0",
    "PLAN from=S1 to=S3 preference=cheap",
    "FILTER",
], "Duplicate, missing endpoint, missing id, empty journal, and no-route recovery.")

# --- stress ---------------------------------------------------------------
scale = [station("S%02d" % index, 1 + index % 10, index % 2) for index in range(1, 21)]
for index in range(80):
    src = 1 + index % 20
    dst = 1 + (index * 3 + 1) % 20
    if src == dst:
        dst = 1 + dst % 20
    scale.append(route("SR%04d" % (index + 1), "S%02d" % src, "S%02d" % dst,
                       ("walk", "cycle", "bus", "rail")[index % 4],
                       1 + index % 90, 100 + index % 9000,
                       index % 600, index % 1000, (index * 37) % 5001))
for step in range(600):
    kind = step % 10
    if kind < 4:
        rid = "SR%04d" % RNG.randint(1, 80)
        field, value = RNG.choice([("minutes", RNG.randint(1, 120)),
                                   ("traffic", RNG.randint(0, 5000)),
                                   ("fare", RNG.randint(0, 700)),
                                   ("status", RNG.choice(["open", "closed"]))])
        scale.append("UPDATE id=%s %s=%s" % (rid, field, value))
    elif kind < 7:
        scale.append("FILTER mode=%s sort=%s limit=%d" % (
            RNG.choice(["walk", "cycle", "bus", "rail"]),
            RNG.choice(["minutes", "fare", "distance", "id"]), RNG.randint(1, 5)))
    elif kind == 7:
        scale.append("REPORT sort=minutes limit=%d" % RNG.randint(1, 20))
    elif kind == 8:
        scale.append("PLAN from=S%02d to=S%02d preference=%s" % (
            RNG.randint(1, 20), RNG.randint(1, 20), RNG.choice(["fast", "cheap", "green"])))
    else:
        scale.append("ROLLBACK steps=%d" % RNG.randint(1, 4))
scale.append("REPORT scope=network")
assert 500 <= len(scale) <= 800
add("19_stress_scale", "stress", scale,
    "A deterministic 700-command network with updates, filters, plans, and reports.")

churn = [station("C%02d" % index) for index in range(1, 13)]
for index in range(24):
    churn.append(route("CR%04d" % (index + 1), "C%02d" % (1 + index % 12),
                       "C%02d" % (1 + (index * 5 + 2) % 12),
                       ("walk", "cycle", "bus", "rail")[index % 4],
                       5 + index, 1000 + index * 13, index * 7, index * 11))
next_route = 25
for step in range(300):
    kind = step % 6
    if kind == 0:
        src = RNG.randint(1, 12)
        dst = RNG.randint(1, 12)
        if src == dst:
            dst = 1 + dst % 12
        churn.append(route("CR%04d" % next_route, "C%02d" % src, "C%02d" % dst,
                           RNG.choice(["walk", "cycle", "bus", "rail"]),
                           RNG.randint(1, 60), RNG.randint(1, 9000),
                           RNG.randint(0, 500), RNG.randint(0, 800), RNG.randint(0, 5000)))
        next_route += 1
    elif kind == 1:
        churn.append("UPDATE id=CR%04d minutes=%d traffic=%d" %
                     (RNG.randint(1, next_route - 1), RNG.randint(1, 90), RNG.randint(0, 5000)))
    elif kind == 2:
        churn.append("REMOVE id=CR%04d" % RNG.randint(1, next_route - 1))
    elif kind == 3:
        churn.append("ROLLBACK steps=%d" % RNG.randint(1, 4))
    elif kind == 4:
        churn.append("FILTER status=%s sort=%s limit=3" % (
            RNG.choice(["open", "closed"]), RNG.choice(["id", "fare", "minutes"])))
    else:
        churn.append("PLAN from=C%02d to=C%02d preference=%s" % (
            RNG.randint(1, 12), RNG.randint(1, 12), RNG.choice(["fast", "cheap", "green"])))
churn.append("REPORT scope=network")
add("20_stress_adversarial_churn", "stress", churn,
    "Interleaved create/update/remove/rollback/query churn with revived ids.")

assert len(ENTRIES) == 20
manifest = {
    "schema_version": "2.0",
    "task_id": "p203_city_mapper",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(ENTRIES), "cases")
print("tags", sorted({entry["tag"] for entry in ENTRIES}))
