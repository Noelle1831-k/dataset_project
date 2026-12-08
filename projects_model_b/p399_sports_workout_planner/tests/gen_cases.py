"""Generate deterministic Model-B protocol cases and their manifest."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
SPORTS = ["RUN", "SWIM", "CYCLE", "LIFT"]
GOALS = ["ENDURANCE", "POWER", "RECOVERY"]
METRICS = ["VOLUME", "STRAIN", "SESSIONS"]
ENTRIES = []


def add_case(case_id, tag, description, lines):
    """Write one input file and register its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def handwritten_cases():
    """Create the smoke, functional, boundary, control and error cases."""
    add_case("01_smoke_basic", "smoke", "Create, log, report and exit",
             ["PLAN P1 RUN ENDURANCE 4 3", "LOG P1 3 20 30 6",
              "REPORT P1", "EXIT", "LOG P1 1 1 1 1"])
    add_case("02_smoke_workflow", "smoke", "Cross-command plan adjustment workflow",
             ["PLAN A1 LIFT POWER 6 4", "LOG A1 5 5 80 8",
              "ADJUST A1 5 ENDURANCE", "LOG A1 4 12 50 7",
              "REPORT A1", "RANK LIFT STRAIN 3", "QUIT"])
    add_case("03_func_plan", "functional", "Plan creation validation and repository growth",
             ["PLAN ALPHA RUN ENDURANCE 4 3", "PLAN bravo SWIM POWER 6 5",
              "PLAN ALPHA RUN POWER 2 2", "PLAN CHARLIE CYCLE RECOVERY 2 2",
              "PLAN DELTA LIFT ENDURANCE 12 14",
              "PLAN ECHO ROWING POWER 3 3", "RANK RUN VOLUME 10", "EXIT"])
    add_case("04_func_log", "functional", "Session accumulation and high-strain alert",
             ["PLAN F1 RUN ENDURANCE 2 4", "LOG F1 2 10 20 5",
              "LOG F1 3 5 40 10", "LOG F1 1 1 0 1", "REPORT F1",
              "LOG F1 4 8 25 7", "RANK RUN STRAIN 4", "EXIT"])
    add_case("05_func_adjust", "functional", "Adjustment capacity checks and undo",
             ["PLAN G1 CYCLE POWER 3 5", "LOG G1 2 10 30 4",
              "LOG G1 3 8 25 5", "LOG G1 4 6 20 6", "LOG G1 2 12 15 7",
              "ADJUST G1 2 ENDURANCE", "ADJUST G1 1 RECOVERY",
              "ADJUST G1 14 POWER", "REPORT G1", "UNDO", "REPORT G1",
              "UNDO", "REPORT G1", "EXIT"])
    add_case("06_func_report", "functional", "Empty and populated reports plus missing ID",
             ["PLAN R1 SWIM RECOVERY 2 2", "REPORT R1", "REPORT NOPE",
              "LOG R1 2 20 0 6", "LOG R1 1 15 0 9", "REPORT R1",
              "ADJUST R1 3 RECOVERY", "REPORT R1", "EXIT"])
    add_case("07_func_rank", "functional", "All ranking metrics and top-K truncation",
             ["PLAN K1 RUN ENDURANCE 4 3", "PLAN K2 RUN POWER 4 4",
              "PLAN K3 RUN RECOVERY 2 2", "PLAN K4 SWIM POWER 3 3",
              "LOG K1 2 10 20 5", "LOG K1 3 8 30 6", "LOG K2 4 9 25 7",
              "LOG K3 1 5 40 9", "LOG K4 5 10 20 4", "RANK RUN VOLUME 2",
              "RANK RUN STRAIN 10", "RANK SWIM SESSIONS 1",
              "RANK RUN DISTANCE 3", "EXIT"])
    add_case("08_func_undo", "functional", "Chained inverse operations and empty undo",
             ["PLAN U1 LIFT POWER 2 3", "LOG U1 2 5 50 8",
              "ADJUST U1 2 ENDURANCE", "LOG U1 3 4 60 9", "UNDO",
              "REPORT U1", "UNDO", "REPORT U1", "UNDO", "REPORT U1",
              "PLAN U1 RUN RECOVERY 1 1", "LOG U1 1 1 0 1", "UNDO",
              "UNDO", "UNDO", "EXIT"])
    add_case("09_func_state_cross", "functional", "Cross-plan state and mixed queries",
             ["PLAN C1 RUN POWER 3 4", "PLAN C2 RUN ENDURANCE 2 3",
              "LOG C1 2 10 50 5", "LOG C2 3 20 10 6", "LOG C1 4 5 40 7",
              "ADJUST C2 4 POWER", "RANK RUN STRAIN 3", "REPORT C2",
              "ADJUST C1 2 ENDURANCE", "LOG C1 1 1 0 1", "RANK RUN VOLUME 2",
              "UNDO", "ADJUST C1 10 RECOVERY", "REPORT C1", "EXIT"])
    add_case("10_func_sort_ties", "functional", "Descending metric and ascending ID tie-break",
             ["PLAN T3 RUN POWER 2 2", "PLAN T1 RUN POWER 2 2",
              "PLAN T2 RUN POWER 2 2", "PLAN T0 RUN POWER 2 2",
              "LOG T3 2 10 10 5", "LOG T1 2 10 10 5", "LOG T2 2 10 10 5",
              "LOG T0 2 10 10 6", "RANK RUN VOLUME 10", "RANK RUN STRAIN 3",
              "EXIT"])
    add_case("11_edge_empty", "boundary", "Blank-only and immediate exit input",
             ["", "   ", "\t", "EXIT"])
    add_case("12_edge_thresholds", "boundary", "Exact status and alert threshold sweeps",
             ["PLAN TH1199 RUN RECOVERY 1 1", "LOG TH1199 11 1 109 1",
              "REPORT TH1199", "PLAN TH1200 RUN ENDURANCE 1 1",
              "LOG TH1200 3 10 40 1", "REPORT TH1200",
              "PLAN TH2990 RUN ENDURANCE 1 1", "LOG TH2990 5 23 26 1",
              "REPORT TH2990", "PLAN TH3000 RUN POWER 1 1",
              "LOG TH3000 3 10 100 1", "REPORT TH3000",
              "PLAN TH6000 LIFT POWER 1 1", "LOG TH6000 3 5 40 10",
              "REPORT TH6000", "EXIT"])
    add_case("13_edge_zero_neg_extremes", "boundary", "Zero load, invalid negatives and maximum values",
             ["PLAN Z0 RUN RECOVERY 1 1", "LOG Z0 1 1 0 10",
              "LOG Z0 0 1 1 1", "LOG Z0 -1 2 3 4", "LOG Z0 1 -2 3 4",
              "LOG Z0 1 2 -3 4", "LOG Z0 1 2 3 -4", "REPORT Z0",
              "PLAN MAX LIFT POWER 12 14", "LOG MAX 12 100 400 10",
              "REPORT MAX", "LOG MAX 13 100 400 10", "RANK LIFT STRAIN 2",
              "EXIT"])
    add_case("14_edge_single_and_ties", "boundary", "Single-session capacity and best-session tie",
             ["PLAN E1 RUN ENDURANCE 1 1", "LOG E1 2 10 10 5",
              "LOG E1 2 10 10 9", "REPORT E1", "PLAN E2 RUN POWER 2 2",
              "LOG E2 2 10 10 5", "LOG E2 2 10 10 8", "REPORT E2",
              "RANK RUN VOLUME 10", "RANK RUN SESSIONS 1", "EXIT"])
    add_case("15_cf_early_exits", "control_flow", "Exit short-circuit with trailing input",
             ["PLAN X1 RUN POWER 2 2", "LOG X1 2 8 20 5",
              "EXIT extra", "LOG X1 1 1 1 9", "REPORT X1", "EXIT",
              "RANK RUN VOLUME 5", "PLAN LATE SWIM POWER 1 1"])
    add_case("16_cf_loop_continue_break", "control_flow", "Guard clauses, blank skips and quit",
             ["PLAN Y1 SWIM RECOVERY 3 3", "", "UNKNOWN THING",
              "LOG Y1 1 1 0 1", "LOG MISSING 2 2 2 2", "   ",
              "ADJUST Y1 2 POWER", "REPORT Y1", "RANK SWIM VOLUME 1",
              "LOG Y1 3 5 10 6", "QUIT", "REPORT Y1"])
    add_case("17_err_syntax_args", "error_handling", "Malformed tokens and arity then recovery",
             ["FOO BAR", "PLAN", "PLAN P1", "PLAN P1 RUN ENDURANCE 4",
              "PLAN P1 RUN ENDURANCE 4 3 EXTRA", "PLAN BAD-ID RUN POWER 2 2",
              "PLAN 12345678901234567 RUN POWER 2 2", "PLAN Q1 ROWING POWER 2 2",
              "PLAN Q2 RUN SPEED 2 2", "PLAN Q3 RUN POWER 0 2",
              "PLAN Q4 RUN POWER 2 15", "LOG Q4 1.5 2 3 4",
              "PLAN R1 RUN POWER 2 2", "LOG R1 2 3 4 5", "REPORT R1",
              "RANK RUN VOLUME x", "EXIT"])
    add_case("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery",
             ["LOG MISSING 2 2 2 2", "PLAN D1 RUN POWER 1 1",
              "PLAN D1 RUN POWER 2 2", "LOG D1 1 1 1 1",
              "LOG D1 2 1 1 1", "ADJUST D1 0 RECOVERY", "REPORT D1",
              "UNDO", "REPORT D1", "ADJUST D1 2 ENDURANCE",
              "LOG D1 2 2 2 2", "UNDO", "UNDO", "REPORT D1",
              "UNDO", "UNDO", "EXIT"])


