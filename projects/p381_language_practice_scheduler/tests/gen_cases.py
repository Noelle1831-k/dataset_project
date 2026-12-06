"""Deterministic generator for the semantic-preservation case suite."""
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
SKILLS = ["english", "spanish", "german", "french", "italian"]


def render(lines):
    return "\n".join(lines) + "\n"


def basic_smoke():
    return render([
        "ADD a1 english 30 3",
        "ADD a2 spanish 45 2",
        "STATS",
        "QUIT",
    ])


def workflow_smoke():
    return render([
        "ADD w1 german 25 4",
        "ADD w2 german 40 2",
        "LOG w1 10",
        "QUERY german",
        "PLAN 60",
        "STATS",
    ])


def func_add_query():
    lines = ["ADD q1 english 30 2", "ADD q2 english 20 3", "ADD q3 english 15 3"]
    lines.append("ADD q4 french 50 5")
    lines.append("QUERY english")
    lines.append("QUERY french 3")
    lines.append("QUERY english 5")
    lines.append("QUIT")
    return render(lines)


def func_log_update():
    lines = [
        "ADD l1 spanish 60 2",
        "LOG l1 15",
        "LOG l1 5",
        "UPD l1 40 4",
        "LOG l1 40",
        "QUERY spanish",
        "RANK 2",
        "STATS",
    ]
    return render(lines)


def func_delete_undo():
    lines = [
        "ADD d1 italian 20 1",
        "ADD d2 italian 10 5",
        "LOG d2 7",
        "DEL d2",
        "STATS",
        "UNDO",
        "QUERY italian",
        "UNDO",
        "QUERY italian",
        "STATS",
    ]
    return render(lines)


def func_undo_chain():
    lines = [
        "ADD c1 french 20 1",
        "ADD c2 french 30 2",
        "LOG c1 9",
        "UPD c2 35 4",
        "LOG c2 12",
        "RANK 5",
        "UNDO",
        "UNDO",
        "RANK 5",
        "UNDO",
        "UNDO",
        "QUERY french",
        "QUIT",
    ]
    return render(lines)


def func_plan_budget():
    lines = [
        "ADD p1 english 40 5",
        "ADD p2 english 15 3",
        "ADD p3 spanish 25 4",
        "ADD p4 german 10 5",
        "ADD p5 italian 60 1",
        "PLAN 0",
        "PLAN 25",
        "PLAN 55",
        "PLAN 120",
        "PLAN 500",
    ]
    return render(lines)


def func_rank_ties():
    lines = [
        "ADD t1 english 30 1",
        "ADD t2 german 30 5",
        "ADD t3 german 20 3",
        "ADD t4 german 40 3",
        "LOG t1 30",
        "LOG t2 15",
        "LOG t3 10",
        "LOG t4 30",
        "RANK 10",
        "RANK 3",
        "RANK 1",
        "QUERY german",
    ]
    return render(lines)


def func_stats_aggregate():
    lines = [
        "ADD s1 english 10 1",
        "ADD s2 english 20 2",
        "ADD s3 spanish 30 3",
        "ADD s4 spanish 40 4",
        "ADD s5 german 50 5",
        "LOG s1 10",
        "LOG s2 15",
        "LOG s3 0",
        "LOG s5 25",
        "STATS",
        "QUERY spanish 3",
    ]
    return render(lines)


def func_cross_state():
    lines = [
        "ADD x1 german 60 3",
        "ADD x2 german 15 4",
        "LOG x1 20",
        "UPD x1 30 2",
        "DEL x2",
        "PLAN 45",
        "STATS",
        "UNDO",
        "PLAN 45",
        "RANK 4",
        "STATS",
        "QUIT",
    ]
    return render(lines)


def edge_empty():
    return "  \n\t\n\n   \n"


def edge_thresholds():
    lines = [
        "ADD b1 english 1 1",
        "ADD b2 english 1440 5",
        "LOG b1 1",
        "PLAN 1",
        "PLAN 2",
        "PLAN 1441",
        "QUERY english 1",
        "QUERY english 5",
        "RANK 1",
        "RANK 100",
        "STATS",
    ]
    return render(lines)


