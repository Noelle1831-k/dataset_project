"""Generate the deterministic ScheduleTracker acceptance corpus (seed 7777)."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
rng = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)
records = []


def save(case_id, tag, description, lines):
    """Write one input file and append its manifest record."""
    path = CASES / (case_id + ".in")
    text = "\n".join(lines)
    if text:
        text += "\n"
    path.write_text(text, encoding="utf-8")
    records.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


save("01_smoke_basic", "smoke", "Register two tasks and inspect report and rank.",
     ["REGISTER 1 Morning_focus 480 60 3",
      "REGISTER 2 Standup 540 30 5",
      "REPORT", "LEADERBOARD 2", "FILTER 500 600 3", "EXIT"])

save("02_smoke_workflow", "smoke", "Create, update, query, and undo one mutation.",
     ["REGISTER 7 Review 600 45 2", "UPDATE 7 660 30 4",
      "REPORT", "ROLLBACK 1", "REPORT", "QUIT"])

save("03_func_register_update", "functional", "Registration, duplicate guard, updates, and missing ids.",
     ["REGISTER 10 Alpha 0 30 1", "REGISTER 11 Beta 30 45 3",
      "REGISTER 10 Again 60 20 5", "UPDATE 11 120 60 5",
      "UPDATE 12 90 15 2", "UPDATE 10 15 25 4",
      "FILTER 0 200 1", "REPORT", "EXIT"])

save("04_func_remove", "functional", "Removal, absent removal, and counters.",
     ["REGISTER 20 A 100 50 2", "REGISTER 21 B 200 40 4",
      "REMOVE 20", "REMOVE 20", "REMOVE 21",
      "REPORT", "FILTER 0 1440 1", "LEADERBOARD 5", "EXIT"])

save("05_func_rollback", "functional", "Layered rollback from update and removal states.",
     ["REGISTER 30 Base 300 30 2", "REGISTER 31 Other 400 50 4",
      "UPDATE 30 320 40 5", "REMOVE 31", "ROLLBACK 1",
      "REPORT", "FILTER 0 1440 1", "ROLLBACK 2",
      "REPORT", "ROLLBACK 99", "REPORT", "EXIT"])

save("06_func_filter", "functional", "Half-open overlap windows and priority floors.",
     ["REGISTER 40 Early 0 60 2", "REGISTER 41 Touch 60 30 1",
      "REGISTER 42 Inside 70 40 5", "REGISTER 43 Late 500 30 4",
      "FILTER 0 60 1", "FILTER 60 120 1", "FILTER 0 1440 4",
      "FILTER 80 90 3", "FILTER 900 1000 1", "EXIT"])

save("07_func_report", "functional", "Odd/even medians, p90, conflict pairs, and utilization.",
     ["REGISTER 50 A 0 10 2", "REGISTER 51 B 10 20 3",
      "REGISTER 52 C 30 30 4", "REGISTER 53 D 60 40 5",
      "REGISTER 54 E 100 50 1", "REPORT", "REMOVE 52", "REPORT",
      "UPDATE 50 55 15 2", "REPORT", "EXIT"])

save("08_func_leaderboard", "functional", "Score ranking, ties, oversized and zero limits.",
     ["REGISTER 60 Low 0 20 1", "REGISTER 61 High 300 40 5",
      "REGISTER 62 Mid 100 30 3", "REGISTER 63 TieA 200 20 2",
      "REGISTER 64 TieB 210 20 2", "LEADERBOARD 3", "LEADERBOARD 10",
      "LEADERBOARD 0", "UPDATE 61 1439 600 5", "LEADERBOARD 2", "EXIT"])

save("09_func_cross_state", "functional", "Interleaved mutations and queries preserve state.",
     ["REGISTER 70 Plan 0 90 2", "FILTER 0 100 2", "UPDATE 70 120 60 5",
      "REGISTER 71 Sync 180 30 3", "REPORT", "REMOVE 70",
      "FILTER 120 200 1", "ROLLBACK 1", "FILTER 0 200 5",
      "UPDATE 71 300 45 1", "REPORT", "EXIT"])

save("10_func_tiebreak", "functional", "Equal scores resolve by priority, duration, start, id.",
     ["REGISTER 9 Zed 50 50 4", "REGISTER 8 Yard 50 50 4",
      "REGISTER 7 Xray 51 50 2", "REGISTER 6 Wood 50 50 4",
      "REGISTER 5 Vale 40 60 4", "LEADERBOARD 10",
      "FILTER 0 1440 1", "EXIT"])

save("11_edge_empty", "boundary", "Only blank lines and empty-registry queries.",
     ["", "   ", "REPORT", "FILTER 0 1440 1", "LEADERBOARD 3",
      "ROLLBACK 5", "REPORT", "EXIT"])

save("12_edge_thresholds", "boundary", "Exact start, duration, priority, and window edges.",
     ["REGISTER 80 First 0 600 1", "REGISTER 81 Second 600 600 5",
      "REGISTER 82 Last 1439 1 1", "FILTER 0 600 1",
      "FILTER 600 1200 1", "FILTER 0 1440 1", "FILTER 1439 1440 1",
      "FILTER 0 1440 5", "LEADERBOARD 0", "REPORT",
      "REGISTER 83 Bad 1440 10 2", "REGISTER 84 Bad 0 601 2",
      "REGISTER 85 Bad 0 10 6", "EXIT"])

save("13_edge_zero_neg_extremes", "boundary", "Zero, negative, malformed, and leading-zero numerics.",
     ["ROLLBACK 0", "ROLLBACK -1", "LEADERBOARD -1",
      "FILTER 1439 1439 2", "REGISTER -1 Neg 0 10 2",
      "REGISTER 90 Zero 0 1 1", "UPDATE 90 -1 10 2",
      "UPDATE 90 0 0 2", "UPDATE 90 0 10 -3",
      "REGISTER 00091 Lead 0 10 2", "LEADERBOARD 0001",
      "FILTER 0 1 1", "REPORT", "EXIT"])

save("14_edge_single_and_ties", "boundary", "One task, zero-step rollback, and duplicate scores.",
     ["REGISTER 95 Solo 719 2 3", "ROLLBACK 0", "ROLLBACK 0",
      "REPORT", "FILTER 719 720 3", "FILTER 720 721 3",
      "LEADERBOARD 1", "UPDATE 95 719 2 3", "ROLLBACK 1",
      "LEADERBOARD 4", "EXIT"])

save("15_cf_early_exits", "control_flow", "Exit/quit short-circuit and guarded arity branches.",
     ["REPORT extra", "REGISTER 100 A 10 20 2",
      "report", "LEADERBOARD", "leaderboard 1",
      "ROLLBACK 0", "QUIT", "REGISTER 101 Ignored 0 5 2",
      "REPORT"])
save("16_cf_loop_continue_break", "control_flow", "Repeated filter guards and rollback loop exhaustion.",
     ["REGISTER 110 A 0 15 5", "REGISTER 111 B 15 15 4",
      "REGISTER 112 C 30 15 3", "REGISTER 113 D 45 15 2",
      "REGISTER 114 E 60 15 1", "UPDATE 114 60 15 5",
      "FILTER 0 75 5", "FILTER 15 60 1", "REMOVE 111",
      "FILTER 0 75 4", "ROLLBACK 2", "FILTER 0 75 4",
      "LEADERBOARD 9", "ROLLBACK 100000", "REPORT", "EXIT"])

save("17_err_syntax_args", "error_handling", "Unknown commands, arity faults, bad labels, and non-integers.",
     ["BOGUS", "REGISTER 1", "REGISTER 1 bad! 0 10 5",
      "REGISTER 2 Good 0 10 5 extra", "UPDATE 3 0 10",
      "UPDATE 3 0 nope 5", "REMOVE", "FILTER 0 60",
      "FILTER 0 60 2 9", "LEADERBOARD", "REPORT x",
      "REGISTER 3 Recover 0 10 5", "REPORT", "EXIT"])

save("18_err_domain_recovery", "error_handling", "Range, duplicate, missing-id errors followed by recovery.",
     ["REGISTER 1 A 0 10 5", "REGISTER 1 B 10 10 3",
      "UPDATE 9 0 10 2", "REMOVE 9", "REGISTER -5 Neg 0 5 1",
      "REGISTER 2 Long 0 9999 2", "FILTER 0 0 2",
      "FILTER 1440 1440 2", "FILTER 0 1440 0", "LEADERBOARD -2",
      "ROLLBACK -1", "ROLLBACK 0",
      "REGISTER 2 Recover 120 30 4", "UPDATE 2 200 20 2",
      "REPORT", "ROLLBACK 1", "REPORT", "EXIT"])

scale = []
for index in range(1, 221):
    task_id = index
    name = "Load_%d" % index
    start = (index * 17) % 1440
    duration = (index * 13) % 600 + 1
    priority = (index * 7) % 5 + 1
    scale.append("REGISTER %d %s %d %d %d" % (task_id, name, start, duration, priority))
for index in range(1, 221):
    task_id = rng.randint(1, 220)
    start = rng.randint(0, 1439)
    duration = rng.randint(1, 600)
    priority = rng.randint(1, 5)
    scale.append("UPDATE %d %d %d %d" % (task_id, start, duration, priority))
for _ in range(60):
    low = rng.randint(0, 1439)
    high = rng.randint(low + 1, 1440)
    minimum = rng.randint(1, 5)
    scale.append("FILTER %d %d %d" % (low, high, minimum))
for _ in range(30):
    scale.append("LEADERBOARD %d" % rng.randint(0, 240))
scale.extend(["REPORT", "ROLLBACK 2", "REPORT", "ROLLBACK 0", "EXIT"])
save("19_stress_scale", "stress", "535 deterministic commands over a populated indexed registry.",
     scale)

churn = []
alive = []
for index in range(1, 26):
    task_id = index
    alive.append(task_id)
    churn.append("REGISTER %d Churn_%d %d %d %d" %
                 (task_id, index, index * 47 % 1440, index * 19 % 300 + 1,
                  index % 5 + 1))
for cycle in range(20):
    for offset in range(5):
        task_id = 1000 + cycle * 5 + offset
        alive.append(task_id)
        churn.append("REGISTER %d Fresh_%d %d %d %d" %
                     (task_id, task_id, rng.randint(0, 1439),
                      rng.randint(1, 600), rng.randint(1, 5)))
    for _ in range(8):
        task_id = rng.choice(alive)
        churn.append("UPDATE %d %d %d %d" %
                     (task_id, rng.randint(0, 1439), rng.randint(1, 600),
                      rng.randint(1, 5)))
    for _ in range(5):
        if alive:
            task_id = alive.pop(rng.randrange(len(alive)))
            churn.append("REMOVE %d" % task_id)
    for _ in range(3):
        churn.append("ROLLBACK %d" % rng.randint(1, 4))
    for _ in range(4):
        low = rng.randint(0, 1438)
        high = rng.randint(low + 1, 1440)
        churn.append("FILTER %d %d %d" % (low, high, rng.randint(1, 5)))
    churn.extend(["LEADERBOARD 7", "LEADERBOARD 0", "REPORT", "REPORT",
                  "UPDATE 999999 Missing 0 10 1"])
churn.append("EXIT")
save("20_stress_adversarial_churn", "stress", "626 create/update/remove/rollback/query cycles.",
     churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p233_scheduletracker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": records,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(records))
