#!/usr/bin/env python3
"""Generate the deterministic Model-B classifier case corpus."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RECORDS = []


def add(case_id, tag, description, lines):
    """Register one input case and its manifest metadata."""
    RECORDS.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 3000 if tag == "stress" else 2000,
        "description": description,
    })
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    (CASES / f"{case_id}.in").write_text(text + "\n", encoding="utf-8")


def point(tag, index, label, x, y):
    """Format one register command."""
    return f"REGISTER {tag}{index} {label} {x} {y}"


add("01_smoke_basic", "smoke", "Two classes, train, then nearest-centroid predict.", [
    "REGISTER s1 Alpha 10 10",
    "REGISTER s2 Beta 90 90",
    "TRAIN",
    "PREDICT 20 20",
    "EXIT",
])
add("02_smoke_workflow", "smoke", "Train/update invalidation and rollback restore a trained model.", [
    "REGISTER n1 Red 0 0",
    "REGISTER n2 Red 10 0",
    "REGISTER n3 Blue 0 10",
    "TRAIN",
    "LEADERBOARD 2",
    "UPDATE n3 Blue 20 20",
    "PREDICT 5 5",
    "TRAIN",
    "ROLLBACK 1",
    "PREDICT 5 5",
    "QUIT",
])
add("03_func_register_update", "functional", "CRUD identity, duplicate rejection, and update totals.", [
    "REGISTER a Alpha 1 1",
    "REGISTER a Beta 2 2",
    "REGISTER b Beta 3 3",
    "UPDATE b Beta 5 5",
    "UPDATE missing Gamma 1 1",
    "REGISTER c Gamma 9 9",
    "UPDATE a Alpha -4 7",
    "TRAIN",
])
add("04_func_remove_lookup", "functional", "Removal lookup, missing-id recovery, and empty totals.", [
    "REGISTER q1 Alpha 0 0",
    "REGISTER q2 Beta 8 8",
    "REMOVE q1",
    "UPDATE q1 Alpha 2 2",
    "REMOVE q2",
    "REMOVE q2",
    "REGISTER q3 Gamma -3 4",
    "TRAIN",
])
add("05_func_train_accuracy", "functional", "Resubstitution accuracy with one deliberately misclassified point.", [
    "REGISTER a1 Alpha 0 0",
    "REGISTER a2 Alpha 2 0",
    "REGISTER a3 Alpha 1 2",
    "REGISTER b1 Beta 10 10",
    "REGISTER b2 Beta 12 10",
    "REGISTER b3 Beta 11 12",
    "REGISTER odd Alpha 9 9",
    "TRAIN",
    "PREDICT 8 8",
])
add("06_func_predict_tiebreak", "functional", "Symmetric distances resolve ties by ascending class label.", [
    "REGISTER p1 Alpha 10 0",
    "REGISTER p2 Beta -10 0",
    "TRAIN",
    "PREDICT 0 0",
    "PREDICT 20 0",
    "PREDICT 0 -100",
    "PREDICT 100000 0",
])
add("07_func_leaderboard_rank", "functional", "Count descending and label ascending multi-key ranking.", [
    "REGISTER d1 Alpha 0 0",
    "REGISTER d2 Alpha 2 2",
    "REGISTER d3 Alpha 4 4",
    "REGISTER d4 Alpha 6 6",
    "REGISTER c1 Beta 20 20",
    "REGISTER c2 Beta 22 22",
    "REGISTER c3 Beta 24 24",
    "REGISTER b1 Gamma 40 40",
    "REGISTER b2 Gamma 42 42",
    "REGISTER e1 Delta 60 60",
    "TRAIN",
    "LEADERBOARD",
    "LEADERBOARD 2",
    "LEADERBOARD 2 3",
    "LEADERBOARD 10 5",
])
add("08_func_rollback_chain", "functional", "Multi-step restoration across create/update/remove snapshots.", [
    "REGISTER r1 Alpha 1 1",
    "REGISTER r2 Beta 2 2",
    "UPDATE r1 Alpha 10 10",
    "REMOVE r2",
    "TRAIN",
    "ROLLBACK 2",
    "ROLLBACK 1",
    "ROLLBACK 1",
    "ROLLBACK 1",
    "ROLLBACK 1",
])
add("09_func_cross_state", "functional", "Mutation invalidates the model; retraining restores predictions.", [
    "REGISTER x1 Alpha 0 0",
    "REGISTER x2 Beta 10 10",
    "TRAIN",
    "PREDICT 4 4",
    "REGISTER x3 Alpha 1 0",
    "PREDICT 4 4",
    "TRAIN",
    "LEADERBOARD 2 2",
    "UPDATE x3 Gamma 20 20",
    "TRAIN",
    "PREDICT 15 15",
])
add("10_func_mixed_classes", "functional", "Four-class training, ranking cutoff, and prediction near a boundary.", [
    "REGISTER m1 Alpha -20 -20",
    "REGISTER m2 Alpha -18 -18",
    "REGISTER m3 Beta -20 20",
    "REGISTER m4 Beta -18 18",
    "REGISTER m5 Gamma 20 -20",
    "REGISTER m6 Gamma 18 -18",
    "REGISTER m7 Delta 20 20",
    "REGISTER m8 Delta 22 22",
    "REGISTER m9 Delta 18 18",
    "TRAIN",
    "LEADERBOARD 3 2",
    "PREDICT 0 0",
    "PREDICT -100 100",
])
add("11_edge_empty", "boundary", "Blank lines only, then EOF, produce no output.", ["", "   ", ""])
add("12_edge_thresholds", "boundary", "Coordinate, leaderboard, and rollback bounds at exact edges.", [
    "REGISTER edgeMax Zulu 100000 100000",
    "REGISTER edgeMin Zulu -100000 -100000",
    "TRAIN",
    "PREDICT 0 0",
    "LEADERBOARD 1",
    "LEADERBOARD 10 1",
    "LEADERBOARD 10 2",
    "LEADERBOARD 0",
    "LEADERBOARD 11",
    "LEADERBOARD 10 10001",
    "ROLLBACK 20",
    "ROLLBACK 0",
    "ROLLBACK 21",
])
add("13_edge_zero_neg_extremes", "boundary", "Negative centroids use truncation toward zero.", [
    "REGISTER n1 Neg -3 -3",
    "REGISTER n2 Neg -2 -1",
    "REGISTER p1 Pos 1 1",
    "REGISTER p2 Pos 2 0",
    "TRAIN",
    "LEADERBOARD 2",
    "PREDICT -100000 -100000",
    "PREDICT 100000 100000",
    "PREDICT 0 0",
])
add("14_edge_single_and_ties", "boundary", "One-class accuracy plus duplicate-count ranking tie.", [
    "REGISTER solo Only 7 7",
    "TRAIN",
    "PREDICT 7 7",
    "PREDICT -100000 -100000",
    "REGISTER tieA Alpha 0 0",
    "REGISTER tieB Beta 10 0",
    "TRAIN",
    "LEADERBOARD 2 1",
    "PREDICT 5 0",
    "UPDATE tieB Beta 5 0",
    "TRAIN",
])
add("15_edge_bounds_len", "boundary", "Sixteen-character identifiers/labels, signs, and leading zeros.", [
    "REGISTER abcdefghijklmnop ABCDEFGHIJKLMNOP +000001 0001",
    "REGISTER abcdefghijklmnopq Alpha 2 2",
    "REGISTER ok 9Bad 3 3",
    "REGISTER ok _Alpha 4 4",
    "REGISTER plus Alpha +000001 0001",
    "REGISTER neg Alpha -0000 -1",
    "TRAIN",
    "PREDICT +000000 -000000",
    "UPDATE abcdefghijklmnop ABCDEFGHIJKLMNOP -100000 -100000",
    "TRAIN",
])
add("16_cf_early_exits", "control_flow", "Errors are non-fatal, then EXIT terminates before trailing input.", [
    "PREDICT 1 1",
    "ROLLBACK 2",
    "REMOVE ghost",
    "REGISTER guard Alpha 0 0",
    "EXIT",
    "REGISTER late Beta 9 9",
    "TRAIN",
])
add("17_err_syntax_args", "error_handling", "Arity, syntax, type, range, and option-bound failures.", [
    "REGISTER",
    "REGISTER only",
    "REGISTER a Alpha 1 1 extra",
    "REGISTER bad-id Alpha 1 1",
    "REGISTER good 9Alpha 1 1",
    "REGISTER good Alpha abc 1",
    "REGISTER good Alpha 100001 1",
    "UPDATE ghost Alpha 1 1",
    "PREDICT 1",
    "PREDICT 1 two",
    "TRAIN extra",
    "LEADERBOARD 0",
    "LEADERBOARD 11",
    "LEADERBOARD 5 -1",
    "ROLLBACK 0",
    "ROLLBACK 21",
    "BOGUS",
])
add("18_err_domain_recovery", "error_handling", "Domain errors followed by successful retraining and rollback recovery.", [
    "TRAIN",
    "PREDICT 0 0",
    "LEADERBOARD",
    "ROLLBACK",
    "REGISTER r1 Alpha 0 0",
    "REGISTER r1 Beta 1 1",
    "UPDATE missing Beta 1 1",
    "REMOVE missing",
    "TRAIN",
    "LEADERBOARD 5 0",
    "PREDICT 3 3",
    "UPDATE r1 Beta 100 100",
    "PREDICT 3 3",
    "ROLLBACK 1",
    "PREDICT 3 3",
    "TRAIN",
    "ROLLBACK 1",
    "PREDICT 0 0",
])
add("21_cf_alternating", "control_flow", "Alternating guards, empty filters, and recovery commands.", [
    "REGISTER c1 Alpha 0 0",
    "REGISTER c2 Beta 10 10",
    "TRAIN",
    "LEADERBOARD 1 2",
    "PREDICT bad 1",
    "LEADERBOARD 2 1",
    "REMOVE ghost",
    "PREDICT 5 5",
    "REGISTER c3 Alpha -5 -5",
    "TRAIN",
    "LEADERBOARD 2 2",
    "LEADERBOARD 2 1",
    "EXIT",
])

rng = random.Random(7777)
LABELS = ["Alpha", "Beta", "Gamma", "Delta", "Epsilon"]
scale = []
for i in range(600):
    bucket = rng.randrange(100)
    label = LABELS[rng.randrange(len(LABELS))]
    x = rng.randrange(-100000, 100001)
    y = rng.randrange(-100000, 100001)
    if bucket < 45:
        scale.append(f"REGISTER s{i} {label} {x} {y}")
    elif bucket < 58:
        scale.append(f"UPDATE s{rng.randrange(max(1, i))} {label} {x} {y}")
    elif bucket < 68:
        scale.append(f"REMOVE s{rng.randrange(max(1, i))}")
    elif bucket < 82:
        scale.append("TRAIN")
    elif bucket < 94:
        scale.append(f"PREDICT {x} {y}")
    else:
        scale.append(f"LEADERBOARD {1 + rng.randrange(5)} {rng.randrange(3)}")
scale.append("TRAIN")
scale.append("LEADERBOARD 5 2")
add("19_stress_scale", "stress", "Deterministic 600-command scale workload.", scale)

churn = []
for cycle in range(60):
    a = cycle * 3
    churn.append(f"REGISTER ch{a} {LABELS[(a + 1) % 5]} {a} {-a}")
    churn.append(f"REGISTER ch{a + 1} {LABELS[(a + 2) % 5]} {a + 10} {a}")
    churn.append(f"UPDATE ch{max(0, a - 6)} Alpha {a + 20} {-a - 10}")
    churn.append(f"REMOVE ch{max(0, a - 30)}")
    churn.append("TRAIN")
    churn.append(f"PREDICT {a % 1000} {-(a % 700)}")
    churn.append("LEADERBOARD 2 2")
    churn.append("ROLLBACK 1")
    churn.append(f"REGISTER ch{a + 2} {LABELS[(a + 3) % 5]} {-a} {a + 5}")
    churn.append(f"UPDATE ch{a + 2} {LABELS[(a + 4) % 5]} {a + 1} {a + 2}")
add("20_stress_adversarial_churn", "stress",
    "Interleaved create/update/remove/query/rollback churn.", churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p196_data_classifier",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": RECORDS,
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(RECORDS)} cases")
