"""Generate the deterministic p235 case corpus: inputs plus tests/manifest.json."""
import json
import os
import random

BASE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(BASE, "tests", "cases")
RNG = random.Random(7777)
SPECS = []

def add(case_id, tag, description, body):
    """Register one case with normalized trailing newline."""
    text = body.strip("\n") + "\n"
    SPECS.append({"id": case_id, "tag": tag, "description": description, "text": text})

def stress_scale():
    """600 deterministic mixed commands with a bounded live-table size."""
    lines = ["INIT sides=6 count=2 seed=99 threshold=9"]
    live = 0
    for _ in range(600):
        pick = RNG.random()
        if pick < 0.55 and live < 1800:
            count = RNG.randint(1, 3)
            lines.append("ROLL n=%d" % count)
            live += count
        elif pick < 0.65:
            lines.append("STATS")
        elif pick < 0.75:
            lines.append("REPORT k=5")
        elif pick < 0.85:
            lines.append("EVAL")
        elif live > 0:
            count = RNG.randint(1, min(3, live))
            lines.append("UNDO n=%d" % count)
            live -= count
        else:
            lines.append("ROLL n=2")
            live += 2
    lines.append("REPORT k=7 min=8")
    lines.append("EXIT")
    return "\n".join(lines)

def stress_churn():
    """Interleaved create/undo/query cycles across two configurations."""
    lines = []
    live = 0
    for cycle in range(6):
        lines.append("INIT sides=%d count=%d seed=%d" % (6 + cycle, 2 + cycle, 17 + cycle))
        live = 0
        for step in range(48):
            action = (cycle + step) % 7
            if action in (0, 1, 2, 3):
                lines.append("ROLL n=%d" % (1 + (step % 3)))
                live += 1 + (step % 3)
            elif action == 4:
                lines.append("EVAL")
            elif action == 5:
                lines.append("REPORT k=%d min=%d" % (1 + (step % 4), step % 10))
            elif live > 0:
                lines.append("UNDO n=%d" % (1 + (step % 2)))
                live -= 1 + (step % 2)
                if live < 0:
                    live = 0
            lines.append("STATS") if step % 11 == 0 else None
    lines.append("EXIT")
    return "\n".join(lines)

