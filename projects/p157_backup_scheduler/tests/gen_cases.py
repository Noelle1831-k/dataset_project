import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)


def text(lines):
    if not lines:
        return ""
    return "\n".join(lines) + "\n"


def base_cases():
    return [
        ("01_smoke_basic", "smoke", "Create two jobs and inspect state.",
         ["ADD 1 Docs LOCAL DAILY 2 120",
          "ADD 2 Photos CLOUD WEEKLY 4 380",
          "TOGGLE 2",
          "QUERY ALL",
          "QUERY STATS",
          "PLAN 1 250",
          "QUIT"]),
        ("02_smoke_workflow", "smoke", "Update, plan, undo and verify.",
         ["ADD 1 photos CLOUD WEEKLY 4 500",
          "ADD 2 code EXTERNAL DAILY 5 80",
          "UPDATE 1 PRIORITY 5",
          "TOGGLE 2",
          "PLAN 7 200",
          "QUERY ALL",
          "UNDO",
          "QUERY ALL",
          "QUIT"]),
        ("03_func_add_update", "functional", "All update fields across jobs.",
         ["ADD 10 alpha LOCAL DAILY 1 10",
          "ADD 11 beta EXTERNAL WEEKLY 2 20",
          "UPDATE 10 NAME gamma",
          "UPDATE 10 DEST CLOUD",
          "UPDATE 10 FREQ MONTHLY",
          "UPDATE 10 PRIORITY 5",
          "UPDATE 10 SIZE 999",
          "UPDATE 11 SIZE 0",
          "QUERY ALL",
          "QUIT"]),
        ("04_func_delete_toggle", "functional", "Toggle and delete transitions.",
         ["ADD 1 a LOCAL DAILY 1 10",
          "ADD 2 b CLOUD WEEKLY 2 20",
          "ADD 3 c EXTERNAL MONTHLY 3 30",
          "TOGGLE 2",
          "TOGGLE 3",
          "TOGGLE 2",
          "DELETE 1",
          "QUERY ALL",
          "DELETE 2",
          "QUERY ALL",
          "DELETE 3",
          "QUERY ALL",
          "QUIT"]),
        ("05_func_query_filters", "functional", "Every query filter mode.",
         ["ADD 1 alpha LOCAL DAILY 5 100",
          "ADD 2 betalpha CLOUD WEEKLY 4 200",
          "ADD 3 gamma EXTERNAL MONTHLY 3 300",
          "ADD 4 alphabeta LOCAL MONTHLY 2 400",
          "QUERY DEST LOCAL",
          "QUERY FREQ MONTHLY",
          "QUERY NAME alpha",
          "QUERY ENABLED 0",
          "TOGGLE 3",
          "QUERY ENABLED 0",
          "QUERY NAME zzz",
          "QUIT"]),
        ("06_func_rank_ties", "functional", "Multi-key ranking and tie-breaks.",
         ["ADD 9 same LOCAL DAILY 4 100",
          "ADD 2 tie CLOUD WEEKLY 4 100",
          "ADD 7 big EXTERNAL DAILY 5 1",
          "ADD 1 small LOCAL DAILY 4 50",
          "ADD 5 mid CLOUD MONTHLY 4 100",
          "QUERY RANK 2",
          "QUERY RANK 10",
          "UPDATE 2 SIZE 101",
          "QUERY RANK 3",
          "QUIT"]),
        ("07_func_plan_due", "functional", "Frequency due checks over days.",
         ["ADD 1 daily LOCAL DAILY 5 10",
          "ADD 2 weekly CLOUD WEEKLY 5 10",
          "ADD 3 monthly EXTERNAL MONTHLY 5 10",
          "PLAN 0 100",
          "PLAN 1 100",
          "PLAN 7 100",
          "PLAN 8 100",
          "QUERY ALL",
          "QUERY STATS",
          "QUIT"]),
        ("08_func_plan_capacity", "functional", "Capacity packing skips oversized jobs.",
         ["ADD 1 large LOCAL DAILY 5 90",
          "ADD 2 medium LOCAL DAILY 4 40",
          "ADD 3 tiny CLOUD DAILY 5 10",
          "ADD 4 zero EXTERNAL DAILY 3 0",
          "ADD 5 fit CLOUD DAILY 4 20",
          "PLAN 0 50",
          "PLAN 1 20",
          "PLAN 2 0",
          "QUERY ALL",
          "QUIT"]),
        ("09_func_undo_chain", "functional", "Nested undo restores prior snapshots.",
         ["ADD 1 a LOCAL DAILY 1 10",
          "UPDATE 1 SIZE 20",
          "TOGGLE 1",
          "DELETE 1",
          "UNDO",
          "QUERY ALL",
          "UNDO",
          "QUERY ALL",
          "UNDO",
          "QUERY ALL",
          "UNDO",
          "QUERY ALL",
          "UNDO",
          "QUERY ALL",
          "UNDO",
          "QUIT"]),
        ("10_func_stats", "functional", "Aggregate statistics and integer mean.",
         ["ADD 1 a LOCAL DAILY 1 5",
          "ADD 2 b EXTERNAL WEEKLY 2 9",
          "ADD 3 c CLOUD MONTHLY 3 1",
          "ADD 4 d LOCAL DAILY 4 3",
          "QUERY STATS",
          "TOGGLE 2",
          "DELETE 3",
          "QUERY STATS",
          "ADD 5 e CLOUD DAILY 5 0",
          "QUERY STATS",
          "QUIT"]),
    ]


