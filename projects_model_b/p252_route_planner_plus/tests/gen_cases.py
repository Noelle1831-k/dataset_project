"""Deterministically generate the 21-case Model-B conformance corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
records = []


def add(cid, tag, description, lines):
    """Write one input file and register its manifest entry."""
    text = "\n".join(lines) + "\n"
    (CASES / (cid + ".in")).write_text(text, encoding="utf-8")
    records.append({"id": cid, "tag": tag, "in_file": "cases/" + cid + ".in",
                    "out_file": "cases/" + cid + ".out", "expected_exit_code": 0,
                    "timeout_ms": 2000, "description": description})


def reg(rid, mode, distance, traffic, cost):
    """Build one canonical registration command."""
    return "REGISTER %s mode=%s distance=%d traffic=%d cost=%d" % (rid, mode, distance, traffic, cost)


add("01_smoke_basic", "smoke", "Empty report, one route, inspection, plan and report.",
    ["REPORT", reg("r1", "WALK", 500, 0, 0), "INSPECT r1",
     "PLAN budget=0 limit=3", "REPORT", "EXIT"])
add("02_smoke_workflow", "smoke", "Three modes, update, remove, rollback and reads.",
    [reg("bus1", "BUS", 4200, 30, 275), reg("car1", "CAR", 9000, 60, 900),
     reg("walk1", "WALK", 800, 0, 0), "UPDATE bus1 traffic=0 cost=175",
     "REMOVE walk1", "PLAN budget=1000 limit=5", "ROLLBACK 2", "REPORT",
     "INSPECT walk1", "INSPECT bus1", "EXIT"])

add("03_func_modes", "functional", "Registration and inspection across every mode.",
    [reg("w", "WALK", 1000, 10, 0), reg("b", "BUS", 1000, 10, 250),
     reg("c", "CAR", 1000, 10, 700), "INSPECT w", "INSPECT b", "INSPECT c",
     "REPORT", "PLAN budget=800 mode=BUS", "EXIT"])
add("04_func_update", "functional", "Partial updates preserve omitted fields.",
    [reg("u", "WALK", 1200, 20, 150), "UPDATE u mode=BUS", "INSPECT u",
     "UPDATE u distance=4800 traffic=0", "INSPECT u", "UPDATE u cost=99",
     "INSPECT u", "UPDATE u mode=CAR distance=100 traffic=100 cost=1000",
     "INSPECT u", "REPORT", "EXIT"])
add("05_func_remove", "functional", "Removal, missing-id recovery and plan shrinkage.",
    [reg("x", "BUS", 3000, 5, 300), reg("y", "CAR", 3000, 5, 500),
     "REMOVE x", "INSPECT x", "PLAN budget=700", "REMOVE y", "PLAN budget=700",
     "REMOVE y", "REPORT", "EXIT"])
add("06_func_plan_filters", "functional", "Budget, mode, distance and traffic predicates together.",
    [reg("a", "WALK", 2000, 0, 0), reg("b", "BUS", 2000, 30, 200),
     reg("c", "CAR", 12000, 80, 400), reg("d", "BUS", 9000, 10, 700),
     "PLAN budget=500", "PLAN budget=500 mode=BUS maxdistance=5000 maxtraffic=50",
     "PLAN budget=500 mode=CAR maxdistance=20000 maxtraffic=100 limit=1",
     "PLAN budget=100 limit=20", "PLAN budget=100 mode=WALK limit=1", "EXIT"])
add("07_func_rollback_chain", "functional", "Long rollback chain reverses mixed mutations.",
    [reg("j1", "WALK", 700, 0, 10), reg("j2", "BUS", 800, 20, 100),
     "UPDATE j1 mode=CAR distance=900", "REMOVE j2", "UPDATE j1 cost=50",
     "ROLLBACK 1", "INSPECT j1", "ROLLBACK 2", "INSPECT j1", "INSPECT j2",
     "ROLLBACK 1", "REPORT", "EXIT"])
add("08_func_report", "functional", "Statistical rollups with all modes present.",
    [reg("m1", "WALK", 600, 0, 0), reg("m2", "BUS", 5000, 50, 300),
     reg("m3", "CAR", 15000, 100, 900), reg("m4", "BUS", 2500, 0, 150),
     "REPORT", "REMOVE m3", "REPORT", "UPDATE m1 cost=400", "REPORT", "EXIT"])
add("09_func_ties", "functional", "Equal scores resolve by ascending route id.",
    [reg("t3", "BUS", 1000, 0, 200), reg("t1", "BUS", 1000, 0, 200),
     reg("t2", "BUS", 1000, 0, 200), reg("t0", "WALK", 100, 0, 0),
     "PLAN budget=1000 limit=5", "PLAN budget=1000 limit=2", "REPORT", "EXIT"])
add("10_func_cross_state", "functional", "Interleaved mutations and reads retain consistent state.",
    [reg("z1", "CAR", 1000, 10, 400), "PLAN budget=450",
     "UPDATE z1 distance=8000", "ROLLBACK 1", "REMOVE z1", "REPORT",
     "ROLLBACK 1", "INSPECT z1", "REGISTER z1 mode=WALK distance=100 traffic=0 cost=5",
     "INSPECT z1", "PLAN budget=5", "REPORT", "EXIT"])

add("11_edge_empty", "boundary", "Blank lines, empty registry and zero rollback.",
    ["", "   ", "REPORT", "PLAN budget=0", "ROLLBACK 0", "REPORT", "", "EXIT"])
add("12_edge_thresholds", "boundary", "Inclusive predicate boundaries at 0, 1, 99 and 100.",
    [reg("e0", "BUS", 1000, 0, 100), reg("e1", "BUS", 1001, 1, 101),
     reg("e99", "CAR", 5000, 99, 500), reg("e100", "WALK", 10000, 100, 1000),
     "PLAN budget=100", "PLAN budget=100 maxdistance=1000",
     "PLAN budget=1000 maxtraffic=100 limit=20",
     "PLAN budget=99", "PLAN budget=101 maxtraffic=1", "REPORT", "EXIT"])
add("13_edge_zero_neg_extremes", "boundary", "Minimum and maximum legal values with negative rejection.",
    [reg("min", "WALK", 1, 0, 0), reg("max", "CAR", 10000000, 100, 1000000000),
     "INSPECT min", "INSPECT max", "UPDATE max traffic=-1",
     "UPDATE max distance=0", "UPDATE min cost=-9", "INSPECT min",
     "PLAN budget=1000000000 limit=1", "REPORT", "EXIT"])
add("14_edge_single_and_ties", "boundary", "Single-route plans and exact score ties.",
    [reg("only", "CAR", 500, 0, 75), "INSPECT only",
     "PLAN budget=75", "PLAN budget=74", "PLAN budget=75 limit=20",
     "REGISTER twin mode=CAR distance=500 traffic=0 cost=75",
     "PLAN budget=75 limit=1", "REPORT", "EXIT"])

add("15_cf_early_exits", "control_flow", "EXIT halts immediately; later lines are ignored.",
    [reg("early", "WALK", 300, 0, 0), "PLAN budget=0", "EXIT",
     "REGISTER late mode=CAR distance=9 traffic=9 cost=9", "REPORT", "BOGUS"])
add("16_cf_loop_quit", "control_flow", "Blank/error lines continue the loop; QUIT terminates it.",
    ["", "INSPECT ghost", "", "PLAN budget=1", "ROLLBACK 2",
     reg("q1", "BUS", 2000, 0, 20), "REPORT", "QUIT", "REPORT", "INSPECT q1"])
add("17_cf_state_switches", "control_flow", "Alternating guard paths recover after each bad command.",
    [reg("s1", "WALK", 100, 0, 0), "UPDATE s1 cost=-1", "INSPECT s1",
     "REMOVE s1", "INSPECT s1", "ROLLBACK 1", "INSPECT s1",
     "UPDATE s1 mode=PLANE", "UPDATE s1 distance=2", "REPORT",
     "REMOVE s1", "ROLLBACK 0", "INSPECT s1", "EXIT"])

add("18_err_syntax_args", "error_handling", "Malformed arity, assignments, fields and commands.",
    ["REGISTER", "REGISTER a mode=BUS distance=1 traffic=0",
     "REGISTER a mode=BUS distance=1 traffic=0 cost=0 junk",
     "REGISTER a mode=BUS distance=1 traffic=0 cost=0 cost=2",
     "UPDATE a", "REMOVE", "INSPECT", "PLAN budget", "PLAN", "ROLLBACK -1",
     "NOPE x=1", "REPORT extra", "EXIT"])
add("19_err_domain_recovery", "error_handling", "Domain errors followed by valid reads and recovery.",
    [reg("g1", "BUS", 1000, 10, 100), reg("g1", "CAR", 1, 0, 0),
     "UPDATE absent cost=3", "REMOVE absent", "UPDATE g1 traffic=101",
     "UPDATE g1 mode=BOAT", "UPDATE g1 distance=0", "INSPECT g1",
     "REGISTER g2 mode=WALK distance=100 traffic=0 cost=0",
     "PLAN budget=100", "ROLLBACK 9", "ROLLBACK 0", "REPORT", "EXIT"])

scale = ["REPORT"]
for i in range(300):
    mode = RNG.choice(["WALK", "BUS", "CAR"])
    scale.append(reg("s%03d" % i, mode, RNG.randint(1, 20000), RNG.randint(0, 100), RNG.randint(0, 5000)))
for i in range(150):
    scale.append("UPDATE s%03d cost=%d" % (RNG.randrange(300), RNG.randint(0, 5000)))
for _ in range(100):
    scale.append("PLAN budget=%d limit=%d" % (RNG.randint(0, 5000), RNG.randint(1, 20)))
for _ in range(40):
    scale.append("ROLLBACK %d" % RNG.randint(0, 3))
scale.extend(["REPORT", "EXIT"])
add("20_stress_scale", "stress", "600 deterministic commands over 300 registered routes.", scale)

churn = []
for cycle in range(30):
    rid = "c%02d" % cycle
    churn.append(reg(rid, RNG.choice(["WALK", "BUS", "CAR"]), RNG.randint(1, 8000),
                     RNG.randint(0, 100), RNG.randint(0, 1000)))
    churn.append("INSPECT " + rid)
    churn.append("UPDATE %s distance=%d" % (rid, RNG.randint(1, 8000)))
    churn.append("PLAN budget=%d limit=%d" % (RNG.randint(0, 1200), RNG.randint(1, 5)))
    churn.append("REMOVE " + rid)
    churn.append("ROLLBACK %d" % RNG.randint(0, 2))
    churn.append("REPORT")
churn.append("EXIT")
add("21_stress_churn", "stress", "Adversarial create/update/remove/rollback/query churn.", churn)

manifest = {"schema_version": "2.0", "task_id": "p252_route_planner_plus",
            "default_timeout_ms": 2000, "float_tol": None, "cases": records}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(records), "cases")
