"""Generate the deterministic 22-case FamilyHealthTracker protocol suite."""
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASE_DIR = HERE / "cases"
MANIFEST = HERE / "manifest.json"
rng = random.Random(7777)
CASES = []


def add_case(case_id, tag, description, lines):
    """Write one input file and register its manifest entry."""
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines).rstrip() + "\n"
    (CASE_DIR / (case_id + ".in")).write_text(text, encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def profile(member_id, name, age, role, weight, height, goal=8000):
    """Build a canonical REGISTER line."""
    return ("REGISTER id=%s name=%s age=%d role=%s weight=%s height=%d goal=%d"
            % (member_id, name, age, role, weight, height, goal))


def log(member_id, metric, value, day):
    """Build a canonical LOG line."""
    return "LOG id=%s metric=%s value=%s day=%d" % (member_id, metric, value, day)


def schedule(member_id, kind, day, title):
    """Build a canonical SCHEDULE line."""
    return "SCHEDULE id=%s kind=%s day=%d title=%s" % (member_id, kind, day, title)


add_case("01_smoke_basic", "smoke", "Register two relatives and inspect one profile.", [
    profile("alice", "Alice", 38, "adult", "68.4", 170, 9000),
    profile("ben", "Ben", 11, "child", "39.0", 148, 6000),
    log("alice", "steps", 9100, 2),
    "REPORT id=alice",
    "EXIT",
])
add_case("02_smoke_workflow", "smoke", "Create, change, schedule, report and undo.", [
    profile("mira", "Mira", 44, "adult", "72.0", 165),
    "UPDATE id=mira field=goal value=10000",
    log("mira", "bp_sys", 128, 3),
    log("mira", "bp_dia", 82, 3),
    schedule("mira", "appt", 40, "annual"),
    "REPORT id=mira",
    "ROLLBACK steps=1",
    "REPORT id=mira",
    "QUIT",
])
add_case("03_func_profile_lifecycle", "functional", "Every UPDATE field and a full profile report.", [
    profile("leo", "Leo", 16, "child", "58.0", 172, 7000),
    "UPDATE id=leo field=name value=Leon",
    "UPDATE id=leo field=weight value=61.5",
    "UPDATE id=leo field=height value=175",
    "UPDATE id=leo field=goal value=12000",
    "UPDATE id=leo field=role value=adult",
    "REPORT id=leo",
    "EXIT",
])
add_case("04_func_vitals_score", "functional", "Log weight, height, pressure and activity in sequence.", [
    profile("nora", "Nora", 51, "adult", "84.0", 160, 6500),
    log("nora", "weight", "79.5", 5),
    log("nora", "height", 158, 7),
    log("nora", "bp_sys", 142, 9),
    log("nora", "bp_dia", 91, 9),
    log("nora", "steps", 6700, 11),
    "REPORT id=nora",
    "EXIT",
])
add_case("05_func_bp_thresholds", "functional", "Exercise both systolic and diastolic threshold branches.", [
    profile("s129", "Sys129", 30, "adult", "70.0", 175),
    log("s129", "bp_sys", 129, 1),
    log("s129", "bp_dia", 79, 1),
    profile("s130", "Sys130", 30, "adult", "70.0", 175),
    log("s130", "bp_sys", 130, 1),
    log("s130", "bp_dia", 80, 1),
    profile("s140", "Sys140", 30, "adult", "70.0", 175),
    log("s140", "bp_sys", 140, 1),
    log("s140", "bp_dia", 90, 1),
    "REPORT metric=score top=3",
    "EXIT",
])
add_case("06_func_scheduling", "functional", "Appointments, medication reminders and duplicate guard.", [
    profile("opal", "Opal", 67, "senior", "65.0", 158, 4500),
    schedule("opal", "appt", 12, "cardiology"),
    schedule("opal", "med", 3, "metformin"),
    schedule("opal", "appt", 30, "eyes"),
    schedule("opal", "med", 3, "metformin"),
    schedule("opal", "appt", 12, "cardiology"),
    "REPORT id=opal",
    "EXIT",
])
add_case("07_func_removal", "functional", "Removing a member also removes their appointments.", [
    profile("a01", "Ari", 12, "child", "42.0", 150),
    profile("a02", "Ava", 9, "child", "31.0", 132),
    schedule("a02", "appt", 20, "dentist"),
    "REMOVE id=a01",
    "REMOVE id=a01",
    "REPORT id=a02",
    "REPORT metric=logs top=2",
    "EXIT",
])
add_case("08_func_rollback_chain", "functional", "Nested undo restores profiles and schedule counters.", [
    profile("rb1", "Rbi", 33, "adult", "70.0", 171),
    "UPDATE id=rb1 field=goal value=11000",
    log("rb1", "steps", 3000, 8),
    schedule("rb1", "med", 16, "vitamin"),
    "REPORT id=rb1",
    "ROLLBACK steps=2",
    "REPORT id=rb1",
    "ROLLBACK steps=1",
    "REPORT id=rb1",
    "EXIT",
])
add_case("09_func_member_report", "functional", "Unrecorded pressure and activity render as placeholders.", [
    profile("sol", "Sol", 5, "child", "20.5", 112, 5000),
    log("sol", "bp_sys", 105, 4),
    schedule("sol", "appt", 77, "pediatric"),
    "REPORT id=sol",
    "EXIT",
])
add_case("10_func_leaderboard", "functional", "Score ranking with deterministic id tie breaks.", [
    profile("zoe", "Zoe", 28, "adult", "70.0", 170, 8000),
    log("zoe", "steps", 8000, 1),
    profile("amy", "Amy", 28, "adult", "70.0", 170, 8000),
    log("amy", "steps", 8000, 1),
    profile("kai", "Kai", 28, "adult", "70.0", 170, 8000),
    log("kai", "steps", 2000, 1),
    profile("luz", "Luz", 28, "adult", "70.0", 170, 8000),
    log("luz", "steps", 12000, 1),
    "REPORT metric=score top=4",
    "EXIT",
])
add_case("21_func_goal_filters", "functional", "Goal changes combined with role and age filtering.", [
    profile("kid1", "KidOne", 8, "child", "28.0", 128, 5000),
    profile("kid2", "KidTwo", 15, "child", "51.0", 161, 9000),
    profile("teen", "Teen", 17, "child", "60.0", 174, 7000),
    "UPDATE id=kid1 field=goal value=0",
    log("kid1", "steps", 1200, 3),
    log("kid2", "steps", 9200, 3),
    log("teen", "steps", 3500, 3),
    "REPORT metric=steps top=3 role=child min_age=8 max_age=15",
    "REPORT metric=logs top=3 role=adult",
    "EXIT",
])
add_case("22_func_metric_ranking", "functional", "Weight, BMI, steps and log-count ordering modes.", [
    profile("m1", "MOne", 31, "adult", "90.0", 180, 6000),
    profile("m2", "MTwo", 31, "adult", "55.0", 160, 10000),
    profile("m3", "MThree", 31, "adult", "70.0", 175, 8000),
    log("m1", "steps", 6100, 2),
    log("m2", "steps", 9800, 2),
    log("m2", "weight", "54.0", 4),
    log("m3", "steps", 8100, 2),
    "REPORT metric=weight top=3",
    "REPORT metric=bmi top=3",
    "REPORT metric=logs top=3",
    "EXIT",
])
add_case("11_edge_empty", "boundary", "Blank input and an empty leaderboard are harmless.", [
    "",
    "   ",
    "REPORT metric=score top=3",
    "",
    "EXIT",
])
add_case("12_edge_thresholds", "boundary", "Exact BMI, pressure, age and goal threshold sweeps.", [
    profile("b185", "BmiLow", 40, "adult", "60.0", 180, 8000),
    profile("b250", "BmiHigh", 40, "adult", "72.4", 170, 8000),
    profile("sys129", "SysLow", 40, "adult", "70.0", 170, 8000),
    log("sys129", "bp_sys", 129, 1),
    profile("sys130", "SysMid", 40, "adult", "70.0", 170, 8000),
    log("sys130", "bp_sys", 130, 1),
    profile("sys140", "SysTop", 40, "adult", "70.0", 170, 8000),
    log("sys140", "bp_sys", 140, 1),
    profile("age0", "AgeZero", 0, "child", "20.0", 110, 0),
    profile("age120", "AgeMax", 120, "senior", "60.0", 160, 0),
    "REPORT metric=score top=6",
    "EXIT",
])
add_case("13_edge_zero_neg_extremes", "boundary", "Zero values, impossible ranges and negative input.", [
    profile("zero", "Zero", 0, "child", "10.0", 30, 0),
    log("zero", "steps", 0, 1),
    log("zero", "bp_sys", 50, 2),
    log("zero", "bp_dia", 30, 2),
    "REPORT id=zero",
    "REGISTER id=neg name=Neg age=-1 role=adult weight=70.0 height=170",
    "REGISTER id=fat name=Fat age=30 role=adult weight=600.0 height=170",
    "REGISTER id=short name=Short age=30 role=adult weight=50.0 height=20",
    "UPDATE id=zero field=goal value=-1",
    "LOG id=zero metric=steps value=-2 day=1",
    "REPORT metric=score top=2",
    "EXIT",
])
add_case("14_edge_single_and_ties", "boundary", "A one-member cohort and an exact five-way score tie.", [
    profile("only", "Only", 44, "adult", "70.0", 170, 8000),
    "REPORT metric=bmi top=5",
    profile("t1", "TieOne", 44, "adult", "70.0", 170, 8000),
    profile("t2", "TieTwo", 44, "adult", "70.0", 170, 8000),
    profile("t3", "TieThree", 44, "adult", "70.0", 170, 8000),
    profile("t4", "TieFour", 44, "adult", "70.0", 170, 8000),
    "REPORT metric=score top=2",
    "REPORT metric=score top=20 min_age=40 max_age=44",
    "EXIT",
])
add_case("15_cf_early_exits", "control_flow", "EXIT terminates immediately while QUIT arguments are rejected.", [
    profile("early", "Early", 20, "adult", "66.0", 170),
    "REPORT id=early",
    "QUIT ignored=1",
    "REGISTER id=late name=Late age=22 role=adult weight=70.0 height=180",
    "REPORT id=late",
    "QUIT",
    "REPORT metric=score top=1",
])
add_case("16_cf_loop_continue_break", "control_flow", "Blank lines, unknown commands and error continuations do not stop the loop.", [
    "",
    "REPORT metric=score top=1",
    "",
    "unknown",
    "REGISTER id=loop name=Loop age=35 role=adult weight=70.0 height=170",
    "",
    "REPORT id=loop",
    "NOPE",
    "LOG id=loop metric=steps value=9000 day=5",
    "REPORT id=loop",
    "ROLLBACK steps=1",
    "REPORT id=loop",
    "ROLLBACK steps=1",
    "EXIT",
])
add_case("17_err_syntax_args", "error_handling", "Malformed keys, unknown fields and invalid types.", [
    "REGISTER id=bob",
    "REGISTER id=bob name=Bob age=30 role=adult weight=70.0 height=170 extra=1",
    "REGISTER id=bob name=Bob name=Robert age=30 role=adult weight=70.0 height=170",
    "REGISTER id=Bob name=Bob age=30 role=adult weight=70.0 height=170",
    "REGISTER id=bob name=Bob age=3x role=adult weight=70.0 height=170",
    "LOG id=bob metric=weight value=70.00 day=1",
    "SCHEDULE id=bob kind=appt day=1",
    "REPORT id=bob extra=1",
    "REPORT metric=score top=0",
    "ROLLBACK steps=65",
    "EXIT",
])
add_case("18_err_domain_recovery", "error_handling", "Domain failures followed by successful recovery commands.", [
    "REMOVE id=ghost",
    "LOG id=ghost metric=steps value=100 day=1",
    profile("dup", "Dup", 20, "adult", "50.0", 160),
    profile("dup", "Dup", 20, "adult", "50.0", 160),
    "UPDATE id=dup field=role value=robot",
    "UPDATE id=dup field=weight value=600.0",
    "LOG id=dup metric=bp_sys value=49 day=1",
    "SCHEDULE id=dup kind=med day=0 title=pill",
    "ROLLBACK steps=1",
    profile("dup", "Dup", 20, "adult", "50.0", 160),
    "LOG id=dup metric=steps value=5000 day=4",
    "REPORT id=dup",
    "REPORT metric=score top=2",
    "EXIT",
])
stress = [profile("u%03d" % i, "User%03d" % i, 18 + i % 60, "adult",
                   "%.1f" % (48.0 + (i % 40)), 155 + i % 30, 5000 + i % 9 * 500)
          for i in range(32)]
for i in range(540):
    member = "u%03d" % rng.randrange(32)
    metric = rng.choice(["steps", "bp_sys", "bp_dia", "weight", "height"])
    if metric == "steps":
        value = str(rng.randrange(0, 18000))
    elif metric == "weight":
        value = "%.1f" % (45.0 + rng.randrange(0, 450) / 10.0)
    elif metric == "height":
        value = str(150 + rng.randrange(0, 40))
    elif metric == "bp_sys":
        value = str(100 + rng.randrange(0, 61))
    else:
        value = str(60 + rng.randrange(0, 41))
    stress.append(log(member, metric, value, 1 + rng.randrange(365)))
stress.extend(["REPORT metric=score top=5",
               "REPORT metric=steps top=4 min_age=30 max_age=70",
               "ROLLBACK steps=2",
               "REPORT metric=score top=5", "EXIT"])
add_case("19_stress_scale", "stress", "A 570-command deterministic vital-stream workload.", stress)

churn = [profile("c%02d" % i, "Churn%02d" % i, 20 + i, "adult",
                 "%.1f" % (55.0 + i), 160 + i, 7000) for i in range(10)]
for cycle in range(42):
    mid = "c%02d" % (cycle % 10)
    churn.append("UPDATE id=%s field=goal value=%d" % (mid, 4000 + cycle * 200))
    churn.append(log(mid, "steps", str(500 + cycle * 180), 1 + cycle % 30))
    if cycle % 3 == 0:
        churn.append("ROLLBACK steps=1")
    if cycle % 5 == 0:
        churn.append("REMOVE id=" + mid)
    churn.append("REPORT metric=score top=3")
    if cycle % 4 == 0:
        churn.append(profile("r%02d" % cycle, "Revive%02d" % cycle, 25, "adult",
                             "65.0", 170, 8000))
churn.extend(["ROLLBACK steps=2", "REPORT metric=logs top=4",
              "REPORT metric=score top=20", "EXIT"])
add_case("20_stress_adversarial_churn", "stress", "Interleaved update, log, remove, rollback and report cycles.", churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p478_familyhealthtracker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
MANIFEST.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases in %s" % (len(CASES), CASE_DIR))
