"""Generate deterministic TimeWise protocol cases and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def stress_scale():
    lines = []
    active = []
    for index in range(70):
        task_id = f"s{index}"
        priority = RNG.randint(1, 5)
        estimate = RNG.randint(10, 300)
        lines.append(f"REGISTER {task_id} task{index} {priority} {estimate}")
        active.append(task_id)
    for step in range(460):
        pick = RNG.random()
        if pick < 0.66 and active:
            task_id = RNG.choice(active)
            lines.append(f"PROGRESS {task_id} {RNG.randint(1, 120)}")
        elif pick < 0.82 and active:
            task_id = RNG.choice(active)
            lines.append(f"UPDATE {task_id} {RNG.randint(1, 5)} {RNG.randint(5, 400)}")
        elif pick < 0.90 and active:
            task_id = active.pop(RNG.randrange(len(active)))
            lines.append(f"REMOVE {task_id}")
        elif pick < 0.96:
            lo = RNG.randint(1, 4)
            lines.append(f"FILTER ALL {lo} 5 {RNG.randint(1, 20)}")
        else:
            task_id = f"x{step}"
            lines.append(f"REGISTER {task_id} extra{step} {RNG.randint(1, 5)} {RNG.randint(1, 600)}")
            active.append(task_id)
    lines.extend(["REPORT", "EXIT"])
    return "\n".join(lines)


def stress_churn():
    lines = []
    active = []
    for index in range(30):
        task_id = f"c{index}"
        lines.append(f"REGISTER {task_id} churn{index} {RNG.randint(1, 5)} {RNG.randint(20, 180)}")
        active.append(task_id)
    for step in range(200):
        task_id = f"c{RNG.randint(0, 50)}"
        mode = RNG.randrange(6)
        if mode == 0:
            lines.append(f"PROGRESS {task_id} {RNG.randint(1, 90)}")
        elif mode == 1:
            lines.append(f"UPDATE {task_id} {RNG.randint(1, 5)} {RNG.randint(5, 240)}")
        elif mode == 2:
            lines.append(f"REMOVE {task_id}")
        elif mode == 3:
            lines.append(f"REGISTER {task_id} fresh{step} {RNG.randint(1, 5)} {RNG.randint(5, 200)}")
        elif mode == 4:
            lines.append(f"ROLLBACK {RNG.randint(1, 3)}")
        else:
            lines.append(f"FILTER ALL 1 5 {RNG.randint(1, 15)}")
    lines.extend(["REPORT", "EXIT"])
    return "\n".join(lines)


def static_cases():
    return [
        ("01_smoke_basic", "smoke", "Register two tasks, filter, and report.",
         "REGISTER a1 inbox 3 60\nREGISTER b2 review 5 120\nFILTER ALL 1 5 10\nREPORT\nEXIT"),
        ("02_smoke_workflow", "smoke", "Plan, work, replan, and complete a task.",
         "REGISTER t1 write_spec 4 90\nPROGRESS t1 45\nUPDATE t1 5 60\nPROGRESS t1 15\nFILTER ALL 1 5 10\nREPORT\nEXIT"),
        ("03_func_register_duplicate", "functional", "Duplicate identity is rejected without mutation.",
         "REGISTER r1 alpha 2 30\nREGISTER r2 beta 1 10\nREGISTER r1 again 5 5\nFILTER ALL 1 5 10\nREMOVE nope\nREPORT\nEXIT"),
        ("04_func_update_replan", "functional", "Priority and estimate changes recompute progress.",
         "REGISTER u1 plan 1 40\nUPDATE u1 5 80\nUPDATE u1 3 10\nFILTER ALL 1 5 10\nREPORT\nEXIT"),
        ("05_func_progress_status", "functional", "Progress crosses OPEN, ACTIVE, and DONE.",
         "REGISTER p1 focus 5 100\nPROGRESS p1 25\nPROGRESS p1 75\nPROGRESS p1 10\nREGISTER p2 sprint 2 30\nPROGRESS p2 29\nREPORT\nEXIT"),
        ("06_func_remove_readd", "functional", "Removal frees an identity for clean re-creation.",
         "REGISTER m1 old 2 20\nPROGRESS m1 5\nREMOVE m1\nFILTER ALL 1 5 10\nREGISTER m1 new 4 50\nREPORT\nEXIT"),
        ("07_func_filter_sort", "functional", "Sorting ties resolve by progress then id.",
         "REGISTER z2 beta 3 40\nREGISTER z1 alpha 3 40\nREGISTER z3 gamma 3 40\nPROGRESS z1 10\nPROGRESS z3 20\nPROGRESS z2 5\nFILTER ALL 3 3 10\nFILTER ACTIVE 1 5 2\nEXIT"),
        ("08_func_report_metrics", "functional", "Median and p90 use integer ranks.",
         "REGISTER q1 one 1 11\nREGISTER q2 two 4 22\nREGISTER q3 three 2 33\nREGISTER q4 four 5 44\nPROGRESS q2 22\nPROGRESS q4 10\nREPORT\nEXIT"),
        ("09_func_rollback_chain", "functional", "Two checkpoint layers are undone in order.",
         "REGISTER a one 1 20\nPROGRESS a 10\nREMOVE a\nREGISTER b two 2 30\nROLLBACK 2\nFILTER ALL 1 5 10\nREPORT\nROLLBACK 1\nREPORT\nEXIT"),
        ("10_func_cross_state", "functional", "A mixed workflow preserves consistent state.",
         "REGISTER x1 design 4 120\nREGISTER x2 build 5 90\nPROGRESS x1 30\nUPDATE x2 4 120\nPROGRESS x2 119\nFILTER ACTIVE 1 5 10\nROLLBACK 1\nPROGRESS x2 1\nREPORT\nEXIT"),
        ("11_edge_empty", "boundary", "Empty and blank-only state reports zeros.", "\n\nREPORT\nFILTER ALL 1 5 10\n\nEXIT"),
        ("12_edge_thresholds", "boundary", "Exact estimate boundaries and replan transitions.", "REGISTER e1 edge 5 10\nPROGRESS e1 9\nPROGRESS e1 1\nPROGRESS e1 1\nREGISTER e2 exact 2 10\nPROGRESS e2 10\nUPDATE e1 4 15\nPROGRESS e1 5\nREPORT\nEXIT"),
        ("13_edge_zero_negative_extremes", "boundary", "Zero, negative, and maximum bounds stay graceful.", "REGISTER z1 task 0 30\nREGISTER z2 task 6 30\nREGISTER z3 task 2 0\nPROGRESS z1 -5\nUPDATE z1 5 0\nFILTER ALL 1 5 0\nFILTER OPEN 5 1 10\nREGISTER 12345678901234567 task 1 10\nREGISTER ok good 5 600\nPROGRESS ok 1441\nPROGRESS ok 1440\nREPORT\nEXIT"),
        ("14_edge_single_ties", "boundary", "Single-task scans and equal-key tie breaks.", "REGISTER one solo 3 90\nFILTER OPEN 3 3 1\nFILTER ALL 1 2 1\nPROGRESS one 1\nFILTER ALL 3 3 1\nREGISTER two pair 3 90\nPROGRESS two 1\nFILTER ALL 3 3 2\nEXIT"),
        ("15_cf_early_exits", "control_flow", "EXIT stops immediately and ignores trailing input.", "REGISTER q1 first 1 10\nEXIT\nREGISTER q2 second 2 20\nREPORT\n"),
        ("16_cf_loop_continue_break", "control_flow", "Blank lines and rejections continue into recovery.", "\nREGISTER c1 alpha 3 30\n\nPROGRESS c1 15\nFILTER OPEN 1 5 50\nFILTER DONE 1 5 50\nUPDATE c1 5 20\nFILTER ALL 1 5 2\nROLLBACK 1\nREPORT\nEXIT"),
        ("17_err_syntax_args", "error_handling", "Arity and scalar syntax errors are isolated per line.", "REGISTER a b 3\nREGISTER a b 3 30 extra\nUPDATE a 3\nREMOVE\nFILTER ALL 1 5\nREPORT extra\nROLLBACK\nPROGRESS a\nBOGUS\nFILTER ALL one 5 10\nREGISTER ok valid 2 20\nREPORT\nEXIT"),
        ("18_err_domain_recovery", "error_handling", "Missing identities and empty history recover cleanly.", "REGISTER d1 valid 2 20\nUPDATE missing 3 40\nPROGRESS missing 10\nREMOVE missing\nROLLBACK 1\nROLLBACK 1\nFILTER DONE 1 5 3\nREPORT\nEXIT"),
    ]


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    entries = []
    for case_id, tag, description, body in static_cases():
        (CASES / f"{case_id}.in").write_text(body.strip() + "\n", encoding="utf-8")
        entries.append((case_id, tag, description))
    for case_id, tag, description, body in (
        ("19_stress_scale", "stress", "530 deterministic mixed operations at scale.", stress_scale()),
        ("20_stress_adversarial_churn", "stress", "Interleaved churn with rollback and failed lookups.", stress_churn()),
    ):
        (CASES / f"{case_id}.in").write_text(body.strip() + "\n", encoding="utf-8")
        entries.append((case_id, tag, description))
    manifest = {
        "schema_version": "2.0", "task_id": "p360_timewise",
        "default_timeout_ms": 2000, "float_tol": None,
        "cases": [
            {"id": case_id, "tag": tag, "in_file": f"cases/{case_id}.in",
             "out_file": f"cases/{case_id}.out", "expected_exit_code": 0,
             "timeout_ms": 2000, "description": description}
            for case_id, tag, description in entries
        ],
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
