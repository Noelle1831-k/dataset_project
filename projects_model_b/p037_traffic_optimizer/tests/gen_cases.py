"""Deterministic case generator for the Traffic Optimizer protocol."""
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)
META = []


def add(case_id, tag, lines, description):
    """Write one input case and register its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / f"{case_id}.in"
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    META.append({
        "id": case_id, "tag": tag, "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


def road(rid, src, dst, distance, base, lanes):
    """Canonical registration line."""
    return f"REGISTER id={rid} from={src} to={dst} distance={distance} base={base} lanes={lanes}"


def update(rid, flow, accidents=0, closed=0):
    """Canonical traffic update line."""
    return f"UPDATE id={rid} flow={flow} accidents={accidents} closed={closed}"


add("01_smoke_basic", "smoke", [
    road("R1", "A", "B", 1200, 10, 2), update("R1", 600, 0, 0),
    "ROUTE from=A to=B mode=fastest", "FILTER status=open min_flow=0",
    "REPORT", "EXIT",
], "single road registration, update, route, filter and report")

add("02_smoke_workflow", "smoke", [
    road("R1", "A", "B", 800, 6, 2), road("R2", "B", "C", 1400, 9, 2),
    update("R2", 2100, 1, 0), "ROUTE from=A to=C mode=balanced",
    "FILTER status=all", "ROLLBACK steps=1", "FILTER status=all", ""], "multi-road workflow with one-step undo")

add("03_func_register_remove", "functional", [
    road("R1", "A", "B", 700, 5, 1), road("R2", "B", "C", 900, 7, 2),
    "REMOVE R1", "REMOVE R2", "FILTER status=all", "REPORT",
], "register, remove and empty aggregates")

add("04_func_update_alerts", "functional", [
    road("R1", "A", "B", 2000, 20, 1), update("R1", 0, 0, 0),
    update("R1", 1349, 2, 0), update("R1", 1350, 0, 0),
    "ROUTE from=A to=B mode=fastest", "EXIT"], "alert boundary and incident delay")

add("05_func_route_modes", "functional", [
    road("FAST", "A", "D", 5000, 5, 3), road("SHORT", "A", "B", 600, 12, 1),
    road("LINK", "B", "D", 700, 8, 1), "ROUTE from=A to=D mode=fastest",
    "ROUTE from=A to=D mode=shortest", "ROUTE from=A to=D mode=balanced",
], "fastest versus shortest versus balanced route costs")

add("06_func_route_ties", "functional", [
    road("R-B", "A", "B", 1000, 10, 1), road("R-A", "A", "B", 1000, 10, 1),
    road("R-C", "B", "C", 1000, 10, 1), "ROUTE from=A to=C mode=fastest",
    "UPDATE id=R-A flow=10000 accidents=0 closed=0",
    "ROUTE from=A to=C mode=fastest"], "lexicographic road-id tie break")

add("07_func_filter_range", "functional", [
    road("R1", "A", "B", 100, 1, 1), road("R2", "B", "C", 200, 2, 1),
    road("R3", "C", "D", 300, 3, 1), update("R1", 50, 0, 0),
    update("R2", 500, 1, 0), update("R3", 0, 0, 1),
    "FILTER status=open min_flow=50", "FILTER status=closed min_flow=0",
    "FILTER status=all min_flow=500"], "status and minimum-flow predicates")

add("08_func_report_stats", "functional", [
    road("R1", "A", "B", 100, 5, 1), road("R2", "B", "C", 200, 9, 1),
    road("R3", "C", "D", 300, 13, 1), road("R4", "D", "E", 400, 17, 2),
    update("R1", 1800, 0, 0), update("R2", 900, 1, 0),
    update("R4", 3600, 2, 0), "REPORT"], "integer mean, median and top-three report")

add("09_func_rollback_chain", "functional", [
    road("R1", "A", "B", 100, 3, 1), update("R1", 900, 0, 0),
    road("R2", "B", "C", 200, 4, 2), update("R2", 1800, 1, 0),
    "ROLLBACK steps=1", "FILTER status=all", "ROLLBACK steps=2",
    "FILTER status=all", "ROLLBACK steps=2"], "nested rollback chain across mutations")

add("10_func_cross_state", "functional", [
    road("R1", "A", "B", 1000, 8, 2), road("R2", "B", "C", 1000, 8, 2),
    update("R2", 4000, 2, 1), "ROUTE from=A to=C mode=fastest",
    "FILTER status=closed", "REMOVE R2", "ROUTE from=A to=C mode=fastest",
    "ROLLBACK steps=1", "ROUTE from=A to=C mode=shortest"],
    "closed-road routing failure repaired by rollback")

add("11_edge_empty", "boundary", [
    "FILTER status=all", "REPORT", "ROLLBACK steps=1",
    "ROUTE from=X to=Y mode=balanced", "UPDATE id=NOPE flow=1 accidents=0 closed=0",
    "REMOVE NOPE", "EXIT"], "empty repository and missing entities")

add("12_edge_thresholds", "boundary", [
    road("R1", "A", "B", 1800, 10, 1), update("R1", 1349, 0, 0),
    update("R1", 1350, 0, 0), road("R2", "B", "C", 1800, 10, 1),
    update("R2", 3599, 0, 0), update("R2", 3600, 0, 0),
    update("R2", 5000, 0, 0), "FILTER status=open min_flow=1349",
    "REPORT"], "congestion bps exact boundary and saturation sweep")

add("13_edge_zero_neg", "boundary", [
    road("R1", "A", "B", 1, 1, 1), update("R1", 0, 0, 0),
    "UPDATE id=R1 flow=-1 accidents=0 closed=0",
    "UPDATE id=R1 flow=0 accidents=-1 closed=0",
    "FILTER status=open min_flow=-2", "ROUTE from=A to=B mode=fastest",
    "REGISTER id=R2 from=B to=C distance=0 base=1 lanes=1",
    "REGISTER id=R3 from=C to=D distance=1 base=0 lanes=1",
    "ROLLBACK steps=0"], "zero values, negative rejection and invalid bounds")

add("14_edge_single_ties", "boundary", [
    road("Z9", "A", "B", 10, 5, 1), road("A1", "A", "B", 10, 5, 1),
    road("M5", "B", "C", 10, 5, 1), update("Z9", 0, 0, 0),
    "ROUTE from=A to=C mode=balanced", "ROUTE from=A to=A mode=shortest",
    "FILTER status=open min_flow=0", "REPORT"], "single-edge ties and identity route")

add("15_cf_early_exits", "control_flow", [
    "", road("R1", "A", "B", 100, 2, 1), "EXIT",
    "FILTER status=all", "REPORT", "UPDATE id=R1 flow=99 accidents=0 closed=0",
], "early EXIT stops before trailing commands")

add("16_cf_guard_branches", "control_flow", [
    road("R1", "A", "B", 1200, 4, 1), "UPDATE id=R1 flow=1800 accidents=2 closed=0",
    "FILTER status=open min_flow=1800", "FILTER status=closed",
    "ROUTE from=A to=B mode=fastest", update("R1", 0, 0, 1),
    "ROUTE from=A to=B mode=balanced", "FILTER status=closed",
    "ROLLBACK steps=1", "REPORT", "QUIT", "REMOVE R1"],
    "alternating branch guards, closure and QUIT")

add("17_err_syntax_args", "error_handling", [
    "NOPE", "REGISTER id=R1", "REGISTER id=R1 from=A to=B distance=x base=1 lanes=1",
    "REGISTER id=R1 from=A to=B distance=1 base=1 lanes=1 junk=2",
    "UPDATE id=R1 flow=1 accidents=0", "ROUTE from=A to=B mode=turbo",
    "FILTER status=weird", "ROLLBACK", "FILTER status=all"], "syntax, missing keys and unknown options then recovery")

add("18_err_domain_recovery", "error_handling", [
    road("R1", "A", "B", 10, 2, 1), road("R1", "A", "B", 10, 2, 1),
    "UPDATE id=GHOST flow=1 accidents=0 closed=0", "REMOVE GHOST",
    "ROUTE from=X to=Y mode=fastest", "ROLLBACK steps=9",
    update("R1", 450, 1, 0), "FILTER status=open", "REPORT",
    road("R2", "B", "C", 20, 3, 1), "ROUTE from=A to=C mode=shortest",
], "domain errors followed by valid stateful recovery")

stress = []
for i in range(140):
    source = f"N{RNG.randrange(50)}"
    target = f"N{RNG.randrange(50)}"
    stress.append(road(f"S{i:03d}", source, target, RNG.randint(100, 5000),
                       RNG.randint(2, 90), RNG.randint(1, 4)))
for _ in range(200):
    rid = f"S{RNG.randrange(140):03d}"
    stress.append(update(rid, RNG.randint(0, 9000), RNG.randint(0, 3), RNG.randrange(2)))
for _ in range(100):
    stress.append(f"ROUTE from=N{RNG.randrange(50)} to=N{RNG.randrange(50)} "
                  f"mode={RNG.choice(['fastest','shortest','balanced'])}")
for _ in range(80):
    stress.append(f"FILTER status={RNG.choice(['open','closed','all'])} min_flow={RNG.randint(0,3000)}")
for _ in range(20):
    stress.append("REPORT")
for _ in range(20):
    stress.append(f"ROLLBACK steps={RNG.randint(1,3)}")
for _ in range(20):
    stress.append(f"REMOVE S{RNG.randrange(140):03d}")
add("19_stress_scale", "stress", stress + ["EXIT"], "deterministic 580-command scale workload")

churn = []
for cycle in range(50):
    rid = f"C{cycle:02d}"
    churn.append(road(rid, f"P{cycle}", f"P{cycle + 1}", 300 + cycle * 7, 4 + cycle % 9, 1 + cycle % 3))
    churn.append(update(rid, cycle * 73, cycle % 3, 1 if cycle % 7 == 0 else 0))
    churn.append(f"ROUTE from=P{max(0, cycle - 2)} to=P{cycle + 1} "
                 f"mode={('fastest','shortest','balanced')[cycle % 3]}")
    churn.append("FILTER status=all")
    if cycle % 4 == 0:
        churn.append(f"ROLLBACK steps={1 + cycle % 3}")
    if cycle % 5 == 0:
        churn.append(f"REMOVE C{max(0, cycle - 3):02d}")
add("20_stress_adversarial_churn", "stress", churn + ["REPORT", "EXIT"],
    "interleaved create, update, query, rollback and remove churn")

manifest = {
    "schema_version": "2.0", "task_id": "p037_traffic_optimizer",
    "default_timeout_ms": 2000, "float_tol": None, "cases": META,
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(META)} cases")
