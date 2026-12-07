"""Deterministic case generator for the War Command protocol (seed 2026)."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
CASES_DIR.mkdir(parents=True, exist_ok=True)
TASK_ID = "p091_war_command"
rng = random.Random(2026)

cases = []


def emit(case_id, tag, body, description):
    text = body.strip("\n") + "\n"
    (CASES_DIR / (case_id + ".in")).write_text(text)
    cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


emit("01_smoke_basic", "smoke", """
INIT 400 20
RECRUIT I1 INF 8
RECRUIT A1 ARC 10
DEPLOY A1 NORTH
ATTACK A1 NORTH
RANK 4
STATS
QUIT
""", "Basic recruit and one successful assault on NORTH.")

emit("02_smoke_workflow", "smoke", """
INIT 900 50
RECRUIT V1 CAV 10
RECRUIT V2 INF 20
ATTACK V1 NORTH
DEPLOY V1 NORTH
RECRUIT V3 ARC 8
DEPLOY V3 NORTH
RANK 3 NORTH
UNDO
RANK 3 NORTH
STATS
QUIT
""", "Full workflow: capture, deploy, filtered ranking and one rollback.")

emit("03_func_recruit_types", "functional", """
INIT 1000 100
RECRUIT R1 INF 10
RECRUIT R2 ARC 10
RECRUIT R3 CAV 10
RECRUIT R4 INF 1
RECRUIT R5 CAV 1
RANK 10
STATS
DISBAND R3
STATS
QUIT
""", "Every unit type, cost table, supply table and ranking.")

emit("04_func_deploy_query", "functional", """
INIT 700 60
RECRUIT D1 CAV 12
ATTACK D1 NORTH
DEPLOY D1 NORTH
RECRUIT D2 INF 6
RECRUIT D3 ARC 4
DEPLOY D2 NORTH
RANK 2 NORTH
RANK 5
RANK 2 HOME
STATS
QUIT
""", "Territory-restricted ranks, global ranks and home garrison.")

emit("05_func_attack_capture_chain", "functional", """
INIT 2000 200
RECRUIT C1 CAV 20
ATTACK C1 NORTH
ATTACK C1 SOUTH
ATTACK C1 EAST
ATTACK C1 WEST
STATS
RANK 3
QUIT
""", "Chained captures with mounting casualties and gold bonuses.")

emit("06_func_attack_attrition", "functional", """
INIT 600 60
RECRUIT A1 ARC 15
ATTACK A1 CAPITAL
RECRUIT A2 ARC 15
ATTACK A2 CAPITAL
ATTACK A1 CAPITAL
STATS
RANK 2
QUIT
""", "Repeated attrition lowers CAPITAL defense until it falls.")

emit("07_func_undo_rollback", "functional", """
INIT 600 40
RECRUIT U1 CAV 8
ATTACK U1 NORTH
UNDO
DEPLOY U1 NORTH
UNDO
UNDO
STATS
QUIT
""", "Undo restores gold, troop count and enemy territory ownership.")

emit("08_func_rank_ties", "functional", """
INIT 900 60
RECRUIT Z9 INF 4
RECRUIT A10 ARC 3
RECRUIT A2 CAV 2
RECRUIT B1 INF 1
RANK 3
RANK 4
RANK 2
STATS
QUIT
""", "Equal power ties resolved by ascending id, not insertion order.")

emit("09_func_stats_median", "functional", """
INIT 900 60
RECRUIT M1 INF 2
RECRUIT M2 ARC 2
RECRUIT M3 CAV 1
STATS
RECRUIT M4 CAV 3
STATS
DISBAND M4
STATS
QUIT
""", "Odd and even integer medians plus disband refund.")

emit("10_func_init_reset", "functional", """
INIT 500 30
RECRUIT Q1 CAV 4
ATTACK Q1 NORTH
STATS
INIT 10 5
STATS
UNDO
RECRUIT Q2 INF 1
STATS
QUIT
""", "INIT mid-session clears units, gold and the undo history.")

emit("11_edge_empty", "boundary", """

   
\t

