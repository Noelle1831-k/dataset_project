"""Deterministic 20-case corpus generator for the Island Resort Simulator."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(exist_ok=True)


def case(case_id, tag, text, description):
    """Normalize, write, and describe one stdin script."""
    body = text.strip() + "\n"
    (CASES / (case_id + ".in")).write_text(body, encoding="utf-8")
    return {
        "id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    }


def build_cases():
    """Return the complete ordered case corpus."""
    rows = []
    rows.append(case("01_smoke_basic", "smoke", """
INIT budget=5000 target=100
BUILD id=A kind=hotel cost=1000 appeal=800 capacity=20
BUILD id=B kind=restaurant cost=500 appeal=500 capacity=10
REPORT mode=state
TICK guests=25 spend=20
REPORT mode=state
EXIT
""", "Initialize, construct, report, and run one service tick."))
    rows.append(case("02_smoke_workflow", "smoke", """
INIT budget=8000 target=500
BUILD id=pier kind=sport cost=2000 appeal=600 capacity=30
BUILD id=spa1 kind=spa cost=1500 appeal=900 capacity=8
UPDATE id=pier appeal=750 capacity=40
TICK guests=35 spend=25
REPORT mode=top sort=appeal limit=2
ROLLBACK n=2
REPORT mode=state
EXIT
""", "Exercise update, tick, leaderboard, and rollback in sequence."))

    rows.append(case("03_func_construct_kinds", "functional", """
INIT budget=10000 target=1000
BUILD id=H1 kind=hotel cost=2000 appeal=700 capacity=30
BUILD id=R1 kind=restaurant cost=1200 appeal=450 capacity=20
BUILD id=S1 kind=sport cost=900 appeal=300 capacity=15
BUILD id=P1 kind=spa cost=1500 appeal=850 capacity=8
BUILD id=H1 kind=hotel cost=100 appeal=1 capacity=1
BUILD id=X1 kind=lodge cost=100 appeal=1 capacity=1
REPORT mode=top sort=id limit=10
REPORT mode=state
EXIT
""", "Construct every facility kind plus duplicate and invalid-kind rejects."))
    rows.append(case("04_func_update_remove", "functional", """
INIT budget=6000 target=200
BUILD id=A kind=hotel cost=1000 appeal=200 capacity=10
BUILD id=B kind=spa cost=1000 appeal=300 capacity=5
UPDATE id=A appeal=900 capacity=25
UPDATE id=B appeal=1000 capacity=0
REMOVE B
REMOVE B
REPORT mode=top sort=capacity limit=3
REPORT mode=stats
EXIT
""", "Update attributes, remove facilities, and recover from missing IDs."))
    rows.append(case("05_func_tick_arithmetic", "functional", """
INIT budget=3000 target=500
BUILD id=A kind=hotel cost=500 appeal=600 capacity=10
BUILD id=B kind=restaurant cost=300 appeal=400 capacity=20
TICK guests=0 spend=0
TICK guests=18 spend=7
TICK guests=100 spend=11
REPORT mode=state
REPORT mode=stats
EXIT
""", "Check served, revenue, upkeep, and reputation floor arithmetic."))
    rows.append(case("06_func_sort_ties", "functional", """
INIT budget=9000 target=100
BUILD id=z9 kind=hotel cost=100 appeal=500 capacity=7
BUILD id=a1 kind=hotel cost=100 appeal=500 capacity=7
BUILD id=m5 kind=sport cost=100 appeal=500 capacity=7
BUILD id=c3 kind=spa cost=300 appeal=500 capacity=9
REPORT mode=top sort=appeal limit=4
REPORT mode=top sort=capacity limit=4
REPORT mode=top sort=cost limit=2
EXIT
""", "Verify identifier tie-breaking for appeal, capacity, and cost sorts."))
    rows.append(case("07_func_filter_leaderboard", "functional", """
INIT budget=12000 target=100
BUILD id=h1 kind=hotel cost=400 appeal=200 capacity=10
BUILD id=h2 kind=hotel cost=400 appeal=900 capacity=4
BUILD id=s1 kind=sport cost=400 appeal=550 capacity=25
BUILD id=s2 kind=sport cost=400 appeal=550 capacity=12
BUILD id=p1 kind=spa cost=400 appeal=700 capacity=3
REPORT mode=top kind=hotel sort=appeal limit=2
REPORT mode=top kind=sport sort=capacity limit=1
REPORT mode=top kind=all sort=id limit=100
REPORT mode=top kind=all sort=cost limit=3
EXIT
""", "Filter by kind and slice deterministic leaderboards."))
    rows.append(case("08_func_rollback_chain", "functional", """
