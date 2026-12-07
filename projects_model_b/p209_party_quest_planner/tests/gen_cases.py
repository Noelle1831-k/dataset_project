"""Generate the deterministic 20-case Model-B planner corpus."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)
CASES_DATA = []


def add(case_id, tag, description, lines):
    """Register one case and its prompt lines."""
    CASES_DATA.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "lines": lines,
    })


add("01_smoke_basic", "smoke", "Party creation, registration, assignment, and detail report.", [
    "INIT party=IRONWOLVES capacity=6",
    "REGISTER member=M1 name=ARA role=tank",
    "REGISTER member=M2 name=BEX role=healer",
    "REGISTER member=M3 name=CYR role=dps",
    "QUEST quest=Q1 title=EMBERCAVE difficulty=2 reward=120",
    "QUEST quest=Q2 title=SUNKENPATH difficulty=3 reward=260",
    "ASSIGN quest=Q1 member=M1",
    "ASSIGN quest=Q1 member=M2",
    "ADVANCE quest=Q1 points=100",
    "REPORT view=quest id=Q1",
    "REPORT view=summary",
])
add("02_smoke_workflow", "smoke", "Two quests, completion rewards, member ranking, clean exit.", [
    "INIT party=DAWN capacity=5",
    "REGISTER member=T1 name=TARA role=tank",
    "REGISTER member=H1 name=HELA role=healer",
    "REGISTER member=D1 name=DRIX role=dps",
    "QUEST quest=Q1 title=THORNMAZE difficulty=1 reward=80",
    "ASSIGN quest=Q1 member=T1",
    "ADVANCE quest=Q1 points=50",
    "ADVANCE quest=Q1 points=50",
    "QUEST quest=Q2 title=GIANTSTAIR difficulty=3 reward=300",
    "ASSIGN quest=Q2 member=T1",
    "ASSIGN quest=Q2 member=H1",
    "ASSIGN quest=Q2 member=D1",
    "ADVANCE quest=Q2 points=100",
    "REPORT view=members sort=points",
    "REPORT view=summary",
    "EXIT",
])
add("03_func_register", "functional", "Repository registration, slots, role counts, and sorted members.", [
    "INIT party=SILVER capacity=7",
    "REGISTER member=A1 name=ALPHA role=tank",
    "REGISTER member=B2 name=BRONZE role=healer",
    "REGISTER member=C3 name=COBALT role=dps",
    "REGISTER member=D4 name=DELTA role=support",
    "REGISTER member=E5 name=ECHO role=tank",
    "REPORT view=members sort=id",
    "REPORT view=members role=tank",
    "REPORT view=summary",
])
add("04_func_quest", "functional", "Quest creation with varied rewards and filter/sort combinations.", [
    "INIT party=FORGE capacity=5",
    "REGISTER member=M1 name=MIRA role=tank",
    "REGISTER member=M2 name=NOVA role=healer",
    "REGISTER member=M3 name=ORIN role=dps",
    "QUEST quest=Q1 title=COPPERVEIN difficulty=1 reward=50",
    "QUEST quest=Q2 title=VOIDSPIRE difficulty=5 reward=400",
    "QUEST quest=Q3 title=IRONPASS difficulty=3 reward=180",
    "QUEST quest=Q4 title=MISTFALL difficulty=2 reward=250",
    "REPORT view=quests sort=reward",
    "REPORT view=quests min_difficulty=3 sort=difficulty",
    "REPORT view=summary",
])
add("05_func_assign", "functional", "Three-member assignment, role-aware filtering, and team details.", [
    "INIT party=WARDENS capacity=8",
    "REGISTER member=M1 name=ASH role=tank",
    "REGISTER member=M2 name=BLY role=healer",
    "REGISTER member=M3 name=CRU role=dps",
    "REGISTER member=M4 name=DUS role=support",
    "QUEST quest=Q1 title=BLACKFANG difficulty=4 reward=420",
    "QUEST quest=Q2 title=GLASSROAD difficulty=2 reward=110",
    "ASSIGN quest=Q1 member=M1",
    "ASSIGN quest=Q1 member=M2",
    "ASSIGN quest=Q1 member=M3",
    "ASSIGN quest=Q2 member=M4",
    "ASSIGN quest=Q2 member=M1",
    "REPORT view=quests sort=status",
    "REPORT view=quest id=Q1",
    "REPORT view=members role=dps",
])
add("06_func_advance", "functional", "Threshold crossings, team bonuses, and completion credit.", [
    "INIT party=EMBER capacity=6",
    "REGISTER member=M1 name=RHEA role=tank",
    "REGISTER member=M2 name=SOL role=healer",
    "REGISTER member=M3 name=TYR role=dps",
    "QUEST quest=Q1 title=CINDERHALL difficulty=3 reward=200",
    "ASSIGN quest=Q1 member=M1",
    "ASSIGN quest=Q1 member=M2",
    "ASSIGN quest=Q1 member=M3",
    "ADVANCE quest=Q1 points=90",
    "ADVANCE quest=Q1 points=90",
    "ADVANCE quest=Q1 points=90",
    "QUEST quest=Q2 title=SHORTWALK difficulty=2 reward=90",
    "ASSIGN quest=Q2 member=M1",
    "ADVANCE quest=Q2 points=50",
    "REPORT view=quest id=Q1",
    "REPORT view=members sort=points",
])
add("07_func_rollback", "functional", "One-step and two-step rollback restore snapshots and counters.", [
    "INIT party=ANVIL capacity=5",
    "REGISTER member=M1 name=KAI role=tank",
    "REGISTER member=M2 name=LUM role=healer",
    "QUEST quest=Q1 title=STONEHEART difficulty=2 reward=180",
    "ASSIGN quest=Q1 member=M1",
    "ADVANCE quest=Q1 points=100",
    "REPORT view=quest id=Q1",
    "ROLLBACK steps=1",
    "REPORT view=quest id=Q1",
    "ROLLBACK steps=2",
    "REPORT view=summary",
    "ASSIGN quest=Q1 member=M2",
    "ADVANCE quest=Q1 points=100",
    "REPORT view=history limit=4",
])
add("08_func_report", "functional", "Quest detail after two advances, history limit, and journal state.", [
    "INIT party=LANTERN capacity=4",
    "REGISTER member=M1 name=PIA role=tank",
    "REGISTER member=M2 name=QUIN role=healer",
    "QUEST quest=Q1 title=MOONWELL difficulty=2 reward=160",
    "ASSIGN quest=Q1 member=M1",
    "ASSIGN quest=Q1 member=M2",
    "ADVANCE quest=Q1 points=100",
    "ADVANCE quest=Q1 points=90",
    "REPORT view=quest id=Q1",
    "REPORT view=history limit=3",
    "REPORT view=summary",
])
add("09_func_filters", "functional", "Open, active, and done filters by status, role, and range.", [
    "INIT party=VERDANT capacity=6",
    "REGISTER member=M1 name=ROOK role=tank",
    "REGISTER member=M2 name=SAGE role=healer",
    "REGISTER member=M3 name=FLINT role=dps",
    "REGISTER member=M4 name=WISP role=support",
    "QUEST quest=Q1 title=DEWSTEP difficulty=1 reward=70",
    "ASSIGN quest=Q1 member=M1",
    "ADVANCE quest=Q1 points=100",
    "QUEST quest=Q2 title=HOLLOWREED difficulty=2 reward=140",
    "ASSIGN quest=Q2 member=M2",
    "QUEST quest=Q3 title=UNCLAIMED difficulty=4 reward=360",
    "QUEST quest=Q4 title=DEEPROOT difficulty=5 reward=450",
    "ASSIGN quest=Q4 member=M1",
    "ASSIGN quest=Q4 member=M2",
    "ADVANCE quest=Q4 points=20",
    "REPORT view=quests status=open sort=id",
    "REPORT view=quests status=active role=healer sort=progress",
    "REPORT view=quests sort=status",
    "REPORT view=quests limit=2 sort=reward",
    "REPORT view=members role=tank",
])
add("10_func_leaderboard", "functional", "Cross-quest reward accumulation and top-K member ordering.", [
    "INIT party=CHAMPION capacity=6",
    "REGISTER member=M1 name=AVEL role=tank",
    "REGISTER member=M2 name=BRIO role=healer",
    "REGISTER member=M3 name=CASS role=dps",
    "REGISTER member=M4 name=DUNE role=support",
    "REGISTER member=M5 name=ELM role=dps",
    "QUEST quest=Q1 title=FIRSTBLOOD difficulty=1 reward=100",
    "ASSIGN quest=Q1 member=M1",
    "ASSIGN quest=Q1 member=M2",
    "ADVANCE quest=Q1 points=100",
    "QUEST quest=Q2 title=LONGNIGHT difficulty=2 reward=300",
    "ASSIGN quest=Q2 member=M3",
    "ASSIGN quest=Q2 member=M4",
    "ASSIGN quest=Q2 member=M5",
    "ADVANCE quest=Q2 points=100",
    "ADVANCE quest=Q2 points=100",
    "QUEST quest=Q3 title=FINALCALL difficulty=1 reward=40",
    "ASSIGN quest=Q3 member=M1",
    "ADVANCE quest=Q3 points=100",
    "REPORT view=members sort=points limit=3",
    "REPORT view=members sort=completed",
    "REPORT view=summary",
])
add("11_edge_empty", "boundary", "Empty state, blank lines, empty collections, and early exit.", [
    "  ",
    "REPORT view=summary",
    "REPORT view=quests",
    "REPORT view=members",
    "ROLLBACK steps=1",
    "INIT party=ZERO capacity=2",
    "REPORT view=quests status=done",
    "REPORT view=history",
    "EXIT",
])
add("12_edge_thresholds", "boundary", "Exact 25/50/75/100 percent alert boundaries.", [
    "INIT party=LEDGER capacity=3",
    "REGISTER member=M1 name=SINGLE role=tank",
    "QUEST quest=Q1 title=FOURTHS difficulty=4 reward=200",
    "ASSIGN quest=Q1 member=M1",
    "ADVANCE quest=Q1 points=95",
    "ADVANCE quest=Q1 points=95",
    "ADVANCE quest=Q1 points=95",
    "ADVANCE quest=Q1 points=95",
    "REPORT view=quest id=Q1",
    "REPORT view=summary",
])
add("13_edge_extremes", "boundary", "Zero, negative, oversized, and floor-limit values with recovery.", [
    "INIT party=EDGE capacity=3",
    "REGISTER member=M1 name=MIN role=tank",
    "REGISTER member=M2 name=MAX role=dps",
    "QUEST quest=Q1 title=BADDIFF difficulty=-1 reward=10",
    "QUEST quest=Q1 title=BADREWARD difficulty=1 reward=0",
    "QUEST quest=Q1 title=GOOD difficulty=2 reward=10",
    "ASSIGN quest=Q1 member=M1",
    "ADVANCE quest=Q1 points=0",
    "ADVANCE quest=Q1 points=-5",
    "ADVANCE quest=Q1 points=101",
    "ADVANCE quest=Q1 points=999999",
    "ADVANCE quest=Q1 points=1",
    "ROLLBACK steps=0",
    "ROLLBACK steps=9",
    "REPORT view=quest id=Q1",
    "REPORT view=summary",
])
add("14_edge_ties", "boundary", "Single member, equal quest metrics, id tie-breaks, and limit sweeps.", [
    "INIT party=SOLO capacity=2",
    "REGISTER member=M1 name=ONE role=tank",
    "QUEST quest=Q2 title=BETA difficulty=1 reward=100",
    "QUEST quest=Q10 title=ALPHA difficulty=1 reward=100",
    "QUEST quest=Q1 title=OMEGA difficulty=1 reward=100",
    "QUEST quest=Q20 title=GAMMA difficulty=1 reward=100",
    "ASSIGN quest=Q2 member=M1",
    "ADVANCE quest=Q2 points=100",
    "REPORT view=quests sort=id limit=2",
    "REPORT view=quests sort=reward limit=3",
    "REPORT view=quests sort=progress limit=2",
    "REPORT view=members sort=points limit=1",
])
add("15_cf_early_exit", "control_flow", "Malformed and valid guards before a clean early exit.", [
    "",
    "BOGUS",
    "INIT party=EARLY capacity=3",
    "EXIT extra=1",
    "report view=summary",
    "EXIT",
    "INIT party=LATE capacity=3",
])
add("16_cf_loop_guard", "control_flow", "Loop continuation through errors, blanks, and recovery.", [
    "INIT party=GUARD capacity=4",
    "REGISTER member=M1 name=ALP role=tank",
    "REGISTER member=M1 name=BAD role=mage",
    "QUEST quest=Q1 title=WARD difficulty=1 reward=60",
    "ASSIGN quest=Q1 member=NOPE",
    "ASSIGN quest=Q1 member=M1",
    "ADVANCE quest=Q1 points=0",
    "ADVANCE quest=Q1 points=100",
    "ROLLBACK steps=5",
    "REPORT view=quests",
    "REPORT view=summary",
    "QUIT",
])
add("17_err_syntax", "error_handling", "Missing, extra, duplicate, and mistyped command arguments.", [
    "INIT",
    "INIT party=X capacity=1 extra=2",
    "INIT party=X party=Y capacity=2",
    "BOGUS",
    "INIT party=X capacity=abc",
    "INIT party=X capacity=4",
    "REGISTER member=M1 role=tank",
    "REGISTER member=M1 name=N role=mage",
    "QUEST quest=Q1 title=T difficulty=1",
    "ASSIGN quest=Q1",
    "REPORT view=nope",
    "REPORT view=quests sort=unknown",
    "REPORT view=summary",
])
add("18_err_recovery", "error_handling", "Domain conflicts followed by valid recovery and rollback.", [
    "INIT party=RECOVER capacity=4",
    "INIT party=AGAIN capacity=4",
    "REGISTER member=M1 name=A role=tank",
    "REGISTER member=M1 name=B role=healer",
    "REGISTER member=M2 name=C role=healer",
    "REGISTER member=M3 name=D role=dps",
    "REGISTER member=M4 name=E role=support",
    "REGISTER member=M5 name=F role=tank",
    "QUEST quest=Q1 title=CONFLICT difficulty=1 reward=80",
    "QUEST quest=Q1 title=AGAIN difficulty=3 reward=200",
    "ASSIGN quest=Q1 member=M1",
    "ASSIGN quest=Q1 member=M1",
    "ASSIGN quest=Q1 member=M2",
    "ASSIGN quest=Q1 member=M3",
    "ASSIGN quest=Q1 member=M4",
    "ADVANCE quest=Q1 points=100",
    "ASSIGN quest=Q1 member=M4",
    "ADVANCE quest=Q1 points=100",
    "ROLLBACK steps=99",
    "REPORT view=summary",
    "ROLLBACK steps=1",
    "REPORT view=quest id=Q1",
])
add("19_stress_scale", "stress", "Ninety quests and 560 deterministic commands at party scale.", [
])
STRESS = CASES_DATA[-1]["lines"]
STRESS.extend(["INIT party=RAID capacity=12"])
ROLES = ("tank", "healer", "dps", "support")
for i in range(1, 9):
    STRESS.append("REGISTER member=M%02d name=HERO%d role=%s"
                  % (i, i, ROLES[(i - 1) % 4]))
for i in range(1, 91):
    qid = "Q%03d" % i
    difficulty = 1 + i % 4
    reward = 10 + (i * 7) % 491
    STRESS.append("QUEST quest=%s title=SCALE%03d difficulty=%d reward=%d"
                  % (qid, i, difficulty, reward))
    STRESS.append("ASSIGN quest=%s member=M01" % qid)
    STRESS.append("ASSIGN quest=%s member=M02" % qid)
    for k in range(3):
        points = 20 + (i * 13 + k * 31) % 81
        STRESS.append("ADVANCE quest=%s points=%d" % (qid, points))
    if i % 15 == 0:
        STRESS.append("REPORT view=summary")
    if i % 10 == 0:
        STRESS.append("REPORT view=quests status=active limit=5")
add("20_stress_churn", "stress", "Interleaved quest create, assign, advance, rollback, and query churn.", [
])
CHURN = CASES_DATA[-1]["lines"]
CHURN.extend(["INIT party=CHURN capacity=8"])
for i in range(1, 7):
    CHURN.append("REGISTER member=M%d name=CH%d role=%s"
                 % (i, i, ROLES[(i - 1) % 4]))
for i in range(1, 131):
    qid = "Q%03d" % i
    member = "M%d" % (1 + i % 6)
    difficulty = RNG.randint(1, 5)
    reward = RNG.randint(10, 500)
    points = RNG.randint(1, 100)
    CHURN.append("QUEST quest=%s title=CHURN%03d difficulty=%d reward=%d"
                 % (qid, i, difficulty, reward))
    CHURN.append("ASSIGN quest=%s member=%s" % (qid, member))
    CHURN.append("ADVANCE quest=%s points=%d" % (qid, points))
    if i % 3 == 0:
        CHURN.append("ROLLBACK steps=%d" % RNG.randint(1, 2))
    else:
        CHURN.append("REPORT view=quests limit=3")
    if i % 10 == 0:
        CHURN.append("REPORT view=history limit=5")
    if i % 20 == 0:
        CHURN.append("REPORT view=summary")

CASES.mkdir(parents=True, exist_ok=True)
for item in CASES_DATA:
    path = CASES / (item["id"] + ".in")
    text = "\n".join(item["lines"]) + "\n"
    path.write_text(text, encoding="utf-8")

manifest_cases = []
for item in CASES_DATA:
    manifest_cases.append({
        "id": item["id"],
        "tag": item["tag"],
        "in_file": item["in_file"],
        "out_file": item["out_file"],
        "expected_exit_code": item["expected_exit_code"],
        "timeout_ms": item["timeout_ms"],
        "description": item["description"],
    })
manifest = {
    "schema_version": "2.0",
    "task_id": "p209_party_quest_planner",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                    encoding="utf-8")
print("generated %d cases" % len(CASES_DATA))
