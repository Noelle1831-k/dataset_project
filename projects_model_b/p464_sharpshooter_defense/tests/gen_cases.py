"""Generate the deterministic Model-B defense corpus and manifest."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, body, description):
    """Persist one newline-terminated input script and metadata entry."""
    text = "\n".join(body).strip("\n") + "\n"
    path = os.path.join(CASE_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def stress_scale():
    """Build a 500-plus command mixed scenario without exceeding capacities."""
    rows = ["INIT 9999 500"]
    lanes = [1, 2, 3, 4, 5]
    for index in range(60):
        lane = lanes[index % 5]
        rifle = ("M24", "AWM", "BARRETT")[index % 3]
        skill = 15 + (index * 7) % 86
        rows.append(f"REGISTER s{index} {lane} {rifle} {skill}")
    for index in range(120):
        lane = lanes[index % 5]
        hp = 40 + (index * 11) % 220
        speed = 1 + (index * 5) % 9
        reward = 5 + (index * 13) % 180
        rows.append(f"SPAWN e{index} {lane} {hp} {speed} {reward}")
    for index in range(60):
        rows.append(f"ENGAGE s{index} e{index}")
    for _ in range(100):
        rows.append("STEP 1")
    for round_index in range(45):
        rows.append("REPORT SUMMARY")
        rows.append("REPORT RANK 10")
        rows.append("REPORT FILTER SNIPER 0 0 score 5")
        rows.append("REPORT FILTER ENEMY 0 0 hp 5")
    rows.append("EXIT")
    return rows


def adversarial_churn():
    """Interleave registration, shots, ticking and nested rollback repairs."""
    rows = ["INIT 900 500"]
    for index in range(30):
        lane = 1 + index % 5
        rifle = ("M24", "AWM", "BARRETT")[index % 3]
        hp = 45 + (index * 17) % 160
        rows.append(f"REGISTER ch{index} {lane} {rifle} {20 + index % 60}")
        rows.append(f"SPAWN foe{index} {lane} {hp} {2 + index % 7} {10 + index}")
        rows.append(f"ENGAGE ch{index} foe{index}")
        if index % 2 == 1:
            rows.append("STEP 3")
        if index % 3 == 0:
            rows.append("ROLLBACK 1")
        if index % 5 == 0:
            rows.append("ROLLBACK 2")
        if index % 4 == 1:
            rows.append("REPORT SUMMARY")
        if index % 7 == 2:
            rows.append("REPORT RANK 2")
    rows.append("REPORT SUMMARY")
    rows.append("EXIT")
    return rows


def build_cases():
    """Declare every smoke, functional, edge, control, error and stress script."""
    add("01_smoke_basic", "smoke", [
        "INIT 500 120",
        "REGISTER alpha 1 M24 40",
        "SPAWN target1 1 60 4 25",
        "ENGAGE alpha target1",
        "REPORT SUMMARY",
        "EXIT",
    ], "Initialize, register, spawn, fire and summarize.")

    add("02_smoke_workflow", "smoke", [
        "INIT 800 150",
        "REGISTER ash 1 AWM 55",
        "REGISTER blitz 2 M24 30",
        "SPAWN drone 1 80 5 40",
        "SPAWN runner 2 45 7 20",
        "ENGAGE ash drone",
        "STEP 2",
        "REPORT RANK 2",
        "REPORT SUMMARY",
        "QUIT",
    ], "Two-lane registration, shot, advance and leaderboard.")

    add("03_func_squad_registration", "functional", [
        "INIT 600 200",
        "REGISTER m24 1 M24 25",
        "REGISTER awm 2 AWM 80",
        "REGISTER barrett 3 BARRETT 100",
        "REPORT FILTER SNIPER 0 0 ammo 3",
        "REPORT FILTER SNIPER 2 0 id 2",
        "REPORT RANK 10",
        "REPORT SUMMARY",
        "EXIT",
    ], "Exercise all rifle profiles, ammo sorting and empty scores.")

    add("04_func_shot_resolution", "functional", [
        "INIT 400 100",
        "REGISTER s1 2 AWM 40",
        "SPAWN e1 2 100 3 60",
        "ENGAGE s1 e1",
        "ENGAGE s1 e1",
        "ENGAGE s1 e1",
        "REPORT FILTER ENEMY 0 0 id 5",
        "REPORT SUMMARY",
        "EXIT",
    ], "Repeated fire reduces hp, then records a kill and reward.")

    add("05_func_wave_breach", "functional", [
        "INIT 100 40",
        "SPAWN e1 1 70 20 30",
        "SPAWN e2 2 90 30 40",
        "STEP 4",
        "STEP 1",
        "REPORT SUMMARY",
        "EXIT",
    ], "Per-tick movement and two staggered base breaches.")

    add("06_func_filter_sniper", "functional", [
        "INIT 500 100",
        "REGISTER zeta 1 M24 10",
        "REGISTER alpha 1 BARRETT 100",
        "REGISTER beta 2 AWM 50",
        "REGISTER gamma 1 M24 90",
        "SPAWN q1 1 80 4 30",
        "SPAWN q2 2 80 4 20",
        "SPAWN q3 1 80 4 30",
        "ENGAGE alpha q1",
        "ENGAGE alpha q3",
        "ENGAGE beta q2",
        "REPORT FILTER SNIPER 0 0 score 10",
        "REPORT FILTER SNIPER 1 30 id 10",
        "REPORT FILTER SNIPER 2 0 kills 10",
        "REPORT RANK 3",
        "REPORT SUMMARY",
        "EXIT",
    ], "Lane and score predicates with score-descending ordering.")

    add("07_func_filter_enemy", "functional", [
        "INIT 500 100",
        "SPAWN a 1 50 10 10",
        "SPAWN b 2 100 5 20",
        "SPAWN c 1 150 2 30",
        "SPAWN d 2 80 3 40",
        "STEP 2",
        "REPORT FILTER ENEMY 0 60 progress 5",
        "REPORT FILTER ENEMY 1 0 id 2",
        "REPORT FILTER ENEMY 2 90 hp 2",
        "REPORT SUMMARY",
        "EXIT",
    ], "Enemy hp thresholds and progress-descending scans.")

    add("08_func_rank_ties", "functional", [
        "INIT 700 100",
        "REGISTER t1 1 M24 100",
        "REGISTER t2 2 AWM 100",
        "REGISTER t3 1 BARRETT 1",
        "REGISTER t4 2 M24 1",
        "SPAWN x1 1 30 1 50",
        "SPAWN x2 2 30 1 50",
        "SPAWN x3 1 30 1 50",
        "SPAWN x4 2 30 1 50",
        "ENGAGE t1 x1",
        "ENGAGE t2 x2",
        "ENGAGE t3 x3",
        "ENGAGE t4 x4",
        "REPORT RANK 4",
        "REPORT FILTER SNIPER 0 0 score 4",
        "REPORT SUMMARY",
        "EXIT",
    ], "Equal score and kill counts fall back to ascending identifiers.")

    add("09_func_rollback_chain", "functional", [
        "INIT 600 100",
        "REGISTER rb 1 AWM 75",
        "SPAWN foe 1 90 5 45",
        "ENGAGE rb foe",
        "STEP 3",
        "REPORT SUMMARY",
        "ROLLBACK 1",
        "REPORT SUMMARY",
        "ROLLBACK 2",
        "REPORT SUMMARY",
        "ROLLBACK 1",
        "REPORT SUMMARY",
        "ROLLBACK 3",
        "EXIT",
    ], "Nested rollbacks rewind step, engagement and registration.")

    add("10_func_cross_state", "functional", [
        "INIT 900 120",
        "REGISTER a 3 M24 50",
        "REGISTER b 4 AWM 90",
        "SPAWN e1 3 55 8 25",
        "SPAWN e2 4 120 6 40",
        "ENGAGE a e1",
        "ENGAGE b e2",
        "STEP 4",
        "REPORT FILTER ENEMY 3 0 progress 5",
        "REPORT FILTER ENEMY 4 0 progress 5",
        "ROLLBACK 2",
        "ENGAGE b e2",
        "SPAWN e3 3 40 2 15",
        "STEP 2",
        "REPORT SUMMARY",
        "REPORT FILTER ENEMY 0 0 id 5",
        "EXIT",
    ], "Queries, undo, fresh mutation and continuation share state.")

    add("11_func_summary_outlier", "functional", [
        "INIT 700 100",
        "REGISTER o1 1 BARRETT 100",
        "REGISTER o2 2 M24 1",
        "REGISTER o3 3 M24 1",
        "REGISTER o4 4 AWM 1",
        "SPAWN x1 1 80 1 100",
        "SPAWN x2 2 10 1 10",
        "SPAWN x3 3 10 1 1",
        "ENGAGE o1 x1",
        "ENGAGE o2 x2",
        "ENGAGE o3 x3",
        "REPORT SUMMARY",
        "EXIT",
    ], "Median, p90, mean and outlier statistics across four scores.")

    add("12_edge_empty", "edge", [
        "INIT 1 500",
        "REPORT SUMMARY",
        "REPORT RANK 50",
        "REPORT FILTER SNIPER 0 0 id 50",
        "REPORT FILTER ENEMY 0 0 id 50",
        "ROLLBACK 1",
        "STEP 1",
        "REPORT SUMMARY",
        "EXIT",
    ], "Empty indexes, empty lists and a range-less rollback.")

    add("13_edge_thresholds", "edge", [
        "INIT 1 5",
        "REGISTER exact 1 BARRETT 100",
        "SPAWN edge 1 30 25 10",
        "ENGAGE exact edge",
        "STEP 5",
        "STEP 1",
        "INIT 1 500",
        "SPAWN speed 1 25 30 10",
        "STEP 4",
        "REPORT SUMMARY",
        "INIT 1 500",
        "REGISTER maxed 1 BARRETT 100",
        "SPAWN tough 1 300 1 1",
        "ENGAGE maxed tough",
        "REPORT FILTER ENEMY 0 216 hp 5",
        "EXIT",
    ], "Exact tick limit, range, base floor and hp threshold edges.")

    add("14_edge_zero_neg_extremes", "edge", [
        "INIT 0 0",
        "INIT 1 500",
        "REGISTER bad! 1 M24 10",
        "REGISTER neglane 0 M24 10",
        "REGISTER zero 1 M24 0",
        "REGISTER too 1 M24 101",
        "SPAWN big 5 300 30 500",
        "REGISTER max 1 BARRETT 100",
        "ENGAGE max big",
        "SPAWN edge 1 1 30 1",
        "ENGAGE max edge",
        "STEP 50",
        "REPORT FILTER SNIPER 0 0 score 5",
        "REPORT FILTER ENEMY 0 0 hp 5",
        "REPORT SUMMARY",
        "ROLLBACK 1",
        "REPORT SUMMARY",
        "EXIT",
    ], "Reject zero, negative and upper-bound violations before recovery.")

    add("15_edge_single_and_ties", "edge", [
        "INIT 50 10",
        "REGISTER only 3 M24 1",
        "REGISTER mate 3 AWM 1",
        "SPAWN solo 3 20 1 5",
        "ENGAGE only solo",
        "REPORT RANK 2",
        "REPORT FILTER SNIPER 3 0 id 2",
        "REPORT FILTER ENEMY 3 0 hp 1",
        "REPORT SUMMARY",
        "STEP 10",
        "EXIT",
    ], "One survivor, zero-score ties and a full tick budget.")

    add("16_cf_early_exits", "control_flow", [
        "INIT 300 50",
        "",
        "REGISTER x 1 M24 10",
        "",
        "EXIT",
        "REGISTER after 2 AWM 20",
    ], "Blank-line continuation and immediate early exit.")

    add("17_cf_loop_continue_break", "control_flow", [
        "INIT 400 30",
        "SPAWN fast 1 40 30 10",
        "SPAWN slow 1 70 5 15",
        "SPAWN dead 2 10 20 20",
        "REGISTER kill 2 M24 100",
        "ENGAGE kill dead",
        "STEP 4",
        "REPORT FILTER ENEMY 1 0 progress 5",
        "REPORT FILTER ENEMY 2 0 id 5",
        "STEP 30",
        "REPORT SUMMARY",
        "EXIT",
    ], "Inactive targets are skipped while breaches break tick progress.")

    add("18_err_syntax_args", "error_handling", [
        "INIT 200 20",
        "REGISTER",
        "REGISTER a 1 M24",
        "REGISTER a 9 M24 10",
        "REGISTER a 1 X 10",
        "INFO",
        "SPAWN e 1 x 4 5",
        "REPORT",
        "REPORT FOO",
        "REPORT RANK 0",
        "REPORT FILTER SNIPER 9 0 id 5",
        "REPORT FILTER WIZARD 0 0 id 5",
        "REPORT FILTER ENEMY 0 0 score 5",
        "STEP 0",
        "ROLLBACK 0",
        "EXIT",
    ], "Malformed arity, types, enums and bounds leave state untouched.")

    add("19_err_domain_recovery", "error_handling", [
        "INIT 500 20",
        "REGISTER s1 1 M24 1",
        "REGISTER s1 1 AWM 10",
        "SPAWN e1 2 40 2 20",
        "SPAWN e1 1 40 2 20",
        "ENGAGE s1 e1",
        "ENGAGE s1 ghost",
        "ENGAGE ghost e1",
        "REGISTER s2 2 M24 100",
        "ENGAGE s2 e1",
        "ENGAGE s2 e1",
        "SPAWN e2 2 300 1 20",
        "REGISTER dry 2 M24 1",
        "ENGAGE dry e2",
        "ENGAGE dry e2",
        "ENGAGE dry e2",
        "ENGAGE dry e2",
        "ENGAGE dry e2",
        "ENGAGE dry e2",
        "ENGAGE dry e2",
        "ENGAGE dry e2",
        "ENGAGE dry e2",
        "ENGAGE dry e2",
        "ENGAGE dry e2",
        "ENGAGE dry e2",
        "ENGAGE dry e2",
        "SPAWN mover 2 100 30 30",
        "STEP 2",
        "ENGAGE dry mover",
        "ENGAGE s2 mover",
        "ROLLBACK 1",
        "ENGAGE s2 mover",
        "STEP 19",
        "STEP 1",
        "ROLLBACK 100",
        "REGISTER late 5 BARRETT 100",
        "REPORT SUMMARY",
        "REPORT RANK 5",
        "EXIT",
    ], "Duplicate, lane, ammo, range and rollback errors followed by recovery.")

    add("20_stress_scale", "stress", stress_scale(),
        "Sixty defenders, one hundred twenty intruders and 500-plus commands.")

    add("21_stress_adversarial_churn", "stress", adversarial_churn(),
        "Thirty interleaved mutation and rollback repair cycles.")


def main():
    """Write all inputs and the exact version-2 manifest."""
    os.makedirs(CASE_DIR, exist_ok=True)
    build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p464_sharpshooter_defense",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    manifest_path = os.path.join(HERE, "manifest.json")
    with open(manifest_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print(f"generated {len(CASES)} cases")


if __name__ == "__main__":
    main()
