"""Deterministic case generator for the Medical Exercise Assistant."""

import json
import random
from pathlib import Path

SEED = 7777
ROOT = Path(__file__).resolve().parent.parent
CASE_DIR = ROOT / "tests" / "cases"
MANIFEST = ROOT / "tests" / "manifest.json"
TIMEOUT = 2000


def write_case(case_id, tag, description, lines):
    """Write one input file and return its manifest record."""
    name = case_id + ".in"
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    (CASE_DIR / name).write_text("\n".join(lines) + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": TIMEOUT,
        "description": description,
    }


def build_cases():
    """Assemble smoke, functional, edge, control, error and stress cases."""
    cases = []
    cases.append(write_case("01_smoke_basic", "smoke",
        "Catalog, filter, enrollment, a logged session and both report scopes.",
        ["DEFINE ex=march condition=mobility level=1 reps=12 hold=0 impact=10 name=seated_march",
         "DEFINE ex=squat condition=strength level=3 reps=8 hold=2 impact=45",
         "FILTER condition=mobility",
         "ENROLL patient=sam ex=march days=21 goal=12",
         "LOG patient=sam ex=march reps=12 pain=2 adherence=90",
         "REPORT scope=patient patient=sam",
         "REPORT scope=leaderboard k=3",
         "EXIT"]))
    cases.append(write_case("02_smoke_workflow", "smoke",
        "Two patients, rollback and a post-rollback patient report.",
        ["DEFINE ex=arm_raise condition=shoulder level=2 reps=10 hold=3 impact=25",
         "DEFINE ex=step_up condition=ortho level=4 reps=12 hold=0 impact=65",
         "ENROLL patient=maya ex=arm_raise days=30 goal=10",
         "ENROLL patient=noah ex=step_up days=14 goal=15",
         "LOG patient=maya ex=arm_raise reps=10 pain=2 adherence=95",
         "LOG patient=maya ex=arm_raise reps=8 pain=4 adherence=80",
         "LOG patient=noah ex=step_up reps=12 pain=5 adherence=75",
         "FILTER condition=shoulder sort=id",
         "REPORT scope=patient patient=maya",
         "REPORT scope=leaderboard k=4",
         "ROLLBACK steps=1",
         "REPORT scope=patient patient=maya",
         "EXIT"]))
    cases.append(write_case("03_func_catalog_filter", "functional",
        "Catalog filters compose condition, level, impact, sort and limit.",
        ["DEFINE ex=ankle condition=ortho level=1 reps=15 hold=0 impact=15",
         "DEFINE ex=knee condition=ortho level=3 reps=10 hold=5 impact=55",
         "DEFINE ex=hip condition=ortho level=2 reps=12 hold=2 impact=35",
         "DEFINE ex=toe condition=ortho level=2 reps=20 hold=0 impact=5",
         "DEFINE ex=breath condition=resp level=1 reps=6 hold=4 impact=0",
         "DEFINE ex=pace condition=cardio level=4 reps=30 hold=0 impact=70",
         "DEFINE ex=core condition=ortho level=5 reps=8 hold=10 impact=80",
         "FILTER condition=ortho max_level=3 sort=impact",
         "FILTER condition=ortho max_level=4 max_impact=40 sort=id limit=2",
         "FILTER condition=ortho max_level=3 max_impact=60 sort=level",
         "FILTER condition=missing",
         "FILTER condition=ortho sort=nope"]))
    cases.append(write_case("04_func_enroll_guards", "functional",
        "Enrollment validation, duplicate patient policy and plan identity.",
        ["DEFINE ex=knee condition=ortho level=2 reps=10 hold=2 impact=30",
         "DEFINE ex=walk condition=cardio level=2 reps=20 hold=0 impact=45",
         "ENROLL patient=ava ex=knee days=14 goal=10",
         "ENROLL patient=ava ex=walk days=14 goal=20",
         "ENROLL patient=ben ex=missing days=14 goal=10",
         "ENROLL patient=cal ex=knee days=0 goal=10",
         "ENROLL patient=cal ex=knee days=14 goal=0",
         "ENROLL patient=cal ex=knee days=14",
         "ENROLL patient=cal ex=knee days=14 goal=10 extra=1",
         "ENROLL patient=cal ex=knee days=14 goal=10",
         "LOG patient=cal ex=walk reps=10 pain=1 adherence=90",
         "LOG patient=cal ex=knee reps=10 pain=1 adherence=90",
         "REPORT scope=patient patient=cal"]))
    cases.append(write_case("05_func_session_math", "functional",
        "Completion, adherence, median, nearest-rank p90 and outlier math.",
        ["DEFINE ex=press condition=strength level=3 reps=20 hold=2 impact=40",
         "ENROLL patient=math ex=press days=30 goal=20",
         "LOG patient=math ex=press reps=0 pain=1 adherence=100",
         "LOG patient=math ex=press reps=10 pain=2 adherence=90",
         "LOG patient=math ex=press reps=20 pain=3 adherence=80",
         "LOG patient=math ex=press reps=30 pain=4 adherence=70",
         "REPORT scope=patient patient=math",
         "LOG patient=math ex=press reps=45 pain=5 adherence=60",
         "REPORT scope=patient patient=math",
         "REPORT scope=leaderboard k=1",
         "REPORT scope=leaderboard k=1 condition=cardio"]))
    cases.append(write_case("06_func_report_alerts", "functional",
        "Three policy alerts on one patient and a healthy ranking comparison.",
        ["DEFINE ex=raise condition=shoulder level=2 reps=20 hold=4 impact=25",
         "DEFINE ex=walk condition=cardio level=1 reps=10 hold=0 impact=20",
         "ENROLL patient=risk ex=raise days=21 goal=20",
         "LOG patient=risk ex=raise reps=5 pain=8 adherence=40",
         "LOG patient=risk ex=raise reps=4 pain=9 adherence=50",
         "REPORT scope=patient patient=risk",
         "ENROLL patient=well ex=walk days=21 goal=10",
         "LOG patient=well ex=walk reps=10 pain=1 adherence=95",
         "LOG patient=well ex=walk reps=11 pain=0 adherence=100",
         "REPORT scope=patient patient=well",
         "REPORT scope=leaderboard k=2"]))
    cases.append(write_case("07_func_leaderboard_ties", "functional",
        "Score and adherence ties break by patient id; condition filters ranks.",
        ["DEFINE ex=balance condition=neuro level=3 reps=10 hold=5 impact=20",
         "DEFINE ex=cycle condition=cardio level=2 reps=15 hold=0 impact=55",
         "ENROLL patient=beta ex=balance days=20 goal=10",
         "ENROLL patient=alpha ex=balance days=20 goal=10",
         "ENROLL patient=gamma ex=cycle days=20 goal=15",
         "LOG patient=beta ex=balance reps=8 pain=3 adherence=80",
         "LOG patient=beta ex=balance reps=10 pain=2 adherence=90",
         "LOG patient=alpha ex=balance reps=8 pain=3 adherence=80",
         "LOG patient=alpha ex=balance reps=10 pain=2 adherence=90",
         "LOG patient=gamma ex=cycle reps=15 pain=5 adherence=70",
         "REPORT scope=leaderboard k=5",
         "REPORT scope=leaderboard k=2 condition=neuro"]))
    cases.append(write_case("08_func_rollback_chain", "functional",
        "Nested rollback restores catalogs and plans before emptying history.",
        ["DEFINE ex=e1 condition=ortho level=1 reps=10 hold=0 impact=10",
         "DEFINE ex=e2 condition=cardio level=2 reps=20 hold=0 impact=30",
         "DEFINE ex=e3 condition=neuro level=3 reps=15 hold=3 impact=50",
         "ENROLL patient=roll ex=e1 days=10 goal=10",
         "LOG patient=roll ex=e1 reps=10 pain=2 adherence=90",
         "LOG patient=roll ex=e1 reps=9 pain=2 adherence=80",
         "LOG patient=roll ex=e1 reps=8 pain=3 adherence=70",
         "ROLLBACK steps=2",
         "REPORT scope=patient patient=roll",
         "ROLLBACK steps=3",
         "FILTER condition=ortho",
         "FILTER condition=neuro",
         "ROLLBACK steps=2",
         "FILTER condition=ortho",
         "ROLLBACK steps=1"]))
    cases.append(write_case("09_func_cross_state", "functional",
        "Rollback crosses log, enrollment and catalog boundaries with recovery.",
        ["DEFINE ex=knee condition=ortho level=2 reps=10 hold=2 impact=30",
         "ENROLL patient=ana ex=knee days=14 goal=10",
         "LOG patient=ana ex=knee reps=10 pain=2 adherence=90",
         "ROLLBACK steps=1",
         "LOG patient=ana ex=knee reps=9 pain=1 adherence=95",
         "ROLLBACK steps=2",
         "LOG patient=ana ex=knee reps=10 pain=2 adherence=90",
         "REPORT scope=patient patient=ana",
         "ENROLL patient=ana ex=knee days=14 goal=12",
         "LOG patient=ana ex=knee reps=12 pain=2 adherence=100",
         "REPORT scope=patient patient=ana",
         "ROLLBACK steps=1",
         "REPORT scope=leaderboard k=2"]))
    cases.append(write_case("10_func_filter_ties", "functional",
        "Every sort ties on exercise id and respects the emitted count limit.",
        ["DEFINE ex=e5 condition=neuro level=2 reps=10 hold=0 impact=30",
         "DEFINE ex=e1 condition=neuro level=2 reps=10 hold=0 impact=30",
         "DEFINE ex=e4 condition=neuro level=2 reps=10 hold=0 impact=30",
         "DEFINE ex=e2 condition=neuro level=2 reps=10 hold=0 impact=30",
         "DEFINE ex=e3 condition=neuro level=2 reps=10 hold=0 impact=30",
         "DEFINE ex=e0 condition=neuro level=1 reps=10 hold=0 impact=50",
         "DEFINE ex=e9 condition=neuro level=3 reps=10 hold=0 impact=10",
         "FILTER condition=neuro sort=id limit=4",
         "FILTER condition=neuro sort=level limit=5",
         "FILTER condition=neuro sort=impact limit=5",
         "FILTER condition=neuro max_level=2 max_impact=40 sort=impact limit=9"]))
    cases.append(write_case("11_edge_empty", "boundary",
        "Blank input, absent entities, empty filters and empty rollback.",
        ["", "   ", "FILTER condition=nothing",
         "REPORT scope=patient patient=ghost",
         "REPORT scope=leaderboard k=5",
         "ROLLBACK steps=1",
         "REPORT scope=leaderboard",
         "FILTER condition=anything limit=1"]))
    cases.append(write_case("12_edge_thresholds", "boundary",
        "Exact level, impact, pain, adherence and completion boundaries.",
        ["DEFINE ex=low condition=test level=1 reps=1 hold=0 impact=0",
         "DEFINE ex=high condition=test level=5 reps=50 hold=60 impact=100",
         "DEFINE ex=bad0 condition=test level=0 reps=10 hold=0 impact=10",
         "DEFINE ex=bad6 condition=test level=6 reps=10 hold=0 impact=10",
         "DEFINE ex=badhold condition=test level=2 reps=10 hold=61 impact=10",
         "DEFINE ex=badimpact condition=test level=2 reps=10 hold=0 impact=101",
         "FILTER condition=test max_level=5 max_impact=0",
         "FILTER condition=test max_level=1 max_impact=100 sort=id",
         "ENROLL patient=t1 ex=high days=90 goal=20",
         "LOG patient=t1 ex=high reps=10 pain=7 adherence=60",
         "REPORT scope=patient patient=t1",
         "LOG patient=t1 ex=high reps=9 pain=6 adherence=59",
         "REPORT scope=patient patient=t1",
         "LOG patient=t1 ex=high reps=10 pain=8 adherence=60",
         "REPORT scope=patient patient=t1",
         "ENROLL patient=t2 ex=low days=90 goal=20",
         "LOG patient=t2 ex=low reps=9 pain=7 adherence=59",
         "LOG patient=t2 ex=low reps=10 pain=6 adherence=60",
         "REPORT scope=patient patient=t2"]))
    cases.append(write_case("13_edge_zero_neg_extremes", "boundary",
        "Zero rep logs, maximum reps, negative ranges and empty fields.",
        ["DEFINE ex=zero condition=zero level=1 reps=1 hold=0 impact=0",
         "DEFINE ex=badreps condition=zero level=2 reps=51 hold=0 impact=10",
         "DEFINE ex=badneg condition=zero level=2 reps=10 hold=-1 impact=10",
         "ENROLL patient=ext ex=zero days=1 goal=1",
         "LOG patient=ext ex=zero reps=0 pain=0 adherence=100",
         "REPORT scope=patient patient=ext",
         "LOG patient=ext ex=zero reps=200 pain=10 adherence=0",
         "REPORT scope=patient patient=ext",
         "LOG patient=ext ex=zero reps=-1 pain=0 adherence=100",
         "LOG patient=ext ex=zero reps=1 pain=11 adherence=50",
         "LOG patient=ext ex=zero reps=1 pain=1 adherence=101",
         "FILTER condition=zero max_impact=0 limit=1"]))
    cases.append(write_case("14_edge_single_and_ties", "boundary",
        "Single-entity limit, even median, outlier and lexical id tie.",
        ["DEFINE ex=solo condition=solo level=1 reps=7 hold=1 impact=1",
         "FILTER condition=solo limit=1",
         "ENROLL patient=solo ex=solo days=7 goal=7",
         "LOG patient=solo ex=solo reps=10 pain=2 adherence=90",
         "REPORT scope=patient patient=solo",
         "DEFINE ex=tie condition=tie level=2 reps=10 hold=0 impact=10",
         "ENROLL patient=p2 ex=tie days=7 goal=10",
         "ENROLL patient=p10 ex=tie days=7 goal=10",
         "LOG patient=p2 ex=tie reps=10 pain=2 adherence=80",
         "LOG patient=p2 ex=tie reps=10 pain=2 adherence=80",
         "LOG patient=p10 ex=tie reps=10 pain=2 adherence=80",
         "LOG patient=p10 ex=tie reps=10 pain=2 adherence=80",
         "REPORT scope=leaderboard k=2",
         "REPORT scope=patient patient=p2"]))
    cases.append(write_case("15_cf_early_exits", "control_flow",
        "EXIT stops immediately and later lines are never evaluated.",
        ["DEFINE ex=stop condition=ctrl level=1 reps=5 hold=0 impact=5",
         "REPORT scope=leaderboard",
         "EXIT",
         "DEFINE ex=ghost condition=ctrl level=1 reps=5 hold=0 impact=5",
         "LOG patient=ghost ex=ghost reps=1 pain=1 adherence=1",
         "REPORT scope=patient patient=ghost"]))
    cases.append(write_case("16_cf_loop_continue_break", "control_flow",
        "Blank lines and malformed lines are skipped while state continues to QUIT.",
        ["", "UNKNOWN flag=1", "   ",
         "DEFINE ex=loop condition=ctrl level=2 reps=9 hold=1 impact=9",
         "not_a_command", "", "DEFINE broken",
         "ENROLL patient=loop ex=loop days=9 goal=9",
         "LOG patient=loop ex=loop reps=8 pain=3 adherence=70",
         "PING x=1", "FILTER condition=ctrl", "",
         "LOG patient=loop ex=loop reps=9 pain=2 adherence=80",
         "REPORT scope=patient patient=loop",
         "QUIT", "REPORT scope=patient patient=loop"]))
    cases.append(write_case("17_err_syntax_args", "error_handling",
        "Malformed pairs, duplicates, unknown keys and numeric syntax failures.",
        ["DEFINE", "DEFINE ex", "DEFINE ex=a ex=b",
         "DEFINE ex=ok condition=ortho level=1 reps=1 hold=0 impact=0 =bad",
         "DEFINE ex=ok condition=ortho level=1.5 reps=1 hold=0 impact=0",
         "DEFINE ex=ok condition=ortho level=+1 reps=1 hold=0 impact=0",
         "DEFINE ex=ok condition=ortho level=1 reps=1 hold=0 impact=0 junk=7",
         "DEFINE ex=ok condition=ortho level=1 reps=1 hold=0",
         "DEFINE ex=ok condition=ortho level=1 reps=1 hold=0 impact=",
         "define ex=lower condition=ortho level=1 reps=1 hold=0 impact=0",
         "DEFINE ex=ok condition=ortho level=1 reps=1 hold=0 impact=0",
         "FILTER condition=ortho sort=id extra=1",
         "REPORT scope=patient",
         "REPORT scope=other patient=ok",
         "EXIT"]))
    cases.append(write_case("18_err_domain_recovery", "error_handling",
        "Domain errors followed by successful recovery and a clean QUIT.",
        ["DEFINE ex=dup condition=ortho level=1 reps=5 hold=0 impact=5",
         "DEFINE ex=dup condition=ortho level=2 reps=5 hold=0 impact=5",
         "ENROLL patient=x ex=missing days=5 goal=5",
         "ENROLL patient=x ex=dup days=5 goal=5",
         "ENROLL patient=x ex=dup days=5 goal=5",
         "ROLLBACK steps=1",
         "LOG patient=none ex=dup reps=5 pain=1 adherence=90",
         "LOG patient=x ex=wrong reps=5 pain=1 adherence=90",
         "LOG patient=x ex=dup reps=-5 pain=1 adherence=90",
         "REPORT scope=person patient=x",
         "REPORT scope=patient patient=none",
         "ROLLBACK steps=9",
         "LOG patient=x ex=dup reps=5 pain=1 adherence=90",
         "REPORT scope=patient patient=x",
         "REPORT scope=leaderboard k=1",
         "QUIT"]))
    cases.append(write_case("19_stress_scale", "stress",
        "Deterministic 696-line catalog, enrollment, logging and query load.",
        build_scale()))
    cases.append(write_case("20_stress_adversarial_churn", "stress",
        "600-line churn of logs, definitions, reports, filters and rollbacks.",
        build_churn()))
    return cases


