"""Deterministic case generator for the Strategic Armada protocol."""
from __future__ import annotations
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)
ALL = []

def add(cid: str, tag: str, desc: str, lines: list[str]) -> None:
    """Register one case and write its input file."""
    ALL.append({"id": cid, "tag": tag, "desc": desc})
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / f"{cid}.in").write_text("\n".join(lines) + "\n", encoding="utf-8")

add("01_smoke_basic", "smoke", "Minimal register/filter/exit path", [
    "", "REGISTER a scout 40 30 10", "REPORT", "FILTER class=scout", "EXIT"])
add("02_smoke_workflow", "smoke", "Register, upgrade, deploy, engage, report", [
    "REGISTER a frigate 60 50 20", "UPGRADE a attack 5", "DEPLOY a 3 2",
    "REGISTER b cruiser 50 70 15", "DEPLOY b 3 1", "ENGAGE a b", "REPORT", "", "EXIT"])
add("03_func_register_upgrade", "functional", "Registration costs and repeated upgrades", [
    "REGISTER zeta scout 10 10 10", "UPGRADE zeta shield 20", "UPGRADE zeta speed 10",
    "UPGRADE zeta attack 25", "REPORT", "FILTER id=zeta", "EXIT"])
add("04_func_deploy_engage", "functional", "Same-sector deployment and damage exchange", [
    "REGISTER a frigate 100 40 20", "REGISTER b frigate 50 80 10",
    "DEPLOY a 2 1", "DEPLOY b 2 1", "ENGAGE a b", "FILTER class=frigate sort=hull desc=1", "EXIT"])
add("05_func_filter_sort", "functional", "Class, range, descending and id filters", [
    "REGISTER a scout 10 5 5", "REGISTER b frigate 50 10 10", "REGISTER c cruiser 20 30 8",
    "REGISTER d dread 80 20 12", "FILTER sort=attack desc=1 limit=2",
    "FILTER class=frigate", "FILTER minattack=20 maxattack=50 sort=id", "FILTER id=a", "EXIT"])
add("06_func_rollback_chain", "functional", "Multi-step rewind then rebuild and rewind again", [
    "REGISTER a scout 20 20 10", "REGISTER b frigate 30 20 10", "UPGRADE a attack 10",
    "DEPLOY a 1 0", "ROLLBACK 2", "REGISTER c cruiser 40 40 10", "ROLLBACK 1",
    "ROLLBACK 2", "REPORT", "FILTER", "EXIT"])
add("07_func_report_stats", "functional", "Mean, median, outlier and leaderboard aggregation", [
    "REGISTER a scout 0 0 1", "REGISTER b scout 0 0 1", "REGISTER c scout 0 0 1",
    "REGISTER d scout 100 0 1", "UPGRADE d attack 10", "REPORT", "EXIT"])
add("08_func_class_cost", "functional", "All four class cost factors", [
    "REGISTER s scout 10 10 10", "REGISTER f frigate 10 10 10",
    "REGISTER c cruiser 10 10 10", "REGISTER d dread 10 10 10",
    "UPGRADE s attack 2", "UPGRADE f shield 2", "UPGRADE c speed 2", "UPGRADE d attack 1", "REPORT", "EXIT"])
add("09_func_sector_guard", "functional", "Deployment state and same-sector enforcement", [
    "REGISTER a scout 50 20 20", "REGISTER b frigate 10 10 10", "REGISTER c scout 5 5 5",
    "DEPLOY a 12 5", "ENGAGE a b", "DEPLOY b 11 0", "ENGAGE a b", "DEPLOY c 11 0",
    "ENGAGE a c", "FILTER status=deployed sort=sector", "REPORT", "EXIT"])
add("10_func_leaderboard_ties", "functional", "Top-K with deterministic identifier tie-break", [
    "REGISTER z scout 50 1 1", "REGISTER a scout 50 1 1", "REGISTER m scout 50 1 1",
    "REGISTER b scout 50 1 1", "FILTER sort=attack desc=1 limit=3", "REPORT", "EXIT"])
add("11_edge_empty", "boundary", "Empty fleet queries and empty journal", [
    "", "FILTER", "REPORT", "FILTER id=missing", "ROLLBACK 1", "EXIT"])
add("12_edge_thresholds", "boundary", "Exact stat caps, range endpoints, and hull limits", [
    "REGISTER edge scout 0 0 1", "REGISTER cap scout 300 300 80",
    "FILTER minattack=0 maxattack=300", "FILTER minattack=300", "UPGRADE cap attack 1",
    "UPGRADE edge attack 300", "UPGRADE edge attack 1", "UPGRADE edge speed 79",
    "UPGRADE edge speed 1", "DEPLOY edge 12 5", "FILTER minhull=81 maxhull=9999", "REPORT", "EXIT"])
add("13_edge_zero_neg_extremes", "boundary", "Zero stats, negatives, types, and huge budget overflow", [
    "REGISTER zero scout 0 0 1", "REGISTER neg scout -1 0 1", "REGISTER typ scout abc 0 1",
    "REGISTER huge dread 300 300 80", "DEPLOY zero 0 0", "ENGAGE zero zero",
    "FILTER minattack=-1", "UPGRADE zero attack -2", "REPORT", "EXIT"])
add("14_edge_single_and_ties", "boundary", "Single-value medians and equal-key ordering", [
    "REGISTER a scout 0 0 1", "REGISTER b scout 0 0 1", "REGISTER c scout 0 0 1",
    "FILTER sort=attack limit=2", "REPORT", "EXIT"])