def edge_cases():
    return [
        ("11_edge_empty", "boundary", "Empty stdin reaches EOF cleanly.", []),
        ("12_edge_thresholds", "boundary", "Exact daily, weekly and monthly boundaries.",
         ["ADD 1 daily LOCAL DAILY 5 10",
          "ADD 2 weekly CLOUD WEEKLY 5 10",
          "ADD 3 monthly EXTERNAL MONTHLY 5 10",
          "ADD 4 old LOCAL DAILY 5 10",
          "PLAN 0 100",
          "PLAN 1 100",
          "PLAN 7 100",
          "PLAN 29 100",
          "PLAN 30 100",
          "PLAN 31 100",
          "QUERY ALL",
          "QUIT"]),
        ("13_edge_zero_neg_extremes", "boundary", "Zero capacity, zero size and extrema.",
         ["ADD 1 zero LOCAL DAILY 1 0",
          "ADD 1000000 max CLOUD MONTHLY 5 1000000",
          "ADD 999999 bad EXTERNAL WEEKLY 3 -1",
          "UPDATE 1 PRIORITY 0",
          "UPDATE 1 PRIORITY 5",
          "PLAN 0 0",
          "QUERY RANK 999999",
          "QUERY STATS",
          "QUIT"]),
        ("14_edge_single_and_ties", "boundary", "Single entity, ties and oversized top-k.",
         ["ADD 4 solo LOCAL DAILY 3 7",
          "QUERY RANK 5",
          "QUERY ALL",
          "PLAN 0 6",
          "QUERY ALL",
          "UNDO",
          "QUERY ALL",
          "QUIT"]),
    ]


def control_cases():
    return [
        ("15_cf_early_exits", "control_flow", "Guards, early exits and QUIT termination.",
         ["BOGUS 1 2",
          "ADD 1 one LOCAL DAILY 1 5",
          "ADD 1 dup CLOUD DAILY 1 5",
          "UPDATE 99 PRIORITY 4",
          "",
          "TOGGLE 1",
          "QUERY ALL",
          "QUIT now",
          "ADD 2 hidden CLOUD DAILY 1 1",
          "QUERY ALL"]),
        ("16_cf_loop_continue_break", "control_flow", "Packing continues past a skipped job.",
         ["ADD 1 j1 LOCAL DAILY 5 90",
          "ADD 2 j2 LOCAL DAILY 4 10",
          "ADD 3 j3 LOCAL DAILY 5 80",
          "ADD 4 j4 LOCAL DAILY 4 5",
          "ADD 5 j5 LOCAL DAILY 5 30",
          "PLAN 0 100",
          "TOGGLE 5",
          "PLAN 1 100",
          "QUERY RANK 4",
          "QUERY STATS",
          "QUIT"]),
    ]


def error_cases():
    return [
        ("17_err_syntax_args", "error_handling", "Syntax errors recover with valid input.",
         ["ADD", "ADD 1 name LOCAL DAILY 1", "ADD abc name LOCAL DAILY 1 2",
          "UPDATE", "UPDATE 1 PRIORITY", "DELETE", "DELETE x",
          "TOGGLE 1 2", "UNDO extra", "QUERY", "QUERY ALL extra",
          "QUERY DEST", "QUERY RANK", "PLAN 1", "PLAN x 10", "NOPE",
          "ADD 2 ok LOCAL DAILY 1 5", "QUERY ALL", "QUIT"]),
        ("18_err_domain_recovery", "error_handling", "Domain errors then valid recovery.",
         ["ADD 1 a TAPE DAILY 1 5",
          "ADD 2 b LOCAL HOURLY 1 5",
          "ADD 3 c CLOUD DAILY 9 5",
          "ADD 4 d CLOUD DAILY 2 -5",
          "ADD 5 e LOCAL DAILY 2 5",
          "UPDATE 5 DEST REMOTE",
          "UPDATE 5 FREQ YEARLY",
          "UPDATE 5 PRIORITY 6",
          "UPDATE 5 SIZE 1000001",
          "QUERY ENABLED 2",
          "PLAN -1 5",
          "PLAN 1 -1",
          "UPDATE 5 PRIORITY 4",
          "PLAN 1 9999999",
          "QUERY STATS",
          "QUIT"]),
        ("19_err_missing_and_recovery", "error_handling", "Missing IDs, duplicate and empty undo.",
         ["UPDATE 8 PRIORITY 2", "DELETE 8", "TOGGLE 8", "UNDO",
          "ADD 8 first LOCAL DAILY 2 8", "ADD 8 second CLOUD DAILY 2 8",
          "UPDATE 8 SIZE 0", "TOGGLE 8", "PLAN 3 100",
          "UNDO", "QUERY ALL", "UNDO", "UNDO", "QUERY ALL",
          "QUIT"]),
    ]


