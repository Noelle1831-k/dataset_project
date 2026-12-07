import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = []

def case(case_id, tag, description, lines):
    CASES.append((case_id, tag, description, "\n".join(lines) + "\n"))

case("01_smoke_basic", "smoke", "Add, route, stats and undo on one road.", [
    "ADD_ROAD R1 1 2 100 1 10", "ROUTE 1 2", "STATS", "UNDO", "STATS", "QUIT"])
case("02_smoke_workflow", "smoke", "Small network workflow with update and ranking.", [
    "ADD_ROAD R1 1 2 10 2 9", "ADD_ROAD R2 2 3 20 3 8",
    "UPDATE_ROAD R1 5 1 10", "ROUTE 1 3", "RANK 3 1 10", "STATS"])
case("03_func_crud", "functional", "Create, update, delete and undo CRUD transitions.", [
    "ADD_ROAD A 1 2 100 4 6", "ADD_ROAD B 2 3 50 2 9",
    "UPDATE_ROAD A 80 2 8", "DELETE_ROAD B", "RANK 5 1 10",
    "STATS", "UNDO", "ROUTE 1 3", "STATS"])
case("04_func_route_opt", "functional", "Route chooses the minimum weighted path.", [
    "ADD_ROAD S1 1 2 100 1 10", "ADD_ROAD S2 2 4 100 1 10",
    "ADD_ROAD F1 1 3 20 10 1", "ADD_ROAD F2 3 4 20 10 1",
    "ROUTE 1 4", "UPDATE_ROAD S1 10 1 10", "ROUTE 1 4"])
case("05_func_route_tie", "functional", "Equal-cost routes use lexicographic node tie-break.", [
    "ADD_ROAD T1 1 2 10 1 10", "ADD_ROAD T2 2 4 10 1 10",
    "ADD_ROAD T3 1 3 10 1 10", "ADD_ROAD T4 3 4 10 1 10",
    "ROUTE 1 4", "ROUTE 4 1", "ADD_ROAD T5 2 3 10 1 10", "ROUTE 1 4"])
case("06_func_rank_filter", "functional", "Ranking filters, scores and deterministic ties.", [
    "ADD_ROAD R1 1 2 10 1 10", "ADD_ROAD R2 2 3 5 1 10",
    "ADD_ROAD R3 3 4 7 1 8", "ADD_ROAD R4 4 5 1 9 10",
    "ADD_ROAD R5 5 6 10 1 10", "RANK 3 9 5", "RANK 10 1 10", "RANK 2 8 1"])
case("07_func_stats_components", "functional", "Components, incident count and averages.", [
    "ADD_ROAD A 1 2 10 9 7", "ADD_ROAD B 2 3 11 2 10",
    "ADD_ROAD C 10 11 20 1 2", "ADD_ROAD D 12 13 40 5 5",
    "STATS", "DELETE_ROAD B", "STATS", "UNDO", "STATS"])
case("08_func_undo_chain", "functional", "Nested undo restores every inverse transition.", [
    "ADD_ROAD A 1 2 10 1 10", "ADD_ROAD B 2 3 20 2 9",
    "UPDATE_ROAD A 30 3 8", "DELETE_ROAD B", "STATS",
    "UNDO", "ROUTE 1 3", "UNDO", "STATS", "UNDO", "UNDO", "STATS", "UNDO"])
case("09_func_cross_state", "functional", "Updates change later route and aggregate results.", [
    "ADD_ROAD A 1 2 100 1 10", "ADD_ROAD B 1 3 20 10 1",
    "ADD_ROAD C 3 2 20 10 1", "ROUTE 1 2", "UPDATE_ROAD A 10 1 10",
    "ROUTE 1 2", "UPDATE_ROAD B 1000 1 10", "ROUTE 1 2", "STATS"])
case("10_func_multi_route", "functional", "Several source-target route queries over one network.", [
    "ADD_ROAD E1 1 2 7 1 7", "ADD_ROAD E2 2 3 8 2 8",
    "ADD_ROAD E3 1 3 30 9 3", "ADD_ROAD E4 3 4 4 1 10",
    "ADD_ROAD E5 2 4 5 10 2", "ROUTE 1 4", "ROUTE 1 3",
    "ROUTE 2 4", "ROUTE 2 2", "STATS"])
case("11_edge_empty", "boundary", "Blank input and QUIT produce no output.", ["   ", "\t", "", "QUIT"])
case("12_edge_thresholds", "boundary", "Exact traffic, quality and distance boundaries.", [
    "ADD_ROAD T1 1 2 1 1 10", "ADD_ROAD T2 2 3 1000000 10 1",
    "RANK 5 10 10", "RANK 5 1 1", "ROUTE 1 3", "STATS"])
case("13_edge_zero_neg_extremes", "boundary", "Reject zero and negative metrics then accept extremes.", [
    "ADD_ROAD Z1 1 2 0 1 10", "ADD_ROAD Z2 1 2 -5 1 10",
    "ADD_ROAD Z3 0 2 10 1 10", "ADD_ROAD BIG 1 2 1000000 10 1",
    "ROUTE 1 2", "STATS"])
case("14_edge_single_ties", "boundary", "Single road, exact score tie, delete undo cycle.", [
    "ADD_ROAD ONLY 2 1 7 4 8", "ADD_ROAD TIE 1 3 7 4 8",
    "RANK 5 1 10", "ROUTE 1 2", "DELETE_ROAD ONLY", "STATS", "UNDO", "ROUTE 2 1"])
