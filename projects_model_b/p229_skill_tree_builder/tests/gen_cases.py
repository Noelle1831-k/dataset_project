"""Generate the deterministic Model-B command corpus and manifest."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
os.makedirs(CASES_DIR, exist_ok=True)
rng = random.Random(7777)
cases = []


def add_case(case_id, tag, description, lines):
    text = "\n".join(str(line) for line in lines).rstrip("\n") + "\n"
    path = os.path.join(CASES_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", "Initialize, register, learn, inspect, and exit.", [
    "INIT 120", "NODE blade 1 8 3 NONE", "LEARN blade 2", "QUERY NODE blade",
    "REPORT", "EXIT",
])
add_case("02_smoke_workflow", "smoke", "Two-tier build with query and leaderboard.", [
    "INIT 250", "NODE focus 1 10 3 NONE", "NODE spark 2 20 2 focus",
    "LEARN focus 3", "LEARN spark 2", "QUERY TOP 4", "QUERY FILTER tier=2 state=maxed",
    "REPORT", "EXIT",
])
add_case("03_func_register", "functional", "Registration, duplicate checks, and invalid definitions.", [
    "INIT 200", "NODE blade 1 5 5 NONE", "NODE guard 1 8 9 NONE",
    "NODE bash 2 12 3 blade", "QUERY NODE blade", "QUERY NODE bash",
    "NODE bash 2 12 3 blade", "NODE magic 2 20 2 missing", "NODE titan 6 10 2 NONE",
    "NODE swap 2 10 2 guard", "QUERY FILTER tier=all state=available", "EXIT",
])
add_case("04_func_learn_chain", "functional", "Prerequisite gating and rank caps across a chain.", [
    "INIT 500", "NODE root 1 10 2 NONE", "NODE mid 2 15 3 root",
    "NODE apex 3 20 2 mid", "LEARN mid 1", "LEARN root 1", "LEARN mid 1",
    "LEARN root 1", "LEARN mid 3", "LEARN apex 2", "QUERY NODE apex",
    "QUERY FILTER tier=2 state=maxed", "REPORT", "EXIT",
])
add_case("05_func_unlearn_refund", "functional", "Dependent removal guard and point refunds.", [
    "INIT 100", "NODE a 1 20 2 NONE", "NODE b 2 30 2 a", "LEARN a 2",
    "LEARN b 2", "UNLEARN a 1", "UNLEARN b 1", "UNLEARN a 1",
    "NODE c 1 50 1 NONE", "LEARN c 1", "REPORT", "UNLEARN c 1", "REPORT", "EXIT",
])
add_case("06_func_rollback_chain", "functional", "Rollback removes mutations in reverse order.", [
    "INIT 150", "NODE x 1 10 2 NONE", "LEARN x 2", "NODE y 2 15 2 x",
    "LEARN y 1", "UNLEARN x 1", "QUERY NODE y", "ROLLBACK 1", "QUERY NODE y",
    "ROLLBACK 2", "QUERY NODE x", "ROLLBACK 10", "REPORT", "EXIT",
])
add_case("07_func_filter_states", "functional", "Every disjoint status and tier filter branch.", [
    "INIT 300", "NODE alpha 1 10 2 NONE", "NODE beta 2 10 2 alpha",
    "NODE charm 2 15 1 NONE", "NODE delta 3 12 1 beta", "NODE echo 1 9 1 NONE",
    "LEARN alpha 2", "LEARN beta 1", "LEARN echo 1", "QUERY FILTER tier=2 state=locked",
    "QUERY FILTER tier=2 state=learned", "QUERY FILTER state=available tier=all",
    "QUERY FILTER tier=1 state=maxed", "QUERY FILTER tier=all state=maxed", "EXIT",
])
add_case("08_func_top_ordering", "functional", "Score ties resolve by ranks, tier, then id.", [
    "INIT 400", "NODE alpha 4 5 1 NONE", "NODE beta 2 5 2 NONE",
    "NODE gamma 4 5 1 NONE", "NODE delta 1 9 1 NONE", "LEARN alpha 1",
    "LEARN beta 2", "LEARN gamma 1", "LEARN delta 1", "QUERY TOP 10", "EXIT",
])
add_case("09_func_report_metrics", "functional", "Median, p90, completion, and outlier rollup.", [
    "INIT 900", "NODE n10 1 10 2 NONE", "NODE n20 2 20 2 NONE",
    "NODE n30 3 30 2 NONE", "NODE n40 4 40 2 NONE", "NODE n50 5 50 1 NONE",
    "NODE n60 1 60 1 NONE", "NODE n150 2 150 1 NONE", "LEARN n10 2",
    "LEARN n20 1", "LEARN n30 2", "LEARN n40 1", "LEARN n50 1", "LEARN n60 1",
    "REPORT", "EXIT",
])
add_case("10_func_node_details", "functional", "Detail lines expose missing prerequisite ranks.", [
    "INIT 240", "NODE base 1 10 3 NONE", "NODE tier2 2 12 2 base",
    "NODE tier3 3 18 1 tier2", "NODE free 1 4 2 NONE", "QUERY NODE tier3",
    "LEARN base 2", "QUERY NODE tier3", "LEARN base 1", "QUERY NODE tier2",
    "LEARN tier2 2", "QUERY NODE tier3", "LEARN tier3 1", "QUERY NODE tier3",
    "QUERY NODE free", "EXIT",
])
add_case("11_edge_empty", "boundary", "Empty registry, zero budget, zero statistics.", [
    "", "   ", "INIT 0", "REPORT", "QUERY FILTER tier=all state=all",
    "QUERY TOP 10", "QUERY NODE absent", "EXIT",
])
add_case("12_edge_thresholds", "boundary", "Exact and off-by-one numeric boundaries.", [
    "INIT 100", "NODE t1 1 1 1 NONE", "LEARN t1 1", "NODE t5 5 999 9 NONE",
    "LEARN t5 1", "NODE badtier 0 10 1 NONE", "NODE badcost 1 0 1 NONE",
    "NODE badmax 1 10 10 NONE", "QUERY TOP 0", "QUERY TOP 1001",
    "QUERY FILTER tier=0 state=all", "EXIT",
])
add_case("13_edge_zero_neg_extremes", "boundary", "Zero, negative, and oversized integers are rejected.", [
    "INIT -1", "INIT 100", "NODE n 1 0 1 NONE", "NODE n 1 10 -2 NONE",
    "NODE n 1 10 1 NONE", "LEARN n -1", "LEARN n 0", "LEARN n 9",
    "UNLEARN n -1", "UNLEARN n 0", "QUERY TOP -3", "QUERY TOP 999999999",
    "INIT 0", "REPORT", "EXIT",
])
add_case("14_edge_single_and_ties", "boundary", "A one-node tree and repeated equal scores.", [
    "INIT 50", "NODE solo 1 7 1 NONE", "QUERY NODE solo", "LEARN solo 1",
    "QUERY TOP 3", "REPORT", "QUERY FILTER tier=1 state=maxed", "UNLEARN solo 1",
    "UNLEARN solo 1", "REPORT", "EXIT",
])
add_case("15_cf_early_exits", "control_flow", "EXIT and QUIT short-circuit later input.", [
    "", "INIT 30", "NODE a 1 5 1 NONE", "REPORT", "EXIT", "LEARN a 1", "REPORT",
])
add_case("16_cf_loop_continue_break", "control_flow", "Blank and failing lines continue to recovery.", [
    "", "INIT 60", "NOPE", "NODE a 1 5 2 NONE", "LEARN a 3", "LEARN a 2",
    "QUERY NODE ghost", "QUERY FILTER tier=2 state=learned", "QUERY TOP 2",
    "REPORT", "EXIT", "REPORT",
])
add_case("17_err_syntax_args", "error_handling", "Arity, key, and command syntax failures.", [
    "INIT", "INIT 10 20", "INIT 100", "NODE", "NODE a 1 5 1", "NODE a 1 5 1 NONE extra",
    "QUERY", "QUERY NODE", "QUERY FILTER tier=1", "QUERY FILTER state=all tier=1",
    "QUERY FILTER tier=x state=all", "QUERY BAD a", "REPORT extra", "ROLLBACK",
    "ROLLBACK 0", "exit", "EXIT",
])
add_case("18_err_domain_recovery", "error_handling", "Policy errors followed by successful repairs.", [
    "INIT 80", "NODE a 1 10 2 NONE", "NODE b 2 20 2 a", "LEARN b 1",
    "LEARN a 3", "LEARN a 2", "LEARN b 2", "UNLEARN b 1", "LEARN b 1",
    "UNLEARN a 1", "NODE c 3 30 1 b", "LEARN c 1", "ROLLBACK 99", "REPORT",
    "UNLEARN b 1", "UNLEARN a 1", "REPORT", "EXIT",
])

# Scale case: 130 definitions plus 430 deterministic operations.
lines = ["INIT 1000000"]
ids = []
for i in range(1, 131):
    node_id = "k%03d" % i
    tier = 1 + (i % 5)
    cost = 1 + (i % 31)
    max_rank = 1 + (i % 5)
    prereq = "NONE"
    if i > 8 and i % 3 == 0:
        candidates = [old for old in ids if old[1] < tier]
        if candidates:
            prereq = rng.choice(candidates)[0]
    lines.append("NODE %s %d %d %d %s" % (node_id, tier, cost, max_rank, prereq))
    ids.append((node_id, tier))
for _ in range(260):
    node_id = rng.choice(ids)[0]
    lines.append("LEARN %s %d" % (node_id, 1 + rng.randrange(3)))
for _ in range(50):
    lines.append("QUERY NODE " + rng.choice(ids)[0])
for _ in range(30):
    lines.append("QUERY FILTER tier=%d state=%s" % (1 + rng.randrange(5), rng.choice(["all", "learned", "locked", "available", "maxed"])))
for _ in range(30):
    lines.append("QUERY TOP %d" % (1 + rng.randrange(25)))
for _ in range(30):
    lines.append("REPORT")
for _ in range(20):
    lines.append("UNLEARN %s %d" % (rng.choice(ids)[0], 1 + rng.randrange(2)))
for _ in range(10):
    lines.append("ROLLBACK %d" % (1 + rng.randrange(6)))
lines.append("EXIT")
add_case("19_stress_scale", "stress", "Large catalog with 500+ mixed operations.", lines)

# Churn case: interleave definitions with mutation, rollback, and query traffic.
lines = ["INIT 900000"]
known = []
counter = 0
for step in range(700):
    if counter < 110 and (step < 80 or rng.random() < 0.16):
        counter += 1
        node_id = "c%03d" % counter
        tier = 1 + rng.randrange(5)
        cost = 1 + rng.randrange(80)
        max_rank = 1 + rng.randrange(5)
        lines.append("NODE %s %d %d %d NONE" % (node_id, tier, cost, max_rank))
        known.append(node_id)
        continue
    action = rng.randrange(10)
    pick = rng.choice(known) if known else "c001"
    if action < 3:
        lines.append("LEARN %s %d" % (pick, 1 + rng.randrange(3)))
    elif action < 5:
        lines.append("UNLEARN %s %d" % (pick, 1 + rng.randrange(2)))
    elif action < 7:
        lines.append("QUERY NODE " + pick)
    elif action == 7:
        lines.append("QUERY TOP %d" % (1 + rng.randrange(12)))
    elif action == 8:
        lines.append("ROLLBACK %d" % (1 + rng.randrange(5)))
    else:
        lines.append("QUERY FILTER tier=%d state=%s" % (1 + rng.randrange(5), rng.choice(["all", "learned", "locked", "available", "maxed"])))
lines.append("EXIT")
add_case("20_stress_adversarial_churn", "stress", "700 interleaved create/update/remove/rollback/query commands.", lines)

manifest = {
    "schema_version": "2.0",
    "task_id": "p229_skill_tree_builder",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
os.makedirs(CASES_DIR, exist_ok=True)
with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated", len(cases), "cases")