def edge_extremes():
    lines = [
        "ADD z1 english 60 2",
        "LOG z1 -3",
        "LOG z1 0",
        "LOG z1 +5",
        "ADD z2 english 00030 3",
        "ADD z3 english 999999 2",
        "ADD z4 english 60 9",
        "ADD z5 english 60 -1",
        "ADD z6 english 1440 5",
        "LOG z6 1440",
    ]
    for _ in range(70):
        lines.append("LOG z6 1440")
    lines.append("RANK 2")
    lines.append("UNDO")
    lines.append("RANK 2")
    lines.append("STATS")
    return render(lines)


def edge_ties():
    lines = [
        "ADD e1 spanish 30 3",
        "LOG e1 15",
        "QUERY spanish",
        "QUERY spanish 4",
        "RANK 5",
        "PLAN 30",
        "PLAN 29",
        "ADD e2 spanish 30 3",
        "ADD e3 spanish 30 3",
        "LOG e2 15",
        "LOG e3 7",
        "RANK 5",
        "QUERY spanish",
        "STATS",
    ]
    return render(lines)


def cf_early_exits():
    lines = [
        "ADD g1 english 20 2",
        "ADD g1 english 30 2",
        "LOG g9 5",
        "ADD g2 french 0 5",
        "QUERY klingon",
        "ADD g3 german 10 5",
        "STATS",
        "QUIT",
        "ADD never english 5 1",
        "STATS",
    ]
    return render(lines)


def cf_loops():
    lines = [
        "ADD v1 english 12 1",
        "ADD v2 english 7 5",
        "ADD v3 english 9 3",
        "ADD v4 english 30 4",
        "PLAN 20",
        "LOG v2 7",
        "LOG v3 3",
        "RANK 2",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY english",
        "PLAN 100",
    ]
    return render(lines)


def err_syntax_args():
    lines = [
        "HELLO",
        "ADD",
        "ADD a1 english 30",
        "ADD a/b english 30 2",
        "ADD a1 english! 30 2",
        "ADD a2 english thirty 2",
        "ADD a3 english 30 two",
        "LOG a1",
        "LOG a1 5 extra",
        "UPD a1 20",
        "DEL",
        "PLAN",
        "RANK",
        "STATS extra",
    ]
    return render(lines)


def err_domain_recovery():
    lines = [
        "ADD r1 english 20 3",
        "ADD r1 english 20 3",
        "LOG r9 10",
        "UPD r9 15 2",
        "DEL r9",
        "UNDO",
        "STATS",
        "ADD r2 english 15 2",
        "LOG r2 15",
        "DEL r2",
        "UNDO",
        "UNDO",
        "QUERY english",
        "RANK 3",
        "PLAN 10",
        "STATS",
    ]
    return render(lines)


def err_undo_empty():
    lines = [
        "UNDO",
        "UNDO",
        "ADD h1 german 20 2",
        "LOG h1 5",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY german",
        "STATS",
        "QUIT",
        "UNDO",
    ]
    return render(lines)


def stress_scale():
    rng = random.Random(2026)
    lines = []
    ids = []
    for i in range(120):
        sid = "u%03d" % i
        ids.append(sid)
        lines.append("ADD %s %s %d %d" % (sid, SKILLS[i % 5], rng.randint(10, 90), rng.randint(1, 5)))
    for i in range(120):
        lines.append("LOG %s %d" % (ids[i], rng.randint(1, 45)))
    for i in range(100):
        lines.append("UPD %s %d %d" % (ids[i], rng.randint(10, 120), rng.randint(1, 5)))
    for i in range(60):
        skill = SKILLS[i % 5]
        lines.append("QUERY %s %d" % (skill, rng.randint(1, 5)))
    for i in range(20):
        lines.append("PLAN %d" % rng.choice([0, 50, 240, 600, 1200]))
    for i in range(20):
        lines.append("RANK %d" % rng.choice([1, 5, 20, 100]))
    for i in range(10):
        lines.append("STATS")
    for i in range(80):
        sid = ids[rng.randint(0, 99)]
        lines.append("LOG %s %d" % (sid, rng.randint(1, 20)))
    lines.append("QUIT")
    return render(lines)


