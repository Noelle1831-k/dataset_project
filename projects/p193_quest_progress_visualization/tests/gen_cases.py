import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
ENTRIES = []


def put(case_id, tag, description, lines):
    if isinstance(lines, str):
        text = lines
    else:
        text = "\n".join(lines) + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


put("01_smoke_basic", "smoke", "Basic quest creation, action and single view.", [
    "INIT", "ADD 101 100 500 5", "ACT 101 40", "VIEW id 101",
    "VIEW stats", "VIEW rank 3", "QUIT"])
put("02_smoke_workflow", "smoke", "End-to-end active and completed workflow.", [
    "INIT", "ADD 1 20 100 3", "ADD 2 10 200 9", "ACT 1 10",
    "UPDATE 2 15 200 9", "ACT 2 15", "VIEW all", "UNDO",
    "VIEW active", "VIEW done", "VIEW stats", "QUIT"])
put("03_func_add_lookup", "functional", "Add, duplicate detection and successful lookup.", [
    "INIT", "ADD 11 50 300 4", "ADD 12 1 1 1", "ADD 13 1000 10000 100",
    "VIEW all", "ADD 11 20 100 2", "ADD 14 0 50 5", "VIEW id 13",
    "VIEW stats", "QUIT"])
put("04_func_update", "functional", "Metadata updates, clamp behavior and undo.", [
    "INIT", "ADD 7 100 700 7", "ACT 7 35", "UPDATE 7 60 800 8",
    "VIEW id 7", "UPDATE 7 20 900 9", "VIEW id 7",
    "UPDATE 99 50 10 5", "UPDATE 7 1001 10 5", "UNDO", "VIEW id 7", "QUIT"])
put("05_func_act_complete", "functional", "Progress accumulation, completion and rollback.", [
    "INIT", "ADD 1 12 40 2", "ACT 1 5", "ACT 1 9", "ACT 1 1",
    "VIEW id 1", "UNDO", "VIEW id 1", "ACT 1 0", "ACT 9 5", "QUIT"])
put("06_func_remove", "functional", "Removal of active and done quests with undo.", [
    "INIT", "ADD 1 10 100 1", "ADD 2 20 200 2", "ACT 1 10",
    "REMOVE 1", "VIEW all", "REMOVE 2", "VIEW all", "REMOVE 2",
    "UNDO", "VIEW all", "UNDO", "VIEW done", "QUIT"])
put("07_func_undo", "functional", "Deep undo chain and exhaustion.", [
    "INIT", "ADD 1 10 100 1", "ACT 1 3", "UPDATE 1 20 100 2",
    "UNDO", "UNDO", "UNDO", "UNDO", "VIEW all", "ADD 2 5 25 2",
    "REMOVE 2", "UNDO", "VIEW active", "QUIT"])
put("08_func_views", "functional", "All, active and done filters plus missing lookup.", [
    "INIT", "ADD 5 100 500 5", "ADD 1 10 10 1", "ADD 3 20 30 3",
    "ACT 5 50", "ACT 1 10", "VIEW all", "VIEW active", "VIEW done",
    "VIEW id 3", "VIEW id 999", "QUIT"])
put("09_func_rank", "functional", "Ranking with percentage, priority and id tie-breaks.", [
    "INIT", "ADD 1 4 10 2", "ACT 1 1", "ADD 2 8 20 2", "ACT 2 2",
    "ADD 3 8 30 5", "ACT 3 2", "ADD 4 2 5 1", "ACT 4 2",
    "ADD 5 3 7 4", "ACT 5 1", "VIEW rank 3", "VIEW rank 99",
    "VIEW rank 0", "QUIT"])
put("10_func_stats", "functional", "Integer aggregate statistics and reward buckets.", [
    "INIT", "VIEW stats", "ADD 1 10 100 1", "ACT 1 10",
    "ADD 2 20 200 2", "ACT 2 1", "ADD 3 30 300 3", "ACT 3 7",
    "VIEW stats", "UPDATE 2 10 200 2", "UNDO", "VIEW stats", "QUIT"])
put("21_func_percent_floor", "functional", "Floor percentages across many target sizes.", [
    "INIT", "ADD 1 3 10 1", "ACT 1 1", "ADD 2 7 20 2", "ACT 2 2",
    "ADD 3 9 30 3", "ACT 3 4", "ADD 4 11 40 4", "ACT 4 5",
    "ADD 5 13 50 5", "ACT 5 12", "VIEW all", "VIEW rank 10",
    "VIEW stats", "QUIT"])
put("22_func_undo_chain", "functional", "Mixed add, update, act, remove and repeated undo.", [
    "INIT", "ADD 1 9 90 1", "ADD 2 8 80 2", "ACT 1 2", "UPDATE 2 12 80 8",
    "ACT 2 4", "REMOVE 1", "ADD 3 6 60 6", "VIEW all", "UNDO",
    "VIEW all", "UNDO", "UNDO", "VIEW all", "UNDO", "UNDO",
    "VIEW all", "QUIT"])
put("11_edge_empty", "boundary", "Whitespace-only input exits cleanly with no output.", "  \n\t\n \n")
put("12_edge_thresholds", "boundary", "Exact target thresholds and strict completion checks.", [
    "INIT", "ADD 1 10 100 1", "ACT 1 9", "VIEW id 1", "ACT 1 1",
    "ACT 1 1", "ADD 2 1 5 2", "VIEW id 2", "ACT 2 1",
    "UPDATE 2 1 5 2", "UPDATE 2 2 5 2", "VIEW id 2", "ACT 2 1",
    "VIEW stats", "QUIT"])
