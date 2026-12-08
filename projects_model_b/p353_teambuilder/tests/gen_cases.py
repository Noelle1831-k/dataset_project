"""Generate the deterministic 20-case TeamBuilder protocol suite."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
MANIFEST = []


def add_case(case_id, tag, description, lines):
    """Write one input file and append its manifest record."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    MANIFEST.append({
        "id": case_id, "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": description,
    })


def recruit(team, athlete, role, skill, stamina, salary):
    return ("RECRUIT team=%s athlete=%s role=%s skill=%d stamina=%d salary=%d"
            % (team, athlete, role, skill, stamina, salary))


def register(team, budget=1000):
    return "REGISTER team=%s name=%s budget=%d" % (team, team.capitalize(), budget)


def train(team, athlete, drill):
    return "TRAIN team=%s athlete=%s drill=%s" % (team, athlete, drill)


add_case("01_smoke_basic", "smoke", "Register, recruit and inspect a small club.", [
    register("alpha", 1200),
    recruit("alpha", "a1", "guard", 72, 65, 120),
    recruit("alpha", "a2", "wing", 84, 71, 140),
    recruit("alpha", "a3", "post", 61, 88, 110),
    "FILTER limit=3",
    "LEADERBOARD metric=budget",
    "EXIT",
])

add_case("02_smoke_workflow", "smoke", "Two clubs train, play a fixture and undo it.", [
    register("north", 1500),
    register("south", 1500),
    recruit("north", "n1", "guard", 70, 70, 100),
    recruit("north", "n2", "wing", 75, 68, 100),
    recruit("north", "n3", "post", 65, 80, 100),
    recruit("south", "s1", "guard", 72, 66, 100),
    recruit("south", "s2", "wing", 74, 70, 100),
    recruit("south", "s3", "post", 68, 76, 100),
    train("north", "n1", "offense"),
    "MATCH home=north away=south",
    "LEADERBOARD metric=wins",
    "FILTER role=guard sort=skill",
    "ROLLBACK steps=1",
    "LEADERBOARD metric=wins",
    "QUIT",
])

add_case("03_func_register_contract", "functional", "Registration budgets and empty roster queries.", [
    register("gamma", 500),
    register("delta", 0),
    register("epsilon", 1000),
    "LEADERBOARD metric=budget order=asc limit=2",
    "FILTER team=gamma",
    "ROLLBACK steps=2",
    "LEADERBOARD metric=budget",
    "EXIT",
])

add_case("04_func_recruit_roster", "functional", "Recruit roles, global filtering and salary budget.", [
    register("crew", 2000),
    recruit("crew", "g1", "guard", 64, 72, 200),
    recruit("crew", "w1", "wing", 81, 60, 300),
    recruit("crew", "p1", "post", 58, 91, 250),
    recruit("crew", "g2", "guard", 77, 55, 100),
    "FILTER team=crew role=guard sort=salary order=desc",
    "FILTER min_skill=76 sort=stamina order=asc limit=3",
    "LEADERBOARD metric=rating",
    "ROLLBACK steps=1",
    "FILTER team=crew sort=id",
    "EXIT",
])

add_case("05_func_training_branches", "functional", "Every drill branch and the stat caps.", [
    register("lab", 5000),
    recruit("lab", "peak", "guard", 98, 1, 0),
    recruit("lab", "mid", "wing", 50, 50, 0),
    train("lab", "peak", "offense"),
    train("lab", "peak", "offense"),
    train("lab", "peak", "condition"),
    train("lab", "peak", "defense"),
    train("lab", "mid", "condition"),
    train("lab", "mid", "offense"),
    "FILTER team=lab sort=id",
    "LEADERBOARD metric=rating",
    "EXIT",
])

