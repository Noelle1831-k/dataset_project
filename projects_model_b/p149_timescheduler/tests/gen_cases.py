"""Deterministic generator for the 20-case TimeScheduler conformance suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES_DIR = ROOT / "tests" / "cases"
RNG = random.Random(7777)
CASES = []
CASES_DIR.mkdir(parents=True, exist_ok=True)


def add_case(case_id, tag, description, lines):
    """Register one case and write its input file."""
    text = "\n".join(lines) + "\n"
    (CASES_DIR / (case_id + ".in")).write_text(text, encoding="utf-8")
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


add_case(
    "01_smoke_basic",
    "smoke",
    "Register, inspect, and report a small task set.",
    [
        "REGISTER a Alpha 80 60",
        "REGISTER b Beta 55 30",
        "INSPECT a",
        "REPORT",
        "EXIT",
    ],
)
add_case(
    "02_smoke_workflow",
    "smoke",
    "Stateful register, update, schedule, filter, rollback, and rank flow.",
    [
        "REGISTER focus DeepWork 90 120",
        "REGISTER email Inbox 40 30",
        "UPDATE focus status ACTIVE",
        "SCHEDULE focus 540",
        "SCHEDULE email 660",
        "FILTER scheduled=yes sort=start",
        "REPORT",
        "ROLLBACK 1",
        "INSPECT email",
        "LEADERBOARD 2",
        "EXIT",
    ],
)
add_case(
    "03_func_crud_fields",
    "functional",
    "Exercise every mutable field and canonical inspection.",
    [
        "REGISTER t1 Draft 10 15",
        "UPDATE t1 title Revised",
        "UPDATE t1 priority 99",
        "UPDATE t1 duration 45",
        "UPDATE t1 status ACTIVE",
        "UPDATE t1 status DONE",
        "INSPECT t1",
        "FILTER status=DONE sort=title",
        "REPORT",
        "REMOVE t1",
        "REPORT",
        "EXIT",
    ],
)
add_case(
    "04_func_schedule_conflicts",
    "functional",
    "Adjacent blocks fit, overlapping blocks fail, and removal frees time.",
    [
        "REGISTER A Alpha 50 60",
        "REGISTER B Beta 50 60",
        "REGISTER C Gamma 50 60",
        "SCHEDULE A 600",
        "SCHEDULE B 660",
        "SCHEDULE C 630",
        "SCHEDULE C 0",
        "REMOVE A",
        "SCHEDULE C 600",
        "INSPECT C",
        "FILTER scheduled=yes sort=start order=asc",
        "REPORT",
        "EXIT",
    ],
)
add_case(
    "05_func_filter_sort",
    "functional",
    "Predicate combinations, every sort key, order, and limit.",
    [
        "REGISTER p0 Zero 0 5",
        "REGISTER p1 One 25 10",
        "REGISTER p2 Two 50 15",
        "REGISTER p3 Three 75 20",
        "REGISTER p4 Four 100 25",
        "SCHEDULE p4 0",
        "SCHEDULE p2 100",
        "FILTER priority>=50 sort=priority order=desc limit=2",
        "FILTER priority<=25 sort=duration order=desc",
        "FILTER status=PENDING scheduled=no sort=id order=desc limit=3",
        "FILTER status=ACTIVE",
        "FILTER scheduled=yes sort=start",
        "EXIT",
    ],
)
add_case(
    "06_func_rollback_chain",
    "functional",
    "Restore snapshots across a mixed mutation chain.",
    [
        "REGISTER a Alpha 10 10",
        "REGISTER b Beta 20 20",
        "SCHEDULE a 0",
        "UPDATE b status DONE",
        "UPDATE a priority 90",
        "ROLLBACK 1",
        "INSPECT a",
        "ROLLBACK 2",
        "INSPECT a",
        "INSPECT b",
        "REGISTER c Gamma 30 30",
        "ROLLBACK 3",
        "REPORT",
        "EXIT",
    ],
)
add_case(
    "07_func_leaderboard_ties",
    "functional",
    "Deterministic ranking with priority, duration, and id ties.",
    [
        "REGISTER zb Tie 80 30",
        "REGISTER za Tie 80 30",
        "REGISTER zc Tie 80 20",
        "REGISTER zd High 90 90",
        "REGISTER ze Low 10 5",
        "LEADERBOARD 4",
        "FILTER sort=priority order=desc",
        "LEADERBOARD 99",
        "EXIT",
    ],
)
add_case(
    "08_func_report_stats",
    "functional",
    "Even-count median, p90, completion, and utilization arithmetic.",
    [
        "REGISTER r1 A 10 10",
        "REGISTER r2 B 20 20",
        "REGISTER r3 C 30 30",
        "REGISTER r4 D 40 40",
        "UPDATE r1 status DONE",
        "UPDATE r2 status ACTIVE",
        "SCHEDULE r3 0",
        "SCHEDULE r4 100",
        "REPORT",
        "REMOVE r3",
        "REPORT",
        "EXIT",
    ],
)
add_case(
    "09_func_cross_state",
    "functional",
    "Updates, removal, and schedule reuse across commands.",
    [
        "REGISTER x One 60 45",
        "REGISTER y Two 70 45",
        "SCHEDULE x 0",
        "UPDATE y duration 45",
        "UPDATE x status DONE",
        "REMOVE x",
        "SCHEDULE y 0",
        "INSPECT y",
        "FILTER status=PENDING",
        "REPORT",
        "EXIT",
    ],
)
add_case(
    "10_func_rollback_churn",
    "functional",
    "Rollback restores data and subsequent mutations continue cleanly.",
    [
        "REGISTER k1 K 40 20",
        "REGISTER k2 L 41 20",
        "UPDATE k1 priority 70",
        "REMOVE k2",
        "ROLLBACK 2",
        "INSPECT k1",
        "INSPECT k2",
        "UPDATE k2 status ACTIVE",
        "SCHEDULE k2 1200",
        "ROLLBACK 1",
        "REMOVE k1",
        "ROLLBACK 1",
        "LEADERBOARD 3",
        "REPORT",
        "EXIT",
    ],
)
add_case(
    "11_edge_empty",
    "boundary",
    "Empty registry and ignored blank input lines.",
    [
        "",
        "REPORT",
        "FILTER status=PENDING",
        "FILTER priority>=0 limit=1",
        "LEADERBOARD 5",
        "",
        "REPORT",
        "EXIT",
    ],
)
add_case(
    "12_edge_thresholds",
    "boundary",
    "Exact lower, upper, and day-boundary comparisons.",
    [
        "REGISTER z0 Zero 0 1",
        "REGISTER z100 Max 100 1440",
        "SCHEDULE z0 1439",
        "SCHEDULE z100 0",
        "FILTER priority=0",
        "FILTER priority>=100",
        "FILTER priority<=0",
        "FILTER limit=100",
        "UPDATE z0 duration 2",
        "UPDATE z0 priority 100",
        "UPDATE z0 priority 0",
        "REPORT",
        "EXIT",
    ],
)
add_case(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Reject negative, zero, and oversized scalar values, then recover.",
    [
        "REGISTER bad0 Neg  -1 10",
        "REGISTER bad1 Zero 10 0",
        "REGISTER bad2 Huge 101 10",
        "SCHEDULE bad0 -1",
        "SCHEDULE bad0 1440",
        "REGISTER ok Valid 1 1",
        "SCHEDULE ok 0",
        "UPDATE ok priority -1",
        "UPDATE ok priority 101",
        "UPDATE ok duration 0",
        "FILTER priority>=-1",
        "FILTER limit=0",
        "LEADERBOARD 0",
        "REPORT",
        "EXIT",
    ],
)
add_case(
    "14_edge_single_and_ties",
    "boundary",
    "Single-entity median and all-criterion tie behavior.",
    [
        "REGISTER only Solo 55 33",
        "INSPECT only",
        "FILTER status=PENDING sort=start",
        "LEADERBOARD 1",
        "REPORT",
        "REGISTER ta Tie 55 33",
        "REGISTER tb Tie 55 33",
        "FILTER sort=title order=desc",
        "FILTER sort=priority order=desc",
        "LEADERBOARD 2",
        "EXIT",
    ],
)
add_case(
    "15_cf_early_exits",
    "control_flow",
    "EXIT stops input immediately and suppresses trailing commands.",
    [
        "REGISTER a A 1 1",
        "EXIT",
        "REPORT",
        "REGISTER ignored B 2 2",
        "LEADERBOARD 5",
    ],
)
add_case(
    "16_cf_loop_continue_break",
    "control_flow",
    "Invalid lines and failed guards do not terminate the stream.",
    [
        "",
        "REGISTER loop A 1 1",
        "NOPE",
        "UPDATE missing priority 5",
        "REGISTER loop A 1 1",
        "FILTER scheduled=no",
        "SCHEDULE loop 0",
        "FILTER scheduled=yes",
        "FILTER limit=0",
        "UPDATE loop status ACTIVE",
        "UPDATE loop status DONE",
        "FILTER status=DONE",
        "LEADERBOARD 1",
        "QUIT",
    ],
)
add_case(
    "17_err_syntax_args",
    "error_handling",
    "Bad arity, tokens, keys, and then valid recovery.",
    [
        "REGISTER",
        "REGISTER a A 10",
        "REGISTER a A 10 10 extra",
        "UPDATE a",
        "UPDATE a mystery 1",
        "FILTER",
        "FILTER bogus=1",
        "FILTER priority>=x",
        "REGISTER good Good 10 10",
        "UPDATE good priority 20",
        "FILTER priority>=20",
        "REPORT",
        "EXIT",
    ],
)
add_case(
    "18_err_domain_recovery",
    "error_handling",
    "Duplicates, missing entities, conflicts, state errors, and recovery.",
    [
        "ROLLBACK 1",
        "INSPECT ghost",
        "REMOVE ghost",
        "REGISTER a A 10 10",
        "REGISTER a Dup 20 20",
        "SCHEDULE a 0",
        "SCHEDULE a 10",
        "UPDATE a status DONE",
        "SCHEDULE a 20",
        "REGISTER b B 20 20",
        "SCHEDULE b 0",
        "SCHEDULE b 20",
        "UPDATE a title Fixed",
        "ROLLBACK 2",
        "INSPECT a",
        "REPORT",
        "EXIT",
    ],
)
stress_scale = []
for index in range(180):
    task_id = "s%03d" % index
    stress_scale.append(
        "REGISTER %s Task%03d %d %d"
        % (task_id, index, RNG.randint(0, 100), RNG.randint(5, 60))
    )
for _ in range(220):
    task_id = "s%03d" % RNG.randint(0, 179)
    marker = RNG.randint(0, 4)
    if marker == 0:
        stress_scale.append("UPDATE %s title Rev%d" % (task_id, RNG.randint(0, 999)))
    elif marker == 1:
        stress_scale.append("UPDATE %s priority %d" % (task_id, RNG.randint(0, 100)))
    elif marker == 2:
        stress_scale.append("UPDATE %s duration %d" % (task_id, RNG.randint(5, 1440)))
    elif marker == 3:
        stress_scale.append("UPDATE %s status %s" % (task_id, RNG.choice(["PENDING", "ACTIVE", "DONE"])))
    else:
        stress_scale.append("INSPECT %s" % task_id)
for _ in range(100):
    stress_scale.append("SCHEDULE s%03d %d" % (RNG.randint(0, 179), RNG.randint(0, 1439)))
for _ in range(50):
    marker = RNG.randint(0, 4)
    if marker == 0:
        stress_scale.append("FILTER priority>=%d sort=priority order=desc limit=5" % RNG.randint(0, 90))
    elif marker == 1:
        stress_scale.append("FILTER status=DONE sort=duration limit=5")
    elif marker == 2:
        stress_scale.append("FILTER scheduled=yes sort=start order=desc limit=5")
    elif marker == 3:
        stress_scale.append("LEADERBOARD 10")
    else:
        stress_scale.append("REPORT")
stress_scale.extend(["REPORT", "FILTER limit=10", "LEADERBOARD 10", "EXIT"])
add_case("19_stress_scale", "stress", "Hundreds of deterministic CRUD, schedule, and query commands.", stress_scale)

stress_churn = []
for index in range(50):
    stress_churn.append(
        "REGISTER c%02d Churn%02d %d %d"
        % (index, index, RNG.randint(0, 100), RNG.randint(3, 60))
    )
for step in range(600):
    task_id = "c%02d" % RNG.randint(0, 89)
    action = RNG.randint(0, 9)
    if action <= 1:
        stress_churn.append(
            "REGISTER n%03d New%03d %d %d"
            % (step, step, RNG.randint(0, 100), RNG.randint(3, 60))
        )
    elif action <= 3:
        stress_churn.append("UPDATE %s priority %d" % (task_id, RNG.randint(0, 100)))
    elif action == 4:
        stress_churn.append("REMOVE %s" % task_id)
    elif action == 5:
        stress_churn.append("SCHEDULE %s %d" % (task_id, RNG.randint(0, 1439)))
    elif action == 6:
        stress_churn.append("ROLLBACK %d" % RNG.randint(1, 4))
    elif action == 7:
        stress_churn.append("FILTER status=PENDING sort=priority order=desc limit=3")
    elif action == 8:
        stress_churn.append("INSPECT %s" % task_id)
    else:
        stress_churn.append(RNG.choice(["REPORT", "LEADERBOARD 5"]))
stress_churn.append("EXIT")
add_case("20_stress_adversarial_churn", "stress", "Interleaved churn with rollback, removal, and queries.", stress_churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p149_timescheduler",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
CASES_DIR.mkdir(parents=True, exist_ok=True)
CASES_DIR.mkdir(parents=True, exist_ok=True)
(ROOT / "tests" / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
)
print("generated %d cases" % len(CASES))
