"""Deterministic case generator for SecurityAnalyzer (seed 7777)."""

import json
import os
import random

SEED = 7777
BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
SEVS = ("LOW", "MED", "HIGH", "CRIT")


def register(asset_id, host, crit=None):
    text = "REGISTER id=%s host=%s" % (asset_id, host)
    if crit is not None:
        text += " crit=%d" % crit
    return text


def finding(asset_id, cve, sev, cvss):
    return "FINDING asset=%s cve=%s sev=%s cvss=%d" % (asset_id, cve, sev, cvss)


def patch(asset_id, cve):
    return "PATCH asset=%s cve=%s" % (asset_id, cve)


def build_smoke_basic():
    return [
        register("web01", "edge.example", 70),
        finding("web01", "CVE-2024-1001", "HIGH", 82),
        "REPORT",
        "LEADERBOARD n=3",
        "EXIT",
    ]


def build_smoke_workflow():
    return [
        register("db01", "db.example", 90),
        register("app01", "app.example"),
        finding("db01", "CVE-2023-1111", "CRIT", 95),
        finding("db01", "CVE-2023-2222", "MED", 55),
        finding("app01", "CVE-2023-3333", "LOW", 30),
        patch("db01", "CVE-2023-1111"),
        "FILTER asset=db01",
        "REPORT",
        "ROLLBACK n=2",
        "REPORT",
        "EXIT",
    ]


def build_register_bounds():
    lines = [
        register("web_01", "web-01.example", 0),
        register("db-02", "db2.example", 100),
        register("cache.03", "cache.example", 55),
        register("svc:04", "svc4.example"),
        register("web_01", "duplicate.example", 20),
        "REPORT",
    ]
    return lines


def build_findings_matrix():
    lines = [register("mx01", "matrix.example", 60)]
    cvss_values = (0, 25, 50, 100)
    for index, sev in enumerate(SEVS):
        for offset, cvss in enumerate(cvss_values):
            cve = "CVE-MX-%02d-%02d" % (index, offset)
            lines.append(finding("mx01", cve, sev, cvss))
    lines.extend(["REPORT", "REPORT asset=mx01", "FILTER asset=mx01 sev=CRIT", "LEADERBOARD"])
    return lines


def build_patch_lifecycle():
    lines = [register("lc01", "lifecycle.example", 75)]
    for index in range(6):
        sev = SEVS[index % 4]
        lines.append(finding("lc01", "CVE-LC-%02d" % index, sev, 20 + index * 11))
    lines.append(patch("lc01", "CVE-LC-00"))
    lines.append(patch("lc01", "CVE-LC-03"))
    lines.append(patch("lc01", "CVE-LC-00"))
    lines.extend(["REPORT asset=lc01", "FILTER status=closed", "FILTER status=open", "REPORT"])
    return lines


def build_filter_predicates():
    lines = [register("f01", "filter1.example", 40), register("f02", "filter2.example", 80)]
    rows = [("f01", "CVE-F-01", "LOW", 10), ("f01", "CVE-F-02", "HIGH", 70),
            ("f02", "CVE-F-03", "CRIT", 70), ("f02", "CVE-F-04", "MED", 40),
            ("f02", "CVE-F-05", "HIGH", 90)]
    for asset, cve, sev, cvss in rows:
        lines.append(finding(asset, cve, sev, cvss))
    lines.append(patch("f02", "CVE-F-03"))
    queries = ["FILTER sev=HIGH", "FILTER cvss_min=70", "FILTER asset=f02 status=open",
               "FILTER sev=CRIT", "FILTER status=closed sev=CRIT", "FILTER asset=f01 cvss_min=11"]
    lines.extend(queries)
    return lines