add_case("06_func_match_simulation", "functional", "Match scoring, reversal and win counters.", [
    register("reds", 3000),
    register("blues", 3000),
    recruit("reds", "r1", "guard", 82, 78, 100),
    recruit("reds", "r2", "wing", 88, 74, 100),
    recruit("reds", "r3", "post", 79, 86, 100),
    recruit("blues", "b1", "guard", 73, 69, 100),
    recruit("blues", "b2", "wing", 76, 72, 100),
    recruit("blues", "b3", "post", 70, 80, 100),
    "MATCH home=reds away=blues",
    "MATCH home=blues away=reds",
    "LEADERBOARD metric=wins",
    "FILTER role=post sort=stamina order=asc",
    "ROLLBACK steps=1",
    "LEADERBOARD metric=wins",
    "EXIT",
])

add_case("07_func_filter_sorting", "functional", "Ascending, descending, role and id sorts.", [
    register("one", 4000),
    register("two", 4000),
    register("three", 4000),
    recruit("one", "a1", "guard", 60, 90, 50),
    recruit("one", "a2", "wing", 85, 55, 200),
    recruit("one", "a3", "post", 70, 70, 100),
    recruit("two", "b1", "guard", 90, 60, 50),
    recruit("two", "b2", "wing", 55, 85, 200),
    recruit("two", "b3", "post", 75, 65, 100),
    recruit("three", "c1", "guard", 60, 90, 100),
    recruit("three", "c2", "wing", 80, 60, 150),
    "FILTER sort=stamina order=asc limit=4",
    "FILTER role=wing sort=salary order=desc",
    "FILTER team=two min_skill=70 sort=id order=asc",
    "FILTER sort=skill order=desc limit=3",
    "EXIT",
])

add_case("08_func_leaderboard_ties", "functional", "Leaderboard metrics with id tie-breaks.", [
    register("aa", 1000),
    register("bb", 1000),
    register("cc", 1000),
    register("dd", 1000),
    recruit("aa", "x1", "guard", 50, 50, 100),
    recruit("bb", "x2", "guard", 50, 50, 100),
    recruit("cc", "x3", "guard", 50, 50, 100),
    "LEADERBOARD metric=rating limit=3",
    "LEADERBOARD metric=budget order=asc limit=3",
    "LEADERBOARD metric=roster order=desc limit=2",
    "LEADERBOARD metric=wins order=asc limit=4",
    "EXIT",
])

add_case("09_func_rollback_basic", "functional", "Repeated single-step rollback across state types.", [
    register("undo", 1000),
    recruit("undo", "u1", "guard", 65, 60, 100),
    recruit("undo", "u2", "wing", 75, 65, 100),
    train("undo", "u2", "offense"),
    "FILTER team=undo sort=id",
    "ROLLBACK steps=1",
    "FILTER team=undo sort=id",
    "ROLLBACK steps=1",
    "LEADERBOARD metric=roster",
    "ROLLBACK steps=1",
    "LEADERBOARD metric=budget",
    "EXIT",
])

add_case("10_func_rollback_chain", "functional", "Multi-step undo followed by dependency failure.", [
    register("home", 3000),
    register("visitor", 3000),
    recruit("home", "h1", "guard", 71, 70, 100),
    recruit("home", "h2", "wing", 74, 69, 100),
    recruit("home", "h3", "post", 68, 78, 100),
    recruit("visitor", "v1", "guard", 70, 72, 100),
    recruit("visitor", "v2", "wing", 73, 70, 100),
    recruit("visitor", "v3", "post", 67, 80, 100),
    "MATCH home=home away=visitor",
    train("home", "h1", "defense"),
    "ROLLBACK steps=2",
    "LEADERBOARD metric=wins",
    "ROLLBACK steps=3",
    "MATCH home=home away=visitor",
    register("repair", 1000),
    "LEADERBOARD metric=roster",
    "EXIT",
])

add_case("11_edge_empty", "boundary", "Queries and rollback against empty state.", [
    "",
    "FILTER",
    "LEADERBOARD metric=rating",
    "ROLLBACK steps=1",
    "EXIT",
])

