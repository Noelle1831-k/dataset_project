"""Generate the deterministic semantic-preservation case suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
RNG = random.Random(2026)


def add_line(lines, rid, x1, x2, y):
    lines.append("ADD %d %d %d %d" % (rid, x1, x2, y))


def update_line(lines, rid, x1, x2, y):
    lines.append("UPDATE %d %d %d %d" % (rid, x1, x2, y))


def scaled_y(rng, base):
    return base + rng.randint(-20, 20)


def case_basic():
    return [
        "ADD 1 0 0 10",
        "ADD 2 5 5 20",
        "STATS",
        "PREDICT 1 0 0",
        "QUERY 15 25",
        "DEL 2",
        "STATS",
    ]


def case_workflow():
    return [
        "ADD 10 0 0 5",
        "ADD 11 10 0 9",
        "ADD 12 0 10 13",
        "UPDATE 11 2 2 7",
        "PREDICT 3 0 0",
        "PREDICT 1 9 9",
        "UNDO",
        "QUERY 5 9",
        "STATS",
    ]


def case_crud():
    return [
        "ADD 7 -2 4 8",
        "ADD 8 1 1 -3",
        "UPDATE 7 3 3 12",
        "QUERY -5 20",
        "DEL 8",
        "QUERY -5 20",
        "UNDO",
        "STATS",
        "DEL 7",
        "STATS",
        "UNDO",
        "STATS",
    ]


def case_predict():
    return [
        "ADD 1 0 0 10",
        "ADD 2 1 0 20",
        "ADD 3 0 2 30",
        "ADD 4 3 0 40",
        "ADD 5 0 4 50",
        "PREDICT 3 0 0",
        "PREDICT 2 0 0",
        "PREDICT 5 0 0",
        "PREDICT 1000 0 0",
        "PREDICT 1 100 100",
    ]


def case_ties():
    return [
        "ADD 4 2 0 40",
        "ADD 3 -2 0 30",
        "ADD 2 0 2 20",
        "ADD 1 0 -2 10",
        "PREDICT 2 0 0",
        "PREDICT 4 0 0",
        "DEL 1",
        "PREDICT 1 0 0",
        "UNDO",
        "PREDICT 1 0 0",
    ]


def case_query():
    return [
        "ADD 9 0 0 0",
        "ADD 3 0 0 -2",
        "ADD 5 0 0 2",
        "QUERY -2 0",
        "QUERY 0 0",
        "QUERY 2 2",
        "QUERY -5 5",
        "QUERY 3 2",
        "QUERY -100000 100000",
    ]


def case_stats():
    return [
        "ADD 4 -10 5 -5",
        "ADD 2 -4 -3 -2",
        "ADD 7 0 0 0",
        "ADD 1 5 2 1",
        "STATS",
        "UPDATE 4 0 0 -5",
        "STATS",
    ]


def case_undo():
    return [
        "ADD 1 0 0 1",
        "ADD 2 1 0 2",
        "ADD 3 2 0 3",
        "UPDATE 2 5 5 9",
        "DEL 1",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "QUERY 0 100",
        "UNDO",
        "QUERY 0 100",
        "UNDO",
        "STATS",
        "UNDO",
    ]


def case_update_replay():
    return [
        "ADD 50 1 1 5",
        "UPDATE 50 2 2 7",
        "UPDATE 50 3 3 9",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
    ]


def case_cross_command():
    return [
        "ADD 1 0 0 10",
        "ADD 2 4 0 20",
        "ADD 3 8 0 30",
        "PREDICT 3 2 0",
        "UPDATE 1 4 0 100",
        "PREDICT 3 2 0",
        "UNDO",
        "PREDICT 3 2 0",
        "QUERY 0 30",
        "STATS",
    ]


def case_empty():
    return ["", "   ", "\t", "  \t  ", "QUIT"]


def case_thresholds():
    return [
        "ADD 1 0 0 -1",
        "ADD 2 0 0 0",
        "ADD 3 0 0 1",
        "ADD 4 0 0 2",
        "QUERY 0 0",
        "QUERY -1 0",
        "QUERY 0 1",
        "QUERY 1 1",
        "QUERY 2 1",
        "QUERY 2 2",
        "PREDICT 2 0 0",
    ]


def case_extremes():
    return [
        "ADD 1 -100000 -100000 -100000",
        "ADD 2 100000 100000 100000",
        "ADD 3 0 0 0",
        "PREDICT 2 -100000 -100000",
        "STATS",
        "QUERY -100000 -100000",
        "UPDATE 2 -100000 100000 50000",
        "STATS",
        "QUERY 50000 100000",
        "PREDICT 1 0 0",
        "DEL 1",
        "UNDO",
        "PREDICT 3 -50000 -50000",
    ]


def case_single_ties():
    return [
        "ADD 1 7 7 4",
        "PREDICT 1000 0 0",
        "PREDICT 5 0 0",
        "ADD 2 5 7 8",
        "PREDICT 2 0 0",
        "PREDICT 1 6 7",
        "DEL 1",
        "UNDO",
        "PREDICT 2 0 0",
        "STATS",
    ]


def case_control_early():
    return [
        "ADD 1 0 0 1",
        "STATS extra",
        "PREDICT 0 0 0",
        "QUERY 1",
        "UPDATE 1 2",
        "FOO",
        "ADD 2 0 0 2",
        "QUERY 0 2",
        "QUIT trailing",
        "ADD 9 9 9 9",
        "PREDICT 2 0 0",
    ]


def case_control_loops():
    lines = []
    for rid in range(1, 13):
        x1 = rid - 6
        x2 = (rid * rid) % 5
        y = rid * 3 - 20
        add_line(lines, rid, x1, x2, y)
    for rid in range(1, 13):
        if rid % 2 == 0:
            lines.append("DEL %d" % rid)
        else:
            lines.append("PREDICT 3 %d 0" % (rid - 6))
        if rid % 3 == 0:
            lines.append("QUERY -20 20")
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("UNDO")
    lines.append("QUERY -100 100")
    lines.append("STATS")
    return lines


def case_syntax_errors():
    return [
        "ADD",
        "ADD 1 2 3",
        "ADD 0 1 2 3",
        "ADD 1x 1 2 3",
        "ADD 4 1.5 2 3",
        "ADD 5 +1 -2 +3",
        "ADD 6 100001 0 0",
        "UPDATE 7 1 2 3",
        "DEL x",
        "QUERY 1 x",
        "PREDICT x 0 0",
        "STATS now",
        "NOPE",
        "ADD 7 +0 -0 001",
        "STATS",
    ]


def case_domain_errors():
    return [
        "ADD 1 0 0 10",
        "ADD 1 1 1 11",
        "UPDATE 2 1 1 1",
        "DEL 2",
        "UNDO",
        "UNDO",
        "UNDO",
        "ADD 2 1 1 11",
        "QUERY 11 10",
        "PREDICT 1001 0 0",
        "PREDICT 0 0 0",
        "ADD 3 -100001 0 0",
        "ADD 4 0 100001 0",
        "ADD 5 0 0 100001",
        "PREDICT 2 0 0",
        "STATS",
    ]


def case_mixed_errors():
    return [
        "ADD 1 0 0 0",
        "ADD 1 9 9 9",
        "QUERY 5 5",
        "ADD 2 4 4 4",
        "UPDATE 99 1 1 1",
        "QUERY 0 4",
        "DEL 99",
        "UNDO",
        "STATS",
        "PREDICT 5000 0 0",
        "PREDICT 3 0 0",
        "ADD 3 -4 -4 -4",
        "STATS",
        "UNDO",
        "STATS",
        "DEL 2",
        "UNDO",
        "QUERY -4 4",
    ]


def case_stress_scale():
    lines = []
    ids = []
    for index in range(220):
        rid = 1000 + index
        add_line(lines, rid, RNG.randint(-1000, 1000),
                 RNG.randint(-1000, 1000), RNG.randint(-500, 500))
        ids.append(rid)
    for _ in range(100):
        rid = ids[RNG.randrange(len(ids))]
        update_line(lines, rid, RNG.randint(-1000, 1000),
                    RNG.randint(-1000, 1000), scaled_y(RNG, 0))
    for _ in range(100):
        lines.append("PREDICT %d %d %d" % (
            RNG.randint(1, 20), RNG.randint(-800, 800),
            RNG.randint(-800, 800)))
    for _ in range(60):
        low = RNG.randint(-500, 500)
        high = low + RNG.randint(0, 300)
        lines.append("QUERY %d %d" % (low, high))
    for _ in range(60):
        lines.append("STATS")
    for _ in range(60):
        rid = ids[RNG.randrange(len(ids))]
        lines.append("DEL %d" % rid)
    return lines


def case_stress_churn():
    lines = []
    ids = []
    next_id = 1
    for _ in range(340):
        choice = RNG.randint(0, 9)
        if choice <= 2 or not ids:
            rid = next_id
            next_id += 1
            add_line(lines, rid, RNG.randint(-50, 50),
                     RNG.randint(-50, 50), RNG.randint(-100, 100))
            ids.append(rid)
        elif choice == 3:
            rid = ids[RNG.randrange(len(ids))]
            update_line(lines, rid, RNG.randint(-50, 50),
                        RNG.randint(-50, 50), RNG.randint(-100, 100))
        elif choice == 4:
            rid = ids.pop(RNG.randrange(len(ids)))
            lines.append("DEL %d" % rid)
        elif choice == 5:
            lines.append("UNDO")
        elif choice == 6:
            lines.append("QUERY %d %d" % (
                RNG.randint(-100, 20), RNG.randint(-20, 100)))
        elif choice == 7:
            lines.append("PREDICT %d %d %d" % (
                RNG.randint(1, 12), RNG.randint(-60, 60),
                RNG.randint(-60, 60)))
        elif choice == 8:
            lines.append("STATS")
        else:
            rid = ids[RNG.randrange(len(ids))]
            add_line(lines, rid, 0, 0, RNG.randint(-5, 5))
    return lines


CASES = [
    ("01_smoke_basic", "smoke", "Basic add, predict, query, and delete flow.",
     case_basic()),
    ("02_smoke_workflow", "smoke", "End-to-end update, prediction, undo, and stats.",
     case_workflow()),
    ("03_func_crud", "functional", "CRUD transitions with history-backed recovery.",
     case_crud()),
    ("04_func_predict", "functional", "Neighbor selection across k values.",
     case_predict()),
    ("05_func_rank_ties", "functional", "Distance ties resolved by ascending id.",
     case_ties()),
    ("06_func_query", "functional", "Inclusive target scans and id ordering.",
     case_query()),
    ("07_func_stats", "functional", "Floored means, median, and extrema.",
     case_stats()),
    ("08_func_undo", "functional", "Long undo chain across add, update, and delete.",
     case_undo()),
    ("09_func_update_replay", "functional", "Repeated update versions replay in reverse.",
     case_update_replay()),
    ("10_func_cross_command", "functional", "Prediction, mutation, query, and stats cohesion.",
     case_cross_command()),
    ("11_edge_empty", "boundary", "Whitespace-only stdin produces no output.",
     case_empty()),
    ("12_edge_thresholds", "boundary", "Exact inclusive range and tie thresholds.",
     case_thresholds()),
    ("13_edge_zero_neg_extremes", "boundary", "Signed extremes and negative floor means.",
     case_extremes()),
    ("14_edge_single_and_ties", "boundary", "Single-row clamp and tied neighbors.",
     case_single_ties()),
    ("15_cf_early_exits", "control_flow", "Guard failures followed by continued execution.",
     case_control_early()),
    ("16_cf_loop_continue_break", "control_flow", "Alternating branch and loop-driven commands.",
     case_control_loops()),
    ("17_err_syntax_args", "error_handling", "Malformed tokens, arg counts, and unknown commands.",
     case_syntax_errors()),
    ("18_err_domain_recovery", "error_handling", "Domain failures interleaved with recovery.",
     case_domain_errors()),
    ("19_err_mixed_recovery", "error_handling", "Errors must not corrupt valid stored state.",
     case_mixed_errors()),
    ("20_stress_scale", "stress", "600 deterministic mixed-scale operations.",
     case_stress_scale()),
    ("21_stress_adversarial_churn", "stress", "340 interleaved mutations, undo, and queries.",
     case_stress_churn()),
]


def main():
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, description, lines in CASES:
        text = "\n".join(lines) + "\n"
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        (CASE_DIR / in_name).write_text(text, encoding="utf-8")
        (CASE_DIR / out_name).write_text("", encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p428_data_predictor",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