def stress_scale(rng):
    """Build a 601-command scale workload with deterministic random choices."""
    lines = []
    plans = []
    for index in range(10):
        plan_id = f"SC{index:02d}"
        lines.append(
            f"PLAN {plan_id} {SPORTS[index % 4]} {GOALS[index % 3]} 12 14"
        )
        plans.append(plan_id)
    for _ in range(300):
        plan_id = rng.choice(plans)
        lines.append(
            f"LOG {plan_id} {rng.randint(1, 6)} {rng.randint(1, 30)} "
            f"{rng.randint(0, 120)} {rng.randint(1, 10)}"
        )
    for _ in range(100):
        lines.append(f"REPORT {rng.choice(plans)}")
    for _ in range(50):
        lines.append(
            f"RANK {rng.choice(SPORTS)} {rng.choice(METRICS)} {rng.randint(1, 10)}"
        )
    for _ in range(40):
        lines.append(f"ADJUST {rng.choice(plans)} 14 {rng.choice(GOALS)}")
    for _ in range(50):
        lines.append("UNDO")
    for _ in range(50):
        plan_id = rng.choice(plans)
        lines.append(f"LOG {plan_id} 2 5 10 {rng.randint(1, 8)}")
    lines.append("EXIT")
    return lines


def stress_churn(rng):
    """Build a 549-command adversarial create/log/adjust/undo/query churn."""
    lines = []
    plans = [f"CH{index:02d}" for index in range(8)]
    for index, plan_id in enumerate(plans):
        lines.append(
            f"PLAN {plan_id} {SPORTS[index % 4]} {GOALS[index % 3]} 12 14"
        )
    for _ in range(540):
        action = rng.choices(
            ["LOG", "ADJUST", "UNDO", "REPORT", "RANK", "LOG"],
            weights=[28, 13, 16, 15, 14, 14], k=1,
        )[0]
        plan_id = rng.choice(plans)
        if action == "LOG":
            lines.append(
                f"LOG {plan_id} {rng.randint(1, 5)} {rng.randint(1, 25)} "
                f"{rng.randint(0, 90)} {rng.randint(1, 10)}"
            )
        elif action == "ADJUST":
            lines.append(f"ADJUST {plan_id} {rng.randint(12, 14)} {rng.choice(GOALS)}")
        elif action == "UNDO":
            lines.append("UNDO")
        elif action == "REPORT":
            lines.append(f"REPORT {plan_id}")
        else:
            lines.append(
                f"RANK {rng.choice(SPORTS)} {rng.choice(METRICS)} {rng.randint(1, 10)}"
            )
    lines.append("EXIT")
    return lines


def main():
    """Generate every case and write the versioned manifest."""
    handwritten_cases()
    rng = random.Random(7777)
    add_case("19_stress_scale", "stress", "601 deterministic commands at scale",
             stress_scale(rng))
    add_case("20_stress_adversarial_churn", "stress", "549 interleaved churn commands",
             stress_churn(rng))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p399_sports_workout_planner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print(f"generated {len(ENTRIES)} cases")


if __name__ == "__main__":
    main()
