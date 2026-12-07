"""Generate the deterministic semantic-preservation suite for p229."""

import json
import random
from pathlib import Path

TASK_ID = "p229_skill_tree_builder"
HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"


def case(cases, name, tag, description, text):
    cases.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/{}.in".format(name),
        "out_file": "cases/{}.out".format(name),
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    (CASES / (name + ".in")).write_text(text.strip() + "\n", encoding="utf-8")


def base():
    return [
        "INIT Hero 10",
        "NODE ADD 1 Blade 3 20 0",
        "NODE ADD 2 Edge 4 35 1",
        "LEARN 1",
        "LEARN 2",
        "QUERY LEARNED",
        "STATS",
        "QUIT",
    ]


def build_cases():
    cases = []
    case(cases, "01_smoke_basic", "smoke",
         "Initialize, add, learn, list and report.",
         "\n".join(base()))
    case(cases, "02_smoke_workflow", "smoke",
         "Exercise every top-level command in one session.",
         """
INIT Ranger 12
NODE ADD 10 Aim 2 12 0
NODE ADD 11 Volley 4 30 10
NODE ADD 12 Trap 3 18 0
NODE UPDATE 11 5 36
LEARN 10
QUERY READY
LEARN 11
UNDO
QUERY TOP 2
STATS
QUIT
""")
    case(cases, "03_func_add_update_remove", "functional",
         "CRUD edits and sorted snapshots.",
         """
INIT Smith 8
NODE ADD 1 Forge 2 10 0
NODE ADD 2 Alloy 3 16 1
NODE ADD 3 Polish 1 5 2
NODE UPDATE 3 2 9
QUERY ALL
NODE REMOVE 3
QUERY ALL
STATS
""")
    case(cases, "04_func_learn_prereq", "functional",
         "Prerequisite chain and point spending.",
         """
INIT Mage 20
NODE ADD 1 Spark 3 10 0
NODE ADD 2 Fireball 7 40 1
NODE ADD 3 Inferno 10 90 2
LEARN 2
LEARN 1
LEARN 2
LEARN 3
QUERY LEARNED
STATS
""")
    case(cases, "05_func_query_filters", "functional",
         "Substring, cost-range, ready and learned scans.",
         """
INIT Scout 15
NODE ADD 5 Bolt 2 9 0
NODE ADD 3 Frostbolt 5 20 5
NODE ADD 9 Firebolt 4 15 5
NODE ADD 7 Trap 3 12 0
LEARN 5
QUERY READY
QUERY NAME bolt
QUERY COST 3 4
QUERY ALL
""")
    case(cases, "06_func_ranking_ties", "functional",
         "Top-K ranking with power, cost and ID tie-breaks.",
         """
INIT Duelist 100
NODE ADD 7 Alpha 4 20 0
NODE ADD 2 Beta 2 20 0
NODE ADD 9 Gamma 3 20 0
NODE ADD 4 Delta 5 30 0
LEARN 7
LEARN 2
LEARN 9
LEARN 4
QUERY TOP 2
QUERY TOP 9
STATS
""")
    case(cases, "07_func_undo_chain", "functional",
         "Nested inverse replay restores an empty tree.",
         """
INIT Tinker 9
NODE ADD 1 Core 3 8 0
NODE ADD 2 Boost 2 12 1
NODE UPDATE 1 4 10
LEARN 1
UNDO
UNDO
UNDO
UNDO
QUERY ALL
STATS
UNDO
""")
    case(cases, "08_func_stats_math", "functional",
         "Integer average, median and efficiency score.",
         """
INIT Analyst 12
NODE ADD 1 A 2 10 0
NODE ADD 2 B 3 20 0
NODE ADD 3 C 4 40 0
NODE ADD 4 D 3 80 0
LEARN 1
LEARN 2
LEARN 3
LEARN 4
STATS
QUERY TOP 3
""")
    case(cases, "09_func_cross_command", "functional",
         "Mutations, state errors and recovery interact.",
         """
INIT Warden 11
NODE ADD 8 Root 2 7 0
NODE ADD 6 Guard 4 18 8
LEARN 8
NODE UPDATE 8 3 9
NODE REMOVE 8
NODE REMOVE 6
LEARN 6
UNDO
LEARN 6
QUERY ALL
STATS
""")
    case(cases, "10_func_remove_dependency", "functional",
         "Dependent nodes block removal until detached.",
         """
INIT Mason 6
NODE ADD 1 Base 1 4 0
NODE ADD 2 Arch 2 9 1
NODE ADD 3 Cap 1 3 2
NODE REMOVE 1
NODE REMOVE 2
NODE REMOVE 1
QUERY ALL
STATS
""")
    case(cases, "11_edge_empty", "boundary",
         "Blank and whitespace-only stdin exits cleanly.",
         "   \n\n\t\n  \n")
    case(cases, "12_edge_thresholds", "boundary",
         "Zero, maximum-value and inclusive range boundaries.",
         """
INIT Zero 0
NODE ADD 1 Free 0 0 0
LEARN 1
NODE ADD 2 Paid 1 1 0
LEARN 2
UNDO
NODE UPDATE 1 1000000 1000000
QUERY COST 0 0
QUERY COST 1000000 1000000
STATS
""")
    case(cases, "13_edge_zero_neg_extremes", "boundary",
         "Signed garbage, empty top-K, zero-cost nodes and reversal.",
         """
INIT Extreme 5
NODE ADD 1 Root 0 0 0
NODE ADD 2 Paid 1 1 0
NODE REMOVE 999
LEARN 1
LEARN 2
LEARN 2
INIT Again 3
NODE ADD 3 Bad -1 5 0
NODE ADD 4 Bad2 2 -5 0
NODE ADD 5 Held 2 3 -1
QUERY TOP 0
QUERY COST 1 0
QUERY ALL
STATS
""")
    case(cases, "14_edge_single_and_ties", "boundary",
         "Single node and equal-score ranking ties.",
         """
INIT Solo 25
NODE ADD 1 A 1 5 0
NODE ADD 2 B 1 5 0
NODE ADD 3 C 1 5 0
NODE ADD 4 D 1 7 0
NODE ADD 5 E 1 5 0
LEARN 5
LEARN 4
LEARN 3
LEARN 2
LEARN 1
QUERY TOP 3
STATS
""")
    case(cases, "15_cf_early_exits", "control_flow",
         "Guard clauses before initialization and malformed QUIT.",
         """
STATS
NODE ADD 1 X 1 1 0
QUIT extra
INIT Flow 4
LEARN 99
QUERY NAME zzz
QUERY ALL
STATS
""")
    case(cases, "16_cf_loop_continue_break", "control_flow",
         "Scans skip learned nodes, break on missing parents and filter.",
         """
INIT Loop 30
NODE ADD 1 A 2 3 0
NODE ADD 2 B 3 8 1
NODE ADD 3 C 4 15 2
NODE ADD 4 D 1 2 0
NODE ADD 5 E 2 6 4
NODE ADD 6 F 3 12 0
LEARN 1
LEARN 4
QUERY READY
QUERY ALL
QUERY NAME B
QUERY COST 2 3
QUERY LEARNED
""")
    case(cases, "17_err_syntax_args", "error_handling",
         "Malformed tokens, arity and commands recover after each error.",
         """
INIT
INIT Hero abc
INIT Hero -1
INIT Hero 10
NODE ADD 1 X 2 4 0
NODE ADD 1 Y 2 5 0
NODE ADD 2
NODE JUMP 3 4
QUERY
QUERY TOP x
QUERY NAME
STATS
QUIT now
STATS
""")
    case(cases, "18_err_domain_recovery", "error_handling",
         "Domain errors are followed by successful recovery commands.",
         """
INIT Recover 7
NODE ADD 1 A 3 9 0
NODE ADD 2 B 2 4 1
NODE ADD 3 C 5 12 9
LEARN 2
LEARN 1
LEARN 2
NODE REMOVE 1
LEARN 3
UNDO
UNDO
QUERY ALL
STATS
""")
    rng = random.Random(2026)
    stress = ["INIT Stress 5000"]
    for node_id in range(1, 121):
        parent = 0 if node_id <= 3 else rng.randrange(1, node_id)
        stress.append("NODE ADD {} N{} {} {} {}".format(
            node_id, node_id, rng.randrange(0, 7),
            rng.randrange(0, 61), parent))
    for node_id in range(1, 91):
        stress.append("LEARN {}".format(node_id))
    for node_id in range(91, 121):
        stress.append("NODE UPDATE {} {} {}".format(
            node_id, rng.randrange(0, 7), rng.randrange(0, 61)))
    for index in range(170):
        mode = index % 5
        if mode == 0:
            stress.append("QUERY TOP 6")
        elif mode == 1:
            stress.append("QUERY COST {} {}".format(index % 9, index % 9 + 5))
        elif mode == 2:
            stress.append("QUERY NAME N1")
        elif mode == 3:
            stress.append("QUERY LEARNED")
        else:
            stress.append("QUERY ALL")
    for _ in range(80):
        stress.append("STATS")
    for _ in range(40):
        stress.append("UNDO")
    for _ in range(20):
        stress.append("QUERY TOP 5")
    stress.append("STATS")
    assert 500 <= len(stress) <= 800, len(stress)
    case(cases, "19_stress_scale", "stress",
         "A deterministic large tree with {} commands.".format(len(stress)),
         "\n".join(stress))

    churn = ["INIT Churn 120"]
    for node_id in range(1, 31):
        churn.append("NODE ADD {} C{} {} {} 0".format(
            node_id, node_id, node_id % 5, node_id * 3 % 29))
    for step in range(30):
        node_id = step % 30 + 1
        churn.append("LEARN {}".format(node_id))
        churn.append("NODE UPDATE {} {} {}".format(
            node_id, (step + 2) % 6, (step + 7) % 31))
        churn.append("NODE REMOVE {}".format(node_id))
        churn.append("QUERY TOP 4")
        churn.append("UNDO")
        churn.append("QUERY COST {} {}".format(step % 7, step % 7 + 3))
        churn.append("STATS")
    churn.append("NODE REMOVE 9999")
    churn.append("QUERY ALL")
    churn.append("STATS")
    case(cases, "20_stress_adversarial_churn", "stress",
         "Interleaved add/update/learn/remove/undo/query churn.",
         "\n".join(churn))
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(cases)))


if __name__ == "__main__":
    main()
