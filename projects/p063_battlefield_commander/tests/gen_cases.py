"""Generate the deterministic semantic-preservation suite for p063."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
RNG = random.Random(2026)
CASES = []


def add(case_id, tag, lines, description):
    if isinstance(lines, list):
        text = "\n".join(lines)
        if text and not text.endswith("\n"):
            text += "\n"
    else:
        text = lines
    CASES.append({
        "id": case_id, "tag": tag, "text": text, "description": description,
    })


add("01_smoke_basic", "smoke", [
    "INIT 5000 2000 70",
    "RECRUIT alpha INF 40 30 600 0",
    "STATS",
    "QUERY unit alpha",
    "TOP 3",
    "QUIT",
], "Initialize, recruit one unit, inspect state and ranking.")

add("02_smoke_workflow", "smoke", [
    "INIT 8000 4000 60",
    "RECRUIT inf1 INF 45 35 800 1",
    "RECRUIT cav1 CAV 55 25 500 2",
    "MOVE cav1 1",
    "QUERY sector 1",
    "ENGAGE 1 500",
    "STATS",
    "QUERY list",
    "TOP 2",
    "UNDO",
    "STATS",
    "QUIT",
], "Complete recruit-move-engage-query-undo workflow.")

add("03_func_recruit_costs", "functional", [
    "INIT 1000 50 50",
    "RECRUIT alpha INF 10 10 300 0",
    "RECRUIT beta CAV 20 15 1000 3",
    "RECRUIT gamma ARC 100 100 10000 8",
    "STATS",
    "QUERY unit alpha",
], "Exercise exact recruitment costs and resource rejection.")

add("04_func_move_costs", "functional", [
    "INIT 5000 1000 60",
    "RECRUIT alpha INF 30 30 600 0",
    "RECRUIT beta CAV 40 20 1200 8",
    "MOVE alpha 3",
    "MOVE beta 4",
    "MOVE alpha 3",
    "MOVE ghost 2",
    "QUERY sector 3",
    "STATS",
], "Exercise distance-based supply costs and relocation.")

add("05_func_engage_victory", "functional", [
    "INIT 5000 2000 80",
    "RECRUIT hill1 INF 50 40 1000 2",
    "RECRUIT hill2 ARC 65 25 400 2",
    "ENGAGE 2 5000",
    "QUERY sector 2",
    "STATS",
], "Hill terrain victory with proportional casualties and rewards.")

add("06_func_engage_defeat", "functional", [
    "INIT 5000 2000 30",
    "RECRUIT scout INF 10 10 500 0",
    "ENGAGE 0 5000",
    "QUERY unit scout",
    "STATS",
    "RECRUIT backup CAV 30 20 250 4",
    "ENGAGE 4 1",
], "Defeat penalty, morale floor behavior and later recovery.")

add("07_func_undo_replay", "functional", [
    "INIT 4000 3000 60",
    "RECRUIT alpha INF 30 20 500 0",
    "MOVE alpha 2",
    "ENGAGE 2 1200",
    "UNDO 2",
    "QUERY unit alpha",
    "STATS",
    "UNDO 1",
    "STATS",
    "UNDO 5",
], "Multi-step snapshot replay and exhausted history.")

add("08_func_query_modes", "functional", [
    "INIT 9000 5000 55",
    "RECRUIT zeta ARC 50 25 300 7",
    "RECRUIT alpha INF 20 40 700 7",
    "RECRUIT mid CAV 35 30 450 4",
    "QUERY unit mid",
    "QUERY sector 7",
    "QUERY kind CAV",
    "QUERY list",
], "All query modes with ordering and sector aggregation.")

add("09_func_ranking_ties", "functional", [
    "INIT 9000 5000 70",
    "RECRUIT a INF 30 30 500 1",
    "RECRUIT b INF 30 30 500 1",
    "RECRUIT c ARC 80 20 200 2",
    "RECRUIT d CAV 50 40 800 8",
    "TOP 10",
    "TOP 2",
    "TOP 0",
], "Power ranking with deterministic identifier tie-breaks.")

add("10_func_stats_aggregation", "functional", [
    "INIT 10000 6000 65",
    "RECRUIT a INF 10 9 100 0",
    "RECRUIT b INF 20 30 200 1",
    "RECRUIT c CAV 40 50 300 2",
    "STATS",
    "ENGAGE 2 100",
    "STATS",
], "Average attack, lower median defense and strongest-unit report.")

add("11_edge_empty", "boundary", "\n \n\t\n", "Empty and whitespace-only stdin is a no-op.")

add("12_edge_thresholds", "boundary", [
    "INIT 5000 2000 60",
    "RECRUIT exact INF 50 50 1000 0",
    "ENGAGE 0 16500",
    "INIT 5000 2000 60",
    "RECRUIT exact INF 50 50 1000 0",
    "ENGAGE 0 16501",
    "INIT 0 0 100",
    "RECRUIT min INF 1 1 1 0",
    "INIT 1000000 1000000 100",
    "RECRUIT tiny INF 1 1 1 0",
    "MOVE tiny 8",
], "Exact power equality, one-unit boundary and cost edges.")

add("13_edge_zero_neg_extremes", "boundary", [
    "INIT 0 0 0",
    "RECRUIT zero INF 50 50 1000 0",
    "INIT -1 10 50",
    "INIT 1000000 1000000 0",
    "RECRUIT max INF 100 100 10000 8",
    "QUERY unit max",
    "STATS",
], "Zero resources, negative syntax and maximum accepted values.")

add("14_edge_single_and_ties", "boundary", [
    "INIT 3000 1000 50",
    "RECRUIT solo CAV 25 25 500 3",
    "TOP 1",
    "QUERY list",
    "STATS",
    "UNDO",
    "QUERY list",
], "Single-entity median, ranking and undo-to-empty behavior.")

add("15_cf_early_exits", "control_flow", [
    "RECRUIT early INF 1 1 1 0",
    "INIT 1 2",
    "INIT 1000 500 50",
    "RECRUIT a INF 10 10 100 0",
    "RECRUIT a INF 10 10 100 0",
    "RECRUIT b BAD 10 10 100 9",
    "MOVE b 1",
    "ENGAGE 1 10",
    "QUERY unit missing",
    "STATS",
], "Guard clauses and early returns across invalid domain branches.")

add("16_cf_loop_continue_break", "control_flow", [
    "INIT 12000 8000 70",
    "RECRUIT a INF 30 20 400 6",
    "RECRUIT b CAV 30 20 400 6",
    "RECRUIT c ARC 30 20 400 6",
    "RECRUIT d INF 60 40 900 0",
    "ENGAGE 6 4000",
    "QUERY list",
    "QUERY sector 6",
    "TOP 2",
    "ENGAGE 6 30000",
    "QUERY list",
    "STATS",
    "UNDO 3",
    "STATS",
], "Filtered list iteration, casualty removal and repeated battles.")

add("17_err_syntax_args", "error_handling", [
    "BOGUS",
    "INIT 1 2",
    "INIT 1 2 3 4",
    "INIT a b c",
    "RECRUIT",
    "RECRUIT a INF 0 10 100 0",
    "RECRUIT Bad INF 10 10 100 0",
    "RECRUIT a XYZ 10 10 100 0",
    "MOVE",
    "UNDO x",
    "MOVE a 9",
    "ENGAGE 0 0",
    "QUERY",
    "QUERY unit",
    "QUERY unit bad!",
    "QUERY mood x",
    "STATS x",
    "TOP -1",
    "TOP 101",
    "QUIT now",
    "INIT 1000 500 50",
    "STATS",
], "Malformed command and argument recovery without state corruption.")

add("18_err_domain_recovery", "error_handling", [
    "INIT 600 100 40",
    "RECRUIT a INF 20 20 400 0",
    "RECRUIT a CAV 20 20 400 0",
    "RECRUIT b INF 100 100 10000 0",
    "MOVE ghost 2",
    "ENGAGE 1 100",
    "QUERY unit ghost",
    "TOP 3",
    "RECRUIT c CAV 30 15 500 1",
    "MOVE c 2",
    "ENGAGE 2 300",
    "UNDO 1",
    "QUERY unit c",
    "STATS",
], "Domain errors followed by valid recovery and undo.")

stress1 = ["INIT 1000000 1000000 80"]
ids = []
kinds = ["INF", "CAV", "ARC"]
for i in range(620):
    roll = RNG.randrange(100)
    if not ids or roll < 8:
        unit_id = "s" + str(len(ids) + 1)
        ids.append(unit_id)
        kind = kinds[RNG.randrange(3)]
        stress1.append("RECRUIT " + unit_id + " " + kind + " " +
                       str(RNG.randrange(5, 81)) + " " +
                       str(RNG.randrange(5, 61)) + " " +
                       str(RNG.randrange(50, 1501)) + " " +
                       str(RNG.randrange(9)))
    elif roll < 30:
        stress1.append("MOVE " + ids[RNG.randrange(len(ids))] + " " +
                       str(RNG.randrange(9)))
    elif roll < 52:
        stress1.append("ENGAGE " + str(RNG.randrange(9)) + " " +
                       str(RNG.randrange(200, 18001)))
    elif roll < 61:
        stress1.append("UNDO " + str(RNG.randrange(1, 4)))
    elif roll < 74:
        mode = RNG.randrange(4)
        if mode == 0:
            stress1.append("QUERY list")
        elif mode == 1:
            stress1.append("QUERY sector " + str(RNG.randrange(9)))
        elif mode == 2:
            stress1.append("QUERY kind " + kinds[RNG.randrange(3)])
        else:
            stress1.append("QUERY unit " + ids[RNG.randrange(len(ids))])
    elif roll < 84:
        stress1.append("TOP " + str(RNG.randrange(15)))
    elif roll < 94:
        stress1.append("STATS")
    elif roll < 97:
        stress1.append("ENGAGE " + str(RNG.randrange(9)) + " 0")
    else:
        stress1.append("RECRUIT " + ids[RNG.randrange(len(ids))] + " INF 1 1 1 0")
add("19_stress_scale", "stress", stress1, "620 deterministic mixed-scale commands.")

stress2 = ["INIT 20000 12000 70"]
churn_ids = []
for i in range(560):
    unit_id = "u" + str(i % 9)
    if unit_id not in churn_ids:
        churn_ids.append(unit_id)
    phase = i % 10
    if phase in (0, 1):
        stress2.append("RECRUIT " + unit_id + " " + kinds[i % 3] + " " +
                       str(20 + (i % 45)) + " " + str(15 + (i % 30)) + " " +
                       str(200 + (i % 7) * 90) + " " + str(i % 9))
    elif phase in (2, 3):
        stress2.append("MOVE " + churn_ids[(i // 2) % len(churn_ids)] + " " + str(i % 9))
    elif phase == 4:
        stress2.append("ENGAGE " + str(i % 9) + " " + str(500 + (i % 11) * 170))
    elif phase == 5:
        stress2.append("UNDO")
    elif phase == 6:
        stress2.append("QUERY sector " + str(i % 9))
    elif phase == 7:
        stress2.append("TOP " + str(1 + i % 8))
    elif phase == 8:
        stress2.append("STATS")
    else:
        stress2.append("ENGAGE " + str((i + 4) % 9) + " " + str(4000 + (i % 13) * 300))
add("20_stress_adversarial_churn", "stress", stress2,
    "560 interleaved recruit/move/engage/undo/query commands.")


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        in_name = case["id"] + ".in"
        out_name = case["id"] + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p063_battlefield_commander",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(manifest_cases), "cases")


if __name__ == "__main__":
    main()
