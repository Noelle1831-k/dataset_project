import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")

def build(ident, tag, description, lines):
    return {"id": ident, "tag": tag, "description": description, "text": "\n".join(lines) + "\n"}

def functional_cases():
    out = []
    out.append(build("03_func_recruit_develop", "functional", "recruit and develop economy chain with gold checks",
        ["INIT 6 400", "STATE 1", "RECRUIT 1 12", "RECRUIT 1 20", "DEVELOP 1", "DEVELOP 1",
         "DEVELOP 1", "DEVELOP 1", "RECRUIT 2 5", "STATS", "SCORE", "STATE 1", "UNDO", "STATE 1", "UNDO", "STATS"]))
    out.append(build("04_func_attack_capture", "functional", "capture path with survivor arithmetic",
        ["INIT 7 300", "RECRUIT 1 30", "ATTACK 1 2 15", "ATTACK 1 3 12", "STATE 2", "STATE 3",
         "QUERY 1", "RANK 2", "STATS", "SCORE"]))
    out.append(build("05_func_attack_repelled", "functional", "repelled assaults reduce enemy garrison",
        ["INIT 6 500", "STEP", "STEP", "STEP", "RECRUIT 1 8", "ATTACK 1 2 3", "STATE 2",
         "ATTACK 1 2 9", "STATE 2", "ATTACK 1 6 14", "STATE 6", "STATS"]))
    out.append(build("06_func_move_reinforce", "functional", "move between owned adjacent cells and ring edge",
        ["INIT 8 300", "RECRUIT 1 20", "ATTACK 1 2 34", "ATTACK 2 3 10", "MOVE 1 2 5",
         "MOVE 2 3 8", "MOVE 3 1 4", "STATE 1", "STATE 2", "STATE 3", "QUERY 1", "SCORE"]))
    out.append(build("07_func_undo_chain", "functional", "deep undo replays inverse transitions",
        ["INIT 5 600", "RECRUIT 1 10", "DEVELOP 1", "ATTACK 1 2 14", "MOVE 1 2 3", "STEP",
         "STATS", "UNDO", "UNDO", "UNDO", "STATE 2", "STATE 1", "STATS", "UNDO", "UNDO",
         "UNDO", "UNDO", "STATS"]))
    out.append(build("08_func_ranking_ties", "functional", "ranking order and k clamping",
        ["INIT 9 200", "STEP", "QUERY 0", "RANK 4", "RANK 9", "RANK 2", "DEVELOP 1", "RECRUIT 1 7",
         "RANK 3", "ATTACK 1 2 9", "RANK 5", "SCORE"]))
    out.append(build("09_func_query_owner", "functional", "owner listing for both sides",
        ["INIT 6 400", "QUERY 1", "QUERY 0", "ATTACK 1 2 20", "ATTACK 2 3 6", "QUERY 1",
         "QUERY 0", "MOVE 1 2 4", "QUERY 1", "RANK 6"]))
    out.append(build("10_func_cross_state", "functional", "multi tick economy then conquest",
        ["INIT 6 120", "STEP", "STEP", "RECRUIT 1 6", "ATTACK 1 2 8", "STEP", "STEP",
         "RECRUIT 2 4", "DEVELOP 2", "ATTACK 2 3 9", "STEP", "STATS", "SCORE", "QUERY 1", "RANK 3"]))
    return out

def boundary_cases():
    out = []
    out.append(build("11_edge_empty", "boundary", "blank and whitespace-only input exits cleanly",
        ["", "   ", "\t", "", "QUIT", ""]))
    out.append(build("12_edge_thresholds", "boundary", "exact cost, garrison and defence equality",
        ["INIT 4 100", "RECRUIT 1 20", "STATE 1", "RECRUIT 1 1", "ATTACK 1 2 30", "STATE 2",
         "MOVE 1 2 0", "STEP", "STATE 2", "RECRUIT 1 20", "ATTACK 1 2 20", "STATE 2",
         "DEVELOP 1", "DEVELOP 1", "DEVELOP 1", "SCORE"]))
    out.append(build("13_edge_zero_neg_extremes", "boundary", "zero, negative and oversized numbers",
        ["INIT 1 0", "STATE 1", "RECRUIT 1 0", "RECRUIT 1 -5", "MOVE 1 1 -2", "ATTACK 1 1 0",
         "QUERY 0", "RANK 0", "RANK 64", "STEP", "STATS", "SCORE", "INIT 64 1000000", "STATE 64",
         "RANK 5", "STATS"]))
    out.append(build("14_edge_single_and_ties", "boundary", "single territory world and score ties",
        ["INIT 1 100", "STATE 1", "RECRUIT 1 4", "RANK 1", "QUERY 1", "STEP", "STEP", "SCORE",
         "INIT 4 10", "RANK 4", "INIT 3 0", "QUERY 0", "SCORE"]))
    return out