add_case("12_edge_thresholds", "boundary", "Exact budget, min_skill and training boundaries.", [
    register("zero", 50),
    recruit("zero", "z1", "guard", 0, 0, 50),
    train("zero", "z1", "defense"),
    register("ten", 10),
    recruit("ten", "t1", "wing", 100, 100, 0),
    train("ten", "t1", "condition"),
    "FILTER min_skill=99 sort=id",
    "FILTER min_skill=100 sort=id",
    "FILTER limit=100",
    "LEADERBOARD metric=budget order=asc",
    "EXIT",
])

add_case("13_edge_zero_neg_extremes", "boundary", "Zero values and maximum accepted integers.", [
    register("zero", 0),
    recruit("zero", "z0", "post", 0, 0, 0),
    train("zero", "z0", "condition"),
    register("rich", 1000000),
    recruit("rich", "r0", "guard", 100, 100, 100000),
    train("rich", "r0", "offense"),
    train("rich", "r0", "defense"),
    "FILTER sort=salary order=asc limit=100",
    "LEADERBOARD metric=rating",
    "LEADERBOARD metric=budget",
    "EXIT",
])

add_case("14_edge_single_and_ties", "boundary", "Single-club ordering and match score ties.", [
    register("solo", 1000),
    recruit("solo", "s1", "guard", 50, 50, 0),
    recruit("solo", "s2", "wing", 50, 50, 0),
    recruit("solo", "s3", "post", 50, 50, 0),
    "FILTER sort=id order=asc limit=2",
    register("blue", 1000),
    register("red", 1000),
    recruit("blue", "b1", "guard", 10, 5, 0),
    recruit("blue", "b2", "wing", 10, 5, 0),
    recruit("blue", "b3", "post", 10, 5, 0),
    recruit("red", "r1", "guard", 16, 5, 0),
    recruit("red", "r2", "wing", 16, 5, 0),
    recruit("red", "r3", "post", 16, 5, 0),
    "MATCH home=blue away=red",
    "LEADERBOARD metric=wins limit=2",
    "EXIT",
])

add_case("15_cf_early_exits", "control_flow", "Blank-line skips and immediate QUIT termination.", [
    "",
    register("early", 100),
    "",
    "QuIt",
    "BOGUS key=value",
    register("late", 100),
    "FILTER",
])

add_case("16_cf_loop_continue_break", "control_flow", "Errors and blanks alternate with valid commands.", [
    "NOPE",
    "",
    register("loop", 1000),
    "FILTER team=missing",
    "",
    register("other", 1000),
    "LEADERBOARD metric=roster limit=1",
    train("loop", "ghost", "offense"),
    "FILTER team=loop",
    "",
    "EXIT",
    "BOGUS",
])

add_case("17_err_syntax_args", "error_handling", "Bad verbs, tokens, types and ranges recover.", [
    "BOGUS a=1",
    "REGISTER team=alpha name=Alpha budget=100 extra=x",
    "REGISTER team=alpha team=beta name=A budget=10",
    "REGISTER team=alpha name=Alpha budget=",
    "REGISTER team=alpha name",
    "REGISTER team=alpha name=Alpha",
    "REGISTER team=alpha name=Alpha budget=1x",
    "REGISTER team=alpha name=Alpha budget=-3",
    "FILTER sort=magic",
    "FILTER limit=0",
    register("alpha", 1000),
    recruit("alpha", "a1", "captain", 5, 5, 0),
    recruit("alpha", "a1", "guard", 5, 5, -1),
    "FILTER team=alpha",
    "EXIT",
])

add_case("18_err_domain_recovery", "error_handling", "Semantic failures followed by valid recovery.", [
    "ROLLBACK steps=1",
    register("alpha", 100),
    register("alpha", 100),
    recruit("ghost", "g1", "guard", 10, 10, 0),
    recruit("alpha", "a1", "guard", 10, 10, 0),
    recruit("alpha", "a1", "wing", 10, 10, 0),
    recruit("alpha", "a2", "wing", 10, 10, 999999),
    "MATCH home=alpha away=beta",
    register("beta", 100),
    "MATCH home=alpha away=alpha",
    "MATCH home=alpha away=beta",
    recruit("beta", "b1", "guard", 20, 20, 0),
    recruit("beta", "b2", "wing", 20, 20, 0),
    recruit("beta", "b3", "post", 20, 20, 0),
    "MATCH home=alpha away=beta",
    "ROLLBACK steps=1000",
    "LEADERBOARD metric=budget",
    "EXIT",
])

