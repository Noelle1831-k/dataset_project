"""Generate the deterministic StaffMaster semantic-preservation suite."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
CASES.mkdir(parents=True, exist_ok=True)
MANIFEST = BASE / "manifest.json"


def emit(case_id, tag, lines, description, timeout=2000):
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text)
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    }


def base_cases():
    rows = []
    rows.append(emit("01_smoke_basic", "smoke", [
        "INIT 4 5000", "HIRE e1 Alice DEV 60 300 80",
        "REPORT STATS", "REPORT TOP 2", "REPORT STATE",
    ], "Initialize, hire one employee, inspect stats/ranking/state."))
    rows.append(emit("02_smoke_workflow", "smoke", [
        "INIT 5 4000", "HIRE a1 Ada DEV 70 400 85",
        "HIRE a2 Ben SALES 55 250 60", "ACT a1 train 4",
        "ACT a2 assign SALES 48", "REPORT TOP 3", "TICK 2",
        "REPORT STATE", "UNDO", "REPORT STATS",
    ], "End-to-end hire, train, assign, tick and undo workflow."))
    rows.append(emit("03_func_lifecycle", "functional", [
        "INIT 2 3000", "HIRE x1 Zoe OPS 40 200 50",
        "HIRE x2 Yan HR 65 350 70", "REPORT FILTER ALL 0 0",
        "HIRE x3 TooMany DEV 10 50 10", "FIRE x1",
        "REPORT FILTER ALL 0 0", "REPORT STATE",
    ], "Entity lifecycle with capacity pressure and ordered filtering."))
    rows.append(emit("04_func_training_funds", "functional", [
        "INIT 3 1000", "HIRE t1 Tia DEV 90 200 90",
        "ACT t1 train 2", "ACT t1 train 10", "ACT t1 train 1",
        "ACT t1 train 1", "REPORT STATS", "REPORT FILTER DEV 100 80",
    ], "Training costs, cap behavior, insufficient funds and recovery."))
    rows.append(emit("05_func_assign_scores", "functional", [
        "INIT 4 5000", "HIRE p1 Pat DEV 80 300 90",
        "HIRE p2 Quinn OPS 80 300 90", "HIRE p3 Rae SALES 80 300 90",
        "HIRE p4 Sam HR 80 300 90", "ACT p1 assign DEV 40",
        "ACT p2 assign OPS 60", "ACT p3 assign IDLE 40",
        "ACT p4 assign SUPPORT 80", "REPORT TOP 4",
        "REPORT FILTER ALL 70 80", "TICK 1", "REPORT STATS",
    ], "Task bonuses and hours penalties drive deterministic rankings."))
    rows.append(emit("06_func_tick_undo", "functional", [
        "INIT 3 6000", "HIRE h1 Hana DEV 50 150 50",
        "HIRE h2 Ivo SALES 60 250 65", "ACT h1 assign DEV 70",
        "ACT h2 assign SALES 30", "REPORT STATS", "TICK 1",
        "REPORT STATS", "TICK 3", "REPORT STATE", "UNDO",
        "REPORT STATS",
    ], "Multi-week payroll simulation and one-step tick rollback."))
    rows.append(emit("07_func_undo_chain", "functional", [
        "INIT 4 5000", "HIRE u1 Uma DEV 70 250 80",
        "HIRE u2 Vic OPS 60 220 70", "ACT u2 feedback 10",
        "FIRE u1", "UNDO", "UNDO", "UNDO", "UNDO", "UNDO",
        "REPORT STATE", "REPORT FILTER ALL 0 0",
    ], "Deep undo stack replay and empty-history error path."))
    rows.append(emit("08_func_ranking_ties", "functional", [
        "INIT 5 5000", "HIRE z9 Zed DEV 80 300 80",
        "HIRE b2 Bia DEV 80 300 80", "HIRE a5 Aya DEV 80 300 80",
        "HIRE m1 Mia DEV 80 300 80", "REPORT TOP 2",
        "REPORT TOP 10", "ACT z9 assign DEV 40", "REPORT TOP 2",
        "REPORT STATS",
    ], "Equal scores must tie-break by ascending identifier."))
    rows.append(emit("09_func_filter_scan", "functional", [
        "INIT 6 7000", "HIRE d1 DevA DEV 82 400 75",
        "HIRE d2 DevB DEV 45 200 90", "HIRE s1 SalA SALES 78 300 55",
        "HIRE s2 SalB SALES 66 300 92", "HIRE o1 OpsA OPS 90 500 88",
        "REPORT FILTER DEV 0 0", "REPORT FILTER ALL 50 50",
        "REPORT FILTER SALES 70 90", "REPORT FILTER ALL 100 100",
        "REPORT TOP 6",
    ], "Role, minimum-skill and minimum-morale predicate combinations."))
    rows.append(emit("10_func_stats_roles", "functional", [
        "INIT 6 9000", "HIRE a Ann DEV 55 220 65",
        "HIRE b Bob DEV 65 330 75", "HIRE c Cid SALES 75 440 85",
        "HIRE d Dot HR 85 550 95", "REPORT STATS",
        "REPORT TOP 3", "REPORT FILTER HR 0 0", "REPORT STATE",
    ], "Aggregate averages, payroll and top-role calculations."))
    rows.append(emit("11_edge_empty", "boundary", [
        "", "   ", "\t", "  ", "",
    ], "Blank and whitespace-only input must produce no output."))
    rows.append(emit("12_edge_thresholds", "boundary", [
        "INIT 2 1000000", "HIRE min Min DEV 0 1 0",
        "HIRE max Max SALES 100 5000 100", "REPORT TOP 2",
        "ACT min feedback 20", "ACT max feedback -20",
        "ACT min train 20", "ACT max train 20",
        "REPORT FILTER ALL 0 0", "REPORT FILTER ALL 0 80",
        "REPORT FILTER ALL 100 100", "REPORT STATS",
    ], "Exact endpoint sweeps for ranges, comparisons and clamping."))
    rows.append(emit("13_edge_zero_neg", "boundary", [
        "INIT 2 3000", "HIRE n1 Neg DEV 5 10 10",
        "ACT n1 feedback -20", "ACT n1 feedback -20",
        "ACT n1 assign DEV 80", "REPORT TOP 1", "TICK 1",
        "REPORT STATE", "FIRE n1", "UNDO", "REPORT STATS",
    ], "Zero floors, signed feedback and extreme assignment hours."))
    rows.append(emit("14_edge_single_ties", "boundary", [
        "INIT 1 1000", "HIRE only Solo OPS 50 50 50",
        "REPORT TOP 5", "ACT only assign IDLE 1",
        "REPORT TOP 5", "ACT only feedback 20", "REPORT STATS",
        "REPORT STATE",
    ], "Single-row state and k larger than the population."))
    rows.append(emit("15_cf_early_exits", "control_flow", [
        "", "STATS", "INIT 3 3000", "HIRE", "HIRE e1 Eve DEV 70 100 80",
        "REPORT NOPE", "REPORT TOP 0", "REPORT TOP 2",
        "REPORT FILTER DEV 0 0", "QUIT", "REPORT STATE",
    ], "Guard clauses, early errors and QUIT short-circuiting."))
    rows.append(emit("16_cf_loop_churn", "control_flow", [
        "INIT 6 5000",
        "HIRE c0 C0 DEV 30 100 30", "HIRE c1 C1 DEV 40 100 40",
        "HIRE c2 C2 SALES 50 100 50", "HIRE c3 C3 SALES 60 100 60",
        "HIRE c4 C4 OPS 70 100 70", "HIRE c5 C5 HR 80 100 80",
        "REPORT FILTER DEV 0 0", "REPORT FILTER SALES 0 0",
        "REPORT TOP 6", "REPORT STATS", "TICK 3",
        "REPORT STATS", "REPORT FILTER DEV 0 0",
        "REPORT TOP 3", "REPORT STATE",
    ], "Alternating branches and repeated scans across a ticking loop."))
    rows.append(emit("17_err_syntax_args", "error_handling", [
        "INIT 3 1000", "HIRE", "HIRE e1 Ann DEV 70 100 80",
        "HIRE e1 Dup DEV 10 10 10", "ACT e1", "ACT e1 dance 1",
        "ACT ghost train 1", "FIRE ghost", "TICK 0", "TICK x",
        "HIRE e2 Bad MAGIC 10 10 10", "REPORT TOP",
        "REPORT FILTER ALL 0", "REPORT STATE", "TICK 1",
        "REPORT STATS",
    ], "Malformed arity/type/command errors followed by valid recovery."))
    rows.append(emit("18_err_domain_recovery", "error_handling", [
        "INIT 0 100", "INIT 3 -1", "INIT x 10", "INIT 2 0",
        "HIRE e.1 Dot DEV 50 100 50", "HIRE e0 Ok DEV 50 100 50",
        "HIRE e5 Eve DEV 50 100 50", "HIRE e0 Again DEV 50 100 50",
        "ACT e0 assign FLY 40", "ACT e0 assign DEV 0",
        "ACT e0 train 21", "ACT e0 feedback -21",
        "TICK 1", "REPORT STATE", "INIT 2 1000",
        "HIRE ok Good DEV 50 100 50", "REPORT STATS",
    ], "Domain/range/funds failures stay atomic and permit reset recovery."))
    return rows


def stress_cases():
    rng = random.Random(2026)
    roles = ["DEV", "OPS", "SALES", "HR"]
    tasks = ["IDLE", "DEV", "OPS", "SALES", "SUPPORT", "HR"]
    lines = ["INIT 200 1000000"]
    for i in range(180):
        eid = "e%03d" % i
        role = roles[i % 4]
        skill = (i * 17) % 101
        salary = 100 + (i * 23) % 201
        morale = 20 + (i * 29) % 81
        lines.append("HIRE %s N%s %s %d %d %d" % (eid, i, role, skill, salary, morale))
    for i in range(230):
        eid = "e%03d" % rng.randrange(180)
        pick = rng.randrange(3)
        if pick == 0:
            lines.append("ACT %s train %d" % (eid, rng.randint(1, 10)))
        elif pick == 1:
            lines.append("ACT %s feedback %d" % (eid, rng.randint(-10, 10)))
        else:
            lines.append("ACT %s assign %s %d" % (
                eid, tasks[rng.randrange(len(tasks))], rng.randint(1, 80)))
    for _ in range(50):
        lines.append("REPORT TOP %d" % rng.randint(1, 20))
    for _ in range(15):
        lines.append("TICK 1")
    for _ in range(20):
        lines.append("UNDO")
    for _ in range(50):
        mode = rng.randrange(4)
        if mode == 0:
            lines.append("REPORT STATS")
        elif mode == 1:
            lines.append("REPORT STATE")
        elif mode == 2:
            lines.append("REPORT FILTER %s 0 0" % roles[rng.randrange(4)])
        else:
            lines.append("REPORT TOP 5")
    return [emit("19_stress_scale", "stress", lines,
                 "Large deterministic workforce with mixed mutations and reports.", 3000)]


def churn_case():
    rng = random.Random(2026)
    roles = ["DEV", "OPS", "SALES", "HR"]
    tasks = ["IDLE", "DEV", "OPS", "SALES", "SUPPORT", "HR"]
    lines = ["INIT 100 500000"]
    for i in range(70):
        lines.append("HIRE c%03d C%d %s %d %d %d" % (
            i, i, roles[i % 4], (i * 13) % 101,
            80 + (i * 19) % 180, 25 + (i * 7) % 76))
    ids = ["c%03d" % i for i in range(130)]
    for _ in range(480):
        choice = rng.randrange(100)
        cid = ids[rng.randrange(len(ids))]
        if choice < 18:
            i = rng.randrange(130)
            lines.append("HIRE c%03d X%d %s %d %d %d" % (
                i, i, roles[rng.randrange(4)], rng.randint(0, 100),
                rng.randint(80, 300), rng.randint(0, 100)))
        elif choice < 48:
            kind = rng.randrange(3)
            if kind == 0:
                lines.append("ACT %s train %d" % (cid, rng.randint(1, 8)))
            elif kind == 1:
                lines.append("ACT %s feedback %d" % (cid, rng.randint(-15, 15)))
            else:
                lines.append("ACT %s assign %s %d" % (
                    cid, tasks[rng.randrange(len(tasks))], rng.randint(1, 80)))
        elif choice < 58:
            lines.append("FIRE %s" % cid)
        elif choice < 70:
            lines.append("UNDO")
        elif choice < 76:
            lines.append("TICK 1")
        elif choice < 88:
            lines.append("REPORT TOP %d" % rng.randint(1, 12))
        elif choice < 96:
            lines.append("REPORT FILTER %s %d %d" % (
                roles[rng.randrange(4)], rng.randint(0, 100), rng.randint(0, 100)))
        elif choice < 99:
            lines.append("REPORT STATS")
        else:
            lines.append("REPORT STATE")
    return [emit("20_stress_adversarial_churn", "stress", lines,
                 "Interleaved hires, updates, fires, undos, queries and ticks.", 3000)]


def main():
    rows = base_cases() + stress_cases() + churn_case()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p274_staffmaster",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": rows,
    }
    MANIFEST.write_text(json.dumps(manifest, indent=2) + "\n")
    print("generated %d cases" % len(rows))


if __name__ == "__main__":
    main()
