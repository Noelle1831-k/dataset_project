import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(2026)

def q(gid, low, high):
    return f"QUERY {gid} {low} {high}"

cases = []
def add(cid, tag, desc, lines):
    cases.append((cid, tag, desc, "\n".join(lines) + "\n"))

add("01_smoke_basic", "smoke", "Create a goal, log a session, and inspect the dashboard.", [
    "GOAL 1 120", "SESSION 11 1 45 1", q(1, 0, 5)])
add("02_smoke_workflow", "smoke", "Vocabulary upsert, rank, undo, and re-query.", [
    "GOAL 1 60", "SESSION 10 1 30 1", "WORD 7 1 hola 70", "WORD 7 1 hola 90",
    q(1, 0, 5), "RANK 2", "UNDO", "RANK 1"])
add("03_func_goal_update", "functional", "Upsert changes the denominator and capped progress.", [
    "GOAL 1 100", "SESSION 11 1 20 1", q(1, 0, 9), "GOAL 1 50", q(1, 0, 9),
    "GOAL 1 30", q(1, 0, 9), "RANK 1"])
add("04_func_session_filters", "functional", "Inclusive range filtering and per-range aggregates.", [
    "GOAL 1 200", "GOAL 2 100", "SESSION 11 1 30 1", "SESSION 12 1 40 3",
    "SESSION 13 1 25 3", "SESSION 14 1 60 9", "SESSION 15 2 100 3",
    q(1, 2, 3), q(1, 3, 3), q(1, 100, 200), q(1, 0, 0), q(2, 0, 10)])
add("05_func_word_upsert", "functional", "Word insert, mastery update, and floor average.", [
    "GOAL 1 100", "WORD 8 1 alpha 40", "WORD 9 1 beta 90", "WORD 8 1 gamma 60",
    q(1, 0, 10), "WORD 8 1 gamma 100", q(1, 0, 10), "RANK 1"])
add("06_func_drop_cascade", "functional", "Drop a goal and cascade its sessions and words.", [
    "GOAL 1 30", "GOAL 2 30", "SESSION 11 1 20 1", "WORD 8 1 one 70",
    "SESSION 12 2 10 2", "WORD 9 2 two 80", "DROP G 1", q(2, 0, 5),
    "RANK 4", "UNDO", q(1, 0, 5), q(2, 0, 5)])
add("07_func_drop_recovery", "functional", "Drop session and word, then restore each with undo.", [
    "GOAL 1 40", "SESSION 11 1 10 1", "SESSION 12 1 20 2", "WORD 8 1 hola 50",
    "WORD 9 1 adios 60", "DROP S 11", q(1, 0, 3), "DROP W 9", q(1, 0, 3),
    "UNDO", q(1, 0, 3), "UNDO", q(1, 0, 3)])
add("08_func_undo_chain", "functional", "Multi-level undo replays snapshots including empty state.", [
    "GOAL 1 40", "SESSION 11 1 10 1", "WORD 5 1 hola 50", "DROP S 11",
    "UNDO", "UNDO", "UNDO", "UNDO", q(1, 0, 5)])
add("09_func_rank_ties", "functional", "Equal progress ranks by minutes then ascending gid.", [
    "GOAL 1 100", "GOAL 2 50", "GOAL 3 10", "GOAL 4 20",
    "SESSION 1 1 100 1", "SESSION 2 2 50 1", "SESSION 3 3 20 1",
    "SESSION 4 4 20 1", "RANK 10"])
add("10_func_rank_k", "functional", "Top-k truncation, k beyond size, and progress cap tie.", [
    "GOAL 1 100", "GOAL 2 80", "GOAL 3 60", "GOAL 4 40",
    "SESSION 1 1 100 1", "SESSION 2 2 40 1", "SESSION 3 3 60 1",
    "SESSION 4 4 8 1", "RANK 2", "RANK 9", "RANK 1"])

add("11_edge_empty", "boundary", "Empty and whitespace-only stdin yields no output.", ["", "   ", "\t"])
add("12_edge_thresholds", "boundary", "Exact lower and upper limits on every numeric field.", [
    "GOAL 1 1", "SESSION 1 1 1 0", q(1, 0, 0), "WORD 2 1 A 0", "WORD 3 1 z 100",
    q(1, 0, 10000), "GOAL 2 100000", "SESSION 2 2 1440 10000",
    q(2, 10000, 10000), "RANK 1", "RANK 1000"])
add("13_edge_zero_neg_extremes", "boundary", "Reject zero, negatives, and out-of-range values then recover.", [
    "GOAL 0 10", "GOAL 1 0", "SESSION 1 1 0 1", "SESSION 1 1 1 -1",
    "WORD 1 1 ok 101", "WORD 1 1 ok -1", "GOAL 5 100", "SESSION 9 5 10 1",
    q(5, -1, 5), q(5, 5, 1), "RANK 0", "RANK 1001", q(5, 0, 0)])
