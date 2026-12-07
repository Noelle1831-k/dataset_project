"""Generate the deterministic 20-case semantic-preservation suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
TASK_ID = "p034_strategic_conquest_world_domination"


def build_cases(rng):
    cases = []
    cases.append(("01_smoke_basic", "smoke", """INIT 1
REPORT STATE
REPORT EVAL
REPORT STATS
QUIT
""", "Initialization and three baseline reports."))
    cases.append(("02_smoke_workflow", "smoke", """INIT 1
MARCH 1 3 20
RECRUIT 1 6
FORTIFY 1 4
STEP
REPORT STATE P1
UNDO
REPORT EVAL P1
QUIT
""", "March, recruit, fortify, step and undo workflow."))
    cases.append(("03_func_march_capture", "functional", """INIT 1
RECRUIT 1 20
MARCH 1 3 45
REPORT TERRITORY 3
REPORT EVAL P1
REPORT OWNER A1
QUIT
""", "Reinforce then capture a mountain territory."))
    cases.append(("04_func_march_repelled", "functional", """INIT 1
MARCH 1 3 20
MARCH 1 3 8
STEP
MARCH 2 4 18
REPORT TERRITORY 3
REPORT STATS
QUIT
""", "Repelled attacks and post-step refusal."))
    cases.append(("05_func_recruit_fortify", "functional", """INIT 1
RECRUIT 1 10
RECRUIT 1 50
FORTIFY 1 10
FORTIFY 1 10
RECRUIT 2 1
FORTIFY 1 1
REPORT TERRITORY 1
REPORT EVAL P1
QUIT
""", "Economy costs, defense growth and territory reports."))
    cases.append(("06_func_step_ai", "functional", """INIT 2
STEP
STEP
STEP
REPORT STATE
REPORT STATS
QUIT
""", "Three AI turns on the armed scenario."))
    cases.append(("07_func_undo_chain", "functional", """INIT 1
RECRUIT 1 8
FORTIFY 2 5
MARCH 1 2 15
UNDO
UNDO
UNDO
REPORT STATE
UNDO
REPORT STATE
QUIT
""", "Complete-state undo chain including empty history."))
    cases.append(("08_func_reports_queries", "functional", """INIT 1
REPORT STATE A1
REPORT TERRITORY 2
REPORT OWNER P1
REPORT ADJACENT 4
REPORT PATH 2 6
REPORT RANK
REPORT EVAL A2
REPORT STATS
QUIT
""", "Every read-only report family in one session."))
    cases.append(("09_func_path_rank", "functional", """INIT 3
REPORT PATH 1 7
REPORT PATH 7 1
REPORT RANK 1
REPORT RANK 2
STEP
REPORT RANK 3
QUIT
""", "Bidirectional pathfinding and rank limits."))
    cases.append(("10_func_cross_state", "functional", """INIT 2
REPORT STATE
MARCH 1 2 12
RECRUIT 1 20
STEP
MARCH 1 3 50
REPORT EVAL P1
REPORT OWNER A1
QUIT
""", "Cross-command state on scenario two."))
    cases.append(("11_edge_empty", "boundary", "   \n\n\t\n", "Whitespace-only stdin must produce no output."))
    cases.append(("12_edge_thresholds", "boundary", """INIT 1
RECRUIT 1 50
RECRUIT 1 51
FORTIFY 1 10
FORTIFY 1 11
MARCH 1 2 1
MARCH 1 2 100
MARCH 2 3 20
STEP
FORTIFY 1 10
REPORT TERRITORY 1
QUIT
""", "Exact command limits and near-tie battle strengths."))
    cases.append(("13_edge_zero_neg_extremes", "boundary", """INIT 3
REPORT TERRITORY 0
REPORT TERRITORY 8
RECRUIT 1 0
RECRUIT 1 -5
RECRUIT 1 51
FORTIFY 1 -2
FORTIFY 1 11
MARCH 1 2 0
MARCH 1 2 -3
MARCH 1 1 5
STEP
REPORT STATS
QUIT
""", "Zero, negative and out-of-range arguments."))
    cases.append(("14_edge_single_and_ties", "boundary", """INIT 1
REPORT PATH 1 1
REPORT RANK 1
REPORT RANK 3
REPORT OWNER A1
REPORT STATE P1
QUIT
""", "Single-node path, one-row ranking and filtered state."))
    cases.append(("15_cf_early_exits", "control_flow", """REPORT STATE
