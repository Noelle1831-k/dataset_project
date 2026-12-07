"""Generate the fixed 20-case protocol suite and manifest."""
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
CASES.mkdir(parents=True, exist_ok=True)


def text(lines):
    return "\n".join(lines) + "\n"


base = []
base.append(("01_smoke_basic", "smoke", "Basic registration, injury logging, and planning.",
             text(["", "REGISTER id=a1 name=Alex sport=soccer readiness=78",
                   "LOG athlete=a1 injury=ankle severity=3 days=21",
                   "PLAN athlete=a1", "EXIT"])))
base.append(("02_smoke_workflow", "smoke", "Two-athlete workflow with update, filter, rollback.",
             text(["REGISTER id=a1 name=Alex sport=soccer readiness=78",
                   "REGISTER id=a2 name=Blair sport=running readiness=88",
                   "LOG athlete=a1 injury=ankle severity=4 days=30",
                   "LOG athlete=a2 injury=knee severity=2 days=14",
                   "UPDATE episode=E2 progress=100",
                   "FILTER status=rehab",
                   "ROLLBACK steps=1",
                   "PLAN athlete=a2", "QUIT"])))

base.append(("03_func_register_lifecycle", "functional", "Sport roster and duplicate registration.",
             text(["REGISTER id=r1 sport=running readiness=90",
                   "REGISTER id=s1 sport=soccer readiness=80",
                   "REGISTER id=b1 sport=basketball readiness=70",
                   "REGISTER id=w1 sport=swimming readiness=60",
                   "REGISTER id=c1 sport=cycling readiness=50",
                   "REGISTER id=t1 sport=tennis readiness=40",
                   "REGISTER id=r1 sport=tennis readiness=99",
                   "PLAN athlete=r1", "FILTER", "EXIT"])))
base.append(("04_func_log_filters", "functional", "Injury logging and predicate combinations.",
             text(["REGISTER id=a1 sport=soccer readiness=80",
                   "REGISTER id=a2 sport=running readiness=90",
                   "REGISTER id=a3 sport=tennis readiness=70",
                   "LOG athlete=a1 injury=ankle severity=4 days=30",
                   "LOG athlete=a1 injury=knee severity=2 days=90",
                   "LOG athlete=a2 injury=shoulder severity=5 days=10",
                   "LOG athlete=a3 injury=calf severity=3 days=45",
                   "FILTER min_severity=3", "FILTER sport=soccer",
                   "FILTER status=open", "EXIT"])))
base.append(("05_func_update_status", "functional", "Progress-to-status transitions at exact edges.",
             text(["REGISTER id=a1 sport=cycling readiness=70",
                   "LOG athlete=a1 injury=ankle severity=4 days=30",
                   "LOG athlete=a1 injury=knee severity=3 days=60",
                   "LOG athlete=a1 injury=wrist severity=2 days=10",
                   "UPDATE episode=E1 progress=0", "UPDATE episode=E1 progress=1",
                   "UPDATE episode=E1 progress=49", "UPDATE episode=E1 progress=50",
                   "UPDATE episode=E1 progress=99", "UPDATE episode=E1 progress=100",
                   "FILTER", "PLAN athlete=a1", "EXIT"])))
base.append(("06_func_plan_policy", "functional", "Advice bands driven by score and active count.",
             text(["REGISTER id=a1 sport=swimming readiness=100",
                   "REGISTER id=a2 sport=swimming readiness=95",
                   "REGISTER id=a3 sport=soccer readiness=75",
                   "REGISTER id=a4 sport=running readiness=80",
                   "REGISTER id=a5 sport=tennis readiness=40",
                   "LOG athlete=a2 injury=arm severity=3 days=20",
                   "LOG athlete=a3 injury=ankle severity=4 days=20",
                   "LOG athlete=a4 injury=calf severity=1 days=1",
                   "LOG athlete=a4 injury=hip severity=1 days=1",
                   "LOG athlete=a5 injury=knee severity=5 days=60",
                   "PLAN athlete=a1", "PLAN athlete=a2", "PLAN athlete=a3",
                   "PLAN athlete=a4", "PLAN athlete=a5", "EXIT"])))
base.append(("07_func_filter_ties", "functional", "Filter ordering and identifier tie-breaks.",
             text(["REGISTER id=a1 sport=soccer readiness=80",
                   "REGISTER id=a2 sport=running readiness=75",
                   "LOG athlete=a1 injury=ankle severity=3 days=20",
                   "LOG athlete=a1 injury=knee severity=3 days=20",
                   "LOG athlete=a1 injury=hip severity=5 days=1",
                   "LOG athlete=a2 injury=shin severity=5 days=2",
                   "FILTER", "FILTER sport=soccer",
                   "UPDATE episode=E1 progress=100", "FILTER status=open",
                   "FILTER status=cleared", "EXIT"])))
