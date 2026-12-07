"""Generate the deterministic 20-case OWB protocol suite with fixed seed 7777."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
RNG = random.Random(7777)


def build(seed_cases):
    """Return the ordered case list, appending deterministic stress programs."""
    rules = []
    for emp, cap, skill in (("E1", 40, 70), ("E2", 50, 90), ("E3", 60, 90)):
        rules.append(f"REGISTER emp={emp} name=user{emp[1:]} capacity={cap} skill={skill}")
    rules += ["ASSIGN task=T1 emp=E1 effort=10 priority=3",
              "ASSIGN task=T2 emp=E2 effort=5 priority=1",
              "FILTER skill_min=70",
              "LEADERBOARD top=2 metric=score", "EXIT"]
    cases = list(seed_cases)
    cases.append(("01_smoke_basic", "smoke", "Basic registration, assignment and ranking.", rules[:8]))
    cases.append(("02_smoke_workflow", "smoke", "Stateful update and rollback workflow.", [
        "REGISTER emp=A name=alice capacity=30 skill=50",
        "ASSIGN task=W emp=A effort=12 priority=4",
        "UPDATE task=W status=DONE", "FILTER load_max=0",
        "LEADERBOARD top=1 metric=load", "ROLLBACK steps=2",
        "FILTER", "EXIT"]))
    cases.append(("03_func_register", "functional", "Registration plus duplicate and range rejection.", [
        "REGISTER emp=E7 name=grace capacity=25 skill=88",
        "REGISTER emp=E8 name=linus capacity=100 skill=42",
        "REGISTER emp=E7 name=repeat capacity=20 skill=20",
        "REGISTER emp=E9 name=bad capacity=0 skill=30",
        "REGISTER emp=E10 name=bad skill=30 capacity=20",
        "FILTER capacity_min=26", "EXIT"]))
    cases.append(("04_func_assign", "functional", "Assignment, overload and branch priority values.", [
        "REGISTER emp=A name=ann capacity=10 skill=60",
        "ASSIGN task=T1 emp=A effort=7 priority=5",
        "ASSIGN task=T2 emp=A effort=3 priority=1",
        "ASSIGN task=T3 emp=A effort=1 priority=5",
        "ASSIGN task=T1 emp=A effort=2 priority=2",
        "ASSIGN task=T4 emp=Z effort=2 priority=2",
        "LEADERBOARD top=2 metric=util", "EXIT"]))
    cases.append(("05_func_update", "functional", "Capacity and task-status update branches.", [
        "REGISTER emp=A name=ann capacity=20 skill=55",
        "ASSIGN task=T1 emp=A effort=8 priority=2",
        "UPDATE task=T1 status=DONE",
        "UPDATE emp=A capacity=8",
        "UPDATE task=T1 status=OPEN",
        "UPDATE task=T1 status=OPEN",
        "UPDATE task=T1 status=DONE",
        "FILTER skill_min=1", "EXIT"]))
    cases.append(("06_func_remove", "functional", "Removing a task and an employee with owned tasks.", [
        "REGISTER emp=A name=ann capacity=30 skill=70",
        "REGISTER emp=B name=ben capacity=30 skill=20",
        "ASSIGN task=T1 emp=A effort=4 priority=1",
        "ASSIGN task=T2 emp=A effort=6 priority=3",
        "ASSIGN task=T3 emp=B effort=5 priority=2",
        "REMOVE task=T1", "REMOVE emp=A", "FILTER", "LEADERBOARD top=5 metric=load", "EXIT"]))
    cases.append(("07_func_filter", "functional", "Inclusive capacity, skill and load predicates.", [
        "REGISTER emp=A name=ann capacity=10 skill=90",
        "REGISTER emp=B name=ben capacity=20 skill=80",
        "REGISTER emp=C name=cy capacity=30 skill=70",
        "ASSIGN task=T1 emp=A effort=10 priority=1",
        "ASSIGN task=T2 emp=B effort=10 priority=2",
        "ASSIGN task=T3 emp=C effort=29 priority=3",
        "FILTER capacity_min=20 skill_min=70 load_max=20",
        "FILTER load_max=10", "FILTER skill_min=91", "EXIT"]))
    cases.append(("08_func_leaderboard", "functional", "Three ranking metrics and stable id tie-breaks.", [
        "REGISTER emp=Z name=zed capacity=100 skill=50",
        "REGISTER emp=A name=ann capacity=100 skill=50",
        "REGISTER emp=M name=mia capacity=50 skill=80",
        "ASSIGN task=T1 emp=Z effort=20 priority=1",
        "ASSIGN task=T2 emp=A effort=20 priority=1",
        "ASSIGN task=T3 emp=M effort=25 priority=1",
        "LEADERBOARD top=3 metric=load",
        "LEADERBOARD top=2 metric=util",
        "LEADERBOARD top=10 metric=score", "EXIT"]))
    cases.append(("09_func_rollback", "functional", "Chained rollback depths and post-replay mutation.", [
        "REGISTER emp=A name=ann capacity=20 skill=50",
        "ASSIGN task=T1 emp=A effort=5 priority=1",
        "UPDATE task=T1 status=DONE",
        "ROLLBACK steps=1", "FILTER load_max=0",
        "ROLLBACK steps=2", "FILTER",
        "ROLLBACK steps=4", "ROLLBACK steps=0",
        "REGISTER emp=B name=ben capacity=10 skill=10", "EXIT"]))
    cases.append(("10_func_cross_state", "functional", "Cross-command state after remove, rollback and reopen.", [
        "REGISTER emp=A name=ann capacity=24 skill=61",
        "REGISTER emp=B name=ben capacity=30 skill=90",
        "ASSIGN task=T1 emp=A effort=9 priority=2",
        "ASSIGN task=T2 emp=A effort=7 priority=5",
        "ASSIGN task=T3 emp=B effort=11 priority=1",
        "UPDATE task=T2 status=DONE",
        "REMOVE task=T3", "ROLLBACK steps=2",
        "LEADERBOARD top=2 metric=score",
        "REMOVE emp=A", "ROLLBACK steps=1",
        "UPDATE task=T1 status=DONE", "LEADERBOARD top=1 metric=util", "EXIT"]))
    cases.append(("11_edge_empty", "boundary", "Empty-state queries and impossible rollback.", [
        "", "FILTER", "LEADERBOARD top=1 metric=score",
        "ROLLBACK steps=1", "REMOVE emp=X", "UPDATE task=X status=OPEN", "EXIT"]))
    cases.append(("12_edge_thresholds", "boundary", "Exact equality and one-step threshold sweeps.", [
        "REGISTER emp=A name=ann capacity=10 skill=10",
        "ASSIGN task=T1 emp=A effort=9 priority=1",
        "ASSIGN task=T2 emp=A effort=1 priority=2",
        "ASSIGN task=T3 emp=A effort=1 priority=3",
        "UPDATE emp=A capacity=10",
        "FILTER capacity_min=10 skill_min=10 load_max=10",
        "FILTER capacity_min=11", "FILTER load_max=9",
        "UPDATE task=T1 status=DONE",
        "FILTER load_max=1", "EXIT"]))
    cases.append(("13_edge_zero_neg_extremes", "boundary", "Zero, negative, signed and maximum valid scalars.", [
        "REGISTER emp=A name=ann capacity=1 skill=1",
        "REGISTER emp=B name=ben capacity=-1 skill=5",
        "REGISTER emp=C name=cy capacity=1000 skill=100",
        "REGISTER emp=D name=dee capacity=+5 skill=+7",
        "ASSIGN task=T1 emp=C effort=1000 priority=5",
        "ASSIGN task=T2 emp=C effort=1 priority=5",
        "ASSIGN task=T3 emp=D effort=0 priority=1",
        "LEADERBOARD top=0 metric=score",
        "LEADERBOARD top=4 metric=bogus",
        "ROLLBACK steps=-1",
        "FILTER capacity_min=-1 load_max=-1", "EXIT"]))
    cases.append(("14_edge_single_and_ties", "boundary", "Single population, full ties and oversized top-K.", [
        "REGISTER emp=B name=ben capacity=40 skill=80",
        "REGISTER emp=A name=ann capacity=40 skill=80",
        "ASSIGN task=T1 emp=A effort=10 priority=1",
        "ASSIGN task=T2 emp=B effort=10 priority=1",
        "LEADERBOARD top=1 metric=score",
        "LEADERBOARD top=99 metric=load",
        "REMOVE task=T1", "REMOVE task=T2",
        "LEADERBOARD top=2 metric=score", "FILTER", "EXIT"]))
    cases.append(("15_cf_early_exits", "control_flow", "Blank lines, unknown command and guarded exit variants.", [
        "REGISTER emp=A name=ann capacity=9 skill=40",
        "   ", "EXIT extra=1", "NOPE arg=1",
        "FILTER skill_min=40", "QUIT", "REGISTER emp=Z name=zed capacity=1 skill=1"]))
    cases.append(("16_cf_loop_continue_break", "control_flow", "Error recovery after every malformed branch.", [
        "REGISTER emp=A name=ann capacity=12 skill=30",
        "ASSIGN task=T1 emp=A effort=4 priority=2",
        "UPDATE task=T1", "ASSIGN task=T2 emp=A effort=20 priority=2",
        "FILTER skill_min=40", "UPDATE emp=A capacity=3",
        "UPDATE task=T1 status=BAD", "REMOVE emp=A extra=1",
        "LEADERBOARD top=2", "ROLLBACK steps=2",
        "FILTER", "EXIT"]))
    cases.append(("17_err_syntax_args", "error_handling", "Bad arity, duplicate keys, identifiers and scalars.", [
        "REGISTER emp=A name=ann capacity=10",
        "REGISTER emp=A name=ann foo=bar capacity=10 skill=10",
        "REGISTER emp=A emp=B name=ann capacity=10 skill=10",
        "REGISTER emp=-A name=ann capacity=10 skill=10",
        "REGISTER emp=A name=ann capacity=1x skill=10",
        "REGISTER emp=A name=ann capacity=10 skill=101",
        "ASSIGN task=T1 emp=A effort=1",
        "ASSIGN task=T1 emp=A effort=1 priority=9",
        "UPDATE task=T1 status=OPEN extra=1",
        "EXIT"]))
    cases.append(("18_err_domain_recovery", "error_handling", "Domain errors followed by successful recovery.", [
        "REGISTER emp=A name=ann capacity=6 skill=50",
        "REGISTER emp=A name=ann capacity=6 skill=50",
        "ASSIGN task=T1 emp=Z effort=2 priority=1",
        "ASSIGN task=T1 emp=A effort=7 priority=1",
        "ASSIGN task=T1 emp=A effort=2 priority=1",
        "ASSIGN task=T1 emp=A effort=1 priority=2",
        "UPDATE task=T9 status=DONE",
        "REMOVE task=T9",
        "FILTER", "LEADERBOARD top=1 metric=util",
        "REMOVE emp=A", "FILTER", "EXIT"]))
    cases.append(("19_stress_scale", "stress", "560 deterministic commands over a 60-person office.", scale_program()))
    cases.append(("20_stress_adversarial_churn", "stress", "520 interleaved mutation, query and rollback commands.", churn_program()))
    return cases


def scale_program():
    """Build a large but fully reproducible workload program."""
    lines = []
    for i in range(60):
        lines.append(f"REGISTER emp=E{i:03d} name=u{i:03d} capacity={RNG.randint(40, 120)} skill={RNG.randint(1, 100)}")
    for i in range(330):
        emp = f"E{RNG.randrange(60):03d}"
        lines.append(f"ASSIGN task=T{i:03d} emp={emp} effort={RNG.randint(1, 18)} priority={RNG.randint(1, 5)}")
    for i in range(80):
        task = f"T{RNG.randrange(330):03d}"
        lines.append(f"UPDATE task={task} status={RNG.choice(('OPEN', 'DONE'))}")
    for i in range(30):
        emp = f"E{RNG.randrange(60):03d}"
        lines.append(f"UPDATE emp={emp} capacity={RNG.randint(40, 140)}")
    for i in range(15):
        lines.append(f"LEADERBOARD top={RNG.randint(1, 12)} metric={RNG.choice(('load', 'util', 'score'))}")
    for i in range(8):
        lines.append(f"FILTER capacity_min={RNG.randint(20, 100)} load_max={RNG.randint(5, 80)}")
    for i in range(10):
        lines.append(f"ROLLBACK steps={RNG.randint(1, 4)}")
    lines.append("EXIT")
    return lines


def churn_program():
    """Build create/update/remove/rollback cycles that reuse the engine repeatedly."""
    lines = []
    for i in range(40):
        skill = RNG.randint(20, 95)
        effort = RNG.randint(2, 9)
        lines += [
            f"REGISTER emp=E{i:03d} name=user{i:03d} capacity=50 skill={skill}",
            f"ASSIGN task=T{i:03d} emp=E{i:03d} effort={effort} priority={RNG.randint(1, 5)}",
            f"UPDATE task=T{i:03d} status=DONE",
            f"UPDATE emp=E{i:03d} capacity=60",
            "LEADERBOARD top=3 metric=score",
            "FILTER skill_min=50",
            f"ASSIGN task=X{i:03d} emp=E{i:03d} effort=70 priority=1",
            f"REMOVE task=T{i:03d}",
            "ROLLBACK steps=2",
            "FILTER capacity_min=50",
            f"UPDATE task=T{i:03d} status=OPEN",
            f"REMOVE emp=E{i:03d}",
            f"REGISTER emp=E{i:03d} name=dup{i:03d} capacity=50 skill={skill}",
        ]
    lines.append("EXIT")
    return lines


def write_suite():
    """Write inputs and the schema-2 manifest under tests/."""
    cases = build([])
    (HERE / "cases").mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, description, lines in cases:
        in_file = f"cases/{case_id}.in"
        (HERE / in_file).write_text("\n".join(lines).rstrip() + "\n", encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": in_file,
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {"schema_version": "2.0", "task_id": "p184_office_workload_balancer",
                "default_timeout_ms": 2000, "float_tol": None, "cases": manifest_cases}
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    return len(cases)


if __name__ == "__main__":
    print(f"generated={write_suite()}")
