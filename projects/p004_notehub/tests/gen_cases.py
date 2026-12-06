"""Deterministic semantic-preservation cases for p004_notehub."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
RNG = random.Random(2026)


def join(lines):
    return "\n".join(lines) + "\n"


def note(ident, title, lang, topic, score, lines):
    return f"ADD {ident} {title} {lang} {topic} {score} {lines}"


def build_manual():
    cases = []
    cases.append(("01_smoke_basic", "smoke",
                  "Add, inspect, and rank a minimal notebook.",
                  join([note("n1", "arrays", "py", "algo", 80, 40),
                        "STATS", "TOP 2 *", "QUIT"])))
    cases.append(("02_smoke_workflow", "smoke",
                  "CRUD followed by stats and an undo.",
                  join([note("a", "heap", "cpp", "algo", 55, 90),
                        note("b", "hooks", "js", "web", 72, 55),
                        "UPDATE b 90 70", "DEL a", "UNDO",
                        "QUERY * * 0 100", "STATS"])))
    cases.append(("03_func_add_update", "functional",
                  "Repeated updates preserve the latest score and line count.",
                  join([note("core", "parser", "py", "compiler", 61, 120),
                        note("gui", "canvas", "js", "render", 61, 80),
                        "UPDATE core 85 200", "UPDATE core 85 90",
                        "UPDATE core 0 1", "QUERY * * 0 100", "STATS"])))
    cases.append(("04_func_query_filters", "functional",
                  "Every predicate combination, including two wildcards.",
                  join([note("a", "lexer", "py", "compiler", 10, 20),
                        note("b", "lexer", "js", "compiler", 50, 30),
                        note("c", "lexer", "cpp", "compiler", 90, 40),
                        note("d", "server", "py", "web", 50, 25),
                        note("e", "server", "c", "web", 100, 35),
                        "QUERY * * 0 100",
                        "QUERY py * 10 50",
                        "QUERY * compiler 50 99",
                        "QUERY js compiler 50 50",
                        "QUERY c web 90 100",
                        "QUERY go * 0 100"])))
    cases.append(("05_func_ranking_ties", "functional",
                  "Tie-break score, then lines, then lexical id.",
                  join([note("z", "a", "py", "t", 80, 10),
                        note("a", "b", "py", "t", 80, 30),
                        note("m", "c", "py", "t", 80, 30),
                        note("q", "d", "py", "t", 70, 99),
                        "TOP 4 *", "TOP 2 py", "TOP 5 js"])))
    cases.append(("06_func_undo_delete", "functional",
                  "Delete and add inverses are replayed in LIFO order.",
                  join([note("keep", "cache", "c", "perf", 44, 12),
                        note("gone", "queue", "cpp", "algo", 77, 33),
                        "DEL gone", "UNDO", "QUERY * * 0 100",
                        "DEL keep", "ADD fresh tmp py misc 1 1",
                        "UNDO", "UNDO", "STATS"])))
    cases.append(("07_func_batch_clamp", "functional",
                  "Bulk score movement clamps at both integer boundaries.",
                  join([note("p1", "one", "py", "batch", 5, 10),
                        note("p2", "two", "py", "batch", 95, 20),
                        note("p3", "three", "py", "batch", 60, 30),
                        note("j1", "four", "js", "batch", 50, 40),
                        "BATCH py -12", "QUERY py batch 0 100",
                        "UNDO", "BATCH py 100", "TOP 3 py",
                        "BATCH js -100", "STATS"])))
    cases.append(("08_func_stats_median", "functional",
                  "Odd and even medians use exact floor arithmetic.",
                  join([note("s1", "m1", "go", "stat", 10, 5),
                        note("s2", "m2", "go", "stat", 20, 7),
                        note("s3", "m3", "go", "stat", 90, 11),
                        "STATS",
                        note("s4", "m4", "rust", "stat", 31, 9),
                        "STATS", "TOP 2 *", "DEL s3", "STATS"])))
    cases.append(("09_func_cross_state", "functional",
                  "Batch, edit, undo, and queries share one state machine.",
                  join([note("x", "alpha", "java", "io", 20, 50),
                        note("y", "beta", "java", "io", 40, 50),
                        note("z", "gamma", "ts", "web", 60, 50),
                        "BATCH java 15", "UPDATE y 100 1",
                        "UNDO", "QUERY java io 0 100",
                        "UNDO", "TOP 3 *", "STATS"])))
    cases.append(("10_func_priority_sort", "functional",
                  "Top-K ordering remains stable under equal keys.",
                  join([note("b2", "same", "cpp", "sort", 75, 40),
                        note("a2", "same", "cpp", "sort", 75, 40),
                        note("c2", "same", "cpp", "sort", 75, 80),
                        note("d2", "same", "cpp", "sort", 75, 80),
                        note("e2", "lower", "cpp", "sort", 74, 900),
                        "TOP 3 cpp", "TOP 5 *", "UPDATE e2 75 40",
                        "TOP 5 cpp"])))
    cases.append(("11_func_undo_batch_replay", "functional",
                  "Nested bulk changes unwind one atomic transaction at a time.",
                  join([note("u1", "a", "py", "undo", 10, 1),
                        note("u2", "b", "py", "undo", 50, 2),
                        note("u3", "c", "py", "undo", 90, 3),
                        "BATCH py 20", "BATCH py -100",
                        "UNDO", "TOP 3 *", "UNDO", "STATS",
                        "BATCH java 30", "UNDO"])))
    cases.append(("12_func_wildcard_matrix", "functional",
                  "Wildcards interact with exact topics and score ranges.",
                  join([note("w1", "a", "c", "core", 0, 2),
                        note("w2", "b", "c", "edge", 0, 2),
                        note("w3", "c", "cpp", "core", 50, 3),
                        note("w4", "d", "cpp", "edge", 100, 4),
                        "QUERY c * 0 0", "QUERY * core 0 100",
                        "QUERY * * 50 50", "QUERY * * 100 100",
                        "TOP 2 *"])))
    return cases


def build_edges():
    return [
        ("13_edge_empty", "boundary",
         "Whitespace-only input produces no output.",
         "   \n\t\n  \n"),
        ("14_edge_thresholds", "boundary",
         "Inclusive query bounds and batch delta extremes.",
         join([note("lo", "zero", "c", "edge", 0, 1),
               note("mid", "half", "c", "edge", 50, 2),
               note("hi", "full", "c", "edge", 100, 3),
               "QUERY * * 0 0", "QUERY * * 50 50",
               "QUERY * * 100 100", "QUERY * * 51 49",
               "BATCH c -100", "TOP 1 *", "UNDO", "STATS"])),
        ("15_edge_zero_neg_extremes", "boundary",
         "Zero scores and signed deltas never divide negative values.",
         join([note("z0", "zero", "rust", "neg", 0, 1),
               "BATCH rust -1", "BATCH rust -100",
               "UPDATE z0 -1 1", "UPDATE z0 101 1",
               "UPDATE z0 0 0", "QUERY rust neg 0 0",
               "TOP 1 rust", "STATS"])),
        ("16_edge_single_and_ties", "boundary",
         "One note exercises every singular and repeated tie path.",
         join([note("only", "single", "go", "tie", 50, 7),
               "TOP 1 *", "TOP 3 *", "QUERY * * 50 50",
               "BATCH go 0", "UNDO", "STATS"])),
    ]


def build_control():
    return [
        ("17_cf_early_exits", "control_flow",
         "Guard failures alternate with valid commands and recovery.",
         join(["ADD", "ADD a", "ADD a t py topic x 5",
               "UPDATE a 1 2", "DEL missing", "UNDO",
               note("a", "t", "py", "topic", 5, 9),
               "ADD a dup py topic 5 9", "QUERY zz * 0 100",
               "QUERY * * 5 5", "UNDO", "STATS"])),
        ("18_cf_loop_continue_break", "control_flow",
         "Filter scans must skip non-matches and stop at the K boundary.",
         join([note("a", "one", "py", "odd", 10, 1),
               note("b", "two", "js", "even", 20, 2),
               note("c", "three", "py", "odd", 30, 3),
               note("d", "four", "js", "even", 40, 4),
               note("e", "five", "py", "odd", 50, 5),
               "QUERY py odd 0 100", "TOP 2 py",
               "QUERY js even 20 40", "TOP 1 *",
               "BATCH js 1", "TOP 2 js", "UNDO"])),
    ]


def build_errors():
    return [
        ("19_err_syntax_args", "error_handling",
         "Bad arity, unknown verbs, and malformed tokens keep the loop alive.",
         join(["ADD", "UPDATE", "DEL", "BATCH", "UNDO extra",
               "QUERY a b c", "TOP 0 *", "TOP 101 *", "STATS extra",
               "WAT x", "ADD a! t py topic 1 1",
               "ADD ok good py topic 7 7", "STATS"])),
        ("20_err_domain_recovery", "error_handling",
         "Domain conflicts are followed by valid recovery mutations.",
         join([note("dup", "first", "py", "err", 5, 5),
               note("dup", "second", "js", "err", 5, 5),
               "UPDATE ghost 10 10", "DEL ghost",
               "QUERY * * 90 10", "BATCH nope 1", "UNDO",
               "UNDO", "UPDATE dup 100 1", "QUERY * err 0 100",
               "BATCH py 5", "UNDO", "STATS"])),
    ]


def build_stress():
    lines_a = []
    for i in range(120):
        lang = ("py", "js", "cpp", "c", "go", "java", "rust", "ts")[i % 8]
        score = (i * 37 + 11) % 101
        lines = (i * 29 + 13) % 900 + 1
        lines_a.append(note(f"n{i:03d}", f"topic{i % 19}", lang,
                            f"proj{i % 13}", score, lines))
    for i in range(120, 180):
        base = i % 120
        lines_a.append(f"UPDATE n{base:03d} {(i * 17) % 101} {(i * 31) % 800 + 1}")
    for i in range(20):
        lines_a.append(f"BATCH {('py', 'js', 'cpp', 'c')[i % 4]} {i - 10}")
        if i % 4 == 3:
            lines_a.append("UNDO")
    for i in range(150):
        lang = ("*", "py", "js", "cpp", "c")[i % 5]
        low = (i * 7) % 60
        high = low + (i % 41)
        if high > 100:
            high = 100
        lines_a.append(f"QUERY {lang} * {low} {high}")
    for i in range(80):
        lines_a.append(f"TOP {i % 10 + 1} {('*', 'py', 'cpp')[i % 3]}")
    for i in range(25):
        lines_a.append("STATS")
    while len(lines_a) < 650:
        idx = len(lines_a) % 120
        lines_a.append(f"DEL n{idx:03d}")
        lines_a.append(f"ADD r{len(lines_a):03d} restore py misc "
                       f"{len(lines_a) % 101} {len(lines_a) % 50 + 1}")
    lines_a.append("QUIT")

    churn = []
    live = []
    for i in range(240):
        ident = f"c{i:03d}"
        live.append(ident)
        churn.append(note(ident, f"t{i % 7}", ("py", "js", "cpp", "c")[i % 4],
                          f"g{i % 5}", (i * 23) % 101, (i * 9) % 300 + 1))
        if i % 3 == 0:
            target = live[RNG.randrange(len(live))]
            churn.append(f"UPDATE {target} {(i * 13) % 101} {(i * 5) % 250 + 1}")
        if i % 4 == 0 and len(live) > 10:
            target = live[RNG.randrange(len(live))]
            churn.append(f"DEL {target}")
        if i % 5 == 0:
            churn.append("UNDO")
        if i % 6 == 0:
            churn.append(f"QUERY {('*', 'py', 'js')[i % 3]} * {i % 50} 100")
        if i % 7 == 0:
            churn.append(f"TOP {i % 8 + 1} *")
        if i % 11 == 0:
            churn.append(f"BATCH {('py', 'cpp')[i % 2]} {i % 21 - 10}")
        if i % 13 == 0:
            churn.append(f"UNDO")
        if i % 17 == 0:
            churn.append("STATS")
    while len(churn) < 700:
        ident = f"x{len(churn):03d}"
        churn.append(note(ident, "churn", "py", "mix",
                          len(churn) % 101, len(churn) % 40 + 1))
        if len(churn) % 3 == 0:
            churn.append("UNDO")
    churn.append("QUIT")
    return [
        ("21_stress_scale", "stress",
         "Large deterministic mixed workload over hundreds of notes.",
         join(lines_a)),
        ("22_stress_adversarial_churn", "stress",
         "Interleaved creates, deletes, edits, undo, batch, and queries.",
         join(churn))]


def main():
    out_dir = ROOT / "cases"
    out_dir.mkdir(parents=True, exist_ok=True)
    all_cases = build_manual() + build_edges() + build_control() + build_errors()
    all_cases += build_stress()
    manifest_cases = []
    for ident, tag, description, payload in all_cases:
        in_name = f"cases/{ident}.in"
        out_name = f"cases/{ident}.out"
        (ROOT / in_name).write_text(payload, encoding="utf-8")
        timeout = 4000 if tag == "stress" else 2000
        manifest_cases.append({
            "id": ident,
            "tag": tag,
            "in_file": in_name,
            "out_file": out_name,
            "expected_exit_code": 0,
            "timeout_ms": timeout,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p004_notehub",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                        encoding="utf-8")
    print(f"wrote {len(manifest_cases)} cases")


if __name__ == "__main__":
    main()
