import json
import random
from pathlib import Path

root = Path(__file__).resolve().parent
cases_dir = root / "cases"
cases_dir.mkdir(parents=True, exist_ok=True)
rng = random.Random(2026)
cases = []


def add_case(name, tag, description, text):
    if not text.endswith("\n"):
        text += "\n"
    (cases_dir / (name + ".in")).write_text(text, encoding="utf-8")
    cases.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", "Initialize, add one car, score one run, rank and report.",
         "INIT 5000 2\nADD A 500 600 1200\nRUN r1 A 80 -60 100\nTOP 2\nSTATS\nQUIT")

add_case("02_smoke_workflow", "smoke", "Tune, run, rank, undo, delete and rollback across commands.",
         "INIT 6500 3\nADD comet 600 700 1300\nRUN q1 comet 90 120 -150\n"
         "TUNE comet 700 750 1100\nRUN q2 comet -80 -95 140 60\nTOP 3\nUNDO 2\n"
         "STATS\nDEL comet\nUNDO 1\nSTATS\nQUIT")

add_case("03_func_cars", "functional", "Car registration, duplicate guard, tuning and deletion.",
         "INIT 4200 2\nADD alpha 400 500 1200\nADD beta 700 600 1500\nADD alpha 450 500 1200\n"
         "TUNE beta 650 620 1400\nRUN a1 alpha 60 90\nRUN b1 beta -120 75 110\n"
         "DEL alpha\nTOP 4\nSTATS\nUNDO 2\nTOP 2\nSTATS")

add_case("04_func_runs_scoring", "functional", "Corner thresholds, direction combos and flow bonus.",
         "INIT 7200 4\nADD sharp 650 420 1150\nRUN s1 sharp 60\nRUN s2 sharp 75\n"
         "RUN s3 sharp 119\nRUN s4 sharp 120\nRUN s5 sharp 180\nRUN s6 sharp -60 -75 -120 -180\n"
         "ADD mild 300 800 1900\nRUN m1 mild -45 55 -95\nTOP 5\nSTATS")

add_case("05_func_top_ranking", "functional", "Ranking order, ties, count and score filter.",
         "INIT 6000 3\nADD zeta 500 500 1000\nADD alpha 500 500 1000\nADD mid 600 550 1200\n"
         "RUN q1 zeta 100 -90\nRUN q2 alpha 100 -90\nRUN q3 mid 130 140\n"
         "RUN q4 zeta 70\nRUN q5 mid 40 50\nTOP 3\nTOP 10 90000\nTOP 2 200000\nSTATS")

add_case("06_func_tune_delete", "functional", "Tuning changes later scores and deletion hides runs.",
         "INIT 5500 2\nADD car 350 400 1600\nRUN before car 80 90\nTUNE car 850 800 900\n"
         "RUN after car 80 90\nTOP 2\nDEL car\nTOP 2\nSTATS\nUNDO 1\nTOP 2\nSTATS")

add_case("07_func_undo", "functional", "Repeated inverse replay over add, tune, run and delete.",
         "INIT 5000 2\nADD A 500 500 1000\nTUNE A 600 700 1200\nRUN r1 A 90 -90\n"
         "ADD B 800 850 850\nRUN r2 B 120 130\nDEL A\nUNDO 3\nTOP 3\nSTATS\n"
         "UNDO 2\nTOP 1\nSTATS\nUNDO 3\nSTATS")

add_case("08_func_stats", "functional", "Aggregate total, integer average, best and leader.",
         "INIT 8000 5\nADD fast 900 900 800\nADD heavy 900 900 2000\n"
         "RUN f1 fast 180\nRUN f2 fast -180\nRUN h1 heavy 180\nRUN h2 heavy -180\n"
         "STATS\nDEL heavy\nSTATS\nTUNE fast 100 100 2000\nRUN f3 fast 180\nSTATS")

add_case("09_func_chain_bonus", "functional", "Same-sign combo cap versus alternating directions.",
         "INIT 6800 3\nADD c 620 610 1250\nRUN same4 c 80 100 120 150\n"
         "RUN alt4 c 80 -100 120 -150\nRUN same3 c -60 -90 -120\n"
         "RUN mixed c 30 90 -50 160 -170\nTOP 4 100000\nSTATS")

add_case("10_func_query_filter", "functional", "Filtered leaderboard windows with exact minima.",
         "INIT 5100 3\nADD A 450 500 1200\nADD B 650 700 1100\nADD C 850 800 1000\n"
         "ADD D 250 300 1800\nRUN a1 A 40 50\nRUN b1 B 70 80\nRUN c1 C 120 130\n"
         "RUN d1 D 180\nRUN c2 C -150\nTOP 4 0\nTOP 4 150000\nTOP 2 250000\nTOP 1 999999\nSTATS")

add_case("11_edge_empty", "boundary", "Blank and whitespace-only input produces no output.",
         "\n   \n\t\n")

add_case("12_edge_thresholds", "boundary", "Exact 69/70/119/120 and grip equality versus just below.",
         "INIT 7000 4\nADD g180 600 180 1200\nADD g179 600 179 1200\n"
         "RUN t1 g180 180\nRUN t2 g179 180\nRUN t3 g180 120\nRUN t4 g180 119\n"
         "RUN t5 g180 70\nRUN t6 g180 69\nRUN t7 g180 -120 -119\nTOP 6\nSTATS")

add_case("13_edge_zero_neg_extremes", "boundary", "Reject zero and out-of-range angles, accept signed extremes.",
         "INIT 1000 1\nADD z 100 100 2000\nRUN bad1 z 0\nRUN bad2 z 181\n"
         "RUN bad3 z -181\nRUN neg z -180\nRUN pos z 180\nRUN pair z -180 180\n"
         "TOP 2\nSTATS")

