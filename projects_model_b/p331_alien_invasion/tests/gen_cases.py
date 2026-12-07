#!/usr/bin/env python3
"""Generate the deterministic Model-B acceptance inputs and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
NAMES = {}

def add(case_id, tag, lines, description):
    """Register one case and normalize its trailing newline."""
    NAMES[case_id] = (tag, "\n".join(lines).strip("\n") + "\n", description)

def deploy(sector, kind, power):
    return f"DEPLOY sector={sector} type={kind} power={power}"

def strike(ident, weapon="rifle"):
    return f"STRIKE id={ident} weapon={weapon}"

def build_cases():
    add("01_smoke_basic", "smoke", [
        "", "INIT base=earth difficulty=2", deploy("A", "drone", 10),
        strike(1), strike(1), "FILTER status=down", "REPORT", "EXIT"],
        "Smallest initialization, kill and report flow.")
    add("02_smoke_workflow", "smoke", [
        "INIT base=luna difficulty=4", deploy("a", "drone", 40),
        deploy("B", "brute", 90), deploy("C", "boss", 120), "FILTER top=2",
        strike(1, "emp"), strike(2, "plasma"), "ROLLBACK steps=1",
        "REPORT", "EXIT"], "Mixed types, filtering, combat and rollback.")
    add("03_func_init_deploy", "functional", [
        "INIT base=alpha difficulty=1", deploy("A", "drone", 1),
        deploy("B", "brute", 30), deploy("C", "boss", 60),
        "FILTER type=boss", "FILTER sector=b status=active",
        "FILTER min_power=30 max_power=60", "REPORT", "EXIT"],
        "Every deployment type and filter dimension.")
    add("04_func_strike_rules", "functional", [
        "INIT base=alpha difficulty=3", deploy("A", "drone", 20),
        deploy("B", "brute", 10), deploy("C", "boss", 15),
        strike(1, "rifle"), strike(1, "rifle"), strike(2, "plasma"),
        strike(2, "emp"), strike(3, "emp"), strike(3, "plasma"),
        "REPORT", "EXIT"], "Armor, nonlethal damage and one-time rewards.")
    add("05_func_filter_sort", "functional", [
        "INIT base=sorting difficulty=2", deploy("C", "drone", 50),
        deploy("A", "brute", 50), deploy("B", "boss", 80),
        deploy("A", "drone", 50), strike(1, "plasma"),
        "FILTER", "FILTER top=1", "FILTER status=down",
        "FILTER sector=a min_power=50 max_power=50", "EXIT"],
        "Stable power-desc/id-asc ordering and top-K.")
    add("06_func_rollback_single", "functional", [
        "INIT base=undo difficulty=2", deploy("A", "drone", 20),
        deploy("B", "brute", 25), strike(1, "rifle"), "ROLLBACK steps=1",
        "FILTER", "REPORT", "EXIT"],
        "Single-step rollback restores HP and revision.")
    add("07_func_rollback_chain", "functional", [
        "INIT base=undo2 difficulty=3", deploy("A", "drone", 10),
        deploy("B", "brute", 15), strike(1, "plasma"), strike(2, "emp"),
        "ROLLBACK steps=2", "REPORT", deploy("C", "boss", 33),
        "ROLLBACK steps=1", "ROLLBACK steps=1", "EXIT"],
        "Chained rollbacks with fresh mutations afterward.")
    add("08_func_report_metrics", "functional", [
        "INIT base=stats difficulty=5", deploy("A", "drone", 10),
        deploy("B", "drone", 20), deploy("C", "drone", 31),
        deploy("D", "drone", 40), strike(1, "rifle"), "REPORT",
        strike(2, "rifle"), "REPORT", "EXIT"],
        "Even/odd median, p90, mean basis points and bands.")
    add("09_func_cross_state", "functional", [
        "INIT base=loop difficulty=2", deploy("A", "boss", 77),
        strike(1, "plasma"), "FILTER", "ROLLBACK steps=1",
        "INIT base=second difficulty=4", deploy("Z", "drone", 9),
        "FILTER", "REPORT", "EXIT"], "Cross-command state and INIT reset.")
    add("10_func_multi_sector", "functional", [
        "INIT base=world difficulty=1",
        deploy("A", "drone", 5), deploy("B", "brute", 15),
        deploy("C", "boss", 25), deploy("A", "brute", 35),
        deploy("B", "drone", 45), deploy("C", "drone", 55),
        "FILTER sector=a", "FILTER sector=b", "FILTER sector=c top=2",
        "REPORT", "EXIT"], "Sector-by-sector filtering and aggregates.")
    add("11_edge_empty", "boundary", [
        "", "   ", "INIT base=empty difficulty=1", "FILTER", "REPORT",
        "FILTER sector=Z type=boss status=down top=1", "EXIT"],
        "Empty registry, blank input and absent active threats.")
    add("12_edge_thresholds", "boundary", [
        "INIT base=edge difficulty=1", deploy("A", "drone", 1),
        deploy("B", "drone", 10), deploy("C", "drone", 11),
        "FILTER min_power=10 max_power=10", "FILTER min_power=11",
        "FILTER top=1", "INIT base=edge difficulty=5",
        deploy("A", "boss", 999), strike(1, "emp"), "REPORT", "EXIT"],
        "Inclusive range boundaries, top bounds and maximum power.")
    add("13_edge_zero_neg_extremes", "boundary", [
        "INIT base=edge2 difficulty=1", deploy("A", "drone", 0),
        deploy("A", "drone", 1000), deploy("A", "drone", 999),
        strike(-1, "rifle"), "FILTER min_power=-1",
        "FILTER max_power=1000", "FILTER top=0", "STRIKE id=2 weapon=laser",
        strike(2, "emp"), "REPORT", "EXIT"],
        "Zero, negative, oversized and extreme integer arguments.")
    add("14_edge_single_ties", "boundary", [
        "INIT base=tie difficulty=3", deploy("B", "drone", 60),
        deploy("A", "brute", 60), deploy("C", "boss", 60),
        "FILTER", "FILTER top=2", strike(1, "emp"), "FILTER",
        "REPORT", "EXIT"], "Single-lowest identity and equal-power ties.")
    add("15_cf_early_exits", "control_flow", [
        "", "REPORT", "EXIT extra=1", "EXIT", deploy("A", "drone", 9),
        "STRIKE id=1 weapon=rifle"], "Guard failures and exit short-circuit.")
    add("16_cf_loop_continue_break", "control_flow", [
        "BOGUS a=b", "INIT", "INIT base=flow difficulty=2",
        "DEPLOY sector=A type=drone", "DEPLOY sector=A type=drone power=7",
        "FILTER", "DEPLOY sector=B type=brute power=8",
        "FILTER", "EXIT", "REPORT"], "Malformed iterations then terminal break.")
    add("17_err_syntax_args", "error_handling", [
        "WARP speed=9", "INIT base=x difficulty", "INIT base=x base=y",
        "INIT base=x", "DEPLOY sector=A type=drone power=1 extra=2",
        "INIT base=safe difficulty=2", deploy("A", "drone", 12),
        "STRIKE id=1 weapon=rifle", "EXIT"], "Unknown command, syntax, duplicate and key errors.")
    add("18_err_domain_recovery", "error_handling", [
        "INIT base=recover difficulty=2", "STRIKE id=99 weapon=rifle",
        "DEPLOY sector=A type=ghost power=20",
        "DEPLOY sector=A type=drone power=20", strike(1, "plasma"),
        strike(1, "rifle"), strike(1, "rifle"), "FILTER status=lost",
        "ROLLBACK steps=10", "ROLLBACK steps=1", "DEPLOY sector=B type=brute power=30",
        strike(2, "emp"), "REPORT", "EXIT"], "Domain errors followed by valid recovery.")
    lines = ["INIT base=stress difficulty=3"]
    next_id = 1
    for i in range(90):
        sector = "ABC"[i % 3]
        kind = ("drone", "brute", "boss")[i % 3]
        power = RNG.randint(1, 300)
        lines.append(deploy(sector, kind, power))
        next_id += 1
    for i in range(510):
        action = RNG.random()
        if action < 0.15:
            lines.append(deploy("ABC"[RNG.randrange(3)], "drone",
                                RNG.randint(1, 250)))
            next_id += 1
        elif action < 0.70:
            lines.append(strike(RNG.randint(1, next_id - 1),
                                RNG.choice(("rifle", "plasma", "emp"))))
        elif action < 0.82:
            sector = RNG.choice(("A", "B", "C"))
            lines.append(f"FILTER sector={sector} top={RNG.randint(1, 12)}")
        elif action < 0.92:
            lines.append("REPORT")
        else:
            lines.append(f"ROLLBACK steps={RNG.randint(1, 3)}")
    lines.extend(("FILTER top=20", "REPORT", "EXIT"))
    add("19_stress_scale", "stress", lines,
        "More than six hundred deterministic mixed commands at scale.")
    lines = ["INIT base=churn difficulty=4"]
    for cycle in range(18):
        for j in range(8):
            lines.append(deploy("ABC"[(cycle + j) % 3],
                                ("drone", "brute", "boss")[j % 3],
                                RNG.randint(5, 400)))
        for j in range(6):
            lines.append(strike(RNG.randint(1, cycle * 8 + 8),
                                ("rifle", "plasma", "emp")[j % 3]))
        lines.append(f"FILTER top={6 + cycle % 5}")
        lines.append(f"ROLLBACK steps={1 + cycle % 3}")
        lines.append("REPORT")
    lines.extend(("FILTER sector=B status=active", "EXIT"))
    add("20_stress_adversarial_churn", "stress", lines,
        "Interleaved create, attack, query and rollback churn.")

def main():
    """Write all .in files and the schema-2.0 manifest atomically enough for CI."""
    CASES.mkdir(parents=True, exist_ok=True)
    build_cases()
    cases = []
    for case_id, (tag, text, description) in NAMES.items():
        (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
        cases.append({
            "id": case_id, "tag": tag, "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out", "expected_exit_code": 0,
            "timeout_ms": 2000, "description": description,
        })
    manifest = {"schema_version": "2.0", "task_id": "p331_alien_invasion",
                "default_timeout_ms": 2000, "float_tol": None, "cases": cases}
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                       encoding="utf-8")
    print(json.dumps({"ok": True, "cases": len(cases),
                      "tags": sorted({item["tag"] for item in cases})}))

if __name__ == "__main__":
    main()
