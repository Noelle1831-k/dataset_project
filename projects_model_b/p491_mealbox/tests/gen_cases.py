import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASE_DIR = HERE / "cases"
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, description, lines):
    CASES.append((case_id, tag, description, list(lines)))


def catalog(item, restaurant, price, prep, slots):
    return "CATALOG %s %s %d %d %d" % (item, restaurant, price, prep, slots)


def register(uid, plan, zipcode):
    return "REGISTER %s %s %d" % (uid, plan, zipcode)


def select(uid, item, qty):
    return "SELECT %s %s %d" % (uid, item, qty)


add("01_smoke_basic", "smoke", "Register, catalog one kit, select it and rank.", [
    "REGISTER U1 PLUS 94107",
    "CATALOG I1 R1 1250 20 127",
    "SELECT U1 I1 2",
    "LEADERBOARD 3",
    "EXIT",
])
add("02_smoke_workflow", "smoke", "Two subscribers share a catalog through schedule and rollback.", [
    "CATALOG I1 R1 900 15 63",
    "CATALOG I2 R2 1100 25 12",
    "REGISTER U1 BASIC 10001",
    "REGISTER U2 FAMILY 99999",
    "SELECT U1 I1 1",
    "SELECT U2 I2 3",
    "SCHEDULE U1 0 0",
    "SCHEDULE U2 6 3",
    "LEADERBOARD 5",
    "ROLLBACK U2",
    "LEADERBOARD 5",
])
add("03_func_register_catalog", "functional", "All plan tiers, zip bounds and catalog fields.", [
    register("U1", "BASIC", 10000),
    register("U2", "PLUS", 54321),
    register("U3", "FAMILY", 99999),
    catalog("I1", "R1", 100, 5, 1),
    catalog("I2", "R2", 10000, 120, 127),
    "LEADERBOARD 3",
    select("U1", "I1", 1),
    select("U3", "I2", 2),
    "LEADERBOARD 3",
])
add("04_func_basket_replace", "functional", "Replacing quantities recalculates totals; rejected growth is atomic.", [
    catalog("I1", "R1", 1000, 10, 127),
    catalog("I2", "R2", 2000, 20, 127),
    register("U1", "PLUS", 30000),
    select("U1", "I1", 1),
    select("U1", "I1", 3),
    select("U1", "I2", 1),
    select("U1", "I2", 2),
    "LEADERBOARD 2",
    "CANCEL U1 I1",
    "LEADERBOARD 2",
])
add("05_func_cancel_recalc", "functional", "Cancellation updates basket, index counters and rankings.", [
    catalog("I1", "R1", 700, 5, 127),
    catalog("I2", "R1", 800, 10, 127),
    catalog("I3", "R2", 600, 15, 127),
    register("U1", "FAMILY", 22222),
    select("U1", "I1", 2),
    select("U1", "I2", 1),
    select("U1", "I3", 3),
    "CANCEL U1 I2",
    "CANCEL U1 I2",
    "LEADERBOARD 5",
])
add("06_func_schedule_fees", "functional", "Plan-specific delivery fees and schedule totals.", [
    catalog("I1", "R1", 1000, 10, 127),
    register("U1", "BASIC", 11111),
    register("U2", "PLUS", 22222),
    register("U3", "FAMILY", 33333),
    select("U1", "I1", 2),
    select("U2", "I1", 3),
    select("U3", "I1", 5),
    "SCHEDULE U1 0 0",
    "SCHEDULE U2 3 2",
    "SCHEDULE U3 6 3",
    "LEADERBOARD 2",
])
add("07_func_leaderboard_ties", "functional", "Three-key ranking resolves equal units and equal revenue.", [
    catalog("I1", "R1", 1000, 10, 127),
    catalog("I2", "R2", 1000, 10, 127),
    catalog("I3", "R3", 1500, 10, 127),
    catalog("I4", "R4", 1500, 10, 127),
    register("U1", "FAMILY", 40000),
    select("U1", "I1", 1),
    select("U1", "I2", 1),
    select("U1", "I3", 1),
    select("U1", "I4", 1),
    "LEADERBOARD 2",
    "LEADERBOARD 5",
])
add("08_func_rollback_chain", "functional", "Two snapshots unwind selection and cancellation in order.", [
    catalog("I1", "R1", 1200, 10, 127),
    register("U1", "PLUS", 55555),
    "ROLLBACK U1",
    select("U1", "I1", 2),
    "CANCEL U1 I1",
    "ROLLBACK U1",
    "ROLLBACK U1",
    "LEADERBOARD 1",
])
add("09_func_cross_state", "functional", "Catalog, baskets, schedules and rankings across two users.", [
    catalog("I1", "R1", 2500, 25, 3),
    catalog("I2", "R2", 500, 8, 120),
    catalog("I3", "R1", 1800, 40, 127),
    register("U1", "PLUS", 70001),
    register("U2", "BASIC", 10000),
    select("U1", "I1", 1),
    select("U1", "I3", 1),
    select("U2", "I2", 2),
    "SCHEDULE U1 5 1",
    "LEADERBOARD 2",
    "CANCEL U1 I3",
    "LEADERBOARD 2",
])
add("10_func_plan_capacity", "functional", "BASIC and FAMILY capacity ceilings with valid recovery.", [
    catalog("I1", "R1", 500, 5, 1),
    register("U1", "BASIC", 12345),
    register("U2", "FAMILY", 23456),
    select("U1", "I1", 3),
    select("U1", "I1", 2),
    select("U2", "I1", 6),
    select("U2", "I1", 7),
    "LEADERBOARD 2",
])
add("11_func_budget_guard", "functional", "Exact budget acceptance and one-cent-over rejection.", [
    catalog("I1", "R1", 4000, 5, 127),
    catalog("I2", "R2", 2000, 5, 127),
    catalog("I3", "R3", 6000, 5, 127),
    register("U1", "BASIC", 30001),
    register("U2", "FAMILY", 30002),
    select("U1", "I1", 2),
    select("U1", "I3", 1),
    select("U1", "I2", 1),
    select("U2", "I3", 3),
    select("U2", "I3", 2),
    "LEADERBOARD 3",
])
add("12_edge_empty", "boundary", "Blank records and immediate exit produce no protocol output.", [
    "",
    "   ",
    "EXIT",
    "",
])
add("13_edge_thresholds", "boundary", "Exact capacity, budget, mask, zip, day, window and K edges.", [
    catalog("I1", "R1", 3000, 5, 1),
    catalog("I2", "R2", 3000, 120, 127),
    register("U1", "BASIC", 10000),
    register("U2", "FAMILY", 99999),
    select("U1", "I1", 2),
    select("U2", "I2", 6),
    "SCHEDULE U1 0 0",
    "SCHEDULE U2 6 3",
    "LEADERBOARD 1",
    "LEADERBOARD 5",
])
add("14_edge_extremes", "boundary", "Negative, zero and just-outside numeric limits stay recoverable.", [
    register("U1", "BASIC", 9999),
    register("U2", "BASIC", 100000),
    catalog("I1", "R1", 99, 5, 1),
    catalog("I2", "R2", 10001, 5, 1),
    catalog("I3", "R3", 1000, 4, 1),
    catalog("I4", "R4", 1000, 121, 1),
    catalog("I5", "R5", 1000, 5, 0),
    catalog("I6", "R6", 1000, 5, 128),
    select("U1", "I1", 0),
    select("U1", "I1", 10),
    "SCHEDULE U1 7 0",
    "SCHEDULE U1 0 4",
    "LEADERBOARD 0",
    "LEADERBOARD 6",
    register("U3", "PLUS", 50000),
])
add("15_edge_single_ties", "boundary", "Single score entry, zero sales and a canonical two-way tie.", [
    catalog("I1", "R2", 900, 5, 127),
    catalog("I2", "R1", 900, 5, 127),
    register("U1", "FAMILY", 87654),
    "LEADERBOARD 5",
    select("U1", "I1", 1),
    select("U1", "I2", 1),
    "LEADERBOARD 5",
])
add("16_cf_early_exit", "control_flow", "EXIT short-circuits the loop; trailing commands never execute.", [
    "REGISTER U1 PLUS 12345",
    catalog("I1", "R1", 1000, 10, 127),
    "EXIT",
    "SELECT U1 I1 9",
    "LEADERBOARD 1",
])
add("17_cf_guarded_recovery", "control_flow", "Guard clauses reject bad records, then a valid stream proceeds.", [
    "REGISTER U1",
    "CATALOG I1 R1 1000 5",
    "SELECT U1 I1",
    "SCHEDULE U1 1",
    "LEADERBOARD",
    "ROLLBACK U1",
    register("U1", "PLUS", 44556),
    catalog("I1", "R1", 1500, 10, 63),
    select("U1", "I1", 2),
    "LEADERBOARD 2",
])
add("18_cf_alternating", "control_flow", "Alternating invalid/valid branches exercise if/else routing.", [
    "NOPE",
    register("U1", "BASIC", 24680),
    "SELECT U1 I1",
    catalog("I1", "R1", 1000, 10, 127),
    "SELECT U1 I1 0",
    select("U1", "I1", 1),
    "SCHEDULE U1 -1 0",
    "SCHEDULE U1 2 2",
    "ROLLBACK U1",
    "CANCEL U1 I1",
    "LEADERBOARD 1",
])
add("19_err_syntax_args", "error_handling", "Malformed commands, arities and token types yield stable codes.", [
    "BOGUS",
    "REGISTER",
    register("U1", "BASIC", 12345) + " EXTRA",
    "REGISTER u1 BASIC 12345",
    "REGISTER U2 BASIC 12x45",
    "CATALOG I1 R1 1000 5",
    "CATALOG I1 R1 1000 five 127",
    "SELECT U1 I1 -1",
    "SCHEDULE U1 2 1 EXTRA",
    "LEADERBOARD one",
    "ROLLBACK",
])
add("20_err_domain_recovery", "error_handling", "Duplicate, missing and policy errors are followed by valid recovery.", [
    register("U1", "PLUS", 10101),
    register("U1", "BASIC", 20202),
    register("U2", "BASIC", 30303),
    "CATALOG I1 R1 1000 10 127",
    "CATALOG I1 R2 2000 20 127",
    "SELECT U9 I1 1",
    "SELECT U1 I9 1",
    register("U3", "GOLD", 40404),
    select("U2", "I1", 3),
    select("U1", "I1", 4),
    "CANCEL U1 I1",
    "SCHEDULE U1 5 2",
    "LEADERBOARD 3",
])
add("21_err_rollback_exhausted", "error_handling", "Undo stack exhaustion and repeated recovery retain consistent state.", [
    register("U1", "PLUS", 60606),
    "ROLLBACK U1",
    catalog("I1", "R1", 800, 5, 1),
    select("U1", "I1", 1),
    select("U1", "I1", 2),
    "ROLLBACK U1",
    "ROLLBACK U1",
    "ROLLBACK U1",
    "LEADERBOARD 1",
])


