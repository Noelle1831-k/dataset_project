#!/usr/bin/env python3
"""Deterministic case generator for Kingdom Conquest (seed 7777)."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
rng = random.Random(7777)
CASES = []

os.makedirs(CASES_DIR, exist_ok=True)


def emit(cid, tag, desc, lines):
    """Write one .in transcript and register its manifest entry."""
    path = os.path.join(CASES_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


emit("01_smoke_basic", "smoke", "init, report and a short leaderboard scan", [
    "INIT",
    "REPORT",
    "FILTER top=3 sort=income",
    "EXIT",
])

emit("02_smoke_workflow", "smoke", "economy then first conquest and report", [
    "INIT",
    "DEVELOP kind=farm n=2",
    "DEVELOP kind=infantry n=12",
    "STEP n=3",
    "MARCH target=1 inf=12",
    "REPORT",
    "EXIT",
])

emit("03_func_economy", "functional", "production buildings, ticks and ledger output", [
    "INIT",
    "DEVELOP kind=farm n=3",
    "DEVELOP kind=market n=2",
    "DEVELOP kind=lumber n=1",
    "STEP n=4",
    "REPORT",
    "FILTER owned=no min_def=100 sort=def top=4",
    "DEVELOP kind=farm n=1",
    "STEP n=1",
    "REPORT",
])

emit("04_func_training", "functional", "barracks capacity plus mixed unit training", [
    "INIT gold=2000 food=2000 wood=2000",
    "DEVELOP kind=barracks n=3",
    "DEVELOP kind=infantry n=25",
    "DEVELOP kind=archer n=12",
    "DEVELOP kind=cavalry n=5",
    "REPORT",
    "DEVELOP kind=infantry n=500",
    "DEVELOP kind=archer n=0",
    "REPORT",
])

emit("05_func_march_win", "functional", "cavalry conquest followed by an infantry defeat", [
    "INIT gold=3000 food=3000 wood=3000",
    "DEVELOP kind=cavalry n=30",
    "MARCH target=1 cav=30",
    "REPORT",
    "FILTER owned=yes sort=income",
    "DEVELOP kind=infantry n=20",
    "MARCH target=2 inf=20",
    "REPORT",
])

emit("06_func_march_loss", "functional", "routed march then rebuilt army wins", [
    "INIT gold=4000 food=4000 wood=4000",
    "DEVELOP kind=infantry n=30",
    "MARCH target=3 inf=30",
    "REPORT",
    "DEVELOP kind=cavalry n=40",
    "MARCH target=3 cav=40",
    "FILTER owned=yes top=1",
    "REPORT",
])

emit("07_func_sustain", "functional", "long step loop with food deficit and regrowth", [
    "INIT gold=0 food=0 wood=0 pop=400 land=6",
    "STEP n=5",
    "REPORT",
    "DEVELOP kind=farm n=4",
    "STEP n=8",
    "REPORT",
    "STEP n=12",
    "REPORT",
])

emit("08_func_filter_sort", "functional", "every sort key with ownership predicates", [
    "INIT gold=3000 food=3000 wood=3000",
    "DEVELOP kind=cavalry n=20",
    "MARCH target=1 cav=20",
    "MARCH target=2 cav=20",
    "FILTER sort=id",
    "FILTER sort=def top=5",
    "FILTER sort=income top=2",
    "FILTER sort=loot min_def=200",
    "FILTER owned=yes",
    "FILTER owned=no sort=loot top=3",
    "FILTER owned=yes min_def=110 top=2",
])

emit("09_func_undo_chain", "functional", "triple rollback restores economy and army", [
    "INIT gold=2500 food=2500 wood=2500",
    "DEVELOP kind=farm n=3",
    "STEP n=3",
    "DEVELOP kind=cavalry n=12",
    "MARCH target=1 cav=12",
    "REPORT",
    "UNDO",
    "UNDO",
    "UNDO",
    "REPORT",
    "FILTER owned=yes",
])

emit("10_func_campaign", "functional", "escalating campaign across three provinces", [
    "INIT gold=6000 food=6000 wood=6000",
    "DEVELOP kind=barracks n=4",
    "DEVELOP kind=cavalry n=25",
    "MARCH target=1 cav=25",
    "DEVELOP kind=infantry n=30",
    "MARCH target=2 inf=30",
    "DEVELOP kind=cavalry n=40",
    "MARCH target=3 cav=40",
    "REPORT",
    "FILTER owned=yes sort=def top=3",
    "STEP n=6",
    "REPORT",
])

emit("11_edge_empty", "boundary", "blank lines, pre-init guards and zero bootstrap", [
    "",
    "   ",
    "REPORT",
    "FILTER owned=yes",
    "",
    "INIT gold=0 food=0 wood=0 pop=0 land=1",
    "FILTER owned=yes",
    "UNDO",
    "REPORT",
    "EXIT",
])

emit("12_edge_thresholds", "boundary", "exact power ties, one-below losses and step bound", [
    "INIT gold=1000000 food=1000000 wood=1000000 pop=1000 land=10",
    "DEVELOP kind=cavalry n=5",
    "MARCH target=1 cav=5",
    "DEVELOP kind=infantry n=23",
    "MARCH target=2 inf=23",
    "DEVELOP kind=infantry n=24",
    "MARCH target=2 inf=24",
    "FILTER min_def=110 top=3",
    "FILTER owned=yes min_def=110 top=2",
    "STEP n=50",
    "REPORT",
])

emit("13_edge_zero_neg_extremes", "boundary", "zero resources, negatives and huge tokens", [
    "INIT gold=0 food=0 wood=0 pop=0 land=1",
    "STEP n=5",
    "REPORT",
    "DEVELOP kind=farm n=1",
    "MARCH target=8 inf=-1",
    "MARCH target=8 inf=0 arc=0 cav=0",
    "STEP n=0",
    "STEP n=999999999999",
    "FILTER min_def=-1",
    "INIT",
    "UNDO",
    "REPORT",
])

emit("14_edge_single_ties", "boundary", "single owned province metrics and tie ordering", [
    "INIT gold=2000 food=2000 wood=2000",
    "DEVELOP kind=cavalry n=30",
    "MARCH target=1 cav=30",
    "FILTER owned=yes sort=income top=1",
    "REPORT",
    "FILTER sort=id top=0",
    "FILTER sort=def top=1",
    "FILTER sort=loot min_def=200 top=2",
    "STEP n=50",
    "REPORT",
])

emit("15_cf_early_exits", "control_flow", "lowercase commands and mid-stream exit guards", [
    "",
    "INIT gold=10 food=10 wood=10 pop=1 land=1",
    "report",
    "filter top=1",
    "EXIT now=1",
    "STATUS",
    "EXIT",
    "INIT",
    "STEP n=1",
])

emit("16_cf_loop_continue", "control_flow", "repeated loops with guards and quit token", [
    "INIT gold=5000 food=5000 wood=5000 pop=200 land=10",
    "STEP n=10",
    "DEVELOP kind=farm n=5",
    "STEP n=10",
    "FILTER owned=no sort=def top=3",
    "MARCH target=1",
    "FILTER owned=yes",
    "DEVELOP kind=infantry n=10",
    "STEP n=1",
    "UNDO",
    "REPORT",
    "FILTER sort=loot top=2",
    "QUIT",
    "REPORT",
])

emit("17_err_syntax_args", "error_handling", "syntax, duplicates, range and recovery report", [
    "INIT",
    "DEVELOP kind=farm n=2",
    "DEVELOP kind=farm n=abc",
    "DEVELOP kind=farm n=1 n=2",
    "DEVELOP n=3",
    "DEVELOP kind=castle",
    "DEVELOP kind=farm n=-5",
    "MARCH target=99",
    "MARCH target=1 inf=0",
    "MARCH target=2 inf=999",
    "FILTER sort=bogus",
    "FILTER min_def=-1",
    "STEP n=51",
    "REPORT extra=1",
    "UNDO x=1",
    "REPORT",
])

emit("18_err_domain_recovery", "error_handling", "domain failures followed by valid play and undo", [
    "INIT gold=3000 food=3000 wood=3000 pop=100 land=10",
    "MARCH target=1 inf=5",
    "DEVELOP kind=infantry n=500",
    "DEVELOP kind=farm n=100",
    "MARCH target=1",
    "MARCH target=0 inf=1",
    "MARCH target=9 inf=1",
    "STEP n=0",
    "DEVELOP kind=farm n=2",
    "STEP n=2",
    "DEVELOP kind=market n=2",
    "DEVELOP kind=infantry n=60",
    "MARCH target=1 inf=60",
    "MARCH target=1 inf=50",
    "FILTER owned=yes",
    "REPORT",
    "UNDO",
    "REPORT",
])


def stress_scale():
    lines = ["INIT gold=900000 food=900000 wood=900000 pop=500 land=10"]
    for i in range(300):
        kind = ("farm", "market", "lumber", "barracks")[i % 4]
        lines.append("DEVELOP kind=%s n=%d" % (kind, rng.randint(1, 6)))
    for _ in range(120):
        lines.append("STEP n=%d" % rng.randint(1, 4))
    for i in range(80):
        lines.append("FILTER sort=%s top=%d" % (("def", "income", "loot", "id")[i % 4], rng.randint(1, 5)))
    for tid in range(1, 9):
        lines.append("DEVELOP kind=cavalry n=60")
        lines.append("MARCH target=%d cav=60" % tid)
    for i in range(60):
        if i % 5 == 0:
            lines.append("REPORT")
        else:
            lines.append("UNDO")
    lines.extend(["STEP n=99", "FILTER sort=nope", "MARCH target=99 inf=1", "REPORT", "EXIT"])
    return lines


def stress_churn():
    lines = ["INIT gold=500000 food=500000 wood=500000 pop=500 land=12"]
    for cycle in range(80):
        lines.append("DEVELOP kind=farm n=2")
        lines.append("DEVELOP kind=lumber n=1")
        lines.append("STEP n=%d" % (1 + cycle % 3))
        lines.append("DEVELOP kind=cavalry n=5")
        lines.append("MARCH target=%d cav=5" % (1 + cycle % 8))
        lines.append("UNDO")
        lines.append("UNDO")
        lines.append("FILTER sort=%s top=2" % (("def", "income", "loot", "id")[cycle % 4]))
        if cycle % 9 == 0:
            lines.append("REPORT")
        if cycle % 17 == 0:
            lines.append("MARCH target=99 inf=1")
        if cycle % 23 == 0:
            lines.append("DEVELOP kind=castle n=1")
    lines.extend(["REPORT", "QUIT"])
    return lines


SCALE_LINES = stress_scale()
CHURN_LINES = stress_churn()
assert 500 <= len(SCALE_LINES) <= 800
assert 500 <= len(CHURN_LINES) <= 800

emit("19_stress_scale", "stress", "about 590 mixed economy, tick, scan and conquest commands", SCALE_LINES)
emit("20_stress_adversarial_churn", "stress", "about 660 interleaved create, rollback and query cycles", CHURN_LINES)
assert 20 <= len(CASES) <= 24

manifest = {
    "schema_version": "2.0",
    "task_id": "p050_kingdom_conquest",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}

with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated %d cases" % len(CASES))
