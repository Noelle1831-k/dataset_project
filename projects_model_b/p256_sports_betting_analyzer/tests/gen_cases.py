"""Deterministic case generator for the Model-B betting analyzer."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES_DIR = ROOT / "tests" / "cases"
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, lines, description, timeout=2000):
    CASES.append({
        "id": case_id, "tag": tag, "in_file": "cases/{}.in".format(case_id),
        "out_file": "cases/{}.out".format(case_id), "expected_exit_code": 0,
        "timeout_ms": timeout, "description": description,
        "_lines": lines,
    })


def reg(mid, league, home, away, hr, ar, ho=250, do=330, ao=280):
    return ("REGISTER id={} league={} home={} away={} hr={} ar={} ho={} do={} ao={}"
            .format(mid, league, home, away, hr, ar, ho, do, ao))


add("01_smoke_basic", "smoke", [
    reg("m1", "prem", "reds", "blues", 72, 58, 220, 320, 280),
    "EVAL id=m1 stake=500",
    "QUERY mode=board k=2",
    "EXIT",
], "Register, evaluate and rank a single opening match.")

add("02_smoke_workflow", "smoke", [
    reg("m1", "prem", "reds", "blues", 72, 58, 220, 320, 280),
    reg("m2", "laliga", "casa", "viaje", 55, 70, 300, 300, 210),
    "UPDATE id=m1 hr=80 ar=52 ho=190",
    "QUERY league=prem sort=edge limit=2",
    "QUERY mode=report",
    "ROLLBACK steps=1",
    "REMOVE id=m2",
    "QUERY mode=report",
    "EXIT",
], "Exercise mutation, query, report and reversal in one session.")

add("03_func_register_update", "functional", [
    reg("a1", "prem", "north", "south", 60, 60),
    reg("a1", "prem", "north", "south", 61, 59),
    "UPDATE id=a1 hr=88 ar=40 ho=180 do=350 ao=420",
    "UPDATE id=a1 bogus=1",
    "UPDATE id=a1 hr=101",
    "UPDATE id=a1 league=laliga status=VOID",
    "QUERY league=laliga sort=prob",
    "EXIT",
], "Registration duplicates, multi-field updates and argument guards.")

add("04_func_remove_rollback", "functional", [
    reg("a", "prem", "alpha", "beta", 65, 55),
    reg("b", "prem", "gamma", "delta", 50, 70),
    "REMOVE id=a",
    "REMOVE id=a",
    "QUERY sort=id",
    "ROLLBACK",
    "QUERY sort=id",
    "EXIT",
], "Removal, not-found recovery and single-step rollback.")

add("05_func_eval_scores", "functional", [
    reg("home", "prem", "reds", "blues", 90, 30, 150, 420, 600),
    reg("away", "prem", "tiny", "giants", 20, 95, 500, 380, 170),
    reg("even", "seriea", "one", "two", 50, 50, 260, 320, 260),
    "EVAL id=home stake=0",
    "EVAL id=away stake=100000",
    "EVAL id=even stake=250",
    "QUERY sort=edge",
    "EXIT",
], "Probability edges across favourite, underdog and level matches.")

add("06_func_query_filter", "functional", [
    reg("q1", "prem", "a", "b", 70, 50, 200, 330, 350),
    reg("q2", "prem", "c", "d", 45, 75, 400, 330, 180),
    reg("q3", "laliga", "e", "f", 55, 55, 260, 310, 280),
    reg("q4", "laliga", "g", "h", 80, 40, 150, 380, 500),
    "UPDATE id=q2 status=VOID",
    "UPDATE id=q4 status=SETTLED",
    "QUERY league=prem status=OPEN sort=prob limit=2",
    "QUERY status=VOID",
    "QUERY sort=id limit=3",
    "EXIT",
], "League/status predicates with probability and ID ordering.")

add("07_func_leaderboard", "functional", [
    reg("b2", "prem", "x", "y", 70, 50, 220, 300, 310),
    reg("b1", "prem", "x", "y", 70, 50, 220, 300, 310),
    reg("b3", "laliga", "x", "y", 70, 50, 220, 300, 310),
    reg("b4", "prem", "u", "v", 30, 80, 500, 340, 190),
    "QUERY mode=board league=prem k=10",
    "QUERY mode=board k=2",
    "EXIT",
], "Equal-edge leaderboard ordering, league scope and top-K cuts.")

add("08_func_report_metrics", "functional", [
    reg("r1", "prem", "a", "b", 90, 20, 140, 450, 700),
    reg("r2", "prem", "c", "d", 70, 40, 210, 340, 380),
    reg("r3", "laliga", "e", "f", 50, 50, 260, 320, 260),
    reg("r4", "laliga", "g", "h", 35, 65, 350, 320, 200),
    reg("r5", "seriea", "i", "j", 20, 90, 600, 360, 150),
    "UPDATE id=r4 status=VOID",
    "UPDATE id=r5 status=SETTLED",
    "QUERY mode=report",
    "EXIT",
], "Report status counters, mean, median, percentile and outliers.")

add("09_func_status_policy", "functional", [
    reg("s1", "prem", "a", "b", 60, 50),
    "UPDATE id=s1 status=VOID",
    "UPDATE id=s1 status=OPEN",
    "UPDATE id=s1 status=SETTLED",
    "UPDATE id=s1 hr=77",
    "EVAL id=s1",
    "EXIT",
], "OPEN/VOID reopen transitions and terminal SETTLED policy.")

add("10_func_rollback_chain", "functional", [
    reg("z1", "prem", "a", "b", 60, 50),
    reg("z2", "prem", "c", "d", 40, 70),
    "UPDATE id=z1 hr=90",
    "REMOVE id=z1",
    "ROLLBACK steps=1",
    "QUERY sort=edge limit=1",
    "ROLLBACK steps=5",
    "QUERY mode=report",
    "ROLLBACK",
    "EXIT",
], "Layered journal history, multi-step reverse and exhaustion.")

add("11_edge_empty", "boundary", [
    "QUERY",
    "QUERY mode=filter",
    "QUERY mode=report",
    "QUERY mode=board",
    "ROLLBACK",
    "EXIT",
], "Empty registry query and report/rollback boundary behavior.")

add("12_edge_thresholds", "boundary", [
    reg("lo", "prem", "a", "b", 0, 100, 101, 1000, 101),
    reg("hi", "prem", "c", "d", 100, 0, 1000, 101, 1000),
    "EVAL id=lo stake=0",
    "UPDATE id=hi hr=100 ar=0 ho=1000 do=101 ao=1000",
    "EVAL id=hi stake=100000",
    "QUERY sort=prob limit=1",
    "QUERY mode=board league=prem k=1",
    "UPDATE id=hi stake=1",
    "EXIT",
], "Exact rating, odds, stake and result-limit endpoints.")

add("13_edge_zero_neg_extremes", "boundary", [
    reg("n1", "prem", "weak", "strong", 0, 100, 900, 500, 120),
    reg("n2", "prem", "strong", "weak", 100, 0, 120, 500, 900),
    "EVAL id=n1 stake=1",
    "EVAL id=n2 stake=100000",
    "QUERY sort=edge limit=2",
    "EXIT",
], "Negative edges, extreme odds and zero rating corners.")

add("14_edge_single_and_ties", "boundary", [
    reg("t2", "prem", "same", "same", 50, 50, 250, 330, 250),
    reg("t1", "prem", "same", "same", 50, 50, 250, 330, 250),
    reg("t3", "prem", "same", "same", 50, 50, 250, 330, 250),
    "QUERY sort=prob",
    "QUERY mode=board k=3",
    "ROLLBACK",
    "QUERY mode=report",
    "EXIT",
], "Identical single records and full three-way tie-breaks.")

add("15_cf_early_exits", "control_flow", [
    "",
    "   ",
    "EVAL id=missing",
    "EXIT extra=1",
    reg("e1", "prem", "a", "b", 64, 52),
    "EVAL id=e1",
    "EXIT",
    "REGISTER id=late league=prem home=x away=y hr=1 ar=1 ho=200 do=300 ao=200",
], "Blank lines, a guarded bad exit attempt and valid early exit.")

add("16_cf_loop_continue_break", "control_flow", [
    "QUERY",
    "BOGUS a=1",
    reg("c1", "prem", "a", "b", 61, 49),
    "UPDATE id=c1 hr=75",
    "UPDATE id=ghost hr=5",
    "QUERY sort=edge limit=1",
    "QUERY mode=report",
    "ROLLBACK steps=1",
    "QUERY",
    "EVAL id=c1 stake=10",
    "EXIT",
], "Alternating continue/guard paths and recovery through the loop.")

add("17_err_syntax_args", "error_handling", [
    "REGISTER",
    "REGISTER id=x league=l home=h away=a hr=50 ar=50 ho=250 do=330 ao=280 stray=1",
    "UPDATE id=x hr=5o",
    "QUERY mode=wat",
    "QUERY limit=0",
    "BOGUS x=1",
    "ROLLBACK steps=-1",
    "EXIT junk=1",
    "EXIT",
], "Malformed tokens, unknown verbs, bad numbers and guarded EXIT args.")

add("18_err_domain_recovery", "error_handling", [
    "EVAL id=ghost",
    "UPDATE id=ghost hr=50",
    reg("d1", "prem", "a", "b", 50, 50),
    reg("d1", "prem", "a", "b", 50, 50),
    "UPDATE id=d1 status=VOID",
    "UPDATE id=d1 status=SETTLED",
    "UPDATE id=d1 hr=99",
    "REMOVE id=d1",
    "ROLLBACK",
    "QUERY mode=report",
    "EVAL id=d1",
    "EXIT",
], "Missing IDs, duplicates and conflicts followed by valid recovery.")

stress = []
ids = ["t" + str(i) for i in range(48)]
for i in range(48):
    stress.append(reg(ids[i], ["prem", "laliga", "seriea"][i % 3], "h" + str(i),
                      "a" + str(i), RNG.randint(0, 100), RNG.randint(0, 100),
                      RNG.randint(110, 600), RNG.randint(200, 500), RNG.randint(110, 600)))
for _ in range(300):
    mid = RNG.choice(ids)
    field = RNG.choice(["hr", "ar", "ho", "do", "ao", "league"])
    if field == "league":
        stress.append("UPDATE id={} league={}".format(mid, RNG.choice(["prem", "laliga", "seriea"])))
    elif field in ("hr", "ar"):
        stress.append("UPDATE id={} {}={}".format(mid, field, RNG.randint(0, 100)))
    else:
        stress.append("UPDATE id={} {}={}".format(mid, field, RNG.randint(110, 1000)))
for _ in range(100):
    stress.append("EVAL id={} stake={}".format(RNG.choice(ids), RNG.randint(0, 100000)))
for _ in range(30):
    mode = RNG.choice(["filter", "board", "report"])
    if mode == "board":
        stress.append("QUERY mode=board k={}".format(RNG.randint(1, 10)))
    elif mode == "report":
        stress.append("QUERY mode=report")
    else:
        stress.append("QUERY sort={} limit={}".format(RNG.choice(["id", "prob", "edge"]), RNG.randint(1, 64)))
for i in range(20):
    stress.append("REMOVE id=" + ids[i])
for _ in range(13):
    stress.append("ROLLBACK steps={}".format(RNG.randint(1, 3)))
stress.append("EXIT")
add("19_stress_scale", "stress", stress, "Five-hundred-plus mixed commands over a full registry.", 4000)

churn = []
for wave in range(12):
    wave_ids = ["w{}_{}".format(wave, i) for i in range(4)]
    for i, mid in enumerate(wave_ids):
        churn.append(reg(mid, ["prem", "laliga"][i % 2], "h{}{}".format(wave, i),
                         "a{}{}".format(wave, i), RNG.randint(10, 90), RNG.randint(10, 90)))
    for mid in wave_ids:
        churn.append("UPDATE id={} hr={} ar={}".format(mid, RNG.randint(0, 100), RNG.randint(0, 100)))
        churn.append("EVAL id={} stake={}".format(mid, RNG.randint(0, 5000)))
    churn.append("QUERY mode=board league=prem k=3")
    churn.append("REMOVE id=" + wave_ids[0])
    churn.append("REMOVE id=" + wave_ids[1])
    churn.append("ROLLBACK steps=2")
    churn.append("QUERY sort=edge limit=2")
    churn.append("REMOVE id=" + wave_ids[1])
    churn.append("EVAL id=" + wave_ids[2])
churn.append("QUERY mode=report")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", churn, "Interleaved create/update/remove/rollback/query waves.", 4000)

CASES_DIR.mkdir(parents=True, exist_ok=True)
for case in CASES:
    lines = case.pop("_lines")
    (ROOT / "tests" / case["in_file"]).write_text("\n".join(lines) + "\n", encoding="utf-8")
    (ROOT / "tests" / case["out_file"]).write_text("", encoding="utf-8")
manifest = {"schema_version": "2.0", "task_id": "p256_sports_betting_analyzer",
            "default_timeout_ms": 2000, "float_tol": None, "cases": CASES}
with (ROOT / "tests" / "manifest.json").open("w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2, sort_keys=True)
    handle.write("\n")
print("generated", len(CASES), "cases")