def build_scale():
    lines = []
    for index in range(1, 31):
        lines.append(catalog("I%02d" % index, "R%02d" % ((index % 12) + 1), 300 + index * 137, 5 + index * 3, 1 + index * 4))
    for index in range(1, 21):
        plan = ("BASIC", "PLUS", "FAMILY")[index % 3]
        lines.append(register("U%02d" % index, plan, 10000 + index * 1111))
    users = ["U%02d" % index for index in range(1, 21)]
    items = ["I%02d" % index for index in range(1, 31)]
    while len(lines) < 600:
        action = RNG.randint(1, 100)
        uid = RNG.choice(users)
        if action <= 55:
            lines.append(select(uid, RNG.choice(items), RNG.randint(1, 3)))
        elif action <= 70:
            lines.append("CANCEL %s %s" % (uid, RNG.choice(items)))
        elif action <= 82:
            lines.append("SCHEDULE %s %d %d" % (uid, RNG.randint(0, 6), RNG.randint(0, 3)))
        elif action <= 92:
            lines.append("LEADERBOARD %d" % RNG.randint(1, 5))
        else:
            lines.append("ROLLBACK %s" % uid)
        if len(lines) % 97 == 0:
            lines.append("LEADERBOARD 5")
    while len(lines) < 620:
        lines.append("LEADERBOARD 5")
    return lines[:600]