base.append(("08_func_leaderboard_rank", "functional", "Leaderboard score ties and top-K cutoff.",
             text(["REGISTER id=a1 sport=soccer readiness=90",
                   "REGISTER id=a2 sport=soccer readiness=90",
                   "REGISTER id=a3 sport=running readiness=90",
                   "REGISTER id=a4 sport=running readiness=40",
                   "LOG athlete=a4 injury=knee severity=5 days=90",
                   "LOG athlete=a4 injury=ankle severity=5 days=90",
                   "LEADERBOARD top=2", "LEADERBOARD top=3",
                   "LEADERBOARD top=20 sport=soccer", "EXIT"])))
base.append(("09_func_rollback_chain", "functional", "Multi-step rollback and post-rollback reuse.",
             text(["REGISTER id=a1 sport=basketball readiness=82",
                   "REGISTER id=a2 sport=tennis readiness=64",
                   "LOG athlete=a1 injury=ankle severity=3 days=12",
                   "UPDATE episode=E1 progress=100",
                   "ROLLBACK steps=2", "PLAN athlete=a1",
                   "LOG athlete=a1 injury=ankle severity=3 days=12",
                   "ROLLBACK steps=99", "PLAN athlete=a1", "FILTER", "EXIT"])))
base.append(("10_func_cross_state", "functional", "Cross-command state after update and rollback.",
             text(["REGISTER id=a1 sport=soccer readiness=72",
                   "REGISTER id=a2 sport=soccer readiness=72",
                   "LOG athlete=a1 injury=ankle severity=4 days=40",
                   "LOG athlete=a2 injury=knee severity=5 days=20",
                   "UPDATE episode=E1 progress=100", "FILTER status=cleared",
                   "LEADERBOARD top=2", "ROLLBACK steps=1",
                   "PLAN athlete=a1", "UPDATE episode=E1 progress=100",
                   "PLAN athlete=a1", "FILTER status=cleared", "EXIT"])))

base.append(("11_edge_empty", "boundary", "Empty state, blank lines, and history guard.",
             text(["", "   ", "FILTER", "LEADERBOARD top=20",
                   "ROLLBACK steps=1", "", "EXIT"])))
base.append(("12_edge_thresholds", "boundary", "Exact readiness, severity, days, progress, and filters.",
             text(["REGISTER id=low sport=swimming readiness=0",
                   "REGISTER id=high sport=cycling readiness=100",
                   "LOG athlete=low injury=knee severity=5 days=365",
                   "LOG athlete=high injury=ankle severity=1 days=1",
                   "UPDATE episode=E1 progress=49", "UPDATE episode=E1 progress=50",
                   "UPDATE episode=E2 progress=99", "UPDATE episode=E2 progress=100",
                   "FILTER min_severity=1", "FILTER min_severity=5",
                   "LEADERBOARD top=2", "EXIT"])))
base.append(("13_edge_zero_neg_extremes", "boundary", "Zero, negative, over-limit, and maximum fields.",
             text(["REGISTER id=z1 sport=soccer readiness=0",
                   "REGISTER id=bad1 sport=soccer readiness=-1",
                   "REGISTER id=bad2 sport=soccer readiness=101",
                   "LOG athlete=z1 injury=ankle severity=1 days=1",
                   "LOG athlete=z1 injury=knee severity=5 days=365",
                   "LOG athlete=z1 injury=hip severity=0 days=5",
                   "LOG athlete=z1 injury=arm severity=4 days=366",
                   "UPDATE episode=E1 progress=000",
                   "UPDATE episode=E1 progress=-1",
                   "UPDATE episode=E1 progress=100",
                   "REGISTER id=toolongidentifier999 sport=running readiness=50",
                   "FILTER", "EXIT"])))
base.append(("14_edge_single_and_ties", "boundary", "Single entity, no episodes, and equal scores.",
             text(["REGISTER id=solo sport=tennis readiness=50",
                   "PLAN athlete=solo", "LEADERBOARD top=1",
                   "REGISTER id=tie1 sport=running readiness=50",
                   "REGISTER id=tie2 sport=running readiness=50",
                   "LEADERBOARD top=3", "FILTER sport=tennis",
                   "ROLLBACK steps=2", "LEADERBOARD top=3", "EXIT"])))

base.append(("15_cf_early_exits", "control_flow", "EXIT stops processing before trailing junk.",
             text(["REGISTER id=a1 sport=soccer readiness=50", "EXIT",
                   "THIS SHOULD NOT RUN", "REGISTER id=a2 sport=soccer readiness=50"])))
base.append(("16_cf_loop_continue_break", "control_flow", "Blank-line continuations and guarded command alternation.",
             text(["", "REGISTER id=a1 sport=running readiness=66", "",
                   "LOG athlete=a1 injury=calf severity=2 days=12", "",
                   "FILTER sport=soccer", "FILTER sport=running",
                   "PLAN athlete=a1", "ROLLBACK steps=1", "",
                   "UPDATE episode=E1 progress=50", "QUIT"])))

