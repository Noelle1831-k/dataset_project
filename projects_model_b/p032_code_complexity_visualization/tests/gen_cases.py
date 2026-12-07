#!/usr/bin/env python3
"""Deterministic generator for the Model-B complexity CLI case suite."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
rng = random.Random(7777)
manifest_cases = []


def reg(ident, lang, loc, cyclo, depth, dup):
    return (f"REGISTER id={ident} lang={lang} loc={loc} "
            f"cyclo={cyclo} depth={depth} dup={dup}")


def upd(ident, **fields):
    tail = " ".join(f"{key}={value}" for key, value in fields.items())
    return f"UPDATE id={ident} {tail}".rstrip()


def write_case(case_id, tag, description, lines):
    """Write one input file and append its manifest entry."""
    path = CASES / f"{case_id}.in"
    path.write_text("\n".join(lines).rstrip("\n") + "\n", encoding="utf-8")
    manifest_cases.append({
        "id": case_id, "tag": tag, "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description})


def build_regular_cases():
    write_case("01_smoke_basic", "smoke", "Register two snippets and inspect risk.",
               [reg("alpha", "py", 100, 8, 3, 5),
                reg("beta", "js", 220, 20, 7, 40),
                "FILTER sort=risk order=desc limit=1", "REPORT", "EXIT"])
    write_case("02_smoke_workflow", "smoke", "Update, rank, undo and report.",
               [reg("core", "cpp", 180, 16, 6, 12),
                upd("core", loc=150, cyclo=12, depth=4),
                "LEADERBOARD metric=risk top=3", "ROLLBACK steps=1",
                "FILTER sort=id", "REPORT", "QUIT"])
    write_case("03_func_register_inspect", "functional",
               "All four languages and full listing.",
               [reg("lexer", "c", 90, 6, 2, 3),
                reg("parser", "cpp", 210, 18, 5, 20),
                reg("render", "js", 55, 4, 1, 0),
                reg("model", "py", 12, 1, 0, 0),
                "FILTER sort=id", "FILTER lang=py", "REPORT"])
    write_case("04_func_partial_update", "functional",
               "Single-field updates preserve unmentioned metrics.",
               [reg("alpha", "py", 40, 2, 1, 2),
                upd("alpha", depth=4), upd("alpha", cyclo=7, dup=15, loc=120),
                upd("alpha", loc=80), "FILTER sort=id", "REPORT"])
    write_case("05_func_remove_restore", "functional",
               "Remove a snippet and recover it through rollback.",
               [reg("archive", "c", 300, 24, 8, 90),
                reg("temp", "js", 60, 3, 1, 1),
                upd("archive", loc=260, cyclo=18),
                "REMOVE id=archive", "FILTER sort=id", "REPORT",
                "ROLLBACK steps=1", "FILTER grade=CRITICAL", "REPORT"])
    write_case("06_func_rollback_chain", "functional",
               "Reverse a three-entry mutation chain.",
               [reg("a", "py", 50, 4, 1, 0), reg("b", "js", 70, 8, 3, 4),
                reg("c", "c", 110, 10, 4, 8), upd("a", depth=5, cyclo=9),
                "REMOVE id=b", upd("c", loc=90, dup=30),
                "ROLLBACK steps=3", "FILTER sort=id", "REMOVE id=a",
                "REMOVE id=missing", "REPORT"])
    write_case("07_func_filter_ranges", "functional",
               "Compose range, language and grade predicates.",
               [reg("one", "py", 80, 6, 2, 4), reg("two", "cpp", 160, 14, 6, 18),
                reg("three", "js", 240, 22, 8, 40), reg("four", "c", 120, 9, 3, 6),
                reg("five", "cpp", 200, 17, 7, 25), reg("six", "py", 60, 3, 0, 0),
                "FILTER risk_min=4000 risk_max=9000 sort=risk order=desc",
                "FILTER lang=cpp grade=HIGH order=asc",
                "FILTER sort=cyclo order=desc limit=2",
                "FILTER depth_min=5 dup_max=30"])
    write_case("08_func_sort_ties", "functional",
               "Primary sorting always falls back to ascending id.",
               [reg("zeta", "c", 60, 8, 3, 6), reg("alpha", "py", 60, 8, 3, 6),
                reg("mike", "js", 60, 8, 3, 6), reg("beta", "cpp", 60, 8, 3, 6),
                "FILTER sort=cyclo order=desc", "FILTER sort=grade order=desc",
                "FILTER sort=loc order=asc", "LEADERBOARD metric=cyclo top=4"])
    write_case("09_func_leaderboard_modes", "functional",
               "Rank by risk, depth, duplication and size.",
               [reg("a", "py", 80, 7, 2, 4), reg("b", "js", 140, 12, 5, 20),
                reg("c", "c", 220, 18, 7, 35), reg("d", "cpp", 100, 9, 1, 60),
                "LEADERBOARD metric=risk top=10 order=desc",
                "LEADERBOARD metric=depth top=2 order=asc",
                "LEADERBOARD metric=dup top=3 order=asc",
                "LEADERBOARD metric=loc top=1 order=desc"])
    write_case("10_func_report_rollup", "functional",
               "Report totals, median, p90 and grade histogram.",
               [reg("low", "py", 20, 1, 0, 0), reg("med", "js", 60, 6, 2, 4),
                reg("high", "cpp", 140, 13, 5, 20),
                reg("crit", "c", 260, 21, 8, 70),
                reg("extra", "py", 100, 9, 3, 8), "REMOVE id=extra", "REPORT"])


def build_edge_cases():
    write_case("11_edge_empty", "boundary", "Empty-store queries remain well formed.",
               ["FILTER", "FILTER lang=py", "LEADERBOARD", "REPORT"])
    write_case("12_edge_thresholds", "boundary",
               "Walk a snippet across LOW, MEDIUM, HIGH and CRITICAL bands.",
               [reg("gate", "py", 50, 7, 2, 0), reg("below", "py", 50, 7, 2, 5),
                "FILTER grade=LOW", upd("gate", dup=5),
                "FILTER grade=MEDIUM", upd("gate", cyclo=12, depth=4),
                "FILTER grade=MEDIUM", upd("gate", loc=100),
                "FILTER grade=HIGH", upd("gate", cyclo=20, depth=6),
                "FILTER grade=CRITICAL", "REPORT"])
    write_case("13_edge_zero_neg_extremes", "boundary",
               "Zero metrics, maximum values and invalid negatives.",
               [reg("tiny", "c", 1, 1, 0, 0),
                reg("huge", "cpp", 100000, 10000, 1000, 1000),
                reg("neg", "py", -1, 2, 0, 0),
                reg("bad_depth", "js", 5, 2, 1001, 0),
                reg("bad_dup", "js", 5, 2, 0, 6),
                "FILTER sort=risk order=desc", "UPDATE id=tiny loc=0",
                upd("tiny", loc=100000, cyclo=10000, depth=1000, dup=1000),
                "REPORT"])
    write_case("14_edge_single_and_ties", "boundary",
               "Single-row top-K and four-way equal primary keys.",
               [reg("solo", "py", 30, 2, 1, 0), "LEADERBOARD top=10",
                "FILTER sort=id", upd("solo", cyclo=8, depth=4), "REPORT",
                "ROLLBACK", reg("zeta", "c", 60, 8, 3, 6),
                reg("alpha", "py", 60, 8, 3, 6),
                reg("mike", "js", 60, 8, 3, 6),
                "FILTER sort=risk order=desc", "LEADERBOARD metric=risk top=3",
                "FILTER sort=grade order=desc"])


def build_control_cases():
    write_case("15_cf_early_exits", "control_flow",
               "Errors continue, then EXIT halts before later mutations.",
               [reg("kept", "py", 70, 5, 2, 3),
                upd("missing", loc=10), "FILTER limit=1", "EXIT",
                "REMOVE id=kept", "REPORT"])
    write_case("16_cf_loop_continue_break", "control_flow",
               "Blank lines and recoverable errors loop; QUIT breaks.",
               ["", reg("loop", "js", 90, 7, 3, 8), "",
                "NONSENSE", "UPDATE id=ghost loc=4", "FILTER sort=id",
                "ROLLBACK steps=5", "REPORT", "QUIT", "REMOVE id=loop"])


def build_error_cases():
    write_case("17_err_syntax_args", "error_handling",
               "Malformed pairs, bad numbers and unknown commands recover.",
               ["REGISTER", "REGISTER id=x lang=py loc=abc cyclo=2 depth=0 dup=0",
                "REGISTER id=x lang=py loc=10 cyclo=2 depth=0 dup=0 extra=1",
                "REGISTER id=a id=b lang=py loc=1 cyclo=1 depth=0 dup=0",
                "HELLO world", "FILTER wat=1", "REPORT extra=1",
                "UPDATE id=anchor", "LEADERBOARD metric=complexity",
                "ROLLBACK steps=0", "FILTER risk_min=9000 risk_max=100",
                reg("anchor", "py", 20, 2, 1, 0), "FILTER"])
    write_case("18_err_domain_recovery", "error_handling",
               "Missing ids, duplicate ids and empty rollback then recover.",
               ["UPDATE id=ghost loc=10", "REMOVE id=ghost", "ROLLBACK",
                reg("phoenix", "c", 80, 8, 3, 6),
                reg("phoenix", "js", 10, 2, 0, 0),
                upd("phoenix", cyclo=12), "UPDATE id=phoenix dup=500",
                "REMOVE id=phoenix", "UPDATE id=phoenix loc=50",
                "ROLLBACK steps=1", "FILTER sort=id", "REPORT",
                "ROLLBACK steps=2", "FILTER"])


def build_stress_cases():
    lines = []
    for index in range(120):
        loc = rng.randint(5, 500)
        lines.append(reg(f"m{index:03d}", rng.choice(("c", "cpp", "js", "py")),
                         loc, rng.randint(1, 35), rng.randint(0, 12),
                         rng.randint(0, loc)))
    for index in range(180):
        ident = f"m{rng.randrange(120):03d}"
        loc = rng.randint(1, 500)
        lines.append(upd(ident, loc=loc, cyclo=rng.randint(1, 40),
                         depth=rng.randint(0, 15), dup=rng.randint(0, loc)))
    for index in range(120):
        mode = index % 6
        if mode == 0:
            lines.append("FILTER risk_min=3000 risk_max=9500 sort=risk "
                         "order=desc limit=8")
        elif mode == 1:
            lines.append(f"LEADERBOARD metric={rng.choice(('risk', 'loc', 'cyclo', 'depth', 'dup'))} "
                         f"top={rng.randint(1, 10)} order=desc")
        elif mode == 2:
            lines.append("REPORT")
        elif mode == 3:
            lines.append(f"REMOVE id=m{(index * 7) % 120:03d}")
        elif mode == 4:
            lines.append("FILTER sort=grade order=desc limit=5")
        else:
            lines.append(f"FILTER lang={rng.choice(('c', 'cpp', 'js', 'py'))} "
                         f"sort=id limit={rng.randint(0, 6)}")
    for index in range(180):
        mode = index % 3
        if mode == 0:
            lines.append(f"ROLLBACK steps={rng.randint(1, 6)}")
        elif mode == 1:
            lines.append("FILTER depth_min=5 sort=cyclo order=desc limit=10")
        else:
            ident = f"m{rng.randrange(120):03d}"
            loc = rng.randint(1, 500)
            lines.append(upd(ident, loc=loc, cyclo=rng.randint(1, 40),
                             depth=rng.randint(0, 15), dup=rng.randint(0, loc)))
    write_case("19_stress_scale", "stress",
               "Six hundred deterministic operations over 120 snippets.", lines)

    churn = []
    for step in range(650):
        ident = f"n{step % 70:02d}"
        action = rng.randrange(100)
        loc = rng.randint(1, 400)
        if action < 35:
            churn.append(reg(ident, rng.choice(("c", "cpp", "js", "py")), loc,
                             rng.randint(1, 30), rng.randint(0, 10),
                             rng.randint(0, loc)))
        elif action < 60:
            churn.append(upd(ident, loc=loc, cyclo=rng.randint(1, 35),
                             depth=rng.randint(0, 12), dup=rng.randint(0, loc)))
        elif action < 72:
            churn.append(f"REMOVE id={ident}")
        elif action < 86:
            churn.append("FILTER risk_min=2500 sort=risk order=desc limit=4")
        elif action < 93:
            churn.append(f"LEADERBOARD metric=risk top={rng.randint(1, 7)}")
        elif action < 98:
            churn.append(f"ROLLBACK steps={rng.randint(1, 4)}")
        else:
            churn.append("REPORT")
    write_case("20_stress_adversarial_churn", "stress",
               "Interleaved create, update, remove, rollback and query cycles.",
               churn)


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    build_regular_cases()
    build_edge_cases()
    build_control_cases()
    build_error_cases()
    build_stress_cases()
    manifest = {"schema_version": "2.0",
                "task_id": "p032_code_complexity_visualization",
                "default_timeout_ms": 2000, "float_tol": None,
                "cases": manifest_cases}
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(manifest_cases)} cases")


if __name__ == "__main__":
    main()
