"""Generate the deterministic 20-case Model-B acceptance suite."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)
NAMES = ["Ana", "Bo", "Cy", "Dee", "Eli", "Fay", "Gus", "Hana", "Ivo", "Jun"]


def put(case_id, tag, description, lines):
    """Write one input case and reserve its output path."""
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    out = CASES / (case_id + ".out")
    if not out.exists():
        out.write_text("", encoding="utf-8")
    return {"id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
            "timeout_ms": 2000, "description": description}


CASES.mkdir(parents=True, exist_ok=True)
entries = []
entries.append(put("01_smoke_basic", "smoke", "Register, log and inspect one learner.",
                   ["REGISTER L1 Ana 120", "LOG L1 30 8 3", "REPORT L1",
                    "LEADERBOARD minutes 3", "EXIT"]))
entries.append(put("02_smoke_workflow", "smoke", "Two learners and a filtered dashboard.",
                   ["REGISTER L1 Kai 200", "REGISTER L2 Mia 80", "LOG L1 50 4 2",
                    "LOG L2 20 9 1", "UPDATE L2 target 100", "REPORT ALL",
                    "LEADERBOARD vocab 2", "EXIT"]))
entries.append(put("03_func_register_update", "functional", "Registration, duplicate and profile updates.",
                   ["REGISTER L1 Ana 120", "REGISTER L1 Ana 120", "UPDATE L1 name Ana2",
                    "UPDATE L1 target 60", "REPORT L1", "UPDATE L1 status paused",
                    "REPORT L1", "UPDATE L1 status active", "EXIT"]))
entries.append(put("04_func_log_milestones", "functional", "Goal-half and goal-met alert crossings.",
                   ["REGISTER A Ace 100", "LOG A 40 2 1", "LOG A 10 3 2", "REPORT A",
                    "LOG A 25 5 3", "LOG A 25 1 1", "REPORT A", "EXIT"]))
entries.append(put("05_func_rollback_chain", "functional", "Multi-step rollback across update, log and remove.",
                   ["REGISTER C Cara 100", "UPDATE C target 50", "LOG C 20 4 1", "REMOVE C",
                    "ROLLBACK 3", "REPORT C", "ROLLBACK 1", "REPORT C", "EXIT"]))
entries.append(put("06_func_report_filters", "functional", "Inclusive filters plus progress sorting.",
                   ["REGISTER L1 Ana 100", "REGISTER L2 Bo 90", "REGISTER L3 Cy 80",
                    "REGISTER L4 Dee 70", "LOG L1 20 4 1", "LOG L2 70 8 3",
                    "LOG L3 50 2 5", "UPDATE L3 status paused", "LOG L4 90 1 1",
                    "REPORT ALL status=active min_minutes=20 max_minutes=100 sort=progress dir=desc",
                    "REPORT ALL sort=grammar dir=asc", "EXIT"]))
entries.append(put("07_func_sort_ties", "functional", "Stable ID tie-breaking in both directions.",
                   ["REGISTER L5 E 100", "REGISTER L2 B 100", "REGISTER L4 D 100",
                    "REGISTER L1 A 100", "REGISTER L3 C 100",
                    "LOG L5 30 0 0", "LOG L2 30 1 0", "LOG L4 30 3 0",
                    "LOG L1 30 2 0", "LOG L3 30 5 0",
                    "REPORT ALL sort=minutes dir=desc", "REPORT ALL sort=minutes dir=asc",
                    "REPORT ALL sort=id dir=desc", "EXIT"]))
entries.append(put("08_func_leaderboard_metrics", "functional", "All ranking metrics and top-K ties.",
                   ["REGISTER L1 A 100", "REGISTER L2 B 100", "REGISTER L3 C 100",
                    "REGISTER L4 D 100", "LOG L1 20 5 1", "LOG L2 20 5 3",
                    "LOG L3 40 2 1", "LOG L4 40 1 2",
                    "LEADERBOARD minutes 4", "LEADERBOARD vocab 2",
                    "LEADERBOARD grammar 3", "LEADERBOARD mastery 2", "EXIT"]))
entries.append(put("09_func_remove_readd_rollback", "functional", "Remove, re-register and replay both mutations.",
                   ["REGISTER R1 Old 100", "LOG R1 30 3 1", "REMOVE R1",
                    "REGISTER R1 New 200", "ROLLBACK 2", "REPORT R1",
                    "REPORT ALL", "EXIT"]))
entries.append(put("10_func_cross_state", "functional", "Profile edits change report projections and order.",
                   ["REGISTER B1 Zeta 90", "REGISTER B2 Alpha 90", "LOG B1 45 5 2",
                    "LOG B2 45 5 2", "REPORT ALL sort=id dir=desc",
                    "UPDATE B1 name Beta", "REPORT ALL sort=vocab dir=desc", "EXIT"]))
entries.append(put("11_edge_empty", "boundary", "Empty repository reports and empty rollback.",
                   ["REPORT ALL", "LEADERBOARD minutes 2", "ROLLBACK 100",
                    "REPORT ALL", "EXIT"]))
entries.append(put("12_edge_thresholds", "boundary", "Exact 49, 50, 100 and 101 minute boundaries.",
                   ["REGISTER T Tess 100", "LOG T 49 0 0", "REPORT ALL max_minutes=49",
                    "LOG T 1 0 0", "REPORT ALL min_minutes=50 max_minutes=50",
                    "LOG T 49 0 0", "LOG T 1 0 0", "REPORT ALL min_minutes=100",
                    "LOG T 1 0 0", "REPORT T", "REPORT ALL min_minutes=101", "EXIT"]))
entries.append(put("13_edge_zero_neg_extremes", "boundary", "Zero sessions, negative input and maximum values.",
                   ["REGISTER Z Zed 1", "LOG Z 0 0 0", "REPORT Z", "LOG Z 1440 1000 1000",
                    "REPORT Z", "LOG Z -1 0 0", "UPDATE Z target 0",
                    "REGISTER N1 X 10000", "LOG N1 1440 0 0", "REPORT N1",
                    "LEADERBOARD mastery 1", "EXIT"]))
entries.append(put("14_edge_single_and_ties", "boundary", "Single-row statistics and oversized top-K ties.",
                   ["REGISTER S Sam 50", "LOG S 10 0 0", "REPORT ALL",
                    "REGISTER T1 A 50", "REGISTER T2 B 50", "LOG T1 20 1 0",
                    "LOG T2 20 1 0", "REPORT ALL sort=minutes dir=desc",
                    "LEADERBOARD mastery 10", "EXIT"]))
entries.append(put("15_cf_early_exits", "control_flow", "EXIT stops the loop before trailing commands.",
                   ["REGISTER E1 A 75", "LOG E1 25 2 1", "REPORT E1", "EXIT",
                    "LOG E1 99 9 9", "REPORT E1"]))
entries.append(put("16_cf_loop_continue_break", "control_flow", "Blank lines and errors are skipped before QUIT.",
                   ["", "REGISTER F1 A 60", "", "LOG F1 10 1 0", "NOPE extra",
                    "REPORT F1", "", "REPORT ALL status=paused", "QUIT", "LOG F1 1 0 0"]))
entries.append(put("17_err_syntax_args", "error_handling", "Arity, identifier, range and option errors recover.",
                   ["REGISTER", "REGISTER L1 A", "REGISTER !bad A 100",
                    "REGISTER L1 !name 100", "REGISTER L1 A 0", "LOG L1 1",
                    "LOG L1 -1 0 0", "LOG L1 1 1001 0", "UPDATE L1 target -2",
                    "UPDATE L1 bad x", "REMOVE", "ROLLBACK -1",
                    "LEADERBOARD minutes 0", "REPORT ALL sort=nope",
                    "REGISTER L1 A 100", "LOG L1 10 1 0", "REPORT L1", "EXIT"]))
entries.append(put("18_err_domain_recovery", "error_handling", "Duplicate, missing and paused-state recovery.",
                   ["REGISTER D1 A 100", "REGISTER D1 A 100", "LOG NO 5 0 0",
                    "REPORT NO", "UPDATE D1 status paused", "LOG D1 5 0 0",
                    "UPDATE D1 status active", "LOG D1 5 1 0", "REMOVE NO",
                    "ROLLBACK 0", "REPORT D1", "EXIT"]))
scale = []
for index in range(72):
    learner_id = "P%02d" % index
    scale.append("REGISTER %s %s %d" % (learner_id, NAMES[index % len(NAMES)] + str(index),
                                        RNG.randrange(60, 401)))
for _ in range(610):
    learner_id = "P%02d" % RNG.randrange(72)
    scale.append("LOG %s %d %d %d" % (learner_id, RNG.randrange(0, 121),
                                      RNG.randrange(0, 31), RNG.randrange(0, 16)))
for _ in range(10):
    scale.append("REPORT ALL sort=minutes dir=desc max_minutes=%d" % RNG.randrange(500, 2000))
scale.extend(["LEADERBOARD minutes 12", "LEADERBOARD mastery 8", "ROLLBACK 7",
              "REPORT ALL status=active sort=vocab dir=desc min_minutes=10", "EXIT"])
entries.append(put("19_stress_scale", "stress", "Scale run: 72 learners and 610 sessions.",
                   scale))
churn = ["REGISTER C01 A 100", "REGISTER C02 B 100", "REGISTER C03 C 100",
         "REGISTER C04 D 100", "REGISTER C05 E 100"]
for cycle in range(46):
    target = "C%02d" % (cycle % 5 + 1)
    churn.append("UPDATE %s status %s" % (target, "paused" if cycle % 2 else "active"))
    churn.append("LOG %s %d %d %d" % (target, RNG.randrange(0, 60),
                                      RNG.randrange(0, 8), RNG.randrange(0, 5)))
    if cycle % 3 == 0:
        churn.append("REMOVE C%02d" % (cycle % 5 + 1))
        churn.append("REGISTER C%02d %s %d" % (cycle % 5 + 1, NAMES[cycle % len(NAMES)],
                                               RNG.randrange(80, 180)))
    churn.extend(["ROLLBACK %d" % RNG.randrange(0, 4),
                  "REPORT ALL sort=minutes dir=desc",
                  "LEADERBOARD grammar 3"])
churn.append("QUIT")
entries.append(put("20_stress_adversarial_churn", "stress", "Interleaved update, log, remove, recreate and rollback cycles.",
                   churn))
manifest = {"schema_version": "2.0", "task_id": "p470_language_learning_tracker",
            "default_timeout_ms": 2000, "float_tol": None, "cases": entries}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(entries), "cases")
