"""Deterministic case generator for the Office Task Efficiency Tracker.

Writes tests/cases/*.in and tests/manifest.json. Seed is fixed at 7777 so the
stress fixtures are reproducible byte for byte.
"""
import json
import os
import random

SEED = 7777
HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
CATS = ("DEEP", "MEET", "ADMIN", "REVIEW", "OPS")


def blank(rng):
    """Occasionally inject a blank line to exercise the skip rule."""
    return "" if rng.randrange(100) < 8 else None


def emit(name, tag, lines, description, rng):
    """Materialise one fixture and its manifest entry."""
    body = []
    for line in lines:
        filler = blank(rng)
        if filler is not None:
            body.append(filler)
        body.append(line)
    body.append("EXIT")
    text = "\n".join(body) + "\n"
    with open(os.path.join(CASES_DIR, name + ".in"), "w", encoding="utf-8") as fh:
        fh.write(text)
    return {
        "id": name,
        "tag": tag,
        "in_file": "cases/%s.in" % name,
        "out_file": "cases/%s.out" % name,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def build_explicit(rng):
    """Hand-written semantic fixtures covering every command branch."""
    cases = []
    cases.append(emit("01_smoke_basic", "smoke", [
        "ADD id=t1 cat=DEEP est=90 due=12",
        "ADD id=t2 cat=MEET est=30 due=4",
        "LOG id=t1 min=45 focus=8500",
        "FILTER",
        "REPORT",
    ], "Two tasks, one log, listing and rollup", rng))

    cases.append(emit("02_smoke_workflow", "smoke", [
        "ADD id=a cat=ADMIN est=40 due=10",
        "LOG id=a min=25 focus=9000",
        "DONE id=a",
        "ADD id=b cat=REVIEW est=60 due=20",
        "LOG id=b min=80 focus=6000",
        "FILTER sort=eff",
        "REPORT",
        "ROLLBACK n=1",
        "FILTER",
    ], "Full add/log/done/query/rollback workflow", rng))

    cases.append(emit("03_func_add_dup", "functional", [
        "ADD id=x1 cat=DEEP est=50 due=9",
        "ADD id=x1 cat=OPS est=50 due=9",
        "ADD id=x2 cat=ops est=20 due=2",
        "ADD id=x3 cat=OPS est=20 due=2",
        "FILTER cat=OPS sort=id",
    ], "Duplicate add then continued valid inserts", rng))

    cases.append(emit("04_func_log_focus", "functional", [
        "ADD id=m1 cat=MEET est=60 due=30",
        "LOG id=m1 min=10 focus=10000",
        "LOG id=m1 min=10",
        "LOG id=m1 min=10 focus=0",
        "LOG id=m1 min=1 focus=5000",
        "FILTER id=m1",
    ], "Focus weighting average across four log entries", rng))

    cases.append(emit("05_func_done_score", "functional", [
        "ADD id=s1 cat=DEEP est=100 due=100",
        "LOG id=s1 min=50 focus=10000",
        "DONE id=s1",
        "ADD id=s2 cat=DEEP est=100 due=1",
        "LOG id=s2 min=50 focus=10000",
        "DONE id=s2",
        "ADD id=s3 cat=DEEP est=10 due=9",
        "LOG id=s3 min=100 focus=2000",
        "DONE id=s3",
        "FILTER sort=eff",
    ], "On-time, late and overspent score branches", rng))

    cases.append(emit("06_func_filter_sort", "functional", [
        "ADD id=f1 cat=ADMIN est=30 due=8",
        "ADD id=f2 cat=DEEP est=30 due=5",
        "ADD id=f3 cat=DEEP est=90 due=5",
        "LOG id=f1 min=20 focus=7000",
        "LOG id=f2 min=20 focus=7000",
        "LOG id=f3 min=60 focus=7000",
        "DONE id=f2",
        "FILTER sort=eff",
        "FILTER sort=spent",
        "FILTER sort=due",
        "FILTER sort=id k=2",
    ], "All four ordering modes plus top-K cut", rng))

    cases.append(emit("07_func_filter_predicates", "functional", [
        "ADD id=p1 cat=REVIEW est=45 due=6",
        "ADD id=p2 cat=REVIEW est=45 due=6",
        "ADD id=p3 cat=OPS est=45 due=6",
        "LOG id=p1 min=30 focus=8000",
        "DONE id=p1",
        "FILTER cat=REVIEW",
        "FILTER status=done",
        "FILTER status=open cat=REVIEW sort=due",
        "FILTER id=p3",
    ], "Category, status and single-id predicates", rng))

    cases.append(emit("08_func_report_rollup", "functional", [
        "ADD id=r1 cat=DEEP est=80 due=10",
        "ADD id=r2 cat=DEEP est=20 due=20",
        "ADD id=r3 cat=MEET est=60 due=6",
        "ADD id=r4 cat=ADMIN est=30 due=8",
        "LOG id=r1 min=50 focus=9000",
        "LOG id=r2 min=40 focus=3000",
        "LOG id=r3 min=70 focus=6000",
        "LOG id=r4 min=25 focus=10000",
        "DONE id=r1",
        "DONE id=r2",
        "DONE id=r3",
        "REPORT",
    ], "Cross-category global report with per-cat breakdown", rng))

    cases.append(emit("09_func_rollback_chain", "functional", [
        "ADD id=c1 cat=DEEP est=40 due=4",
        "LOG id=c1 min=20 focus=9000",
        "DONE id=c1",
        "ROLLBACK n=1",
        "FILTER id=c1",
        "ROLLBACK n=2",
        "FILTER id=c1",
        "LOG id=c1 min=35 focus=10000",
        "DONE id=c1",
        "FILTER id=c1",
    ], "Repeated multi-step rollback then re-apply", rng))

    cases.append(emit("10_func_cross_state", "functional", [
        "ADD id=z1 cat=OPS est=25 due=7",
        "LOG id=z1 min=15 focus=8000",
        "REMOVE id=z1",
        "FILTER",
        "ADD id=z1 cat=OPS est=25 due=7",
        "ROLLBACK n=1",
        "FILTER",
        "ROLLBACK n=4",
        "FILTER",
    ], "Remove, re-add and deep rollback over four mutations", rng))

    cases.append(emit("11_edge_empty", "boundary", [
        "",
        "FILTER",
        "REPORT",
        "REPORT cat=DEEP",
        "",
    ], "Empty registry queries and empty report", rng))

    cases.append(emit("12_edge_thresholds", "boundary", [
        "ADD id=e1 cat=DEEP est=100 due=3",
        "LOG id=e1 min=1 focus=0",
        "DONE id=e1",
        "ADD id=e2 cat=DEEP est=100 due=3",
        "LOG id=e2 min=100 focus=0",
        "DONE id=e2",
        "ADD id=e3 cat=DEEP est=50 due=3",
        "LOG id=e3 min=99 focus=10000",
        "DONE id=e3",
        "ADD id=e4 cat=DEEP est=50 due=3",
        "LOG id=e4 min=101 focus=10000",
        "DONE id=e4",
        "FILTER sort=eff k=1",
    ], "Exact boundaries around 4000 score and 2x overspend", rng))

    cases.append(emit("13_edge_zero_neg_extremes", "boundary", [
        "ADD id=n1 cat=MEET est=0 due=0",
        "ADD id=n2 cat=MEET est=100000 due=100000",
        "ADD id=n3 cat=MEET est=-5 due=9",
        "ADD id=n4 cat=MEET est=100001 due=9",
        "LOG id=n1 min=0",
        "LOG id=n1 min=1 focus=10000",
        "DONE id=n1",
        "ROLLBACK n=0",
        "ROLLBACK n=99999",
    ], "Zero, negative and maximum integer extremes", rng))

    cases.append(emit("14_edge_single_and_ties", "boundary", [
        "ADD id=q3 cat=REVIEW est=60 due=3",
        "ADD id=q1 cat=REVIEW est=60 due=3",
        "ADD id=q2 cat=REVIEW est=60 due=3",
        "LOG id=q3 min=30 focus=8000",
        "LOG id=q1 min=30 focus=8000",
        "LOG id=q2 min=35 focus=8000",
        "DONE id=q3",
        "DONE id=q1",
        "DONE id=q2",
        "FILTER sort=eff k=2",
        "FILTER sort=spent",
    ], "Identical scores resolved by spent then id", rng))

    cases.append(emit("15_cf_early_exits", "control_flow", [
        "ADD id=k1 cat=DEEP est=20 due=2",
        "LOG id=k1 min=10 focus=9000",
        "FILTER",
        "EXIT",
        "ADD id=k2 cat=DEEP est=20 due=2",
        "REPORT",
    ], "EXIT terminates the loop before trailing commands", rng))

    cases.append(emit("16_cf_loop_continue_break", "control_flow", [
        "",
        "ADD id=g1 cat=OPS est=70 due=5",
        "BOGUS",
        "",
        "LOG id=g1 min=5 focus=1000",
        "LOG id=g1 min=5 focus=10000",
        "LOG id=g1 min=5 focus=10000",
        "DONE id=g1",
        "FILTER status=done sort=spent",
        "REPORT cat=OPS",
        "QUIT",
        "FILTER",
    ], "Blank-line skips, error interleaving and QUIT", rng))

    cases.append(emit("17_err_syntax_args", "error_handling", [
        "ADD id=a1 cat=DEEP est=10",
        "ADD id=a1 cat=DEEP est=10 due=2 extra=1",
        "ADD id=a1 cat=UNKNOWN est=10 due=2",
        "ADD id=bad!id cat=DEEP est=10 due=2",
        "ADD id=a1 cat=DEEP est=abc due=2",
        "LOG id=a1 min=30 focus=20000",
        "ROLLBACK n=x",
        "FILTER sort=magic",
        "FILTER status=weird",
        "HELP",
        "ADD id=a1 cat=DEEP est=10 due=2",
        "LOG id=a1 min=5",
    ], "Malformed tokens, args, bounds and unknown command", rng))

    cases.append(emit("18_err_domain_recovery", "error_handling", [
        "LOG id=ghost min=10",
        "DONE id=ghost",
        "REMOVE id=ghost",
        "ROLLBACK n=1",
        "ADD id=d1 cat=MEET est=30 due=4",
        "LOG id=d1 min=10 focus=9000",
        "DONE id=d1",
        "LOG id=d1 min=10",
        "DONE id=d1",
        "REMOVE id=d1",
        "REMOVE id=d1",
        "ADD id=d1 cat=MEET est=30 due=4",
        "LOG id=d1 min=20 focus=8000",
        "REPORT",
        "ROLLBACK n=3",
        "FILTER",
    ], "Domain errors followed by valid recovery commands", rng))

    return cases


def build_stress(rng):
    """Two generated high-volume fixtures."""
    ids = ["s%03d" % i for i in range(120)]
    lines = []
    live = []
    for i in range(220):
        tid = ids[i % len(ids)]
        if tid not in live:
            lines.append("ADD id=%s cat=%s est=%d due=%d"
                         % (tid, CATS[rng.randrange(len(CATS))],
                            rng.randrange(0, 900), rng.randrange(0, 400)))
            live.append(tid)
        else:
            roll = rng.randrange(3)
            if roll == 0:
                lines.append("LOG id=%s min=%d focus=%d"
                             % (tid, rng.randrange(1, 200),
                                rng.randrange(0, 10001)))
            elif roll == 1:
                lines.append("DONE id=%s" % tid)
            else:
                lines.append("FILTER sort=%s k=%d"
                             % (("id", "eff", "spent", "due")[rng.randrange(4)],
                                rng.randrange(1, 6)))
    for i in range(220, 600):
        kind = rng.randrange(100)
        tid = ids[rng.randrange(len(ids))]
        if kind < 40:
            lines.append("LOG id=%s min=%d focus=%d"
                         % (tid, rng.randrange(1, 120),
                            rng.randrange(0, 10001)))
        elif kind < 60:
            lines.append("DONE id=%s" % tid)
        elif kind < 72:
            lines.append("FILTER cat=%s status=%s sort=%s k=%d"
                         % (CATS[rng.randrange(len(CATS))],
                            ("open", "done", "all")[rng.randrange(3)],
                            ("id", "eff", "spent", "due")[rng.randrange(4)],
                            rng.randrange(1, 8)))
        elif kind < 82:
            lines.append("REPORT")
        elif kind < 90:
            lines.append("REMOVE id=%s" % tid)
        elif kind < 96:
            lines.append("ROLLBACK n=%d" % rng.randrange(1, 5))
        else:
            lines.append("ADD id=%s cat=%s est=%d due=%d"
                         % (tid, CATS[rng.randrange(len(CATS))],
                            rng.randrange(0, 600), rng.randrange(0, 300)))
    stress_scale = emit("19_stress_scale", "stress", lines,
                        "600 deterministic commands over 120 task ids", rng)

    churn = []
    for i in range(60):
        tid = "h%02d" % (i % 12)
        churn.append("ADD id=%s cat=%s est=%d due=%d"
                     % (tid, CATS[i % len(CATS)], 10 + i,
                        5 + (i % 7)))
        churn.append("LOG id=%s min=%d focus=%d"
                     % (tid, 1 + (i % 40), (i * 137) % 10001))
        churn.append("DONE id=%s" % tid)
        churn.append("ROLLBACK n=%d" % (1 + (i % 3)))
        churn.append("FILTER sort=eff k=%d" % (1 + (i % 4)))
        churn.append("REPORT cat=%s" % CATS[i % len(CATS)])
    churn.append("FILTER")
    churn.append("ROLLBACK n=64")
    churn.append("REMOVE id=h00")
    churn.append("ROLLBACK n=2")
    churn.append("FILTER sort=id")
    stress_churn = emit("20_stress_adversarial_churn", "stress", churn,
                        "Interleaved create/log/done/rollback/query cycles",
                        rng)
    return [stress_scale, stress_churn]


def main():
    """Generate fixtures and the manifest."""
    rng = random.Random(SEED)
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = build_explicit(rng) + build_stress(rng)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p228_office_task_efficiency_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2, sort_keys=False)
        fh.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
