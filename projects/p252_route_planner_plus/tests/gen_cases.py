"""Generate deterministic semantic-preservation cases for Route Planner Plus."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
CASES.mkdir(parents=True, exist_ok=True)


def route(rid, mode, start, end, dist, minutes, cost, traffic):
    return "ADDROUTE %s %s %s %s %d %d %d %d" % (
        rid, mode, start, end, dist, minutes, cost, traffic)


def emit(case_id, tag, lines, description):
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text)
    cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


cases = []
emit("01_smoke_basic", "smoke", [
    route("R1", "WALK", "A", "B", 1200, 20, 0, 10),
    route("R2", "BUS", "A", "B", 1200, 12, 250, 40),
    "LIST * 1000000000",
    "RANK * 3",
    "STATS *",
    "QUIT",
], "basic add, list, rank, stats")

emit("02_smoke_workflow", "smoke", [
    route("R1", "CAR", "Home", "Office", 5400, 18, 420, 30),
    route("R2", "BIKE", "Home", "Office", 5400, 25, 0, 0),
    "UPDROUTE R1 TRAFFIC 80",
    "DELROUTE R2",
    "RANK * 5",
    "UNDO",
    "STATS *",
    "QUIT",
], "stateful workflow with undo")

emit("03_func_modes", "functional", [
    route("W1", "WALK", "Alpha", "Beta", 900, 12, 0, 5),
    route("B1", "BIKE", "Alpha", "Beta", 900, 5, 0, 20),
    route("U1", "BUS", "Alpha", "Beta", 900, 8, 150, 60),
    route("C1", "CAR", "Alpha", "Beta", 900, 4, 300, 90),
    "UPDROUTE W1 MINUTES 10",
    "UPDROUTE B1 COST 40",
    "LIST * 1000000",
    "RANK WALK 2",
    "RANK * 4",
    "STATS CAR",
    "QUIT",
], "all modes and score changes")

emit("04_func_delete_undo", "functional", [
    route("R1", "WALK", "A", "B", 300, 5, 0, 0),
    route("R2", "BUS", "A", "C", 1800, 9, 175, 25),
    "DELROUTE R1",
    "DELROUTE R2",
    "LIST * 1000000000",
    "UNDO",
    "LIST * 1000000000",
    "UNDO",
    "LIST * 1000000000",
    "UNDO",
    "UNDO",
    "STATS *",
    "QUIT",
], "multiple deletes reversed by undo stack")

emit("05_func_rank_ties", "functional", [
    route("R10", "CAR", "A", "B", 1000, 10, 100, 0),
    route("R02", "CAR", "A", "B", 1000, 10, 100, 0),
    route("R01", "CAR", "A", "B", 1000, 10, 100, 0),
    route("R05", "WALK", "A", "B", 1000, 10, 100, 0),
    "RANK * 5",
    "LIST * 1000000000",
    "STATS *",
    "QUIT",
], "score tie broken by ascending id")

emit("06_func_list_filters", "functional", [
    route("W1", "WALK", "P", "Q", 400, 6, 0, 0),
    route("B1", "BUS", "P", "Q", 4000, 13, 220, 55),
    route("C1", "CAR", "P", "Q", 4000, 7, 500, 20),
    route("B2", "BUS", "P", "R", 7000, 24, 300, 10),
    "LIST WALK 1000000000",
    "LIST BUS 880000",
    "LIST * 720000",
    "RANK BUS 1",
    "QUIT",
], "mode and maximum-score filters")

emit("07_func_update_fields", "functional", [
    route("R1", "CAR", "A", "B", 1000, 10, 100, 0),
    "UPDROUTE R1 MODE BUS",
    "UPDROUTE R1 ORIGIN X",
    "UPDROUTE R1 DEST Y",
    "UPDROUTE R1 DIST 2000",
    "UPDROUTE R1 MINUTES 20",
    "UPDROUTE R1 COST 200",
    "UPDROUTE R1 TRAFFIC 50",
    "LIST * 1000000000",
    "RANK BUS 1",
    "STATS BUS",
    "QUIT",
], "every mutable route field")

emit("08_func_undo_chain", "functional", [
    route("R1", "WALK", "H", "W", 800, 11, 0, 0),
    route("R2", "BUS", "H", "W", 800, 6, 100, 5),
    "UPDROUTE R1 MINUTES 50",
    "DELROUTE R2",
    "LIST * 1000000000",
    "UNDO",
    "LIST * 1000000000",
    "UNDO",
    "LIST * 1000000000",
    "UNDO",
    "STATS *",
    "QUIT",
], "inverse replay across update and add")

emit("09_func_stats_median", "functional", [
    route("R1", "WALK", "A", "B", 100, 10, 0, 0),
    route("R2", "WALK", "A", "B", 200, 20, 0, 0),
    route("R3", "WALK", "A", "B", 300, 30, 0, 0),
    route("R4", "WALK", "A", "B", 400, 40, 0, 0),
    route("R5", "WALK", "A", "B", 500, 50, 0, 0),
    route("R6", "WALK", "A", "B", 600, 60, 0, 0),
    "STATS WALK",
    "DELROUTE R2",
    "STATS WALK",
    "QUIT",
], "lower median for even and odd counts")

emit("10_func_cross_state", "functional", [
    route("R1", "CAR", "A", "B", 5000, 15, 300, 20),
    route("R2", "BUS", "A", "B", 5000, 22, 180, 70),
    route("R3", "WALK", "A", "B", 5000, 70, 0, 0),
    "UPDROUTE R2 COST 120",
    "RANK * 2",
    "LIST * 600000",
    "DELROUTE R1",
    "RANK * 3",
    "UNDO",
    "STATS *",
    "QUIT",
], "queries after mixed transitions")

emit("11_edge_empty", "boundary", [" ", "\t", "", "   "],
     "empty and whitespace-only input")

emit("12_edge_thresholds", "boundary", [
    route("L1", "WALK", "A", "B", 1, 1, 0, 0),
    route("H1", "CAR", "A", "B", 1000000, 10000, 1000000, 100),
    route("E1", "BUS", "A", "B", 1000000, 1, 0, 100),
    "UPDROUTE L1 TRAFFIC 100",
    "UPDROUTE H1 DIST 1",
    "LIST * 1000000000",
    "RANK * 3",
    "STATS *",
    "QUIT",
], "inclusive minimum and maximum thresholds")

emit("13_edge_zero_neg_extremes", "boundary", [
    route("Z1", "WALK", "A", "B", 0, 0, 0, 0),
    route("Z2", "WALK", "A", "B", -1, 10, 0, 0),
    route("Z3", "WALK", "A", "B", 10, -5, 0, 0),
    route("Z4", "WALK", "A", "B", 10, 5, -1, 0),
    route("Z5", "WALK", "A", "B", 10, 5, 0, 101),
    route("G1", "WALK", "A", "B", 1, 1, 0, 0),
    "UPDROUTE G1 TRAFFIC -2",
    "UPDROUTE G1 TRAFFIC 0",
    "LIST * 1000000000",
    "STATS *",
    "QUIT",
], "zero and negative domain boundaries")

emit("14_edge_single_and_ties", "boundary", [
    route("S1", "BUS", "A", "B", 500, 5, 50, 25),
    "LIST * 1000000000",
    "RANK * 100",
    "STATS *",
    route("S2", "BUS", "A", "B", 500, 5, 50, 25),
    "RANK * 5",
    "LIST BUS 1000000000",
    "QUIT",
], "single route, oversized k, exact tie")

emit("15_cf_early_exits", "control_flow", [
    "ADDROUTE",
    route("X1", "MAGIC", "A", "B", 10, 1, 0, 0),
    "BOGUS COMMAND",
    "LIST MAGIC 10",
    "LIST * 20",
    route("X1", "WALK", "A", "B", 10, 1, 0, 0),
    route("X2", "CAR", "A", "B", 10, 1, 0, 0),
    "UPDROUTE X1 BAD 5",
    "RANK * 100",
    "UNDO",
    "STATS",
    "QUIT",
], "guard clauses and short-circuit recovery")

unordered = [
    route("Q%02d" % i, "BUS" if i % 3 == 0 else "CAR", "A", "B",
          100 + i * 37, 2 + i, (i * 11) % 80, i % 100)
    for i in range(1, 19)
]
control = []
for i, line in enumerate(unordered):
    control.append(line)
    if i in (4, 11):
        control.append("UPDROUTE Q99 COST 1")
    if i in (7, 15):
        control.append("LIST NOPE 1")
control.extend([
    "LIST BUS 1000000000",
    "LIST * 5000",
    "RANK BUS 6",
    "RANK * 20",
    "STATS CAR",
    "QUIT",
])
emit("16_cf_loop_continue_break", "control_flow", control,
     "filtered scans and interspersed guard failures")

emit("17_err_syntax_args", "error_handling", [
    "ADDROUTE R1 WALK A B 1 1 0",
    "ADDROUTE R2 WALK A B 1 1 0 0 EXTRA",
    "ADDROUTE R3 WALK A B xx 1 0 0",
    "ADDROUTE R4 WALK A B 1 yy 0 0",
    "UPDROUTE",
    "UPDROUTE R9 DIST",
    "DELROUTE",
    "RANK *",
    "STATS * now",
    "LIST *",
    "UNDO extra",
    "ADDROUTE R5 WALK A B 1 1 0 0",
    "LIST * 1000000000",
    "QUIT",
], "missing, extra, and malformed arguments")

emit("18_err_domain_recovery", "error_handling", [
    route("D1", "WALK", "A", "B", 100, 2, 0, 0),
    route("D1", "BUS", "A", "B", 100, 2, 0, 0),
    "DELROUTE D7",
    "UPDROUTE D7 DIST 10",
    "UPDROUTE D1 MODE PLANE",
    "UPDROUTE D1 DIST 0",
    "UPDROUTE D1 UNKNOWN 4",
    "UPDROUTE D1 COST 50",
    "UPDROUTE D1 MODE BUS",
    "ADDROUTE D2 BIKE A C 700 4 20 15",
    "LIST * 1000000000",
    "UNDO",
    "STATS *",
    "QUIT",
], "domain errors followed by valid recovery")

rng = random.Random(2026)
lines = []
for i in range(180):
    mode = ("WALK", "BIKE", "BUS", "CAR")[i % 4]
    lines.append(route("S%03d" % i, mode, "N%02d" % (i % 9), "N%02d" % ((i + 3) % 9),
                       rng.randint(1, 900000), rng.randint(1, 9000),
                       rng.randint(0, 900000), rng.randint(0, 100)))
next_id = 180
for step in range(420):
    rid = "S%03d" % rng.randrange(0, 220)
    choice = rng.randrange(10)
    if choice <= 1:
        lines.append(route("S%03d" % next_id, "BUS", "T", "U", 2000,
                           rng.randint(1, 300), 100, 30))
        next_id += 1
    elif choice <= 4:
        field = ("DIST", "MINUTES", "COST", "TRAFFIC")[rng.randrange(4)]
        value = {"DIST": rng.randint(1, 1000000), "MINUTES": rng.randint(1, 10000),
                 "COST": rng.randint(0, 1000000), "TRAFFIC": rng.randint(0, 100)}[field]
        lines.append("UPDROUTE %s %s %d" % (rid, field, value))
    elif choice == 5:
        lines.append("DELROUTE " + rid)
    elif choice == 6:
        lines.append("UNDO")
    elif choice == 7:
        lines.append("RANK %s %d" % ("*" if step % 2 else "BUS", 1 + step % 8))
    elif choice == 8:
        lines.append("LIST BUS 1000000000")
    else:
        lines.append("STATS *")
lines.append("QUIT")
emit("19_stress_scale", "stress", lines, "600 deterministic mixed commands")
assert 500 <= len(lines) <= 800

churn = [route("C%03d" % i, ("WALK", "BUS", "CAR")[i % 3], "H", "W",
               100 + i * 13, 1 + i, i * 7, i % 60) for i in range(40)]
next_c = 40
for step in range(460):
    rid = "C%03d" % rng.randrange(0, 70)
    action = rng.randrange(12)
    if action == 0:
        churn.append(route("C%03d" % next_c, "BIKE", "H", "W",
                           rng.randint(1, 50000), rng.randint(1, 300),
                           rng.randint(0, 3000), rng.randint(0, 100)))
        next_c += 1
    elif action <= 3:
        field = ("MODE", "DIST", "MINUTES", "COST", "TRAFFIC")[rng.randrange(5)]
        if field == "MODE":
            value = ("WALK", "BIKE", "BUS", "CAR")[rng.randrange(4)]
        else:
            value = str({"DIST": rng.randint(1, 100000), "MINUTES": rng.randint(1, 5000),
                         "COST": rng.randint(0, 5000), "TRAFFIC": rng.randint(0, 100)}[field])
        churn.append("UPDROUTE %s %s %s" % (rid, field, value))
    elif action <= 5:
        churn.append("DELROUTE " + rid)
    elif action <= 7:
        churn.append("UNDO")
    elif action == 8:
        churn.append("LIST * 400000")
    elif action == 9:
        churn.append("RANK * 7")
    elif action == 10:
        churn.append("STATS " + ("BUS" if step % 2 else "*"))
    else:
        churn.append("ADDROUTE C%03d CAR H W 999 9 99 9" % next_c)
        next_c += 1
churn.append("QUIT")
emit("20_stress_adversarial_churn", "stress", churn,
     "adversarial add/update/delete/undo/query churn")
assert 500 <= len(churn) <= 800

manifest = {
    "schema_version": "2.0",
    "task_id": "p252_route_planner_plus",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
print("generated %d cases" % len(cases))
