import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"
RNG = random.Random(2026)
CASES = []


def add_case(cid, tag, description, lines):
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    path = CASES_DIR / (cid + ".in")
    path.write_text(text, encoding="utf-8")
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", "Initialize, register two rooms, list them and inspect totals.", [
    "INIT 100 50 10",
    "ADD alpha 1 20 500",
    "ADD beta 3 40 900",
    "QUERY ALL",
    "STATS",
    "QUIT",
])

add_case("02_smoke_workflow", "smoke", "Build a small dungeon, clear it, rank loot and replay undos.", [
    "INIT 1000 100 20",
    "ADD a 1 10 100",
    "ADD b 5 50 800",
    "DELVE a 10",
    "DELVE b 60",
    "RANK 2",
    "STATS",
    "UNDO",
    "UNDO",
    "STATS",
    "QUIT",
])

add_case("03_func_registry_crud", "functional", "Exercise add, update and remove transitions with ordered output.", [
    "INIT 200 50 5",
    "ADD north 2 30 400",
    "ADD cellar 9 80 750",
    "ADD attic 4 12 90",
    "QUERY ALL",
    "UPDATE attic 18 250",
    "UPDATE cellar 60 900",
    "QUERY ALL",
    "REMOVE north",
    "QUERY ALL",
    "QUERY PREFIX at",
    "STATS",
    "QUIT",
])

add_case("04_func_delve_win", "functional", "A powerful party clears rooms and collects depth bonuses.", [
    "INIT 50 400 8",
    "ADD deep 30 200 5000",
    "ADD easy 1 5 0",
    "DELVE easy 5",
    "DELVE deep 250",
    "QUERY STATUS cleared",
    "STATS",
    "RANK 5",
    "QUIT",
])

add_case("05_func_delve_fail", "functional", "Failed delves seal rooms, cost hp and cannot be retried.", [
    "INIT 20 300 8",
    "ADD trap 12 90 700",
    "ADD safe 2 10 100",
    "DELVE trap 40",
    "DELVE trap 1000",
    "DELVE safe 10",
    "QUERY STATUS failed",
    "QUERY STATUS cleared",
    "STATS",
    "QUIT",
])

add_case("06_func_query_views", "functional", "Filter by status, inclusive depth range and identifier prefix.", [
    "INIT 0 100 12",
    "ADD aa_one 1 5 15",
    "ADD aa_two 10 10 20",
    "ADD aa_three 100 20 30",
    "ADD bb_one 10 30 40",
    "ADD cc_one 55 40 50",
    "DELVE aa_one 5",
    "DELVE aa_two 50",
    "DELVE bb_one 25",
    "QUERY STATUS all",
    "QUERY STATUS unexplored",
    "QUERY STATUS cleared",
    "QUERY DEPTH 10 55",
    "QUERY DEPTH 1 1",
    "QUERY PREFIX aa_",
    "QUERY PREFIX zz",
    "QUIT",
])

add_case("07_func_undo_replay", "functional", "Undo each mutation kind in reverse order and verify restored state.", [
    "INIT 300 90 6",
    "ADD a 2 20 200",
    "UPDATE a 35 600",
    "DELVE a 35",
    "REMOVE a",
    "QUERY ALL",
    "UNDO",
    "UNDO",
    "QUERY ALL",
    "STATS",
    "UNDO",
    "UNDO",
    "QUERY ALL",
    "STATS",
    "UNDO",
    "QUIT",
])

add_case("08_func_rank_tiebreak", "functional", "Ranking uses efficiency, reward, threat and identifier tie breaks.", [
    "INIT 0 500 10",
    "ADD aa 2 10 1000",
    "ADD bb 2 10 1000",
    "ADD cc 4 20 2000",
    "ADD dd 8 40 4000",
    "ADD ee 3 10 999",
    "DELVE aa 10",
    "DELVE bb 10",
    "DELVE cc 20",
    "DELVE dd 40",
    "DELVE ee 10",
    "RANK 3",
    "RANK 10",
    "QUIT",
])

