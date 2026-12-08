import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
CASE_DIR.mkdir(parents=True, exist_ok=True)
RNG = random.Random(7777)
CASES = []
VEHICLES = ("BOLT", "COMET", "TITAN")
SETUPS = ("BALANCED", "SLICK", "GRIP")
TRACKS = ("STREET", "RING", "ALPINE")
WEATHERS = ("CLEAR", "RAIN", "FOG")


def add(cid, tag, lines, description):
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASE_DIR / (cid + ".in")).write_text(text, encoding="utf-8")
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/{}.in".format(cid),
        "out_file": "cases/{}.out".format(cid),
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def registration(rid, vehicle, speed, accel, handling):
    return "REGISTER id={} vehicle={} speed={} accel={} handling={}".format(
        rid, vehicle, speed, accel, handling)


add("01_smoke_basic", "smoke", [
    registration("APEX", "BOLT", 70, 60, 55),
    "TUNE id=APEX setup=GRIP",
    "RACE track=STREET weather=CLEAR",
    "REPORT id=APEX",
    "LEADERBOARD top=2",
    "EXIT",
], "Single racer registration, tuning, race, report, and leaderboard.")

add("02_smoke_workflow", "smoke", [
    registration("ALPHA", "BOLT", 72, 64, 58),
    registration("BETA", "COMET", 66, 78, 61),
    registration("GAMMA", "TITAN", 59, 62, 84),
    "TUNE id=BETA setup=SLICK",
    "RACE track=RING weather=RAIN",
    "FILTER vehicle=COMET",
    "LEADERBOARD top=3",
    "REPORT id=GAMMA",
    "ROLLBACK steps=1",
    "LEADERBOARD top=3",
    "EXIT",
], "Three-racer workflow with rain, filtering, and one-step rollback.")

add("03_func_registry_lifecycle", "functional", [
    registration("C01", "BOLT", 80, 60, 50),
    registration("C02", "COMET", 70, 70, 70),
    registration("C03", "TITAN", 60, 55, 90),
    "REPORT id=C01",
    "REPORT id=C02",
    "FILTER",
    "LEADERBOARD top=10",
    "TUNE id=C03 setup=SLICK",
    "FILTER vehicle=TITAN",
    "REPORT id=C03",
    "EXIT",
], "Registry creation, unfiltered scan, profiles, and setup replacement.")

add("04_func_clear_race", "functional", [
    registration("D01", "BOLT", 88, 62, 48),
    registration("D02", "COMET", 76, 84, 58),
    registration("D03", "TITAN", 63, 66, 92),
    "RACE track=STREET weather=CLEAR",
    "LEADERBOARD top=3",
    "REPORT id=D02",
    "EXIT",
], "Clear-street race across all three vehicle archetypes.")

add("05_func_weather_evolution", "functional", [
    registration("E01", "BOLT", 82, 58, 52),
    registration("E02", "COMET", 71, 79, 64),
    registration("E03", "TITAN", 64, 61, 88),
    "RACE track=ALPINE weather=CLEAR",
    "RACE track=ALPINE weather=RAIN",
    "RACE track=ALPINE weather=FOG",
    "REPORT id=E03",
    "LEADERBOARD top=2",
    "EXIT",
], "Same field races under three weather policies and accumulates points.")

add("06_func_tuning_impact", "functional", [
    registration("F01", "BOLT", 74, 68, 56),
    registration("F02", "TITAN", 65, 60, 82),
    "RACE track=RING weather=FOG",
    "TUNE id=F01 setup=SLICK",
    "RACE track=RING weather=FOG",
    "REPORT id=F01",
    "FILTER min_speed=75",
    "LEADERBOARD top=2",
    "EXIT",
], "A setup change alters effective speed and subsequent race timing.")

add("07_func_filter_predicates", "functional", [
    registration("G01", "BOLT", 80, 55, 40),
    registration("G02", "BOLT", 60, 66, 70),
    registration("G03", "COMET", 72, 70, 62),
    registration("G04", "TITAN", 50, 50, 95),
    "TUNE id=G04 setup=GRIP",
    "FILTER vehicle=BOLT",
    "FILTER min_speed=74",
    "FILTER vehicle=TITAN min_speed=90",
    "FILTER vehicle=COMET min_speed=99",
    "LEADERBOARD top=2",
    "EXIT",
], "Vehicle, effective-speed, combined, and empty predicate scans.")

add("08_func_sorting_ties", "functional", [
    registration("H01", "BOLT", 70, 60, 55),
    registration("H02", "BOLT", 70, 60, 55),
    "RACE track=STREET weather=CLEAR",
    "TUNE id=H02 setup=SLICK",
    "RACE track=STREET weather=CLEAR",
    "LEADERBOARD top=2",
    "FILTER min_speed=78",
    "EXIT",
], "Symmetric racers, points tie, and deterministic best-time/id ordering.")

