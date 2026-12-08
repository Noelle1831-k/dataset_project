"""Deterministic case generator for the Error Logger protocol."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"
CASES = []


def add(case_id, tag, description, lines):
    """Register one input fixture and its manifest metadata."""
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES_DIR / (case_id + ".in")).write_text(text, encoding="utf-8")
    (CASES_DIR / (case_id + ".out")).write_text("", encoding="utf-8")
    CASES.append({
        "id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


def stress_lines():
    """Build a seeded 620-command register/query/mutation workload."""
    rng = random.Random(7777)
    projects = ["CORE", "API", "UI", "DB", "TOOLS"]
    modules = ["PARSER", "AUTH", "CACHE", "SYNC", "RENDER"]
    severities = ["LOW", "MEDIUM", "HIGH", "CRITICAL"]
    lines = []
    active = []
    serial = 0
    for index in range(620):
        action = rng.random()
        if action < 0.56 or not active:
            serial += 1
            error_id = "S%04d" % serial
            lines.append("REGISTER id=%s project=%s module=%s severity=%s occurrences=%d msg=T%04d"
                         % (error_id, rng.choice(projects), rng.choice(modules),
                            rng.choice(severities), rng.randint(1, 70), serial))
            active.append(error_id)
        elif action < 0.72:
            error_id = rng.choice(active)
            lines.append("UPDATE id=%s occurrences=%d" % (error_id, rng.randint(1, 80)))
        elif action < 0.81:
            lines.append("RESOLVE id=%s" % rng.choice(active))
        elif action < 0.87:
            lines.append("ROLLBACK steps=%d" % rng.randint(1, 3))
        elif action < 0.94:
            lines.append("FILTER project=%s" % rng.choice(projects))
        elif action < 0.97:
            lines.append("LEADERBOARD k=%d severity=%s" % (rng.randint(1, 5), rng.choice(severities)))
        else:
            lines.append("REPORT")
    lines.append("EXIT")
    return lines


def churn_lines():
    """Build short interleaved create/update/resolve/rollback cycles."""
    rng = random.Random(7777 + 244)
    lines = []
    for cycle in range(30):
        for slot in range(2):
            error_id = "C%02d_%d" % (cycle, slot)
            lines.append("REGISTER id=%s project=%s module=SYNC severity=%s occurrences=%d msg=CHURN"
                         % (error_id, rng.choice(["CORE", "API", "UI"]),
                            rng.choice(["LOW", "HIGH", "CRITICAL"]), rng.randint(1, 60)))
        lines.append("UPDATE id=C%02d_0 severity=MEDIUM occurrences=%d" % (cycle, rng.randint(1, 70)))
        lines.append("RESOLVE id=C%02d_1" % cycle)
        lines.append("ROLLBACK steps=%d" % rng.randint(1, 2))
        lines.append("FILTER project=%s status=OPEN" % rng.choice(["CORE", "API", "UI"]))
        lines.append("LEADERBOARD k=3")
        if cycle % 6 == 5:
            lines.append("REPORT")
    lines.append("EXIT")
    return lines


add("01_smoke_basic", "smoke", "Register, inspect, and report one error.",
    ["REGISTER id=ERR001 project=CORE module=PARSER severity=HIGH occurrences=2 msg=NULL_DEREF",
     "INSPECT id=ERR001", "REPORT", "EXIT"])

add("02_smoke_workflow", "smoke", "Create three errors and query the active set.",
    ["REGISTER id=E01 project=CORE module=PARSER severity=HIGH occurrences=3 msg=TOKEN",
     "REGISTER id=E02 project=API module=AUTH severity=MEDIUM occurrences=1 msg=LOGIN",
     "REGISTER id=E03 project=API module=CACHE severity=LOW occurrences=4 msg=MISS",
     "UPDATE id=E02 occurrences=6", "RESOLVE id=E03", "FILTER project=API",
     "LEADERBOARD k=3", "REPORT", "EXIT"])

add("03_func_register_inspect", "functional", "Every registration field is visible on inspect.",
    ["REGISTER id=A1 project=API module=AUTH severity=MEDIUM occurrences=4 msg=LOGIN_FAIL",
     "INSPECT id=A1", "REGISTER id=A2 project=DB module=SYNC severity=CRITICAL occurrences=9 msg=DEADLOCK",
     "INSPECT id=A2", "EXIT"])

add("04_func_update_policy", "functional", "Patch severity, occurrences, and message in place.",
    ["REGISTER id=B1 project=CORE module=CACHE severity=LOW occurrences=2 msg=SLOW",
     "UPDATE id=B1 severity=HIGH", "UPDATE id=B1 occurrences=12",
     "UPDATE id=B1 msg=VERY_SLOW", "INSPECT id=B1", "EXIT"])

add("05_func_resolve_state", "functional", "Resolve once and reject the second transition.",
    ["REGISTER id=R1 project=UI module=RENDER severity=MEDIUM occurrences=3 msg=LAYOUT",
     "RESOLVE id=R1", "RESOLVE id=R1", "FILTER status=RESOLVED", "INSPECT id=R1", "EXIT"])

add("06_func_filter_selectors", "functional", "Conjunction filters over project, module, severity, status.",
    ["REGISTER id=F1 project=API module=AUTH severity=HIGH occurrences=1 msg=TOKEN",
     "REGISTER id=F2 project=API module=AUTH severity=LOW occurrences=2 msg=TOKEN",
     "REGISTER id=F3 project=API module=CACHE severity=HIGH occurrences=3 msg=TOKEN",
     "REGISTER id=F4 project=CORE module=AUTH severity=HIGH occurrences=4 msg=TOKEN",
     "RESOLVE id=F2", "FILTER project=API module=AUTH", "FILTER severity=HIGH",
     "FILTER status=RESOLVED", "FILTER project=API module=AUTH severity=HIGH",
     "FILTER project=NONE", "EXIT"])

add("07_func_leaderboard_ties", "functional", "Score cap creates a three-way tie resolved by rule.",
    ["REGISTER id=ERR_A project=CORE module=PARSER severity=CRITICAL occurrences=60 msg=CAP",
     "REGISTER id=ERR_B project=CORE module=PARSER severity=CRITICAL occurrences=62 msg=CAP",
     "REGISTER id=ERR_C project=CORE module=PARSER severity=CRITICAL occurrences=62 msg=CAP",
     "LEADERBOARD k=4", "LEADERBOARD k=2 project=CORE", "EXIT"])

add("08_func_report_metrics", "functional", "Report integer mean, median, p90, and outliers.",
    ["REGISTER id=M1 project=CORE module=PARSER severity=LOW occurrences=1",
     "REGISTER id=M2 project=CORE module=PARSER severity=MEDIUM occurrences=4",
     "REGISTER id=M3 project=API module=AUTH severity=HIGH occurrences=8",
     "REGISTER id=M4 project=API module=CACHE severity=CRITICAL occurrences=60 msg=CAP",
     "REPORT", "RESOLVE id=M2", "REPORT", "EXIT"])

add("09_func_rollback_chain", "functional", "Rollback consumes snapshots and restores indexes.",
    ["REGISTER id=J1 project=CORE module=PARSER severity=LOW occurrences=1",
     "REGISTER id=J2 project=API module=AUTH severity=HIGH occurrences=2",
     "REGISTER id=J3 project=UI module=RENDER severity=CRITICAL occurrences=3",
     "UPDATE id=J1 occurrences=9", "ROLLBACK steps=2", "INSPECT id=J1",
     "INSPECT id=J2", "INSPECT id=J3", "REPORT", "EXIT"])

add("10_func_cross_command", "functional", "Mutation, rollback, query, and report share state.",
    ["REGISTER id=X1 project=CORE module=PARSER severity=MEDIUM occurrences=2",
     "REGISTER id=X2 project=CORE module=CACHE severity=HIGH occurrences=5",
     "UPDATE id=X1 severity=CRITICAL", "RESOLVE id=X2", "ROLLBACK steps=1",
     "FILTER project=CORE", "LEADERBOARD k=2", "ROLLBACK steps=1", "REPORT", "EXIT"])

add("11_edge_empty", "boundary", "Empty repository and blank-line handling.",
    ["", "   ", "REPORT", "FILTER project=NONE", "LEADERBOARD k=3",
     "ROLLBACK steps=1", "FILTER", "EXIT"])

add("12_edge_thresholds", "boundary", "Exact score and bounds sweeps.",
    ["REGISTER id=T1 project=CORE module=PARSER severity=LOW occurrences=50",
     "REGISTER id=T2 project=CORE module=PARSER severity=HIGH occurrences=1",
     "REGISTER id=T3 project=CORE module=PARSER severity=CRITICAL occurrences=50",
     "REGISTER id=T4 project=CORE module=PARSER severity=CRITICAL occurrences=51",
     "UPDATE id=T1 occurrences=50", "UPDATE id=T2 occurrences=0",
     "ROLLBACK steps=0", "ROLLBACK steps=1001", "LEADERBOARD k=100", "EXIT"])

add("13_edge_zero_neg_extremes", "boundary", "Signed input, normalization, and numeric extremes.",
    ["REGISTER id=neg1 project=core module=parse severity=low occurrences=-1",
     "REGISTER id=Z1 project=CORE module=PARSER severity=LOW occurrences=0",
     "REGISTER id=Z2 project=CORE module=PARSER severity=LOW occurrences=999999999",
     "UPDATE id=Z1 occurrences=-9", "INSPECT id=missing",
     "ROLLBACK steps=-2", "REGISTER id=Z3 project=API-V1 module=A_B severity=LOW occurrences=2 msg=bad.token",
     "INSPECT id=Z3", "EXIT"])

add("14_edge_single_and_ties", "boundary", "Single-row ranking plus capped score ties.",
    ["REGISTER id=ONLY project=CORE module=SYNC severity=LOW occurrences=1",
     "LEADERBOARD k=1", "FILTER project=CORE", "REGISTER id=TIE_B project=CORE module=SYNC severity=CRITICAL occurrences=70",
     "REGISTER id=TIE_A project=CORE module=SYNC severity=CRITICAL occurrences=70",
     "LEADERBOARD k=3 severity=CRITICAL", "ROLLBACK steps=2", "REPORT", "EXIT"])

add("15_cf_early_exits", "control_flow", "Invalid exit args are guarded before a clean exit.",
    ["REGISTER id=Q1 project=CORE module=PARSER severity=LOW",
     "EXIT extra=1", "REPORT", "QUIT"])

add("16_cf_loop_continue_break", "control_flow", "Blank lines and recoverable errors do not stop the loop.",
    ["", "REGISTER id=L1 project=API module=AUTH severity=LOW", "BOGUS id=L1",
     "", "REGISTER id=L1 project=API module=AUTH severity=LOW",
     "REGISTER id=L2 project=API module=CACHE severity=HIGH", "   ",
     "UPDATE id=L2 occurrences=0", "UPDATE id=L2 occurrences=4", "REPORT", "EXIT"])

add("17_err_syntax_args", "error_handling", "Syntax, unknown keys, and missing required arguments.",
    ["BOGUS", "REGISTER id=A1 project=CORE", "REGISTER id=A1 project=CORE module=M severity=BAD",
     "UPDATE id=A1", "FILTER", "FILTER foo=bar", "LEADERBOARD", "REPORT x=1",
     "INSPECT", "ROLLBACK", "REGISTER id=OK1 project=CORE module=M severity=HIGH",
     "REPORT", "EXIT"])

add("18_err_domain_recovery", "error_handling", "Duplicate, missing id, state, and range errors recover.",
    ["REGISTER id=D1 project=CORE module=PARSER severity=LOW",
     "REGISTER id=D1 project=API module=AUTH severity=HIGH",
     "UPDATE id=NOPE severity=HIGH", "RESOLVE id=NOPE", "INSPECT id=NOPE",
     "RESOLVE id=D1", "RESOLVE id=D1", "ROLLBACK steps=99",
     "ROLLBACK steps=1", "REGISTER id=D2 project=API module=AUTH severity=CRITICAL",
     "RESOLVE id=D2", "FILTER status=OPEN", "REPORT", "EXIT"])

add("19_stress_scale", "stress", "Seeded 620-command scale workload.", stress_lines())
add("20_stress_adversarial_churn", "stress", "Interleaved create/update/resolve/rollback cycles.", churn_lines())

manifest = {"schema_version": "2.0", "task_id": "p244_error_logger",
            "default_timeout_ms": 2000, "float_tol": None, "cases": CASES}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(CASES))
