"""Deterministic case generator for Project Monitor Model B."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
TASK_ID = "p057_project_monitor"


def write_case(case_id, tag, lines, description, timeout_ms=2000):
    """Write one input file and return its manifest record."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": timeout_ms,
        "description": description,
    }


def core_cases():
    """Build the 18 hand-authored smoke through error cases."""
    records = []
    records.append(write_case(
        "01_smoke_basic", "smoke",
        ["REGISTER alpha 100000 120", "UPDATE alpha 1500 25000",
         "REPORT", "EXIT"],
        "Register, update, and report on one project."))
    records.append(write_case(
        "02_smoke_workflow", "smoke",
        ["REGISTER apollo 500000 30", "REGISTER borealis 200000 10",
         "UPDATE apollo 4000 300000", "UPDATE borealis 2000 50000",
         "FILTER status=watch sort=risk desc=1",
         "LEADERBOARD risk 2", "ROLLBACK 1", "REPORT", "QUIT"],
        "Multi-project monitor workflow with filter, ranking, and undo."))

    records.append(write_case(
        "03_func_register_update", "functional",
        ["REGISTER atlas 400000 90", "UPDATE atlas 2500 120000",
         "UPDATE atlas 3500 80000", "FILTER sort=risk",
         "LEADERBOARD progress 1", "REPORT", "QUIT"],
        "Registration, cumulative updates, ordering, and report."))
    records.append(write_case(
        "04_func_status_sweep", "functional",
        ["REGISTER done 100000 120", "UPDATE done 10000 50000",
         "REGISTER crit 100000 5", "REGISTER watch 100000 60",
         "UPDATE watch 6000 0", "REGISTER healthy 100000 120",
         "UPDATE healthy 6000 0", "FILTER status=done",
         "FILTER status=critical", "FILTER status=watch",
         "FILTER status=healthy", "QUIT"],
        "Exact status classes for done, critical, watch, and healthy."))
    records.append(write_case(
        "05_func_filter_sort", "functional",
        ["REGISTER zeta 300000 20", "REGISTER alpha 100000 80",
         "REGISTER mid 200000 45", "UPDATE zeta 5000 50000",
         "UPDATE alpha 8000 90000", "UPDATE mid 3000 150000",
         "FILTER", "FILTER min_progress=4000",
         "FILTER max_spend=100000", "FILTER sort=spend desc=1 top=2",
         "FILTER sort=progress top=3", "FILTER status=healthy",
         "QUIT"],
        "Filter predicates, stable sorting, descending order, and top-K."))
    records.append(write_case(
        "06_func_leaderboard", "functional",
        ["REGISTER aa 100000 30", "REGISTER bb 100000 30",
         "REGISTER cc 100000 30", "UPDATE aa 7000 50000",
         "UPDATE bb 7000 50000", "UPDATE cc 3000 100000",
         "LEADERBOARD progress 3", "LEADERBOARD spend 2",
         "LEADERBOARD risk 3", "LEADERBOARD progress 10", "QUIT"],
        "Metric leaderboards including id tie-breaking and top-K."))
    records.append(write_case(
        "07_func_rollback_update", "functional",
        ["REGISTER storm 250000 15", "UPDATE storm 2000 50000",
         "UPDATE storm 3000 100000", "UPDATE storm 2000 -25000",
         "FILTER", "ROLLBACK 2", "FILTER",
         "ROLLBACK 1", "FILTER", "REPORT", "QUIT"],
        "LIFO update rollback restores exact prior images."))
    records.append(write_case(
        "08_func_rollback_remove", "functional",
        ["REGISTER kappa 120000 40", "REGISTER lambda 180000 70",
         "UPDATE kappa 1000 30000", "REMOVE kappa", "FILTER",
         "ROLLBACK 1", "FILTER", "REMOVE lambda", "ROLLBACK 2",
         "FILTER", "REPORT", "QUIT"],
        "Remove undo chains restore deleted and previously updated projects."))
    records.append(write_case(
        "09_func_report", "functional",
        ["REGISTER p1 100000 10", "REGISTER p2 200000 20",
         "REGISTER p3 300000 40", "REGISTER p4 400000 80",
         "REGISTER p5 500000 120", "UPDATE p1 1000 50000",
         "UPDATE p2 3000 100000", "UPDATE p3 5000 400000",
         "UPDATE p4 8000 100000", "UPDATE p5 10000 450000",
         "REPORT", "FILTER sort=id", "QUIT"],
        "Aggregate report with five distinct progress and risk values."))
    records.append(write_case(
        "10_func_cross_state", "functional",
        ["REGISTER core 900000 25", "REGISTER edge 50000 5",
         "UPDATE core 4500 650000", "UPDATE edge 1000 70000",
         "FILTER sort=risk desc=1", "LEADERBOARD risk 2",
         "REMOVE edge", "ROLLBACK 2", "REPORT",
         "FILTER status=critical", "LEADERBOARD spend 1", "QUIT"],
        "Cross-command state, journal replay, and after-rollback reporting."))

    records.append(write_case(
        "11_edge_empty", "boundary",
        ["", "   ", "REPORT", "FILTER", "LEADERBOARD progress 5",
         "ROLLBACK 1", "QUIT"],
        "Empty portfolio report, filter, ranking, and undo failure."))
    records.append(write_case(
        "12_edge_thresholds", "boundary",
        ["REGISTER h2 100000 120", "UPDATE h2 3002 0",
         "REGISTER w3 100000 120", "UPDATE w3 3000 0",
         "REGISTER c7 100000 5", "UPDATE c7 1000 0",
         "REGISTER c6 100000 5", "UPDATE c6 1002 0",
         "REGISTER exact 100000 120", "UPDATE exact 10000 100000",
         "FILTER status=healthy", "FILTER status=watch",
         "FILTER status=critical", "FILTER status=done", "QUIT"],
        "Risk values 3499/3500/6999/7000 and exact progress completion."))
    records.append(write_case(
        "13_edge_zero_neg_extremes", "boundary",
        ["REGISTER tiny 1 0", "UPDATE tiny -10000 -1000000000000",
         "UPDATE tiny 0 -9999", "FILTER max_spend=0",
         "UPDATE tiny 10000 999999999999",
         "UPDATE tiny -9999 -999999999999",
         "FILTER min_progress=0 sort=spend desc=1",
         "REPORT", "QUIT"],
        "Zero deltas, negative floors, minimum budget, and extreme spends."))
    records.append(write_case(
        "14_edge_single_and_ties", "boundary",
        ["REGISTER solo 100000 100", "UPDATE solo 5000 50000",
         "FILTER top=1", "LEADERBOARD spend 1", "REPORT",
         "REGISTER t2 100000 10", "REGISTER t1 100000 10",
         "UPDATE t1 2000 20000", "UPDATE t2 2000 20000",
         "FILTER sort=progress", "FILTER sort=risk desc=1",
         "LEADERBOARD risk 3", "QUIT"],
        "Single-record report and exact ties across filter and ranking."))

    records.append(write_case(
        "15_cf_early_exits", "control_flow",
        ["REGISTER early 100000 50", "EXIT",
         "UPDATE early 9999 0", "REPORT"],
        "EXIT stops immediately without processing trailing commands."))
    records.append(write_case(
        "16_cf_guard_continue", "control_flow",
        ["REGISTER guard 100000 15", "UPDATE guard 0 0",
         "UPDATE missing 1 1", "FILTER min_progress=0 max_spend=0",
         "FILTER status=does_not_exist",
         "ROLLBACK 99", "UPDATE guard 10000 100000",
         "ROLLBACK 1", "FILTER status=healthy", "REPORT", "QUIT"],
        "Guard clauses, validation short-circuits, and continued recovery."))

    records.append(write_case(
        "17_err_syntax_args", "error_handling",
        ["WIBBLE", "REGISTER", "REGISTER onlyid 100", "REGISTER bad!id 100 2",
         "REGISTER p 12x 30", "REGISTER p 0 30", "REGISTER p 100 30 9",
         "UPDATE", "UPDATE p 10001 0", "UPDATE p 0 -1000000000001",
         "REMOVE", "ROLLBACK", "ROLLBACK 0", "FILTER nope=1",
         "FILTER sort=height", "FILTER desc=2", "LEADERBOARD speed 2",
         "LEADERBOARD progress 0", "REPORT extra", "QUIT"],
        "Syntax, numeric, range, enum, and arity errors; no crashes."))
    records.append(write_case(
        "18_err_domain_recovery", "error_handling",
        ["UPDATE ghost 100 100", "ROLLBACK 1", "REMOVE ghost",
         "REGISTER rec 200000 20", "REGISTER rec 300000 30",
         "UPDATE rec 1000 50000", "UPDATE rec -2000 -60000",
         "REMOVE rec", "ROLLBACK 99", "ROLLBACK 1", "FILTER",
         "REGISTER rec2 1 0", "UPDATE rec2 0 -1", "REPORT", "QUIT"],
        "Domain errors and rollback underflow followed by valid recovery."))
    return records


