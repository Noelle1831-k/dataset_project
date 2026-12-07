"""Deterministic case generator for the business task scheduler suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")

CASES = []
RNG = random.Random(2026)
MEMBERS = ["alice", "bob", "carol", "dave", "erin", "frank"]
TITLES = ["Design", "Review", "Deploy", "Audit", "Sprint", "Patch", "Report", "Plan"]


def case(case_id, tag, description, lines):
    CASES.append((case_id, tag, description, lines))


def stress_scale():
    lines = []
    for task_id in range(1, 601):
        member = MEMBERS[(task_id * 7) % len(MEMBERS)]
        title = TITLES[(task_id * 3) % len(TITLES)]
        priority = (task_id % 5) + 1
        deadline = (task_id * 13) % 121
        effort = (task_id % 12) + 1
        lines.append("ADD %d %s %s %d %d %d" % (task_id, title, member, priority, deadline, effort))
        if task_id % 10 == 0:
            lines.append("UPDATE %d %d %d %d" % (task_id, (task_id % 5) + 1, deadline + 5, effort + 2))
        if task_id % 7 == 0:
            lines.append("PROGRESS %d %d" % (task_id, (task_id * 17) % 101))
        if task_id % 11 == 0:
            lines.append("ASSIGN %d %s" % (task_id, MEMBERS[(task_id + 2) % len(MEMBERS)]))
        if task_id % 23 == 0:
            lines.append("DEL %d" % task_id)
    lines.append("LIST ALL ALL")
    lines.append("RANK 40 ALL")
    lines.append("LIST DONE ALL")
    lines.append("STATS 100")
    lines.append("QUIT")
    return lines


def stress_churn():
    lines = []
    for step in range(140):
        task_id = 1000 + step
        member = MEMBERS[step % len(MEMBERS)]
        lines.append("ADD %d %s %s %d %d %d" % (task_id, TITLES[step % 8], member, (step % 5) + 1, step % 90, (step % 9) + 1))
        lines.append("PROGRESS %d %d" % (task_id, (step * 31) % 101))
        if step % 3 == 0:
            lines.append("ASSIGN %d %s" % (task_id, MEMBERS[(step + 3) % len(MEMBERS)]))
        if step % 4 == 0:
            lines.append("UNDO")
        if step % 5 == 0:
            lines.append("DEL %d" % task_id)
        if step % 6 == 0:
            lines.append("UNDO")
        if step % 7 == 0:
            lines.append("RANK 5 ALL")
        if step % 9 == 0:
            lines.append("SCHED %s %d" % (member, 20 + (step % 30)))
        if step % 11 == 0:
            lines.append("STATS %d" % (step % 70))
    lines.append("LIST ALL ALL")
    lines.append("RANK 12 ALL")
    lines.append("QUIT")
    return lines


case("01_smoke_basic", "smoke", "Add three tasks and read listings, ranking and stats.",
     ["ADD 1 Design alice 2 10 5", "ADD 2 Review bob 1 4 3", "ADD 3 Deploy carol 4 30 9",
      "LIST ALL ALL", "RANK 2 ALL", "STATS 20", "QUIT"])

case("02_smoke_workflow", "smoke", "Short add-progress-assign-update-undo workflow.",
     ["ADD 5 Sprint alice 3 15 8", "PROGRESS 5 40", "ASSIGN 5 carol", "UPDATE 5 2 7 6",
      "LIST ACTIVE ALL", "UNDO", "UNDO", "STATS 10", "QUIT"])

case("03_func_add_list", "functional", "Id-ordered insertion and status/member list filters.",
     ["ADD 40 Audit dave 2 20 4", "ADD 10 Plan alice 1 5 2", "ADD 30 Patch alice 3 60 7",
      "LIST ALL ALL", "LIST ALL alice", "LIST OPEN ALL", "ADD 20 Report bob 2 20 4",
      "LIST ALL ALL", "QUIT"])

case("04_func_priority_update", "functional", "Updates change priority, deadline and effort seen by rank.",
     ["ADD 1 Design alice 4 40 9", "ADD 2 Review bob 2 10 3", "ADD 3 Deploy carol 5 80 12",
      "RANK 3 ALL", "UPDATE 1 1 2 3", "RANK 3 ALL", "UPDATE 2 5 90 20", "RANK 3 ALL", "STATS 50", "QUIT"])

case("05_func_progress_status", "functional", "Progress sweeps drive OPEN, ACTIVE and DONE buckets.",
     ["ADD 1 A alice 1 5 2", "ADD 2 B bob 2 6 2", "ADD 3 C carol 3 7 2", "ADD 4 D dave 4 8 2",
      "PROGRESS 1 0", "PROGRESS 2 1", "PROGRESS 3 99", "PROGRESS 4 100",
      "LIST OPEN ALL", "LIST ACTIVE ALL", "LIST DONE ALL", "RANK 5 ALL", "STATS 7", "QUIT"])

case("06_func_assign_reassign", "functional", "Reassignment moves tasks between member views and plans.",
     ["ADD 1 A alice 3 10 4", "ADD 2 B alice 1 5 3", "ADD 3 C bob 2 8 6",
      "ASSIGN 1 bob", "ASSIGN 3 alice", "LIST ALL bob", "RANK 5 bob", "SCHED alice 10",
      "SCHED bob 10", "QUIT"])

case("07_func_delete_lookup", "functional", "Delete removes tasks, missing ids error, undo restores.",
     ["ADD 1 A alice 1 5 2", "ADD 2 B bob 2 6 3", "ADD 3 C carol 3 7 4",
      "DEL 2", "DEL 2", "DEL 9", "LIST ALL ALL", "UNDO", "LIST ALL ALL", "SCHED bob 5", "QUIT"])

case("08_func_ranking_tiebreak", "functional", "Equal priority and deadline fall back to ascending id.",
     ["ADD 9 Tie alice 2 5 1", "ADD 3 Tie bob 2 5 1", "ADD 7 Tie carol 2 5 1",
      "RANK 2 ALL", "RANK 5 ALL", "ADD 5 Soon dave 1 100 1", "RANK 4 ALL", "QUIT"])

case("09_func_sched_capacity", "functional", "Greedy capacity packing admits exact fits and skips overflow.",
     ["ADD 1 A alice 1 5 4", "ADD 2 B alice 2 6 3", "ADD 3 C alice 3 7 2", "ADD 4 D alice 4 8 5",
      "SCHED alice 7", "SCHED alice 4", "SCHED alice 100", "SCHED ghost 10", "QUIT"])

case("10_func_undo_chain", "functional", "Five mutations unwound in reverse order restore the start state.",
     ["ADD 1 A alice 2 10 5", "UPDATE 1 1 3 2", "ASSIGN 1 bob", "PROGRESS 1 60", "DEL 1",
      "LIST ALL ALL", "UNDO", "LIST ALL ALL", "UNDO", "UNDO", "UNDO", "UNDO", "LIST ALL ALL", "STATS 20", "QUIT"])

case("11_edge_empty", "boundary", "Blank and whitespace-only input produces no output.",
     ["   ", "\t", ""])

case("12_edge_thresholds", "boundary", "Every inclusive limit plus one-step violations.",
     ["ADD 1 T a 1 0 1", "ADD 2 T b 5 100000 10000", "PROGRESS 1 100", "PROGRESS 2 0",
      "ADD 3 T c 0 0 1", "ADD 4 T c 1 100001 1", "ADD 5 T c 1 0 10001", "ADD 6 T c 6 0 1",
      "UPDATE 1 1 100000 10000", "STATS 0", "STATS 1000000", "RANK 1000 ALL", "SCHED a 100000", "QUIT"])

case("13_edge_zero_neg_extremes", "boundary", "Zero and negative integers rejected, then state recovers.",
     ["ADD 0 T a 1 0 1", "ADD -5 T a 1 0 1", "ADD 1 T a 1 0 1", "PROGRESS 1 -1",
      "RANK 0 ALL", "SCHED bob 0", "LIST FOO ALL", "STATS -1", "UNDO", "LIST ALL ALL", "QUIT"])

case("14_edge_single_and_ties", "boundary", "Single task ranking, oversized k and unknown member plan.",
     ["ADD 7 Only solo 1 0 1", "RANK 1 ALL", "RANK 5 ALL", "RANK 5 ghost",
      "SCHED solo 1", "SCHED solo 2", "STATS 0", "STATS 1", "QUIT"])

case("15_cf_early_exits", "control_flow", "Case-insensitive commands and QUIT stopping the stream.",
     ["add 1 A a 1 2 3", "LiSt", "PROGRESS 1 50", "LIST active all", "QUIT", "ADD 9 late x 1 1 1"])

case("16_cf_loop_continue_break", "control_flow", "Filters skip non-matching tasks and QUIT args are rejected.",
     ["ADD 1 A alice 1 5 2", "ADD 2 B bob 2 6 3", "ADD 3 C alice 3 7 4", "ADD 4 D bob 4 8 5",
      "PROGRESS 2 100", "LIST ACTIVE ALL", "LIST ALL bob", "LIST DONE ALL", "SCHED alice 3",
      "QUIT now", "STATS 6", "QUIT"])

case("17_err_syntax_args", "error_handling", "Unknown commands, bad arity, bad integers and bad words.",
     ["BOGUS x y", "ADD 1 A a 1 2", "ADD 1 A a 1 2 3 4", "ADD x A a 1 2 3", "ADD 1 A a one 2 3",
      "ADD 1 bad!title a 1 2 3", "UPDATE 1 1 2", "ASSIGN 1", "PROGRESS 1", "DEL",
      "UNDO extra", "STATS", "RANK 2", "LIST OPEN", "SCHED bob", "QUIT"])

case("18_err_domain_recovery", "error_handling", "Duplicate ids and unknown ids error before valid recovery.",
     ["ADD 2 Dup a 1 2 3", "ADD 2 Dup b 1 2 3", "UPDATE 99 1 2 3", "ASSIGN 98 bob",
      "PROGRESS 97 50", "DEL 96", "UNDO", "ADD 3 Keep a 2 5 4", "PROGRESS 3 100",
      "LIST ALL ALL", "STATS 6", "QUIT"])

case("19_stress_scale", "stress", "Six hundred adds with interleaved updates, progress, reassignment and deletes.",
     stress_scale())

case("20_stress_adversarial_churn", "stress", "Interleaved add/progress/assign/delete/undo/rank/sched churn.",
     stress_churn())


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p402_business_task_scheduler",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, description, lines in CASES:
        payload = "\n".join(lines)
        if payload:
            payload += "\n"
        with open(os.path.join(CASE_DIR, case_id + ".in"), "w", encoding="utf-8") as handle:
            handle.write(payload)
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
