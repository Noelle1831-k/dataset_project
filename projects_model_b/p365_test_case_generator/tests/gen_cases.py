#!/usr/bin/env python3
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
KINDS = ["unit", "integration", "edge", "stress"]


def case(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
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


def stress_scale(rng):
    lines = []
    ids = ["s%03d" % i for i in range(300)]
    for sid in ids:
        lines.append("DEFINE suite=%s kind=%s cases=%d coverage=%d" % (
            sid, rng.choice(KINDS), rng.randint(1, 100000), rng.randint(0, 10000)))
    for _ in range(200):
        sid = rng.choice(ids)
        if rng.randint(0, 1):
            lines.append("UPDATE suite=%s cases=%d" % (sid, rng.randint(1, 100000)))
        else:
            lines.append("UPDATE suite=%s coverage=%d" % (sid, rng.randint(0, 10000)))
    orders = ["id", "cases", "coverage", "cases_desc", "coverage_desc"]
    for _ in range(30):
        lines.append("FILTER kind=%s min_cov=%d max_cases=%d order=%s limit=%d" % (
            rng.choice(KINDS), rng.randint(0, 9000), rng.randint(1000, 100000),
            rng.choice(orders), rng.randint(1, 20)))
    metrics = ["coverage", "cases", "deficit"]
    for _ in range(20):
        lines.append("RANK metric=%s limit=%d" % (rng.choice(metrics), rng.randint(1, 15)))
    for _ in range(10):
        lines.append("REPORT")
    for _ in range(40):
        lines.append("ROLLBACK steps=%d" % rng.randint(1, 3))
    return lines[:600]


def stress_churn(rng):
    lines = []
    ids = ["c%03d" % i for i in range(120)]
    for cycle in range(40):
        base = cycle * 3
        for offset in range(3):
            sid = ids[base + offset]
            lines.append("DEFINE suite=%s kind=%s cases=%d coverage=%d" % (
                sid, KINDS[(base + offset) % 4], 100 + base * 7 + offset,
                500 + (base * 113 + offset * 97) % 9000))
        for _ in range(3):
            sid = rng.choice(ids[:base + 3])
            lines.append("UPDATE suite=%s coverage=%d" % (sid, rng.randint(0, 10000)))
        for _ in range(2):
            lines.append("FILTER min_cov=%d order=coverage_desc limit=5" % rng.randint(0, 8000))
        for _ in range(2):
            sid = rng.choice(ids[:base + 3])
            lines.append("REMOVE suite=%s" % sid)
        for _ in range(3):
            lines.append("ROLLBACK steps=%d" % rng.randint(1, 2))
        for _ in range(2):
            lines.append("RANK metric=%s limit=4" % rng.choice(["coverage", "cases", "deficit"]))
        lines.append("REPORT")
    return lines[:640]


def build_cases():
    c = []
    c.append(case("01_smoke_basic", "smoke", "Two definitions and a report.", [
        "DEFINE suite=alpha kind=unit cases=10 coverage=8000",
        "DEFINE suite=beta kind=edge cases=20 coverage=6500",
        "REPORT", "EXIT"]))
    c.append(case("02_smoke_workflow", "smoke", "Define, update, filter, rank and rollback.", [
        "DEFINE suite=api kind=integration cases=40 coverage=7000",
        "DEFINE suite=core kind=unit cases=15 coverage=9500",
        "UPDATE suite=api cases=45 coverage=7500",
        "FILTER order=coverage_desc", "RANK metric=deficit",
        "REMOVE suite=core", "ROLLBACK steps=1", "REPORT", "QUIT"]))
    c.append(case("03_func_define_update", "functional", "Repeated creates and independent field updates.", [
        "DEFINE suite=a kind=unit cases=5 coverage=1000",
        "DEFINE suite=b kind=integration cases=50 coverage=5000",
        "DEFINE suite=c kind=stress cases=500 coverage=9000",
        "UPDATE suite=b cases=60", "UPDATE suite=b coverage=5600",
        "UPDATE suite=a cases=8 coverage=1800",
        "FILTER order=id", "REPORT"]))
    c.append(case("04_func_filter_sort", "functional", "All filter orders and predicates.", [
        "DEFINE suite=z kind=edge cases=7 coverage=4000",
        "DEFINE suite=a kind=edge cases=7 coverage=4000",
        "DEFINE suite=m kind=unit cases=70 coverage=2000",
        "DEFINE suite=q kind=edge cases=2 coverage=9900",
        "FILTER kind=edge", "FILTER kind=edge order=cases",
        "FILTER order=coverage", "FILTER order=cases_desc limit=2",
        "FILTER min_cov=3900 max_cases=10", "FILTER max_cases=0"]))
    c.append(case("05_func_rank_metrics", "functional", "Leaderboards for each integer metric.", [
        "DEFINE suite=a kind=unit cases=10 coverage=5000",
        "DEFINE suite=b kind=unit cases=100 coverage=5000",
        "DEFINE suite=c kind=edge cases=100 coverage=1000",
        "DEFINE suite=d kind=stress cases=1 coverage=9999",
        "RANK metric=coverage limit=3", "RANK metric=cases limit=3",
        "RANK metric=deficit limit=4", "RANK limit=1"]))
    c.append(case("06_func_report", "functional", "Mean, lower median, p90 and outlier flags.", [
        "DEFINE suite=a kind=unit cases=1 coverage=0",
        "DEFINE suite=b kind=unit cases=2 coverage=1000",
        "DEFINE suite=c kind=edge cases=3 coverage=5000",
        "DEFINE suite=d kind=edge cases=4 coverage=9000",
        "DEFINE suite=e kind=stress cases=5 coverage=10000",
        "REPORT", "FILTER order=coverage"]))
    c.append(case("07_func_rollback_chain", "functional", "Nested undo and replay snapshots.", [
        "DEFINE suite=one kind=unit cases=10 coverage=1000",
        "DEFINE suite=two kind=unit cases=20 coverage=2000",
        "DEFINE suite=three kind=edge cases=30 coverage=3000",
        "REMOVE suite=two", "UPDATE suite=one coverage=9000",
        "ROLLBACK steps=1", "ROLLBACK steps=2", "REPORT",
        "ROLLBACK steps=1", "FILTER order=id"]))
    c.append(case("08_func_cross_state", "functional", "Queries see mutations in command order.", [
        "DEFINE suite=x kind=unit cases=9 coverage=3000",
        "DEFINE suite=y kind=edge cases=11 coverage=7000",
        "UPDATE suite=x cases=19", "FILTER min_cov=3000",
        "REMOVE suite=y", "RANK metric=cases",
        "UPDATE suite=y coverage=100", "REPORT"]))
    c.append(case("09_func_ties", "functional", "Stable id tie-break across sorts.", [
        "DEFINE suite=bb kind=unit cases=10 coverage=6000",
        "DEFINE suite=aa kind=edge cases=10 coverage=6000",
        "DEFINE suite=cc kind=unit cases=10 coverage=6000",
        "FILTER order=coverage", "FILTER order=cases_desc",
        "RANK metric=coverage", "RANK metric=cases", "REPORT"]))
    c.append(case("10_func_update_edges", "functional", "Mutable fields at valid extremes.", [
        "DEFINE suite=low kind=unit cases=1 coverage=0",
        "DEFINE suite=high kind=stress cases=100000 coverage=10000",
        "UPDATE suite=low cases=100000 coverage=10000",
        "UPDATE suite=high cases=1 coverage=0",
        "FILTER min_cov=0 max_cases=100000 order=id",
        "RANK metric=deficit limit=2", "REPORT"]))
    c.append(case("11_edge_empty", "boundary", "Every query on an empty registry.", [
        "REPORT", "FILTER", "RANK", "ROLLBACK steps=1", "EXIT"]))
    c.append(case("12_edge_thresholds", "boundary", "Exact filter boundaries and limits.", [
        "DEFINE suite=a kind=unit cases=1 coverage=0",
        "DEFINE suite=b kind=unit cases=2 coverage=10000",
        "DEFINE suite=c kind=edge cases=100000 coverage=5000",
        "FILTER min_cov=0 max_cases=1 limit=1",
        "FILTER min_cov=10000", "FILTER max_cases=2",
        "FILTER min_cov=5001", "FILTER order=coverage limit=100",
        "RANK metric=deficit limit=100", "REPORT"]))
    c.append(case("13_edge_zero_neg_extremes", "boundary", "Zero, negative and overflow-shaped arguments.", [
        "DEFINE suite=a kind=unit cases=0 coverage=0",
        "DEFINE suite=b kind=unit cases=-1 coverage=5000",
        "DEFINE suite=c kind=unit cases=1 coverage=10001",
        "DEFINE suite=d kind=unit cases=999999999999999 coverage=5000",
        "FILTER min_cov=-1", "FILTER max_cases=0",
        "RANK limit=0", "ROLLBACK steps=65", "REPORT"]))
    c.append(case("14_edge_single_and_ties", "boundary", "Single-row statistics and equal scores.", [
        "DEFINE suite=solo kind=edge cases=1 coverage=9999",
        "FILTER", "RANK metric=coverage", "RANK metric=cases",
        "RANK metric=deficit", "REPORT"]))
    c.append(case("15_cf_early_exits", "control_flow", "EXIT ignores trailing commands.", [
        "DEFINE suite=a kind=unit cases=10 coverage=5000",
        "EXIT", "DEFINE suite=b kind=unit cases=20 coverage=6000", "REPORT"]))
    c.append(case("16_cf_loop_continue_break", "control_flow", "Blanks and invalid lines do not stop the loop.", [
        "", "   ", "FILTER", "BOGUS suite=a", "DEFINE suite=a kind=unit cases=3 coverage=3000",
        "", "UPDATE suite=a coverage=3001", "RANK metric=deficit limit=1", "REPORT", "QUIT",
        "REPORT"]))
    c.append(case("17_err_syntax_args", "error_handling", "Malformed tokens and key sets recover.", [
        "DEFINE", "DEFINE suite=a kind=unit cases=1 coverage=1 extra=2",
        "DEFINE suite=a kind=unit cases=1 coverage=1 coverage=2",
        "DEFINE suite=a kind=unit badtoken",
        "update suite=a kind=unit cases=1 coverage=1",
        "FILTER order=sideways", "RANK metric=nope", "REPORT",
        "DEFINE suite=ok kind=unit cases=2 coverage=2"]))
    c.append(case("18_err_domain_recovery", "error_handling", "Duplicate ids, bad values and missing ids.", [
        "DEFINE suite=a kind=unit cases=1 coverage=1",
        "DEFINE suite=a kind=edge cases=2 coverage=2",
        "UPDATE suite=missing cases=2", "REMOVE suite=missing",
        "UPDATE suite=a", "UPDATE suite=a cases=0",
        "ROLLBACK steps=0", "REPORT", "UPDATE suite=a coverage=7000",
        "REMOVE suite=a", "REPORT", "ROLLBACK steps=2", "REPORT"]))
    rng = random.Random(7777)
    c.append(case("19_stress_scale", "stress", "Six hundred mixed operations over 300 suites.",
                  stress_scale(rng)))
    c.append(case("20_stress_adversarial_churn", "stress", "Churn of create, update, remove and rollback.",
                  stress_churn(rng)))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p365_test_case_generator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": c,
    }
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    return len(c)


if __name__ == "__main__":
    print("generated cases:", build_cases())
