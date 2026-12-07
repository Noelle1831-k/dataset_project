"""Deterministic SocialSkill case generator (fixed seed 7777)."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SKILLS = ("communication", "empathy", "listening", "teamwork")
RNG = random.Random(7777)
MANIFEST_CASES = []


def add(case_id, tag, description, lines):
    """Write one input case and append its manifest record."""
    CASES.mkdir(parents=True, exist_ok=True)
    name = case_id + ".in"
    (CASES / name).write_text("\n".join(lines).rstrip() + "\n", encoding="utf-8")
    MANIFEST_CASES.append({
        "id": case_id, "tag": tag, "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


def register(uid, name=None, focus="communication"):
    """Return a canonical register command."""
    return "REGISTER id=%s name=%s focus=%s" % (uid, name or uid.title(), focus)


def practice(uid, skill, points):
    """Return a canonical practice command."""
    return "PRACTICE id=%s skill=%s points=%d" % (uid, skill, points)


add("01_smoke_basic", "smoke", "Blank lines, registration, practice, and first report.", [
    "",
    register("alice", "Alice", "communication"),
    practice("alice", "communication", 40),
    "REPORT id=alice",
    "",
])
add("02_smoke_workflow", "smoke", "Two members, goal update, ranking, matching, and rollback.", [
    register("alice", "Alice", "communication"),
    register("bob", "Bob", "empathy"),
    practice("alice", "empathy", 25),
    practice("bob", "communication", 30),
    "GOAL id=alice skill=empathy target=200",
    "REPORT id=alice",
    "LEADERBOARD skill=communication limit=2",
    "MATCH id=alice",
    "ROLLBACK steps=2",
    "REPORT id=alice",
])
add("03_func_practice", "functional", "Repeated practice, totals, and skill ranking.", [
    register("carol", "Carol", "listening"),
    register("bob", "Bob", "teamwork"),
    register("alice", "Alice", "empathy"),
    practice("carol", "listening", 70),
    practice("carol", "listening", 30),
    practice("bob", "listening", 45),
    practice("alice", "listening", 70),
    "LEADERBOARD skill=listening limit=3",
    "REPORT id=carol",
])
add("04_func_goals", "functional", "Goal replacement changes percentages and focus gap.", [
    register("dora", "Dora", "communication"),
    practice("dora", "communication", 50),
    practice("dora", "empathy", 20),
    "GOAL id=dora skill=communication target=250",
    "GOAL id=dora skill=empathy target=400",
    "REPORT id=dora",
])
add("05_func_ties", "functional", "Equal skill scores break by ascending member id.", [
    register("zoe", "Zoe", "empathy"),
    register("amy", "Amy", "empathy"),
    register("mia", "Mia", "empathy"),
    practice("zoe", "empathy", 20),
    practice("amy", "empathy", 20),
    practice("mia", "empathy", 10),
    "LEADERBOARD skill=empathy limit=3",
])
add("06_func_match", "functional", "Compatibility search over four progress vectors.", [
    register("ana", "Ana", "communication"),
    register("ben", "Ben", "listening"),
    register("cy", "Cy", "teamwork"),
    practice("ana", "communication", 80),
    practice("ana", "listening", 20),
    practice("ben", "communication", 80),
    practice("ben", "listening", 20),
    practice("cy", "teamwork", 90),
    "MATCH id=ana",
    "MATCH id=ben",
])
add("07_func_rollback_chain", "functional", "One-step rollback chains preserve journal ordering.", [
    register("eve", "Eve", "communication"),
    practice("eve", "communication", 10),
    practice("eve", "empathy", 20),
    practice("eve", "listening", 30),
    "ROLLBACK steps=1",
    "REPORT id=eve",
    "ROLLBACK steps=2",
    "REPORT id=eve",
])
add("08_func_cross_state", "functional", "Rollback removes a registration, then re-registers cleanly.", [
    register("finn", "Finn", "teamwork"),
    practice("finn", "teamwork", 60),
    "ROLLBACK steps=2",
    "REPORT id=finn",
    register("finn", "Finn", "teamwork"),
    practice("finn", "teamwork", 5),
    "REPORT id=finn",
])
add("09_func_defaults", "functional", "Default leaderboard limit 5 and default rollback step 1.", [
    register("u1", "One", "communication"), register("u2", "Two", "communication"),
    register("u3", "Three", "communication"), register("u4", "Four", "communication"),
    register("u5", "Five", "communication"), register("u6", "Six", "communication"),
    practice("u1", "communication", 60), practice("u2", "communication", 50),
    practice("u3", "communication", 40), practice("u4", "communication", 30),
    practice("u5", "communication", 20), practice("u6", "communication", 10),
    "LEADERBOARD skill=communication",
    "ROLLBACK",
    "REPORT id=u6",
])
add("10_func_advice", "functional", "Advice branches follow weakest-lane basis points.", [
    register("g1", "G1", "communication"),
    practice("g1", "communication", 10), "REPORT id=g1",
    practice("g1", "communication", 20), "REPORT id=g1",
    practice("g1", "communication", 30), "REPORT id=g1",
    practice("g1", "communication", 40), "REPORT id=g1",
])
add("11_edge_empty", "boundary", "Empty community errors before the first registration.", [
    "", "LEADERBOARD skill=communication", "MATCH id=nobody",
    "REPORT id=nobody", "ROLLBACK", "", "EXIT",
])
add("12_edge_thresholds", "boundary", "Exact 2500 advice and 100/250 level boundaries.", [
    register("t1", "T1", "communication"),
    practice("t1", "communication", 99), "REPORT id=t1",
    practice("t1", "communication", 1), "REPORT id=t1",
    register("t2", "T2", "empathy"), practice("t2", "empathy", 99),
    register("t3", "T3", "empathy"), practice("t3", "empathy", 100),
])
add("13_edge_extremes", "boundary", "Zero, negative, large, and out-of-range integers recover.", [
    register("x1", "X1", "listening"),
    practice("x1", "listening", 0), practice("x1", "listening", -5),
    "GOAL id=x1 skill=listening target=0",
    "GOAL id=x1 skill=listening target=1000",
    "GOAL id=x1 skill=listening target=1000000000",
    "LEADERBOARD skill=listening limit=0",
    "LEADERBOARD skill=listening limit=51",
    "ROLLBACK steps=0",
    practice("x1", "listening", 1000000000),
    "REPORT id=x1",
])
add("14_edge_single_ties", "boundary", "Single member ranking and a perfect compatibility tie.", [
    register("solo", "Solo", "teamwork"),
    "LEADERBOARD skill=teamwork",
    "MATCH id=solo",
    register("copy1", "Copy1", "teamwork"),
    register("copy2", "Copy2", "teamwork"),
    "MATCH id=solo",
    practice("copy2", "teamwork", 10),
    "MATCH id=solo",
])
add("15_cf_exit", "control_flow", "Invalid exit arguments continue, QUIT stops trailing input.", [
    register("q1", "Q1", "communication"),
    "EXIT extra=1",
    practice("q1", "communication", 25),
    "QUIT",
    practice("q1", "communication", 25),
    "REPORT id=q1",
])
add("16_cf_loop", "control_flow", "Blank-line skipping and alternating error/success paths.", [
    "", "REGISTER", "", "REPORT id=a", "", register("a", "A", "empathy"), "",
    practice("a", "empathy", 5), "BADCOMMAND", practice("a", "empathy", 6), "",
    "GOAL id=a skill=empathy target=50", "REPORT id=a", "",
])
add("17_err_syntax", "error_handling", "Missing, duplicate, unknown, and malformed argument forms.", [
    "REGISTER", "REGISTER id=a id=b name=B focus=empathy",
    "REGISTER id=a name=A focus=empathy extra=1",
    "PRACTICE id=a skill=empathy", "GOAL id=a skill=empathy target=12x",
    "REPORT id", "NOPE", "REGISTER id=bad! name=A focus=empathy",
    register("a", "A", "empathy"), "REPORT id=a",
])
add("18_err_recovery", "error_handling", "Domain errors followed by valid recovery commands.", [
    "ROLLBACK", register("r", "R", "communication"),
    register("r", "R", "communication"), "PRACTICE id=ghost skill=empathy points=5",
    "MATCH id=r", "ROLLBACK steps=2",
    register("r2", "R2", "listening"), "PRACTICE id=r2 skill=listening points=5",
    "ROLLBACK steps=1", "REPORT id=r2",
])
stress = [register("u%03d" % i, "U%03d" % i, SKILLS[i % 4]) for i in range(40)]
for _ in range(610):
    uid = "u%03d" % RNG.randrange(40)
    pick = RNG.randrange(100)
    if pick < 55:
        stress.append(practice(uid, SKILLS[RNG.randrange(4)], RNG.randrange(1, 41)))
    elif pick < 72:
        stress.append("GOAL id=%s skill=%s target=%d" %
                      (uid, SKILLS[RNG.randrange(4)], RNG.randrange(1, 501)))
    elif pick < 82:
        stress.append("REPORT id=" + uid)
    elif pick < 91:
        stress.append("LEADERBOARD skill=%s limit=%d" %
                      (SKILLS[RNG.randrange(4)], RNG.randrange(1, 8)))
    elif pick < 98:
        stress.append("MATCH id=" + uid)
    else:
        stress.append("ROLLBACK steps=%d" % RNG.randrange(1, 4))
add("19_stress_scale", "stress", "650 deterministic mixed operations over 40 members.", stress)

churn = []
for cycle in range(34):
    for j in range(6):
        uid = "c%d" % j
        churn.append(register(uid, "C%d" % j, SKILLS[(cycle + j) % 4]))
        churn.append(practice(uid, SKILLS[(cycle + j) % 4], 1 + (cycle * 7 + j) % 60))
        if (cycle + j) % 3 == 0:
            churn.append("GOAL id=%s skill=%s target=%d" %
                         (uid, SKILLS[(cycle + 2) % 4], 50 + (cycle * 11) % 400))
    churn.append("LEADERBOARD skill=%s limit=4" % SKILLS[cycle % 4])
    churn.append("MATCH id=c%d" % (cycle % 6))
    churn.append("REPORT id=c%d" % ((cycle + 1) % 6))
    churn.append("ROLLBACK steps=%d" % (1 + cycle % 4))
    churn.append("ROLLBACK")
add("20_stress_churn", "stress", "Interleaved create/update/query/rollback cycles.", churn)

manifest = {
    "schema_version": "2.0", "task_id": "p496_socialskill",
    "default_timeout_ms": 2000, "float_tol": None, "cases": MANIFEST_CASES,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(MANIFEST_CASES), "cases")
