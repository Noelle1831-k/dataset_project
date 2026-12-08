"""Generate the deterministic 20-case tactical battle acceptance suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES = ROOT / "tests" / "cases"
CASES.mkdir(parents=True, exist_ok=True)


def deploy(uid, side, kind, x, y, hp=100, atk=20, unit_range=2):
    return (f"DEPLOY id={uid} side={side} kind={kind} x={x} y={y} "
            f"hp={hp} atk={atk} range={unit_range}")


def write_case(case_id, tag, description, lines, timeout_ms=2000):
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": timeout_ms,
        "description": description,
    }


cases = []
cases.append(write_case(
    "01_smoke_basic", "smoke", "Initialize a board, deploy one unit, and inspect it.",
    ["INIT width=8 height=6", deploy("U1", "blue", "infantry", 0, 0, 100, 24, 2),
     "REPORT mode=units", "REPORT mode=stats", "EXIT"]))
cases.append(write_case(
    "02_smoke_workflow", "smoke", "Move, strike, score, and summarize a short battle.",
    ["INIT width=12 height=10", deploy("U1", "blue", "infantry", 1, 1, 120, 30, 3),
     deploy("U2", "red", "cavalry", 4, 1, 100, 20, 1),
     "MOVE id=U1 x=2 y=1", "STRIKE id=U1 target=U2",
     "REPORT mode=leaderboard", "REPORT mode=stats", "EXIT"]))
cases.append(write_case(
    "03_func_deploy_reports", "functional", "Deploy three kinds and enumerate every unit.",
    ["INIT width=10 height=10", deploy("INF", "blue", "infantry", 0, 0),
     deploy("CAV", "red", "cavalry", 9, 9, 80, 18, 1),
     deploy("ART", "blue", "artillery", 0, 9, 60, 35, 5),
     "REPORT mode=units", "REPORT mode=leaderboard", "EXIT"]))

move_lines = ["INIT width=10 height=10",
              deploy("C1", "blue", "cavalry", 1, 1, 80, 15, 1),
              "MOVE id=C1 x=5 y=1", "MOVE id=C1 x=5 y=5",
              "MOVE id=C1 x=5 y=7", "MOVE id=C1 x=8 y=7",
              "REPORT mode=units", "EXIT"]
cases.append(write_case(
    "04_func_movement", "functional", "Cavalry movement allowances and successive positions.",
    move_lines))

strike_lines = ["INIT width=9 height=9",
                deploy("A", "blue", "artillery", 0, 0, 50, 40, 5),
                deploy("B", "red", "infantry", 1, 1, 60, 10, 1),
                "STRIKE id=A target=B", "STRIKE id=A target=B",
                "REPORT mode=units", "REPORT mode=leaderboard",
                "REPORT mode=stats", "EXIT"]
cases.append(write_case(
    "05_func_strike_kill", "functional", "Two ranged strikes produce damage and then a kill.",
    strike_lines))

cases.append(write_case(
    "06_func_rollback_chain", "functional", "Nested rollback restores unit and score state.",
    ["INIT width=8 height=8", deploy("R1", "blue", "infantry", 1, 1, 100, 25, 2),
     deploy("R2", "red", "infantry", 2, 1, 50, 10, 1),
     "MOVE id=R1 x=2 y=2", "STRIKE id=R1 target=R2",
     "ROLLBACK steps=2", "REPORT mode=units", "REPORT mode=leaderboard",
     "ROLLBACK steps=1", "REPORT mode=units", "EXIT"]))
cases.append(write_case(
    "07_func_leaderboard", "functional", "Leaderboard order and limit handling.",
    ["INIT width=7 height=7", deploy("BL", "blue", "infantry", 0, 0, 100, 50, 3),
     deploy("RD", "red", "cavalry", 2, 0, 30, 10, 2),
     "STRIKE id=BL target=RD", "REPORT mode=leaderboard limit=2",
     "REPORT mode=leaderboard limit=1", "EXIT"]))
cases.append(write_case(
    "08_func_stats_rollup", "functional", "Mean, median, percentile, and outlier rollup.",
    ["INIT width=12 height=12",
     deploy("H100", "blue", "infantry", 0, 0, 100, 10, 1),
     deploy("H050", "red", "infantry", 1, 0, 50, 10, 1),
     deploy("H001", "blue", "cavalry", 2, 0, 1, 10, 1),
     deploy("H200", "red", "artillery", 3, 0, 200, 10, 1),
     "REPORT mode=stats", "EXIT"]))

filter_lines = ["INIT width=12 height=12",
                deploy("I1", "blue", "infantry", 0, 0, 120, 25, 2),
                deploy("I2", "blue", "infantry", 1, 0, 80, 35, 1),
                deploy("I3", "red", "infantry", 2, 0, 60, 15, 3),
                deploy("C1", "blue", "cavalry", 3, 0, 140, 20, 1),
                "REPORT mode=units side=blue status=active kind=infantry minhp=70 maxhp=150 sort=hp_desc limit=2",
                "REPORT mode=units sort=atk_desc limit=3",
                "STRIKE id=I2 target=I3",
                "STRIKE id=I3 target=I2",
                "REPORT mode=units status=dead sort=hp_asc",
                "EXIT"]
cases.append(write_case(
    "09_func_filter_sort", "functional", "Predicate filters, multi-key sorting, and top-K limits.",
    filter_lines))

cases.append(write_case(
    "10_func_cross_state", "functional", "State survives queries and a partial journal replay.",
    ["INIT width=9 height=9", deploy("X", "blue", "cavalry", 1, 1, 90, 22, 2),
     deploy("Y", "red", "artillery", 3, 1, 70, 18, 4),
     "MOVE id=X x=2 y=1", "STRIKE id=X target=Y", "ROLLBACK steps=1",
     deploy("Z", "blue", "infantry", 8, 8, 44, 12, 1),
     "REPORT mode=units sort=id_asc", "STRIKE id=Z target=Y",
     "REPORT mode=stats", "REPORT mode=leaderboard limit=1", "EXIT"]))

cases.append(write_case(
    "11_edge_empty", "boundary", "Empty-board reports, impossible rollback, and duplicate init.",
    ["INIT width=1 height=1", "REPORT mode=units", "REPORT mode=leaderboard limit=2",
     "REPORT mode=stats", "ROLLBACK", "INIT width=2 height=2", "REPORT mode=units"]))
cases.append(write_case(
    "12_edge_thresholds", "boundary", "Exact movement, range, and damage thresholds.",
    ["INIT width=10 height=10",
     deploy("T1", "blue", "infantry", 4, 4, 20, 10, 2),
     deploy("T2", "red", "infantry", 5, 4, 15, 10, 2),
     "MOVE id=T1 x=6 y=4", "MOVE id=T1 x=6 y=5",
     "STRIKE id=T1 target=T2", "MOVE id=T1 x=8 y=5",
     "STRIKE id=T1 target=T2", "REPORT mode=units sort=hp_asc",
     "REPORT mode=stats", "EXIT"]))
cases.append(write_case(
    "13_edge_zero_neg_extremes", "boundary", "Negative coordinates, zero HP, and integer extremes.",
    ["INIT width=5 height=5",
     deploy("N1", "blue", "infantry", -1, 0, 100, 10, 1),
     deploy("N2", "blue", "infantry", 5, 5, 100, 10, 1),
     deploy("N3", "blue", "infantry", 0, 0, 999, 999, 20),
     deploy("N4", "red", "artillery", 4, 4, 2, 1, 20),
     deploy("Z1", "blue", "infantry", 2, 2, 0, 10, 1),
     deploy("Z2", "blue", "infantry", 2, 2, 100, 100, 0),
     deploy("N3", "blue", "infantry", 3, 3, 1, 1, 1),
     deploy("O1", "red", "infantry", 0, 0, 1, 1, 1),
     "MOVE id=N3 x=1 y=1", "STRIKE id=N3 target=N4",
     "ROLLBACK steps=0", "ROLLBACK steps=101", "REPORT mode=stats", "EXIT"]))
cases.append(write_case(
    "14_edge_single_and_ties", "boundary", "Single-representative percentiles and score/HP ties.",
    ["INIT width=6 height=6",
     deploy("A", "blue", "infantry", 0, 0, 100, 10, 1),
     deploy("B", "red", "infantry", 5, 5, 100, 10, 1),
     "REPORT mode=leaderboard", "REPORT mode=stats",
     deploy("AA", "blue", "cavalry", 0, 5, 50, 10, 1),
     deploy("BB", "red", "artillery", 5, 0, 50, 10, 1),
     "REPORT mode=units sort=hp_desc", "REPORT mode=stats", "EXIT"]))

cases.append(write_case(
    "15_cf_early_exits", "control_flow", "Guard failures before init and a real EXIT short-circuit.",
    ["REPORT mode=stats", "", "ROLLBACK steps=1", "EXIT ignored=1", "",
     "INIT width=4 height=4", "REPORT mode=units", "EXIT",
     "REPORT mode=stats", deploy("NEVER", "blue", "infantry", 0, 0)]))
cases.append(write_case(
    "16_cf_loop_continue_break", "control_flow", "Blank-line continues, alternating guards, and recovery.",
    ["", "INIT width=6 height=6", "",
     deploy("L1", "blue", "infantry", 0, 0, 100, 20, 2),
     "MOVE id=L1 x=9 y=9", "MOVE id=L1 x=2 y=0",
     deploy("L2", "red", "infantry", 3, 0, 60, 20, 1),
     "MOVE id=L2 x=2 y=0", "STRIKE id=L1 target=L2",
     "STRIKE id=L2 target=L1", "STRIKE id=L1 target=L2",
     "ROLLBACK steps=2", "REPORT mode=units", "",
     "REPORT mode=stats", "EXIT"]))

cases.append(write_case(
    "17_err_syntax_args", "error_handling", "Malformed grammar and argument errors recover inline.",
    ["init width=5 height=5", "INIT width=5 height=5 width=6", "INIT width:5",
     "HELLO", "INIT width=5 height=5",
     "DEPLOY id=U1 side=blue kind=infantry x=0 y=0 hp=10 atk=3 range=1 extra=1",
     "DEPLOY id=U2 side=BLUE kind=infantry x=1 y=0 hp=10 atk=3 range=1",
     "MOVE id= x=0 y=0", "STRIKE id=U1", "REPORT mode=stats junk=1",
     "REPORT mode=unknown", "EXIT trailing=1",
     deploy("U3", "blue", "cavalry", 2, 2), "MOVE id=U3 x=3 y=2",
     "REPORT mode=units sort=id_asc", "EXIT"]))

cases.append(write_case(
    "18_err_domain_recovery", "error_handling", "Domain conflicts followed by valid recovery operations.",
    ["INIT width=5 height=5", "ROLLBACK", deploy("A", "blue", "infantry", 0, 0, 50, 20, 2),
     deploy("A", "red", "infantry", 1, 0), deploy("B", "red", "infantry", 0, 0),
     "MOVE id=GHOST x=0 y=1", "REPORT mode=units side=green",
     "REPORT mode=units minhp=80 maxhp=20", "REPORT mode=units sort=power",
     deploy("C", "blue", "cavalry", 4, 4, 60, 15, 2),
     "MOVE id=C x=2 y=4", "MOVE id=A x=3 y=0", "STRIKE id=A target=C",
     "STRIKE id=C target=A", "STRIKE id=A target=B",
     "REPORT mode=leaderboard", "ROLLBACK steps=3", "REPORT mode=stats", "EXIT"]))

# Scale case: 40 deployments plus 550 deterministic mixed operations (592 commands).
rng = random.Random(7777)
scale = ["INIT width=30 height=30"]
for index in range(40):
    side = "blue" if index % 2 == 0 else "red"
    kind = ("infantry", "cavalry", "artillery")[index % 3]
    scale.append(deploy(f"U{index}", side, kind, index % 15, index // 15,
                        40 + (index % 7) * 11, 8 + index % 19, 1 + index % 4))
for _ in range(550):
    roll = rng.randrange(1000)
    if roll < 75:
        side = ("blue", "red", "all")[roll % 3]
        scale.append(f"REPORT mode=units side={side} sort=hp_desc limit=4")
    elif roll < 125:
        scale.append("REPORT mode=stats")
    elif roll < 150:
        scale.append("REPORT mode=leaderboard")
    elif roll < 350:
        scale.append(f"MOVE id=U{rng.randrange(40)} x={rng.randrange(15)} y={rng.randrange(3)}")
    elif roll < 500:
        scale.append(f"STRIKE id=U{rng.randrange(40)} target=U{rng.randrange(40)}")
    else:
        scale.append(f"ROLLBACK steps={1 + rng.randrange(3)}")
scale.append("EXIT")
cases.append(write_case(
    "19_stress_scale", "stress", "Forty-unit army and 550 deterministic mixed commands.",
    scale, timeout_ms=4000))

# Churn case: 100 create/update/remove/report/rollback cycles (602 commands).
churn = ["INIT width=10 height=10"]
for cycle in range(100):
    x = cycle % 5
    unit_x = f"X{cycle:03d}"
    unit_y = f"Y{cycle:03d}"
    churn.append(deploy(unit_x, "blue", "infantry", x, 0, 100, 20, 2))
    churn.append(deploy(unit_y, "red", "cavalry", x + 1, 0, 20, 10, 1))
    churn.append(f"MOVE id={unit_x} x={x} y=1")
    churn.append(f"STRIKE id={unit_x} target={unit_y}")
    churn.append("REPORT mode=leaderboard")
    churn.append("ROLLBACK steps=4")
churn.append("EXIT")
cases.append(write_case(
    "20_stress_adversarial_churn", "stress",
    "One hundred interleaved deploy, move, strike, report, and full-cycle rollback loops.",
    churn, timeout_ms=4000))

manifest = {
    "schema_version": "2.0",
    "task_id": "p145_tactical_warfare",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(ROOT / "tests" / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(cases)} cases in {CASES}")