add_case("14_edge_single_and_ties", "boundary", "Single-corner runs and lexicographic tie breaks.",
         "INIT 6000 2\nADD beta 500 500 1000\nADD alpha 500 500 1000\nADD gamma 500 500 1000\n"
         "RUN q1 beta 100 -90\nRUN q2 alpha 100 -90\nRUN q3 gamma 100 -90\n"
         "RUN q4 beta 30\nTOP 3\nUNDO 1\nTOP 3 0\nSTATS")

add_case("15_cf_early_exits", "control_flow", "QUIT stops the stream immediately; later lines are ignored.",
         "INIT 5000 2\nADD A 500 600 1200\nRUN first A 80 -70\nTOP 2\nQUIT\n"
         "ADD B 500 600 1200\nRUN after B 60\nSTATS")

add_case("16_cf_loop_continue_break", "control_flow", "Combo accumulation, clamped undo and K clamping.",
         "INIT 5600 3\nADD A 500 500 1200\nRUN r1 A 40 60 80 100\n"
         "RUN r2 A 40 -60 80 -100\nRUN r3 A -30 -60 -90\n"
         "RUN r4 A 120 130 140 150 160\nUNDO 100\nUNDO 1\nUNDO 50\nTOP 100\nSTATS\n")

add_case("17_err_syntax_args", "error_handling", "Syntax, arity, type and range failures followed by recovery.",
         "INIT 5000 2\nBOGUS\nADD only\nADD bad! 500 600 1200\nADD n1 99 600 1200\n"
         "ADD n2 500 901 1200\nADD n3 500 600 799\nTUNE ghost 500 600 1200\n"
         "RUN r1 ghost 60\nRUN r2 A 0\nRUN r3 A 181\nTOP\nTOP 0\nTOP 1 -1\n"
         "STATS extra\nUNDO 0\nUNDO 101\nADD Good_1 500 600 1200\nRUN ok Good_1 60 -70\n"
         "TOP 2\nSTATS")

add_case("18_err_domain_recovery", "error_handling", "Duplicate ids, missing cars and empty undo recover cleanly.",
         "INIT 4800 2\nADD A 500 500 1200\nADD A 600 600 1000\n"
         "TUNE missing 500 500 1200\nDEL missing\nRUN rr A 80\nRUN rr A 60\n"
         "RUN zz A -181\nUNDO 1\nTOP 2\nADD B 700 650 1100\n"
         "RUN good A 90 100\nRUN good2 B -90 -100\nDEL A\nDEL A\nUNDO 2\nSTATS")

stress = ["INIT 6200 3"]
for i in range(30):
    power = rng.randint(100, 900)
    grip = rng.randint(100, 900)
    weight = rng.randint(800, 2000)
    stress.append("ADD s%d %d %d %d" % (i, power, grip, weight))
angles = [-180, -150, -120, -90, -70, -60, -30, 30, 60, 70, 90, 120, 150, 180]
for i in range(280):
    car = "s%d" % rng.randrange(30)
    count = rng.randint(1, 5)
    selected = [rng.choice(angles) for _ in range(count)]
    stress.append("RUN s%04d %s %s" % (i, car, " ".join(str(a) for a in selected)))
for i in range(140):
    car = "s%d" % rng.randrange(30)
    stress.append("TUNE %s %d %d %d" % (
        car, rng.randint(100, 900), rng.randint(100, 900), rng.randint(800, 2000)))
for _ in range(20):
    stress.append("TOP 5")
for _ in range(40):
    stress.append("STATS")
for _ in range(20):
    stress.append("UNDO 1")
for i in range(280, 340):
    car = "s%d" % rng.randrange(30)
    count = rng.randint(1, 5)
    selected = [rng.choice(angles) for _ in range(count)]
    stress.append("RUN s%04d %s %s" % (i, car, " ".join(str(a) for a in selected)))
for i in range(30, 40):
    stress.append("ADD s%d %d %d %d" % (
        i, rng.randint(100, 900), rng.randint(100, 900), rng.randint(800, 2000)))
for _ in range(8):
    stress.append("TOP 8")
for _ in range(5):
    stress.append("STATS")
add_case("19_stress_scale", "stress", "Large deterministic session with tuning, ranking and stats.", "\n".join(stress))

churn = ["INIT 4400 2"]
run_number = 0
for step in range(120):
    slot = rng.randrange(10)
    churn.append("ADD churn%d %d %d %d" % (
        slot, rng.randint(100, 900), rng.randint(100, 900), rng.randint(800, 2000)))
    slot = rng.randrange(10)
    churn.append("TUNE churn%d %d %d %d" % (
        slot, rng.randint(100, 900), rng.randint(100, 900), rng.randint(800, 2000)))
    slot = rng.randrange(10)
    count = rng.randint(1, 5)
    selected = [rng.choice(angles) for _ in range(count)]
    churn.append("RUN churn%04d churn%d %s" % (
        run_number, slot, " ".join(str(a) for a in selected)))
    run_number += 1
    action = rng.randrange(4)
    if action == 0:
        churn.append("DEL churn%d" % rng.randrange(10))
    elif action == 1:
        churn.append("UNDO %d" % rng.randint(1, 3))
    elif action == 2:
        churn.append("TOP 3")
    else:
        churn.append("STATS")
    action = rng.randrange(3)
    if action == 0:
        churn.append("TOP 2")
    elif action == 1:
        churn.append("STATS")
    else:
        churn.append("UNDO 1")
add_case("20_stress_adversarial_churn", "stress", "Interleaved add, tune, delete, run, undo and queries.", "\n".join(churn))

manifest = {
    "schema_version": "2.0",
    "task_id": "p062_extreme_drift",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(root / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(cases), "cases")