def build_scale():
    """Generate a stable 500-800 command workload."""
    rng = random.Random(SEED)
    lines = []
    conditions = ["ortho", "cardio", "neuro", "resp"]
    for index in range(24):
        condition = conditions[index % 4]
        lines.append("DEFINE ex=e%02d condition=%s level=%d reps=%d hold=%d impact=%d"
                     % (index, condition, index % 5 + 1, 8 + index % 12,
                        index % 6, index * 3 % 101))
    plans = {}
    for index in range(12):
        ex_id = "e%02d" % (index * 2)
        goal = 10 + (index % 4) * 5
        patient = "p%02d" % index
        plans[patient] = ex_id
        lines.append("ENROLL patient=%s ex=%s days=%d goal=%d"
                     % (patient, ex_id, 7 + index, goal))
    for round_no in range(35):
        for index in range(12):
            patient = "p%02d" % index
            goal = 10 + (index % 4) * 5
            reps = rng.randint(0, goal * 2 + 5)
            pain = rng.randint(0, 10)
            adherence = rng.randint(0, 100)
            lines.append("LOG patient=%s ex=%s reps=%d pain=%d adherence=%d"
                         % (patient, plans[patient], reps, pain, adherence))
    query_conditions = ["ortho", "cardio", "neuro", "resp"]
    for index in range(240):
        kind = index % 3
        if kind == 0:
            condition = query_conditions[index % 4]
            lines.append("FILTER condition=%s max_level=%d sort=%s limit=%d"
                         % (condition, index % 5 + 1,
                            ["id", "level", "impact"][index % 3],
                            3 + index % 8))
        elif kind == 1:
            lines.append("REPORT scope=patient patient=p%02d" % (index % 12))
        else:
            lines.append("REPORT scope=leaderboard k=%d" % (1 + index % 10))
    return lines