add("01_smoke_basic", "smoke", "default init, one roll, eval and report",
    """
INIT
ROLL
EVAL
STATS
REPORT
EXIT
""")
add("02_smoke_workflow", "smoke", "custom table, two rolls, undo and quit",
    """
INIT sides=8 count=3 seed=7
ROLL n=2
STATS
UNDO
EVAL
REPORT k=1
QUIT
""")
add("03_func_init_defaults", "functional", "defaults versus explicit configuration",
    """
INIT
INIT sides=20 count=1 seed=13
ROLL n=3
EVAL
REPORT k=2
EXIT
""")
add("04_func_roll_sequence", "functional", "seeded sequence and addressed eval",
    """
INIT sides=6 count=2 seed=12345
ROLL n=4
EVAL id=2
EVAL
STATS
EXIT
""")
add("05_func_eval_scoring", "functional", "two-sided dice trigger uniform, straight and triple bonuses",
    """
INIT sides=2 count=5 seed=5
ROLL n=6
EVAL
REPORT
STATS
EXIT
""")
add("06_func_undo_chain", "functional", "two staged rollbacks with queries between",
    """
INIT sides=10 count=3 seed=77 threshold=20
ROLL n=5
STATS
UNDO n=2
STATS
EVAL
UNDO n=1
REPORT
EXIT
""")
add("07_func_alert_threshold", "functional", "threshold hits and three-roll alert streak",
    """
INIT sides=4 count=2 seed=31 threshold=5
ROLL n=8
STATS
EXIT
""")
add("08_func_report_ranking", "functional", "multi-key ranking and filtered leaderboard",
    """
INIT sides=6 count=2 seed=2024 threshold=0
ROLL n=10
REPORT k=3
REPORT k=5 min=8
EXIT
""")
add("09_func_stats_median", "functional", "odd and even sample medians with quartiles",
    """
INIT sides=6 count=1 seed=9
ROLL n=1
STATS
ROLL n=6
STATS
EVAL
EXIT
""")
add("10_func_reinit_reset", "functional", "second INIT clears table, journal and RNG",
    """
INIT sides=6 count=2 seed=1
ROLL n=3
INIT sides=12 count=4 seed=99
ROLL
STATS
REPORT
EVAL
EXIT
""")
add("11_edge_empty", "boundary", "empty-table queries yield ERR EMPTY before recovery",
    """
INIT
STATS
REPORT
EVAL
UNDO
ROLL
EVAL
EXIT
""")
add("12_edge_thresholds", "boundary", "threshold equality sweeps at 2, 3 and 4",
    """
INIT sides=2 count=2 seed=0 threshold=4
ROLL n=12
INIT sides=2 count=2 seed=8 threshold=3
ROLL n=12
INIT sides=2 count=2 seed=6 threshold=2
ROLL n=6
STATS
REPORT
EXIT
""")
add("13_edge_zero_neg_extremes", "boundary", "seed zero, maximum seed, max dice and unreachable threshold",
    """
INIT sides=100 count=10 seed=0 threshold=0
ROLL n=10
STATS
REPORT k=10
INIT sides=2 count=1 seed=2147483646 threshold=2000
ROLL n=50
STATS
EXIT
""")
add("14_edge_single_and_ties", "boundary", "single-sample stats and tied report ranks",
    """
INIT sides=2 count=2 seed=3
ROLL
STATS
REPORT k=10
ROLL n=3
REPORT k=3
EVAL id=1
EXIT
""")
add("15_cf_early_exits", "control_flow", "blank lines, explicit exit and ignored trailing input",
    """

INIT sides=6 count=2 seed=4

ROLL
EVAL

EXIT
ROLL
STATS
""")
add("16_cf_loop_continue_break", "control_flow", "alternating guards, continues and recoveries",
    """
INIT sides=6 count=2 seed=44 threshold=9
ROLL
INIT bad=1
ROLL n=2
STATS
ROLL n=0
ROLL
REPORT k=2
UNDO
UNDO n=9
STATS
REPORT min=20
EVAL id=2
QUIT
""")
add("17_err_syntax_args", "error_handling", "syntax, duplicate, unknown and range errors with recovery",
    """
INIT sides=6 count=
INIT sides=6 count
INIT bogus=1
INIT sides=abc
INIT sides=1
INIT count=11
ROLL n=0
ROLL n=51
REPORT k=11
REPORT z=1
EVAL id=0
INIT sides=6 count=2 seed=3
EVAL id=999
INIT sides=6 sides=6
STATS x=1
FOO
INIT sides=4 count=2 seed=1
ROLL n=2
STATS
EXIT
""")
add("18_err_domain_recovery", "error_handling", "state, not-found and empty rollback errors recover",
    """
ROLL
INIT sides=6 count=2 seed=21
EVAL id=5
UNDO n=2
ROLL
UNDO n=2
EVAL
STATS
UNDO
ROLL
REPORT
EXIT
""")
add("19_stress_scale", "stress", "600 deterministic mixed commands against a live table", stress_scale())
add("20_stress_adversarial_churn", "stress", "repeated re-init and create/undo/report cycles", stress_churn())
add("21_func_filter_boundary", "functional", "leaderboard min filter inclusive boundaries",
    """
INIT sides=6 count=2 seed=11
ROLL n=12
REPORT min=12 k=3
REPORT min=11
REPORT min=13 k=2
REPORT min=0 k=10
STATS
EXIT
""")
add("22_edge_max_scale", "boundary", "ten hundred-sided dice across the maximum repeat count",
    """
INIT sides=100 count=10 seed=555
ROLL n=10
STATS
REPORT k=10
EVAL id=20
INIT sides=100 count=10 seed=555
ROLL n=20
EVAL id=20
STATS
EXIT
""")

def main():
    """Write all case inputs and the manifest consumed by smoke_runner."""
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for spec in SPECS:
        in_name = "cases/%s.in" % spec["id"]
        with open(os.path.join(BASE, "tests", in_name), "w", encoding="utf-8") as handle:
            handle.write(spec["text"])
        manifest_cases.append({
            "id": spec["id"],
            "tag": spec["tag"],
            "in_file": in_name,
            "out_file": "cases/%s.out" % spec["id"],
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": spec["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p235_dice_roll_simulator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(BASE, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))

if __name__ == "__main__":
    main()
