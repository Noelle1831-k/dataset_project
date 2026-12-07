"""Deterministic 20-case corpus generator for Route Finder (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 7777
CASES.mkdir(parents=True, exist_ok=True)


def emit(case_id, tag, lines, description):
    text = "\n".join(lines) + "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


rng = random.Random(SEED)
manifest_cases = []
manifest_cases.append(emit(
    "01_smoke_basic", "smoke",
    ["ADD_ROAD R1 A B 12 15 88", "ADD_ROAD R2 B C 8 40 72",
     "INSPECT R1", "ROUTE A C distance", "REPORT", "EXIT"],
    "Three-command smoke path ending in an explicit exit."))
manifest_cases.append(emit(
    "02_smoke_workflow", "smoke",
    ["ADD_ROAD R1 A B 10 10 70", "ADD_ROAD R2 B C 6 30 85",
     "ADD_ROAD R3 A C 18 0 95", "UPDATE_ROAD R2 traffic=5 quality=90",
     "ROUTE A C time", "FILTER min_quality=80 limit=2",
     "LEADERBOARD quality 2", "ROLLBACK 1", "REPORT", "QUIT"],
    "Workflow smoke covering mutation, query, ranking and undo."))
manifest_cases.append(emit(
    "03_func_add_update_inspect", "functional",
    ["ADD_ROAD R1 A B 10 20 60", "ADD_ROAD R2 B C 7 0 90",
     "UPDATE_ROAD R1 distance=25 traffic=40 quality=75",
     "INSPECT R1", "UPDATE_ROAD R1 quality=95", "INSPECT R1",
     "UPDATE_ROAD R2 traffic=15", "INSPECT R2", "REPORT", "EXIT"],
    "CRUD core with multi-field and single-field updates."))
manifest_cases.append(emit(
    "04_func_remove_route", "functional",
    ["ADD_ROAD R1 A B 10 0 80", "ADD_ROAD R2 B C 10 0 80",
     "ADD_ROAD R3 A C 25 0 70", "ROUTE A C distance",
     "REMOVE_ROAD R2", "ROUTE A C distance", "REMOVE_ROAD R3",
     "ROUTE A C distance", "ADD_ROAD R2 B C 10 0 80",
     "ROUTE A C distance", "EXIT"],
    "Edge removal changes reachability and a re-add restores it."))
manifest_cases.append(emit(
    "05_func_route_modes", "functional",
    ["ADD_ROAD R1 A B 10 80 10", "ADD_ROAD R2 B D 10 80 10",
     "ADD_ROAD R3 A C 20 0 100", "ADD_ROAD R4 C D 1 0 90",
     "ADD_ROAD R5 A D 30 0 50", "ROUTE A D distance",
     "ROUTE A D time", "ROUTE A D quality", "ROUTE D A distance",
     "ROUTE A A quality", "EXIT"],
    "Distance, congestion time and quality weights select different paths."))
manifest_cases.append(emit(
    "06_func_filter", "functional",
    ["ADD_ROAD R1 A B 7 5 90", "ADD_ROAD R2 A C 7 5 90",
     "ADD_ROAD R3 B C 20 60 40", "ADD_ROAD R4 C D 4 0 100",
     "ADD_ROAD R5 A D 15 20 75", "FILTER limit=10",
     "FILTER from=A min_quality=70 limit=2",
     "FILTER to=C max_traffic=30 limit=50",
     "FILTER min_quality=101", "FILTER bogus=1", "EXIT"],
    "Inclusive filter predicates, stable ordering and bad criteria."))
manifest_cases.append(emit(
    "07_func_leaderboard", "functional",
    ["ADD_ROAD R1 A B 5 20 90", "ADD_ROAD R2 B C 8 5 90",
     "ADD_ROAD R3 C D 2 0 70", "ADD_ROAD R4 D E 1 50 80",
     "LEADERBOARD quality 4", "LEADERBOARD speed 4",
     "LEADERBOARD efficiency 4", "LEADERBOARD efficiency 1",
     "LEADERBOARD bogus 3", "EXIT"],
    "All leaderboard score modes with deterministic tie-breakers."))
manifest_cases.append(emit(
    "08_func_rollback_chain", "functional",
    ["ADD_ROAD R1 A B 10 0 60", "ADD_ROAD R2 B C 12 20 70",
     "UPDATE_ROAD R1 distance=30", "REMOVE_ROAD R2",
     "ROLLBACK 2", "INSPECT R1", "INSPECT R2", "REPORT",
     "ROLLBACK 1", "INSPECT R2", "ROLLBACK 1", "REPORT", "EXIT"],
    "Chained rollback correctly reverses remove and update inverse records."))
manifest_cases.append(emit(
    "09_func_report_metrics", "functional",
    ["ADD_ROAD R1 A B 10 40 60", "ADD_ROAD R2 B C 20 10 80",
     "ADD_ROAD R3 C D 30 40 70", "ADD_ROAD R4 D A 40 90 50",
     "ADD_ROAD R5 A C 50 20 90", "REPORT", "REMOVE_ROAD R4",
     "REMOVE_ROAD R5", "REPORT", "EXIT"],
    "Report mean, lower median, nearest-rank p90 and top-quality selection."))
manifest_cases.append(emit(
    "10_func_cross_state", "functional",
    ["ADD_ROAD R1 A B 9 10 60", "ADD_ROAD R2 B C 8 30 80",
     "ADD_ROAD R3 A C 30 0 70", "ROUTE A C time",
     "FILTER from=A limit=10", "UPDATE_ROAD R1 distance=50",
     "ROUTE A C time", "LEADERBOARD speed 2", "REMOVE_ROAD R3",
     "ROUTE A C distance", "ROLLBACK 1", "ROUTE A C distance",
     "REPORT", "EXIT"],
    "Cross-command state mutation, routing and selective undo."))
manifest_cases.append(emit(
    "11_edge_empty", "boundary",
    ["REPORT", "ROUTE A B distance", "FILTER", "FILTER limit=50",
     "LEADERBOARD quality 3", "INSPECT X1", "REMOVE_ROAD X1",
     "ROLLBACK 1", "EXIT"],
    "Empty graph behavior for every query and journal command."))
manifest_cases.append(emit(
    "12_edge_thresholds", "boundary",
    ["ADD_ROAD R1 A B 1 0 50", "ADD_ROAD R2 B C 100000 100 51",
     "ADD_ROAD R3 C D 7 30 49", "ADD_ROAD R4 D E 10 31 100",
     "FILTER min_quality=50 limit=50",
     "FILTER min_quality=51 max_traffic=100 limit=50",
     "FILTER max_traffic=30 limit=50", "FILTER max_traffic=31 limit=50",
     "FILTER limit=50", "FILTER limit=0", "FILTER limit=51",
     "ADD_ROAD R5 F G 0 0 50", "ADD_ROAD R6 F G 100001 0 50",
     "ADD_ROAD R7 F G 5 0 50", "REPORT", "EXIT"],
    "Exact inclusive threshold sweeps and numeric bound edges."))
manifest_cases.append(emit(
    "13_edge_zero_neg_extremes", "boundary",
    ["ADD_ROAD R1 A B 1 0 0", "ADD_ROAD R2 B C 100000 100 100",
     "ADD_ROAD R3 A B -1 0 50", "ADD_ROAD R4 A B 10 -1 50",
     "ADD_ROAD R5 A B 10 101 50", "ADD_ROAD R6 A B 10 0 101",
     "UPDATE_ROAD R1 quality=-5", "UPDATE_ROAD R1 traffic=101",
     "FILTER min_quality=-1", "ADD_ROAD R3 A B 100000 0 100",
     "ROUTE A C time", "REPORT", "EXIT"],
    "Zero and extreme valid values followed by negative/oversize recovery."))
manifest_cases.append(emit(
    "14_edge_single_and_ties", "boundary",
    ["ADD_ROAD R0 A D 10 0 80", "ADD_ROAD R1 A B 5 0 80",
     "ADD_ROAD R2 B D 5 0 80", "ADD_ROAD R8 A C 5 0 80",
     "ADD_ROAD R9 C D 5 0 80", "ROUTE A D distance",
     "REMOVE_ROAD R0", "ROUTE A D distance", "LEADERBOARD quality 3",
     "FILTER min_quality=80 limit=50", "ROUTE B B distance", "EXIT"],
    "Hop-count primary tie-break, road-id path tie-break and single nodes."))
manifest_cases.append(emit(
    "15_cf_early_exits", "control_flow",
    ["", "ADD_ROAD R1 A B 4 0 90", "", "BOGUS", "EXIT extra",
     "REPORT", "EXIT", "ADD_ROAD R9 A B 1 0 1",
     "ROUTE A B distance", "EXIT"],
    "Blank-line skipping, malformed exit guard and early termination."))
manifest_cases.append(emit(
    "16_cf_loop_continue_break", "control_flow",
    ["ADD_ROAD R1 A B 3 0 60", "ADD_ROAD bad-id X Y 2 0 50",
     "ADD_ROAD R2 B C 30 0 60", "FILTER min_quality=99",
     "FILTER limit=2", "UPDATE_ROAD R1 traffic=99",
     "ADD_ROAD R3 C D 2 0 60", "ROUTE A C time",
     "UPDATE_ROAD R1 quality=10", "ROUTE A C quality",
     "REMOVE_ROAD R3", "ROLLBACK 1", "ROUTE A D distance",
     "REPORT", "EXIT"],
    "Repeated mixed failures and successes demonstrate continue/break flow."))
manifest_cases.append(emit(
    "17_err_syntax_args", "error_handling",
    ["BOGUS", "ADD_ROAD R1 A B", "ADD_ROAD 1R A B 5 0 50",
     "ADD_ROAD R1 A B five 0 50", "ADD_ROAD R1 A B 5 0 50 extra",
     "UPDATE_ROAD R1", "UPDATE_ROAD R1 distance", "UPDATE_ROAD R1 x=1",
     "UPDATE_ROAD R1 distance=5 distance=6", "FILTER from",
     "FILTER limit=x", "LEADERBOARD bad 2", "ROUTE A B fast",
     "ROLLBACK 0", "REPORT", "EXIT"],
    "Malformed arity, ids, numbers, fields, keys, modes and limits."))
manifest_cases.append(emit(
    "18_err_domain_recovery", "error_handling",
    ["ROLLBACK 1", "ADD_ROAD R1 A B 8 0 70", "ADD_ROAD R1 A B 8 0 70",
     "UPDATE_ROAD R9 distance=1", "REMOVE_ROAD R9", "INSPECT R9",
     "ROUTE A C distance", "FILTER from=9A", "ADD_ROAD R2 B C 5 0 80",
     "ROUTE A C distance", "REMOVE_ROAD R2", "ROUTE A C distance",
     "ROLLBACK 2", "ROUTE A C distance", "ROLLBACK 5",
     "REPORT", "EXIT"],
    "Domain-level errors followed by valid recovery and rollback bounds."))
scale = ["ADD_ROAD R%02d N%02d N%02d %d %d %d" %
         (i, i, i + 1, 3 + (i * 7) % 50, (i * 13) % 101, (i * 17) % 101)
         for i in range(30)]
for _ in range(150):
    i = rng.randrange(1, 31)
    field = rng.choice(["distance", "traffic", "quality"])
    value = rng.randrange(1, 100001) if field == "distance" else rng.randrange(0, 101)
    scale.append(f"UPDATE_ROAD R{i:02d} {field}={value}")
for _ in range(200):
    a, b = sorted(rng.sample(range(31), 2))
    scale.append(f"ROUTE N{a:02d} N{b:02d} {rng.choice(['distance','time','quality'])}")
for _ in range(100):
    scale.append("FILTER from=N%02d max_traffic=%d limit=%d" %
                 (rng.randrange(30), rng.randrange(101), rng.randrange(1, 9)))
for _ in range(50):
    scale.append(f"LEADERBOARD {rng.choice(['quality','speed','efficiency'])} "
                 f"{rng.randrange(1, 11)}")
for _ in range(30):
    scale.append("REPORT")
for _ in range(30):
    scale.append(f"REMOVE_ROAD R{rng.randrange(1, 31):02d}")
for _ in range(30):
    scale.append(f"ROLLBACK {rng.randrange(1, 6)}")
for i in range(10):
    scale.append(f"ADD_ROAD X{i:02d} N00 N30 {i + 1} {i * 3} {50 + i}")
scale.append("EXIT")
manifest_cases.append(emit(
    "19_stress_scale", "stress", scale,
    "630 deterministic mutations, routes, filters, rankings and reports."))
churn = ["ADD_ROAD C00 A B 5 10 70", "ADD_ROAD C01 B C 8 20 80"]
for cycle in range(50):
    rid = f"C{cycle + 2:02d}"
    churn.append(f"ADD_ROAD {rid} N{cycle % 7:02d} N{(cycle + 1) % 7:02d} "
                 f"{2 + cycle % 19} {cycle % 50} {40 + cycle % 61}")
    churn.append(f"UPDATE_ROAD C{cycle % 2:02d} traffic={(cycle * 11) % 101}")
    churn.append(f"ROUTE N{cycle % 7:02d} N{(cycle + 3) % 7:02d} distance")
    churn.append(f"FILTER min_quality={40 + cycle % 50} limit={1 + cycle % 8}")
    victim = f"C{rng.randrange(0, cycle + 2):02d}"
    churn.append(f"REMOVE_ROAD {victim}")
    churn.append(f"ROLLBACK {1 + cycle % 2}")
    churn.append(f"INSPECT {rid}")
    if cycle % 5 == 0:
        churn.append("REPORT")
for _ in range(40):
    churn.append(f"ROUTE N{rng.randrange(7):02d} N{rng.randrange(7):02d} quality")
churn.append("EXIT")
manifest_cases.append(emit(
    "20_stress_adversarial_churn", "stress", churn,
    "Interleaved create/update/remove/rollback/query churn cycles."))

manifest = {
    "schema_version": "2.0",
    "task_id": "p202_route_finder",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(manifest_cases)} cases with seed {SEED}")