def build_report_rollup():
    lines = [register("r01", "roll1.example", 20), register("r02", "roll2.example", 95),
             register("r03", "roll3.example", 50)]
    lines.append(finding("r01", "CVE-R-01", "MED", 60))
    lines.append(finding("r02", "CVE-R-02", "CRIT", 100))
    lines.append(finding("r02", "CVE-R-03", "HIGH", 80))
    lines.append(finding("r03", "CVE-R-04", "LOW", 35))
    lines.append(patch("r02", "CVE-R-02"))
    lines.extend(["REPORT", "REPORT asset=r02", "FILTER", "LEADERBOARD n=2"])
    return lines


def build_leaderboard_order():
    lines = [register("a_high", "lb1.example", 10), register("b_high", "lb2.example", 90),
             register("c_tie", "lb3.example", 50), register("d_tie", "lb4.example", 50)]
    lines.append(finding("a_high", "CVE-LB-01", "CRIT", 60))
    lines.append(finding("b_high", "CVE-LB-02", "CRIT", 45))
    lines.append(finding("b_high", "CVE-LB-03", "CRIT", 15))
    lines.append(finding("c_tie", "CVE-LB-04", "CRIT", 60))
    lines.append(finding("d_tie", "CVE-LB-05", "HIGH", 80))
    lines.extend(["LEADERBOARD n=1", "LEADERBOARD n=4", "LEADERBOARD n=100", "REPORT"])
    return lines


def build_rollback_chain():
    return [
        register("rb01", "rb1.example", 30),
        finding("rb01", "CVE-RB-01", "HIGH", 75),
        finding("rb01", "CVE-RB-02", "LOW", 20),
        patch("rb01", "CVE-RB-01"),
        "REPORT asset=rb01",
        "ROLLBACK",
        "REPORT asset=rb01",
        "ROLLBACK n=2",
        "REPORT",
        "ROLLBACK n=1",
        "REPORT",
    ]


def build_metrics_median():
    lines = []
    for index in range(1, 7):
        lines.append(register("m%02d" % index, "m%d.example" % index, index * 10))
    for index, cvss in ((1, 10), (2, 20), (3, 30), (4, 40), (5, 50), (6, 150)):
        lines.append(finding("m%02d" % index, "CVE-M-%02d" % index, "CRIT", min(cvss, 100)))
    lines.append(finding("m06", "CVE-M-07", "CRIT", 50))
    lines.extend(["LEADERBOARD n=6", "REPORT", "FILTER sev=CRIT"])
    return lines


def build_edge_empty():
    return ["", "REPORT", "LEADERBOARD", "FILTER", "ROLLBACK", "FILTER sev=LOW", "", "EXIT"]


def build_edge_thresholds():
    lines = [register("t1", "th.example", 50)]
    for cve, cvss in (("CVE-T-00", 0), ("CVE-T-44", 44), ("CVE-T-45", 45), ("CVE-T-46", 46)):
        lines.append(finding("t1", cve, "MED", cvss))
    lines.extend([
        "FILTER cvss_min=0", "FILTER cvss_min=45", "FILTER cvss_min=46", "FILTER cvss_min=100",
        "LEADERBOARD n=1", "LEADERBOARD n=100", "LEADERBOARD n=0", "LEADERBOARD n=101",
        "ROLLBACK n=5", "ROLLBACK n=1", "REPORT",
    ])
    return lines


def build_edge_zero_extremes():
    lines = [register("z1", "z1.example", 0), register("z2", "z2.example", 100)]
    lines.append(finding("z1", "CVE-Z-01", "LOW", 0))
    lines.append(finding("z1", "CVE-Z-02", "LOW", 1))
    for index in range(5):
        lines.append(finding("z1", "CVE-Z-1%d" % index, "CRIT", 100))
    lines.extend([
        "REPORT", "REPORT asset=z1",
        finding("z2", "CVE-Z-N1", "MED", -5),
        finding("z2", "CVE-Z-N2", "MED", 101),
        finding("z2", "CVE-Z-00", "MED", 0),
        "FILTER asset=z1 sev=CRIT", "LEADERBOARD", "REPORT asset=z2",
    ])
    return lines