add_case("09_func_stats_aggregate", "functional", "Aggregate cleared loot, integer averages and best depth.", [
    "INIT 10 500 6",
    "ADD one 1 10 100",
    "ADD two 2 20 250",
    "ADD three 3 30 0",
    "ADD four 4 40 700",
    "DELVE one 10",
    "DELVE two 5",
    "DELVE three 30",
    "DELVE four 40",
    "STATS",
    "QUIT",
])

add_case("10_func_capacity_slots", "functional", "A full registry rejects adds until removal and undo restore slots.", [
    "INIT 0 100 3",
    "ADD a 1 1 1",
    "ADD b 2 2 2",
    "ADD c 3 3 3",
    "ADD d 4 4 4",
    "REMOVE b",
    "ADD d 4 4 4",
    "QUERY ALL",
    "UNDO",
    "ADD d 5 50 500",
    "QUERY ALL",
    "STATS",
    "QUIT",
])

add_case("11_edge_empty", "boundary", "Blank and whitespace-only input followed by quit produces no output.", [
    "",
    "   ",
    "\t\t",
    "QUIT",
])

add_case("12_edge_thresholds", "boundary", "Exact depth, threat, reward, power and inclusive range boundaries.", [
    "INIT 0 500 2",
    "ADD low 1 1 0",
    "ADD high 100 1000 100000",
    "QUERY DEPTH 1 100",
    "DELVE low 1",
    "DELVE high 1000",
    "STATS",
    "QUERY DEPTH 100 100",
    "RANK 1",
    "QUIT",
])

add_case("13_edge_zero_neg_extremes", "boundary", "Signed invalid values, zero reward, lethal damage and undo revival.", [
    "INIT -1 10 2",
    "INIT 0 1 2",
    "ADD z 0 10 0",
    "ADD z 1 10 0",
    "DELVE z -1",
    "DELVE z 0",
    "STATS",
    "ADD later 1 1 1",
    "UNDO",
    "ADD later 1 1 1",
    "QUERY ALL",
    "STATS",
    "QUIT",
])

add_case("14_edge_single_and_ties", "boundary", "Single-room reports and exact multi-key ranking ties.", [
    "INIT 0 100 4",
    "ADD only 50 10 500",
    "DELVE only 10",
    "RANK 1",
    "RANK 9",
    "STATS",
    "ADD aa 1 10 100",
    "ADD ab 1 10 100",
    "DELVE aa 10",
    "DELVE ab 10",
    "RANK 3",
    "QUIT",
])

add_case("15_cf_early_exits", "control_flow", "Guard clauses, early errors, valid recovery and immediate quit.", [
    "STATS",
    "QUERY ALL",
    "ADD a 1 1 1",
    "NOPE",
    "INIT 5 20 4",
    "ADD a 1 1 1",
    "DELVE a 1",
    "STATS",
    "QUIT",
    "ADD ignored 2 2 2",
    "STATS",
])

add_case("16_cf_loop_continue_break", "control_flow", "Predicate scans skip nonmatches while rank truncates at top-k.", [
    "INIT 0 200 10",
    "ADD a0 1 10 10",
    "ADD a1 2 20 20",
    "ADD a2 3 30 30",
    "ADD b0 4 40 40",
    "ADD b1 5 50 50",
    "ADD b2 6 60 60",
    "QUERY STATUS unexplored",
    "QUERY PREFIX a",
    "DELVE a0 10",
    "DELVE a1 10",
    "DELVE a2 30",
    "DELVE b0 40",
    "DELVE b1 50",
    "DELVE b2 5",
    "RANK 2",
    "RANK 4",
    "QUERY STATUS cleared",
    "UNDO",
    "UNDO",
    "UNDO",
    "STATS",
    "QUIT",
])

add_case("17_err_syntax_args", "error_handling", "Unknown commands, arity, integer and identifier syntax errors recover.", [
    "INIT 10 20 4",
    "HELLO",
    "ADD",
    "ADD bad-id 1 2 3",
    "ADD ok 1 two 3",
    "ADD ok 1 2 3 extra",
    "UPDATE ok 2",
    "DELVE ok",
    "RANK x",
    "QUERY STATUS",
    "QUERY DEPTH 1 x",
    "QUERY PREFIX !",
    "ADD ok 1 2 3",
    "DELVE ok 2",
    "STATS",
    "QUIT",
])