def stress_cases():
    """Build two deterministic high-volume command streams."""
    rng = random.Random(7777)
    ids = ["P%02d" % index for index in range(1, 19)]
    lines = []
    for index, ident in enumerate(ids):
        budget = 75000 + index * 25000
        deadline = [5, 12, 25, 45, 80, 120][index % 6]
        lines.append("REGISTER %s %d %d" % (ident, budget, deadline))
    for step in range(570):
        ident = ids[rng.randrange(0, len(ids))]
        selector = step % 10
        if selector <= 5:
            progress = rng.randint(-1000, 4200)
            spend = rng.randint(-20000, 45000)
            lines.append("UPDATE %s %d %d" % (ident, progress, spend))
        elif selector == 6:
            status = ["healthy", "watch", "critical", "done"][step % 4]
            lines.append("FILTER status=%s sort=risk desc=1 top=8" % status)
        elif selector == 7:
            metric = ["progress", "spend", "risk"][step % 3]
            lines.append("LEADERBOARD %s 5" % metric)
        elif selector == 8:
            lines.append("REPORT")
        else:
            lines.append("FILTER min_progress=%d max_spend=%d sort=spend top=6" %
                         (rng.randint(0, 8000), rng.randint(10000, 600000)))
    lines.extend(["REPORT", "FILTER sort=risk desc=1 top=10",
                  "LEADERBOARD spend 10", "REPORT", "FILTER status=done",
                  "LEADERBOARD progress 3", "REPORT", "FILTER sort=id top=20",
                  "REPORT", "LEADERBOARD risk 4", "FILTER", "QUIT"])
    assert len(lines) <= 600
    records = [write_case(
        "19_stress_scale", "stress", lines,
        "600 deterministic updates, filters, rankings, and reports.",
        timeout_ms=4000)]

    churn = []
    live = []
    for index in range(10):
        ident = "C%02d" % (index + 1)
        live.append(ident)
        churn.append("REGISTER %s %d %d" %
                     (ident, 80000 + index * 15000, 5 + index * 12))
    counter = 11
    for step in range(330):
        selector = step % 11
        ident = "C%02d" % rng.randint(1, 30)
        if selector <= 2:
            churn.append("UPDATE %s %d %d" %
                         (ident, rng.randint(-3000, 4500),
                          rng.randint(-30000, 70000)))
        elif selector <= 4:
            candidate = "C%02d" % counter
            counter += 1
            live.append(candidate)
            churn.append("REGISTER %s %d %d" %
                         (candidate, rng.randint(20000, 500000),
                          rng.randint(0, 140)))
        elif selector == 5:
            churn.append("REMOVE %s" % ident)
        elif selector == 6:
            churn.append("ROLLBACK %d" % rng.randint(1, 4))
        elif selector == 7:
            churn.append("FILTER status=%s sort=%s desc=1 top=6" %
                         (["healthy", "watch", "critical", "done"][step % 4],
                          ["id", "progress", "spend", "risk"][step % 4]))
        elif selector == 8:
            churn.append("LEADERBOARD %s 4" %
                         ["progress", "spend", "risk"][step % 3])
        elif selector == 9:
            churn.append("REPORT")
        else:
            churn.append("FILTER min_progress=%d max_spend=%d top=9" %
                         (rng.randint(0, 10000), rng.randint(0, 900000)))
    churn.extend(["REPORT", "FILTER", "LEADERBOARD risk 5",
                  "ROLLBACK 2", "REPORT", "FILTER status=done", "QUIT"])
    records.append(write_case(
        "20_stress_adversarial_churn", "stress", churn,
        "Interleaved create/update/remove/rollback/query churn.",
        timeout_ms=4000))
    return records


def main():
    """Generate all inputs and the strict schema manifest."""
    records = core_cases() + stress_cases()
    tags = {"smoke": 0, "functional": 0, "boundary": 0,
            "control_flow": 0, "error_handling": 0, "stress": 0}
    for record in records:
        tags[record["tag"]] += 1
    assert 20 <= len(records) <= 24, len(records)
    assert min(tags.values()) >= 2, tags
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases across %d tags" % (len(records), len(tags)))


if __name__ == "__main__":
    main()