def stress_scale():
    rng = random.Random(2026)
    dests = ["LOCAL", "EXTERNAL", "CLOUD"]
    freqs = ["DAILY", "WEEKLY", "MONTHLY"]
    lines = []
    active = []
    for job_id in range(1, 61):
        lines.append("ADD %d job%02d %s %s %d %d" % (
            job_id, job_id, dests[job_id % 3], freqs[job_id % 3],
            1 + job_id % 5, (job_id * 17) % 300))
        active.append(job_id)
    next_id = 61
    for step in range(560):
        if step % 7 == 0:
            lines.append("ADD %d extra%d %s %s %d %d" % (
                next_id, next_id, dests[next_id % 3], freqs[next_id % 3],
                1 + next_id % 5, next_id % 400))
            active.append(next_id)
            next_id += 1
        elif step % 19 == 0 and active:
            job_id = active[step % len(active)]
            lines.append("DELETE %d" % job_id)
            active.remove(job_id)
        elif step % 11 == 0 and active:
            job_id = active[step % len(active)]
            field = ["PRIORITY", "SIZE", "DEST", "FREQ"][step % 4]
            if field == "PRIORITY":
                value = 1 + step % 5
            elif field == "SIZE":
                value = (step * 13) % 500
            elif field == "DEST":
                value = dests[step % 3]
            else:
                value = freqs[step % 3]
            lines.append("UPDATE %d %s %s" % (job_id, field, value))
        elif step % 13 == 0:
            lines.append("PLAN %d %d" % (step % 40, (step * 37) % 800))
        elif step % 5 == 0:
            mode = ["ALL", "DEST LOCAL", "FREQ WEEKLY",
                    "ENABLED 1", "RANK 5", "STATS"][step % 6]
            lines.append("QUERY " + mode)
        elif step % 17 == 0:
            lines.append("UNDO")
        elif step % 23 == 0 and active:
            lines.append("TOGGLE %d" % active[step % len(active)])
    lines.extend(["QUERY STATS", "QUERY ALL", "QUIT"])
    return lines


def stress_churn():
    rng = random.Random(2026)
    dests = ["LOCAL", "EXTERNAL", "CLOUD"]
    freqs = ["DAILY", "WEEKLY", "MONTHLY"]
    lines = []
    active = []
    for job_id in range(1, 41):
        lines.append("ADD %d churn%02d %s %s %d %d" % (
            job_id, job_id, dests[rng.randrange(3)], freqs[rng.randrange(3)],
            rng.randrange(1, 6), rng.randrange(0, 200)))
        active.append(job_id)
    next_id = 41
    for step in range(540):
        choice = rng.randrange(9)
        if choice == 0:
            lines.append("ADD %d new%d %s %s %d %d" % (
                next_id, next_id, dests[rng.randrange(3)],
                freqs[rng.randrange(3)], rng.randrange(1, 6),
                rng.randrange(0, 300)))
            active.append(next_id)
            next_id += 1
        elif choice == 1 and active:
            job_id = active[rng.randrange(len(active))]
            lines.append("UPDATE %d PRIORITY %d" % (job_id, rng.randrange(1, 6)))
        elif choice == 2 and active:
            job_id = active[rng.randrange(len(active))]
            lines.append("UPDATE %d SIZE %d" % (job_id, rng.randrange(0, 400)))
        elif choice == 3 and active:
            job_id = active.pop(rng.randrange(len(active)))
            lines.append("DELETE %d" % job_id)
        elif choice == 4 and active:
            lines.append("TOGGLE %d" % active[rng.randrange(len(active))])
        elif choice == 5:
            lines.append("PLAN %d %d" % (rng.randrange(0, 60), rng.randrange(0, 900)))
        elif choice == 6:
            lines.append("UNDO")
        elif choice == 7:
            mode = ["ALL", "DEST CLOUD", "FREQ DAILY", "ENABLED 0",
                    "NAME new", "RANK 7", "STATS"][rng.randrange(7)]
            lines.append("QUERY " + mode)
        else:
            lines.append("ADD %d bad%d TAPE HOURLY 7 -1" % (next_id, next_id))
    lines.extend(["QUERY STATS", "QUERY RANK 20", "UNDO", "QUERY ALL", "QUIT"])
    return lines


def build_all():
    entries = base_cases() + edge_cases() + control_cases() + error_cases()
    entries.append(("20_stress_scale", "stress",
                    "Deterministic 500+ command scale workload.", stress_scale()))
    entries.append(("21_stress_adversarial_churn", "stress",
                    "Interleaved churn with undo, errors and queries.", stress_churn()))
    manifest = {"schema_version": "2.0", "task_id": "p157_backup_scheduler",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case_id, tag, description, lines in entries:
        content = text(lines)
        (CASES / (case_id + ".in")).write_text(content, encoding="utf-8")
        manifest["cases"].append({
            "id": case_id, "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": description,
        })
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    return len(entries)


if __name__ == "__main__":
    total = build_all()
    print("generated %d cases" % total)