put("13_edge_zero_neg_extremes", "boundary", "Zero, negative and maximum domain values.", [
    "INIT", "ADD 0 10 10 1", "ADD -1 10 10 1", "ADD 1 1000 10000 100",
    "ACT 1 1000", "VIEW id 1", "ADD 2 1 0 1", "ACT 2 0",
    "ACT 2 1001", "ADD 3 1001 0 1", "ADD 4 1 -1 1",
    "ADD 5 1 10001 1", "ADD 6 1 0 0", "ADD 7 1 0 101",
    "UPDATE -99 50 10 5", "VIEW id -1", "QUIT"])
put("14_edge_single_and_ties", "boundary", "Single quest, single rank and tied ordering.", [
    "INIT", "ADD 42 10 500 7", "ACT 42 5", "VIEW all", "VIEW rank 1",
    "VIEW rank 5", "VIEW id 42", "UPDATE 42 5 600 7", "VIEW id 42",
    "VIEW stats", "UNDO", "VIEW id 42", "QUIT"])
put("15_cf_early_exits", "control_flow", "Guard clauses reject invalid state changes early.", [
    "INIT", "ADD 1 10 10 1", "ADD 1 10 10 1", "ACT 99 1",
    "ACT 1 0", "UPDATE 1 1001 10 5", "VIEW rank 0", "VIEW bogus",
    "STOP", "VIEW stats", "QUIT", "ADD 2 10 10 1", "QUIT"])
put("16_cf_loop_continue_break", "control_flow", "Blank lines, spacing, lowercase and loop-heavy views.", [
    "  init  ", " add 1 10 50 2", "\tact 1 4", "VIEW id 1",
    "VIEW rank 5", "add 2 3 9 9", "ACT 2 1", "ACT 2 2",
    "VIEW all", "VIEW done", "VIEW active", "VIEW stats", "QUIT"])
put("17_err_syntax_args", "error_handling", "Bad arity, tokens and unsupported view syntax.", [
    "INIT", "ADD", "ADD 1 2 3", "ADD 1 x 3 4", "ADD 1 2 3 4 5",
    "UPDATE 1 2", "ACT 1", "ACT 1 x", "REMOVE", "UNDO now",
    "VIEW", "VIEW id", "VIEW id x", "VIEW rank", "VIEW stats extra",
    "QUIT", "VIEW stats", "QUIT"])
put("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.", [
    "INIT", "ADD 1 0 0 0", "ADD -5 10 10 1", "VIEW", "ACT 55 2",
    "UNDO", "ADD 2 5 50 2", "ACT 2 2", "UPDATE 2 0 50 2",
    "VIEW id 2", "VIEW stats", "REMOVE 2", "VIEW all", "UNDO",
    "VIEW id 2", "QUIT"])
rng = random.Random(2026)
lines = ["INIT"]
for i in range(1, 101):
    lines.append("ADD %d %d %d %d" % (i, rng.randint(5, 120), rng.randint(10, 900), rng.randint(1, 20)))
for _ in range(520):
    qid = rng.randint(1, 110)
    op = rng.randint(0, 7)
    if op == 0:
        lines.append("ACT %d %d" % (qid, rng.randint(1, 40)))
    elif op == 1:
        lines.append("UPDATE %d %d %d %d" % (qid, rng.randint(4, 150), rng.randint(0, 1000), rng.randint(1, 20)))
    elif op == 2:
        lines.append("VIEW id %d" % qid)
    elif op == 3:
        lines.append("VIEW rank %d" % rng.randint(1, 12))
    elif op == 4:
        lines.append("VIEW active")
    elif op == 5:
        lines.append("VIEW stats")
    elif op == 6:
        lines.append("UNDO")
    else:
        lines.append("VIEW done")
lines.append("QUIT")
put("19_stress_scale", "stress", "Deterministic 622-command mixed workload.", lines)
lines = ["INIT"]
for _ in range(700):
    qid = rng.randint(1, 60)
    op = rng.randint(0, 9)
    if op == 0:
        lines.append("ADD %d %d %d %d" % (qid, rng.randint(1, 80), rng.randint(0, 500), rng.randint(1, 10)))
    elif op == 1:
        lines.append("UPDATE %d %d %d %d" % (qid, rng.randint(1, 100), rng.randint(0, 600), rng.randint(1, 10)))
    elif op == 2:
        lines.append("ACT %d %d" % (qid, rng.randint(1, 25)))
    elif op == 3:
        lines.append("REMOVE %d" % qid)
    elif op == 4:
        lines.append("UNDO")
    elif op == 5:
        lines.append("VIEW all")
    elif op == 6:
        lines.append("VIEW rank 7")
    elif op == 7:
        lines.append("VIEW stats")
    elif op == 8:
        lines.append("VIEW active")
    else:
        lines.append("ACT %d %d" % (rng.randint(1, 80), rng.randint(1, 15)))
lines.append("QUIT")
put("20_stress_adversarial_churn", "stress", "Interleaved add/update/delete/undo/query churn.", lines)

manifest = {
    "schema_version": "2.0",
    "task_id": "p193_quest_progress_visualization",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(ENTRIES), "cases")
