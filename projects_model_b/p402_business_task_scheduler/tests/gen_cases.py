"""Generate the deterministic 20-case acceptance corpus and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
TASK_ID = "p402_business_task_scheduler"
ENTRIES = []


def add(case_id, tag, description, lines):
    """Write one input file and append its manifest record."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / f"{case_id}.in"
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def reg(task_id, owner, priority, effort, due):
    """Compact canonical REGISTER line helper."""
    return f"REGISTER id={task_id} owner={owner} priority={priority} effort={effort} due={due}"


def build_smoke():
    add("01_smoke_basic", "smoke", "Register, update, filter, rank, exit.", [
        reg("s1", "ann", 5, 60, 3), reg("s2", "bob", 2, 30, 1),
        "UPDATE id=s2 progress=100", "FILTER", "LEADERBOARD top=2", "EXIT",
    ])
    add("02_smoke_workflow", "smoke", "Assignment and rollback return prior state.", [
        reg("w1", "ann", 3, 45, 4), reg("w2", "bob", 4, 90, 2),
        "ASSIGN id=w2 owner=ann", "PROGRESS id=w1 delta=40",
        "LEADERBOARD top=3", "ROLLBACK steps=2", "FILTER owner=ann", "QUIT",
    ])


def build_functional():
    add("03_func_registry_lifecycle", "functional", "Create many tasks and inspect lookup ordering.", [
        reg("f1", "ann", 1, 15, 10), reg("f2", "bob", 5, 480, 1),
        reg("f3", "cy", 3, 75, 5), reg("f2", "ann", 2, 20, 2),
        "FILTER", "FILTER status=PENDING min_priority=3", "LEADERBOARD top=4",
    ])
    add("04_func_update_atomic", "functional", "Valid batch and rejected batch leave state coherent.", [
        reg("a1", "ann", 2, 30, 4), "UPDATE id=a1 priority=4 effort=120 due=7 progress=25",
        "UPDATE id=a1 priority=9 progress=101", "FILTER id=x", "FILTER min_priority=4",
    ])
    add("05_func_assignment_index", "functional", "Owner movement updates buckets and rankings.", [
        reg("m1", "ann", 5, 60, 1), reg("m2", "ann", 2, 30, 2),
        "ASSIGN id=m1 owner=bob", "ASSIGN id=m2 owner=bob",
        "FILTER owner=ann", "FILTER owner=bob", "LEADERBOARD top=4",
    ])
    add("06_func_progress_clamp", "functional", "Signed deltas clamp at both progress endpoints.", [
        reg("p1", "ann", 4, 80, 3), "PROGRESS id=p1 delta=30",
        "PROGRESS id=p1 delta=90", "PROGRESS id=p1 delta=-20",
        "PROGRESS id=p1 delta=-100", "PROGRESS id=p1 delta=-100",
        "FILTER status=PENDING", "FILTER status=DONE",
    ])
    add("07_func_filter_predicates", "functional", "Combined predicates and priority/due/id ordering.", [
        reg("q1", "ann", 4, 20, 2), reg("q2", "bob", 4, 20, 2),
        reg("q3", "ann", 4, 20, 1), reg("q4", "cy", 2, 20, 2),
        reg("q5", "ann", 5, 20, 9), "UPDATE id=q3 progress=60",
        "FILTER min_priority=4 due_before=2", "FILTER owner=ann status=ACTIVE",
        "FILTER due_before=1", "FILTER status=DONE",
    ])
    add("08_func_leaderboard_ties", "functional", "Equal owner scores use deterministic multi-key fallbacks.", [
        reg("l1", "ann", 2, 30, 1), reg("l2", "bob", 2, 30, 1),
        reg("l3", "cy", 5, 300, 1), "UPDATE id=l1 progress=100",
        "UPDATE id=l2 progress=100", "UPDATE id=l3 progress=100",
        "LEADERBOARD top=2", "LEADERBOARD top=9",
    ])
    add("09_func_rollback_chain", "functional", "Nested snapshots and journal truncation.", [
        reg("r1", "ann", 1, 15, 1), reg("r2", "ann", 2, 20, 2),
        "UPDATE id=r2 progress=50", reg("r3", "bob", 3, 25, 3),
        "ASSIGN id=r3 owner=ann", "ROLLBACK steps=3", "FILTER",
        "ROLLBACK steps=2", "FILTER", "LEADERBOARD top=3",
    ])
    add("10_func_mixed_state", "functional", "Cross-command state survives queries and mutations.", [
        reg("x1", "ann", 5, 60, 3), reg("x2", "bob", 3, 90, 1),
        "UPDATE id=x1 progress=40", "ASSIGN id=x2 owner=ann",
        "PROGRESS id=x2 delta=60", "FILTER owner=ann",
        "LEADERBOARD top=2", "ROLLBACK steps=1", "FILTER status=DONE",
        "PROGRESS id=x1 delta=-10", "LEADERBOARD top=1",
    ])


