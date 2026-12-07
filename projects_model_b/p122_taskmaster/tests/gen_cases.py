"""Generate the deterministic TaskMaster acceptance corpus (seed 7777)."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
SEED = 7777


def emit(case_id, tag, text, description, timeout=2000):
    """Write one input file and append its manifest entry."""
    lines = [line for line in text.strip("\n").splitlines() if line.strip()]
    lines.append("EXIT")
    (CASES / f"{case_id}.in").write_text("\n".join(lines) + "\n", encoding="utf-8")
    entry = {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    }
    entries.append(entry)


def churn(rng, steps, prefix):
    """Build valid interleaved mutations while tracking exact live ids."""
    lines = []
    states = [set()]
    counter = 1
    for index in range(steps):
        live = states[-1]
        roll = rng.randrange(100)
        if (roll < 26 or not live) and len(live) < 180:
            title = f"{prefix}{counter}"
            lines.append(
                f"ADD title={title} pri={rng.randint(1, 5)} "
                f"dur={rng.randint(5, 180)} slot={rng.randint(0, 1439)} "
                f"tag={rng.choice(['work', 'home', 'study'])}"
            )
            states.append(set(live) | {counter})
            counter += 1
        elif roll < 55 and live:
            task_id = rng.choice(sorted(live))
            field = rng.choice(["pri", "dur", "slot", "status", "tag"])
            if field == "pri":
                value = rng.randint(1, 5)
            elif field == "dur":
                value = rng.randint(1, 1440)
            elif field == "slot":
                value = rng.randint(0, 1439)
            elif field == "status":
                value = rng.choice(["pending", "done"])
            else:
                value = rng.choice(["work", "home", "study", "misc"])
            lines.append(f"UPDATE id={task_id} {field}={value}")
            states.append(set(live))
        elif roll < 70 and live:
            task_id = rng.choice(sorted(live))
            lines.append(f"REMOVE id={task_id}")
            states.append(set(live) - {task_id})
        elif roll < 76 and len(states) > 1:
            depth = len(states) - 1
            count = rng.randint(1, min(3, depth))
            lines.append(f"ROLLBACK steps={count}")
            states = states[:len(states) - count]
        else:
            command = rng.choice(
                [
                    "FILTER", "FILTER pri=5", "FILTER status=done",
                    "FILTER tag=work", "SCHEDULE", "REPORT",
                ]
            )
            lines.append(command)
    return "\n".join(lines)


entries = []

emit("01_smoke_basic", "smoke", """
ADD title=Inbox pri=4 dur=30 slot=600 tag=work
REPORT
FILTER
""", "Create one task and query report/filter basics.")

emit("02_smoke_workflow", "smoke", """
ADD title=Plan pri=3 dur=45 slot=540 tag=work
ADD title=Review pri=2 dur=25 slot=700 tag=study
UPDATE id=1 status=done pri=5
FILTER status=done
SCHEDULE
REPORT
""", "Create, complete, filter, schedule, and report in one session.")

emit("03_func_add_filter", "functional", """
ADD title=Alpha pri=5 dur=40 slot=800 tag=work
ADD title=Beta pri=2 dur=15 slot=100 tag=home
ADD title=Gamma pri=5 dur=60 slot=300 tag=study
FILTER tag=work
FILTER pri=5
FILTER min_dur=20 max_dur=50
""", "Exercise tag, priority, and duration filters.")

emit("04_func_update_state", "functional", """
ADD title=Draft pri=2 dur=20 slot=60 tag=work
ADD title=Post pri=4 dur=35 slot=120 tag=home
UPDATE id=1 title=Final pri=5 dur=50 slot=30 tag=work
UPDATE id=2 status=done
UPDATE id=1 status=done
FILTER status=done
REPORT
""", "Apply multi-field updates and status transitions.")

emit("05_func_remove_lookup", "functional", """
ADD title=One pri=1 dur=10 slot=1 tag=home
ADD title=Two pri=3 dur=20 slot=2 tag=work
ADD title=Three pri=5 dur=30 slot=3 tag=study
REMOVE id=2
UPDATE id=2 pri=4
FILTER
REPORT
""", "Remove an indexed task and recover from a stale lookup.")

emit("06_func_schedule_priority", "functional", """
ADD title=Low pri=1 dur=60 slot=0 tag=home
ADD title=High pri=5 dur=30 slot=900 tag=work
ADD title=Mid pri=3 dur=45 slot=100 tag=study
ADD title=Top pri=5 dur=20 slot=700 tag=work
SCHEDULE
FILTER
""", "Priority-first greedy scheduling with deterministic starts.")

emit("07_func_schedule_fit", "functional", """
ADD title=Block pri=5 dur=600 slot=0 tag=work
ADD title=Other pri=4 dur=300 slot=10 tag=home
ADD title=Late pri=3 dur=300 slot=20 tag=study
ADD title=Tiny pri=2 dur=240 slot=30 tag=misc
SCHEDULE
REPORT
""", "Gap fitting and unplaced-task accounting.")

emit("08_func_report_math", "functional", """
ADD title=A pri=1 dur=10 slot=0 tag=home
ADD title=B pri=2 dur=20 slot=10 tag=home
ADD title=C pri=3 dur=30 slot=30 tag=home
ADD title=D pri=4 dur=40 slot=60 tag=home
ADD title=E pri=5 dur=121 slot=100 tag=home
REPORT
""", "Odd-count mean, median, p90, and long-task rollup.")

emit("09_func_rollback_chain", "functional", """
ADD title=A pri=1 dur=10 slot=0 tag=home
ADD title=B pri=2 dur=20 slot=20 tag=work
UPDATE id=2 pri=5
ROLLBACK steps=1
FILTER
ROLLBACK steps=2
FILTER
ADD title=C pri=3 dur=30 slot=40 tag=study
REPORT
""", "Rollback one update, then the full mutation chain.")

emit("10_func_cross_state", "functional", """
ADD title=First pri=4 dur=30 slot=0 tag=work
ADD title=Second pri=2 dur=45 slot=100 tag=home
ADD title=Third pri=3 dur=25 slot=300 tag=study
UPDATE id=2 status=done
REMOVE id=3
ROLLBACK steps=1
FILTER
SCHEDULE
REPORT
""", "Restore a removal and reuse state across all query types.")

emit("11_edge_empty", "boundary", """
FILTER
SCHEDULE
REPORT
ROLLBACK steps=1
""", "All read commands and rollback on an empty repository.")

emit("12_edge_thresholds", "boundary", """
ADD title=A pri=1 dur=120 slot=0 tag=home
ADD title=B pri=1 dur=120 slot=120 tag=home
ADD title=C pri=1 dur=120 slot=240 tag=home
ADD title=D pri=1 dur=120 slot=360 tag=home
REPORT
ADD title=E pri=1 dur=1 slot=480 tag=home
REPORT
FILTER min_dur=120 max_dur=120
FILTER min_dur=121 max_dur=121
""", "Sweep the 120-minute long threshold and exact filter bounds.")

emit("13_edge_zero_neg_extremes", "boundary", """
ADD title=Bad pri=0 dur=10 slot=0
ADD title=Bad dur=-1 pri=2 slot=0
ADD title=Bad slot=1440 pri=2 dur=1
ADD title=Full pri=1 dur=1440 slot=0 tag=home
ADD title=Last pri=5 dur=1440 slot=1439 tag=work
FILTER
REPORT
UPDATE id=999 pri=5
""", "Reject zero, negative, and out-of-range values, then recover.")

emit("14_edge_single_and_ties", "boundary", """
ADD title=SameA pri=3 dur=30 slot=300 tag=work
ADD title=SameB pri=3 dur=30 slot=300 tag=home
ADD title=SameC pri=3 dur=30 slot=300 tag=study
FILTER
SCHEDULE
UPDATE id=2 status=done
FILTER status=pending
SCHEDULE
""", "Single-task and exact multi-key tie ordering.")

emit("15_cf_early_exits", "control_flow", """
ADD title=Only pri=5 dur=10 slot=0 tag=work
REPORT
EXIT
ADD title=Ignored pri=1 dur=10 slot=1
""", "Exit immediately after a valid command.")

emit("16_cf_loop_continue_break", "control_flow", """
FILTER pri=0
ADD title=X pri=9 dur=10 slot=0
FILTER
ADD title=Ok pri=2 dur=10 slot=5 tag=home
UPDATE id=7 status=done
ADD title=Next pri=1 dur=1 slot=1439 tag=work
REPORT
""", "Invalid lines are skipped while valid work continues.")

emit("17_err_syntax_args", "error_handling", """
ADD title=NoPri dur=10 slot=0
ADD title=Double pri=2 pri=3 dur=1 slot=0
ADD title=Unknown pri=2 dur=1 slot=0 color=red
ADD pri=2 dur=1 slot=0
FILTER bogus=1
FROBNICATE x=1
ADD title=Good pri=2 dur=1 slot=0 tag=ok
""", "Malformed key/value syntax, duplicates, and unknown keys.")

emit("18_err_domain_recovery", "error_handling", """
UPDATE id=1 pri=4
REMOVE id=1
ADD title=Seed pri=5 dur=10 slot=0 tag=work
UPDATE id=1 title=Seed2 pri=6
UPDATE id=1 dur=0
ROLLBACK steps=7
ROLLBACK steps=1
FILTER
UPDATE id=1 status=done
""", "Domain errors followed by a valid recovery sequence.")

rng = random.Random(SEED)
emit("19_stress_scale", "stress", churn(rng, 620, "S"), 
     "Six-hundred-command mixed workload.", 5000)
emit("20_stress_adversarial_churn", "stress", churn(rng, 300, "C"),
     "Interleaved create/update/remove/rollback/query churn.", 5000)

manifest = {
    "schema_version": "2.0",
    "task_id": "p122_taskmaster",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": entries,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
)
print(f"generated {len(entries)} cases")
