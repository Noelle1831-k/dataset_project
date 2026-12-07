"""Generate the deterministic 20-case Model-B protocol suite."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
REGIONS = ["WEST", "EAST", "NORTH", "SOUTH"]
SEGMENTS = ["SMB", "ENT", "MID"]
PRODUCTS = ["CORE", "EDGE", "CLOUD"]


def register(tid, region="WEST", segment="SMB", product="CORE",
             quota=100000, rep="alice", revenue=0, customers=0, share=0):
    return (f"REGISTER id={tid} region={region} segment={segment} "
            f"product={product} quota={quota} rep={rep} revenue={revenue} "
            f"customers={customers} share={share}")


def update(tid, **fields):
    body = " ".join(f"{key}={value}" for key, value in fields.items())
    return f"UPDATE id={tid} {body}"


def stress_scale(rng):
    lines = []
    active = []
    for index in range(45):
        tid = f"S{index:03d}"
        active.append(tid)
        lines.append(register(tid, REGIONS[index % 4], SEGMENTS[index % 3],
                              PRODUCTS[index % 3], 50000 + index * 5000,
                              f"rep{index % 9}", index * 700,
                              index % 35, (index * 211) % 10001))
    next_id = 45
    for step in range(545):
        mode = step % 8
        if mode == 0:
            tid = f"S{next_id:03d}"
            next_id += 1
            active.append(tid)
            lines.append(register(tid, REGIONS[step % 4], SEGMENTS[step % 3],
                                  PRODUCTS[step % 3], 90000 + step * 100,
                                  f"rep{step % 11}", step * 900,
                                  step % 70, (step * 173) % 10001))
        elif mode == 1 and active:
            tid = active[rng.randrange(len(active))]
            lines.append(update(tid, revenue=rng.randrange(0, 400000),
                                customers=rng.randrange(0, 110),
                                share=rng.randrange(0, 10001)))
        elif mode == 2:
            lines.append(f"LEADERBOARD k=6 region={REGIONS[step % 4]}")
        elif mode == 3:
            lines.append("REPORT")
        elif mode == 4 and len(active) > 8:
            index = rng.randrange(len(active))
            tid = active.pop(index)
            lines.append(f"REMOVE id={tid}")
        elif mode == 5:
            lines.append("ROLLBACK n=1")
        elif mode == 6 and active:
            tid = active[rng.randrange(len(active))]
            lines.append(update(tid, quota=rng.randrange(10000, 300000)))
        else:
            lines.append(f"LEADERBOARD k=3 segment={SEGMENTS[step % 3]} min_score=2500")
    lines.append("REPORT")
    lines.append("EXIT")
    return "\n".join(lines) + "\n"


def stress_churn(rng):
    lines = []
    active = []
    for index in range(18):
        tid = f"C{index:03d}"
        active.append(tid)
        lines.append(register(tid, REGIONS[index % 4], SEGMENTS[index % 3],
                              PRODUCTS[index % 3], 100000, f"rep{index}",
                              index * 1000, index * 2, index * 300))
    next_id = 18
    for step in range(482):
        mode = step % 9
        if mode == 0:
            tid = f"C{next_id:03d}"
            next_id += 1
            active.append(tid)
            lines.append(register(tid, "NORTH", "ENT", "EDGE", 120000,
                                  "quinn", step * 500, step % 45,
                                  (step * 97) % 10001))
        elif mode == 1 and active:
            tid = active[rng.randrange(len(active))]
            lines.append(f"REMOVE id={tid}")
            active.remove(tid)
        elif mode == 2:
            lines.append(f"ROLLBACK n={rng.choice([1, 1, 2, 3])}")
        elif mode == 3 and active:
            tid = active[rng.randrange(len(active))]
            lines.append(update(tid, revenue=rng.randrange(0, 250000),
                                customers=rng.randrange(0, 130),
                                share=rng.randrange(0, 10001)))
        elif mode == 4:
            lines.append("LEADERBOARD k=4 min_score=4000")
        elif mode == 5:
            lines.append("REPORT")
        elif mode == 6:
            lines.append("ROLLBACK n=1")
        elif mode == 7 and active:
            tid = active[rng.randrange(len(active))]
            lines.append(f"UPDATE id={tid} field=bad")
        else:
            lines.append("ROLLBACK n=0")
    lines.append(register("Z900", "SOUTH", "ENT", "CORE", 100000,
                          "zoe", 92000, 88, 8800))
    lines.append(register("Z901", "WEST", "MID", "CLOUD", 140000,
                          "yan", 61000, 44, 5100))
    lines.append("LEADERBOARD k=5")
    lines.append("REPORT")
    lines.append("EXIT")
    return "\n".join(lines) + "\n"


def build_cases():
    rng = random.Random(7777)
    cases = []
    cases.append(("01_smoke_basic", "smoke",
                  "Basic two-territory registration, score update, rank, report.", "\n".join([
                      register("T1", quota=100000, rep="alice"),
                      register("T2", "EAST", "ENT", "EDGE", 200000, "bob"),
                      update("T2", revenue=100000, customers=50, share=2000),
                      "LEADERBOARD k=2",
                      "REPORT", "EXIT"]) + "\n"))
    cases.append(("02_smoke_workflow", "smoke",
                  "Create, update, remove, restore, rank, and summarize.", "\n".join([
                      register("W1", quota=80000, revenue=40000, customers=30, share=2500),
                      register("W2", "SOUTH", "MID", "CLOUD", 150000, "carol", 90000, 55, 4100),
                      update("W1", customers=65, share=7100),
                      "LEADERBOARD k=5",
                      "REMOVE id=W2", "ROLLBACK n=1",
                      "LEADERBOARD k=5",
                      "REPORT", "EXIT"]) + "\n"))
    cases.append(("03_func_register_update", "functional",
                  "Registration defaults, case folding, and field updates.", "\n".join([
                      "register id=alpha region=west segment=smb product=core quota=50000 rep=ALICE",
                      update("ALPHA", quota=100000, revenue=25000, customers=18, share=3300),
                      "update id=alpha rep=Bob",
                      "LeAdErBoArD k=10 region=west",
                      register("BETA", "WEST", "SMB", "CORE", 50000, "alice", 5000, 5, 100),
                      "REPORT", "EXIT"]) + "\n"))
    cases.append(("04_func_duplicate_remove", "functional",
                  "Duplicate rejection, removal, and re-registration of an ID.", "\n".join([
                      register("D1", quota=70000, revenue=10000, customers=10, share=1200),
                      "REGISTER id=D1 region=EAST segment=ENT product=EDGE quota=1 rep=z",
                      "REMOVE id=D1", "REMOVE id=D1",
                      register("D1", "EAST", "ENT", "EDGE", 120000, "dana"),
                      "UPDATE id=D1 revenue=120000 customers=100 share=10000",
                      "LEADERBOARD k=3", "REPORT", "EXIT"]) + "\n"))
    cases.append(("05_func_rollback_chain", "functional",
                  "Three chained snapshots and partial multi-step rollback.", "\n".join([
                      register("R1", quota=100000, revenue=50000, customers=20, share=1000),
                      register("R2", "EAST", "MID", "EDGE", 90000, "erin"),
                      update("R1", revenue=100000, customers=100, share=5000),
                      "REMOVE id=R2",
                      "ROLLBACK n=1",
                      "LEADERBOARD k=4",
                      "ROLLBACK n=2",
                      "REPORT",
                      "ROLLBACK n=1",
                      "REPORT", "EXIT"]) + "\n"))
    cases.append(("06_func_leaderboard_ties", "functional",
                  "Identical keys resolve by canonical ID ascending.", "\n".join([
                      register("T3", quota=100000, revenue=100000, customers=100, share=5000),
                      register("T1", quota=100000, revenue=100000, customers=100, share=5000),
                      register("T2", quota=100000, revenue=100000, customers=100, share=5000),
                      register("T0", "EAST", "ENT", "CLOUD", 100000, "x", 0, 0, 9999),
                      "LEADERBOARD k=4", "LEADERBOARD k=2", "EXIT"]) + "\n"))
    cases.append(("07_func_filters", "functional",
                  "Taxonomy filters, score floor, limits, and empty result.", "\n".join([
                      register("F1", "WEST", "SMB", "CORE", 100000, "a", 100000, 100, 5000),
                      register("F2", "WEST", "ENT", "EDGE", 100000, "b", 50000, 20, 2000),
                      register("F3", "EAST", "SMB", "CORE", 100000, "c", 70000, 40, 3000),
                      register("F4", "WEST", "SMB", "EDGE", 100000, "d", 90000, 90, 9000),
                      "LEADERBOARD k=10 region=WEST",
                      "LEADERBOARD k=2 segment=SMB",
                      "LEADERBOARD k=5 product=EDGE min_score=4000",
                      "LEADERBOARD k=1 product=CLOUD",
                      "EXIT"]) + "\n"))
    cases.append(("08_func_report_stats", "functional",
                  "Even median, p90 index, and aggregate attainment.", "\n".join([
                      register("M1", quota=100000, revenue=25000, customers=10, share=1000),
                      register("M2", quota=200000, revenue=100000, customers=25, share=2500),
                      register("M3", quota=50000, revenue=25000, customers=40, share=5000),
                      register("M4", quota=150000, revenue=90000, customers=75, share=7500),
                      "REPORT",
                      update("M2", revenue=200000, customers=100, share=10000),
                      "REPORT", "EXIT"]) + "\n"))
    cases.append(("09_func_mixed_state", "functional",
                  "Cross-command state changes with removal and rollback.", "\n".join([
                      register("X1", "WEST", "SMB", "CORE", 100000, "a", 80000, 40, 6000),
                      register("X2", "EAST", "ENT", "EDGE", 80000, "b", 20000, 10, 1000),
                      update("X1", quota=120000, revenue=60000),
                      update("X2", customers=90, share=9000),
                      "LEADERBOARD k=2", "REMOVE id=X1",
                      "ROLLBACK n=2", "LEADERBOARD k=3", "REPORT", "EXIT"]) + "\n"))
    cases.append(("10_func_bounds_accept", "functional",
                  "Accepted maximum and zero values at inclusive bounds.", "\n".join([
                      register("MAX1", quota=1000000000, revenue=1000000000, customers=1000000000, share=10000),
                      register("ZERO", quota=0, revenue=999999999, customers=0, share=0),
                      register("MIN", quota=1, revenue=0, customers=1, share=0),
                      update("ZERO", revenue=0, customers=100, share=10000),
                      "LEADERBOARD k=10", "REPORT", "EXIT"]) + "\n"))
    cases.append(("11_edge_empty", "boundary",
                  "Empty repository report, empty ranking, and empty rollback.", "\n".join([
                      "", "   ", "REPORT", "LEADERBOARD", "LEADERBOARD k=1 region=WEST",
                      "ROLLBACK", "REMOVE id=NONE", "REPORT", "EXIT"]) + "\n"))
    cases.append(("12_edge_thresholds", "boundary",
                  "Exact 3999/4000/6999/7000 coverage boundaries.", "\n".join([
                      register("L3999", quota=100000, revenue=0, customers=70, share=8996),
                      register("A4000", quota=100000, revenue=0, customers=70, share=9000),
                      register("C6999", quota=100000, revenue=80000, customers=20, share=9996),
                      register("B7000", quota=100000, revenue=80000, customers=20, share=10000),
                      "LEADERBOARD k=4", update("L3999", share=8997),
                      update("C6999", share=10000), "EXIT"]) + "\n"))
    cases.append(("13_edge_zero_neg_extremes", "boundary",
                  "Numeric zero, negative, overflow, and rollback bounds.", "\n".join([
                      register("N1", quota=0, revenue=0, customers=0, share=0),
                      update("N1", quota=-1), update("N1", revenue=-100),
                      update("N1", customers=1000000001), update("N1", share=10001),
                      update("N1", quota="000001", revenue="000002"),
                      "ROLLBACK n=0", "ROLLBACK n=1001", "ROLLBACK n=999",
                      "REPORT", "EXIT"]) + "\n"))
    cases.append(("14_edge_single_and_ties", "boundary",
                  "Single-row percentiles and a three-way tie by ID.", "\n".join([
                      register("ONLY", quota=100000, revenue=50000, customers=50, share=2500),
                      "REPORT", "LEADERBOARD k=1",
                      register("B", quota=100000, revenue=80000, customers=30, share=3000),
                      register("A", quota=100000, revenue=80000, customers=30, share=3000),
                      register("C", quota=100000, revenue=80000, customers=30, share=3000),
                      "LEADERBOARD k=3", "REPORT", "EXIT"]) + "\n"))
    cases.append(("15_cf_early_exits", "control_flow",
                  "Early EXIT and QUIT aliases stop before queued commands.", "\n".join([
                      register("E1", quota=100000, revenue=50000, customers=20, share=2000),
                      "EXIT", "REGISTER id=IGNORED region=WEST segment=SMB product=CORE quota=1 rep=x"]) + "\n"))
    cases.append(("16_cf_loop_continue_break", "control_flow",
                  "Blank-line continuation, guarded errors, and QUIT break.", "\n".join([
                      "", "REGISTER id=LOOP1 region=WEST segment=SMB product=CORE quota=100000 rep=lee",
                      "", "UPDATE id=LOOP1 revenue=75000",
                      "BOGUS x=1", "", "LEADERBOARD k=2", "REPORT",
                      "EXIT now", "REMOVE id=LOOP1", "QUIT"]) + "\n"))
    cases.append(("17_err_syntax_args", "error_handling",
                  "Malformed tokens, keys, numeric syntax, and recovery.", "\n".join([
                      "NOPE", "REGISTER id=bad", "REGISTER id=A region=WEST",
                      "REGISTER id=A region=WEST segment=SMB product=CORE quota=x rep=r",
                      "REGISTER id=A region=WEST segment=SMB product=CORE quota=1 rep=r extra=9",
                      "REGISTER id=A region=WEST segment=SMB product=CORE quota=1 rep=r quota=2",
                      "UPDATE id=MISSING quota=1", "REMOVE id=MISSING extra=1",
                      register("GOOD", quota=60000, revenue=30000, customers=20, share=1500),
                      "UPDATE GOOD noequals", "LEADERBOARD k=zero",
                      "REPORT", "EXIT"]) + "\n"))
    cases.append(("18_err_domain_recovery", "error_handling",
                  "Domain duplicates, missing IDs, empty operations, then recovery.", "\n".join([
                      register("Q1", quota=75000, revenue=50000, customers=25, share=2500),
                      "REGISTER id=Q1 region=EAST segment=ENT product=EDGE quota=2 rep=z",
                      "UPDATE id=Q9 quota=1", "REMOVE id=Q9",
                      "ROLLBACK n=2", "LEADERBOARD k=2 region=NORTH",
                      "LEASE id=Q1", "UPDATE id=Q1 quota=150000",
                      "REMOVE id=Q1", "ROLLBACK n=1", "ROLLBACK n=1",
                      "REPORT", "LEADERBOARD k=5", "EXIT"]) + "\n"))
    cases.append(("19_stress_scale", "stress",
                  "Deterministic 592-command mixed scale workload.", stress_scale(rng)))
    cases.append(("20_stress_adversarial_churn", "stress",
                  "Deterministic 505-command churn with errors and rollbacks.", stress_churn(rng)))
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, description, content in build_cases():
        in_name = f"{case_id}.in"
        (CASES / in_name).write_text(content, encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{in_name}",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 5000 if tag == "stress" else 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p364_sales_territory_planner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
