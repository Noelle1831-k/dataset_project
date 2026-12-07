#!/usr/bin/env python3
"""Generate the deterministic Model-B case corpus and manifest."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)


def stress_scale():
    lines = ["INIT budget=9000 target=80"]
    names = ["p%02d" % i for i in range(1, 11)]
    for index, name in enumerate(names):
        role = 1 + (index % 4)
        lines.append("REGISTER id=%s role=%d pos=%d res=%d goal=%d" % (
            name, role, index * 2 + 1, 260 + index * 20, index * 3))
    actions = []
    while len(actions) < 600:
        kind = RNG.randrange(5)
        name = names[RNG.randrange(len(names))]
        if kind <= 1:
            actions.append("UPDATE id=%s pos=%d res=%d goal=%d" % (
                name, RNG.randrange(24), RNG.randrange(250, 701), RNG.randrange(101)))
        elif kind == 2:
            actions.append("EVAL id=%s" % name)
        elif kind == 3:
            actions.append("LEADERBOARD k=%d" % RNG.randrange(1, 8))
        else:
            actions.append("ROLLBACK steps=%d" % RNG.randrange(1, 4))
    lines.extend(actions)
    lines.append("EXIT")
    return lines


def stress_churn():
    lines = ["INIT budget=12000 target=60"]
    names = ["c00", "c01", "c02", "c03", "c04"]
    for index, name in enumerate(names):
        lines.append("REGISTER id=%s role=%d pos=%d res=%d goal=%d" % (
            name, index + 1, index * 4, 120 + index * 30, index * 5))
    while len(lines) < 601:
        name = names[RNG.randrange(len(names))]
        moves = [
            "UPDATE id=%s pos=%d res=%d goal=%d" % (
                name, RNG.randrange(24), RNG.randrange(0, 401), RNG.randrange(101)),
            "EVAL id=%s" % name,
            "LEADERBOARD k=4",
            "ROLLBACK steps=2",
            "UPDATE id=%s goal=%d" % (name, RNG.randrange(101)),
            "REMOVE id=%s" % name,
            "REGISTER id=%s role=%d pos=%d res=%d goal=%d" % (
                name, 1 + RNG.randrange(4), RNG.randrange(24),
                RNG.randrange(0, 301), RNG.randrange(101)),
            "LEADERBOARD k=3 min_score=100",
        ]
        lines.extend(moves)
    lines = lines[:601]
    lines.append("EXIT")
    return lines


def build_cases():
    cases = []
    def add(ident, tag, description, lines):
        cases.append({"id": ident, "tag": tag, "description": description, "lines": lines})

    add("01_smoke_basic", "smoke", "Initialize, register, evaluate and rank one player.",
        ["INIT budget=2000 target=50", "REGISTER id=alpha role=2 pos=6 res=400 goal=12",
         "EVAL id=alpha", "LEADERBOARD k=2", "EXIT"])
    add("02_smoke_workflow", "smoke", "Short create-update-rollback workflow.",
        ["INIT budget=3000 target=45", "REGISTER id=red role=3 pos=9 res=220 goal=8",
         "REGISTER id=blue role=1 pos=14 res=180 goal=26", "UPDATE id=red goal=31",
         "EVAL id=blue", "LEADERBOARD k=3", "ROLLBACK steps=1", "EVAL id=red", "QUIT"])
    add("03_func_register_eval", "functional", "Every role registers and receives a recommendation.",
        ["INIT budget=2500 target=70"] +
        ["REGISTER id=r%d role=%d pos=%d res=%d goal=%d" % (i, i, i * 5, 100 + i * 40, i * 8)
         for i in range(1, 5)] +
        ["EVAL id=r1", "EVAL id=r2", "EVAL id=r3", "EVAL id=r4", "EXIT"])
    add("04_func_update_remove", "functional", "Updates preserve fields, then removal reduces the registry.",
        ["INIT budget=1800 target=30", "REGISTER id=ann role=2 pos=2 res=200 goal=5",
         "REGISTER id=ben role=4 pos=8 res=160 goal=10", "UPDATE id=ann res=350",
         "UPDATE id=ben pos=15 goal=27", "EVAL id=ben", "REMOVE id=ann",
         "REMOVE id=ben", "LEADERBOARD k=4", "EXIT"])
    add("05_func_rollback_chain", "functional", "A three-step rollback reverses a mixed mutation chain.",
        ["INIT budget=2400 target=55", "REGISTER id=a1 role=1 pos=3 res=190 goal=9",
         "REGISTER id=b1 role=2 pos=11 res=240 goal=18", "UPDATE id=a1 goal=41 res=330",
         "REMOVE id=b1", "LEADERBOARD k=4", "ROLLBACK steps=3", "LEADERBOARD k=4",
         "EVAL id=a1", "EXIT"])
    add("06_func_leaderboard_rank", "functional", "Ranking uses score and deterministic tie breakers.",
        ["INIT budget=4000 target=60",
         "REGISTER id=zeta role=3 pos=20 res=390 goal=24",
         "REGISTER id=eta role=2 pos=16 res=420 goal=31",
         "REGISTER id=theta role=4 pos=9 res=280 goal=12",
         "REGISTER id=iota role=1 pos=21 res=300 goal=35",
         "LEADERBOARD k=2", "LEADERBOARD k=5", "EVAL id=zeta", "EXIT"])
    add("07_func_filters", "functional", "Role and minimum-score predicates compose.",
        ["INIT budget=5000 target=50",
         "REGISTER id=f1 role=2 pos=7 res=310 goal=10",
         "REGISTER id=f2 role=3 pos=19 res=260 goal=29",
         "REGISTER id=f3 role=2 pos=15 res=420 goal=22",
         "REGISTER id=f4 role=1 pos=4 res=120 goal=6",
         "LEADERBOARD k=10 role=2", "LEADERBOARD k=10 min_score=1300",
         "LEADERBOARD k=2 role=3 min_score=0", "EXIT"])
    add("08_func_scoring_roles", "functional", "Identical attributes expose role bonuses and score floors.",
        ["INIT budget=1600 target=25"] +
        ["REGISTER id=role%d role=%d pos=5 res=100 goal=7" % (i, i) for i in range(1, 5)] +
        ["LEADERBOARD k=4", "EVAL id=role1", "EVAL id=role2", "EVAL id=role3", "EVAL id=role4", "EXIT"])
    add("09_func_budget_policy", "functional", "Budget admission and update rollback guard resource totals.",
        ["INIT budget=900 target=25", "REGISTER id=b1 role=1 pos=1 res=400 goal=4",
         "REGISTER id=b2 role=2 pos=6 res=400 goal=8", "UPDATE id=b1 res=500",
         "UPDATE id=b2 res=600", "EVAL id=b1", "REMOVE id=b1", "ROLLBACK steps=3",
         "LEADERBOARD k=4", "EXIT"])
    add("10_func_cross_state", "functional", "Reinitialization clears players and journal state.",
        ["ROLLBACK steps=1", "EVAL id=x", "INIT budget=1200 target=33",
         "REGISTER id=x role=4 pos=2 res=90 goal=3", "UPDATE id=x goal=33",
         "LEADERBOARD k=2", "INIT budget=700 target=20", "LEADERBOARD k=2",
         "ROLLBACK steps=2", "EXIT"])
    add("11_edge_empty", "boundary", "Empty-registry queries and an empty journal are safe.",
        ["INIT budget=100 target=1", "LEADERBOARD k=20", "EVAL id=none",
         "REMOVE id=none", "ROLLBACK steps=100", "LEADERBOARD k=1 role=4 min_score=9999", "EXIT"])
    add("12_edge_thresholds", "boundary", "Exact goal, resource and position boundaries.",
        ["INIT budget=5000 target=40",
         "REGISTER id=t39 role=1 pos=17 res=249 goal=39",
         "REGISTER id=t40 role=1 pos=17 res=250 goal=40",
         "REGISTER id=t41 role=4 pos=18 res=250 goal=41",
         "REGISTER id=t250 role=2 pos=12 res=250 goal=10",
         "REGISTER id=t249 role=3 pos=11 res=249 goal=9",
         "EVAL id=t39", "EVAL id=t40", "EVAL id=t41", "EVAL id=t250", "EVAL id=t249",
         "LEADERBOARD k=20", "EXIT"])
    add("13_edge_zero_neg_extremes", "boundary", "Zero values pass while negative and oversized values fail.",
        ["INIT budget=100000 target=500", "REGISTER id=zero role=1 pos=0 res=0 goal=0",
         "REGISTER id=neg role=2 pos=-1 res=0 goal=0",
         "REGISTER id=ored role=2 pos=0 res=1001 goal=0",
         "REGISTER id=og role=3 pos=0 res=0 goal=101",
         "UPDATE id=zero pos=23 res=1000 goal=100", "EVAL id=zero",
         "UPDATE id=zero res=-5", "EVAL id=zero", "LEADERBOARD k=2", "EXIT"])
    add("14_edge_single_and_ties", "boundary", "Single row plus identical scores resolved by identifier.",
        ["INIT budget=3000 target=60", "REGISTER id=solo role=3 pos=0 res=0 goal=0",
         "EVAL id=solo", "LEADERBOARD k=1",
         "REGISTER id=gamma role=2 pos=5 res=200 goal=10",
         "REGISTER id=beta role=2 pos=5 res=200 goal=10",
         "REGISTER id=alpha role=2 pos=5 res=200 goal=10",
         "LEADERBOARD k=3", "LEADERBOARD k=1", "EXIT"])
    add("15_cf_early_exits", "control_flow", "Invalid pre-session commands and EXIT short-circuit trailing input.",
        ["EVAL id=x", "LEADERBOARD k=2", "ROLLBACK steps=1", "INIT budget=800 target=10",
         "REGISTER id=q role=1 pos=0 res=10 goal=0", "EVAL id=q", "EXIT",
         "REGISTER id=never role=1 pos=0 res=0 goal=0", "LEADERBOARD k=1"])
    add("16_cf_loop_continue_break", "control_flow", "Blank lines, alternating branches and repeated mutations.",
        ["", "INIT budget=2600 target=44", "REGISTER id=L1 role=2 pos=13 res=180 goal=15",
         "UPDATE id=L1 res=251", "EVAL id=L1", "UPDATE id=L1 pos=18", "EVAL id=L1",
         "UPDATE id=L1 goal=44", "EVAL id=L1", "UPDATE id=L1 goal=43 res=80",
         "EVAL id=L1", "ROLLBACK steps=2", "LEADERBOARD k=1", "", "EXIT", ""])
    add("17_err_syntax_args", "error_handling", "Malformed syntax, types, keys and arity are rejected safely.",
        ["INIT budget=900 target=10", "INIT budget=abc target=10",
         "INIT budget=500 target=10 extra=1",
         "REGISTER id=ok role=2 pos=3", "REGISTER id=ok role=2 pos=3 res=10 res=20",
         "BOGUS", "REGISTER id=ok role=2 pos=3 res=10 goal=abc",
         "REGISTER id=ok role=9 pos=3 res=10", "UPDATE id=ok",
         "LEADERBOARD k=0", "EVAL", "ROLLBACK steps=abc",
         "REGISTER id=ok role=2 pos=3 res=10 goal=0", "EXIT"])
    add("18_err_domain_recovery", "error_handling", "Domain errors are followed by successful recovery commands.",
        ["INIT budget=900 target=20", "REGISTER id=ok role=2 pos=3 res=100 goal=2",
         "REGISTER id=ok role=2 pos=3 res=100 goal=2", "REGISTER id=bad! role=2 pos=3 res=100",
         "UPDATE id=missing pos=4", "REMOVE id=missing", "ROLLBACK steps=1",
         "UPDATE id=ok res=500", "EVAL id=ok", "ROLLBACK steps=1",
         "REGISTER id=ok2 role=4 pos=6 res=300 goal=5", "LEADERBOARD k=2", "EXIT"])
    cap = ["INIT budget=30000 target=10"]
    for i in range(13):
        cap.append("REGISTER id=k%02d role=1 pos=%d res=10 goal=0" % (i, i))
    cap.extend(["EVAL id=k12", "LEADERBOARD k=3", "REMOVE id=k00", "ROLLBACK steps=2", "EXIT"])
    add("14b_edge_capacity", "boundary", "Capacity rejects the thirteenth slot and rollback restores a removal.",
        cap)
    add("19_stress_scale", "stress", "Six hundred randomized but seeded updates, evaluations and rankings.",
        stress_scale())
    add("20_stress_adversarial_churn", "stress", "Six hundred seeded interleaved create/update/remove/rollback cycles.",
        stress_churn())
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    manifest = {"schema_version": "2.0", "task_id": "p093_board_game_strategy_coach",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for entry in cases:
        in_name = entry["id"] + ".in"
        out_name = entry["id"] + ".out"
        (CASES / in_name).write_text("\n".join(entry["lines"]) + "\n", encoding="utf-8")
        manifest["cases"].append({
            "id": entry["id"], "tag": entry["tag"],
            "in_file": "cases/" + in_name, "out_file": "cases/" + out_name,
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": entry["description"]})
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