INIT budget=5000 target=300
BUILD id=A kind=hotel cost=1000 appeal=500 capacity=10
BUILD id=B kind=spa cost=1000 appeal=700 capacity=5
TICK guests=10 spend=20
ROLLBACK n=1
REPORT mode=state
ROLLBACK n=0
ROLLBACK n=9
UPDATE id=A appeal=1000 capacity=10
ROLLBACK n=2
REPORT mode=top sort=appeal limit=5
EXIT
""", "Walk snapshot history, truncate it, and reject over-deep rollback."))
    rows.append(case("09_func_stats_even", "functional", """
INIT budget=20000 target=100
BUILD id=a kind=hotel cost=100 appeal=100 capacity=1
BUILD id=b kind=hotel cost=100 appeal=200 capacity=2
BUILD id=c kind=restaurant cost=100 appeal=800 capacity=3
BUILD id=d kind=spa cost=100 appeal=900 capacity=4
REPORT mode=stats
TICK guests=10 spend=50
REPORT mode=stats
REPORT mode=state
EXIT
""", "Exercise integer mean, lower median, p90, and outlier counting."))
    rows.append(case("10_func_cross_state", "functional", """
INIT budget=10000 target=3000
BUILD id=H1 kind=hotel cost=2000 appeal=700 capacity=30
BUILD id=R1 kind=restaurant cost=1000 appeal=400 capacity=20
UPDATE id=H1 appeal=900 capacity=40
TICK guests=50 spend=30
REMOVE R1
REPORT mode=top sort=appeal limit=3
ROLLBACK n=2
REPORT mode=state
TICK guests=12 spend=4
REPORT mode=stats
EXIT
""", "Carry state across construction, update, tick, removal, and rollback."))

    rows.append(case("11_edge_empty", "boundary", """
INIT budget=0 target=0
REPORT mode=state
REPORT mode=stats
REPORT mode=top
TICK guests=10 spend=5
ROLLBACK n=0
EXIT
""", "Empty portfolio statistics, zero budget, and empty tick rejection."))
    rows.append(case("12_edge_thresholds", "boundary", """
INIT budget=100 target=50
BUILD id=A kind=hotel cost=100 appeal=1000 capacity=5
TICK guests=5 spend=10
REPORT mode=state
TICK guests=10 spend=0
REPORT mode=top limit=0 sort=id
BUILD id=B kind=hotel cost=1 appeal=0 capacity=0
REPORT mode=top limit=1 sort=id
EXIT
""", "Exact cost, capacity, satisfaction, target, and zero limits."))
    rows.append(case("13_edge_zero_extremes", "boundary", """
INIT budget=100 target=100
BUILD id=z kind=hotel cost=-1 appeal=0 capacity=0
BUILD id=z kind=hotel cost=100 appeal=1001 capacity=10001
BUILD id=z kind=hotel cost=100 appeal=0 capacity=0
TICK guests=-1 spend=9
TICK guests=0 spend=-1
TICK guests=0 spend=0
REPORT mode=state
REPORT mode=top limit=1
EXIT
""", "Negative and over-range values fail safely before zero-value ticks."))
    rows.append(case("14_edge_single_ties", "boundary", """
INIT budget=1 target=999999999
BUILD id=only kind=hotel cost=0 appeal=0 capacity=1
REPORT mode=top sort=appeal limit=100
REPORT mode=stats
TICK guests=1 spend=1
ROLLBACK n=1
REPORT mode=top sort=id limit=5
EXIT
""", "Single zero-cost facility, maximal target, and one-step replay."))

    rows.append(case("15_cf_early_exits", "control_flow", """
REPORT mode=state
EXIT extra=1
INIT budget=50 target=1
BUILD id=q kind=spa cost=50 appeal=10 capacity=1
QUIT
BUILD id=late kind=hotel cost=0 appeal=0 capacity=1
""", "Guard clauses and exit validation leave the loop running until QUIT."))
    rows.append(case("16_cf_loop_branching", "control_flow", """
INIT budget=400 target=10

