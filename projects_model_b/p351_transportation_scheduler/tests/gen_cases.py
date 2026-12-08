"""Deterministic case generator for the transportation scheduler."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES.mkdir(exist_ok=True)
MANIFEST = []


def emit(case_id, tag, commands, description):
    """Write one .in file and append its manifest entry."""
    path = CASES / f"{case_id}.in"
    path.write_text("\n".join(commands) + ("\n" if commands else ""), encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def register(tid, origin, dest, mode, distance, duration, cost, seats=20):
    return (
        f"REGISTER id={tid} origin={origin} destination={dest} mode={mode} "
        f"distance_m={distance} duration_min={duration} cost_cents={cost} seats={seats}"
    )


emit("01_smoke_basic", "smoke", [
    register("b1", "station", "office", "bus", 4200, 18, 175, 42),
    "FILTER mode=bus",
    "PLAN origin=station destination=office max_duration=25 budget_cents=200",
    "REPORT",
    "EXIT",
], "Register, filter, plan, report, and exit.")

emit("02_smoke_workflow", "smoke", [
    register("w1", "home", "clinic", "walk", 900, 12, 0),
    register("w2", "home", "clinic", "car", 1200, 6, 350),
    "UPDATE id=w1 seats=1",
    "FILTER origin=home destination=clinic",
    "REMOVE id=w2",
    "ROLLBACK steps=2",
    "REPORT",
    "QUIT",
], "Cross-command state, update, remove, rollback, and quit.")

emit("03_func_register_filter", "functional", [
    register("f01", "alpha", "beta", "bus", 7000, 24, 280),
    register("f02", "alpha", "beta", "rail", 6500, 21, 450),
    register("f03", "alpha", "beta", "car", 8000, 17, 900),
    register("f04", "beta", "gamma", "walk", 1500, 19, 0),
    "FILTER origin=alpha destination=beta max_duration=22",
    "FILTER mode=walk",
    "FILTER max_cost=300",
], "Register and every FILTER predicate combination.")

emit("04_func_update_plan", "functional", [
    register("u1", "depot", "port", "bus", 5000, 30, 250),
    register("u2", "depot", "port", "rail", 5000, 26, 600),
    register("u3", "depot", "port", "car", 5000, 18, 1200),
    "UPDATE id=u2 duration_min=31 cost_cents=250 seats=90",
    "UPDATE id=u3 duration_min=40",
    "PLAN origin=depot destination=port max_duration=45 budget_cents=700",
    "PLAN origin=depot destination=port max_duration=30 budget_cents=700",
    "FILTER max_duration=31",
], "Update multiple fields then plan under alternate bounds.")

emit("05_func_remove_rollback", "functional", [
    register("r1", "x", "y", "bus", 100, 9, 50),
    register("r2", "x", "y", "walk", 80, 15, 0),
    "REMOVE id=r1",
    "FILTER",
    "ROLLBACK steps=1",
    "FILTER",
    "REMOVE id=r2",
    "ROLLBACK steps=1",
    "REPORT mode=walk",
], "Remove followed by immediate rollback replay.")

emit("06_func_report_stats", "functional", [
    register("m1", "a", "b", "bus", 1000, 10, 100),
    register("m2", "a", "b", "bus", 2000, 20, 200),
    register("m3", "a", "b", "car", 3000, 30, 900),
    register("m4", "a", "b", "rail", 4000, 40, 400),
    register("m5", "a", "b", "walk", 5000, 50, 0),
    "REPORT",
    "REPORT mode=bus",
    "REPORT mode=car",
], "Odd-count totals, mean, lower median, p90, outlier, and mode counts.")

emit("07_func_mode_filter", "functional", [
    register("c1", "town", "airport", "car", 22000, 25, 1100, 4),
    register("c2", "town", "airport", "bus", 24000, 48, 300, 50),
    register("c3", "town", "airport", "rail", 20000, 37, 700, 120),
    register("c4", "town", "airport", "walk", 19000, 240, 0),
    "FILTER mode=rail",
    "FILTER mode=car origin=town destination=airport",
    "FILTER max_cost=700 max_duration=48",
], "Mode-specific and compound predicates.")

emit("08_func_sort_ties", "functional", [
    register("s3", "p", "q", "bus", 100, 20, 100),
    register("s1", "p", "q", "bus", 100, 20, 100),
    register("s2", "p", "q", "bus", 100, 20, 100),
    register("s4", "p", "q", "bus", 100, 20, 50),
    register("s5", "p", "q", "bus", 100, 19, 300),
    "FILTER origin=p",
], "Duration, cost, then id tie-breaking order.")

emit("09_func_plan_ties", "functional", [
    register("p3", "src", "dst", "bus", 10, 10, 100),
    register("p1", "src", "dst", "bus", 10, 10, 100),
    register("p2", "src", "dst", "rail", 10, 9, 100),
    register("p4", "src", "other", "bus", 10, 10, 100),
    "PLAN origin=src destination=dst max_duration=20 budget_cents=200",
    "PLAN origin=src destination=dst max_duration=8 budget_cents=200",
    "PLAN origin=src destination=dst max_duration=20 budget_cents=50",
], "Lowest score and id tie-break plus no-plan branches.")

emit("10_func_rollback_chain", "functional", [
    register("k1", "n", "s", "bus", 500, 5, 100),
    register("k2", "n", "s", "rail", 500, 4, 200),
    "UPDATE id=k1 cost_cents=50",
    "UPDATE id=k2 seats=200",
    "ROLLBACK steps=3",
    "FILTER",
    "ROLLBACK steps=1",
    "ROLLBACK steps=1",
    "ROLLBACK steps=1",
    "REPORT",
], "Multi-step rollback chain returning to the empty state.")

emit("11_edge_empty", "boundary", [
    "",
    "REPORT",
    "FILTER",
    "",
    "PLAN origin=a destination=b max_duration=1 budget_cents=0",
    "ROLLBACK steps=1",
    "EXIT",
], "Empty registry queries, blank lines, and empty-journal rollback.")

emit("12_edge_thresholds", "boundary", [
    register("e1", "a", "b", "bus", 100, 10, 100),
    register("e2", "a", "b", "bus", 100, 11, 101),
    register("e3", "a", "b", "bus", 100, 9, 99),
    "FILTER max_duration=10",
    "FILTER max_cost=100",
    "FILTER max_duration=10 max_cost=100",
    "PLAN origin=a destination=b max_duration=10 budget_cents=100",
    "FILTER max_duration=9 max_cost=99",
], "Exact inclusive threshold checks at the boundary.")

emit("13_edge_zero_neg_extremes", "boundary", [
    register("z0", "zero", "zero", "walk", 0, 1, 0, 0),
    register("z1", "max", "max", "car", 2000000, 10000, 10000000, 1000),
    "FILTER max_cost=0",
    "REPORT",
    "REGISTER id=neg origin=z destination=z mode=walk distance_m=-1 duration_min=1 cost_cents=0",
    "FILTER max_duration=0",
    "UPDATE id=z0 seats=1001",
    "ROLLBACK steps=0",
], "Zero bounds, maximum values, and negative input rejection.")

emit("14_edge_single_and_ties", "boundary", [
    register("single", "only", "target", "rail", 3000, 12, 450, 70),
    "FILTER",
    "REPORT",
    "PLAN origin=only destination=target max_duration=12 budget_cents=450",
    "UPDATE id=single duration_min=12",
    "PLAN origin=only destination=target max_duration=12 budget_cents=449",
], "Single record, exact plan score fit, and updated cost boundary.")

emit("15_cf_early_exits", "control_flow", [
    "REPORT",
    "EXIT",
    register("after", "a", "b", "bus", 1, 1, 1),
    "FILTER",
    "QUIT",
], "EXIT must short-circuit all following commands.")

emit("16_cf_loop_continue_break", "control_flow", [
    "",
    "FILTER mode=bus",
    "REGISTER id=k1 origin=a destination=b mode=bus distance_m=1 duration_min=1 cost_cents=1",
    "",
    "REGISTER id=k2 origin=a destination=b mode=walk distance_m=1 duration_min=1 cost_cents=1",
    "FILTER origin=a destination=b max_duration=1 max_cost=1",
    "REPORT mode=walk",
    "REMOVE id=k1",
    "FILTER",
    "QUIT",
], "Blank-line skipping and guarded compound filters across state changes.")

emit("17_err_syntax_args", "error_handling", [
    "NOPE",
    "REGISTER id=x",
    "REGISTER id=x origin=y destination=z mode=bus distance_m=1 duration_min=1 cost_cents=1 seats=2 extra=3",
    "UPDATE id=missing duration_min=abc",
    "PLAN origin=a destination=b max_duration=zero budget_cents=1",
    "REGISTER id=a! origin=x destination=y mode=bus distance_m=1 duration_min=1 cost_cents=1 seats=2",
    register("ok1", "a", "b", "bus", 100, 10, 100),
    "FILTER",
    "UPDATE id=ok1 duration_min=20",
    "REPORT",
], "Malformed verbs, missing/extra keys, and bad numbers followed by recovery.")

emit("18_err_domain_recovery", "error_handling", [
    register("d1", "a", "b", "bus", 100, 10, 100),
    register("d1", "a", "b", "bus", 100, 11, 101),
    "UPDATE id=d1 mode=boat",
    "UPDATE id=d1 id=d1",
    "REMOVE id=d9",
    "ROLLBACK steps=9",
    "REGISTER id=d2 origin=a destination=b mode=rail distance_m=100 duration_min=9 cost_cents=200",
    "FILTER",
    "ROLLBACK steps=1",
    "REPORT",
], "Duplicate ids, immutable fields, missing records, and over-rollback.")

scale = []
for i in range(1, 301):
    tid = f"s{i:03d}"
    origin = RNG.choice(["north", "south", "east", "west"])
    dest = RNG.choice(["hq", "port", "campus", "market"])
    mode = RNG.choice(["bus", "rail", "car", "walk"])
    distance = RNG.randrange(0, 5001)
    duration = RNG.randrange(1, 241)
    cost = RNG.randrange(0, 2001)
    seats = RNG.randrange(0, 121)
    scale.append(register(tid, origin, dest, mode, distance, duration, cost, seats))
for _ in range(100):
    tid = f"s{RNG.randrange(1, 301):03d}"
    field = RNG.choice(["duration_min", "cost_cents", "seats"])
    value = RNG.randrange(1 if field == "duration_min" else 0, 250 if field == "duration_min" else 2001)
    scale.append(f"UPDATE id={tid} {field}={value}")
for _ in range(30):
    scale.append(f"REMOVE id=s{RNG.randrange(1, 301):03d}")
for _ in range(30):
    mode = RNG.choice(["bus", "rail", "car", "walk"])
    scale.append(f"FILTER mode={mode} max_duration={RNG.randrange(30, 240)} max_cost={RNG.randrange(100, 2000)}")
for _ in range(10):
    scale.append(f"REPORT mode={RNG.choice(['bus', 'rail', 'car', 'walk'])}")
for _ in range(10):
    scale.append(
        f"PLAN origin={RNG.choice(['north', 'south', 'east', 'west'])} "
        f"destination={RNG.choice(['hq', 'port', 'campus', 'market'])} "
        f"max_duration={RNG.randrange(30, 240)} budget_cents={RNG.randrange(100, 2000)}"
    )
for _ in range(10):
    scale.append(f"ROLLBACK steps={RNG.randrange(1, 4)}")
scale.extend(["REPORT", "", "EXIT"])

emit("19_stress_scale", "stress", scale, "Deterministic 483-command scale workload.")

churn = []
for cycle in range(1, 31):
    tid = f"ch{cycle:02d}"
    churn.append(register(tid, "loop", "end", "bus", 100 + cycle, 10 + cycle, 100 + cycle))
    churn.append(f"UPDATE id={tid} cost_cents={50 + cycle}")
    churn.append(f"FILTER origin=loop max_duration={30 + cycle}")
    if cycle % 3 == 0:
        churn.append(f"REMOVE id=ch{cycle - 1:02d}")
        churn.append("ROLLBACK steps=1")
    if cycle % 5 == 0:
        churn.append("REPORT")
    if cycle % 7 == 0:
        churn.append("PLAN origin=loop destination=end max_duration=50 budget_cents=200")
    if cycle % 11 == 0:
        churn.append("ROLLBACK steps=2")
    churn.append("")
churn.append("EXIT")

emit("20_stress_adversarial_churn", "stress", churn, "Interleaved create/update/remove/rollback/query churn.")

with (ROOT / "manifest.json").open("w", encoding="utf-8") as handle:
    json.dump({
        "schema_version": "2.0",
        "task_id": "p351_transportation_scheduler",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST,
    }, handle, indent=2)
    handle.write("\n")

print(f"generated {len(MANIFEST)} cases")
