"""Generate the deterministic 20-case semantic-preservation suite."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
rng = random.Random(2026)
manifest = {
    "schema_version": "2.0",
    "task_id": "p141_dungeon_conqueror",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [],
}


def case(case_id, tag, lines, description):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    in_name = "cases/%s.in" % case_id
    out_name = "cases/%s.out" % case_id
    (BASE / in_name).write_text(text, encoding="utf-8")
    manifest["cases"].append({
        "id": case_id,
        "tag": tag,
        "in_file": in_name,
        "out_file": out_name,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


case("01_smoke_basic", "smoke", [
    "INIT 5 5 20 7",
    "ADD m1 M 1 0 8 3 10",
    "ADD t1 T 0 1 0 0 4",
    "QUERY ALL",
    "QUERY RANK 2",
    "STATS",
    "QUIT",
], "Initialize, add two entities, query and report.")

case("02_smoke_workflow", "smoke", [
    "INIT 4 4 30 6",
    "ADD a M 1 0 5 2 3",
    "ATTACK a",
    "ATTACK a",
    "MOVE D",
    "QUERY ALL",
    "UNDO",
    "STATS",
    "QUIT",
], "Combat, movement, query, undo and state summary.")

case("03_func_query_modes", "functional", [
    "INIT 8 6 50 12",
    "ADD z1 M 1 0 9 4 7",
    "ADD a1 T 2 2 0 0 25",
    "ADD m2 M 4 3 20 6 15",
    "ADD t2 T 0 1 0 0 5",
    "QUERY ALL",
    "QUERY MONSTERS",
    "QUERY TREASURES",
    "QUERY ID a1",
    "QUERY ID absent",
    "QUERY RANGE 1 0 4 3",
    "QUERY RANGE 2 0 2 0",
    "QUIT",
], "Every query selector, ID lookup and rectangle scan.")

case("04_func_move_collect", "functional", [
    "INIT 3 3 30 10",
    "ADD t0 T 0 1 0 0 4",
    "ADD t1 T 1 1 0 0 7",
    "ADD t2 T 2 2 0 0 9",
    "MOVE D",
    "MOVE R",
    "MOVE U",
    "MOVE U",
    "MOVE L",
    "MOVE L",
    "QUERY TREASURES",
    "STATS",
    "UNDO 2",
    "STATS",
    "QUIT",
], "Border clamping, treasure collection and rollback.")

case("05_func_attack_kill", "functional", [
    "INIT 6 6 40 15",
    "ADD brute M 1 0 10 5 8",
    "ADD sentry M 3 3 21 4 12",
    "ATTACK brute",
    "ATTACK sentry",
    "MOVE R",
    "MOVE R",
    "MOVE R",
    "MOVE D",
    "MOVE D",
    "MOVE D",
    "ATTACK sentry",
    "QUERY ALL",
    "STATS",
    "QUIT",
], "Kill looting, adjacency rejection and path movement.")

case("06_func_retaliation", "functional", [
    "INIT 5 5 6 2",
    "ADD beast M 0 0 5 3 4",
    "ATTACK beast",
    "ATTACK beast",
    "STATS",
    "QUERY MONSTERS",
    "ATTACK beast",
    "UNDO",
    "STATS",
    "QUIT",
], "Monster retaliation, hero death guard and resurrection.")

case("07_func_undo_replay", "functional", [
    "INIT 5 5 30 8",
    "ADD chest T 1 0 0 0 11",
    "MOVE R",
    "ADD imp M 2 0 5 1 2",
    "ATTACK imp",
    "ATTACK imp",
    "STATS",
    "UNDO 3",
    "STATS",
    "QUERY ALL",
    "UNDO 2",
    "STATS",
    "QUIT",
], "Multi-action inverse replay and cross-command state.")

case("08_func_rank_ties", "functional", [
    "INIT 10 10 60 9",
    "ADD aM M 2 2 8 3 6",
    "ADD bM M 5 5 6 4 6",
    "ADD cM M 7 1 10 2 1",
    "ADD dM M 1 8 2 9 1",
    "ADD gem T 9 9 0 0 20",
    "QUERY RANK 5",
    "QUERY RANK 2",
    "QUERY RANK 1",
    "QUIT",
], "Threat ordering, score ties and top-K truncation.")

case("09_func_stats_aggregate", "functional", [
    "INIT 9 9 80 7",
    "ADD h5 M 1 1 5 6 2",
    "ADD h7 M 3 2 7 4 1",
    "ADD h10 M 5 4 10 2 5",
    "ADD h12 M 7 7 12 1 3",
    "ADD coin T 8 8 0 0 13",
    "STATS",
    "QUERY RANK 4",
    "ATTACK h5",
    "ATTACK h5",
    "STATS",
    "UNDO 2",
    "STATS",
    "QUIT",
], "Integer totals, even-count median and rank aggregation.")

case("10_func_cross_command", "functional", [
    "INIT 4 4 12 4",
    "ADD old M 0 1 9 2 3",
    "MOVE D",
    "ATTACK old",
    "STATS",
    "INIT 7 7 25 5",
    "ADD fresh M 1 0 3 2 6",
    "ADD vault T 0 2 0 0 8",
    "ATTACK fresh",
    "MOVE D",
    "MOVE D",
    "QUERY RANGE 0 0 1 2",
    "STATS",
    "QUIT",
], "Reinitialization, mixed turns and fresh-state reset.")

case("11_edge_empty", "boundary", [
    "",
    "   ",
    "\t",
    "QUIT",
], "Blank and whitespace-only input produces no output.")

case("12_edge_thresholds", "boundary", [
    "INIT 1 1 1 1",
    "ADD tiny M 0 0 1 1 0",
    "ATTACK tiny",
    "QUERY RANGE 0 0 0 0",
    "INIT 50 50 10000 1000",
    "ADD edge M 49 49 2 1 1",
    "MOVE D",
    "MOVE R",
    "QUERY RANGE 49 49 49 49",
    "UNDO",
    "STATS",
    "QUIT",
], "Minimum dimensions and exact upper bounds.")

case("13_edge_zero_neg", "boundary", [
    "INIT 4 4 10 3",
    "ADD plus M +1 +2 5 2 3",
    "ADD negx M -1 1 5 2 3",
    "ADD zerohp M 0 2 0 1 0",
    "ADD zgold T 0 1 0 0 0",
    "ADD zerozero T -0 -0 0 0 1",
    "UNDO 0",
    "UNDO -1",
    "QUERY RANK 0",
    "QUERY ALL",
    "STATS",
    "QUIT",
], "Signed zero, negatives, zero domains and zero counts.")

case("14_edge_single_ties", "boundary", [
    "INIT 2 2 4 2",
    "ADD solo M 0 1 2 2 3",
    "QUERY RANK 1",
    "QUERY RANGE 0 1 0 1",
    "ADD tieA M 1 0 2 2 1",
    "ADD tieB M 1 1 2 2 1",
    "QUERY RANK 3",
    "UNDO",
    "QUERY RANK 3",
    "STATS",
    "QUIT",
], "Single-element aggregates and identical-score tie order.")

case("15_cf_early_exits", "control_flow", [
    "QUERY ALL",
    "STATS",
    "MOVE U",
    "ATTACK ghost",
    "INIT 5 5 20 4",
    "ADD  M",
    "ADD x M 2 2 3 1 0",
    "MOVE X",
    "ATTACK missing",
    "QUERY ID missing",
    "MOVE U",
    "STATS",
    "QUIT",
], "No-init guards, malformed arity and early validation exits.")

case("16_cf_loop_filters", "control_flow", [
    "INIT 6 6 40 5",
    "ADD a M 1 0 4 2 2",
    "ADD b M 2 2 9 3 4",
    "ADD c T 3 3 0 0 6",
    "ADD d T 5 5 0 0 2",
    "ATTACK a",
    "ATTACK a",
    "QUERY MONSTERS",
    "QUERY TREASURES",
    "QUERY RANGE 0 0 2 2",
    "QUERY RANGE 2 2 5 5",
    "ATTACK a",
    "MOVE R",
    "MOVE R",
    "MOVE R",
    "MOVE D",
    "MOVE D",
    "MOVE D",
    "QUERY TREASURES",
    "STATS",
    "UNDO 4",
    "STATS",
    "QUIT",
], "Filtered scans, dead-entity skips and continued recovery.")

case("17_err_syntax_args", "error_handling", [
    "BOGUS",
    "INIT",
    "INIT 3 3 10",
    "INIT 3 3 10 2 extra",
    "INIT x 3 10 2",
    "INIT 3 -4 10 2",
    "INIT 3 3 0 2",
    "INIT 3 3 10 0",
    "INIT 3 3 10 2",
    "ADD a M 0 0 1x 2 0",
    "ADD b M 0 0 1 2",
    "MOVE",
    "MOVE NORTH",
    "UNDO 1 2",
    "QUERY",
    "QUERY BADMODE",
    "QUERY RANGE 0 0 1",
    "QUERY RANK zz",
    "STATS extra",
    "QUIT",
], "Unknown commands, bad types and malformed argument counts.")

case("18_err_domain_recovery", "error_handling", [
    "INIT 5 5 20 6",
    "ADD dup M 1 0 4 2 1",
    "ADD dup T 0 1 0 0 2",
    "ADD badtype X 2 2 1 1 1",
    "ADD far M 9 9 3 1 0",
    "ADD neg M 1 1 -2 1 0",
    "ADD richT T 2 1 1 0 5",
    "ATTACK dup",
    "ATTACK richT",
    "ATTACK absent",
    "UNDO 5",
    "QUERY ID dup",
    "RANK 3",
    "MOVE R",
    "ATTACK dup",
    "STATS",
    "QUIT",
], "Duplicate/domain failures followed by successful recovery.")

stress_scale = [
    "INIT 20 20 5000 120",
]
for i in range(120):
    kind = "M" if i % 3 != 2 else "T"
    x = rng.randrange(20)
    y = rng.randrange(20)
    if kind == "M":
        hp = rng.randrange(1, 301)
        atk = rng.randrange(1, 51)
        gold = rng.randrange(0, 100)
    else:
        hp = 0
        atk = 0
        gold = rng.randrange(1, 50)
    stress_scale.append("ADD s%03d %s %d %d %d %d %d" % (
        i, kind, x, y, hp, atk, gold))
for _ in range(90):
    stress_scale.append("MOVE " + rng.choice("UDLR"))
monster_ids = ["s%03d" % i for i in range(120) if i % 3 != 2]
for _ in range(80):
    stress_scale.append("ATTACK " + rng.choice(monster_ids))
for _ in range(120):
    stress_scale.append(rng.choice([
        "QUERY ALL", "QUERY MONSTERS", "QUERY TREASURES",
        "QUERY RANGE 2 3 17 18", "QUERY RANK 8", "STATS",
        "UNDO 1", "UNDO 2",
    ]))
while len(stress_scale) < 600:
    stress_scale.append("MOVE " + rng.choice("UDLR"))
stress_scale.append("QUIT")
case("19_stress_scale", "stress", stress_scale,
     "Six hundred mixed commands over the full entity capacity.")

churn = ["INIT 12 12 800 40"]
for i in range(100):
    kind = "M" if i % 2 == 0 else "T"
    if kind == "M":
        hp, atk, gold = rng.randrange(5, 80), rng.randrange(2, 20), rng.randrange(1, 20)
    else:
        hp = atk = 0
        gold = rng.randrange(2, 40)
    churn.append("ADD c%03d %s %d %d %d %d %d" % (
        i, kind, rng.randrange(12), rng.randrange(12), hp, atk, gold))
for _ in range(150):
    churn.append("MOVE " + rng.choice("UDLR"))
for _ in range(120):
    churn.append("ATTACK c%03d" % rng.randrange(100))
for _ in range(110):
    churn.append(rng.choice(["UNDO 1", "UNDO 3", "QUERY ALL",
                             "QUERY RANGE 2 2 9 9", "QUERY RANK 10",
                             "STATS"]))
for _ in range(120):
    churn.append(rng.choice(["MOVE " + rng.choice("UDLR"),
                             "QUERY RANK 4", "STATS"]))
churn.append("QUIT")
case("20_stress_adversarial_churn", "stress", churn,
     "Interleaved creation, combat, undo and aggregate scans.")

(BASE / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(manifest["cases"]))
