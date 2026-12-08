"""Deterministically generate the Model-B protocol case corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES = ROOT / "tests" / "cases"
RNG = random.Random(7777)


def case(case_id, tag, text, description):
    """Register one case body and return its manifest record."""
    CASES.mkdir(parents=True, exist_ok=True)
    name = f"{case_id}.in"
    (CASES / name).write_text(text.strip("\n") + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{name}",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def register(qid, power, skill, time_limit, tier):
    return f"REGISTER id={qid} power={power} skill={skill} time={time_limit} tier={tier}"


def build_static():
    """Build the 18 hand-directed cases covering every protocol branch."""
    records = []
    records.append(case(
        "01_smoke_basic", "smoke",
        "REGISTER id=heroic power=420 skill=210 time=90 tier=3\n"
        "REPORT id=heroic\nFILTER tier=3\nEXIT",
        "A single registration, detail report, and tier filter."))
    records.append(case(
        "02_smoke_workflow", "smoke",
        "REGISTER id=qb power=80 skill=20 time=200 tier=1\n"
        "REGISTER id=qa power=300 skill=120 time=60 tier=2\n"
        "UPDATE id=qa power=520 tier=3\nFILTER\nREPORT\n"
        "ROLLBACK steps=1\nREMOVE id=qb\nROLLBACK steps=2\nREPORT\nEXIT",
        "Two registrations followed by update, query, and nested rollback."))
    records.append(case(
        "03_func_registry_defaults", "functional",
        "REGISTER id=plain\nREGISTER id=weak power=0\n"
        "REGISTER id=strong power=999 skill=999 time=1 tier=5\n"
        "REGISTER id=sparse skill=100\nFILTER\nREPORT id=plain\nREPORT\nEXIT",
        "Registration defaults and maximum attribute values."))
    records.append(case(
        "04_func_update_paths", "functional",
        "REGISTER id=e1 power=1 skill=1 time=240 tier=1\n"
        "UPDATE id=e1 power=999\nUPDATE id=e1 skill=999 time=1\n"
        "UPDATE id=e1 tier=5\nREPORT id=e1\nFILTER grade=EPIC\n"
        "ROLLBACK steps=4\nREPORT id=e1\nEXIT",
        "Each UPDATE branch and a four-action rollback of all edits."))
    records.append(case(
        "05_func_filter_sorting", "functional",
        "REGISTER id=k-a power=100 skill=0 time=240 tier=1\n"
        "REGISTER id=k-b power=100 skill=0 time=240 tier=1\n"
        "REGISTER id=k-c power=100 skill=0 time=240 tier=1\n"
        "FILTER\nUPDATE id=k-c tier=3\nFILTER min_score=40\n"
        "FILTER tier=1\nFILTER grade=EASY\nEXIT",
        "Descending-score order with ascending-id tie breaks."))
    records.append(case(
        "06_func_rollback_chain", "functional",
        "REGISTER id=r1 power=10 skill=10\nREGISTER id=r2 power=200\n"
        "REGISTER id=r3 power=700 skill=300 time=30 tier=4\n"
        "REMOVE id=r2\nUPDATE id=r1 tier=5\nFILTER\nROLLBACK steps=1\n"
        "ROLLBACK steps=1\nREPORT\nROLLBACK steps=10\nREPORT\nFILTER\nEXIT",
        "Add, delete, and modify transactions reversed in order."))
    records.append(case(
        "07_func_report_detail", "functional",
        "REGISTER id=detail power=650 skill=420 time=15 tier=4\n"
        "UPDATE id=detail time=239\nREPORT id=detail\nFILTER grade=EPIC\n"
        "REMOVE id=detail\nREPORT id=detail\nREGISTER id=detail power=5\n"
        "REPORT id=detail\nEXIT",
        "Detailed report fields survive an update and delete/recreate cycle."))
    records.append(case(
        "08_func_aggregate_stats", "functional",
        "REGISTER id=s1 power=0 skill=0\nREGISTER id=s2 power=100\n"
        "REGISTER id=s3 power=288\nREGISTER id=s4 power=600 skill=100\n"
        "REPORT\nREMOVE id=s2\nREPORT\nREGISTER id=s5 power=999 skill=999 time=1 tier=5\n"
        "REPORT\nEXIT",
        "Even and odd aggregate medians plus percentile rollups."))
    records.append(case(
        "09_func_remove_reuse", "functional",
        "REGISTER id=x power=250 skill=50 tier=2\nREMOVE id=x\n"
        "REGISTER id=x power=700 skill=0 time=10 tier=5\n"
        "FILTER\nREPORT id=x\nROLLBACK\nREPORT\nROLLBACK\nREPORT id=x\nEXIT",
        "Removing and reusing an id creates reversible add/delete history."))
    records.append(case(
        "10_func_filter_ranges", "functional",
        "REGISTER id=f1 power=0 skill=0 time=240 tier=1\n"
        "REGISTER id=f2 power=200 skill=0 time=200 tier=2\n"
        "REGISTER id=f3 power=500 skill=200 time=100 tier=3\n"
        "REGISTER id=f4 power=999 skill=500 time=30 tier=4\n"
        "FILTER min_score=50\nFILTER max_score=250\n"
        "FILTER min_score=100 max_score=100\n"
        "FILTER tier=2 grade=EASY\nFILTER tier=5\nEXIT",
        "Independent lower, upper, exact, and compound range predicates."))
    records.append(case(
        "11_edge_empty", "boundary",
        "\nFILTER\nREPORT\nROLLBACK\nFILTER tier=5\nREPORT id=ghost\n"
        "REGISTER id=solo\nFILTER\nREPORT\nEXIT",
        "Queries against an empty repository before the first insertion."))
    records.append(case(
        "12_edge_thresholds", "boundary",
        register("q150", 375, 0, 240, 1) + "\n" +
        register("q151", 378, 0, 240, 1) + "\n" +
        register("q350", 875, 0, 240, 1) + "\n" +
        register("q351", 878, 0, 240, 1) + "\n" +
        register("q600", 999, 268, 240, 4) + "\n" +
        register("q601", 999, 272, 240, 4) + "\n" +
        "FILTER grade=EASY\nFILTER min_score=151 max_score=350\n"
        "FILTER grade=HARD\nFILTER min_score=601\nREPORT\nREPORT id=q600\nEXIT",
        "Exact <= and > sweeps at score boundaries 150, 350, and 600."))
    records.append(case(
        "13_edge_zero_neg_extremes", "boundary",
        "REGISTER id=zero power=0 skill=0 time=240 tier=1\n"
        "REGISTER id=maximum power=999 skill=999 time=1 tier=5\n"
        "REGISTER id=neg power=-1\nREGISTER id=neg power=1\n"
        "REGISTER id=too_big power=1000\nREGISTER id=t0 time=0\n"
        "REGISTER id=t6 tier=6\nREGISTER id=s999 skill=999 time=240 tier=1\n"
        "REPORT id=maximum\nFILTER min_score=0 max_score=9999\n"
        "ROLLBACK steps=3\nREPORT\nEXIT",
        "Zero and maximum values with rejected negative and out-of-range inputs."))
    records.append(case(
        "14_edge_single_and_ties", "boundary",
        "REGISTER id=only power=333 skill=111 time=100 tier=3\n"
        "FILTER\nREPORT\nREPORT id=only\n"
        "REGISTER id=tie-a power=100\nREGISTER id=tie-b power=100\n"
        "REGISTER id=tie-c power=100\nFILTER grade=EASY\n"
        "FILTER min_score=40 max_score=40\nEXIT",
        "Single-entity statistics and equal-score multi-key ties."))
    records.append(case(
        "15_cf_early_exits", "control_flow",
        "\nREGISTER id=early power=10\nREPORT\nEXIT\n"
        "REGISTER id=after power=999\nREMOVE id=missing\nFILTER\n",
        "EXIT short-circuits the loop so trailing commands are never read."))
    records.append(case(
        "16_cf_loop_continue_break", "control_flow",
        "no_such_command\nREGISTER id=g1 power=50\n\n"
        "UPDATE id=absent power=1\nEXIT trailing=yes\n"
        "REGISTER id=g2 power=150 skill=50\nFILTER\nQUIT",
        "Unknown and failing lines continue the loop; guarded EXIT then QUIT breaks."))
    records.append(case(
        "17_err_syntax_args", "error_handling",
        "REGISTER\nREGISTER id=a id=b\nREGISTER id=a speed=4\n"
        "REGISTER id=!bad power=1\nupdate id=a\n"
        "REGISTER id=fraction power=1.5\nREGISTER id=missing power=\n"
        "REPORT extra=1\nREGISTER id=ok power=12 skill=8\n"
        "FILTER\nREPORT id=ok\nEXIT",
        "Malformed keys, duplicate keys, bad ids, types, and commands recover."))
    records.append(case(
        "18_err_domain_recovery", "error_handling",
        "REGISTER id=d power=100\nREGISTER id=d power=200\n"
        "UPDATE id=none power=1\nREMOVE id=none\nREPORT id=none\n"
        "FILTER min_score=200 max_score=100\nFILTER grade=RARE\n"
        "ROLLBACK steps=0\nUPDATE id=d\nUPDATE id=d power=900 tier=5\n"
        "ROLLBACK steps=1\nFILTER\nREPORT\nEXIT",
        "Duplicate, missing-id, range, enum, and empty-update failures recover."))
    return records


def build_stress_scale():
    """Generate one long mixed workload of roughly 650 commands."""
    lines = []
    for index in range(650):
        qid = f"scale-{index % 180}"
        choice = RNG.randrange(100)
        if choice < 38:
            lines.append(register(
                qid, RNG.randrange(1000), RNG.randrange(1000),
                RNG.randrange(1, 241), RNG.randrange(1, 6)))
        elif choice < 64:
            lines.append(
                f"UPDATE id={qid} power={RNG.randrange(1000)} "
                f"skill={RNG.randrange(1000)} time={RNG.randrange(1, 241)}")
        elif choice < 77:
            lines.append(f"REMOVE id={qid}")
        elif choice < 88:
            low = RNG.randrange(0, 700)
            lines.append(f"FILTER min_score={low} max_score={low + 250}")
        elif choice < 95:
            lines.append("REPORT" if RNG.random() < 0.6 else f"REPORT id={qid}")
        else:
            lines.append(f"ROLLBACK steps={RNG.randrange(1, 6)}")
    lines.append("REPORT")
    lines.append("EXIT")
    return "\n".join(lines)


def build_stress_churn():
    """Generate repeated create/update/remove/query/rollback cycles."""
    lines = []
    for cycle in range(92):
        first = f"churn-{cycle % 32}"
        second = f"churn-{(cycle + 7) % 32}"
        lines.append(register(
            first, (cycle * 37) % 1000, (cycle * 53) % 1000,
            1 + (cycle % 240), 1 + (cycle % 5)))
        lines.append(f"UPDATE id={first} power={(cycle * 91) % 1000} tier={1 + (cycle % 5)}")
        lines.append(register(second, (cycle * 29) % 1000, (cycle * 17) % 1000,
                              1 + ((cycle + 11) % 240), 1 + ((cycle + 2) % 5)))
        lines.append(f"REMOVE id={second}")
        lines.append(f"ROLLBACK steps={1 + (cycle % 3)}")
        lines.append(f"FILTER min_score={(cycle * 13) % 400}")
        if cycle % 7 == 0:
            lines.append("REPORT")
        elif cycle % 5 == 0:
            lines.append(f"REPORT id={first}")
    lines.append("REPORT")
    lines.append("EXIT")
    return "\n".join(lines)


def main():
    """Write all input files and the complete manifest."""
    records = build_static()
    records.append(case(
        "19_stress_scale", "stress", build_stress_scale(),
        "650 deterministic mixed registrations, edits, filters, and rollbacks."))
    records.append(case(
        "20_stress_adversarial_churn", "stress", build_stress_churn(),
        "Repeated create/update/remove/rollback/query cycles across colliding ids."))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p421_quest_difficulty_generator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    (ROOT / "tests" / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(records)} cases")


if __name__ == "__main__":
    main()
