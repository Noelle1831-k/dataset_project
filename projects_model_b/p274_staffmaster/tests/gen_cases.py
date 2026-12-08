"""Deterministic StaffMaster case generator (seed 7777)."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(7777)
ROLES = ("engineer", "sales", "support")
records = []


def add(case_id, tag, description, commands):
    name = case_id + ".in"
    text = "\n".join(commands) + "\n"
    with open(os.path.join(CASES, name), "w", encoding="ascii") as handle:
        handle.write(text)
    with open(os.path.join(CASES, case_id + ".out"), "w", encoding="ascii") as handle:
        handle.write("")
    records.append({
        "id": case_id, "tag": tag, "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


def employee_id(n):
    return "emp_%04d" % n


def main():
    os.makedirs(CASES, exist_ok=True)
    add("01_smoke_basic", "smoke", "Initialize, hire two staff and summarize.", [
        "INIT budget=5000 capacity=10",
        "HIRE id=emp_0001 role=engineer skill=70 salary=300",
        "HIRE id=emp_0002 role=sales skill=55 salary=200",
        "REPORT mode=summary",
        "EXIT",
    ])
    add("02_smoke_workflow", "smoke", "Full hire-train-assign-review-rollback workflow.", [
        "INIT budget=8000 capacity=8",
        "HIRE id=emp_0001 role=engineer skill=72 salary=320",
        "TRAIN id=emp_0001 points=10",
        "ASSIGN id=emp_0001 task=release load=50",
        "REVIEW id=emp_0001 rating=88",
        "REPORT mode=employee id=emp_0001",
        "REPORT mode=leader metric=perf top=3",
        "ROLLBACK steps=1",
        "REPORT mode=summary",
        "EXIT",
    ])
    add("03_func_hiring_roles", "functional", "Role coverage, payroll and capacity accounting.", [
        "INIT budget=6000 capacity=4",
        "HIRE id=emp_0101 role=engineer skill=60 salary=250",
        "HIRE id=emp_0102 role=sales skill=45 salary=120",
        "HIRE id=emp_0103 role=support skill=80 salary=300",
        "REPORT mode=summary",
        "REPORT mode=filter role=support",
        "EXIT",
    ])
    add("04_func_training_cap", "functional", "Training raises skill and saturates at 100.", [
        "INIT budget=5000 capacity=4",
        "HIRE id=emp_0201 role=engineer skill=86 salary=200",
        "TRAIN id=emp_0201 points=20",
        "TRAIN id=emp_0201 points=20",
        "TRAIN id=emp_0201 points=5",
        "REPORT mode=employee id=emp_0201",
        "EXIT",
    ])
    add("05_func_assign_load", "functional", "Assignment load changes performance and alerts.", [
        "INIT budget=6000 capacity=5",
        "HIRE id=emp_0301 role=engineer skill=90 salary=300",
        "HIRE id=emp_0302 role=support skill=65 salary=180",
        "ASSIGN id=emp_0301 task=platform load=20",
        "ASSIGN id=emp_0302 task=helpdesk load=90",
        "REPORT mode=filter min_load=0 max_load=100",
        "REPORT mode=leader metric=perf top=2",
        "EXIT",
    ])
    add("06_func_review_sat", "functional", "Review feedback blends satisfaction deterministically.", [
        "INIT budget=4000 capacity=4",
        "HIRE id=emp_0401 role=sales skill=70 salary=200",
        "REVIEW id=emp_0401 rating=95",
        "REVIEW id=emp_0401 rating=20",
        "REVIEW id=emp_0401 rating=100",
        "REPORT mode=employee id=emp_0401",
        "EXIT",
    ])
    add("07_func_rollback_chains", "functional", "Nested rollback chains restore earlier budgets.", [
        "INIT budget=9000 capacity=6",
        "HIRE id=emp_0501 role=engineer skill=50 salary=200",
        "HIRE id=emp_0502 role=sales skill=60 salary=250",
        "TRAIN id=emp_0501 points=8",
        "ASSIGN id=emp_0501 task=audit load=40",
        "ROLLBACK steps=2",
        "REPORT mode=summary",
        "ROLLBACK steps=1",
        "REPORT mode=summary",
        "EXIT",
    ])
    add("08_func_filter_ranges", "functional", "Combined predicate intersection and ordering.", [
        "INIT budget=7000 capacity=6",
        "HIRE id=emp_0601 role=engineer skill=75 salary=300",
        "HIRE id=emp_0602 role=engineer skill=75 salary=220",
        "HIRE id=emp_0603 role=sales skill=40 salary=500",
        "HIRE id=emp_0604 role=support skill=90 salary=280",
        "ASSIGN id=emp_0604 task=oncall load=70",
        "REPORT mode=filter role=engineer min_skill=70 max_salary=350",
        "REPORT mode=filter min_skill=80 max_load=75",
        "REPORT mode=filter max_salary=1000",
        "EXIT",
    ])
    add("09_func_leader_ties", "functional", "Tie-break by employee id across metrics.", [
        "INIT budget=7000 capacity=7",
        "HIRE id=emp_0701 role=engineer skill=70 salary=250",
        "HIRE id=emp_0702 role=sales skill=70 salary=250",
        "HIRE id=emp_0703 role=support skill=70 salary=250",
        "TRAIN id=emp_0703 points=1",
        "ASSIGN id=emp_0702 task=survey load=10",
        "REPORT mode=leader metric=skill top=4",
        "REPORT mode=leader metric=sat top=4",
        "REPORT mode=leader metric=perf top=3",
        "EXIT",
    ])
    add("10_func_metrics_rollup", "functional", "Even-count median and p90 rollups.", [
        "INIT budget=9000 capacity=7",
        "HIRE id=emp_0801 role=engineer skill=10 salary=100",
        "HIRE id=emp_0802 role=sales skill=30 salary=200",
        "HIRE id=emp_0803 role=support skill=50 salary=300",
        "HIRE id=emp_0804 role=engineer skill=70 salary=400",
        "HIRE id=emp_0805 role=sales skill=90 salary=500",
        "HIRE id=emp_0806 role=support skill=100 salary=600",
        "TRAIN id=emp_0801 points=5",
        "REPORT mode=summary",
        "EXIT",
    ])
    add("11_edge_empty", "boundary", "Empty reports do not divide by zero.", [
        "INIT budget=100 capacity=1",
        "REPORT mode=summary",
        "REPORT mode=filter role=engineer",
        "REPORT mode=leader metric=skill top=20",
        "REPORT mode=employee id=emp_9999",
        "EXIT",
    ])
    add("12_edge_thresholds", "boundary", "Exact salary, skill, load and review thresholds.", [
        "INIT budget=999999 capacity=8",
        "HIRE id=emp_0901 role=engineer skill=0 salary=10",
        "HIRE id=emp_0902 role=sales skill=100 salary=1000",
        "HIRE id=emp_0903 role=support skill=49 salary=100",
        "ASSIGN id=emp_0903 task=edge load=80",
        "ASSIGN id=emp_0903 task=edge load=81",
        "REVIEW id=emp_0901 rating=49",
        "REVIEW id=emp_0901 rating=50",
        "REPORT mode=summary",
        "EXIT",
    ])
    add("13_edge_zero_neg_extremes", "boundary", "Reject zero, negative and oversized integers.", [
        "INIT budget=0 capacity=0",
        "INIT budget=100 capacity=500",
        "HIRE id=emp_1001 role=engineer skill=-1 salary=10",
        "HIRE id=emp_1001 role=engineer skill=101 salary=10",
        "HIRE id=emp_1002 role=bad skill=50 salary=10",
        "HIRE id=emp_1002 role=engineer skill=50 salary=9",
        "HIRE id=emp_1002 role=engineer skill=0 salary=10",
        "TRAIN id=emp_1002 points=0",
        "TRAIN id=emp_1002 points=21",
        "REVIEW id=emp_1002 rating=-5",
        "EXIT",
    ])
    add("14_edge_single_and_ties", "boundary", "Single employee at upper boundaries.", [
        "INIT budget=500 capacity=1",
        "HIRE id=emp_1101 role=sales skill=100 salary=500",
        "ASSIGN id=emp_1101 task=quota load=0",
        "TRAIN id=emp_1101 points=1",
        "REVIEW id=emp_1101 rating=100",
        "REPORT mode=summary",
        "REPORT mode=filter role=sales min_skill=100 max_salary=500",
        "REPORT mode=leader metric=skill top=1",
        "EXIT",
    ])
    add("15_cf_early_exits", "control_flow", "Blank lines, guards and EXIT short-circuit.", [
        "",
        "REPORT mode=summary",
        "NOPE",
        "INIT budget=2000 capacity=3",
        "HIRE id=emp_1201 role=support skill=60 salary=150",
        "REPORT mode=summary",
        "EXIT",
        "HIRE id=emp_1202 role=engineer skill=90 salary=200",
        "REPORT mode=summary",
    ])
    add("16_cf_loop_continue_break", "control_flow", "Alternating valid and invalid commands until EOF.", [
        "INIT budget=4000 capacity=4",
        "HIRE id=emp_1301 role=engineer skill=65 salary=210",
        "BADCOMMAND",
        "TRAIN id=emp_1301 points=5",
        "TRAIN id=missing_99 points=5",
        "ASSIGN id=emp_1301 task=review load=30",
        "ASSIGN id=emp_1301 task=review load=101",
        "REVIEW id=emp_1301 rating=77",
        "REPORT mode=filter min_perf=50",
        "REPORT mode=summary",
    ])
    add("17_err_syntax_args", "error_handling", "Malformed syntax and missing arguments.", [
        "INIT budget=5000",
        "INIT budget=5000 capacity=5 extra=1",
        "INIT budget=5000 capacity=5",
        "HIRE id=emp_1401 role=engineer skill=70",
        "HIRE id=emp_1401 role=engineer skill=70 salary=200 junk",
        "HIRE id=emp_1401 role=engineer skill=70x salary=200",
        "HIRE id=SHORT role=sales skill=60 salary=100",
        "REPORT mode=",
        "REPORT mode=weird",
        "EXIT",
    ])
    add("18_err_domain_recovery", "error_handling", "Domain errors recover without corrupting state.", [
        "HIRE id=emp_1501 role=sales skill=60 salary=200",
        "INIT budget=1500 capacity=2",
        "HIRE id=emp_1501 role=engineer skill=80 salary=300",
        "HIRE id=emp_1501 role=sales skill=40 salary=100",
        "TRAIN id=emp_1501 points=20",
        "HIRE id=emp_1502 role=support skill=50 salary=100",
        "HIRE id=emp_1503 role=engineer skill=50 salary=100",
        "ROLLBACK steps=9",
        "REPORT mode=summary",
        "REVIEW id=emp_1502 rating=90",
        "REPORT mode=employee id=emp_1502",
        "EXIT",
    ])
    stress_scale()
    stress_churn()
    manifest = {"schema_version": "2.0", "task_id": "p274_staffmaster",
                "default_timeout_ms": 2000, "float_tol": None, "cases": records}
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="ascii") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


def stress_scale():
    commands = ["INIT budget=999999 capacity=80"]
    for i in range(1, 61):
        commands.append("HIRE id=emp_%04d role=%s skill=%d salary=%d" %
                        (1600 + i, ROLES[i % 3], RNG.randrange(0, 101), RNG.randrange(20, 500)))
    for _ in range(500):
        eid = "emp_%04d" % (1600 + RNG.randrange(1, 61))
        pick = RNG.randrange(6)
        if pick == 0:
            commands.append("TRAIN id=%s points=%d" % (eid, RNG.randrange(1, 21)))
        elif pick == 1:
            commands.append("ASSIGN id=%s task=task%d load=%d" % (eid, RNG.randrange(1, 9), RNG.randrange(0, 101)))
        elif pick == 2:
            commands.append("REVIEW id=%s rating=%d" % (eid, RNG.randrange(0, 101)))
        elif pick == 3:
            commands.append("REPORT mode=summary")
        elif pick == 4:
            commands.append("REPORT mode=filter min_skill=%d max_salary=%d" % (RNG.randrange(0, 90), RNG.randrange(100, 1000)))
        else:
            commands.append("REPORT mode=leader metric=%s top=%d" % (ROLES[RNG.randrange(3)], RNG.randrange(1, 11)))
    commands.append("EXIT")
    add("19_stress_scale", "stress", "Large workforce with 500 deterministic operations.", commands)


def stress_churn():
    commands = ["INIT budget=999999 capacity=12"]
    for i in range(1, 13):
        commands.append("HIRE id=emp_%04d role=%s skill=%d salary=%d" %
                        (1800 + i, ROLES[i % 3], RNG.randrange(20, 90), RNG.randrange(50, 400)))
    for i in range(500):
        slot = 1801 + (i % 12)
        eid = "emp_%04d" % slot
        pick = RNG.randrange(10)
        if pick < 3:
            commands.append("TRAIN id=%s points=%d" % (eid, RNG.randrange(1, 11)))
        elif pick < 5:
            commands.append("ASSIGN id=%s task=cycle%d load=%d" % (eid, i % 7, RNG.randrange(0, 101)))
        elif pick < 6:
            commands.append("REVIEW id=%s rating=%d" % (eid, RNG.randrange(0, 101)))
        elif pick < 8:
            commands.append("ROLLBACK steps=%d" % RNG.randrange(1, 4))
        elif pick < 9:
            commands.append("REPORT mode=summary")
        else:
            commands.append("REPORT mode=leader metric=perf top=5")
        if i % 17 == 0:
            commands.append("HIRE id=emp_%04d role=%s skill=%d salary=%d" %
                            (1900 + i, ROLES[i % 3], RNG.randrange(0, 100), RNG.randrange(10, 100)))
    commands.append("EXIT")
    add("20_stress_adversarial_churn", "stress", "Interleaved create/update/rollback/query churn.", commands)


if __name__ == "__main__":
    main()