def build_boundary():
    add("11_edge_empty", "boundary", "Blank lines produce no output; explicit exit is clean.", [
        "", "   ", "", "EXIT", reg("late", "ann", 1, 15, 1),
    ])
    add("12_edge_thresholds", "boundary", "Every inclusive minimum and maximum is exercised.", [
        reg("b1", "ann", 1, 15, 1), reg("b2", "bob", 5, 480, 365),
        "UPDATE id=b1 progress=0", "UPDATE id=b2 progress=100",
        "PROGRESS id=b1 delta=-100", "PROGRESS id=b2 delta=100",
        "FILTER min_priority=1 due_before=1", "FILTER due_before=365",
        "LEADERBOARD top=1", "LEADERBOARD top=20",
    ])
    add("13_edge_zero_neg_extremes", "boundary", "Zero deltas and out-of-range negatives do not crash.", [
        "PROGRESS id=none delta=0", "ROLLBACK steps=0", "ROLLBACK steps=1000",
        "LEADERBOARD top=0", reg("z1", "z", 1, 15, 1),
        "PROGRESS id=z1 delta=0", "PROGRESS id=z1 delta=-100",
        "UPDATE id=z1 progress=-1", "PROGRESS id=z1 delta=-101",
        "FILTER due_before=0", "FILTER due_before=366",
    ])
    add("14_edge_single_and_ties", "boundary", "One entity, alphabetical ties, and exact top cutoffs.", [
        reg("one", "same", 3, 30, 1), "LEADERBOARD top=1",
        reg("two", "same", 3, 30, 1), "UPDATE id=one progress=100",
        "UPDATE id=two progress=100", "LEADERBOARD top=1",
        "LEADERBOARD top=2", "FILTER owner=same status=DONE",
    ])


def build_control():
    add("15_cf_early_exits", "control_flow", "Errors recover, then EXIT stops further line processing.", [
        "BADCOMMAND key=value", "REGISTER id=c1 owner=ann", "FILTER owner=",
        "FILTER", "LEADERBOARD top=1", "EXIT", reg("ignored", "ann", 1, 15, 1),
        "FILTER", "QUIT",
    ])
    add("16_cf_loop_continue_break", "control_flow", "Repeated scans and short-circuit predicate branches.", [
        reg("c2", "ann", 5, 60, 2), reg("c3", "bob", 1, 15, 9),
        "FILTER min_priority=5 due_before=100", "FILTER min_priority=1 due_before=1",
        "ASSIGN id=c2 owner=bob", "FILTER owner=ann", "FILTER owner=bob status=DONE",
        "LEADERBOARD top=1", "LEADERBOARD top=2", "ROLLBACK steps=1", "FILTER owner=bob",
    ])