def build_churn():
    """Generate exactly 600 interleaved mutation and query commands."""
    rng = random.Random(SEED)
    lines = []
    conditions = ["ortho", "cardio", "neuro", "resp"]
    for index in range(30):
        lines.append("DEFINE ex=c%02d condition=%s level=%d reps=%d hold=%d impact=%d"
                     % (index, conditions[index % 4], index % 5 + 1,
                        6 + index % 20, index % 4, index * 7 % 101))
    plans = {}
    for index in range(20):
        patient = "q%02d" % index
        ex_id = "c%02d" % (index % 30)
        plans[patient] = ex_id
        lines.append("ENROLL patient=%s ex=%s days=%d goal=%d"
                     % (patient, ex_id, 5 + index, 8 + index % 7))
    for cycle in range(110):
        patient = "q%02d" % (cycle % 20)
        ex_id = plans[patient]
        lines.append("LOG patient=%s ex=%s reps=%d pain=%d adherence=%d"
                     % (patient, ex_id, rng.randint(0, 60),
                        rng.randint(0, 10), rng.randint(0, 100)))
        lines.append("REPORT scope=patient patient=%s" % patient)
        lines.append("FILTER condition=%s sort=impact limit=%d"
                     % (conditions[cycle % 4], 2 + cycle % 6))
        if cycle % 7 == 0:
            lines.append("ROLLBACK steps=%d" % (1 + cycle % 3))
        else:
            lines.append("DEFINE ex=churn%d condition=%s level=%d reps=%d hold=%d impact=%d"
                         % (cycle, conditions[(cycle + 1) % 4], cycle % 5 + 1,
                            5 + cycle % 20, cycle % 5, cycle * 9 % 101))
        lines.append("REPORT scope=leaderboard k=%d" % (1 + cycle % 12))
    return lines


def main():
    """Write all inputs and the exact schema 2.0 manifest."""
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p446_medical_exercise_assistant",
        "default_timeout_ms": TIMEOUT,
        "float_tol": None,
        "cases": cases,
    }
    MANIFEST.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