add("09_func_rollback_chain", "functional", [
    registration("J01", "COMET", 68, 72, 64),
    registration("J02", "TITAN", 58, 60, 86),
    "TUNE id=J01 setup=GRIP",
    "RACE track=ALPINE weather=RAIN",
    "REPORT id=J01",
    "ROLLBACK steps=2",
    "REPORT id=J01",
    "ROLLBACK steps=2",
    "LEADERBOARD top=2",
    "RACE track=STREET weather=CLEAR",
    "EXIT",
], "Nested rollback frames restore tuning and registration history.")

add("10_func_cross_state", "functional", [
    registration("K01", "BOLT", 91, 54, 45),
    registration("K02", "COMET", 77, 82, 59),
    registration("K03", "TITAN", 60, 65, 96),
    "RACE track=STREET weather=RAIN",
    "TUNE id=K03 setup=SLICK",
    "RACE track=RING weather=CLEAR",
    "FILTER min_speed=82",
    "ROLLBACK steps=1",
    "REPORT id=K03",
    "RACE track=ALPINE weather=FOG",
    "LEADERBOARD top=3",
    "EXIT",
], "Cross-command state, post-race rollback, and fresh race aggregation.")

add("11_edge_empty", "boundary", [
    "FILTER",
    "LEADERBOARD top=3",
    "REPORT id=NOBODY",
    "RACE track=STREET weather=CLEAR",
    "ROLLBACK steps=1",
    "FILTER min_speed=0",
    "EXIT",
], "All read/race/rollback operations against an empty registry.")

add("12_edge_thresholds", "boundary", [
    registration("H80", "BOLT", 50, 50, 82),
    registration("H79", "BOLT", 50, 50, 81),
    "RACE track=STREET weather=RAIN",
    "FILTER min_speed=58",
    "FILTER min_speed=59",
    "REGISTER id=LIMIT vehicle=TITAN speed=100 accel=100 handling=100",
    "FILTER min_speed=120",
    "FILTER min_speed=121",
    "LEADERBOARD top=20",
    "LEADERBOARD top=21",
    "EXIT",
], "Exact inclusive speed boundaries and rain penalty at handling 80 vs 79.")

add("13_edge_zero_neg_extremes", "boundary", [
    registration("MIN", "BOLT", 1, 1, 1),
    registration("MAX", "TITAN", 100, 100, 100),
    "REGISTER id=ZERO vehicle=BOLT speed=0 accel=50 handling=50",
    "REGISTER id=OVER vehicle=BOLT speed=101 accel=50 handling=50",
    "REGISTER id=NEG vehicle=BOLT speed=-1 accel=50 handling=50",
    "REGISTER id=HUGE vehicle=BOLT speed=999999999 accel=50 handling=50",
    "RACE track=ALPINE weather=FOG",
    "REPORT id=MIN",
    "LEADERBOARD top=20",
    "ROLLBACK steps=0",
    "ROLLBACK steps=65",
    "EXIT",
], "Minimum/maximum valid stats and signed/oversized invalid extremes.")

add("14_edge_single_and_ties", "boundary", [
    registration("ONE", "COMET", 60, 60, 60),
    "RACE track=RING weather=CLEAR",
    "REPORT id=ONE",
    registration("T01", "COMET", 70, 70, 70),
    registration("T02", "COMET", 70, 70, 70),
    registration("T03", "COMET", 70, 70, 70),
    "RACE track=RING weather=FOG",
    "LEADERBOARD top=4",
    "FILTER min_speed=72",
    "EXIT",
], "Single entrant race plus a three-way exact performance tie.")

add("15_cf_early_exits", "control_flow", [
    "",
    registration("Q01", "BOLT", 66, 66, 66),
    "RACE track=STREET weather=CLEAR",
    "EXIT",
    registration("Q02", "COMET", 99, 99, 99),
    "LEADERBOARD top=2",
    "QUIT",
], "Early EXIT/QUIT short-circuit and blank-line continuation.")

add("16_cf_loop_continue_break", "control_flow", [
    "FILTER",
    "BOGUS",
    registration("L01", "TITAN", 70, 70, 70),
    "FILTER vehicle=",
    "FILTER min_speed=0",
    "REPORT id=L01",
    "TUNE id=L01 setup=NOPE",
    "TUNE id=L01 setup=GRIP",
    "RACE track=STREET weather=CLEAR",
    "FILTER min_speed=80",
    "LEADERBOARD top=1",
    "QUIT",
], "Guard clauses and loop continuation across alternating valid/invalid lines.")