BUILD id=a kind=hotel cost=0 appeal=0 capacity=0
TICK guests=1 spend=1
BUILD id=b kind=spa cost=100 appeal=1000 capacity=3
TICK guests=1 spend=1
UNKNOWN command
REPORT mode=top kind=hotel limit=1
TICK guests=9 spend=2
REPORT mode=state
QUIT
REPORT mode=top
""", "Blank lines continue, branches alternate, and QUIT stops later input."))

    rows.append(case("17_err_syntax_args", "error_handling", """
INIT budget=100 target=10
BUILD
BUILD id=A kind=hotel
BUILD id=A kind=hotel cost=1 appeal=1 capacity=1 broken
BUILD id=A id=B kind=hotel cost=1 appeal=1 capacity=1
BUILD id= bad kind=hotel cost=1 appeal=1 capacity=1
BUILD id=A kind=hotel cost=1 appeal=1 capacity=1 extra=2
BUILD id=A kind=hotel cost=101 appeal=1 capacity=1
REPORT mode=top sort=bad
REPORT mode=bad
REPORT
EXIT
""", "Malformed tokens, duplicate keys, missing fields, and bad report args."))
    rows.append(case("18_err_domain_recovery", "error_handling", """
INIT budget=100 target=10
UPDATE id=missing appeal=1 capacity=1
REMOVE missing
BUILD id=A kind=hotel cost=80 appeal=10 capacity=2
BUILD id=A kind=spa cost=0 appeal=20 capacity=4
BUILD id=B kind=hotel cost=50 appeal=30 capacity=3
ROLLBACK n=5
TICK guests=1 spend=1
UPDATE id=A appeal=500 capacity=9
TICK guests=5 spend=3
REPORT mode=top
ROLLBACK n=1
REPORT mode=state
EXIT
""", "Domain failures followed by valid recovery and successful rollback."))

    rng = random.Random(7777)
    lines = ["INIT budget=900000 target=20000"]
    for index in range(64):
        lines.append("BUILD id=f%03d kind=%s cost=%d appeal=%d capacity=%d" % (
            index, ("hotel", "restaurant", "sport", "spa")[index % 4],
            rng.randint(100, 8000), rng.randint(0, 1000), rng.randint(1, 200)))
    for _ in range(300):
        lines.append("TICK guests=%d spend=%d" % (rng.randint(0, 4000), rng.randint(0, 80)))
    for index in range(100):
        lines.append("UPDATE id=f%03d appeal=%d capacity=%d" % (
            index % 64, rng.randint(0, 1000), rng.randint(0, 250)))
    for index in range(80):
        lines.append("REPORT mode=top kind=%s sort=%s limit=%d" % (
            ("all", "hotel", "sport", "spa")[index % 4],
            ("appeal", "capacity", "cost", "id")[index % 4], index % 6))
    for index in range(50):
        lines.append("REMOVE f%03d" % index)
    lines.extend(["REPORT mode=stats", "REPORT mode=state", "ROLLBACK n=30",
                  "REPORT mode=state", "EXIT"])
    rows.append(case("19_stress_scale", "stress", "\n".join(lines),
                     "Large deterministic construction, ticks, updates, and reports."))

    lines = ["INIT budget=500000 target=5000"]
    for cycle in range(50):
        fid = "c%02d" % cycle
        lines.append("BUILD id=%s kind=hotel cost=%d appeal=%d capacity=%d" % (
            fid, 100 + cycle, 100 + (cycle * 37) % 800, 2 + cycle % 17))
        lines.append("UPDATE id=%s appeal=%d capacity=%d" % (
            fid, (cycle * 91) % 1001, 1 + cycle % 40))
        lines.append("TICK guests=%d spend=%d" % (10 + cycle, 3 + cycle % 13))
        lines.append("REPORT mode=top kind=all sort=appeal limit=2")
        lines.append("ROLLBACK n=1")
        if cycle % 2 == 0:
            lines.append("REMOVE %s" % fid)
        lines.append("ROLLBACK n=%d" % (0 if cycle % 3 else 2))
        lines.append("REPORT mode=state")
    lines.extend(["REPORT mode=stats", "REPORT mode=top sort=id limit=5", "EXIT"])
    rows.append(case("20_stress_adversarial_churn", "stress", "\n".join(lines),
                     "Interleaved create, update, remove, rollback, and query cycles."))
    return rows


def main():
    """Write all input scripts and the manifest atomically."""
    cases = build_cases()
    manifest = {
        "schema_version": "2.0", "task_id": "p134_island_resort_simulator",
        "default_timeout_ms": 2000, "float_tol": None, "cases": cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                        encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