case("15_cf_early_exits", "control_flow", "Guard clauses for missing data followed by recovery.", [
    "ROUTE 1 2", "ADD_ROAD A 1 2 10 1 10", "ADD_ROAD A 1 2 10 1 10",
    "ROUTE 1 3", "DELETE_ROAD B", "ROUTE 1 2", "DELETE_ROAD A",
    "ROUTE 1 2", "UNDO", "ROUTE 1 2"])
case("16_cf_loop_break", "control_flow", "Repeated ranking limits and alternating path choices.", [
    "ADD_ROAD A 1 2 9 1 9", "ADD_ROAD B 2 3 9 1 9", "ADD_ROAD C 1 3 20 2 10",
    "ADD_ROAD D 3 4 9 1 9", "ADD_ROAD E 1 4 100 10 1",
    "RANK 1 1 10", "RANK 2 1 10", "RANK 10 1 10", "ROUTE 1 4",
    "UPDATE_ROAD C 5 1 10", "ROUTE 1 4", "ROUTE 4 1", "STATS", "UNDO", "ROUTE 1 2"])
case("17_err_syntax_args", "error_handling", "Malformed command and arity errors recover cleanly.", [
    "ADD_ROAD", "ADD_ROAD A 1", "ADD_ROAD A x 2 5 1 5",
    "UPDATE_ROAD A 1 2", "ROUTE 1", "RANK 2 5", "STATS extra",
    "UNDO extra", "BOGUS", "ADD_ROAD OK 1 2 5 1 5", "ROUTE 1 2"])
case("18_err_domain_recovery", "error_handling", "Domain violations and missing ids followed by success.", [
    "ADD_ROAD A 1 2 0 1 5", "ADD_ROAD B 1 2 4 11 5",
    "ADD_ROAD C 1 2 4 5 0", "ADD_ROAD D 1 1 4 5 5",
    "ADD_ROAD E 1 10000 4 5 5", "ADD_ROAD F 1 2 1000001 5 5",
    "ADD_ROAD OK1 1 2 4 5 5", "UPDATE_ROAD OK1 0 5 5",
    "UPDATE_ROAD MISSING 3 5 5", "DELETE_ROAD MISSING", "ROUTE 1 2", "STATS"])

rng = random.Random(2026)
stress = []
for index in range(240):
    a = index % 60 + 1
    b = (index + 1) % 60 + 1
    stress.append("ADD_ROAD R%d %d %d %d %d %d" % (
        index, a, b, rng.randint(1, 1000), rng.randint(1, 10), rng.randint(1, 10)))
active = list(range(240))
for _ in range(100):
    index = rng.choice(active)
    stress.append("UPDATE_ROAD R%d %d %d %d" % (
        index, rng.randint(1, 1000000), rng.randint(1, 10), rng.randint(1, 10)))
for _ in range(50):
    index = active.pop(rng.randrange(len(active)))
    stress.append("DELETE_ROAD R%d" % index)
for _ in range(60):
    stress.append("RANK %d %d %d" % (rng.randint(1, 25), rng.randint(1, 10), rng.randint(1, 10)))
for _ in range(60):
    stress.append("STATS")
for _ in range(50):
    stress.append("ROUTE %d %d" % (rng.randint(1, 60), rng.randint(1, 60)))
for _ in range(40):
    stress.append("UNDO")
case("19_stress_scale", "stress", "600 deterministic commands over a dense sixty-node network.", stress)

churn = []
for index in range(80):
    churn.append("ADD_ROAD N%d %d %d %d %d %d" % (
        index, index % 20 + 1, (index * 7 + 3) % 20 + 1,
        rng.randint(1, 500), rng.randint(1, 10), rng.randint(1, 10)))
active = list(range(80))
next_id = 1000
for _ in range(420):
    op = rng.randrange(7)
    if op == 0:
        churn.append("ADD_ROAD N%d %d %d %d %d %d" % (
            next_id, rng.randint(1, 20), rng.randint(1, 20),
            rng.randint(1, 500), rng.randint(1, 10), rng.randint(1, 10)))
        active.append(next_id)
        next_id += 1
    elif op == 1:
        chosen = rng.choice(active) if active else 999999
        churn.append("UPDATE_ROAD N%d %d %d %d" % (
            chosen, rng.randint(1, 500), rng.randint(1, 10), rng.randint(1, 10)))
    elif op == 2:
        chosen = rng.choice(active) if active else 999999
        churn.append("DELETE_ROAD N%d" % chosen)
        if chosen in active:
            active.remove(chosen)
    elif op == 3:
        churn.append("UNDO")
    elif op == 4:
        churn.append("ROUTE %d %d" % (rng.randint(1, 20), rng.randint(1, 20)))
    elif op == 5:
        churn.append("RANK %d %d %d" % (rng.randint(1, 10), rng.randint(1, 10), rng.randint(1, 10)))
    else:
        churn.append("STATS")
case("20_stress_adversarial_churn", "stress", "Interleaved mutations, undo and queries under churn.", churn)

for case_id, tag, description, text in CASES:
    (ROOT / "cases").mkdir(exist_ok=True)
    (ROOT / "cases" / (case_id + ".in")).write_text(text)

manifest = {
    "schema_version": "2.0", "task_id": "p202_route_finder",
    "default_timeout_ms": 2000, "float_tol": None,
    "cases": [{"id": cid, "tag": tag, "in_file": "cases/" + cid + ".in",
               "out_file": "cases/" + cid + ".out", "expected_exit_code": 0,
               "timeout_ms": 2000, "description": desc}
              for cid, tag, desc, _ in CASES],
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
print("generated", len(CASES), "cases")
