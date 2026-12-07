"""Deterministic 20-case corpus generator for Travel Navigator."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
CASES.mkdir(exist_ok=True)
for stale in CASES.glob("*.out"):
    stale.unlink()

MANIFEST = []
MODES = ("WALK", "BUS", "METRO", "TAXI", "BIKE")


def add_case(case_id, tag, description, lines, timeout=2000):
    """Write one input file and append its manifest record."""
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    })


def route(rid, src, dst, mode, minutes, km, cost, safety):
    return (f"ADD id={rid} from={src} to={dst} mode={mode} minutes={minutes} "
            f"km={km} cost={cost} safety={safety}")


add_case(
    "01_smoke_basic", "smoke", "Add two legs, plan a route, filter, and roll back.",
    [
        route("r1", "Airport", "Hotel", "TAXI", 18, 9, 1200, 88),
        route("r2", "Hotel", "Museum", "WALK", 12, 1, 0, 95),
        "PLAN from=Airport to=Museum",
        "FILTER sort=minutes limit=1",
        "ROLLBACK version=1",
        "FILTER sort=id",
        "EXIT",
    ],
)
add_case(
    "02_smoke_workflow", "smoke", "Update and remove legs, query, then restore history.",
    [
        route("m1", "Market", "Harbor", "BUS", 30, 14, 400, 72),
        route("m2", "Harbor", "Lighthouse", "METRO", 11, 6, 180, 91),
        "UPDATE id=m2 minutes=9 cost=150",
        "REMOVE id=m1",
        "PLAN from=Harbor to=Lighthouse",
        "FILTER min_safety=80 sort=cost",
        "ROLLBACK version=2",
        "FILTER sort=id",
        "EXIT",
    ],
)

add_case(
    "03_func_lifecycle", "functional", "Full add/update/filter/remove/rollback lifecycle.",
    [
        route("alpha", "A", "B", "BUS", 25, 12, 300, 70),
        route("beta", "B", "C", "METRO", 15, 8, 250, 90),
        route("gamma", "A", "C", "TAXI", 40, 20, 900, 55),
        "UPDATE id=alpha minutes=20 km=10 cost=280 safety=75 mode=BIKE",
        "FILTER sort=minutes",
        "REMOVE id=beta",
        "FILTER sort=id",
        "PLAN from=A to=C",
        "ROLLBACK version=3",
        "FILTER sort=minutes",
        "EXIT",
    ],
)
add_case(
    "04_func_plan_ties", "functional", "Shortest-path hop and route-id tie-breaks.",
    [
        route("rd", "A", "D", "BUS", 20, 5, 100, 80),
        route("r2", "A", "B", "WALK", 10, 1, 0, 90),
        route("r3", "B", "D", "WALK", 10, 1, 0, 90),
        route("r1", "A", "C", "WALK", 10, 2, 0, 90),
        route("r4", "C", "D", "WALK", 10, 2, 0, 90),
        "PLAN from=A to=D",
        "PLAN from=A to=D mode=WALK",
        "PLAN from=A to=E",
        "EXIT",
    ],
)
add_case(
    "05_func_plan_modes", "functional", "Mode-restricted multi-hop planning.",
    [
        route("m1", "A", "B", "METRO", 8, 4, 120, 88),
        route("m2", "B", "D", "BUS", 7, 3, 90, 74),
        route("w1", "A", "C", "WALK", 20, 2, 0, 96),
        route("w2", "C", "D", "WALK", 15, 2, 0, 96),
        route("t1", "A", "D", "TAXI", 50, 22, 1600, 60),
        "PLAN from=A to=D",
        "PLAN from=A to=D mode=WALK",
        "PLAN from=A to=D mode=BIKE",
        "FILTER mode=BUS",
        "EXIT",
    ],
)
add_case(
    "06_func_filter_predicates", "functional", "Mode, range, and safety predicate combinations.",
    [
        route("f1", "A", "B", "METRO", 9, 4, 100, 90),
        route("f2", "B", "C", "BUS", 22, 11, 260, 65),
        route("f3", "A", "C", "TAXI", 18, 13, 700, 82),
        route("f4", "C", "D", "WALK", 35, 3, 0, 98),
        route("f5", "A", "D", "BUS", 28, 16, 300, 76),
        "FILTER mode=METRO",
        "FILTER max_minutes=18",
        "FILTER min_safety=80",
        "FILTER mode=BUS min_safety=70 max_minutes=30 sort=cost",
        "EXIT",
    ],
)
add_case(
    "07_func_filter_sort_limit", "functional", "Every sort key plus top-K limiting and ties.",
    [
        route("s1", "A", "B", "BUS", 20, 9, 400, 70),
        route("s2", "C", "D", "WALK", 20, 9, 0, 95),
        route("s3", "A", "C", "METRO", 12, 14, 250, 85),
        route("s4", "B", "D", "TAXI", 12, 14, 800, 85),
        route("s5", "A", "D", "BIKE", 45, 7, 0, 60),
        "FILTER sort=minutes limit=2",
        "FILTER sort=km limit=3",
        "FILTER sort=cost limit=2",
        "FILTER sort=safety limit=2",
        "FILTER sort=mode limit=3",
        "FILTER sort=id limit=2",
        "EXIT",
    ],
)
add_case(
    "08_func_rollback_chain", "functional", "Rollback zero, branch history, and replay snapshots.",
    [
        route("a", "A", "B", "BUS", 10, 4, 100, 80),
        route("b", "B", "C", "METRO", 8, 3, 90, 88),
        "UPDATE id=a minutes=12",
        "REMOVE id=b",
        route("c", "C", "D", "WALK", 9, 1, 0, 97),
        "ROLLBACK version=0",
        "FILTER sort=id",
        "ROLLBACK version=3",
        "FILTER sort=id",
        route("d", "D", "E", "BIKE", 14, 3, 0, 92),
        "ROLLBACK version=4",
        "FILTER sort=minutes",
        "EXIT",
    ],
)
add_case(
    "09_func_rollback_replay", "functional", "Replay add/update/remove cycles for the same ID.",
    [
        route("r1", "A", "B", "BUS", 10, 5, 100, 80),
        "UPDATE id=r1 minutes=13",
        "REMOVE id=r1",
        route("r1", "A", "C", "METRO", 7, 3, 120, 90),
        "UPDATE id=r1 safety=95",
        "REMOVE id=r1",
        "ROLLBACK version=2",
        "FILTER sort=id",
        "ROLLBACK version=4",
        "FILTER sort=id",
        "ROLLBACK version=5",
        "UPDATE id=r1 cost=99",
        "EXIT",
    ],
)
add_case(
    "10_func_cross_state", "functional", "Cross-command state after update, removal, and rollback.",
    [
        route("x1", "A", "B", "WALK", 6, 1, 0, 90),
        route("x2", "B", "C", "BUS", 6, 4, 80, 70),
        route("x3", "A", "C", "TAXI", 18, 9, 500, 60),
        "UPDATE id=x3 minutes=13 safety=85",
        "PLAN from=A to=C",
        "REMOVE id=x1",
        "PLAN from=A to=C",
        "ROLLBACK version=3",
        "UPDATE id=x2 km=5",
        "PLAN from=A to=C",
        "FILTER sort=cost limit=2",
        "EXIT",
    ],
)

add_case(
    "11_edge_empty", "boundary", "Whitespace-only input reaches EOF with empty output.",
    ["   ", "\t", ""],
)
add_case(
    "12_edge_thresholds", "boundary", "Exact upper and lower bounds for fields and filters.",
    [
        route("min", "A", "B", "WALK", 1, 1, 0, 0),
        route("max", "A", "C", "BUS", 1440, 10000, 100000, 100),
        route("over", "A", "D", "TAXI", 1441, 1, 0, 50),
        route("badkm", "A", "E", "TAXI", 10, 10001, 0, 50),
        route("badSafety", "A", "F", "TAXI", 10, 1, 0, 101),
        "FILTER max_minutes=1 min_safety=0",
        "FILTER max_minutes=1440 min_safety=100",
        "FILTER limit=100 sort=id",
        "PLAN from=A to=C",
        "EXIT",
    ],
)
add_case(
    "13_edge_zero_neg_extremes", "boundary", "Zero costs, leading zeros, signed tokens, and huge values.",
    [
        route("z", "A", "B", "BUS", "0007", "0001", 0, 0),
        route("neg", "A", "B", "BUS", -1, 1, 0, 50),
        route("plus", "A", "B", "BUS", 5, 1, 0, 50),
        route("huge", "A", "B", "BUS", 999999999999999999999, 1, 0, 50),
        "FILTER sort=cost limit=1",
        "FILTER max_minutes=0",
        "ROLLBACK version=999999999",
        "ROLLBACK version=0",
        "EXIT",
    ],
)
add_case(
    "14_edge_single_and_ties", "boundary", "Single route, equal sort keys, self-plan, and current rollback.",
    [
        route("only", "A", "B", "BIKE", 11, 4, 0, 77),
        "UPDATE id=only minutes=11 cost=0",
        "FILTER sort=minutes",
        "FILTER sort=mode",
        "PLAN from=A to=A",
        "PLAN from=A to=Z",
        "ROLLBACK version=2",
        "FILTER sort=id",
        "EXIT",
    ],
)

add_case(
    "15_cf_early_exits", "control_flow", "Invalid then valid EXIT and commands after termination.",
    [
        route("e1", "A", "B", "WALK", 5, 1, 0, 90),
        "EXIT extra",
        "UPDATE id=e1 minutes=8",
        "PLAN from=A to=B",
        "EXIT",
        "ADD id=ignored from=A to=C mode=BUS minutes=9 km=2 cost=0 safety=50",
        "EXIT",
    ],
)
add_case(
    "16_cf_loop_continue", "control_flow", "Blank lines, unknown commands, recovery, and continue.",
    [
        "", route("c1", "A", "B", "BUS", 9, 4, 90, 80),
        "   ", "NOPE", "ADD id=c1 from=A", "FILTER sort=minutes",
        route("c2", "B", "C", "WALK", 7, 1, 0, 95),
        "UPDATE id=c1 minutes=0", "UPDATE id=c1 minutes=10",
        "", "PLAN from=A to=C", "FILTER limit=2 sort=safety", "EXIT",
    ],
)

add_case(
    "17_err_syntax_args", "error_handling", "Syntax, duplicate keys, missing fields, unknown sort, then recovery.",
    [
        "BOGUS",
        "ADD id=r1 from=A",
        "ADD id=r1 from=A to=B mode=BUS minutes=10 km=1 cost=0 safety=80 extra=1",
        "ADD id=r1 id=r2 from=A to=B mode=BUS minutes=10 km=1 cost=0 safety=80",
        "ADD id=r1 from=A to=B mode=BUS minutes=abc km=1 cost=0 safety=80",
        route("r1", "A", "B", "BUS", 10, 1, 0, 80),
        "FILTER sort=wat",
        "FILTER limit=0",
        "FILTER max_minutes=-1",
        "PLAN from=A to=A",
        "PLAN from=A to=Z",
        "FILTER sort=id",
        "EXIT",
    ],
)
add_case(
    "18_err_domain_recovery", "error_handling", "Duplicates, missing IDs, bad modes, versions, then valid recovery.",
    [
        route("r1", "A", "B", "BUS", 10, 2, 100, 80),
        route("r1", "A", "C", "WALK", 20, 2, 0, 90),
        "FILTER mode=FLY",
        "UPDATE id=missing minutes=4",
        "UPDATE id=r1 bogus=1",
        "REMOVE id=missing",
        "ROLLBACK version=2",
        "FILTER sort=id",
        "PLAN from=A to=B",
        route("r2", "B", "C", "METRO", 6, 2, 80, 88),
        "ROLLBACK version=1",
        route("r3", "C", "D", "BIKE", 12, 3, 0, 92),
        "FILTER sort=id",
        "EXIT",
    ],
)

rng = random.Random(7777)
places = [f"P{i:02d}" for i in range(16)]
stress = []
pool = []
seq = 0


def random_route(rid):
    src = rng.choice(places)
    dst = rng.choice(places)
    while dst == src:
        dst = rng.choice(places)
    return route(rid, src, dst, rng.choice(MODES), rng.randint(1, 90),
                 rng.randint(1, 40), rng.randint(0, 1500),
                 rng.randint(40, 100))


for _ in range(120):
    seq += 1
    rid = f"r{seq:03d}"
    pool.append(rid)
    stress.append(random_route(rid))
for _ in range(480):
    choice = rng.randint(1, 100)
    if choice <= 42:
        seq += 1
        rid = f"r{seq:03d}"
        pool.append(rid)
        stress.append(random_route(rid))
    elif choice <= 62 and pool:
        target = rng.choice(pool)
        field = rng.choice(("minutes", "km", "cost", "safety", "mode"))
        if field == "mode":
            value = rng.choice(MODES)
        elif field == "minutes":
            value = rng.randint(1, 90)
        elif field == "km":
            value = rng.randint(1, 40)
        elif field == "cost":
            value = rng.randint(0, 1500)
        else:
            value = rng.randint(40, 100)
        stress.append(f"UPDATE id={target} {field}={value}")
    elif choice <= 72 and pool:
        stress.append(f"REMOVE id={rng.choice(pool)}")
    elif choice <= 84:
        mode = rng.choice(MODES)
        stress.append(
            f"FILTER mode={mode} max_minutes={rng.randint(5, 90)} "
            f"min_safety={rng.randint(40, 95)} sort={rng.choice(('minutes','cost','id'))} limit=6"
        )
    elif choice <= 94:
        tail = f" mode={rng.choice(MODES)}" if rng.randint(1, 10) <= 3 else ""
        stress.append(f"PLAN from={rng.choice(places)} to={rng.choice(places)}{tail}")
    else:
        stress.append(f"ROLLBACK version={rng.randint(0, min(seq, 140))}")
stress.append("EXIT")
add_case(
    "19_stress_scale", "stress", "600 deterministic commands over 120+ generated routes.",
    stress, 4000,
)

churn = []
pool = []
seq = 0
for index in range(24):
    seq += 1
    rid = f"c{seq:04d}"
    pool.append(rid)
    churn.append(random_route(rid))
for cycle in range(45):
    seq += 1
    rid = f"c{seq:04d}"
    src, dst = rng.choice(places), rng.choice(places)
    while dst == src:
        dst = rng.choice(places)
    churn.append(route(rid, src, dst, rng.choice(MODES), rng.randint(1, 60),
                       rng.randint(1, 20), rng.randint(0, 900), rng.randint(40, 100)))
    churn.append(f"UPDATE id={rid} safety={rng.randint(50, 100)} minutes={rng.randint(1, 60)}")
    churn.append(f"FILTER sort={rng.choice(('minutes','cost','safety'))} limit=4")
    churn.append(f"PLAN from={rng.choice(places)} to={rng.choice(places)}")
    churn.append(f"REMOVE id={rid}")
    churn.append(f"ROLLBACK version={rng.randint(0, min(seq, 120))}")
    seq += 1
    rid2 = f"c{seq:04d}"
    src2, dst2 = rng.choice(places), rng.choice(places)
    while dst2 == src2:
        dst2 = rng.choice(places)
    churn.append(route(rid2, src2, dst2, rng.choice(MODES), rng.randint(1, 60),
                       rng.randint(1, 20), rng.randint(0, 900), rng.randint(40, 100)))
    churn.append(f"UPDATE id={rid2} cost={rng.randint(0, 900)}")
    churn.append(f"FILTER sort=cost limit=3")
    churn.append(f"ROLLBACK version={rng.randint(0, min(seq, 120))}")
    churn.append(f"PLAN from={rng.choice(places)} to={rng.choice(places)}")
    churn.append("EXIT" if cycle == 44 else "FILTER sort=id limit=1")
churn.append("EXIT")
add_case(
    "20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback query cycles.",
    churn, 4000,
)

manifest = {
    "schema_version": "2.0",
    "task_id": "p481_travel_navigator",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                     encoding="utf-8")
print(f"generated {len(MANIFEST)} cases in {CASES}")
