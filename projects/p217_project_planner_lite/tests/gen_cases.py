"""Deterministic semantic-preservation case generator for Project Planner Lite."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES_DIR = HERE / "cases"
RNG = random.Random(2026)


def case_01():
    return """INIT 0
ADD 1 5 3 10
LOG 1 4
REPORT all
REPORT stats
QUIT
"""


def case_02():
    return """INIT 2
ADD 10 7 5 8
ADD 11 3 2 5
LOG 10 8
LOG 11 2
DAY 4
REPORT open
REPORT done
REPORT overdue
REPORT top 3
REPORT stats
UNDO
REPORT all
QUIT
"""


def case_03():
    return """INIT 3
ADD 1 10 1 20
ADD 2 10 1 5
LOG 1 5
LOG 1 5
LOG 2 5
REPORT all
REPORT done
REPORT stats
UNDO
REPORT stats
QUIT
"""


def case_04():
    return """INIT 4
ADD 3 8 4 7
ADD 4 9 2 5
DEL 3
REPORT all
UNDO
REPORT all
LOG 4 2
UNDO
REPORT task 4
DEL 99
REPORT all
QUIT
"""


def case_05():
    return """INIT 1
ADD 1 1 3 5
ADD 2 2 2 4
ADD 3 4 5 9
DAY 1
REPORT overdue
REPORT open
DAY 2
REPORT due 4
REPORT top 4
DAY 100
REPORT overdue
REPORT stats
UNDO
REPORT all
QUIT
"""


def case_06():
    return """INIT 0
ADD 20 5 4 8
ADD 11 3 4 7
ADD 12 3 2 6
ADD 13 7 4 5
ADD 14 3 5 2
REPORT top 5
REPORT top 2
REPORT top 0
REPORT top 9
QUIT
"""


def case_07():
    return """INIT 6
ADD 1 6 2 10
ADD 2 8 5 5
ADD 3 10 4 8
ADD 4 4 1 3
REPORT open
REPORT overdue
REPORT due 8
REPORT task 2
REPORT task 99
REPORT all
QUIT
"""


def case_08():
    return """INIT 0
ADD 1 3 2 5
ADD 2 4 5 10
ADD 3 9 1 7
ADD 4 2 3 4
LOG 1 5
LOG 2 4
LOG 4 1
REPORT stats
REPORT top 3
REPORT done
REPORT overdue
QUIT
"""


def case_09():
    return """INIT 0
ADD 2 4 3 6
ADD 1 2 5 3
LOG 2 3
REPORT top 5
DAY 3
REPORT all
INIT 10
REPORT all
REPORT stats
QUIT
"""


def case_10():
    return """INIT 1
ADD 1 5 3 10
ADD 2 8 1 4
LOG 1 5
DAY 2
DEL 2
REPORT all
UNDO
REPORT all
UNDO
REPORT all
UNDO
REPORT all
UNDO
REPORT all
UNDO
REPORT all
UNDO
REPORT all
QUIT
"""


def case_11():
    return "   \n\t\n\n  \n"


def case_12():
    return """INIT 2
ADD 1 2 5 5
LOG 1 4
REPORT open
LOG 1 1
ADD 2 1 1 3
REPORT due 2
REPORT due 1
REPORT due 0
REPORT overdue
REPORT done
REPORT stats
QUIT
"""


def case_13():
    return """INIT 0
ADD 1 0 1 1
LOG 1 1
DAY 1000000
ADD 2 1000000 5 1000000
LOG 2 999999
REPORT stats
REPORT top 1
REPORT overdue
REPORT done
QUIT
"""


def case_14():
    return """INIT 5
ADD 7 5 3 2
REPORT task 7
REPORT top 1
REPORT top 0
LOG 7 1
UNDO
REPORT task 7
REPORT stats
QUIT
"""


def case_15():
    lines = ["INIT 0"]
    for tid in range(1, 130):
        lines.append("ADD %d %d %d %d" % (tid, tid + 1, (tid % 5) + 1, (tid % 9) + 1))
    lines.extend(["REPORT all", "DEL 1", "ADD 200 300 5 10", "REPORT stats", "QUIT"])
    return "\n".join(lines) + "\n"


def case_16():
    return """REPORT all
ADD 1 5 3 4
INIT 2
REPORT all extra
REPORT task
REPORT due
QUIT trailing
QUIT
"""


def case_17():
    return """INIT 0

ADD 1 2 2 4
LOG 1 1

LOG 1 3
REPORT done
REPORT all
REPORT open

UNDO
REPORT all
REPORT overdue
REPORT top 5

UNDO
REPORT stats
QUIT
"""


def case_18():
    return """INIT 1
ADD 1 1 5 3
ADD 2 1 5 2
ADD 3 2 1 4
LOG 1 1
LOG 2 2
DAY 1
REPORT top 5
REPORT overdue
REPORT done
UNDO
REPORT done
UNDO
REPORT overdue
LOG 3 4
REPORT done
REPORT stats
QUIT
"""


def case_19():
    return """INIT
INIT 1 2
INIT x
ADD 1 2 3
ADD 1 2 3 4 5
ADD a 2 3 4
foo bar
REPORT
REPORT all extra
QUIT extra
INIT 0
ADD 1 2 3 4
QUIT
"""


def case_20():
    return """INIT 4
ADD -1 5 3 4
ADD 1 -2 3 4
ADD 1 5 0 4
ADD 1 5 6 4
ADD 1 5 3 0
ADD 1 5 3 4
ADD 1 9 2 3
LOG 1 999
LOG 1 0
LOG 9 1
REPORT task 1
REPORT stats
QUIT
"""


def case_21():
    return """INIT 0
