#!/usr/bin/env python3
"""Generate the deterministic Model-B TaskTracker semantic case suite."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
TASK_ID = "p283_tasktracker"
RNG = random.Random(7777)
ENTRIES = []


def add_case(case_id, tag, description, lines):
    """Write one input file and register its manifest entry."""
    text = "\n".join(lines)
    if not text.endswith("\n"):
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_cases():
    """Create all twenty required semantic cases."""
    add_case("01_smoke_basic", "smoke", "Register and update two tasks, then report.",
             ["REGISTER t1 Alpha 3 30 60", "REGISTER t2 Beta 5 20 120",
              "UPDATE t1 progress=40", "FILTER status=ACTIVE", "REPORT", "EXIT"])
    add_case("02_smoke_workflow", "smoke", "Multi-command lifecycle with ranking and rollback.",
             ["REGISTER a Inbox 2 15 0", "REGISTER b Design 4 25 30",
              "UPDATE b progress=60", "FILTER min_priority=2",
              "LEADERBOARD 2", "ROLLBACK 1", "REPORT", "EXIT"])
    add_case("03_func_register_update", "functional", "Register and atomically retime a task.",
             ["REGISTER plan Roadmap 4 45 120", "UPDATE plan priority=5",
              "UPDATE plan duration=60 start=90 progress=25",
              "FILTER priority=5", "REPORT", "EXIT"])
    add_case("04_func_filter_predicates", "functional", "Exercise every inclusive FILTER predicate.",
             ["REGISTER a Alpha 1 10 0", "REGISTER b Beta 2 10 20",
              "REGISTER c Gamma 3 10 40", "REGISTER d Delta 4 10 60",
              "REGISTER e Echo 5 10 100", "REGISTER f Foxtrot 4 10 120",
              "UPDATE c progress=100", "UPDATE e progress=40",
              "FILTER status=DONE", "FILTER priority=4",
              "FILTER min_priority=4 max_start=70",
              "FILTER min_start=50 max_start=110",
              "FILTER status=ACTIVE min_priority=3", "EXIT"])
    add_case("05_func_sort_ties", "functional", "Filter ordering by start, priority, and id.",
             ["REGISTER z Zed 2 10 0", "REGISTER a Able 5 10 20",
              "REGISTER m Mike 5 10 40", "REGISTER b Bravo 1 10 60",
              "FILTER status=ANY", "FILTER min_priority=1", "REPORT", "EXIT"])
    add_case("06_func_leaderboard", "functional", "Ranking score and priority tie-break.",
             ["REGISTER early Early 3 20 0", "REGISTER mid Middle 5 10 30",
              "REGISTER late Late 4 40 60", "REGISTER done Finished 4 10 100",
              "UPDATE done progress=100", "LEADERBOARD 3", "LEADERBOARD 9",
              "EXIT"])
    add_case("07_func_rollback_chain", "functional", "Consume nested journal snapshots.",
             ["REGISTER a Alpha 2 10 0", "REGISTER b Beta 3 10 20",
              "UPDATE a progress=50", "REMOVE b", "FILTER status=ANY",
              "ROLLBACK 1", "FILTER status=ANY", "ROLLBACK 2",
              "FILTER status=ANY", "ROLLBACK 1", "ROLLBACK 1", "EXIT"])
    add_case("08_func_update_atomic", "functional", "Rejected updates must not partially mutate.",
             ["REGISTER a Alpha 3 20 0", "REGISTER b Beta 2 10 30",
              "UPDATE a nope=7", "UPDATE a progress=10 progress=20",
              "UPDATE b start=10", "UPDATE a progress=70 priority=4",
              "FILTER status=ANY", "REPORT", "EXIT"])
    add_case("09_func_report_metrics", "functional", "Integer report rollups on six tasks.",
             ["REGISTER t1 One 1 10 0", "REGISTER t2 Two 2 20 20",
              "REGISTER t3 Three 3 30 40", "REGISTER t4 Four 4 40 60",
              "REGISTER t5 Five 5 50 100", "REGISTER t6 Six 2 60 140",
              "UPDATE t1 progress=100", "UPDATE t3 progress=55",
              "UPDATE t5 progress=99", "REPORT", "LEADERBOARD 4", "EXIT"])
    add_case("10_func_cross_state", "functional", "Removal, ranking, and report after churn.",
             ["REGISTER a Alpha 4 30 0", "REGISTER b Beta 2 20 40",
              "REGISTER c Gamma 5 10 80", "UPDATE a progress=100",
              "REMOVE b", "LEADERBOARD 5", "FILTER min_priority=2",
              "REPORT", "ROLLBACK 1", "LEADERBOARD 2", "EXIT"])
    add_case("11_edge_empty", "boundary", "Queries on a pristine engine.",
             ["", "FILTER", "LEADERBOARD 1", "REPORT", "ROLLBACK 1",
              "REMOVE ghost", "EXIT"])
    add_case("12_edge_thresholds", "boundary", "Exact 0, 1, 99, 100, 1440 boundaries.",
             ["REGISTER exact Edge 1 480 960", "REGISTER tiny Tiny 5 1 0",
              "UPDATE tiny progress=1", "FILTER status=ACTIVE",
              "UPDATE tiny progress=99", "FILTER status=ACTIVE",
              "UPDATE tiny progress=100", "FILTER status=DONE",
              "FILTER min_priority=5", "FILTER priority=1",
              "UPDATE tiny progress=101", "UPDATE tiny duration=0",
              "UPDATE exact start=961", "REGISTER overflow Over 2 2 1439",
              "REMOVE exact", "REPORT", "EXIT"])
    add_case("13_edge_zero_neg_extremes", "boundary", "Signed, zero, and out-of-range values.",
             ["REGISTER ok Okay 3 10 0", "REGISTER neg Neg -1 10 20",
              "REGISTER zero Zero 0 10 40", "REGISTER dur Dur 3 481 60",
              "REGISTER late Late 3 1 1441", "UPDATE ok progress=-1",
              "UPDATE ok progress=101", "UPDATE ok start=1435",
              "UPDATE ok duration=480 priority=0", "FILTER min_start=0 max_start=0",
              "FILTER priority=0", "REPORT", "EXIT"])
    add_case("14_edge_single_and_ties", "boundary", "Single-task rollups and leaderboard ties.",
             ["REGISTER solo Solo 3 10 0", "FILTER", "LEADERBOARD 1",
              "UPDATE solo progress=100", "LEADERBOARD 1", "REPORT",
              "REGISTER tie1 Early 5 20 180",
              "REGISTER tie2 Almost 4 40 60",
              "UPDATE tie2 progress=99", "LEADERBOARD 2", "EXIT"])
    add_case("15_cf_early_exits", "control_flow", "EXIT truncates the stream immediately.",
             ["REGISTER a Alive 2 10 0", "FILTER status=PENDING", "",
              "EXIT", "REGISTER ignored Ignored 5 10 30", "REPORT",
              "QUIT"])
    add_case("16_cf_loop_continue_break", "control_flow", "Failures continue, mutations recover.",
             ["REGISTER r Ready 3 10 0", "REGISTER s Second 2 10 20",
              "FILTER status=DONE", "UPDATE ghost progress=10",
              "UPDATE r progress=50 priority=4", "FILTER min_priority=4",
              "REMOVE ghost", "REMOVE s", "ROLLBACK 0", "ROLLBACK 1",
              "FILTER", "REPORT", "REMOVE r", "ROLLBACK 3", "QUIT"])
    add_case("17_err_syntax_args", "error_handling", "Malformed command and argument recovery.",
             ["BOGUS", "REGISTER", "REGISTER a Alpha 3", "REGISTER one One 3 10",
              "REGISTER bad! Bad 3 10 0", "UPDATE", "UPDATE a",
              "UPDATE a progress", "UPDATE a progress=10 progress=20",
              "UPDATE a nope=1", "FILTER wat=1", "FILTER priority=x",
              "LEADERBOARD", "LEADERBOARD 0", "LEADERBOARD 101",
              "REPORT extra", "REMOVE", "REGISTER a Alpha 3 10 0",
              "REPORT", "EXIT"])
    add_case("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery.",
             ["REGISTER a Alpha 3 10 0", "REGISTER a Duplicate 3 10 20",
              "REGISTER b Beta 3 10 5", "REGISTER c Charlie 3 10 10",
              "UPDATE a priority=9 start=100 duration=20",
              "UPDATE a progress=100", "UPDATE a duration=481",
              "ROLLBACK 5", "ROLLBACK 2", "FILTER status=PENDING",
              "UPDATE ghost progress=1", "REGISTER d Delta 5 20 30",
              "REPORT", "EXIT"])

    stress_lines = []
    for index in range(180):
        stress_lines.append("REGISTER t{:03d} Task{:03d} {} 5 {}".format(
            index, index, RNG.randint(1, 5), index * 7))
    for index in range(180):
        stress_lines.append("UPDATE t{:03d} progress={}".format(
            index, RNG.choice([0, 1, 25, 50, 75, 99, 100])))
    for index in range(100):
        stress_lines.append("FILTER {} {}={} max_start={}".format(
            RNG.choice(["status=ANY", "status=ACTIVE", "status=DONE"]),
            RNG.choice(["priority", "min_priority"]), RNG.randint(1, 5),
            RNG.randint(0, 1440)))
    for _ in range(40):
        stress_lines.append("LEADERBOARD {}".format(RNG.randint(1, 100)))
    for _ in range(40):
        stress_lines.append("REPORT")
    stress_lines.append("EXIT")
    add_case("19_stress_scale", "stress", "540 deterministic mixed commands at scale.",
             stress_lines)

    churn = []
    for index in range(80):
        churn.append("REGISTER c{:03d} Churn{:03d} {} 8 {}".format(
            index, index, RNG.randint(1, 5), index * 18))
    for cycle in range(100):
        target = cycle % 80
        churn.append("UPDATE c{:03d} progress={}".format(
            target, RNG.choice([5, 20, 50, 80, 100])))
        churn.append("FILTER {} min_priority={}".format(
            RNG.choice(["status=ANY", "status=ACTIVE"]), RNG.randint(1, 5)))
        victim = (cycle + 17) % 80
        churn.append("REMOVE c{:03d}".format(victim))
        churn.append("ROLLBACK 2")
        if cycle % 10 == 0:
            churn.append("LEADERBOARD 4")
        if cycle % 10 == 5:
            churn.append("REPORT")
    churn.append("EXIT")
    add_case("20_stress_adversarial_churn", "stress",
             "581 interleaved create/update/remove/rollback/query cycles.", churn)


def main():
    """Generate inputs and the machine-readable manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    build_cases()
    manifest = {"schema_version": "2.0", "task_id": TASK_ID,
                "default_timeout_ms": 2000, "float_tol": None,
                "cases": ENTRIES}
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(ENTRIES)))


if __name__ == "__main__":
    main()
