#!/usr/bin/env python3
"""Generate the deterministic 20-case Photo Filterizer conformance suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 7777


def add_case(case_id, tag, lines, description):
    """Register one input case and its manifest record."""
    if not lines or lines[-1].strip() not in ("EXIT", "QUIT"):
        lines.append("EXIT")
    return {
        "id": case_id,
        "tag": tag,
        "lines": lines,
        "description": description,
    }


def build_functional():
    """Functional cases covering every command and cross-command state."""
    return [
        add_case("03_func_load_inspect", "functional", [
            "LOAD id=ridge pixels=20000",
            "LOAD id=dune pixels=4000",
            "INSPECT id=ridge",
            "INSPECT id=dune",
            "LOAD id=ridge pixels=7000",
            "INSPECT id=ridge",
            "REPORT",
        ], "load, inspect and duplicate-id rejection"),
        add_case("04_func_filters", "functional", [
            "LOAD id=large pixels=10000",
            "APPLY id=large filter=artistic intensity=90",
            "LOAD id=tiny pixels=9999",
            "APPLY id=tiny filter=artistic intensity=10",
            "APPLY id=tiny filter=bw intensity=100",
            "LOAD id=sepia pixels=50000",
            "APPLY id=sepia filter=sepia intensity=45",
            "APPLY id=large filter=vintage intensity=89",
            "FILTER filter=artistic order=score",
            "FILTER filter=bw min=90 max=100",
        ], "all edit filters, policy error and high-intensity alert"),
        add_case("05_func_rollback_chain", "functional", [
            "LOAD id=chain pixels=30000",
            "APPLY id=chain filter=bw intensity=40",
            "UPDATE id=chain intensity=70",
            "UPDATE id=chain intensity=20",
            "ROLLBACK id=chain",
            "ROLLBACK id=chain",
            "ROLLBACK id=chain",
            "ROLLBACK id=chain",
            "INSPECT id=chain",
        ], "deep three-step rollback then empty history"),
        add_case("06_func_filter_ranges", "functional", [
            "LOAD id=alpha pixels=12000",
            "LOAD id=beta pixels=12000",
            "LOAD id=gamma pixels=12000",
            "LOAD id=delta pixels=8000",
            "APPLY id=alpha filter=bw intensity=30",
            "APPLY id=beta filter=bw intensity=60",
            "APPLY id=gamma filter=sepia intensity=75",
            "APPLY id=delta filter=vintage intensity=15",
            "FILTER filter=bw min=30 max=60 order=score",
            "FILTER filter=sepia order=intensity top=2",
            "FILTER filter=vintage min=0 max=0",
            "FILTER filter=bw order=id top=1",
        ], "inclusive ranges, ordering and top limits"),
        add_case("07_func_leaderboard_ties", "functional", [
            "LOAD id=zeta pixels=10000",
            "LOAD id=alpha pixels=10000",
            "LOAD id=mono pixels=10000",
            "APPLY id=zeta filter=bw intensity=50",
            "APPLY id=alpha filter=sepia intensity=50",
            "APPLY id=mono filter=vintage intensity=50",
            "FILTER mode=leaderboard top=3",
            "FILTER mode=leaderboard top=0",
            "FILTER mode=leaderboard top=2",
        ], "score ties resolved by revisions then identifier"),
        add_case("08_func_report_rollups", "functional", [
            "LOAD id=one pixels=9000",
            "LOAD id=two pixels=15000",
            "APPLY id=one filter=sepia intensity=25",
            "APPLY id=two filter=artistic intensity=95",
            "UPDATE id=two intensity=65",
            "ROLLBACK id=two",
            "FILTER filter=artistic min=90",
            "REPORT",
            "INSPECT id=two",
        ], "report rollups and filter state after rollback"),
        add_case("09_func_missing_queries", "functional", [
            "LOAD id=found pixels=40000",
            "APPLY id=found filter=artistic intensity=10",
            "INSPECT id=missing",
            "FILTER filter=artistic order=score top=5",
            "FILTER filter=bw",
            "REPORT",
        ], "not-found recovery and empty selection result"),
        add_case("10_func_cross_state", "functional", [
            "LOAD id=a pixels=22222",
            "LOAD id=b pixels=33333",
            "LOAD id=c pixels=44444",
            "APPLY id=a filter=bw intensity=10",
            "APPLY id=b filter=sepia intensity=40",
            "APPLY id=c filter=artistic intensity=80",
            "UPDATE id=a intensity=90",
            "UPDATE id=c intensity=0",
            "ROLLBACK id=b",
            "FILTER filter=sepia",
            "FILTER mode=leaderboard top=3",
            "REPORT",
            "INSPECT id=a",
            "INSPECT id=c",
        ], "interleaved edits, rollback and aggregate consistency"),
    ]


def build_boundaries():
    """Threshold sweeps and extreme numeric values."""
    return [
        add_case("11_edge_empty", "boundary", [
            "",
            "   ",
            "REPORT",
            "FILTER filter=bw",
            "FILTER mode=leaderboard top=3",
            "INSPECT id=none",
        ], "blank lines and empty-registry queries"),
        add_case("12_edge_thresholds", "boundary", [
            "LOAD id=p9999 pixels=9999",
            "APPLY id=p9999 filter=artistic intensity=0",
            "APPLY id=p9999 filter=bw intensity=89",
            "UPDATE id=p9999 intensity=90",
            "UPDATE id=p9999 intensity=100",
            "UPDATE id=p9999 intensity=101",
            "LOAD id=p10000 pixels=10000",
            "APPLY id=p10000 filter=artistic intensity=0",
            "FILTER filter=bw min=90 max=90",
            "FILTER filter=bw min=91 max=90",
        ], "pixel and intensity threshold boundaries"),
        add_case("13_edge_extremes", "boundary", [
            "LOAD id=minimal pixels=1",
            "LOAD id=maximal pixels=1000000",
            "LOAD id=neg pixels=-5",
            "LOAD id=zero pixels=0",
            "LOAD id=lead pixels=0012",
            "APPLY id=minimal filter=bw intensity=0",
            "APPLY id=maximal filter=artistic intensity=100",
            "APPLY id=maximal filter=bw intensity=200",
            "UPDATE id=minimal intensity=0",
            "INSPECT id=maximal",
            "REPORT",
        ], "minimum, maximum, zero, negative and leading-zero inputs"),
        add_case("14_edge_single_ties", "boundary", [
            "LOAD id=solo pixels=5000",
            "APPLY id=solo filter=sepia intensity=50",
            "FILTER filter=sepia min=50 max=50",
            "LOAD id=tie_a pixels=20000",
            "LOAD id=tie_b pixels=20000",
            "LOAD id=tie_c pixels=20000",
            "APPLY id=tie_c filter=bw intensity=50",
            "APPLY id=tie_a filter=bw intensity=50",
            "APPLY id=tie_b filter=bw intensity=50",
            "FILTER mode=leaderboard top=4",
            "REPORT",
        ], "single record and identical-score leaderboard ties"),
    ]


def build_control():
    """Guard clauses, blank-line continue and stop semantics."""
    return [
        add_case("15_cf_early_exits", "control_flow", [
            "EXIT extra=1",
            "LOAD id=live pixels=12000",
            "INSPECT id=live",
            "FILTER mode=leaderboard top=1",
            "EXIT",
            "LOAD id=after pixels=9000",
            "REPORT",
        ], "invalid exit is recoverable and valid exit stops the loop"),
        add_case("16_cf_loop_continue", "control_flow", [
            "",
            "BOGUS",
            "LOAD id=loop pixels=31000",
            "APPLY id=loop filter=vintage intensity=35",
            "",
            "UPDATE id=loop intensity=95",
            "FILTER filter=vintage order=intensity",
            "QUIT",
            "INSPECT id=loop",
        ], "blank-line continue, unknown command branch and QUIT"),
    ]


def build_errors():
    """Syntax failures followed by clean recoveries."""
    return [
        add_case("17_err_syntax_args", "error_handling", [
            "LOAD id=foo",
            "LOAD id=foo pixels=12 junk",
            "LOAD id=foo pixels=12 pixels=13",
            "LOAD id=foo pixels=0012",
            "LOAD id=bad! pixels=10",
            "APPLY id=foo",
            "APPLY id=foo filter=clown intensity=10",
            "FILTER mode=other top=1",
            "FILTER filter=bw min=9 max=4",
            "LOAD id=ok pixels=25",
            "APPLY id=ok filter=bw intensity=20",
            "INSPECT id=ok",
        ], "syntax, schema, duplicate-key and argument errors with recovery"),
        add_case("18_err_domain_recovery", "error_handling", [
            "LOAD id=photo pixels=8000",
            "LOAD id=photo pixels=9999",
            "INSPECT id=ghost",
            "APPLY id=ghost filter=bw intensity=10",
            "UPDATE id=photo intensity=30",
            "APPLY id=photo filter=artistic intensity=30",
            "ROLLBACK id=photo",
            "APPLY id=photo filter=sepia intensity=40",
            "UPDATE id=photo intensity=88",
            "ROLLBACK id=photo",
            "FILTER filter=sepia",
            "REPORT",
        ], "duplicate, missing id, policy and history errors then recovery"),
    ]


def build_stress():
    """Scale and adversarial churn cases using the fixed seed."""
    rng = random.Random(SEED)
    lines = ["FILTER mode=leaderboard top=5"]
    for index in range(200):
        pixels = rng.randint(1000, 900000)
        lines.append("LOAD id=s%03d pixels=%d" % (index, pixels))
    filters = ("bw", "sepia", "vintage", "artistic")
    for index in range(200):
        name = filters[rng.randrange(len(filters))]
        intensity = rng.randint(0, 100)
        if name == "artistic" and rng.randrange(10) == 0:
            intensity = 0
        lines.append("APPLY id=s%03d filter=%s intensity=%d" % (index, name, intensity))
    for index in range(100):
        lines.append("UPDATE id=s%03d intensity=%d" % (index, rng.randint(0, 100)))
    for index in range(60):
        lines.append("ROLLBACK id=s%03d" % index)
    for index in range(20):
        lines.append("INSPECT id=s%03d" % (index * 7))
    for index in range(20):
        lines.append("FILTER filter=%s order=%s top=4" % (
            filters[index % 4],
            ("id", "score", "intensity")[index % 3],
        ))
    lines.append("FILTER mode=leaderboard top=10")
    lines.append("REPORT")
    lines.append("EXIT")
    scale = add_case(
        "19_stress_scale",
        "stress",
        lines,
        "600-command deterministic scale run with a fixed seed",
    )
    churn = []
    for index in range(100):
        churn.append("LOAD id=c%03d pixels=%d" % (index, 4000 + index * 37))
    for cycle in range(150):
        ident = "c%03d" % (cycle % 50)
        name = filters[cycle % 4]
        if name == "artistic":
            name = "sepia"
        churn.append("APPLY id=%s filter=%s intensity=%d" % (ident, name, (cycle * 13) % 101))
        churn.append("UPDATE id=%s intensity=%d" % (ident, (cycle * 29 + 7) % 101))
        if cycle % 3 == 0:
            churn.append("ROLLBACK id=%s" % ident)
        if cycle % 5 == 0:
            churn.append("INSPECT id=%s" % ident)
        if cycle % 10 == 0:
            churn.append("FILTER mode=leaderboard top=6")
            churn.append("REPORT")
    churn.append("FILTER filter=bw min=40 max=80 order=score top=8")
    churn.append("REPORT")
    churn.append("EXIT")
    adversarial = add_case(
        "20_stress_adversarial_churn",
        "stress",
        churn,
        "500-command interleaved create/edit/update/rollback/query churn",
    )
    return [scale, adversarial]


def main():
    """Write every input file and the exact manifest schema."""
    CASES.mkdir(parents=True, exist_ok=True)
    cases = []
    cases.append(add_case("01_smoke_basic", "smoke", [
        "LOAD id=first pixels=64000",
        "APPLY id=first filter=bw intensity=60",
        "INSPECT id=first",
        "REPORT",
    ], "single-photo load, apply and inspect"))
    cases.append(add_case("02_smoke_workflow", "smoke", [
        "LOAD id=sky pixels=120000",
        "LOAD id=sand pixels=80000",
        "APPLY id=sky filter=sepia intensity=35",
        "APPLY id=sand filter=vintage intensity=70",
        "UPDATE id=sky intensity=80",
        "ROLLBACK id=sand",
        "FILTER filter=sepia",
        "FILTER mode=leaderboard top=2",
        "REPORT",
    ], "multi-photo editor workflow with rollback and ranking"))
    cases.extend(build_functional())
    cases.extend(build_boundaries())
    cases.extend(build_control())
    cases.extend(build_errors())
    cases.extend(build_stress())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p357_photo_filterizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in cases:
        name = case["id"]
        path = CASES / (name + ".in")
        lines = case["lines"]
        path.write_text("\n".join(lines) + "\n", encoding="utf-8")
        manifest["cases"].append({
            "id": name,
            "tag": case["tag"],
            "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n",
        encoding="utf-8",
    )
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