UNDO
LOG 1 2
DEL 4
REPORT task 1
REPORT due -1
REPORT top -2
REPORT all
ADD 1 2 3 4
REPORT all
UNDO
REPORT all
LOG 1 1
REPORT task 1
QUIT
"""


def case_22():
    lines = ["INIT 0"]
    count = 1
    while count < 700:
        choice = RNG.random()
        tid = RNG.randint(1, 160)
        if choice < 0.24:
            cmd = "ADD %d %d %d %d" % (tid, RNG.randint(0, 240), RNG.randint(1, 5), RNG.randint(1, 30))
        elif choice < 0.64:
            cmd = "LOG %d %d" % (tid, RNG.randint(1, 12))
        elif choice < 0.72:
            cmd = "DEL %d" % tid
        elif choice < 0.82:
            cmd = "DAY %d" % RNG.randint(1, 5)
        elif choice < 0.97:
            cmd = RNG.choice(["REPORT all", "REPORT open", "REPORT done",
                              "REPORT overdue", "REPORT stats", "REPORT top 7",
                              "REPORT top 0", "REPORT due 100"])
        else:
            cmd = "UNDO"
        lines.append(cmd)
        count += 1
        if count % 97 == 0:
            lines.append("")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def case_23():
    lines = ["INIT 2"]
    count = 1
    while count < 620:
        choice = RNG.random()
        tid = RNG.randint(1, 24)
        if choice < 0.20:
            cmd = "ADD %d %d %d %d" % (tid, RNG.randint(1, 50), RNG.randint(1, 5), RNG.randint(2, 12))
        elif choice < 0.52:
            cmd = "LOG %d %d" % (tid, RNG.randint(1, 6))
        elif choice < 0.62:
            cmd = "DEL %d" % tid
        elif choice < 0.80:
            cmd = RNG.choice(["REPORT all", "REPORT open", "REPORT overdue",
                              "REPORT done", "REPORT task %d" % tid,
                              "REPORT top 6", "REPORT due 25"])
        elif choice < 0.90:
            cmd = "UNDO"
        else:
            cmd = "DAY %d" % RNG.randint(1, 3)
        lines.append(cmd)
        count += 1
    lines.append("REPORT stats")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def case_24():
    return """INIT 2
ADD 1 7 2 9
ADD 2 5 5 4
ADD 3 9 1 6
LOG 1 3
LOG 2 4
DAY 2
REPORT all
UNDO
REPORT done
UNDO
REPORT stats
UNDO
REPORT task 1
DEL 3
REPORT all
UNDO
REPORT all
QUIT
"""


CASES = [
    ("01_smoke_basic", "smoke", "Minimal INIT, ADD, LOG, REPORT workflow.", case_01),
    ("02_smoke_workflow", "smoke", "Two-task workflow with completion, day advance, ranking and undo.", case_02),
    ("03_func_add_log", "functional", "Incremental logging, completion, stats and undo.", case_03),
    ("04_func_delete_undo", "functional", "Deletion, restoration, and post-undo update behavior.", case_04),
    ("05_func_day_overdue", "functional", "Deadline transitions, due filtering, ranking and undo of day.", case_05),
    ("06_func_rank_ties", "functional", "Priority ranking with deadline and id tie-breaks.", case_06),
    ("07_func_query_filters", "functional", "Open, overdue, due and single-task report filters.", case_07),
    ("08_func_stats", "functional", "Portfolio aggregation and mixed task statuses.", case_08),
    ("09_func_cross_state", "functional", "State carried across commands then reset by INIT.", case_09),
    ("10_func_history_chain", "functional", "A deep chain of undos replaying complete snapshots.", case_10),
    ("11_edge_empty", "boundary", "Whitespace-only stdin exits cleanly with no output.", case_11),
    ("12_edge_thresholds", "boundary", "Exact deadline, completion, due and comparison boundaries.", case_12),
    ("13_edge_zero_neg_extremes", "boundary", "Zero day, extreme day and effort values, and completion.", case_13),
    ("14_edge_single_and_ties", "boundary", "Single-task reports, zero top limit, and undo.", case_14),
    ("15_edge_capacity", "boundary", "Task capacity boundary followed by deletion and replacement.", case_15),
    ("16_cf_early_exits", "control_flow", "Early validation exits, pre-INIT rejection and bad QUIT.", case_16),
    ("17_cf_loop_continue_break", "control_flow", "Blank-line skips and alternating valid/invalid commands.", case_17),
    ("18_cf_alternating_guards", "control_flow", "Compound status guards with day, completion and undo transitions.", case_18),
    ("19_err_syntax_args", "error_handling", "Bad arity, unknown commands and invalid quits, then recovery.", case_19),
    ("20_err_domain_recovery", "error_handling", "Negative/zero domain errors and overflow logs followed by valid work.", case_20),
    ("21_err_multi_recovery", "error_handling", "Missing ids, empty history, bad limits, then successful recovery.", case_21),
    ("22_stress_scale", "stress", "Seven hundred deterministic mixed commands at scale.", case_22),
    ("23_stress_adversarial_churn", "stress", "Interleaved add/log/delete/undo/report churn over many turns.", case_23),
    ("24_func_undo_replay", "functional", "Undo replay across completion, days, stats and deletion.", case_24),
]


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    entries = []
    for cid, tag, desc, builder in CASES:
        payload = builder()
        (CASES_DIR / (cid + ".in")).write_text(payload, encoding="utf-8")
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p217_project_planner_lite",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(entries), "cases")


if __name__ == "__main__":
    main()
