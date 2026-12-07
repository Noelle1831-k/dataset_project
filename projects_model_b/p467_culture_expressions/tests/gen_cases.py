"""Deterministic case generator for the Culture Expressions cohort."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES = os.path.join(ROOT, "tests", "cases")
RNG = random.Random(7777)
REGIONS = ("andes", "gulf", "sahel", "balkan", "kerala", "hokkaido")
KINDS = ("art", "music", "dance", "story")
CASES_LIST = []


def reg(ident, kind="art", region="andes", duration=40, score=5000, title="t"):
    return "REGISTER id=%s kind=%s region=%s duration=%d score=%d title=%s" % (
        ident, kind, region, duration, score, title)


def add(name, tag, lines, description, timeout=2000):
    text = "\n".join(lines).rstrip("\n") + "\n"
    in_path = os.path.join(CASES, name + ".in")
    out_path = os.path.join(CASES, name + ".out")
    with open(in_path, "w", encoding="utf-8") as handle:
        handle.write(text)
    open(out_path, "w", encoding="utf-8").close()
    CASES_LIST.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    })


def basic_cases():
    add("01_smoke_basic", "smoke", [
        reg("e001", "music", "gulf", 35, 7200, "maqam"),
        reg("e002", "dance", "sahel", 25, 6400, "sabar"),
        "FILTER region=gulf",
        "EXIT",
    ], "Two registrations and one filtered read.")
    add("02_smoke_workflow", "smoke", [
        reg("e010", "art", "andes", 55, 8100, "textile"),
        reg("e011", "story", "balkan", 90, 6900, "tale"),
        reg("e012", "music", "kerala", 45, 9100, "chenda"),
        "UPDATE id=e010 score=9600",
        "LEADERBOARD k=2",
        "REPORT",
        "QUIT",
    ], "Create, update, rank and aggregate in one session.")
    add("03_func_register", "functional", [
        reg("f101", "art", "andes", 30, 5000, "weave"),
        reg("f102", "music", "gulf", 20, 6000, "oud"),
        reg("f103", "dance", "sahel", 40, 7000, "sabar"),
        reg("f104", "story", "balkan", 50, 8000, "legend"),
        reg("f101", "art", "andes", 30, 5000, "again"),
        "REPORT",
    ], "Every kind registers; duplicate id is rejected.")
    add("04_func_update", "functional", [
        reg("f201", "art", "andes", 30, 4000, "clay"),
        "UPDATE id=f201 score=8800",
        "UPDATE id=f201 duration=180 status=archived",
        "UPDATE id=f201 score=0 status=active",
        "FILTER id_hint=ignored",
        "REPORT",
        "EXIT",
    ], "Multiple field updates and invalid filter key.")
    add("05_func_remove", "functional", [
        reg("f301", "music", "gulf", 60, 5500, "oud"),
        reg("f302", "dance", "sahel", 40, 5500, "sabar"),
        "REMOVE id=f301",
        "FILTER",
        "REMOVE id=f301",
        "REPORT",
        "EXIT",
    ], "Remove changes totals and missing removal recovers.")
    add("06_func_rollback_chain", "functional", [
        reg("f401", "art", "andes", 20, 1000, "a"),
        reg("f402", "art", "andes", 25, 2000, "b"),
        "UPDATE id=f401 score=9000",
        "REMOVE id=f402",
        "ROLLBACK n=2",
        "FILTER",
        "ROLLBACK n=1",
        "REPORT",
        "EXIT",
    ], "Nested undo restores pre-mutation snapshots.")
    add("07_func_filter", "functional", [
        reg("f501", "music", "gulf", 30, 4500, "a"),
        reg("f502", "music", "gulf", 30, 6500, "b"),
        reg("f503", "dance", "gulf", 30, 6500, "c"),
        reg("f504", "art", "sahel", 30, 8500, "d"),
        reg("f505", "story", "balkan", 30, 9500, "e"),
        "FILTER kind=music min_score=5000 max_score=7000",
        "FILTER region=gulf status=active",
        "FILTER min_score=8000 max_score=9999",
        "FILTER min_score=9000 max_score=8000",
    ], "Filter bounds, conjunctions and an inverted range.")
    add("08_func_leaderboard", "functional", [
        reg("f601", "music", "gulf", 40, 7000, "z"),
        reg("f602", "music", "sahel", 40, 7000, "y"),
        reg("f603", "music", "kerala", 40, 8500, "x"),
        reg("f604", "dance", "kerala", 40, 8500, "w"),
        "LEADERBOARD k=3",
        "LEADERBOARD k=2 kind=music",
        "LEADERBOARD k=2 region=kerala",
        "LEADERBOARD k=100",
    ], "Top-K ties resolve by ascending id and filters apply.")
    add("09_func_report", "functional", [
        reg("f701", "art", "andes", 10, 0, "a"),
        reg("f702", "music", "gulf", 20, 8999, "b"),
        reg("f703", "dance", "sahel", 30, 9000, "c"),
        reg("f704", "story", "balkan", 40, 10000, "d"),
        "REPORT",
        "FILTER min_score=9000",
    ], "Mean, even median, nearest-rank P90 and high threshold.")
    add("10_func_tie_break", "functional", [
        reg("f801", "art", "andes", 10, 5000, "aa"),
        reg("f802", "art", "andes", 10, 5000, "bb"),
        reg("f803", "art", "andes", 10, 5000, "cc"),
        reg("f804", "art", "andes", 10, 7000, "dd"),
        "LEADERBOARD k=3",
        "FILTER min_score=5000 max_score=5000",
        "REMOVE id=f801",
        "LEADERBOARD k=3",
    ], "Repeated scores force deterministic id tie-breaks.")


def boundary_cases():
    add("11_edge_empty", "boundary", [
        "",
        "FILTER",
        "LEADERBOARD k=1",
        "REPORT",
        "ROLLBACK n=1",
        "REMOVE id=none",
        "",
        "EXIT",
    ], "Empty-state queries and mutations.")
    add("12_edge_thresholds", "boundary", [
        reg("g101", "art", "andes", 1, 0, "zero"),
        reg("g102", "music", "gulf", 600, 8999, "below"),
        reg("g103", "dance", "sahel", 1, 9000, "edge"),
        reg("g104", "story", "balkan", 600, 10000, "max"),
        "FILTER min_score=0 max_score=0",
        "FILTER min_score=8999 max_score=8999",
        "FILTER min_score=9000 max_score=10000",
        "FILTER min_score=10001",
        "LEADERBOARD k=1",
        "REPORT",
    ], "Exact score and duration boundaries.")
    add("13_edge_zero_neg_extremes", "boundary", [
        reg("g201", "art", "andes", 1, 0, "zero"),
        "UPDATE id=g201 score=-1",
        "UPDATE id=g201 duration=0",
        "UPDATE id=g201 score=10001",
        "UPDATE id=g201 duration=601",
        "LEADERBOARD k=0",
        "LEADERBOARD k=101",
        "ROLLBACK n=0",
        "ROLLBACK n=257",
        "FILTER max_score=-1",
        "REPORT",
    ], "Negative, zero and over-limit numeric arguments.")
    add("14_edge_single_and_ties", "boundary", [
        reg("g301", "music", "gulf", 1, 5000, "only"),
        "LEADERBOARD",
        "LEADERBOARD k=1",
        "LEADERBOARD kind=music region=gulf",
        "UPDATE id=g301 status=archived",
        "LEADERBOARD k=1",
        "FILTER status=archived",
        "REPORT",
    ], "Single record, default K and archived visibility.")


def flow_cases():
    add("15_cf_early_exits", "control_flow", [
        reg("h101", "art", "andes", 20, 4000, "a"),
        "REPORT",
        "EXIT",
        "REPORT",
        reg("h102", "music", "gulf", 30, 5000, "never"),
    ], "EXIT terminates before trailing commands.")
    add("16_cf_loop_continue_break", "control_flow", [
        reg("h201", "music", "gulf", 30, 8100, "a"),
        "UPDATE id=missing score=3",
        reg("h202", "dance", "sahel", 30, 6200, "b"),
        "FILTER min_score=6000",
        "ROLLBACK n=1",
        "LEADERBOARD k=1",
        "REPORT",
        "QUIT",
        "FILTER",
    ], "Invalid records alternate with valid recovery paths.")


def error_cases():
    add("17_err_syntax_args", "error_handling", [
        "REGISTER id=x kind=art",
        "REGISTER id=x kind=music region=gulf duration=abc score=5",
        "REGISTER id=x kind=music region=gulf duration=10 score=5 extra=1",
        "UPDATE id=x",
        "ROLLBACK",
        "FILTER min_score=abc",
        "LEADERBOARD k=zero",
        "REPORT extra=1",
        "NOPE a=b",
        "FILTER",
    ], "Missing, malformed and unknown command arguments.")
    add("18_err_domain_recovery", "error_handling", [
        reg("k101", "art", "andes", 20, 5000, "safe"),
        "REGISTER id=k101 kind=music region=gulf duration=10 score=5",
        "UPDATE id=k999 score=9000",
        "REMOVE id=k999",
        "ROLLBACK n=1",
        reg("k102", "music", "gulf", 30, 7000, "recover"),
        "FILTER",
        "REPORT",
        "UPDATE id=k102 score=10001",
        "UPDATE id=k102 status=hidden",
        "LEADERBOARD k=2",
    ], "Domain errors do not poison subsequent commands.")


def stress_cases():
    lines = [reg("s%03d" % i, KINDS[i % 4], REGIONS[i % 6],
                 RNG.randint(1, 600), RNG.randint(0, 10000), "item%d" % i)
             for i in range(240)]
    for _ in range(120):
        ident = "s%03d" % RNG.randint(0, 239)
        field = RNG.choice(("score", "duration", "status"))
        if field == "score":
            lines.append("UPDATE id=%s score=%d" % (ident, RNG.randint(0, 10000)))
        elif field == "duration":
            lines.append("UPDATE id=%s duration=%d" % (ident, RNG.randint(1, 600)))
        else:
            lines.append("UPDATE id=%s status=%s" % (ident, RNG.choice(("active", "archived"))))
    for _ in range(80):
        lines.append("FILTER kind=%s min_score=%d" % (
            RNG.choice(KINDS), RNG.choice((0, 2500, 5000, 7500))))
    for _ in range(60):
        lines.append("LEADERBOARD k=%d%s" % (
            RNG.randint(1, 20), RNG.choice(("", " kind=music", " region=gulf"))))
    for _ in range(50):
        lines.append("REPORT")
    for _ in range(20):
        lines.append("ROLLBACK n=%d" % RNG.randint(1, 3))
    for _ in range(10):
        lines.append("REMOVE id=s%03d" % RNG.randint(0, 239))
    lines.append("EXIT")
    add("19_stress_scale", "stress", lines, "Large catalogue with mixed analytics.", 5000)

    churn = [reg("c%03d" % i, KINDS[i % 4], REGIONS[i % 6],
                RNG.randint(5, 500), RNG.randint(100, 9500), "seed%d" % i)
             for i in range(20)]
    known = ["c%03d" % i for i in range(20)]
    next_id = 20
    for cycle in range(68):
        ident = "c%03d" % next_id
        next_id += 1
        churn.append(reg(ident, RNG.choice(KINDS), RNG.choice(REGIONS),
                         RNG.randint(1, 600), RNG.randint(0, 10000), "churn%d" % cycle))
        known.append(ident)
        target = RNG.choice(known)
        churn.append("UPDATE id=%s score=%d" % (target, RNG.randint(0, 10000)))
        target = RNG.choice(known)
        churn.append("REMOVE id=%s" % target)
        churn.append("ROLLBACK n=%d" % RNG.randint(1, 3))
        churn.append("FILTER region=%s" % RNG.choice(REGIONS))
        churn.append("LEADERBOARD k=%d kind=%s" % (RNG.randint(1, 8), RNG.choice(KINDS)))
        churn.append("REPORT")
        churn.append("UPDATE id=%s status=archived" % RNG.choice(known))
        churn.append("FILTER status=archived")
        churn.append("ROLLBACK n=1")
    churn.extend(["ROLLBACK n=1", "REPORT", "EXIT"])
    add("20_stress_adversarial_churn", "stress", churn,
        "Interleaved create, update, remove, rollback and query cycles.", 5000)


def main():
    os.makedirs(CASES, exist_ok=True)
    basic_cases()
    boundary_cases()
    flow_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p467_culture_expressions",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    path = os.path.join(ROOT, "tests", "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES_LIST))


if __name__ == "__main__":
    main()