def stress_churn():
    rng = random.Random(2026)
    lines = []
    live = []
    counter = 0
    for step in range(560):
        choice = rng.randint(0, 9)
        if choice <= 2 or len(live) == 0:
            counter += 1
            sid = "k%03d" % counter
            live.append(sid)
            lines.append("ADD %s %s %d %d" % (sid, SKILLS[counter % 5], rng.randint(5, 60), rng.randint(1, 5)))
        elif choice <= 4:
            sid = live[rng.randint(0, len(live) - 1)]
            lines.append("LOG %s %d" % (sid, rng.randint(1, 30)))
        elif choice == 5:
            sid = live[rng.randint(0, len(live) - 1)]
            lines.append("UPD %s %d %d" % (sid, rng.randint(5, 80), rng.randint(1, 5)))
        elif choice == 6:
            index = rng.randint(0, len(live) - 1)
            sid = live.pop(index)
            lines.append("DEL %s" % sid)
        elif choice == 7:
            lines.append("UNDO")
        elif choice == 8:
            lines.append("RANK %d" % rng.choice([3, 10, 50]))
        else:
            lines.append("QUERY %s" % SKILLS[rng.randint(0, 4)])
    lines.append("PLAN 240")
    lines.append("STATS")
    return render(lines)


CASES_LIST = [
    ("01_smoke_basic", "smoke", "create two sessions and read aggregate totals", basic_smoke()),
    ("02_smoke_workflow", "smoke", "add, log, query, plan and stats in one flow", workflow_smoke()),
    ("03_func_add_query", "functional", "skill queries with priority floors and empty results", func_add_query()),
    ("04_func_log_update", "functional", "accumulating logs and replacing targets", func_log_update()),
    ("05_func_delete_undo", "functional", "delete followed by inverse replay", func_delete_undo()),
    ("06_func_undo_chain", "functional", "multi-step undo stack unwinding", func_undo_chain()),
    ("07_func_plan_budget", "functional", "greedy budget planning across budgets", func_plan_budget()),
    ("08_func_rank_ties", "functional", "ranking tie-breaks and top-K truncation", func_rank_ties()),
    ("09_func_stats_aggregate", "functional", "median, percent and average priority math", func_stats_aggregate()),
    ("10_func_cross_state", "functional", "state shared across churn, plan and undo", func_cross_state()),
    ("11_edge_empty", "boundary", "whitespace-only input exits cleanly", edge_empty()),
    ("12_edge_thresholds", "boundary", "exact limits and inclusive comparisons", edge_thresholds()),
    ("13_edge_zero_neg_extremes", "boundary", "zero, negative and capped extremes", edge_extremes()),
    ("14_edge_single_and_ties", "boundary", "single-session and identical-key ties", edge_ties()),
    ("15_cf_early_exits", "control_flow", "guard clauses and QUIT terminating the stream", cf_early_exits()),
    ("16_cf_loop_continue_break", "control_flow", "plan skips oversized items then drains history", cf_loops()),
    ("17_err_syntax_args", "error_handling", "malformed arity, tokens and bad numerics", err_syntax_args()),
    ("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery", err_domain_recovery()),
    ("19_err_undo_empty", "error_handling", "undo on empty and exhausted history", err_undo_empty()),
    ("20_stress_scale", "stress", "600+ deterministic commands over 120 sessions", stress_scale()),
    ("21_stress_adversarial_churn", "stress", "interleaved add/log/upd/del/undo churn", stress_churn()),
]


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p381_language_practice_scheduler",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, description, body in CASES_LIST:
        in_name = case_id + ".in"
        (CASES / in_name).write_text(body, encoding="utf-8")
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(CASES_LIST))


if __name__ == "__main__":
    main()
