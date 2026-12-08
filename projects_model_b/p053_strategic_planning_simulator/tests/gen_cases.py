"""Generate deterministic Model-B cases for the strategic planning simulator."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES = ROOT / "tests" / "cases"
RNG = random.Random(7777)
MANIFEST = []


def emit(case_id, tag, lines, description=None):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description or case_id.replace("_", " "),
    })


def smoke_cases():
    emit("01_smoke_basic", "smoke", [
        "INIT name=alpha budget=120 target=1",
        "REGISTER id=seed sector=civil priority=2 cost=40",
        "STATE",
        "EXIT",
    ])
    emit("02_smoke_workflow", "smoke", [
        "INIT name=workflow budget=1000 target=2",
        "REGISTER id=def sector=defense priority=4 cost=300",
        "REGISTER id=lab sector=research priority=3 cost=200",
        "ACT id=def amount=120",
        "ACT id=lab amount=90",
        "EVAL",
        "QUERY top=2",
        "QUIT",
    ])


def functional_cases():
    emit("03_func_init_register", "functional", [
        "INIT name=baseline budget=500 target=2",
        "REGISTER id=alpha sector=civil priority=1 cost=80",
        "REGISTER id=beta sector=infra priority=5 cost=160",
        "STATE",
        "QUERY sort=id",
        "EXIT",
    ])
    emit("04_func_act_policy", "functional", [
        "INIT name=policy budget=1000 target=3",
        "REGISTER id=c sector=civil priority=1 cost=100",
        "REGISTER id=d sector=defense priority=2 cost=200",
        "REGISTER id=r sector=research priority=5 cost=50",
        "REGISTER id=i sector=infra priority=4 cost=250",
        "ACT id=c amount=10",
        "ACT id=d amount=10",
        "ACT id=r amount=10",
        "ACT id=i amount=10",
        "ACT id=c amount=101",
        "EVAL",
        "STATE",
    ])
    emit("05_func_undo_chain", "functional", [
        "INIT name=rollback budget=400 target=2",
        "REGISTER id=x sector=research priority=3 cost=150",
        "REGISTER id=y sector=infra priority=2 cost=90",
        "ACT id=x amount=30",
        "ACT id=y amount=20",
        "ACT id=x amount=40",
        "UNDO steps=2",
        "STATE",
        "UNDO",
        "UNDO steps=1",
        "EVAL",
    ])
    emit("06_func_eval_aggregate", "functional", [
        "INIT name=aggregate budget=900 target=3",
        "REGISTER id=a sector=civil priority=1 cost=100",
        "REGISTER id=b sector=defense priority=5 cost=120",
        "REGISTER id=c sector=research priority=3 cost=90",
        "REGISTER id=d sector=infra priority=4 cost=70",
        "ACT id=a amount=35",
        "ACT id=b amount=40",
        "ACT id=c amount=20",
        "ACT id=d amount=60",
        "EVAL",
        "EVAL id=b",
    ])
    emit("07_func_query_filters", "functional", [
        "INIT name=filters budget=700 target=4",
        "REGISTER id=low sector=civil priority=1 cost=100",
        "REGISTER id=mid sector=defense priority=3 cost=100",
        "REGISTER id=high sector=research priority=5 cost=100",
        "REGISTER id=infra sector=infra priority=2 cost=100",
        "ACT id=low amount=10",
        "ACT id=mid amount=30",
        "ACT id=high amount=50",
        "QUERY sector=research",
        "QUERY min_score=800",
        "QUERY sector=defense min_score=900 top=3",
        "EXIT",
    ])
    emit("08_func_query_sort", "functional", [
        "INIT name=ranks budget=800 target=2",
        "REGISTER id=aa sector=defense priority=2 cost=100",
        "REGISTER id=bb sector=defense priority=2 cost=100",
        "REGISTER id=cc sector=civil priority=2 cost=50",
        "ACT id=aa amount=20",
        "ACT id=bb amount=20",
        "ACT id=cc amount=40",
        "QUERY sort=score top=3",
        "QUERY sort=progress top=2",
        "QUERY sort=id top=2",
        "EVAL",
    ])
    emit("09_func_state_rollup", "functional", [
        "INIT name=stateful budget=600 target=1",
        "REGISTER id=one sector=infra priority=1 cost=40",
        "REGISTER id=two sector=research priority=5 cost=60",
        "ACT id=one amount=20",
        "ACT id=two amount=50",
        "ACT id=one amount=30",
        "STATE",
        "UNDO steps=3",
        "EVAL",
        "STATE",
    ])
    emit("10_func_cross_command", "functional", [
        "INIT name=cross budget=1000 target=2",
        "REGISTER id=first sector=defense priority=5 cost=200",
        "ACT id=first amount=100",
        "UNDO steps=1",
        "REGISTER id=second sector=civil priority=2 cost=50",
        "ACT id=second amount=25",
        "ACT id=first amount=180",
        "QUERY sort=score",
        "EVAL id=first",
        "STATE",
    ])


def boundary_cases():
    emit("11_edge_empty", "boundary", ["", "   ", "INIT name=empty budget=0 target=1", "", "STATE", "", "EXIT"])
    emit("12_edge_thresholds", "boundary", [
        "INIT name=threshold budget=100 target=2",
        "REGISTER id=tie sector=civil priority=3 cost=100",
        "ACT id=tie amount=100",
        "QUERY min_score=0 top=1",
        "QUERY min_score=10000 top=1",
        "UNDO steps=1",
        "ACT id=tie amount=100",
        "EVAL",
        "STATE",
    ])
    emit("13_edge_zero_neg_extremes", "boundary", [
        "INIT name=zero budget=0 target=1",
        "REGISTER id=z sector=infra priority=1 cost=1",
        "ACT id=z amount=1",
        "EVAL",
        "QUERY min_score=0 top=1",
        "REGISTER id=bad sector=infra priority=0 cost=1",
        "REGISTER id=bad sector=infra priority=6 cost=1",
        "UNDO steps=1",
        "EXIT",
    ])
    emit("14_edge_single_and_ties", "boundary", [
        "INIT name=ties budget=300 target=1",
        "REGISTER id=p1 sector=research priority=2 cost=80",
        "REGISTER id=p2 sector=research priority=2 cost=80",
        "REGISTER id=p3 sector=research priority=2 cost=160",
        "ACT id=p1 amount=20",
        "ACT id=p2 amount=20",
        "ACT id=p3 amount=40",
        "QUERY sort=score",
        "QUERY sort=id",
        "EVAL",
    ])


def control_cases():
    emit("15_cf_early_exits", "control_flow", [
        "INIT name=short budget=10 target=1",
        "REGISTER id=q sector=civil priority=1 cost=5",
        "", "STATE", "EXIT", "STATE", "ACT id=q amount=1",
    ])
    emit("16_cf_loop_continue_break", "control_flow", [
        "INIT name=continue budget=500 target=2",
        "REGISTER id=a sector=civil priority=2 cost=100",
        "MOVE id=a",
        "ACT id=a amount=0",
        "ACT id=a amount=-5",
        "ACT id=a amount=50",
        "REGISTER id=b sector=defense priority=4 cost=80",
        "ACT id=b amount=40",
        "UNDO steps=9",
        "QUERY sort=progress top=2",
        "NOPE",
        "EVAL",
        "QUIT",
    ])


def error_cases():
    emit("17_err_syntax_args", "error_handling", [
        "ACT id=a amount=1",
        "INIT name=x budget=abc target=1",
        "INIT name=x budget=50",
        "INIT name=x budget=50 target=1 extra=2",
        "REGISTER id=a sector",
        "REGISTER id=a sector=air priority=2 cost=10",
        "REGISTER id=a sector=civil priority=2 cost=ten",
        "BOGUS",
        "INIT name=recover budget=50 target=1",
        "REGISTER id=a sector=civil priority=2 cost=10",
        "EVAL",
        "EXIT",
    ])
    emit("18_err_domain_recovery", "error_handling", [
        "INIT name=domain budget=20 target=2",
        "REGISTER id=a sector=infra priority=1 cost=10",
        "ACT id=a amount=15",
        "ACT id=missing amount=1",
        "REGISTER id=a sector=civil priority=1 cost=5",
        "ACT id=a amount=21",
        "UNDO steps=2",
        "EVAL id=zz",
        "ACT id=a amount=15",
        "EVAL",
        "STATE",
        "UNDO steps=1",
        "EXIT",
    ])


def stress_cases():
    lines = ["INIT name=scale budget=1000000 target=20"]
    for index in range(30):
        lines.append(f"REGISTER id=r{index:02d} sector={'civil' if index % 2 == 0 else 'defense'} "
                     f"priority={1 + index % 5} cost=100000")
    for index in range(560):
        pid = f"r{(index * 7) % 30:02d}"
        amount = 1 + (index * 37) % 900
        lines.append(f"ACT id={pid} amount={amount}")
        if index % 97 == 0:
            lines.append("QUERY sort=progress top=3")
        if index % 111 == 0:
            lines.append("EVAL")
    lines.extend(["STATE", "UNDO steps=5", "STATE", "EXIT"])
    emit("19_stress_scale", "stress", lines, "Large deterministic allocation sweep.")

    lines = ["INIT name=churn budget=1000000 target=10"]
    for index in range(20):
        lines.append(f"REGISTER id=c{index:02d} sector={'research' if index % 3 else 'infra'} "
                     f"priority={1 + index % 5} cost=90000")
    for index in range(360):
        pid = f"c{(index * 11) % 20:02d}"
        if index % 9 == 0 and index > 0:
            lines.append("UNDO steps=1")
        elif index % 13 == 0:
            lines.append("QUERY sector=infra min_score=0 top=4")
        elif index % 17 == 0:
            lines.append("EVAL")
        lines.append(f"ACT id={pid} amount={100 + (index * 53) % 4000}")
    lines.extend(["UNDO steps=3", "EVAL", "STATE", "QUIT"])
    emit("20_stress_adversarial_churn", "stress", lines,
         "Interleaved create, act, rollback and query cycles.")


def main():
    for path in CASES.glob("*.in"):
        path.unlink()
    for path in CASES.glob("*.out"):
        path.unlink()
    MANIFEST.clear()
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    payload = {
        "schema_version": "2.0",
        "task_id": "p053_strategic_planning_simulator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST,
    }
    (ROOT / "tests" / "manifest.json").write_text(
        json.dumps(payload, indent=2) + "\n", encoding="utf-8")
    print(f"generated={len(MANIFEST)} seed=7777")


if __name__ == "__main__":
    main()
