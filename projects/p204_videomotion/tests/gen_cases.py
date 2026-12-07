"""Generate the deterministic VideoMotion semantic-preservation corpus."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(2026)


def emit(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def timeline(seed_ident):
    start = RNG.randrange(0, 850000)
    length = RNG.randrange(1, 120000)
    return start, min(1000000, start + length), RNG.randrange(0, 10001)


def build_cases():
    manifest = []
    manifest.append(emit(
        "01_smoke_basic", "smoke",
        "Add two events and exercise query, rank and stats.",
        ["ADD 1 100 300 5000", "ADD 2 250 450 7000",
         "QUERY 0 1000", "RANK 2", "STATS"],
    ))
    manifest.append(emit(
        "02_smoke_workflow", "smoke",
        "CRUD workflow followed by a rollback and a fresh query.",
        ["ADD 7 0 100 100", "ADD 8 50 150 900",
         "UPDATE 7 20 120 400", "DELETE 8", "UNDO",
         "QUERY 0 200", "STATS", "UNDO", "UNDO"],
    ))
    manifest.append(emit(
        "03_func_add_query", "functional",
        "Add events and check inclusive-exclusive overlap boundaries.",
        ["ADD 10 0 10 1", "ADD 11 10 20 2", "ADD 12 19 30 3",
         "QUERY 0 1", "QUERY 9 10", "QUERY 10 19", "QUERY 20 30"],
    ))
    manifest.append(emit(
        "04_func_update_delete", "functional",
        "Update changes ordering inputs and deletion removes state.",
        ["ADD 1 100 200 800", "ADD 2 100 300 800", "ADD 3 50 80 200",
         "UPDATE 1 10 210 800", "QUERY 0 1000", "DELETE 2", "RANK 10",
         "STATS", "UPDATE 2 0 50 1"],
    ))
    manifest.append(emit(
        "05_func_undo_replay", "functional",
        "Every mutation kind is undone in strict LIFO order.",
        ["ADD 1 0 100 10", "ADD 2 50 150 20", "UPDATE 1 20 120 90",
         "DELETE 2", "UNDO", "UNDO", "QUERY 0 200", "STATS",
         "UNDO", "UNDO", "QUERY 0 200", "STATS"],
    ))
    manifest.append(emit(
        "06_func_rank_ties", "functional",
        "Equal scores fall back to start, end and identifier ordering.",
        ["ADD 5 100 200 900", "ADD 4 50 250 900", "ADD 3 50 150 900",
         "ADD 2 50 150 900", "ADD 9 0 400 50", "RANK 3", "RANK 20"],
    ))
    manifest.append(emit(
        "07_func_stats", "functional",
        "Aggregate totals use union coverage and integer median flooring.",
        ["ADD 1 0 100 10", "ADD 2 100 200 30", "ADD 3 150 350 80",
         "ADD 4 500 600 21", "STATS", "DELETE 4", "STATS"],
    ))
    manifest.append(emit(
        "08_func_boundaries_overlap", "functional",
        "Overlap predicates distinguish touching, containing and empty spans.",
        ["ADD 1 0 100 1", "ADD 2 50 150 2", "ADD 3 100 200 3",
         "ADD 4 120 130 4", "QUERY 0 50", "QUERY 50 100", "QUERY 100 120",
         "QUERY 130 500", "STATS"],
    ))
    manifest.append(emit(
        "09_func_cross_state", "functional",
        "Queries and rankings observe updates, deletes and restored state.",
        ["ADD 1 0 10 1", "ADD 2 10 20 2", "ADD 3 20 30 3",
         "UPDATE 1 100 300 10000", "DELETE 3", "UNDO", "QUERY 0 20",
         "RANK 2", "UNDO", "STATS", "UNDO"],
    ))
    manifest.append(emit(
        "10_func_query_sort", "functional",
        "Query ordering uses start, end, then numeric identifier.",
        ["ADD 9 10 50 5", "ADD 4 10 30 5", "ADD 6 10 30 5",
         "ADD 2 0 80 5", "ADD 3 60 90 5", "QUERY 0 100", "QUERY 40 70"],
    ))
    manifest.append(emit(
        "11_edge_empty", "boundary",
        "Whitespace-only input produces no records and exits cleanly.",
        ["   ", "", "\t", "  \t  "],
    ))
    manifest.append(emit(
        "12_edge_thresholds", "boundary",
        "Exact zero, maximum-time and maximum-score thresholds.",
        ["ADD 1 0 1 0", "ADD 2 999999 1000000 10000",
         "ADD 3 0 1000000 10000", "QUERY 0 1", "QUERY 999999 1000000",
         "QUERY 0 1000000", "RANK 2", "STATS"],
    ))
    manifest.append(emit(
        "13_edge_zero_neg_extremes", "boundary",
        "Zero-length and signed extremes fail without poisoning state.",
        ["ADD 1 0 0 5", "ADD 2 -1 10 5", "ADD 3 10 -1 5",
         "ADD 4 0 10 -1", "ADD 5 0 10 10001", "QUERY 4 4",
         "QUERY -1 10", "RANK 0", "DELETE -1",
         "ADD 6 0 20 900", "UPDATE 6 -5 30 10", "DELETE 6",
         "UNDO", "QUERY 0 20", "STATS"],
    ))
    manifest.append(emit(
        "14_edge_single_and_ties", "boundary",
        "A single event and identical full keys remain stable.",
        ["ADD 1 7 8 42", "RANK 1", "RANK 9", "QUERY 7 8",
         "STATS", "ADD 2 7 8 42", "ADD 3 7 8 42", "RANK 3",
         "QUERY 7 8"],
    ))
    manifest.append(emit(
        "15_edge_touching_intervals", "boundary",
        "Touching intervals merge for coverage but do not overlap.",
        ["ADD 1 0 100 1", "ADD 2 100 200 2", "ADD 3 200 300 3",
         "ADD 4 50 70 4", "QUERY 100 200", "STATS", "UNDO", "STATS"],
    ))
    manifest.append(emit(
        "16_cf_early_exits", "control_flow",
        "Bad arity and unknown commands fail before later commands run.",
        ["ADD 1 0 10 5 6", "FOO", "QUIT", "ADD 2 0 10 5", "STATS"],
    ))
    manifest.append(emit(
        "17_cf_loop_continue_break", "control_flow",
        "Alternating selects, empty scans and oversized rank requests.",
        ["ADD 1 0 5 9", "ADD 2 5 10 8", "QUERY 0 0", "QUERY 0 5",
         "", "QUERY 5 10", "RANK 100", "UNKNOWN", "QUERY 10 20",
         "STATS", "DELETE 1", "QUERY 0 5", "RANK 1"],
    ))
    manifest.append(emit(
        "18_err_syntax_args", "error_handling",
        "Missing and excess tokens produce syntax errors, then recover.",
        ["ADD", "ADD 1 0 10", "ADD 1 0 10 5 9", "UPDATE 1 0 10",
         "DELETE", "QUERY 0", "RANK", "STATS 1", "NOPE",
         "ADD 1 0 100 50", "QUERY 0 100"],
    ))
    manifest.append(emit(
        "19_err_domain_recovery", "error_handling",
        "Domain violations and invalid ranges are followed by valid CRUD.",
        ["ADD 0 0 10 5", "ADD 1 -1 10 5", "ADD 2 10 10 5",
         "ADD 3 0 1000001 5", "ADD 4 0 10 10001", "QUERY 5 5",
         "QUERY -1 10", "RANK 0", "RANK -2", "DELETE -1",
         "ADD 5 0 20 900", "UPDATE 5 -5 30 10", "DELETE 5",
         "UNDO", "QUERY 0 25", "STATS"],
    ))
    manifest.append(emit(
        "20_err_undo_empty", "error_handling",
        "Undo on an empty history reports an error and later works.",
        ["UNDO", "UNDO", "ADD 1 10 20 7", "UNDO", "UNDO",
         "QUERY 0 100", "STATS"],
    ))

    scale = ["ADD %d %d %d %d" % (i, i * 10, i * 10 + 20 + i % 30, i % 10001)
             for i in range(1, 101)]
    for cycle in range(80):
        ident = 1 + (cycle * 7) % 100
        start, end, score = timeline(cycle)
        scale.append("UPDATE %d %d %d %d" % (ident, start, end, score))
        victim = 1 + (cycle * 11) % 100
        scale.append("DELETE %d" % victim)
        scale.append("UNDO")
        low = RNG.randrange(0, 950000)
        scale.append("QUERY %d %d" % (low, min(1000000, low + 50000)))
        scale.append("RANK %d" % (100 + cycle))
        scale.append("ADD %d %d %d %d" % (1000 + cycle, start, end, score))
        if cycle % 4 == 0:
            scale.append("STATS")
    manifest.append(emit(
        "21_stress_scale", "stress",
        "Six hundred deterministic commands stress CRUD, scans and undo.",
        scale,
    ))

    churn = ["ADD %d %d %d %d" % (i, i * 5, i * 5 + 100, i * 7)
             for i in range(1, 21)]
    for cycle in range(80):
        ident = 100 + cycle
        start, end, score = timeline(cycle + 100)
        churn.append("ADD %d %d %d %d" % (ident, start, end, score))
        churn.append("UPDATE %d %d %d %d" % (ident, start + 1, max(end, start + 2), score))
        churn.append("DELETE %d" % ident)
        churn.append("UNDO")
        low = RNG.randrange(0, 800000)
        churn.append("QUERY %d %d" % (low, low + 100000))
        churn.append("RANK %d" % (1 + cycle % 25))
        churn.append("STATS")
        old = 1 + cycle % 20
        churn.append("UPDATE %d %d %d %d" % (old, cycle, max(cycle + 1, 0) + 50, cycle * 3))
    churn.extend(["QUERY 0 1000000", "RANK 10", "STATS"])
    manifest.append(emit(
        "22_stress_adversarial_churn", "stress",
        "Interleaved add, update, delete, undo, query, rank and stats.",
        churn,
    ))
    return manifest


def main():
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p204_videomotion",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