MARCH 1 2 5
FOO bar
INIT 4
INIT 1 extra
INIT 1
RECRUIT 2 10
MARCH 2 1 10
STEP
REPORT EVAL P1
QUIT
""", "Guard clauses before initialization and recovery."))
    cases.append(("16_cf_loop_continue_break", "control_flow", """INIT 1
MARCH 1 3 10
RECRUIT 1 40
STEP
UNDO
STEP
STEP
RECRUIT 2 7
MARCH 2 4 8
REPORT PATH 2 6
UNDO
REPORT RANK 2
STEP
QUIT
""", "Repeated alternating valid and invalid operations."))
    cases.append(("17_err_syntax_args", "error_handling", """INIT
INIT x
INIT 1 2
MARCH 1 2
MARCH a 2 3
MARCH 1 2 3 4
RECRUIT 1
RECRUIT x 2
FORTIFY 1 y
REPORT
REPORT STATE P1 extra
REPORT BOGUS
UNDO extra
STEP extra
QUIT extra
INIT 1
QUIT
""", "Syntax, arity and type errors followed by recovery."))
    cases.append(("18_err_domain_recovery", "error_handling", """INIT 1
REPORT TERRITORY 99
REPORT TERRITORY -1
REPORT OWNER P9
REPORT ADJACENT 0
MARCH 9 1 2
MARCH 1 9 2
MARCH 3 1 2
MARCH 1 4 2
MARCH 1 2 99
RECRUIT 3 4
FORTIFY 4 2
RECRUIT 1 999
FORTIFY 1 999
STEP
REPORT STATE P1
QUIT
""", "Domain errors, rejected mutations and valid recovery."))
    stress = ["INIT 1"]
    while len(stress) < 700:
        pick = rng.randrange(100)
        if pick < 4:
            stress.append("INIT " + str(rng.randint(1, 3)))
        elif pick < 35:
            stress.append("MARCH " + str(rng.randint(1, 7)) + " " + str(rng.randint(1, 7)) + " " + str(rng.randint(-2, 45)))
        elif pick < 52:
            stress.append("RECRUIT " + str(rng.randint(1, 7)) + " " + str(rng.randint(-3, 55)))
        elif pick < 66:
            stress.append("FORTIFY " + str(rng.randint(1, 7)) + " " + str(rng.randint(-2, 12)))
        elif pick < 82:
            stress.append("STEP")
        elif pick < 90:
            stress.append("UNDO")
        else:
            kind = rng.choice(["STATE", "EVAL", "STATS", "RANK", "PATH", "ADJACENT"])
            if kind == "PATH":
                stress.append("REPORT PATH " + str(rng.randint(1, 7)) + " " + str(rng.randint(1, 7)))
            elif kind == "RANK":
                stress.append("REPORT RANK " + str(rng.randint(1, 3)))
            else:
                stress.append("REPORT " + kind)
    stress.append("QUIT")
    cases.append(("19_stress_scale", "stress", "\n".join(stress) + "\n", "700 deterministic mixed commands."))
    churn = ["INIT 2"]
    for index in range(300):
        lane = index % 10
        if lane == 0:
            churn.append("RECRUIT 1 6")
        elif lane == 1:
            churn.append("FORTIFY 2 2")
        elif lane == 2:
            churn.append("MARCH 1 2 4")
        elif lane == 3:
            churn.append("STEP")
        elif lane == 4:
            churn.append("UNDO")
        elif lane == 5:
            churn.append("REPORT STATE")
        elif lane == 6:
            churn.append("MARCH 2 3 6")
        elif lane == 7:
            churn.append("RECRUIT 2 3")
        elif lane == 8:
            churn.append("REPORT RANK 2")
        else:
            churn.append("REPORT PATH 1 7")
    churn.append("QUIT")
    cases.append(("20_stress_adversarial_churn", "stress", "\n".join(churn) + "\n", "Interleaved economy, battle, step, undo and reports."))
    return cases


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    rng = random.Random(2026)
    cases = build_cases(rng)
    manifest = {"schema_version": "2.0", "task_id": TASK_ID, "default_timeout_ms": 2000,
                "float_tol": None, "cases": []}
    for case_id, tag, content, description in cases:
        in_name = "cases/" + case_id + ".in"
        out_name = "cases/" + case_id + ".out"
        with open(os.path.join(ROOT, in_name), "w", encoding="utf-8") as handle:
            handle.write(content)
        manifest["cases"].append({"id": case_id, "tag": tag, "in_file": in_name, "out_file": out_name,
                                  "expected_exit_code": 0, "timeout_ms": 2000, "description": description})
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