teams = ["t%02d" % index for index in range(8)]
stress = []
for team in teams:
    stress.append(register(team, 500000))
for team in teams:
    for slot in range(5):
        stress.append(recruit(team, "%s_p%d" % (team, slot),
                              RNG.choice(["guard", "wing", "post"]),
                              RNG.randint(20, 95), RNG.randint(20, 95),
                              RNG.randint(50, 500)))
for _ in range(180):
    team = RNG.choice(teams)
    athlete = "%s_p%d" % (team, RNG.randint(0, 4))
    stress.append(train(team, athlete, RNG.choice(["offense", "defense", "condition"])))
for _ in range(220):
    parts = ["FILTER"]
    if RNG.random() < 0.45:
        parts.append("team=" + RNG.choice(teams))
    if RNG.random() < 0.4:
        parts.append("role=" + RNG.choice(["guard", "wing", "post"]))
    parts.append("min_skill=%d" % RNG.randint(0, 100))
    parts.append("sort=" + RNG.choice(["skill", "stamina", "salary", "id"]))
    parts.append("order=" + RNG.choice(["asc", "desc"]))
    parts.append("limit=%d" % RNG.randint(1, 6))
    stress.append(" ".join(parts))
for _ in range(160):
    stress.append("LEADERBOARD metric=%s order=%s limit=%d" % (
        RNG.choice(["rating", "wins", "budget", "roster"]),
        RNG.choice(["asc", "desc"]), RNG.randint(1, 8)))
for _ in range(20):
    home, away = RNG.sample(teams, 2)
    stress.append("MATCH home=%s away=%s" % (home, away))
for _ in range(20):
    stress.append("ROLLBACK steps=%d" % RNG.randint(1, 3))
stress.append("EXIT")
add_case("19_stress_scale", "stress", "649-command mixed workload at deterministic scale.", stress)

prelude = [
    register("homebase", 1000000), register("roadbase", 1000000),
    recruit("homebase", "hb1", "guard", 70, 70, 100),
    recruit("homebase", "hb2", "wing", 72, 72, 100),
    recruit("homebase", "hb3", "post", 74, 74, 100),
    recruit("roadbase", "rb1", "guard", 68, 68, 100),
    recruit("roadbase", "rb2", "wing", 69, 69, 100),
    recruit("roadbase", "rb3", "post", 70, 70, 100),
]
churn = list(prelude)
for cycle in range(72):
    team = "ch%02d" % cycle
    churn.append(register(team, 200000))
    for slot in range(3):
        churn.append(recruit(team, "c%02da%d" % (cycle, slot),
                             RNG.choice(["guard", "wing", "post"]),
                             RNG.randint(1, 99), RNG.randint(1, 99),
                             RNG.randint(0, 500)))
    churn.append(train(team, "c%02da0" % cycle,
                       RNG.choice(["offense", "defense", "condition"])))
    churn.append("MATCH home=homebase away=roadbase")
    churn.append("ROLLBACK steps=1")
    churn.append("FILTER team=%s sort=skill limit=5" % team)
    churn.append("LEADERBOARD metric=budget limit=5")
    churn.append("ROLLBACK steps=3")
churn.append("EXIT")
add_case("20_stress_adversarial_churn", "stress", "656 commands of create/train/match/undo/query churn.", churn)

assert 20 <= len(MANIFEST) <= 24
assert sum(1 for line in stress if line and line != "EXIT") >= 500
assert sum(1 for line in churn if line and line != "EXIT") >= 500
(ROOT / "manifest.json").write_text(json.dumps({
    "schema_version": "2.0", "task_id": "p353_teambuilder",
    "default_timeout_ms": 2000, "float_tol": None,
    "cases": MANIFEST,
}, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(MANIFEST))
