"""Deterministic case generator for the GraphicBuilder protocol suite."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(2026)


def write_case(case_id, tag, description, lines):
    """Materialize one input file and its manifest descriptor."""
    payload = "\n".join(lines)
    if payload:
        payload += "\n"
    path = CASES / (case_id + ".in")
    path.write_text(payload, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def build_functional():
    return [
        ("03_func_add_list", "functional", "Creates across layers and filters listings.",
         ["ADD 1 0 10 20 30 40 5 800", "ADD 2 1 -5 7 8 9 255 1000",
          "ADD 3 0 -20 -30 4 5 0 1", "LIST -1", "LIST 0", "LIST 1", "LIST 2", "QUIT"]),
        ("04_func_update_delete", "functional", "Updates geometry and deletes with stats refresh.",
         ["ADD 10 2 1 2 3 4 7 500", "SET 10 -9 -8 20 30 255 999",
          "ADD 11 2 0 0 2 2 7 500", "LIST 2", "DEL 10", "LIST 2", "STATS", "QUIT"]),
        ("05_func_undo", "functional", "Inverse replay for add, update, and delete.",
         ["ADD 5 0 1 1 2 2 3 100", "SET 5 4 4 6 7 8 900", "DEL 5",
          "UNDO", "LIST -1", "UNDO", "LIST -1", "UNDO", "LIST -1", "UNDO", "QUIT"]),
        ("06_func_top", "functional", "Area ranking orders large and small shapes.",
         ["ADD 1 0 0 0 2 5 1 100", "ADD 2 1 0 0 10 10 2 200",
          "ADD 3 2 0 0 4 4 3 300", "TOP 2", "TOP 9", "TOP 0", "QUIT"]),
        ("07_func_stats", "functional", "Union box spans negative and positive geometry.",
         ["ADD 1 0 -10 -20 5 6 40 200", "ADD 2 3 100 -7 20 4 41 900",
          "ADD 3 9 -3 50 8 8 42 500", "STATS", "QUIT"]),
        ("08_func_layers", "functional", "Repeated layer filters exercise empty and populated scans.",
         ["ADD 1 0 0 0 3 3 1 10", "ADD 2 7 1 1 4 4 2 20",
          "ADD 3 0 2 2 5 5 3 30", "ADD 4 9 3 3 6 6 4 40",
          "LIST 7", "LIST 5", "LIST -1", "LIST 0", "QUIT"]),
        ("09_func_ties", "functional", "Equal areas fall back to ascending id.",
         ["ADD 30 1 0 0 4 4 1 100", "ADD 10 1 5 5 2 8 2 100",
          "ADD 20 1 7 7 8 2 3 100", "ADD 40 1 0 0 16 1 4 100",
          "TOP 4", "TOP 1", "QUIT"]),
        ("10_func_cross_state", "functional", "Undo restoration followed by re-creation and sorting.",
         ["ADD 1 0 0 0 2 2 1 10", "ADD 2 0 1 1 3 3 2 20", "DEL 1",
          "UNDO", "SET 2 5 5 9 9 7 700", "TOP 3", "DEL 2", "UNDO",
          "ADD 3 2 -4 -4 4 4 9 999", "STATS", "QUIT"]),
    ]


def build_boundary():
    return [
        ("11_edge_empty", "boundary", "Whitespace-only stdin terminates cleanly with no output.",
         ["   ", "", "\t", "  \t  "]),
        ("12_edge_thresholds", "boundary", "Inclusive limits and one-step violations.",
         ["ADD 1 0 -1000000 1000000 1 1 0 1",
          "ADD 2 9 1000000 -1000000 999999 999999 255 1000",
          "ADD 3 10 0 0 1 1 0 1", "ADD 4 0 1000001 0 1 1 0 1",
          "ADD 5 0 0 0 0 1 0 1", "ADD 6 0 0 0 1 1 256 1",
          "ADD 7 0 0 0 1 1 0 0", "ADD 8 -1 0 0 1 1 0 1",
          "ADD 9 0 0 0 1 1 0 1",
          "SET 9 -1000000 -1000000 1000000 1000000 255 1000",
          "LIST -1", "TOP 2", "STATS", "QUIT"]),
        ("13_edge_zero_neg_extremes", "boundary", "Negative coordinates, zero top-k, and zero-shape stats.",
         ["ADD 1 0 -5 -7 2 3 0 1", "ADD 2 1 -5 -7 3 2 255 1000",
          "ADD 3 0 0 0 1 1 10 500",
          "SET 1 -1000000 -1000000 1000000 1000000 255 1000",
          "STATS", "TOP 0", "TOP 5", "LIST -1", "DEL 1",
          "UNDO", "STATS", "QUIT"]),
        ("14_edge_single_and_ties", "boundary", "Single shape and three-way area tie.",
         ["ADD 77 4 2 3 5 7 8 600", "STATS", "TOP 3", "LIST 4",
          "ADD 11 4 -2 -3 5 7 8 600", "ADD 55 4 0 0 5 7 8 600",
          "TOP 4", "TOP 1", "QUIT"]),
    ]


def build_control():
    return [
        ("15_cf_early_exits", "control_flow", "QUIT short-circuits all following malformed lines.",
         ["ADD 1 0 0 0 2 2 1 1", "LIST -1", "TOP 1", "QUIT",
          "ADD bad tokens", "THIS_IS_UNKNOWN", "STATS"]),
        ("16_cf_loop_continue_break", "control_flow", "Mixed valid, invalid, lowercase, and blank lines.",
         ["add 1 0 0 0 2 2 1 1", "", "LIST 0", "LIST 1", "top 0",
          "SET 77 0 0 1 1 1 1", "DEL 77", "undo", "LIST -1",
          "TOP -1", "ADD 2 1 -1 -1 2 2 2 2", "", "STATS", "QUIT"]),
    ]


def build_errors():
    return [
        ("17_err_syntax_args", "error_handling", "Bad arity and malformed integers recover to valid work.",
         ["ADD 1 0 0 0 1 1 0", "ADD 1 0 0 0 1 1 0 1 extra",
          "ADD x 0 0 0 1 1 0 1", "ADD 1 0 + 0 1 1 0 1",
          "SET 1 0 0 1 1 0", "SET 1 0 0 1 1 0 x", "DEL", "DEL -x",
          "TOP x", "TOP", "LIST 0 1", "UNDO 1", "STATS extra",
          "ADD 9 0 0 0 1 1 0 1", "LIST -1", "TOP 1", "STATS", "QUIT"]),
        ("18_err_domain_recovery", "error_handling", "Domain and state errors are followed by successful commands.",
         ["ADD 0 0 0 0 1 1 0 1", "ADD 1 10 0 0 1 1 0 1",
          "ADD 2 0 1000001 0 1 1 0 1", "ADD 3 0 0 0 0 1 0 1",
          "ADD 4 0 0 0 1 1 256 1", "ADD 5 0 0 0 1 1 0 0",
          "ADD 7 2 -3 -4 5 6 77 700", "ADD 7 2 -3 -4 5 6 77 700",
          "SET 99 0 0 1 1 0 1", "SET 7 0 0 0 1 0 1",
          "SET 7 1 2 3 4 5 600", "DEL 0", "DEL 99", "UNDO",
          "LIST -1", "STATS", "QUIT"]),
    ]


def build_stress():
    scale = []
    active = []
    for shape_id in range(1, 351):
        layer = shape_id % 10
        x = RNG.randint(-500, 500)
        y = RNG.randint(-500, 500)
        w = RNG.randint(1, 50)
        h = RNG.randint(1, 50)
        color = RNG.randint(0, 255)
        opacity = RNG.randint(1, 1000)
        scale.append("ADD {} {} {} {} {} {} {} {}".format(
            shape_id, layer, x, y, w, h, color, opacity))
        active.append(shape_id)
    for step in range(100):
        shape_id = active[RNG.randrange(len(active))]
        scale.append("SET {} {} {} {} {} {} {}".format(
            shape_id, RNG.randint(-900, 900), RNG.randint(-900, 900),
            RNG.randint(1, 80), RNG.randint(1, 80), RNG.randint(0, 255),
            RNG.randint(1, 1000)))
    for _ in range(45):
        scale.append("TOP {}".format(RNG.randint(0, 12)))
    for layer in range(0, 10):
        scale.append("LIST {}".format(layer))
    for step in range(40):
        shape_id = active[RNG.randrange(len(active))]
        scale.append("DEL {}".format(shape_id))
    for _ in range(15):
        scale.append("STATS")
    scale.append("QUIT")

    churn = []
    for step in range(680):
        choice = RNG.random()
        if choice < 0.40:
            shape_id = 10000 + step
            churn.append("ADD {} {} {} {} {} {} {} {}".format(
                shape_id, RNG.randint(0, 9), RNG.randint(-200, 200),
                RNG.randint(-200, 200), RNG.randint(1, 30), RNG.randint(1, 30),
                RNG.randint(0, 255), RNG.randint(1, 1000)))
        elif choice < 0.58:
            churn.append("SET {} {} {} {} {} {} {}".format(
                RNG.randint(10000, 10000 + step), RNG.randint(-300, 300),
                RNG.randint(-300, 300), RNG.randint(1, 40), RNG.randint(1, 40),
                RNG.randint(0, 255), RNG.randint(1, 1000)))
        elif choice < 0.72:
            churn.append("DEL {}".format(RNG.randint(10000, 10000 + step)))
        elif choice < 0.84:
            churn.append("UNDO")
        elif choice < 0.93:
            churn.append("TOP {}".format(RNG.randint(0, 8)))
        else:
            churn.append("STATS")
    churn.extend(["LIST -1", "TOP 6", "STATS", "QUIT"])

    return [
        ("19_stress_scale", "stress", "Six hundred deterministic adds, updates, ranks, scans, and deletes.", scale),
        ("20_stress_adversarial_churn", "stress", "Interleaved add/update/delete/undo/query churn at scale.", churn),
    ]


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = []
    cases.append(write_case("01_smoke_basic", "smoke",
                            "Create one shape and inspect the full scene.", [
                                "ADD 1 0 10 20 30 40 5 800", "LIST -1", "QUIT"]))
    cases.append(write_case("02_smoke_workflow", "smoke",
                            "Create, update, rank, aggregate, and undo.", [
                                "ADD 1 0 10 20 30 40 5 800",
                                "ADD 2 2 -4 -6 8 9 200 400",
                                "SET 1 -10 -20 12 13 77 1000",
                                "LIST -1", "TOP 2", "STATS", "UNDO", "LIST -1", "QUIT"]))
    for entry in build_functional():
        cases.append(write_case(*entry))
    for entry in build_boundary():
        cases.append(write_case(*entry))
    for entry in build_control():
        cases.append(write_case(*entry))
    for entry in build_errors():
        cases.append(write_case(*entry))
    for entry in build_stress():
        cases.append(write_case(*entry))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p286_graphicbuilder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    path = BASE / "manifest.json"
    path.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