""", "Only whitespace and blank lines; engine exits silently.")

emit("12_edge_thresholds", "boundary", """
INIT 100 10
RECRUIT T1 INF 10
RECRUIT T2 INF 1
RANK 1
RANK 10
STATS
ATTACK T1 NORTH
ATTACK T1 SOUTH
STATS
QUIT
""", "Exact gold, exact supply, equal power/defense and k larger than roster.")

emit("13_edge_zero_neg_extremes", "boundary", """
INIT 0 0
INIT -5 10
RECRUIT Z INF 0
RECRUIT Z INF -3
RECRUIT Z INF 1
INIT 1000000001 5
INIT 999999999 999999999
RECRUIT BIG CAV 1000
RECRUIT B2 INF 1001
STATS
QUIT
""", "Zero budgets, negatives, oversized integers and counts above the cap.")

emit("14_edge_single_and_ties", "boundary", """
INIT 300 10
RECRUIT X INF 5
RANK 1
RANK 999
STATS
UNDO
STATS
QUIT
""", "Single-unit roster, huge k, odd median and rollback to empty.")

emit("15_cf_early_exits", "control_flow", """
INIT 100 10
BOGUS
QUIT now
STATS
QUIT
""", "Unknown command, malformed QUIT and EOF exit paths.")

emit("16_cf_loop_continue_break", "control_flow", """
INIT 100 5

RECRUIT A INF 2
BADCMD 7
RECRUIT B ARC 1
DEPLOY A HOME
RANK 5

UNDO
UNDO
UNDO
STATS
RECRUIT C CAV 2
STATS
QUIT
""", "Blank-line skips, alternating errors and an undo drain loop.")

emit("17_err_syntax_args", "error_handling", """
INIT 100
INIT 100 10 5
RECRUIT A INF
RECRUIT A INF 1 extra
DEPLOY A
ATTACK
DISBAND
UNDO 1
RANK
STATS 1
INIT 100 10
RECRUIT A INF 12x
RECRUIT A INF +5
RANK -2
RANK 0
RANK 2 HOME extra
QUIT
""", "Argument-count, token-type and option-count violations.")

emit("18_err_domain_recovery", "error_handling", """
INIT 200 20
RECRUIT A INF 3
RECRUIT A INF 1
DEPLOY A NOWHERE
DEPLOY A NORTH
ATTACK Z NORTH
ATTACK A NORTH
INIT 500 40
RECRUIT B CAV 10
ATTACK B NORTH
DEPLOY B NORTH
RANK 2 NORTH
STATS
QUIT
""", "Duplicate, missing and unowned targets followed by full recovery.")

stress_scale = ["INIT 100000 1000"]
active = []
for step in range(560):
    kind = step % 10
    if kind == 0 or kind == 1:
        uid = "S%03d" % step
        kind_name = ("INF", "ARC", "CAV")[step % 3]
        stress_scale.append("RECRUIT %s %s %d" % (uid, kind_name, rng.randint(20, 60)))
        active.append(uid)
    elif kind == 2 and active:
        stress_scale.append("DEPLOY %s %s" % (rng.choice(active), rng.choice(["HOME", "NORTH", "SOUTH"])))
    elif kind == 3 and active:
        stress_scale.append("ATTACK %s %s" % (rng.choice(active), rng.choice(["NORTH", "SOUTH", "EAST"])))
    elif kind == 4:
        stress_scale.append("RANK %d" % rng.randint(1, 12))
    elif kind == 5:
        stress_scale.append("STATS")
    elif kind == 6 and active:
        stress_scale.append("DISBAND %s" % rng.choice(active))
    elif kind == 7:
        stress_scale.append("UNDO")
    elif kind == 8:
        stress_scale.append("RANK %d %s" % (rng.randint(1, 5), rng.choice(["HOME", "NORTH", "SOUTH"])))
    else:
        stress_scale.append("INIT 100000 1000")
stress_scale.append("QUIT")
emit("19_stress_scale", "stress", "\n".join(stress_scale),
     "560 randomized-by-seed commands over the full state machine.")

churn = ["INIT 80000 300"]
for step in range(600):
    slot = step % 6
    if slot == 0:
        churn.append("RECRUIT C%03d %s %d"
                     % (step, ("INF", "ARC", "CAV")[step % 3], rng.randint(2, 30)))
    elif slot == 1:
        churn.append("ATTACK C%03d %s"
                     % (step - 1, rng.choice(["NORTH", "SOUTH", "EAST", "WEST"])))
    elif slot == 2:
        churn.append("DISBAND C%03d" % (step - 2))
    elif slot == 3:
        churn.append("UNDO")
    elif slot == 4:
        churn.append("RANK %d" % rng.randint(1, 8))
    else:
        churn.append("DEPLOY C%03d %s" % (step - 5, rng.choice(["HOME", "NORTH"])))
    if step % 120 == 119:
        churn.append("INIT 80000 300")
churn.append("STATS")
churn.append("QUIT")
emit("20_stress_adversarial_churn", "stress", "\n".join(churn),
     "Interleaved recruit, attack, disband and undo churn.")

manifest = {
    "schema_version": "2.0",
    "task_id": TASK_ID,
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
print("generated %d cases" % len(cases))
