"""Generate deterministic semantic-preservation cases for Conquest Chronicles."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
TERRAINS = ["plains", "hills", "forest", "coast", "desert"]


def text(lines):
    return "\n".join(lines) + "\n"


def stress_scale():
    rng = random.Random(2026)
    lines = ["INIT 1000000 1000000"]
    ids = []
    next_id = 1
    for _ in range(8):
        ids.append(next_id)
        lines.append("ADD %d T%d %s %d %d" % (
            next_id, next_id, rng.choice(TERRAINS),
            rng.randint(5, 400), rng.randint(5, 100)))
        next_id += 1
    for _ in range(592):
        action = rng.randrange(100)
        if action < 20 and len(ids) < 32:
            ids.append(next_id)
            lines.append("ADD %d T%d %s %d %d" % (
                next_id, next_id, rng.choice(TERRAINS),
                rng.randint(1, 900), rng.randint(0, 100)))
            next_id += 1
        elif action < 42 and ids:
            tid = rng.choice(ids)
            gold = rng.randint(0, 500)
            food = rng.randint(0, 500)
            if gold == 0 and food == 0:
                gold = 1
            lines.append("TRAIN %d %d %d" % (tid, gold, food))
        elif action < 57 and len(ids) > 1:
            lines.append("ATTACK %d %d" % (rng.choice(ids), rng.choice(ids)))
        elif action < 66 and len(ids) > 1:
            tid = rng.choice(ids)
            lines.append("RAZE %d" % tid)
            if tid in ids:
                ids.remove(tid)
        elif action < 76:
            lines.append("UNDO %d" % rng.randint(1, 4))
        elif action < 88:
            lines.append("QUERY %s %d" % (rng.choice(TERRAINS + ["all"]),
                                          rng.randint(0, 500)))
        elif action < 94:
            lines.append("RANK %d" % rng.randint(1, 12))
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return lines


def churn():
    rng = random.Random(2027)
    lines = ["INIT 500000 500000"]
    ids = []
    next_id = 1
    for _ in range(6):
        ids.append(next_id)
        lines.append("ADD %d C%d %s %d %d" % (
            next_id, next_id, rng.choice(TERRAINS),
            rng.randint(10, 300), rng.randint(10, 90)))
        next_id += 1
    for step in range(300):
        action = (step * 7 + rng.randrange(13)) % 11
        if action == 0 and len(ids) < 32:
            ids.append(next_id)
            lines.append("ADD %d C%d %s %d %d" % (
                next_id, next_id, rng.choice(TERRAINS),
                rng.randint(3, 700), rng.randint(0, 100)))
            next_id += 1
        elif action == 1 and ids:
            tid = rng.choice(ids)
            lines.append("TRAIN %d %d %d" % (tid, rng.randint(1, 400),
                                             rng.randint(0, 400)))
        elif action == 2 and len(ids) > 1:
            lines.append("ATTACK %d %d" % (rng.choice(ids), rng.choice(ids)))
        elif action == 3 and len(ids) > 1:
            tid = rng.choice(ids)
            lines.append("RAZE %d" % tid)
            ids.remove(tid)
        elif action == 4:
            lines.append("UNDO %d" % rng.randint(1, 3))
        elif action == 5:
            lines.append("QUERY %s %d" % (rng.choice(TERRAINS),
                                          rng.randint(0, 400)))
        elif action == 6:
            lines.append("QUERY all %d" % rng.randint(0, 300))
        elif action == 7:
            lines.append("RANK %d" % rng.randint(1, 15))
        elif action == 8:
            lines.append("STATS")
        elif action == 9 and ids:
            tid = rng.choice(ids)
            lines.append("QUERY %s 0" % TERRAINS[tid % 5])
        else:
            lines.append("ADD %d C%d %s %d %d" % (
                next_id, next_id, rng.choice(TERRAINS),
                rng.randint(1, 500), rng.randint(0, 100)))
            if len(ids) < 32:
                ids.append(next_id)
            next_id += 1
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def build_cases():
    cases = []
    cases.append(("01_smoke_basic", "smoke", text([
        "INIT 120 80", "ADD 1 Rome plains 20 60", "ADD 2 Milan hills 15 70",
        "QUERY all 0", "STATS", "QUIT"]), "basic create, scan and statistics"))
    cases.append(("02_smoke_workflow", "smoke", text([
        "INIT 300 200", "ADD 4 Sparta hills 30 80", "ADD 2 Athens coast 24 55",
        "ADD 7 Delphi forest 18 65", "TRAIN 4 40 30", "ATTACK 4 2",
        "RANK 5", "STATS", "UNDO 1", "QUERY hills 20", "QUIT"]),
        "multi-command campaign workflow"))
    cases.append(("03_func_add_query", "functional", text([
        "INIT 100 100", "ADD 9 Nova plains 12 45", "ADD 3 Old hills 31 72",
        "ADD 6 Shore coast 8 90", "ADD 4 Grove forest 45 18",
        "QUERY forest 0", "QUERY hills 10", "QUERY all 25", "QUERY desert 0",
        "QUIT"]), "terrain filters and identifier ordering"))
    cases.append(("04_func_train", "functional", text([
        "INIT 500 450", "ADD 1 Alpha plains 10 20", "TRAIN 1 100 90",
        "TRAIN 1 0 150", "TRAIN 1 300 100", "TRAIN 1 60 0",
        "STATS", "RANK 1", "QUIT"]), "resource spending and capped training"))
    cases.append(("05_func_battle", "functional", text([
        "INIT 100 100", "ADD 1 Alpha plains 25 70", "ADD 2 Beta forest 20 50",
        "ADD 3 Gamma hills 30 80", "ADD 4 Delta desert 12 40",
        "ATTACK 1 2", "ATTACK 3 1", "ATTACK 3 4", "QUERY all 0",
        "STATS", "QUIT"]), "attack and defence bonus branches"))
    cases.append(("06_func_undo_raze", "functional", text([
        "INIT 80 40", "ADD 1 A plains 10 50", "ADD 2 B hills 20 40",
        "ADD 3 C coast 30 60", "RAZE 2", "UNDO 1", "QUERY all 0",
        "RAZE 1", "RAZE 3", "UNDO 2", "STATS", "QUIT"]),
        "delete and multi-step rollback"))
    cases.append(("07_func_rank_ties", "functional", text([
        "INIT 0 0", "ADD 5 Echo plains 10 50", "ADD 2 Bravo plains 10 50",
        "ADD 9 India hills 10 50", "ADD 1 Alpha desert 10 50",
        "RANK 2", "RANK 10", "QUERY all 0", "QUIT"]),
        "score ties broken by ascending id"))
    cases.append(("08_func_stats", "functional", text([
        "INIT 250 120", "ADD 1 A plains 10 10", "ADD 2 B hills 20 30",
        "ADD 3 C forest 30 50", "ADD 4 D coast 40 70", "STATS",
        "TRAIN 2 20 30", "STATS", "RANK 4", "QUIT"]),
        "even median, averages and score total"))
    cases.append(("09_func_resource_limits", "functional", text([
        "INIT 20 9", "ADD 1 A plains 5 50", "TRAIN 1 20 0",
        "TRAIN 1 0 9", "TRAIN 1 1 0", "TRAIN 1 0 1", "TRAIN 5 1 1",
        "STATS", "QUIT"]), "exact resource exhaustion and recovery errors"))
    cases.append(("10_func_cross_state", "functional", text([
        "INIT 400 200", "ADD 1 A plains 20 40", "ADD 2 B hills 30 60",
        "TRAIN 1 60 30", "ATTACK 1 2", "RAZE 1", "UNDO 2",
        "QUERY all 0", "STATS", "UNDO 1", "RANK 2", "QUIT"]),
        "history spans create, train, battle and raze"))
    cases.append(("11_edge_empty", "boundary", "\n  \n\t\n",
                  "empty and whitespace-only stdin"))
    cases.append(("12_edge_thresholds", "boundary", text([
        "INIT 0 0", "ADD 1 Min plains 1 0", "ADD 2 Max desert 99999 100",
        "QUERY all 1", "QUERY all 2", "QUERY all 100000", "RANK 1",
        "RANK 999999", "STATS", "TRAIN 1 0 0", "ADD 3 N coast 1 100",
        "QUERY coast 1", "QUIT"]), "inclusive power and loyalty boundaries"))
    cases.append(("13_edge_zero_neg_extremes", "boundary", text([
        "INIT 0 0", "ADD 0 Zero plains 1 0", "ADD 1 Z plains 1 0",
        "TRAIN 1 0 0", "TRAIN 1 -5 0", "ATTACK 1 1", "RAZE 99",
        "QUERY desert -1", "RANK 0", "UNDO 2", "INIT 1000000000 1000000000",
        "ADD 9 Rich desert 99999 100", "TRAIN 9 1000000000 1000000000",
        "STATS", "QUIT"]), "zero, negative and maximum integer values"))
    cases.append(("14_edge_single_and_ties", "boundary", text([
        "INIT 100 100", "ADD 1 A hills 10 50", "ADD 2 B desert 14 50",
        "ATTACK 1 2", "STATS", "RANK 2", "RAZE 2", "STATS",
        "UNDO 1", "QUERY all 0", "QUIT"]), "single-item stats and battle tie"))
    cases.append(("15_cf_early_exits", "control_flow", text([
        "BOGUS 1", "ADD 1", "QUERY all", "QUERY all 0", "INIT 10 10",
        "ADD 1 A plains 5 50", "QUERY all 0", "TRAIN 2 1 1",
        "ADD 2 B hills 5 50", "RANK 1", "QUIT",
        "ADD 3 C forest 7 70", "STATS"]), "guard clauses and early quit"))
    cases.append(("16_cf_loop_continue_break", "control_flow", text([
        "INIT 100 100", "ADD 1 A plains 3 10", "ADD 2 B hills 8 20",
        "ADD 3 C forest 5 30", "ADD 4 D coast 12 40", "ADD 5 E desert 1 50",
        "ADD 6 F plains 20 60", "ADD 7 G hills 2 70", "QUERY plains 5",
        "QUERY all 8", "QUERY all 1", "RANK 2", "STATS", "RAZE 2",
        "QUERY all 4", "RANK 4", "QUIT"]),
        "filter continue paths and bounded rank loops"))
    cases.append(("17_err_syntax_args", "error_handling", text([
        "INIT 1", "INIT a 2", "ADD 1", "ADD 1 Bad-Name plains 10 10",
        "ADD 1 Good moon 10 10", "ADD 1 Good plains 0 10",
        "ADD 1 Good plains 1 101", "ADD 1 Good plains 1 50",
        "ADD 1 Again plains 2 50", "ADD 2 B forest 3 60",
        "ADD 3 C coast 4 70", "TRAIN 1 1", "ATTACK 1", "ATTACK 1 1",
        "RAZE", "UNDO", "RANK", "QUERY", "QUIT extra", "STATS"]),
        "syntax, argument and domain errors with recovery"))
    cases.append(("18_err_domain_recovery", "error_handling", text([
        "INIT 10 10", "TRAIN 1 1 1", "ATTACK 1 2", "RAZE 1", "UNDO 1",
        "ADD 1 A coast 2 20", "TRAIN 1 100 100", "ADD 2 B desert 4 30",
        "ATTACK 1 2", "UNDO 1", "RAZE 1", "UNDO 1", "QUERY all 0",
        "STATS", "QUIT"]), "missing ids and resources followed by valid state"))
    cases.append(("19_stress_scale", "stress", text(stress_scale()),
                  "600 deterministic mixed operations"))
    cases.append(("20_stress_adversarial_churn", "stress", text(churn()),
                  "300 interleaved add train attack raze undo query"))
    return cases


def main():
    os.makedirs(CASES, exist_ok=True)
    built = build_cases()
    manifest_cases = []
    for case_id, tag, payload, description in built:
        in_name = case_id + ".in"
        with open(os.path.join(CASES, in_name), "w", encoding="utf-8") as handle:
            handle.write(payload)
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p016_conquest_chronicles",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(built), "cases")


if __name__ == "__main__":
    main()
