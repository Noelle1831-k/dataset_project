"""Deterministic FlexiSchedule case generator (fixed random.Random(7777))."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
MANIFEST = []
RNG = random.Random(7777)

CATS = ["WORK", "LEARN", "HEALTH", "PERSONAL"]


def add(cid, tag, lines, description):
    """Write one input file and register its manifest entry."""
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    (CASES / (cid + ".in")).write_text(text, encoding="utf-8")
    MANIFEST.append({
        "id": cid, "tag": tag, "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid, "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


add("01_smoke_basic", "smoke", [
    "REGISTER id=100 title=Focus priority=4 duration=60 window=480-720 category=WORK",
    "FILTER category=WORK",
    "REPORT",
    "EXIT",
], "Register one task, inspect it and print the report.")

add("02_smoke_workflow", "smoke", [
    "REGISTER id=41 title=Plan priority=3 duration=30 window=540-700 category=WORK",
    "REGISTER id=42 title=Walk priority=2 duration=45 window=600-780 category=HEALTH",
    "UPDATE id=42 priority=4",
    "LEADERBOARD metric=priority k=2",
    "REMOVE id=41",
    "REPORT",
    "QUIT",
], "Small create/update/remove/rank workflow with QUIT.")

add("03_func_register_variants", "functional", [
    "REGISTER id=201 title=Study priority=5 duration=90 window=0-180 category=LEARN",
    "REGISTER id=202 title=Stretch priority=1 duration=15 window=180-240 category=HEALTH status=DONE",
    "REGISTER id=203 title=Inbox priority=3 duration=25 window=900-1200 category=WORK",
    "REGISTER id=204 title=Family priority=2 duration=60 window=1080-1380 category=PERSONAL",
    "FILTER status=DONE",
    "FILTER category=LEARN",
    "REPORT",
    "EXIT",
], "Register all categories and both statuses.")

add("04_func_update_fields", "functional", [
    "REGISTER id=301 title=Draft priority=2 duration=30 window=480-560 category=WORK",
    "REGISTER id=302 title=Review priority=4 duration=20 window=500-540 category=WORK",
    "UPDATE id=301 priority=5 duration=40 window=480-600",
    "UPDATE id=301 title=Final category=LEARN",
    "UPDATE id=302 status=DONE",
    "FILTER status=ACTIVE",
    "FILTER status=DONE",
    "REPORT",
    "EXIT",
], "Exercise metadata, duration/window reallocation and completion.")

add("05_func_remove", "functional", [
    "REGISTER id=401 title=Alpha priority=1 duration=20 window=600-660 category=WORK",
    "REGISTER id=402 title=Beta priority=3 duration=20 window=600-660 category=WORK",
    "REMOVE id=401",
    "FILTER",
    "REGISTER id=401 title=Gamma priority=2 duration=10 window=600-660 category=LEARN",
    "FILTER",
    "EXIT",
], "Removal frees a timeline interval for a re-registered id.")

add("06_func_rollback_chain", "functional", [
    "REGISTER id=501 title=A priority=1 duration=20 window=540-620 category=WORK",
    "REGISTER id=502 title=B priority=2 duration=20 window=540-620 category=LEARN",
    "REGISTER id=503 title=C priority=3 duration=20 window=540-620 category=HEALTH",
    "UPDATE id=502 priority=5",
    "REMOVE id=501",
    "ROLLBACK steps=2",
    "FILTER",
    "ROLLBACK steps=1",
    "FILTER",
    "REPORT",
    "EXIT",
], "Two-stage snapshot rollback across update and remove.")

add("07_func_filter", "functional", [
    "REGISTER id=601 title=Deep priority=4 duration=50 window=420-540 category=WORK",
    "REGISTER id=602 title=Read priority=3 duration=30 window=600-720 category=LEARN",
    "REGISTER id=603 title=Gym priority=5 duration=40 window=960-1120 category=HEALTH",
    "REGISTER id=604 title=Admin priority=2 duration=20 window=1250-1400 category=WORK status=DONE",
    "FILTER priority_min=3 priority_max=4",
    "FILTER window=560-760",
    "FILTER min_slack=30",
    "FILTER category=WORK status=ACTIVE",
    "FILTER priority=2 priority_min=4",
    "EXIT",
], "Exact, range, overlap, slack and combined predicates.")

add("08_func_leaderboard", "functional", [
    "REGISTER id=701 title=First priority=3 duration=30 window=540-900 category=WORK",
    "REGISTER id=702 title=Second priority=3 duration=30 window=540-900 category=LEARN",
    "REGISTER id=703 title=Third priority=5 duration=20 window=540-900 category=HEALTH",
    "REGISTER id=704 title=Fourth priority=5 duration=20 window=540-900 category=WORK status=DONE",
    "LEADERBOARD metric=priority k=3",
    "LEADERBOARD metric=duration k=2 status=ACTIVE",
    "LEADERBOARD metric=start k=4",
    "LEADERBOARD metric=slack k=2 category=WORK",
    "EXIT",
], "All ranking metrics with explicit multi-key ties.")

add("09_func_scheduling", "functional", [
    "REGISTER id=801 title=Anchor priority=2 duration=40 window=480-600 category=WORK",
    "REGISTER id=802 title=Short priority=4 duration=40 window=500-560 category=WORK",
    "REGISTER id=803 title=Long priority=3 duration=40 window=490-620 category=WORK",
    "REGISTER id=804 title=End priority=1 duration=60 window=0-1440 category=LEARN",
    "REGISTER id=805 title=Impossible priority=5 duration=30 window=500-520 category=HEALTH",
    "UPDATE id=803 duration=100 window=490-700",
    "FILTER",
    "REPORT",
    "EXIT",
], "Earliest-fit holes, impossible windows and failed reallocation.")

add("10_func_cross_state", "functional", [
    "REGISTER id=901 title=One priority=2 duration=30 window=600-720 category=WORK",
    "REGISTER id=902 title=Two priority=4 duration=30 window=600-720 category=WORK",
    "UPDATE id=901 status=DONE",
    "REGISTER id=903 title=Three priority=5 duration=30 window=600-720 category=LEARN",
    "REMOVE id=903",
    "ROLLBACK steps=2",
    "FILTER",
    "REPORT",
    "EXIT",
], "Completion frees capacity, then remove/rollback restore cross-command state.")

add("11_edge_empty", "boundary", [
    "",
    "   ",
    "FILTER",
    "LEADERBOARD metric=priority k=2",
    "REPORT",
    "ROLLBACK steps=1",
    "QUIT",
], "Empty-state queries and rollback with no history.")

add("12_edge_thresholds", "boundary", [
    "REGISTER id=1001 title=Tiny priority=1 duration=5 window=0-5 category=WORK",
    "REGISTER id=1002 title=Large priority=5 duration=480 window=480-960 category=LEARN",
    "REGISTER id=1003 title=Tight priority=2 duration=20 window=700-720 category=HEALTH",
    "FILTER min_slack=0",
    "FILTER min_slack=1",
    "FILTER priority_min=5 priority_max=5",
    "FILTER priority_min=4 priority_max=3",
    "LEADERBOARD metric=priority k=1",
    "LEADERBOARD metric=priority k=10",
    "UPDATE id=1003 duration=20 window=700-720",
    "UPDATE id=1003 duration=25 window=700-720",
    "EXIT",
], "Exact limits, zero slack, priority sweeps and full-window duration.")

add("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER id=0 title=Zero priority=1 duration=5 window=0-5 category=WORK",
    "REGISTER id=1000000 title=Huge priority=1 duration=5 window=0-5 category=WORK",
    "REGISTER id=1101 title=Neg priority=-1 duration=5 window=0-5 category=WORK",
    "REGISTER id=1102 title=Bad priority=1 duration=0 window=0-5 category=WORK",
    "REGISTER id=1103 title=Odd priority=1 duration=3 window=0-5 category=WORK",
    "REGISTER id=1104 title=Open priority=1 duration=5 window=1440-1440 category=WORK",
    "REGISTER id=1105 title=Back priority=1 duration=5 window=-1-5 category=WORK",
    "REGISTER id=1106 title=Real priority=1 duration=5 window=0-5 category=WORK",
    "UPDATE id=1106 duration=481",
    "FILTER",
    "REPORT",
    "EXIT",
], "Out-of-range ids, signed numbers and extreme bounds followed by recovery.")

add("14_edge_single_and_ties", "boundary", [
    "REGISTER id=1201 title=SameA priority=3 duration=25 window=500-700 category=WORK",
    "REGISTER id=1202 title=SameB priority=3 duration=25 window=500-700 category=WORK",
    "REGISTER id=1203 title=SameC priority=3 duration=25 window=500-700 category=WORK",
    "REGISTER id=1204 title=SameD priority=3 duration=25 window=500-700 category=HEALTH status=DONE",
    "FILTER",
    "LEADERBOARD metric=priority k=10",
    "LEADERBOARD metric=duration k=1",
    "REPORT",
    "EXIT",
], "Single-category ties resolved by id and descending duration rules.")

add("15_cf_early_exits", "control_flow", [
    "",
    "REGISTER id=1301 title=Stop priority=2 duration=10 window=300-400 category=WORK",
    "REPORT",
    "EXIT",
    "REGISTER id=1302 title=Ignored priority=5 duration=10 window=300-400 category=WORK",
    "THIS COMMAND MUST NOT RUN",
], "EXIT short-circuits the loop and ignores trailing input.")

add("16_cf_loop_continue_break", "control_flow", [
    "",
    "BOGUS",
    "REGISTER id=1401 title=Loop priority=2 duration=15 window=600-700 category=WORK",
    "",
    "UPDATE id=1401 priority=1",
    "BAD extra=x",
    "FILTER min_slack=0",
    "FILTER min_slack=1000",
    "REMOVE id=1401",
    "ROLLBACK steps=3",
    "FILTER",
    "REPORT",
    "EXIT",
    "",
], "Blank/error continuations, guard-clause recovery and a no-op rollback guard.")

add("17_err_syntax_args", "error_handling", [
    "NOPE id=1",
    "REGISTER",
    "REGISTER id=1501 title=Bad priority=2 duration=15 window=600-700 category=WORK extra=1",
    "REGISTER id=1501 title=Bad priority=2 duration=15 window=600-700 category=WORK id=1502",
    "UPDATE id=1501",
    "UPDATE id=1501 title=Good title=Other",
    "REMOVE id=",
    "ROLLBACK steps=0",
    "FILTER bogus=1",
    "FILTER window=600-600",
    "LEADERBOARD",
    "LEADERBOARD metric=nope",
    "REPORT extra=1",
    "REGISTER id=1503 title=Recover priority=2 duration=15 window=600-700 category=WORK",
    "FILTER",
    "EXIT",
], "Malformed token shapes, duplicates, missing/extra args and recovery.")

add("18_err_domain_recovery", "error_handling", [
    "REGISTER id=1601 title=Base priority=2 duration=30 window=600-700 category=WORK",
    "REGISTER id=1601 title=Dup priority=3 duration=10 window=600-700 category=WORK",
    "REMOVE id=1699",
    "UPDATE id=1699 priority=5",
    "REGISTER id=1602 title=NoRoom priority=4 duration=80 window=600-610 category=LEARN",
    "REGISTER id=1603 title=BadCat priority=1 duration=10 window=600-700 category=SPORT",
    "REGISTER id=1604 title=BadState priority=1 duration=10 window=600-700 category=WORK status=PAUSED",
    "ROLLBACK steps=9",
    "UPDATE id=1601 duration=200",
    "ROLLBACK steps=1",
    "FILTER",
    "UPDATE id=1601 status=DONE",
    "REMOVE id=1601",
    "ROLLBACK steps=3",
    "FILTER",
    "EXIT",
], "Duplicate/full/not-found/range/domain-enum errors then successful recovery.")

lines = []
for i in range(220):
    task_id = 3000 + i
    duration = RNG.choice([10, 15, 20, 25, 30, 40, 45, 60])
    start = RNG.randrange(0, 1320, 10)
    end = min(1440, start + duration + RNG.choice([10, 20, 30, 60, 120]))
    status = "ACTIVE" if i < 40 else "DONE"
    lines.append("REGISTER id=%d title=Task%d priority=%d duration=%d window=%d-%d category=%s status=%s" % (
        task_id, i, RNG.randint(1, 5), duration, start, end, CATS[i % 4], status))
for _ in range(100):
    task_id = 3000 + RNG.randrange(0, 220)
    key = RNG.choice(["priority", "title", "duration", "status"])
    if key == "priority":
        arg = "priority=%d" % RNG.randint(1, 5)
    elif key == "title":
        arg = "title=T%d" % RNG.randint(0, 999)
    elif key == "duration":
        arg = "duration=%d" % RNG.choice([10, 15, 20, 30, 40])
    else:
        arg = "status=%s" % RNG.choice(["ACTIVE", "DONE"])
    lines.append("UPDATE id=%d %s" % (task_id, arg))
for _ in range(60):
    lines.append("FILTER %s" % RNG.choice([
        "status=ACTIVE", "category=WORK", "priority_min=3", "min_slack=20",
        "window=300-1000", "priority_max=2"]))
for _ in range(60):
    lines.append("LEADERBOARD metric=%s k=%d" % (
        RNG.choice(["priority", "duration", "start", "slack"]), RNG.randint(1, 10)))
for i in range(60):
    lines.append("REMOVE id=%d" % (3000 + i * 3))
for _ in range(25):
    lines.append("ROLLBACK steps=%d" % RNG.randint(1, 4))
for _ in range(15):
    lines.append("REPORT")
lines.append("EXIT")
add("19_stress_scale", "stress", lines, "Hundreds of deterministic mixed mutations and queries (600+ commands).")

lines = []
for cycle in range(30):
    base = 4000 + cycle * 3
    lines.append("REGISTER id=%d title=C%dA priority=%d duration=%d window=600-900 category=WORK" % (
        base, cycle, RNG.randint(1, 5), RNG.choice([10, 20, 30])))
    lines.append("REGISTER id=%d title=C%dB priority=%d duration=%d window=620-960 category=LEARN" % (
        base + 1, cycle, RNG.randint(1, 5), RNG.choice([10, 20, 30])))
    lines.append("REGISTER id=%d title=C%dC priority=2 duration=10 window=640-1000 category=HEALTH status=DONE" % (
        base + 2, cycle))
    lines.append("UPDATE id=%d status=DONE" % base)
    lines.append("UPDATE id=%d priority=4 duration=25 window=620-960" % (base + 1))
    lines.append("FILTER window=600-800 priority_min=2")
    lines.append("LEADERBOARD metric=start k=3")
    lines.append("REMOVE id=%d" % (base + 2))
    lines.append("ROLLBACK steps=%d" % RNG.randint(1, 3))
    lines.append("REPORT")
lines.append("EXIT")
add("20_stress_adversarial_churn", "stress", lines, "Interleaved create/update/remove/rollback/query cycles across 30 rounds.")

(ROOT / "manifest.json").write_text(json.dumps({
    "schema_version": "2.0", "task_id": "p254_flexischedule",
    "default_timeout_ms": 2000, "float_tol": None, "cases": MANIFEST,
}, indent=2) + "\n", encoding="utf-8")
print("generated", len(MANIFEST), "cases")