add("17_err_syntax_args", "error_handling", [
    "THIS_IS_NOT_A_COMMAND",
    "REGISTER id=R1 vehicle=BOLT speed=1",
    "REGISTER id=R1 vehicle=BOLT speed=10 accel=20 handling=30 extra=1",
    "REGISTER id=BAD! vehicle=BOLT speed=10 accel=20 handling=30",
    "REGISTER id=R2 vehicle=ROCKET speed=10 accel=20 handling=30",
    "REGISTER id=R3 vehicle=BOLT speed=ten accel=20 handling=30",
    "TUNE setup=GRIP",
    "RACE track=MOON weather=CLEAR",
    "FILTER min_speed=999",
    "LEADERBOARD",
    "REPORT",
    "ROLLBACK steps=abc",
    "REGISTER id=R1 vehicle=BOLT speed=10 accel=20 handling=30",
    "TUNE id=R1 setup=GRIP",
    "RACE track=STREET weather=CLEAR",
    "REPORT id=R1",
    "EXIT",
], "Malformed syntax, arity, types, choices, bounds, then valid recovery.")

add("18_err_domain_recovery", "error_handling", [
    "ROLLBACK steps=1",
    registration("S01", "COMET", 65, 75, 60),
    registration("S01", "COMET", 65, 75, 60),
    "TUNE id=GHOST setup=GRIP",
    "REPORT id=GHOST",
    "RACE track=STREET weather=CLEAR",
    "TUNE id=S01 setup=SLICK",
    "REPORT id=S01",
    "ROLLBACK steps=1",
    "REPORT id=S01",
    "FILTER min_speed=0",
    "EXIT",
], "Domain conflicts and missing ids are followed by successful recovery.")


def stress_scale():
    lines = [registration("R{:02d}".format(i), VEHICLES[i % 3], 55 + i, 50 + i, 48 + i)
             for i in range(12)]
    for _ in range(600):
        action = RNG.randint(0, 9)
        rid = "R{:02d}".format(RNG.randint(0, 19))
        if action == 0:
            lines.append(registration("R{:02d}".format(RNG.randint(0, 19)),
                                      RNG.choice(VEHICLES), RNG.randint(1, 100),
                                      RNG.randint(1, 100), RNG.randint(1, 100)))
        elif action == 1:
            lines.append("TUNE id={} setup={}".format(rid, RNG.choice(SETUPS)))
        elif action in (2, 3, 4):
            lines.append("RACE track={} weather={}".format(
                RNG.choice(TRACKS), RNG.choice(WEATHERS)))
        elif action == 5:
            lines.append("FILTER vehicle={} min_speed={}".format(
                RNG.choice(VEHICLES), RNG.randint(0, 120)))
        elif action == 6:
            lines.append("LEADERBOARD top={}".format(RNG.randint(1, 20)))
        elif action == 7:
            lines.append("REPORT id={}".format(rid))
        elif action == 8:
            lines.append("ROLLBACK steps={}".format(RNG.randint(1, 4)))
        else:
            lines.append("FILTER min_speed={}".format(RNG.randint(18, 120)))
    lines.append("EXIT")
    return lines


add("19_stress_scale", "stress", [
    *stress_scale()
], "Deterministic 600-action churn mixing all command families.")

churn = [registration("X{:02d}".format(i), VEHICLES[i % 3], 52 + i, 55 + i, 60 + i)
         for i in range(8)]
for cycle in range(1, 81):
    rid = "X{:02d}".format(cycle % 15)
    churn.append("TUNE id={} setup={}".format(rid, SETUPS[cycle % 3]))
    churn.append("RACE track={} weather={}".format(TRACKS[cycle % 3], WEATHERS[cycle % 3]))
    if cycle % 4 == 0:
        churn.append("ROLLBACK steps={}".format(1 + cycle % 3))
    if cycle % 5 == 0:
        churn.append("REPORT id={}".format(rid))
    if cycle % 7 == 0:
        churn.append("FILTER min_speed={}".format(55 + cycle % 40))
    if cycle % 9 == 0:
        churn.append("LEADERBOARD top={}".format(1 + cycle % 6))
    if cycle % 11 == 0:
        churn.append(registration("X{:02d}".format(cycle % 15), "BOLT", 70, 70, 70))
churn.extend(["REGISTER id=BAD! vehicle=BOLT speed=1 accel=1 handling=1", "EXIT"])
add("20_stress_adversarial_churn", "stress", churn,
    "Interleaved create/tune/race/rollback/query cycles with adversarial noise.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p080_speed_racer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
CASE_DIR.mkdir(parents=True, exist_ok=True)
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(CASES), "cases")
