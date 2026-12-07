"""Deterministic case generator for the Air Combat Squadron CLI."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
CASES = HERE + "/cases"
RNG = random.Random(7777)


def put(case_id, tag, description, lines):
    """Write one input case and register its manifest record."""
    body = "\n".join(lines) + "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as stream:
        stream.write(body)
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def main():
    """Build 20 tagged inputs spanning every branch of the protocol."""
    os.makedirs(CASES, exist_ok=True)
    cases = []
    cases.append(put("01_smoke_basic", "smoke", "Deploy, report and exit.",
        ["", "DEPLOY F1 FIGHTER 90 80 30", "REPORT", "EXIT"]))
    cases.append(put("02_smoke_workflow", "smoke", "Two aircraft, engage, supply and rank.",
        ["DEPLOY F1 FIGHTER 90 80 30", "DEPLOY B1 BOMBER 70 60 20",
         "ENGAGE F1 2", "SUPPLY B1 10 15", "LEADERBOARD 2", "REPORT", "QUIT"]))
    cases.append(put("03_func_deploy_filter", "functional", "Role and status filters after deployment.",
        ["DEPLOY F1 fighter 90 80 30", "DEPLOY I1 INTERCEPTOR 60 70 25",
         "DEPLOY B1 BOMBER 40 50 15", "FILTER role=FIGHTER",
         "FILTER status=ACTIVE", "FILTER role=BOMBER status=DAMAGED", "REPORT"]))
    cases.append(put("04_func_engage_scores", "functional", "Three threat levels and score growth.",
        ["DEPLOY F1 FIGHTER 100 100 30", "ENGAGE F1 1", "ENGAGE F1 2",
         "ENGAGE F1 3", "ENGAGE F1 4", "FILTER min_score=1", "REPORT"]))
    cases.append(put("05_func_supply_caps", "functional", "Supply saturation at fuel and ammo caps.",
        ["DEPLOY S1 INTERCEPTOR 50 90 35", "SUPPLY S1 1 1", "SUPPLY S1 50 20",
         "SUPPLY S1 100 40", "FILTER status=ACTIVE", "REPORT"]))
    cases.append(put("06_func_leaderboard_ties", "functional", "Equal scores resolved by identifier.",
        ["DEPLOY C3 FIGHTER 80 100 40", "DEPLOY A1 FIGHTER 80 100 40",
         "DEPLOY B2 FIGHTER 80 100 40", "ENGAGE A1 2", "ENGAGE B2 2",
         "ENGAGE C3 2", "LEADERBOARD 6", "REPORT"]))
    cases.append(put("07_func_rollback_chain", "functional", "Full rollback chain and recovery state.",
        ["DEPLOY A1 FIGHTER 90 80 30", "DEPLOY A2 BOMBER 70 70 20",
         "ENGAGE A1 2", "SUPPLY A2 10 10", "ROLLBACK 3", "REPORT",
         "DEPLOY R1 FIGHTER 60 60 20", "ROLLBACK 1", "LEADERBOARD 2"]))
    cases.append(put("08_func_filter_combined", "functional", "Combined predicates and empty result.",
        ["DEPLOY A1 FIGHTER 80 70 20", "DEPLOY A2 FIGHTER 25 60 20",
         "DEPLOY A3 BOMBER 50 60 20", "ENGAGE A1 1", "ENGAGE A3 2",
         "FILTER role=FIGHTER status=ACTIVE min_score=100",
         "FILTER role=FIGHTER status=DAMAGED", "FILTER min_score=1000"]))
    cases.append(put("09_func_cross_state", "functional", "State survives query and supply commands.",
        ["DEPLOY X1 INTERCEPTOR 75 30 12", "ENGAGE X1 1", "SUPPLY X1 5 3",
         "FILTER min_score=100", "ENGAGE X1 2", "LEADERBOARD 1",
         "SUPPLY X1 50 20", "REPORT"]))
    cases.append(put("10_func_report_metrics", "functional", "Even median, p90 and total rollup.",
        ["DEPLOY M1 FIGHTER 90 90 30", "DEPLOY M2 INTERCEPTOR 80 90 30",
         "DEPLOY M3 BOMBER 70 90 30", "DEPLOY M4 FIGHTER 60 90 30",
         "ENGAGE M1 1", "ENGAGE M2 2", "ENGAGE M3 3", "ENGAGE M4 4", "REPORT"]))
    cases.append(put("11_edge_empty", "boundary", "Empty registry for every read-only command.",
        ["", "REPORT", "FILTER role=FIGHTER", "FILTER min_score=0",
         "LEADERBOARD 1", "ROLLBACK 1", "REPORT", "EXIT"]))
    cases.append(put("12_edge_thresholds", "boundary", "Exact hp, fuel, ammo and damage thresholds.",
        ["DEPLOY A FIGHTER 31 5 2", "DEPLOY B FIGHTER 30 5 2",
         "DEPLOY C BOMBER 1 100 40", "ENGAGE A 5", "ENGAGE B 1",
         "SUPPLY C 0 0", "SUPPLY A 0 1", "ENGAGE A 1", "REPORT"]))
    cases.append(put("13_edge_zero_neg_extremes", "boundary", "Zero supplies, negatives and cap saturation.",
        ["DEPLOY NEG FIGHTER -1 10 10", "DEPLOY ZERO FIGHTER 1 0 0",
         "SUPPLY ZERO -1 0", "SUPPLY ZERO 0 0", "ENGAGE ZERO 0",
         "ENGAGE ZERO 1", "SUPPLY ZERO 100 40", "FILTER min_score=-1", "REPORT"]))
    cases.append(put("14_edge_single_and_ties", "boundary", "Single unit and a score tie at rank one.",
        ["DEPLOY A1 FIGHTER 80 100 40", "LEADERBOARD 10", "DEPLOY B2 FIGHTER 80 100 40",
         "ENGAGE A1 1", "ENGAGE B2 1", "LEADERBOARD 2", "REPORT"]))
    cases.append(put("15_cf_early_exits", "control_flow", "EXIT stops input before trailing commands.",
        ["REPORT", "NOT_A_COMMAND", "EXIT", "DEPLOY Z FIGHTER 90 90 30", "REPORT"]))
    cases.append(put("16_cf_loop_continue_break", "control_flow", "Errors are skipped and processing resumes.",
        ["DEPLOY A FIGHTER 80 50 20", "BAD", "FILTER status=BOGUS",
         "SUPPLY A 5 5", "FILTER role=FIGHTER", "LEADERBOARD 1",
         "ROLLBACK 9", "ENGAGE A 2", "REPORT"]))
    cases.append(put("17_err_syntax_args", "error_handling", "Wrong arity for every mutating route.",
        ["DEPLOY", "DEPLOY A", "DEPLOY A FIGHTER 80 20", "ENGAGE A",
         "SUPPLY A 1", "FILTER", "LEADERBOARD", "ROLLBACK 1 2", "REPORT x", "EXIT"]))
    cases.append(put("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery.",
        ["DEPLOY R1 FIGHTER 80 20 10", "DEPLOY R1 BOMBER 50 20 10",
         "DEPLOY R2 ACE 50 20 10", "DEPLOY R3 FIGHTER 0 20 10",
         "ENGAGE GHOST 1", "ENGAGE R1 9", "ENGAGE R1 2", "ENGAGE R1 2",
         "ENGAGE R1 2", "SUPPLY R1 10 10", "ENGAGE R1 1", "ROLLBACK 1",
         "REPORT"]))
    stress = []
    tags = []
    roles = ["FIGHTER", "INTERCEPTOR", "BOMBER"]
    for index in range(48):
        ident = "S" + str(index)
        hp = 35 + (index * 7) % 85
        fuel = 20 + (index * 11) % 81
        ammo = 5 + (index * 5) % 36
        stress.append(f"DEPLOY {ident} {roles[index % 3]} {hp} {fuel} {ammo}")
    for index in range(520):
        ident = "S" + str(RNG.randrange(48))
        action = RNG.randrange(4)
        if action == 0:
            stress.append(f"ENGAGE {ident} {1 + RNG.randrange(5)}")
        elif action == 1:
            stress.append(f"SUPPLY {ident} {RNG.randrange(0, 31)} {RNG.randrange(0, 13)}")
        elif action == 2:
            stress.append(f"FILTER status={'ACTIVE' if index % 2 else 'DAMAGED'}")
        else:
            stress.append(f"LEADERBOARD {1 + RNG.randrange(8)}")
    stress.extend(["REPORT", "EXIT"])
    cases.append(put("19_stress_scale", "stress", "650 deterministic commands over 48 aircraft.", stress))
    churn = []
    for cycle in range(60):
        ident = "C" + str(cycle % 18)
        if cycle < 18:
            churn.append(f"DEPLOY {ident} {roles[cycle % 3]} {45 + cycle} 90 35")
        churn.append(f"ENGAGE {ident} {1 + cycle % 5}")
        churn.append(f"SUPPLY {ident} {cycle % 20} {cycle % 9}")
        if cycle % 3 == 0:
            churn.append("ROLLBACK 1")
        if cycle % 4 == 0:
            churn.append("FILTER role=FIGHTER")
        if cycle % 5 == 0:
            churn.append("LEADERBOARD 3")
        if cycle % 7 == 0:
            churn.append("REPORT")
    churn.extend(["ENGAGE C0 5", "ROLLBACK 9", "REPORT", "QUIT"])
    cases.append(put("20_stress_adversarial_churn", "stress", "Interleaved mutation, rollback and query cycles.", churn))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p378_air_combat_squadron",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(HERE + "/manifest.json", "w", encoding="utf-8") as stream:
        json.dump(manifest, stream, indent=2)
        stream.write("\n")
    return len(cases)


if __name__ == "__main__":
    print(main())
