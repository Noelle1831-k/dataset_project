"""Generate the deterministic semantic-preservation suite."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
CASES.mkdir(parents=True, exist_ok=True)


def make(case_id, tag, description, lines):
    body = "\n".join(lines)
    if body:
        body += "\n"
    (CASES / (case_id + ".in")).write_text(body, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


cases = []
cases.append(make("01_smoke_basic", "smoke", "Add, rate, rank, and stats for one quest.", [
    "ADD q1 80 70 100",
    "RATE q1",
    "TOP 3",
    "STATS",
    "QUIT",
]))
cases.append(make("02_smoke_workflow", "smoke", "Add-update-delete undo workflow.", [
    "ADD alpha 60 40 250",
    "UPDATE alpha 90 80 80",
    "RATE alpha",
    "DEL alpha",
    "UNDO",
    "RATE alpha",
    "UNDO",
    "RATE alpha",
]))
cases.append(make("03_func_scores", "functional", "Score formula and all grade thresholds.", [
    "ADD s999 100 100 1",
    "ADD a850 100 100 150",
    "ADD b700 100 100 300",
    "ADD c550 70 90 300",
    "ADD d400 40 80 300",
    "ADD e7 1 1 1000",
    "RATE s999", "RATE a850", "RATE b700", "RATE c550", "RATE d400", "RATE e7",
    "TOP 10", "STATS",
]))
cases.append(make("04_func_update_undo", "functional", "Update score replacement and inverse replay.", [
    "ADD u 50 50 300",
    "RATE u",
    "UPDATE u 100 100 1",
    "RATE u",
    "UNDO",
    "RATE u",
    "UPDATE ghost 10 10 10",
    "UPDATE u 70 70 200",
    "TOP 5", "STATS", "UNDO", "RATE u",
]))
cases.append(make("05_func_delete_restore", "functional", "Deletion removes rows while undo restores them.", [
    "ADD keep 20 20 900",
    "ADD gone 80 80 100",
    "ADD tail 40 40 300",
    "DEL gone",
    "RATE gone", "STATS", "TOP 5",
    "UNDO", "RATE gone", "TOP 5", "STATS",
]))
cases.append(make("06_func_rank_ties", "functional", "Score ties break by ascending identifier.", [
    "ADD z9 50 50 260",
    "ADD a1 50 50 260",
    "ADD m5 50 50 260",
    "ADD b2 80 80 100",
    "ADD c3 10 10 800",
    "TOP 5", "TOP 3 ALL", "TOP 2", "RATE a1", "STATS",
]))
cases.append(make("07_func_grade_filter", "functional", "Grade filtering across exact buckets.", [
    "ADD gS 100 100 50",
    "ADD gA1 100 90 250",
    "ADD gA2 95 95 290",
    "ADD gB 80 80 300",
    "ADD gC1 50 60 300",
    "ADD gC2 45 70 300",
    "ADD gD 1 1 1000",
    "TOP 10 S", "TOP 2 A", "TOP 4 B", "TOP 1 C", "TOP 8 D",
    "TOP 10 ALL", "STATS",
]))
cases.append(make("08_func_stats", "functional", "Integer mean and min/max aggregation.", [
    "STATS",
    "ADD a 10 20 300",
    "ADD b 20 30 250",
    "ADD c 30 40 200",
    "ADD d 40 50 150",
    "ADD e 50 60 100",
    "STATS", "TOP 5", "DEL c", "STATS",
]))
cases.append(make("09_func_undo_chain", "functional", "Layered undo across add, update, and delete.", [
    "ADD x 10 10 300",
    "UPDATE x 20 20 200",
    "UPDATE x 30 30 100",
    "DEL x",
    "UNDO", "RATE x", "UNDO", "RATE x", "UNDO", "RATE x",
    "UNDO", "UNDO", "STATS",
]))
cases.append(make("10_func_cross_state", "functional", "Cross-command state after mixed mutations.", [
    "ADD one 90 10 300",
    "ADD two 10 90 300",
    "UPDATE one 10 10 900",
    "DEL two",
    "TOP 4", "STATS", "UNDO", "RATE two", "UNDO", "RATE one",
    "UPDATE one 50 50 300", "TOP 2", "STATS",
]))
cases.append(make("11_edge_empty", "boundary", "Whitespace-only input exits cleanly with no output.", [
    "", "   ", "\t", "  \t  ", ""]))
cases.append(make("12_edge_thresholds", "boundary", "Exact score boundaries at 399, 400, 549, 550, 699, 700, 849, 850.", [
    "ADD d399 39 81 300",
    "ADD c400 40 80 300",
    "ADD c549 69 91 300",
    "ADD b550 70 90 300",
    "ADD b699 99 100 297",
    "ADD a700 100 100 300",
    "ADD a849 100 100 151",
    "ADD s850 100 100 150",
    "TOP 8", "STATS",
]))
cases.append(make("13_edge_zero_neg_extremes", "boundary", "Zero, negative, oversized, and signed parameters.", [
    "ADD neg 10 10 -1",
    "ADD zero 0 10 10",
    "ADD skillzero 10 0 10",
    "ADD timezero 10 10 0",
    "ADD enemybig 101 10 10",
    "ADD timebig 10 10 1001",
    "ADD huge 999999999 10 10",
    "ADD frac 1.5 2 3",
    "ADD plus +10 +20 +300",
    "RATE plus", "TOP 3", "STATS",
]))
cases.append(make("14_edge_single_and_ties", "boundary", "Single-row roster, wide top requests, and three-way ties.", [
    "ADD solo 1 1 1",
    "RATE solo", "TOP 1", "TOP 9",
    "ADD t3 50 50 300",
    "ADD t1 50 50 300",
    "ADD t2 50 50 300",
    "TOP 1", "TOP 10", "STATS",
]))
cases.append(make("15_cf_early_exits", "control_flow", "QUIT terminates scanning while invalid QUIT recovers.", [
    "ADD before 30 30 300",
    "QUIT extra",
    "TOP 2",
    "QUIT",
    "ADD after 90 90 90",
    "STATS",
]))
cases.append(make("16_cf_loop_continue_break", "control_flow", "Invalid rows continue, blanks skip, and state advances.", [
    "", "ADD loop1 10 10 300", "BOGUS", "", "ADD loop1 20 20 200",
    "ADD loop2 20 20 200", "RATE missing", "TOP x", "ADD loop3 30 30 300",
    "TOP 3", "UPDATE loop2 50 50 300", "UNDO", "DEL loop3", "UNDO",
    "UNDO", "RATE loop1", "STATS", "QUIT extra", "TOP 5", "STATS",
]))
cases.append(make("17_err_syntax_args", "error_handling", "Malformed arity, identifiers, and numeric tokens.", [
    "ADD q1 1 2",
    "ADD q1 1 2 3 4",
    "ADD bad!id 1 2 3",
    "ADD this_id_is_far_too_long_for_limit 1 2 3",
    "ADD q1 1.5 2 3",
    "ADD q1 1 two 3",
    "ADD q1 - 2 3",
    "RATE",
    "RATE bad!id",
    "DEL",
    "DEL missing",
    "UNDO now",
    "TOP",
    "TOP 0",
    "TOP -2",
    "TOP x",
    "TOP 3 Z",
    "STATS extra",
    "quit",
    "BOGUS COMMAND",
]))
cases.append(make("18_err_domain_recovery", "error_handling", "Domain failures followed by successful recovery.", [
    "ADD r 10 10 10",
    "ADD r 20 20 20",
    "UPDATE r 0 10 10",
    "TOP 2 BAD",
    "UNDO",
    "UNDO",
    "RATE r",
    "UPDATE r 90 90 100",
    "RATE r",
    "DEL r",
    "DEL r",
    "ADD r 40 40 300",
    "TOP 5", "STATS",
]))
rand = random.Random(2026)
lines = []
active = []
next_id = 1
for step in range(700):
    pick = rand.randint(0, 19)
    if pick <= 6 or not active:
        qid = "s%d" % next_id
        next_id += 1
        enemy = rand.randint(1, 100)
        skill = rand.randint(1, 100)
        limit = rand.randint(1, 1000)
        lines.append("ADD %s %d %d %d" % (qid, enemy, skill, limit))
        active.append(qid)
    elif pick <= 9:
        qid = rand.choice(active)
        enemy = rand.randint(1, 100)
        skill = rand.randint(1, 100)
        limit = rand.randint(1, 1000)
        lines.append("UPDATE %s %d %d %d" % (qid, enemy, skill, limit))
    elif pick <= 11:
        qid = rand.choice(active)
        lines.append("DEL %s" % qid)
        active.remove(qid)
    elif pick <= 14:
        lines.append("UNDO")
        if active:
            active = active[:-1]
    elif pick <= 16:
        lines.append("RATE %s" % rand.choice(active))
    elif pick <= 18:
        width = rand.choice([1, 3, 5, 10, 25])
        grade = rand.choice(["ALL", "S", "A", "B", "C", "D"])
        lines.append("TOP %d %s" % (width, grade))
    else:
        lines.append("STATS")
cases.append(make("19_stress_scale", "stress", "700 mixed deterministic commands over a growing roster.", lines))

rng = random.Random(9917)
lines = []
active = []
for cycle in range(60):
    base = cycle * 4
    lines.append("ADD a%d %d %d %d" % (base, rng.randint(1, 100), rng.randint(1, 100), rng.randint(1, 1000)))
    lines.append("ADD b%d %d %d %d" % (base, rng.randint(1, 100), rng.randint(1, 100), rng.randint(1, 1000)))
    if active:
        lines.append("UPDATE %s %d %d %d" % (rng.choice(active), rng.randint(1, 100), rng.randint(1, 100), rng.randint(1, 1000)))
    lines.append("DEL b%d" % base)
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("TOP 4 %s" % rng.choice(["ALL", "A", "B", "C"]))
    lines.append("RATE a%d" % base)
    lines.append("STATS")
    active.append("a%d" % base)
    active.append("b%d" % base)
    if cycle % 7 == 3:
        lines.append("ADD a%d 0 5 5" % base)
        lines.append("TOP 2 NOPE")
        lines.append("UNDO")
cases.append(make("20_stress_adversarial_churn", "stress", "Interleaved additions, deletions, double undo, and queries.", lines))

manifest = {
    "schema_version": "2.0",
    "task_id": "p179_quest_difficulty_analyzer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(cases), "cases")