add("15_cf_early_exits", "control_flow", "EXIT stops the stream before trailing commands", [
    "REGISTER a scout 10 10 10", "REPORT", "EXIT", "REGISTER ghost dread 1 1 1", "FILTER"])
add("16_cf_loop_continue_break", "control_flow", "Blank-line continue, unknown branch, then break", [
    "", "NOPE", "REGISTER a scout 5 5 5", "", "FILTER class=any limit=1",
    "REGISTER b scout 6 6 6", "REPORT", "EXIT", "DEPLOY a 1 0"])
add("17_err_syntax_args", "error_handling", "Malformed arity, tokens, keys, and empty rewind", [
    "REGISTER", "REGISTER a scout 10 10", "REGISTER a scout ten 10 10", "UPGRADE",
    "UPGRADE a", "DEPLOY a 1", "ENGAGE a", "ROLLBACK", "FILTER badtoken",
    "ROLLBACK 1", "EXIT"])
add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands", [
    "REGISTER a scout 10 10 10", "REGISTER a scout 1 1 1", "UPGRADE ghost attack 1",
    "DEPLOY a 13 0", "ENGAGE a a", "REGISTER b frigate 20 20 10",
    "DEPLOY a 1 0", "DEPLOY b 1 0", "ENGAGE a b", "REPORT", "EXIT"])

def stress_scale() -> list[str]:
    """650 deterministic mixed-scale protocol operations."""
    lines, ids = [], []
    classes = ["scout", "frigate", "cruiser", "dread"]
    stats = ["attack", "shield", "speed"]
    for i in range(650):
        slot = i % 6
        if slot == 0:
            sid = f"s{i:03d}" if i < 1000 else f"x{i}"
            a = RNG.randint(0, 35); d = RNG.randint(0, 35); v = RNG.randint(1, 18)
            lines.append(f"REGISTER {sid} {RNG.choice(classes)} {a} {d} {v}")
            ids.append(sid)
        elif slot == 1 and ids:
            lines.append(f"UPGRADE {RNG.choice(ids)} {RNG.choice(stats)} {RNG.randint(1, 8)}")
        elif slot == 2 and ids:
            lines.append(f"DEPLOY {RNG.choice(ids)} {RNG.randint(1, 12)} {RNG.randint(0, 4)}")
        elif slot == 3 and len(ids) > 1:
            lines.append(f"ENGAGE {RNG.choice(ids)} {RNG.choice(ids)}")
        elif slot == 4 and ids:
            lines.append(f"FILTER class={RNG.choice(classes)} minattack={RNG.randint(0, 30)} "
                         f"sort={RNG.choice(['attack','shield','speed','hull','id'])} "
                         f"desc={RNG.randint(0,1)} limit={RNG.randint(1,5)}")
        elif slot == 5:
            lines.append(RNG.choice(["REPORT", "ROLLBACK 1", "ROLLBACK 2", "REPORT"]))
    lines.append("REPORT")
    lines.append("EXIT")
    return lines

def stress_churn() -> list[str]:
    """520 adversarial create/query/rollback cycles."""
    lines = []
    for round_no in range(10):
        base = round_no * 7
        for j in range(3):
            sid = f"c{base+j:03d}"
            lines.append(f"REGISTER {sid} {['scout','frigate','cruiser'][j]} {10+j*7} {8+j*5} {4+j*2}")
        lines.append(f"UPGRADE c{base:03d} attack {RNG.randint(1,9)}")
        lines.append(f"UPGRADE c{base+1:03d} shield {RNG.randint(1,9)}")
        lines.append(f"DEPLOY c{base:03d} {RNG.randint(1,12)} {RNG.randint(0,3)}")
        lines.append(f"DEPLOY c{base+1:03d} {RNG.randint(1,12)} {RNG.randint(0,3)}")
        for _ in range(10):
            lines.append(f"ENGAGE c{base:03d} c{base+1:03d}")
            lines.append(f"FILTER minattack={RNG.randint(0,25)} sort={RNG.choice(['attack','hull','id'])} "
                         f"desc={RNG.randint(0,1)} limit={RNG.randint(1,4)}")
        lines.append(f"UPGRADE c{base+2:03d} speed {RNG.randint(1,10)}")
        lines.append("REPORT")
        lines.append(f"ROLLBACK {RNG.randint(1,4)}")
        lines.append("FILTER class=any sort=id")
        lines.append("REPORT")
        lines.append(f"ROLLBACK {RNG.randint(1,3)}")
        lines.append("REGISTER d%03d scout %d %d %d" % (base, 5, 5, 5))
    lines.append("EXIT")
    return lines

add("19_stress_scale", "stress", "650 mixed deterministic operations at fleet scale", stress_scale())
add("20_stress_adversarial_churn", "stress", "520 interleaved churn and rollback cycles", stress_churn())

manifest = {"schema_version": "2.0", "task_id": "p088_strategic_armada", "default_timeout_ms": 2000,
            "float_tol": None, "cases": []}
for item in ALL:
    manifest["cases"].append({"id": item["id"], "tag": item["tag"],
        "in_file": f"cases/{item['id']}.in", "out_file": f"cases/{item['id']}.out",
        "expected_exit_code": 0, "timeout_ms": 2000, "description": item["desc"]})
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(ALL)} cases")