def control_cases():
    out = []
    out.append(build("15_cf_early_exits", "control_flow", "guard clauses reject before any mutation",
        ["STATE 1", "STEP", "UNDO", "INIT 5 200", "ATTACK 1 2 0", "DEVELOP 2", "RECRUIT 2 5",
         "STATE 1", "DEVELOP 1", "DEVELOP 1", "DEVELOP 1", "DEVELOP 1", "STATE 1",
         "MOVE 1 2 99", "ATTACK 1 2 99", "STATS"]))
    out.append(build("16_cf_loop_continue_break", "control_flow", "iteration with continue, break and bounds",
        ["INIT 10 300", "STEP", "STEP", "QUERY 0", "QUERY 1", "RANK 10", "RANK 1",
         "RECRUIT 1 26", "ATTACK 1 2 14", "ATTACK 2 3 4", "MOVE 3 4 1", "MOVE 4 5 1",
         "QUERY 1", "QUERY 0", "RANK 7", "STATS"]))
    out.append(build("17_cf_shortcircuit", "control_flow", "compound guards and precedence ordering",
        ["INIT 5 60", "RECRUIT 1 5", "ATTACK 1 1 2", "ATTACK 1 7 2", "ATTACK 1 2 0",
         "MOVE 2 1 1", "MOVE 1 2 1", "MOVE 1 3 3", "ATTACK 1 3 3", "STATE 3",
         "INIT 2 40", "MOVE 1 2 5", "MOVE 2 1 5", "STATE 1", "STATE 2"]))
    return out

def error_cases():
    out = []
    out.append(build("18_err_syntax_args", "error_handling", "syntax and arity errors then recovery",
        ["HELLO", "INIT", "INIT 5", "INIT 5 100 9", "INIT five 100", "INIT 5 1e3",
         "INIT 5 100", "STATE", "STATE 1 2", "STATE x", "RANK", "QUERY 2", "STATS", "SCORE"]))
    out.append(build("19_err_domain_recovery", "error_handling", "domain errors leave state intact",
        ["INIT 4 30", "RECRUIT 1 10", "DEVELOP 1", "RECRUIT 9 2", "RECRUIT 1 -3", "MOVE 1 9 4",
         "MOVE 1 3 4", "ATTACK 1 1 4", "ATTACK 1 2 4", "STATS", "STATE 1", "RECRUIT 1 2",
         "STATE 1", "ATTACK 1 2 4", "STATE 2", "SCORE"]))
    out.append(build("20_err_undo_empty", "error_handling", "empty undo stack and exhaustive rollback",
        ["INIT 4 100", "UNDO", "UNDO", "RECRUIT 1 4", "UNDO", "UNDO", "RECRUIT 1 4", "DEVELOP 1",
         "ATTACK 1 2 6", "UNDO", "UNDO", "UNDO", "UNDO", "STATE 1", "STATS"]))
    return out

def stress_cases():
    rng = random.Random(2026)
    scale = ["INIT 12 8000"]
    for tick in range(70):
        scale.append("RECRUIT 1 " + str(rng.randint(1, 9)))
        scale.append("ATTACK 1 " + str(rng.randint(1, 12)) + " " + str(rng.randint(1, 14)))
        scale.append("STEP")
        if tick % 4 == 0:
            scale.append("DEVELOP 1")
        if tick % 5 == 0:
            scale.append("STATE " + str(rng.randint(1, 12)))
        if tick % 7 == 0:
            scale.append("QUERY " + str(rng.randint(0, 1)))
        if tick % 9 == 0:
            scale.append("RANK " + str(rng.randint(1, 12)))
        if tick % 11 == 0:
            scale.append("STATS")
        if tick % 13 == 0:
            scale.append("SCORE")
        if tick % 17 == 0:
            scale.append("UNDO")
    scale.append("STATS")
    scale.append("SCORE")
    churn = ["INIT 8 900"]
    for step in range(240):
        pick = rng.randint(0, 9)
        if pick < 3:
            churn.append("ATTACK 1 " + str(rng.randint(1, 8)) + " " + str(rng.randint(1, 30)))
        elif pick < 5:
            churn.append("UNDO")
        elif pick < 7:
            churn.append("RECRUIT 1 " + str(rng.randint(1, 12)))
        elif pick < 8:
            churn.append("MOVE 1 " + str(rng.randint(1, 8)) + " " + str(rng.randint(1, 6)))
        elif pick < 9:
            churn.append("STEP")
        else:
            churn.append("QUERY " + str(rng.randint(0, 1)))
    churn.append("RANK 8")
    churn.append("STATS")
    return [
        build("21_stress_scale", "stress", "long deterministic campaign with every command", scale),
        build("22_stress_churn", "stress", "adversarial interleaving of attacks, moves and undos", churn),
    ]

def main():
    os.makedirs(CASES, exist_ok=True)
    cases = []
    cases.append(build("01_smoke_basic", "smoke", "init then state, stats and score",
        ["INIT 4 120", "STATE 1", "STATS", "SCORE", "QUIT"]))
    cases.append(build("02_smoke_workflow", "smoke", "recruit, attack, step and rank",
        ["INIT 5 300", "RECRUIT 1 10", "ATTACK 1 2 12", "STEP", "RANK 3", "STATS", "UNDO", "STATE 1"]))
    cases.extend(functional_cases())
    cases.extend(boundary_cases())
    cases.extend(control_cases())
    cases.extend(error_cases())
    cases.extend(stress_cases())
    entries = []
    for case in cases:
        path = case["id"] + ".in"
        with open(os.path.join(CASES, path), "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        entries.append({"id": case["id"], "tag": case["tag"],
                        "in_file": "cases/" + path,
                        "out_file": "cases/" + case["id"] + ".out",
                        "expected_exit_code": 0, "timeout_ms": 2000,
                        "description": case["description"]})
    manifest = {"schema_version": "2.0", "task_id": "p082_war_strategy",
                "default_timeout_ms": 2000, "float_tol": None, "cases": entries}
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(entries), "cases")

if __name__ == "__main__":
    main()
