"""Deterministic generator for the BudgetOptimizerPlus semantic test corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(2026)
CASES = []

def add_case(case_id, tag, description, text):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "text": text.strip("\n") + "\n",
    })

add_case("01_smoke_basic", "smoke", "Initialize, add two expenses, list and rank them.",
"""SETUP 100000
ADD 1 food 2500 5
ADD 2 travel 5000 6
REPORT LIST
REPORT STATS
REPORT RANK 3
QUIT""")

add_case("02_smoke_workflow", "smoke", "Budget alert, savings goal, undo and recommendation workflow.",
"""SETUP 250000
BUDGET food 20000
ADD 1 food 12000 1
ADD 2 food 9000 2
ADD 3 rent 80000 3
GOAL 1 60000 15000
SAVE 1 10000
SAVE 1 5000
REPORT GOALS
UNDO
DEL 2
REPORT LIST
REPORT REC
QUIT""")

add_case("03_func_setup_add_list", "functional", "Listing sorts by day then id and totals correctly.",
"""SETUP 300000
ADD 5 bills 1000 9
ADD 2 food 7500 3
ADD 9 food 2500 3
ADD 1 rent 90000 1
BUDGET food 20000
REPORT LIST
REPORT LIST food
REPORT RANK 10""")

add_case("04_func_update_delete_undo", "functional", "Update then undo, delete then undo restores exact records.",
"""SETUP 500000
ADD 1 alpha 100 10
ADD 2 beta 200 20
UPD 1 700 30
REPORT LIST
UNDO
DEL 1
REPORT LIST
UNDO
UNDO
REPORT LIST
REPORT STATS""")

add_case("05_func_budget_alerts", "functional", "Budget caps warn on overspend and can be raised or removed.",
"""SETUP 900000
BUDGET food 10000
ADD 1 food 9000 1
ADD 2 food 2000 2
BUDGET food 30000
ADD 3 food 5000 3
REPORT REC
REPORT STATS
BUDGET food 0
REPORT REC""")

add_case("06_func_goals_save", "functional", "Goal months, progress basis points and DONE transitions.",
"""SETUP 1000000
GOAL 1 100000 30000
GOAL 2 50000 20000
GOAL 3 5000 5000
SAVE 1 25000
SAVE 2 50000
SAVE 3 1000
REPORT GOALS
UNDO
REPORT GOALS""")

add_case("07_func_rank_tiebreak", "functional", "Ranking orders by total desc then category asc, top K.",
"""SETUP 100000
ADD 1 beta 5000 1
ADD 2 alpha 5000 2
ADD 3 gamma 9000 3
ADD 4 alpha 3000 4
ADD 5 beta 3000 5
ADD 6 gamma 1000 6
REPORT RANK 2
REPORT RANK 10
REPORT LIST alpha""")

add_case("08_func_stats_median", "functional", "Median switches between odd and even integer conventions.",
"""SETUP 100000
ADD 1 aa 100 1
ADD 2 aa 300 2
ADD 3 aa 200 3
ADD 4 aa 400 4
REPORT STATS
ADD 5 aa 1000 5
REPORT STATS
REPORT RANK 4""")

add_case("09_func_recs_overspend", "functional", "Recommendations rank overspend and total potential savings.",
"""SETUP 900000
BUDGET food 5000
BUDGET rent 50000
BUDGET fun 2000
BUDGET misc 1000
ADD 1 food 8000 1
ADD 2 rent 60000 2
ADD 3 fun 2500 3
ADD 4 misc 4000 4
REPORT REC
REPORT STATS
REPORT RANK 4""")

add_case("10_func_multi_undo_chain", "functional", "Five mutations unwound one by one across expense and goal state.",
"""SETUP 400000
ADD 1 food 1000 1
ADD 2 food 2000 2
BUDGET food 5000
UPD 1 3000 3
GOAL 1 9000 3000
SAVE 1 3000
DEL 2
UNDO
UNDO
UNDO
UNDO
UNDO
REPORT LIST
REPORT STATS
REPORT GOALS
REPORT REC""")

add_case("11_func_cross_command_state", "functional", "Update, delete and undo interact with caps and statistics.",
"""SETUP 120000
BUDGET food 5000
ADD 1 food 4000 2
UPD 1 7000 2
REPORT REC
DEL 1
REPORT STATS
UNDO
REPORT STATS
UNDO
REPORT STATS
UNDO
REPORT REC
UNDO
REPORT REC""")

add_case("12_func_filter_and_extremes", "functional", "Category filters include dash/underscore tokens; extremes reported.",
"""SETUP 50000
ADD 4 food_snack 300 30
ADD 2 food_dry 1200 1
ADD 3 food_snack 100 20
ADD 1 travel 9999 365
ADD 5 food-dry 50 1
REPORT LIST food_snack
REPORT LIST travel
REPORT RANK 3
REPORT STATS""")

add_case("13_edge_empty", "boundary", "Whitespace-only input and immediate QUIT yield no output.",
"""   
\t

