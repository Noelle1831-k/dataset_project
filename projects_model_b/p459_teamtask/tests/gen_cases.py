"""Generate the deterministic TeamTask model-B acceptance corpus."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"


def stress_scale():
    rng = random.Random(7777)
    owners = ["alice", "bob", "carol", "dave", "erin"]
    lines = []
    active = []
    for index in range(1, 121):
        task_id = "k%03d" % index
        owner = owners[index % len(owners)]
        lines.append("CREATE %s %s %d %d %d" % (
            task_id, owner, rng.randint(1, 5), rng.randint(0, 1000), rng.randint(0, 365)))
        active.append(task_id)
    for _ in range(220):
        task_id = rng.choice(active)
        lines.append("UPDATE %s priority=%d points=%d due=%d" % (
            task_id, rng.randint(1, 5), rng.randint(0, 1000), rng.randint(0, 365)))
    for _ in range(100):
        status = rng.choice(["ANY", "TODO", "DOING", "REVIEW", "DONE"])
        lines.append("FILTER %s %d" % (status, rng.randint(1, 5)))
    for _ in range(50):
        lines.append("DASHBOARD " + rng.choice(owners))
    for _ in range(50):
        lines.append("LEADERBOARD %d" % rng.randint(1, 10))
    for _ in range(60):
        lines.append("ROLLBACK %d" % rng.randint(1, 4))
    lines.append("EXIT")
    return "\n".join(lines) + "\n"


def stress_churn():
    rng = random.Random(7777)
    owners = ["alice", "bob", "carol", "dave"]
    statuses = ["DOING", "REVIEW", "DONE", "TODO"]
    lines = []
    active = []
    for index in range(1, 81):
        task_id = "c%03d" % index
        lines.append("CREATE %s %s %d %d %d" % (
            task_id, owners[index % 4], rng.randint(1, 5),
            rng.randint(0, 1000), rng.randint(0, 365)))
        active.append(task_id)
    for step in range(94):
        mode = step % 6
        if mode == 0:
            task_id = rng.choice(active)
            lines.append("UPDATE %s points=%d priority=%d" % (
                task_id, rng.randint(0, 1000), rng.randint(1, 5)))
        elif mode == 1:
            task_id = rng.choice(active)
            lines.append("UPDATE %s status=%s" % (task_id, rng.choice(statuses)))
        elif mode == 2:
            task_id = rng.choice(active)
            lines.append("REMOVE " + task_id)
        elif mode == 3:
            lines.append("FILTER %s %d" % (rng.choice(statuses), rng.randint(1, 5)))
        elif mode == 4:
            lines.append("DASHBOARD " + rng.choice(owners))
        else:
            lines.append("LEADERBOARD %d" % rng.randint(1, 6))
        lines.append("ROLLBACK %d" % rng.randint(1, 3))
    lines.append("EXIT")
    return "\n".join(lines) + "\n"


CASES = [
    ("01_smoke_basic", "smoke", "Create tasks and inspect the basic dashboard and board.",
     "CREATE t1 alice 4 40 3\nCREATE t2 bob 2 15 9\nUPDATE t1 status=DOING\nFILTER ANY 2\nDASHBOARD alice\nLEADERBOARD 3\n"),
    ("02_smoke_workflow", "smoke", "A complete review-to-done workflow.",
     "CREATE alpha alice 5 80 1\nCREATE beta bob 3 30 4\nCREATE gamma alice 2 10 7\nUPDATE alpha status=DOING\nUPDATE alpha status=REVIEW\nUPDATE alpha status=DONE\nUPDATE gamma status=DOING\nDASHBOARD alice\nLEADERBOARD 2\nFILTER DONE 1\n"),
    ("03_func_create_update", "functional", "Creation collisions and atomic field updates.",
     "CREATE t1 alice 3 20 5\nCREATE t1 bob 2 10 1\nUPDATE t1 points=55 priority=5\nUPDATE t1 owner=carol due=0\nFILTER ANY 1\nDASHBOARD carol\n"),
    ("04_func_assign_status", "functional", "Reassignment and every legal status edge.",
     "CREATE a alice 1 5 10\nUPDATE a status=DOING\nUPDATE a owner=bob\nUPDATE a status=REVIEW\nUPDATE a status=DONE\nDASHBOARD bob\nFILTER DONE 1\n"),
    ("05_func_remove_lookup", "functional", "Removal, absent lookups and identity reuse.",
     "CREATE r1 alice 4 25 2\nCREATE r2 bob 2 12 6\nREMOVE r1\nFILTER ANY 1\nREMOVE r1\nCREATE r1 carol 5 90 1\nDASHBOARD bob\nROLLBACK 1\n"),
    ("06_func_filter_sort", "functional", "Multi-key filtering order with ties.",
     "CREATE z alice 5 10 9\nCREATE a alice 5 10 2\nCREATE m alice 5 10 2\nCREATE b alice 4 99 0\nUPDATE b status=DOING\nFILTER ANY 4\nFILTER TODO 5\nFILTER DOING 1\n"),
    ("07_func_leaderboard_ties", "functional", "Leaderboard tie-breaks by points, count and owner.",
     "CREATE t1 alice 1 60 0\nCREATE t2 bob 1 60 0\nCREATE t3 carol 1 30 0\nCREATE t4 carol 1 30 0\nCREATE t5 dave 5 1 0\nUPDATE t1 status=DOING\nUPDATE t1 status=REVIEW\nUPDATE t1 status=DONE\nUPDATE t2 status=DOING\nUPDATE t2 status=REVIEW\nUPDATE t2 status=DONE\nUPDATE t3 status=DOING\nUPDATE t3 status=REVIEW\nUPDATE t3 status=DONE\nUPDATE t4 status=DOING\nUPDATE t4 status=REVIEW\nUPDATE t4 status=DONE\nLEADERBOARD 4\n"),
    ("08_func_dashboard_metrics", "functional", "Median, P90 and completion basis-point rollups.",
     "CREATE p1 alice 2 0 0\nCREATE p2 alice 2 10 1\nCREATE p3 alice 3 20 2\nCREATE p4 alice 4 30 3\nCREATE p5 alice 5 1000 4\nUPDATE p2 status=DOING\nUPDATE p2 status=REVIEW\nUPDATE p2 status=DONE\nUPDATE p5 status=DOING\nUPDATE p5 status=REVIEW\nUPDATE p5 status=DONE\nDASHBOARD alice\n"),
    ("09_func_rollback_chain", "functional", "Chained rollback replay across mixed mutations.",
     "CREATE x alice 1 10 1\nUPDATE x points=20\nCREATE y bob 2 25 2\nREMOVE x\nROLLBACK 2\nFILTER ANY 1\nROLLBACK 1\nDASHBOARD alice\nROLLBACK 1\n"),
    ("10_func_state_machine", "functional", "Legal and illegal state transitions.",
     "CREATE s alice 3 10 1\nUPDATE s status=REVIEW\nUPDATE s status=DOING\nUPDATE s status=DOING\nUPDATE s status=REVIEW\nUPDATE s status=DONE\nUPDATE s status=TODO\nUPDATE s status=DONE\nUPDATE s status=REVIEW\nUPDATE s status=DOING\nUPDATE s status=TODO\nFILTER TODO 1\n"),
    ("11_edge_empty", "boundary", "Empty registry queries and blank-line tolerance.",
     "\n\nFILTER ANY 1\nFILTER DONE 5\nDASHBOARD nobody\nLEADERBOARD 10\nROLLBACK 1\n\nQUIT\n"),
    ("12_edge_thresholds", "boundary", "Inclusive lower, upper and invalid threshold sweeps.",
     "CREATE lo alice 1 0 0\nCREATE hi bob 5 1000 365\nCREATE oob alice 6 10 1\nCREATE neg alice 2 -1 1\nCREATE late alice 2 1 366\nFILTER ANY 1\nFILTER ANY 5\nFILTER DONE 1\nLEADERBOARD 1\nLEADERBOARD 10\n"),
    ("13_edge_zero_neg_extremes", "boundary", "Zero, negative and large values at rollback bounds.",
     "CREATE zero alice 1 0 0\nUPDATE zero points=1000 due=365 priority=5\nROLLBACK 0\nROLLBACK -1\nROLLBACK 51\nROLLBACK 1\nFILTER ANY 5\nDASHBOARD alice\n"),
    ("14_edge_single_and_ties", "boundary", "Single-entity ordering and tie behavior.",
     "CREATE only solo 3 50 7\nFILTER ANY 3\nFILTER DONE 1\nDASHBOARD solo\nDASHBOARD ghost\nLEADERBOARD 5\nLEADERBOARD 1\n"),
    ("15_cf_early_exits", "control_flow", "Exit argument guards and explicit termination.",
     "CREATE q alice 2 10 2\nEXIT extra\nFILTER ANY 1\nQUIT\nCREATE never bob 1 1 1\n"),
    ("16_cf_loop_continue_break", "control_flow", "Blank and malformed lines do not abort the loop.",
     "\nCREATE a alice 1 5 1\nBOGUS one two\n\nCREATE b bob 5 10 2\nUPDATE a points=notanumber\n\nFILTER ANY 1\nREMOVE missing\nDASHBOARD bob\nEXIT\n"),
    ("17_err_syntax_args", "error_handling", "Syntax, arity and assignment failures followed by recovery.",
     "CREATE bad alice 3 5\nCREATE bad2 alice x 5 1\nUPDATE bad2 points\nUPDATE bad2 points=1 points=2\nUPDATE bad2 =4\nFLY\nFILTER ANY\nFILTER NOPE 1\nDASHBOARD\nCREATE good bob 2 9 3\n"),
    ("18_err_domain_recovery", "error_handling", "Domain errors are recoverable without corrupting state.",
     "CREATE d alice 1 10 1\nCREATE d bob 2 20 2\nUPDATE d status=DONE\nUPDATE d status=REVIEW\nUPDATE d priority=9\nUPDATE d owner=bad!name\nREMOVE ghost\nROLLBACK 0\nUPDATE d status=DOING\nCREATE e carol 5 40 2\nFILTER ANY 1\n"),
    ("19_stress_scale", "stress", "Six hundred deterministic bulk commands.", stress_scale()),
    ("20_stress_adversarial_churn", "stress", "Interleaved mutate, query and rollback churn.",
     stress_churn()),
]


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, description, content in CASES:
        (CASES_DIR / (case_id + ".in")).write_text(content, encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p459_teamtask",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