def build_single_ties():
    return [
        register("solo", "solo.example", 100),
        finding("solo", "CVE-S-01", "CRIT", 100),
        "REPORT asset=solo",
        "LEADERBOARD n=1",
        register("twin_a", "twin.example", 40),
        register("twin_b", "twin.example", 40),
        finding("twin_a", "CVE-T-A", "HIGH", 60),
        finding("twin_b", "CVE-T-B", "MED", 100),
        "LEADERBOARD n=3",
        "FILTER cvss_min=60",
        "REPORT",
    ]


def build_early_exits():
    return [
        "REPORT",
        "EXIT n=1",
        "REPORT asset=missing",
        register("e1", "exit.example", 10),
        finding("e1", "CVE-E-01", "LOW", 5),
        "REPORT",
        "",
        "QUIT",
        "REPORT",
    ]


def build_loop_flow():
    lines = [register("c1", "loop1.example", 30), register("c2", "loop2.example", 60)]
    for index in range(8):
        asset = "c1" if index % 2 == 0 else "c2"
        sev = SEVS[index % 4]
        lines.append(finding(asset, "CVE-C-%02d" % index, sev, index * 13))
    lines.append(patch("c2", "CVE-C-01"))
    lines.extend([
        "FILTER status=open cvss_min=40", "FILTER asset=c1 status=closed",
        "FILTER sev=LOW", "LEADERBOARD n=1", "REPORT", "ROLLBACK n=8", "REPORT",
    ])
    return lines


def build_err_syntax_args():
    return [
        "BOGUS", "REGISTER id", "REGISTER id=x host", "REGISTER id=x id=y host=h",
        "REGISTER id=x host=h crit=101", "REGISTER id=x host=h crit=abc",
        "FINDING asset=x", "FINDING asset=nope cve=C sev=HIGH cvss=10",
        "FINDING asset=x cve=C sev=URGENT cvss=10",
        "PATCH", "PATCH asset=x cve=", "REPORT mode=full", "FILTER weird=1",
        "ROLLBACK n=-1", "LEADERBOARD n=999",
        register("recover", "recover.example", 45),
        finding("recover", "CVE-OK-01", "HIGH", 77),
        "REPORT asset=recover", "EXIT",
    ]


def build_err_domain_recovery():
    return [
        register("d1", "domain1.example", 50),
        finding("d1", "CVE-D-01", "MED", 50),
        finding("d1", "CVE-D-01", "HIGH", 80),
        patch("d1", "CVE-D-01"),
        patch("d1", "CVE-D-01"),
        patch("d1", "CVE-D-99"),
        "PATCH asset=ghost cve=CVE-D-01",
        "FILTER asset=ghost",
        "ROLLBACK n=99",
        "REPORT asset=ghost",
        finding("d1", "CVE-D-02", "LOW", 5),
        "REPORT asset=d1", "ROLLBACK n=2", "REPORT asset=d1", "LEADERBOARD n=2",
    ]


def build_stress_scale(rng):
    lines = []
    assets = ["st%02d" % index for index in range(40)]
    for index, asset in enumerate(assets):
        lines.append(register(asset, "scale%d.example" % index, rng.randint(0, 100)))
    for index in range(600):
        asset = assets[rng.randrange(len(assets))]
        sev = SEVS[rng.randrange(4)]
        lines.append(finding(asset, "CVE-SC-%04d" % index, sev, rng.randint(0, 100)))
    fills = ["REPORT", "LEADERBOARD n=10", "FILTER sev=CRIT", "FILTER cvss_min=80",
             "REPORT asset=st07", "LEADERBOARD n=100", "FILTER status=open cvss_min=50"]
    for index in range(600, 660):
        asset = assets[index % len(assets)]
        lines.append(patch(asset, "CVE-SC-%04d" % (index - 600)))
    while len(lines) < 700:
        lines.append(fills[len(lines) % len(fills)])
    lines.append("ROLLBACK n=3")
    lines.append("REPORT")
    return lines


