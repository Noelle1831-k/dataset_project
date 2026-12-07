"""Generate the deterministic TeamManager acceptance corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def emit(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def roster(prefix, count):
    roles = ["GK", "DEF", "MID", "FWD"]
    lines = []
    for index in range(count):
        role = roles[index % 4]
        rating = 55 + (index * 7) % 31
        wage = 300 + (index % 6) * 75
        form = 40 + (index * 11) % 61
        lines.append("SIGN id=%s%02d role=%s rating=%d wage=%d form=%d"
                     % (prefix, index, role, rating, wage, form))
    return lines


cases = []
cases.append(emit(
    "01_smoke_basic", "smoke", "Initialize, sign two players and inspect summaries.",
    ["INIT budget=120000 wage_cap=30000",
     "SIGN id=ada role=MID rating=72 wage=900",
     "SIGN id=bo role=FWD rating=81 wage=1200 form=64",
     "REPORT scope=summary",
     "REPORT scope=leaders limit=2",
     "EXIT"]))
cases.append(emit(
    "02_smoke_workflow", "smoke", "Training, match, single rollback and ordered squad report.",
    ["INIT budget=200000 wage_cap=50000",
     "SIGN id=gk1 role=GK rating=68 wage=700",
     "SIGN id=df1 role=DEF rating=74 wage=850 form=70",
     "SIGN id=mf1 role=MID rating=80 wage=1100 form=80",
     "TRAIN id=mf1 points=5",
     "MATCH opponent=55 tactic=ATTACK",
     "ROLLBACK steps=1",
     "REPORT scope=squad sort=rating order=desc",
     "EXIT"]))
cases.append(emit(
    "03_func_contracts", "functional", "All roles, default form and filtered contract inspection.",
    ["INIT budget=150000 wage_cap=25000",
     "SIGN id=alpha role=GK rating=55 wage=500",
     "SIGN id=bravo role=DEF rating=60 wage=650 form=0",
     "SIGN id=charlie role=MID rating=65 wage=800 form=100",
     "SIGN id=delta role=FWD rating=70 wage=950",
     "REPORT scope=squad role=FWD min_rating=70 sort=wage order=desc limit=5",
     "REPORT scope=summary",
     "EXIT"]))
cases.append(emit(
    "04_func_training", "functional", "Training costs, clamping and undo of the latest session.",
    ["INIT budget=5000 wage_cap=10000",
     "SIGN id=t1 role=MID rating=40 wage=100",
     "TRAIN id=t1 points=1",
     "TRAIN id=t1 points=5",
     "TRAIN id=t1 points=10",
     "REPORT scope=squad",
     "ROLLBACK steps=1",
     "REPORT scope=squad",
     "EXIT"]))
cases.append(emit(
    "05_func_match", "functional", "Win, draw and loss branches across all tactics.",
    ["INIT budget=100000 wage_cap=50000",
     "SIGN id=m1 role=GK rating=90 wage=800 form=100",
     "SIGN id=m2 role=DEF rating=90 wage=800 form=100",
     "SIGN id=m3 role=FWD rating=90 wage=800 form=100",
     "MATCH opponent=20 tactic=ATTACK",
     "MATCH opponent=95 tactic=BALANCED",
     "MATCH opponent=100 tactic=DEFEND",
     "REPORT scope=summary",
     "EXIT"]))
cases.append(emit(
    "06_func_summary", "functional", "Summary averages and median after an uneven roster update.",
    ["INIT budget=300000 wage_cap=50000",
     "SIGN id=p1 role=GK rating=60 wage=500 form=40",
     "SIGN id=p2 role=DEF rating=75 wage=700 form=80",
     "SIGN id=p3 role=MID rating=85 wage=900 form=90",
     "SIGN id=p4 role=FWD rating=91 wage=1100 form=70",
     "TRAIN id=p2 points=4",
     "MATCH opponent=50 tactic=BALANCED",
     "REPORT scope=summary",
     "EXIT"]))
cases.append(emit(
    "07_func_filters", "functional", "Role, rating floor, form, wage and identity ordering.",
    ["INIT budget=250000 wage_cap=40000",
     "SIGN id=k1 role=GK rating=71 wage=400 form=35",
     "SIGN id=d1 role=DEF rating=82 wage=900 form=66",
     "SIGN id=d2 role=DEF rating=76 wage=650 form=88",
     "SIGN id=m1 role=MID rating=88 wage=1200 form=45",
     "SIGN id=f1 role=FWD rating=65 wage=300 form=91",
     "REPORT scope=squad role=DEF sort=rating order=desc",
     "REPORT scope=squad min_rating=80 sort=id order=asc limit=3",
     "REPORT scope=squad sort=form order=asc limit=2",
     "REPORT scope=squad sort=id order=desc limit=4",
     "EXIT"]))
cases.append(emit(
    "08_func_leaders", "functional", "Leaderboard tie-breaking by rating, form and identity.",
    ["INIT budget=220000 wage_cap=35000",
     "SIGN id=zeta role=DEF rating=80 wage=500 form=60",
     "SIGN id=alpha role=MID rating=80 wage=500 form=70",
     "SIGN id=beta role=FWD rating=80 wage=500 form=70",
     "SIGN id=gamma role=GK rating=80 wage=500 form=80",
     "REPORT scope=leaders limit=3",
     "REPORT scope=squad sort=rating order=desc limit=4",
     "EXIT"]))
cases.append(emit(
    "09_func_rollback", "functional", "Nested rollback chain across sign, train and match.",
    ["INIT budget=100000 wage_cap=30000",
     "SIGN id=a role=GK rating=60 wage=400",
     "SIGN id=b role=DEF rating=65 wage=450",
     "SIGN id=c role=MID rating=70 wage=500",
     "TRAIN id=a points=3",
     "MATCH opponent=50 tactic=ATTACK",
     "REPORT scope=summary",
     "ROLLBACK steps=2",
     "REPORT scope=summary",
     "ROLLBACK steps=1",
     "REPORT scope=squad",
     "ROLLBACK steps=2",
     "REPORT scope=summary",
     "EXIT"]))
cases.append(emit(
    "10_func_cross", "functional", "Reset behavior and state carried across command families.",
    ["INIT budget=90000 wage_cap=20000",
     "SIGN id=old role=FWD rating=77 wage=700",
     "MATCH opponent=40 tactic=ATTACK",
     "ROLLBACK steps=1",
     "INIT budget=150000 wage_cap=25000",
     "REPORT scope=summary",
     "SIGN id=new1 role=GK rating=62 wage=500",
     "SIGN id=new2 role=MID rating=84 wage=900 form=85",
     "SIGN id=new3 role=FWD rating=79 wage=800 form=75",
     "TRAIN id=new2 points=4",
     "MATCH opponent=68 tactic=BALANCED",
     "REPORT scope=leaders limit=3",
     "EXIT"]))
cases.append(emit(
    "11_edge_empty", "boundary", "Empty roster reports, missing history and empty match branch.",
    ["INIT budget=100000 wage_cap=1000",
     "REPORT scope=summary",
     "REPORT scope=squad",
     "REPORT scope=leaders",
     "ROLLBACK steps=1",
     "MATCH opponent=50 tactic=BALANCED",
     "TRAIN id=ghost points=1",
     "EXIT"]))
cases.append(emit(
    "12_edge_thresholds", "boundary", "Exact WIN/DRAW/LOSS margins, wage cap and rating cap.",
    ["INIT budget=20000 wage_cap=1500",
     "SIGN id=a role=GK rating=50 wage=500 form=100",
     "SIGN id=b role=DEF rating=50 wage=500 form=100",
     "SIGN id=c role=MID rating=50 wage=500 form=100",
     "MATCH opponent=58 tactic=BALANCED",
     "MATCH opponent=74 tactic=BALANCED",
     "MATCH opponent=75 tactic=BALANCED",
     "SIGN id=d role=FWD rating=50 wage=0 form=100",
     "SIGN id=d role=FWD rating=50 wage=1 form=100",
     "TRAIN id=a points=10",
     "TRAIN id=a points=10",
     "REPORT scope=summary",
     "EXIT"]))
cases.append(emit(
    "13_edge_extremes", "boundary", "Zero budget, zero rating, negative values and maximum limits.",
    ["INIT budget=0 wage_cap=1",
     "SIGN id=zero role=GK rating=0 wage=1",
     "INIT budget=1000 wage_cap=1",
     "SIGN id=zero role=GK rating=0 wage=1 form=0",
     "TRAIN id=zero points=10",
     "REPORT scope=summary",
     "SIGN id=neg role=FWD rating=-5 wage=10",
     "TRAIN id=zero points=0",
     "MATCH opponent=101 tactic=BALANCED",
     "EXIT"]))
cases.append(emit(
    "14_edge_ties", "boundary", "Single-player match rejection and identity-stable tie ordering.",
    ["INIT budget=50000 wage_cap=20000",
     "SIGN id=solo role=FWD rating=99 wage=999 form=99",
     "MATCH opponent=0 tactic=ATTACK",
     "REPORT scope=summary",
     "REPORT scope=leaders limit=5",
     "SIGN id=b role=MID rating=50 wage=100 form=50",
     "SIGN id=a role=MID rating=50 wage=100 form=50",
     "SIGN id=c role=MID rating=50 wage=100 form=50",
     "REPORT scope=squad sort=rating order=desc limit=3",
     "REPORT scope=leaders limit=4",
     "EXIT"]))
cases.append(emit(
    "15_cf_early_exits", "control_flow", "Blank lines, guarded EXIT arguments and hard early termination.",
    ["",
     "INIT budget=80000 wage_cap=20000",
     "SIGN id=guard role=GK rating=66 wage=600",
     "REPORT scope=summary",
     "EXIT extra=1",
     "REPORT scope=squad",
     "",
     "EXIT",
     "SIGN id=never role=FWD rating=90 wage=900",
     "MATCH opponent=0 tactic=ATTACK"]))
cases.append(emit(
    "16_cf_loop_continue", "control_flow", "Alternating recovery, continue and ordered query loops.",
    ["INIT budget=140000 wage_cap=30000",
     "SIGN id=loop1 role=DEF rating=70 wage=700",
     "BOGUS field=1",
     "TRAIN id=ghost points=2",
     "SIGN id=loop1 role=DEF rating=70 wage=700",
     "",
     "REPORT scope=summary",
     "TRAIN id=loop1 points=4",
     "MATCH opponent=30 tactic=ATTACK",
     "REPORT scope=squad role=DEF sort=rating order=desc",
     "MATCH opponent=100 tactic=DEFEND",
     "REPORT scope=leaders limit=2",
     "",
     "EXIT"]))
cases.append(emit(
    "17_err_syntax", "error_handling", "Malformed fields, bad integers, duplicate keys and unknown commands.",
    ["INIT budget=100 wage_cap=500",
     "SIGN id=a role=GK rating=50 wage=100 junk=1",
     "SIGN id=b role=GK rating=fifty wage=100",
     "SIGN id=c role=GK rating=50 wage=100 extra",
     "INIT budget=1 budget=2 wage_cap=100",
     "SIGN id=d role=GK rating=-1 wage=100",
     "SIGN id=e=f role=GK rating=50 wage=100",
     "MOVE id=a",
     "INIT budget=1000",
     "REPORT scope=squad extra=1",
     "EXIT"]))
cases.append(emit(
    "18_err_recovery", "error_handling", "Policy failures followed by snapshot recovery and valid play.",
    ["SIGN id=x role=GK rating=50 wage=100",
     "INIT budget=2000 wage_cap=300",
     "ROLLBACK steps=1",
     "SIGN id=a role=GK rating=50 wage=100",
     "SIGN id=a role=DEF rating=50 wage=100",
     "SIGN id=b role=DEF rating=50 wage=201",
     "SIGN id=b role=DEF rating=50 wage=150",
     "TRAIN id=ghost points=1",
     "TRAIN id=a points=10",
     "SIGN id=c role=FWD rating=90 wage=1",
     "ROLLBACK steps=2",
     "REPORT scope=summary",
     "SIGN id=recover role=MID rating=60 wage=100",
     "TRAIN id=recover points=2",
     "REPORT scope=summary",
     "EXIT"]))
scale = ["INIT budget=1000000 wage_cap=100000"]
scale.extend(roster("s", 24))
players = ["s%02d" % index for index in range(24)]
for index in range(614):
    choice = RNG.randrange(100)
    if choice < 38:
        target = players[RNG.randrange(len(players))]
        points = 1 + RNG.randrange(5)
        scale.append("TRAIN id=%s points=%d" % (target, points))
    elif choice < 70:
        opponent = RNG.randrange(0, 101)
        tactic = ["ATTACK", "BALANCED", "DEFEND"][RNG.randrange(3)]
        scale.append("MATCH opponent=%d tactic=%s" % (opponent, tactic))
    elif choice < 86:
        scale.append("REPORT scope=summary")
    elif choice < 94:
        scale.append("REPORT scope=squad sort=rating order=desc limit=8")
    else:
        scale.append("REPORT scope=leaders limit=5")
scale.append("EXIT")
cases.append(emit("19_stress_scale", "stress",
                  "640-command mixed training, match and report workload.", scale))
churn = ["INIT budget=400000 wage_cap=60000"]
churn.extend(roster("base", 6))
for index in range(40):
    new_id = "churn%02d" % index
    churn.append("SIGN id=%s role=%s rating=%d wage=%d form=%d"
                 % (new_id, ["GK", "DEF", "MID", "FWD"][index % 4],
                    50 + index % 31, 100 + index % 9 * 25, 40 + index % 51))
    churn.append("TRAIN id=%s points=%d" % (new_id, 1 + index % 5))
    churn.append("MATCH opponent=%d tactic=%s"
                 % (25 + index % 51, ["ATTACK", "BALANCED", "DEFEND"][index % 3]))
    churn.append("REPORT scope=summary")
    churn.append("ROLLBACK steps=1")
    churn.append("REPORT scope=squad role=%s limit=3"
                 % ["GK", "DEF", "MID", "FWD"][index % 4])
    churn.append("ROLLBACK steps=1")
    churn.append("ROLLBACK steps=1")
    if index % 8 == 0:
        churn.append("REPORT scope=leaders limit=4")
churn.append("REPORT scope=summary")
churn.append("EXIT")
cases.append(emit("20_stress_adversarial_churn", "stress",
                  "Forty interleaved sign/train/match/rollback/query churn cycles.", churn))

manifest = {
    "schema_version": "2.0",
    "task_id": "p132_teammanager",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                    encoding="utf-8")
print("generated %d cases" % len(cases))