base.append(("17_err_syntax_args", "error_handling", "Malformed tokens followed by successful recovery.",
             text(["REGISTER id=a1 sport= readiness=50",
                   "REGISTER id=a1 sport=soccer readiness",
                   "REGISTER id=a1 id=a2 sport=soccer readiness=50",
                   "REGISTER id=a1 sport=soccer readiness=5x",
                   "REGISTER id=a1 sport=soccer readiness=50 extra=1",
                   "BOGUS x=1",
                   "REGISTER id=a1 sport=soccer readiness=50",
                   "PLAN athlete=a1", "EXIT"])))
base.append(("18_err_domain_recovery", "error_handling", "Domain errors, bad references, and later recovery.",
             text(["REGISTER id=b1 sport=hockey readiness=50",
                   "REGISTER id=b1 sport=soccer readiness=50",
                   "REGISTER id=b1 sport=running readiness=60",
                   "LOG athlete=b1 injury=ankle severity=3 days=20",
                   "UPDATE episode=E99 progress=55",
                   "FILTER status=healed",
                   "UPDATE episode=E1 progress=101",
                   "PLAN athlete=none",
                   "LOG athlete=none injury=knee severity=3 days=2",
                   "FILTER status=open",
                   "ROLLBACK steps=1", "FILTER", "PLAN athlete=b1", "EXIT"])))

rng = random.Random(7777)
stress = []
sports = ["running", "soccer", "basketball", "swimming", "cycling", "tennis"]
injuries = ["ankle", "knee", "hip", "calf", "shoulder", "wrist", "shin", "arm"]
athlete_ids = ["a" + str(i).zfill(2) for i in range(30)]
for aid in athlete_ids:
    stress.append("REGISTER id=" + aid + " sport=" + rng.choice(sports) +
                  " readiness=" + str(rng.randint(20, 100)))
for index in range(60):
    stress.append("LOG athlete=" + athlete_ids[index // 2] + " injury=" +
                  rng.choice(injuries) + " severity=" + str(rng.randint(1, 5)) +
                  " days=" + str(rng.randint(1, 365)))
for index in range(60):
    stress.append("UPDATE episode=E" + str(index + 1) + " progress=" +
                  str(rng.choice([0, 1, 25, 49, 50, 75, 99, 100])))
for index in range(320):
    choice = index % 4
    if choice == 0:
        stress.append("PLAN athlete=" + rng.choice(athlete_ids))
    elif choice == 1:
        stress.append("FILTER sport=" + rng.choice(sports) + " status=" +
                      rng.choice(["open", "rehab", "cleared"]))
    elif choice == 2:
        stress.append("FILTER min_severity=" + str(rng.randint(1, 5)))
    else:
        stress.append("LEADERBOARD top=" + str(rng.randint(1, 20)))
for index in range(60):
    stress.append("UPDATE episode=E" + str(rng.randint(1, 60)) + " progress=" +
                  str(rng.randint(0, 100)))
for index in range(50):
    stress.append("LEADERBOARD top=" + str(rng.randint(1, 10)))
for index in range(50):
    stress.append("ROLLBACK steps=" + str(rng.randint(1, 2)))
stress.append("EXIT")
base.append(("19_stress_scale", "stress", "Six hundred eighty deterministic mixed commands.",
             text(stress)))

churn = []
for index in range(15):
    aid = "c" + str(index)
    churn.append("REGISTER id=" + aid + " sport=" + sports[index % len(sports)] +
                 " readiness=" + str(40 + index * 3))
    churn.append("LOG athlete=" + aid + " injury=" + injuries[index % len(injuries)] +
                 " severity=" + str(1 + index % 5) + " days=" + str(10 + index))
    churn.append("PLAN athlete=" + aid)
    churn.append("UPDATE episode=E1 progress=" + str((index * 17) % 101))
    churn.append("LEADERBOARD top=" + str(1 + index % 8))
    churn.append("ROLLBACK steps=1")
    churn.append("FILTER sport=" + sports[index % len(sports)])
    churn.append("LOG athlete=" + aid + " injury=" + injuries[(index + 3) % len(injuries)] +
                 " severity=" + str(1 + (index + 2) % 5) + " days=" + str(20 + index))
    churn.append("UPDATE episode=E1 progress=" + str(100 - index))
    churn.append("PLAN athlete=" + aid)
    churn.append("ROLLBACK steps=2")
    churn.append("REGISTER id=" + aid + " sport=" + sports[index % len(sports)] +
                 " readiness=" + str(50 + index))
    churn.append("FILTER status=open")
    churn.append("LEADERBOARD top=20")
    churn.append("PLAN athlete=" + aid)
churn.append("EXIT")
base.append(("20_stress_adversarial_churn", "stress", "Interleaved create, update, query, and rollback cycles.",
             text(churn)))

manifest = {
    "schema_version": "2.0",
    "task_id": "p448_sports_injury_prevention_tracker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [],
}
for case_id, tag, description, content in base:
    in_name = case_id + ".in"
    (CASES / in_name).write_text(content, encoding="utf-8")
    manifest["cases"].append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + in_name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(manifest["cases"]), "cases")