def build_stress_churn(rng):
    lines = []
    for cycle in range(60):
        asset = "ch%02d" % cycle
        lines.append(register(asset, "churn%d.example" % cycle, rng.randint(0, 100)))
        lines.append(finding(asset, "CVE-CH-%02d-a" % cycle, SEVS[cycle % 4], rng.randint(0, 100)))
        lines.append(finding(asset, "CVE-CH-%02d-b" % cycle, SEVS[(cycle + 1) % 4], rng.randint(0, 100)))
        lines.append(patch(asset, "CVE-CH-%02d-a" % cycle))
        lines.append("FILTER asset=%s" % asset)
        if cycle % 2 == 0:
            lines.append("REPORT asset=%s" % asset)
        if cycle % 3 == 0:
            lines.append("ROLLBACK n=2")
        if cycle % 5 == 0:
            lines.append("LEADERBOARD n=3")
        if cycle % 7 == 0:
            lines.append("ROLLBACK n=1")
    lines.extend(["REPORT", "LEADERBOARD n=5", "FILTER sev=CRIT", "ROLLBACK n=4", "REPORT"])
    return lines


CASES = [
    ("01_smoke_basic", "smoke", "single asset register/finding/report path", build_smoke_basic),
    ("02_smoke_workflow", "smoke", "two assets, patch and rollback round trip", build_smoke_workflow),
    ("03_func_register_bounds", "functional", "crit bounds, id charset and duplicate asset", build_register_bounds),
    ("04_func_findings_matrix", "functional", "all severities against cvss 0/25/50/100", build_findings_matrix),
    ("05_func_patch_lifecycle", "functional", "patch, re-patch refusal and open/closed views", build_patch_lifecycle),
    ("06_func_filter_predicates", "functional", "combined severity, asset, status and cvss predicates", build_filter_predicates),
    ("07_func_report_rollup", "functional", "multi-asset rollup totals and scoped report", build_report_rollup),
    ("08_func_leaderboard_order", "functional", "risk then open then id ordering with n caps", build_leaderboard_order),
    ("09_func_rollback_chain", "functional", "chained rollback of patch, finding and register", build_rollback_chain),
    ("10_func_metrics_median", "functional", "mean, lower median, p90 and outlier rollup", build_metrics_median),
    ("11_edge_empty", "boundary", "empty state queries and blank line handling", build_edge_empty),
    ("12_edge_thresholds", "boundary", "exact cvss_min, n and rollback boundaries", build_edge_thresholds),
    ("13_edge_zero_neg_extremes", "boundary", "zero, negative, overflow risk and posture clamp", build_edge_zero_extremes),
    ("14_edge_single_and_ties", "boundary", "single asset plus tied risk ordering", build_single_ties),
    ("15_cf_early_exits", "control_flow", "guard clauses, EXIT args and QUIT stop", build_early_exits),
    ("16_cf_loop_continue_break", "control_flow", "predicate continue paths and n=1 truncation", build_loop_flow),
    ("17_err_syntax_args", "error_handling", "syntax, arg and range failures with recovery", build_err_syntax_args),
    ("18_err_domain_recovery", "error_handling", "duplicate, state, missing id and rollback recovery", build_err_domain_recovery),
    ("19_stress_scale", "stress", "700 command scale run over 40 assets", None),
    ("20_stress_adversarial_churn", "stress", "interleaved churn, rollback and query cycles", None),
]


def main():
    rng = random.Random(SEED)
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for case_id, tag, description, builder in CASES:
        if builder is None:
            if case_id.endswith("scale"):
                lines = build_stress_scale(rng)
            else:
                lines = build_stress_churn(rng)
        else:
            lines = builder()
        while lines and not lines[-1].strip():
            lines.pop()
        with open(os.path.join(CASES_DIR, case_id + ".in"), "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p086_securityanalyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