def build_churn():
    lines = [catalog("I01", "R01", 1200, 10, 127), catalog("I02", "R02", 700, 15, 63)]
    for cycle in range(1, 13):
        uid = "U%02d" % cycle
        lines.append(register(uid, ("BASIC", "PLUS", "FAMILY")[cycle % 3], 12000 + cycle * 333))
        for step in range(28):
            action = (step + cycle) % 7
            if action == 0:
                lines.append(select(uid, "I01", (step % 3) + 1))
            elif action == 1:
                lines.append(select(uid, "I02", (step % 2) + 1))
            elif action == 2:
                lines.append("CANCEL %s I01" % uid)
            elif action == 3:
                lines.append("SCHEDULE %s %d %d" % (uid, step % 7, step % 4))
            elif action == 4:
                lines.append("ROLLBACK %s" % uid)
            elif action == 5:
                lines.append("LEADERBOARD %d" % ((step % 5) + 1))
            else:
                lines.append("CANCEL %s I02" % uid)
        lines.append("ROLLBACK %s" % uid)
        lines.append("LEADERBOARD 5")
    return lines


add("22_stress_scale", "stress", "Six hundred deterministic catalog, basket and ranking operations.", build_scale())
add("23_stress_adversarial_churn", "stress", "Twelve subscription churn cycles with interleaved undo and queries.", build_churn())

CASE_DIR.mkdir(parents=True, exist_ok=True)
manifest = {
    "schema_version": "2.0",
    "task_id": "p491_mealbox",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [],
}
for case_id, tag, description, lines in CASES:
    input_name = case_id + ".in"
    output_name = case_id + ".out"
    (CASE_DIR / input_name).write_text("\n".join(lines) + "\n", encoding="utf-8")
    manifest["cases"].append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + input_name,
        "out_file": "cases/" + output_name,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(CASES))