def build_errors():
    add("17_err_syntax_args", "error_handling", "Malformed lines, unknown keys, duplicates, and bad numbers.", [
        "REGISTER", "REGISTER id=e1 owner=ann priority=3 effort=30",
        "REGISTER id=e2 owner=ann priority=3 effort=30 due=1 extra=yes",
        "REGISTER id=e3 id=e4 owner=ann priority=3 effort=30 due=1",
        "UPDATE id", "UPDATE id=e3 priority", "UPDATE id=e3 priority=0",
        "UPDATE id=e3 effort=481", "UPDATE id=e3 due=366", "UPDATE id=e3 progress=101",
        "ASSIGN id=e3 owner=", "PROGRESS id=e3 delta=abc", "FILTER status=WAITING",
        "FILTER min_priority=6", "LEADERBOARD top=21", "ROLLBACK steps=x", "NOTACOMMAND",
    ])
    add("18_err_domain_recovery", "error_handling", "Domain failures are followed by successful recovery.", [
        "ROLLBACK steps=1", "ASSIGN id=ghost owner=ann", "PROGRESS id=ghost delta=10",
        reg("e5", "ann", 3, 30, 3), reg("e5", "bob", 1, 15, 1),
        "UPDATE id=ghost progress=50", "UPDATE id=e5 priority=8",
        "UPDATE id=e5 priority=5", "ASSIGN id=e5 owner=bob",
        "PROGRESS id=e5 delta=40", "FILTER owner=bob",
        "LEADERBOARD top=3", "ROLLBACK steps=1", "FILTER owner=bob",
        "ROLLBACK steps=99", "FILTER", "EXIT",
    ])


def build_stress():
    rng = random.Random(7777)
    owners = ["ann", "bob", "cy", "dee", "eli"]
    lines = []
    for index in range(1, 81):
        lines.append(reg(f"t{index}", owners[index % len(owners)], 1 + index % 5, 15 + index % 60, 1 + index % 30))
    for step in range(560):
        mode = step % 10
        chosen = f"t{1 + rng.randrange(80)}"
        if mode < 3:
            lines.append(f"UPDATE id={chosen} priority={1 + rng.randrange(5)} effort={15 + rng.randrange(120)} due={1 + rng.randrange(60)}")
        elif mode < 5:
            lines.append(f"PROGRESS id={chosen} delta={-40 + rng.randrange(101)}")
        elif mode == 5:
            lines.append(f"ASSIGN id={chosen} owner={owners[rng.randrange(len(owners))]}")
        elif mode == 6:
            lines.append(f"FILTER owner={owners[rng.randrange(len(owners))]} min_priority={1 + rng.randrange(5)}")
        elif mode == 7:
            lines.append(f"LEADERBOARD top={1 + rng.randrange(5)}")
        elif mode == 8:
            lines.append(f"ROLLBACK steps={1 + rng.randrange(3)}")
        else:
            lines.append(reg(f"x{step}", owners[step % len(owners)], 1 + step % 5, 15 + step % 200, 1 + step % 90))
    lines.extend(["FILTER", "LEADERBOARD top=5", "ROLLBACK steps=2", "FILTER status=ACTIVE", "EXIT"])
    add("19_stress_scale", "stress", "Six hundred forty deterministic mixed commands.", lines)

    churn = []
    owner_cycle = ["ann", "bob", "cy"]
    for cycle in range(45):
        for slot in range(5):
            churn.append(reg(f"k{cycle}_{slot}", owner_cycle[(cycle + slot) % 3],
                             1 + (cycle + slot) % 5, 15 + (cycle * 7 + slot * 11) % 300,
                             1 + (cycle * 3 + slot) % 120))
        churn.extend([
            f"UPDATE id=k{cycle}_0 progress={(cycle * 7) % 101}",
            f"ASSIGN id=k{cycle}_1 owner={owner_cycle[cycle % 3]}",
            f"PROGRESS id=k{cycle}_2 delta={-25 + cycle % 51}",
            "FILTER min_priority=3 due_before=150",
            "LEADERBOARD top=3",
            f"ROLLBACK steps={1 + cycle % 4}",
            f"FILTER owner={owner_cycle[cycle % 3]}",
            f"LEADERBOARD top={1 + cycle % 3}",
        ])
    churn.extend(["ROLLBACK steps=2", "FILTER", "LEADERBOARD top=3", "EXIT"])
    add("20_stress_adversarial_churn", "stress", "Interleaved create, change, rollback, and query cycles.", churn)


def main():
    """Build all inputs and the schema-2 manifest."""
    build_smoke()
    build_functional()
    build_boundary()
    build_control()
    build_errors()
    build_stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(ENTRIES)} cases")


if __name__ == "__main__":
    main()