add("14_edge_single_and_ties", "boundary", "Single tiny goal, tie handling, and undo to no goal.", [
    "GOAL 7 1", "SESSION 1 7 1 0", "WORD 4 7 solo 50", q(7, 0, 0),
    "RANK 1", "RANK 9", "UNDO", "UNDO", "UNDO", q(7, 0, 0)])

add("15_cf_early_exits", "control_flow", "Guard clauses exit bad commands before state changes.", [
    "SESSION 1 1 5 1", q(1, 0, 1), "DROP X 1", "DROP G 99", "UNDO",
    "GOAL 1 10 extra", "GOAL 1 20", "SESSION 2 1 5 2", q(1, 1, 3),
    "RANK 1", "WORD 3 1 ok 50", "UNDO", q(1, 0, 8)])
add("16_cf_loop_continue_break", "control_flow", "Dense loops with narrow scans, drops, and rollback.", [
    "GOAL 1 80", "GOAL 2 80", "GOAL 3 80"] + [
    f"SESSION {100+i} {1+i%3} {5+i%17} {i%9}" for i in range(36)] + [
    q(1, 0, 2), q(2, 3, 5), q(3, 6, 8), "RANK 5", "DROP S 101",
    "DROP S 102", q(1, 0, 9), "UNDO", "UNDO", q(1, 0, 9), "RANK 2"])

add("17_err_syntax_args", "error_handling", "Syntax, arity, token, and numeric errors followed by valid work.", [
    "go 1 2", "GOAL", "GOAL x 10", "GOAL 1 10x", "GOAL 1 10 extra",
    "SESSION 1 1 5", "SESSION x 1 5 1", "WORD 5 1 bad!term 50",
    "WORD 5 1 ok 50 extra", "RANK nope", "DROP Q 1", "GOAL 1 10",
    "SESSION 1 1 5 1", "WORD 5 1 ok 50", q(1, 0, 5)])
add("18_err_domain_recovery", "error_handling", "Domain conflicts and missing entities, then recovery.", [
    "GOAL 1 100", "SESSION 1 1 10 1", "SESSION 1 1 20 2", "SESSION 2 2 10 1",
    q(2, 0, 5), "DROP S 9", "WORD 1 2 term 50", "WORD 1 1 term 101",
    "SESSION 3 1 0 1", "GOAL 2 50", "SESSION 4 2 5 0", "WORD 2 2 hola 20",
    q(2, 0, 5), "DROP S 1", "UNDO", "RANK 3"])

stress = ["GOAL 1 100"]
for i in range(2, 11):
    stress.append(f"GOAL {i} {RNG.randint(20, 200)}")
for i in range(220):
    stress.append(f"SESSION {1000+i} {RNG.randint(1,10)} {RNG.randint(1,120)} {RNG.randint(0,30)}")
for i in range(80):
    stress.append(f"WORD {5000+i} {RNG.randint(1,10)} w{i} {RNG.randint(0,100)}")
for i in range(120):
    gid = RNG.randint(1, 10)
    low = RNG.randint(0, 30)
    stress.append(q(gid, low, low + RNG.randint(0, 10)))
for i in range(60):
    stress.append(f"RANK {RNG.randint(1, 15)}")
for i in range(50):
    stress.append("UNDO")
for i in range(20):
    stress.append(f"GOAL {RNG.randint(1, 10)} {RNG.randint(20, 200)}")
add("19_stress_scale", "stress", "Deterministic 560-command mixed workload.", stress)

churn = [f"GOAL {i} {40 + i * 5}" for i in range(1, 9)]
for i in range(70):
    gid = (i % 8) + 1
    churn.append(f"SESSION {1000+i} {gid} {10 + i%11} {i%15}")
    churn.append(f"WORD {3000+i} {gid} t{i} {i%101}")
    churn.append("RANK 8")
    churn.append(f"DROP S {1000+i}")
    churn.append("UNDO")
    churn.append(q(gid, 0, 14))
add("20_stress_adversarial_churn", "stress", "428-command churn with interleaved add/drop/undo/query.", churn)

manifest = {"schema_version": "2.0", "task_id": "p470_language_learning_tracker",
            "default_timeout_ms": 2000, "float_tol": None, "cases": []}
for cid, tag, desc, text in cases:
    (CASES / f"{cid}.in").write_text(text, encoding="utf-8")
    manifest["cases"].append({"id": cid, "tag": tag, "in_file": f"cases/{cid}.in",
        "out_file": f"cases/{cid}.out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": desc})
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(cases)} cases")