add_case("18_err_domain_recovery", "error_handling", "Domain, duplicate, missing, sealed, full and dead errors then recovery.", [
    "INIT 0 2 2",
    "ADD a 0 1 1",
    "ADD a 1 1 1",
    "UPDATE missing 5 5",
    "ADD b 1 10 10",
    "ADD c 1 10 10",
    "DELVE b 1",
    "DELVE b 50",
    "UPDATE b 2 2",
    "ADD d 1 1 1",
    "REMOVE c",
    "ADD d 1 1 1",
    "DELVE a 9",
    "STATS",
    "ADD dead 1 1 1",
    "UNDO",
    "ADD alive 1 1 1",
    "STATS",
    "QUIT",
])

scale = ["INIT 100000000 1000000000 220"]
rooms = []
for i in range(180):
    rid = "r%03d" % i
    rooms.append(rid)
    scale.append("ADD %s %d %d %d" % (rid, RNG.randint(1, 100), RNG.randint(1, 1000), RNG.randint(0, 100000)))
for _ in range(120):
    rid = RNG.choice(rooms)
    scale.append("UPDATE %s %d %d" % (rid, RNG.randint(1, 1000), RNG.randint(0, 100000)))
for _ in range(180):
    pick = RNG.randrange(4)
    if pick == 0:
        scale.append("QUERY DEPTH %d %d" % (RNG.randint(1, 50), RNG.randint(51, 100)))
    elif pick == 1:
        scale.append("QUERY STATUS %s" % RNG.choice(["all", "unexplored", "cleared", "failed"]))
    elif pick == 2:
        scale.append("RANK %d" % RNG.randint(1, 40))
    else:
        scale.append("STATS")
for _ in range(100):
    rid = RNG.choice(rooms)
    scale.append("DELVE %s %d" % (rid, RNG.randint(1, 1200)))
for _ in range(80):
    if RNG.randrange(2) == 0:
        scale.append("UNDO")
    else:
        scale.append("QUERY PREFIX r0")
scale.append("STATS")
scale.append("QUIT")
add_case("19_stress_scale", "stress", "Six hundred plus deterministic commands across the complete registry.", scale)

churn = ["INIT 500000 1000000 80"]
pool = []
counter = 0
for _ in range(600):
    kind = RNG.randrange(10)
    if kind == 0 or len(pool) == 0:
        rid = "c%04d" % counter
        counter += 1
        pool.append(rid)
        churn.append("ADD %s %d %d %d" % (rid, RNG.randint(1, 100), RNG.randint(1, 1000), RNG.randint(0, 50000)))
    elif kind == 1:
        rid = RNG.choice(pool)
        churn.append("UPDATE %s %d %d" % (rid, RNG.randint(1, 1000), RNG.randint(0, 50000)))
    elif kind == 2:
        rid = RNG.choice(pool)
        pool.remove(rid)
        churn.append("REMOVE %s" % rid)
    elif kind == 3:
        churn.append("DELVE %s %d" % (RNG.choice(pool), RNG.randint(1, 900)))
    elif kind == 4:
        churn.append("UNDO")
    elif kind == 5:
        churn.append("RANK %d" % RNG.randint(1, 20))
    elif kind == 6:
        churn.append("STATS")
    elif kind == 7:
        churn.append("QUERY STATUS %s" % RNG.choice(["unexplored", "cleared", "failed"]))
    elif kind == 8:
        churn.append("QUERY PREFIX c0")
    else:
        churn.append("QUERY DEPTH %d %d" % (RNG.randint(1, 60), RNG.randint(61, 100)))
churn.append("QUIT")
add_case("20_stress_adversarial_churn", "stress", "Interleaved add, update, remove, delve, undo and reporting churn.", churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p156_fantasy_dungeon_delve",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(CASES), "cases")