QUIT""")

add_case("14_edge_thresholds", "boundary", "Exact limits for balance, amount, day, id and rank are inclusive.",
"""SETUP 1000000000000
ADD 1000000 alpha 1000000000 365
BUDGET alpha 1000000000
REPORT STATS
REPORT REC
ADD 1 alpha 0 1
ADD 2 alpha 1 366
ADD 1000001 alpha 1 1
BUDGET alpha 999999999
REPORT REC
REPORT RANK 1000
REPORT RANK 1001""")

add_case("15_edge_zero_neg_extremes", "boundary", "Negative, signed and zero tokens are rejected without crashing.",
"""ADD 1 food 100 1
SETUP -1
SETUP 0
ADD -1 food 100 1
ADD 1 food -5 1
ADD 2 food 100 -3
ADD +3 food +500 +30
ADD 4 food 100 0
BUDGET food -2
BUDGET food 0
REPORT LIST
REPORT STATS
UNDO
REPORT STATS""")

add_case("16_edge_single_and_ties", "boundary", "Single record, equal-rank totals and equal-ratio goals tie-break by id.",
"""SETUP 10000
ADD 1 solo 500 100
REPORT LIST
REPORT STATS
REPORT RANK 5
BUDGET solo 500
ADD 2 solo 500 200
REPORT REC
GOAL 1 9000 3000
GOAL 2 3000 1000
SAVE 1 3000
SAVE 2 1000
REPORT GOALS
REPORT RANK 2""")

add_case("17_cf_early_exits", "control_flow", "Guards before setup, duplicate setup and QUIT-ending input.",
"""ADD 1 food 100 1
UNDO
REPORT STATS
SETUP 10000
ADD 1 food 100 1
REPORT
SETUP 20000
REPORT STATS
UNDO
QUIT
ADD 2 food 200 2
REPORT LIST""")

add_case("18_cf_loop_continue_break", "control_flow", "Invalid lines are skipped mid-stream and undo drains until empty.",
"""SETUP 100000
BUDGET food 1000
""" + "\n".join(
    ("ADD " + str(i) + " food 100 " + str((i % 28) + 1)) if i % 7 != 0 else ("ADD " + str(i) + " food 0 1")
    for i in range(1, 41)
) + """
REPORT LIST
""" + "\n".join("UNDO" for _ in range(45)) + """
ADD 999 food 250 10
REPORT STATS""")

add_case("19_err_syntax_args", "error_handling", "Syntax and arity errors for every command followed by recovery.",
"""SETUP 1000 extra
SETUP abc
SETUP 1000
ADD 1
ADD 1 Food 100 1
ADD one food 100 1
ADD 1 food 100 1 extra
UPD 1 100
UPD 1 x 1
DEL
BUDGET food
BUDGET FOOD 100
GOAL 1 100
GOAL 1 x 100
SAVE 1
UNDO 1
REPORT
REPORT BOGUS
NOPE
ADD 1 food 100 1
REPORT LIST""")

add_case("20_err_domain_recovery", "error_handling", "Domain errors, duplicates and cap overflows leave state usable.",
"""SETUP 10000
ADD 0 food 100 1
ADD 1000001 food 100 1
ADD 1 food 0 1
ADD 1 food 100 366
ADD 2 food 100 1
ADD 2 food 50 2
UPD 9 100 1
UPD 2 0 1
DEL 9
BUDGET food 1000000001
GOAL 1 0 100
GOAL 1 1000 0
GOAL 1 1000 100
GOAL 1 2000 100
SAVE 9 100
SAVE 1 0
SAVE 1 1000000000
SAVE 1 1
REPORT RANK 1001
REPORT STATS
UNDO
REPORT LIST""")

scale = ["SETUP 1000000000", "BUDGET food 500000", "BUDGET rent 800000", "BUDGET fun 200000"]
active = []
next_id = 1
for step in range(620):
    roll = RNG.random()
    if roll < 0.45 or not active:
        category = RNG.choice(["food", "rent", "fun", "travel", "misc", "bills"])
        amount = RNG.randint(100, 90000)
        day = RNG.randint(1, 365)
        scale.append("ADD " + str(next_id) + " " + category + " " + str(amount) + " " + str(day))
        active.append(next_id)
        next_id += 1
    elif roll < 0.62:
        pick = RNG.choice(active)
        scale.append("UPD " + str(pick) + " " + str(RNG.randint(100, 120000)) + " " + str(RNG.randint(1, 365)))
    elif roll < 0.72:
        pick = RNG.choice(active)
        scale.append("DEL " + str(pick))
        active.remove(pick)
    elif roll < 0.82:
        scale.append("UNDO")
    elif roll < 0.90:
        scale.append("REPORT RANK " + str(RNG.randint(1, 8)))
    elif roll < 0.95:
        scale.append("REPORT STATS")
    else:
        scale.append("REPORT LIST " + RNG.choice(["food", "fun", "travel"]))
scale.append("REPORT RANK 10")
scale.append("REPORT STATS")
add_case("21_stress_scale", "stress", "620-plus deterministic mixed operations with periodic reports.", "\n".join(scale))

churn = ["SETUP 500000", "BUDGET food 10000", "GOAL 1 200000 25000"]
counter = 1
live = []
for step in range(480):
    mode = step % 8
    if mode == 0:
        churn.append("ADD " + str(counter) + " food " + str(RNG.randint(500, 4000)) + " " + str((counter % 28) + 1))
        live.append(counter)
        counter += 1
    elif mode == 1:
        if live:
            churn.append("UPD " + str(live[-1]) + " " + str(RNG.randint(500, 6000)) + " 15")
    elif mode == 2:
        if live:
            churn.append("DEL " + str(live.pop(0)))
    elif mode == 3:
        churn.append("UNDO")
    elif mode == 4:
        churn.append("SAVE 1 " + str(RNG.randint(1000, 9000)))
    elif mode == 5:
        churn.append("BUDGET food " + str(RNG.choice([0, 10000, 20000, 50000])))
    elif mode == 6:
        churn.append("REPORT LIST food" if step % 48 == 6 else "UNDO")
    else:
        churn.append("REPORT GOALS")
churn.append("REPORT RANK 5")
churn.append("REPORT REC")
churn.append("REPORT STATS")
add_case("22_stress_adversarial_churn", "stress", "Interleaved add/update/delete/undo/budget churn over 480 steps.", "\n".join(churn))

def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        in_name = case["id"] + ".in"
        in_path = CASES_DIR / in_name
        in_path.write_text(case["text"], encoding="utf-8")
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p374_budgetoptimizerplus",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(manifest_cases), "cases")

if __name__ == "__main__":
    main()
