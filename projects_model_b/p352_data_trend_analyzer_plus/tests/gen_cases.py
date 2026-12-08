#!/usr/bin/env python3
"""Generate the deterministic 20-case conformance corpus and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
ENTRIES = []


def add(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / (case_id + ".in")).write_text("\n".join(lines) + "\n", encoding="utf-8")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def static_cases():
    add("01_smoke_basic", "smoke", "Register, ingest, filter, forecast, and one-step undo.",
        ["REGISTER id=alpha label=Alpha", "INGEST id=alpha value=10",
         "INGEST id=alpha value=14", "INGEST id=alpha value=18",
         "FILTER min=0 max=20 sort=id", "FORECAST id=alpha horizon=3",
         "ROLLBACK steps=1", "REVISE id=alpha point=1 value=11",
         "ROLLBACK steps=1", "FILTER min=0 max=20 sort=mean top=2", "EXIT"])
    add("02_smoke_workflow", "smoke", "Two streams, revision, ranking, and a rollback chain.",
        ["REGISTER id=zeta label=Zeta", "REGISTER id=beta label=Beta",
         "INGEST id=beta value=5", "INGEST id=zeta value=-2",
         "INGEST id=beta value=9", "REVISE id=beta point=1 value=7",
         "FILTER min=0 max=10 sort=mean", "ROLLBACK steps=2",
         "FILTER min=-10 max=10 sort=id", "QUIT"])
    add("03_func_crud", "functional", "Create, append, revise, and inspect a three-point stream.",
        ["REGISTER id=trend1 label=TrendOne", "INGEST id=trend1 value=4",
         "INGEST id=trend1 value=8", "INGEST id=trend1 value=6",
         "REVISE id=trend1 point=2 value=10", "FILTER min=0 max=20 sort=id",
         "REGISTER id=flat label=Flat", "INGEST id=flat value=0",
         "INGEST id=flat value=0", "FILTER min=0 max=0 sort=mean", "EXIT"])
    add("04_func_mean_range", "functional", "Inclusive means at internal and exterior boundaries.",
        ["REGISTER id=m1 label=MOne", "INGEST id=m1 value=2", "INGEST id=m1 value=4",
         "REGISTER id=m2 label=MTwo", "INGEST id=m2 value=-3", "INGEST id=m2 value=-1",
         "REGISTER id=m3 label=MThree", "INGEST id=m3 value=7", "INGEST id=m3 value=9",
         "FILTER min=-1 max=5 sort=mean", "FILTER min=4 max=8 sort=latest",
         "FILTER min=99 max=100 sort=trend", "EXIT"])
    add("05_func_sort_ties", "functional", "Every sort mode uses the series ID as its final tie-break.",
        ["REGISTER id=c label=Charlie", "REGISTER id=a label=Alpha",
         "REGISTER id=b label=Bravo", "INGEST id=c value=5", "INGEST id=a value=5",
         "INGEST id=b value=5", "INGEST id=c value=5", "INGEST id=a value=5",
         "FILTER min=5 max=5 sort=id", "FILTER min=5 max=5 sort=mean",
         "FILTER min=5 max=5 sort=latest", "FILTER min=5 max=5 sort=trend", "EXIT"])
    add("06_func_topk", "functional", "Stable top-K truncation after full multi-key ordering.",
        ["REGISTER id=e label=Echo", "REGISTER id=d label=Delta",
         "REGISTER id=cc label=Charlie", "REGISTER id=bb label=Bravo",
         "REGISTER id=aa label=Alpha", "INGEST id=e value=9", "INGEST id=d value=1",
         "INGEST id=cc value=4", "INGEST id=bb value=4", "INGEST id=aa value=1",
         "FILTER min=0 max=20 sort=mean top=3", "FILTER min=0 max=20 sort=latest top=1",
         "FILTER min=0 max=20 sort=mean top=64", "EXIT"])
    add("07_func_forecast_up", "functional", "Positive and irregular slopes are truncated integers.",
        ["REGISTER id=up label=Up", "INGEST id=up value=3", "INGEST id=up value=7",
         "INGEST id=up value=11", "FORECAST id=up horizon=4",
         "REGISTER id=mix label=Mixed", "INGEST id=mix value=1",
         "INGEST id=mix value=2", "INGEST id=mix value=4",
         "FORECAST id=mix horizon=2", "EXIT"])
    add("08_func_forecast_neg", "functional", "Negative, flat, and falling continuations.",
        ["REGISTER id=neg label=Negative", "INGEST id=neg value=-10",
         "INGEST id=neg value=-8", "INGEST id=neg value=-6",
         "FORECAST id=neg horizon=3", "REGISTER id=flat2 label=FlatTwo",
         "INGEST id=flat2 value=9", "INGEST id=flat2 value=9",
         "INGEST id=flat2 value=9", "FORECAST id=flat2 horizon=2",
         "REGISTER id=down label=Down", "INGEST id=down value=5",
         "INGEST id=down value=2", "INGEST id=down value=-1",
         "FORECAST id=down horizon=2", "EXIT"])
    add("09_func_rollback_register", "functional", "Rollback removes registered entities in reverse order.",
        ["REGISTER id=r1 label=R1", "REGISTER id=r2 label=R2",
         "REGISTER id=r3 label=R3", "INGEST id=r2 value=5",
         "FILTER min=0 max=5 sort=id", "ROLLBACK steps=3",
         "FILTER min=0 max=5 sort=id", "ROLLBACK steps=1",
         "ROLLBACK steps=1", "EXIT"])
    add("10_func_rollback_mixed", "functional", "Replay inverses restore point values and counts exactly.",
        ["REGISTER id=j1 label=J1", "INGEST id=j1 value=1", "INGEST id=j1 value=2",
         "INGEST id=j1 value=3", "REVISE id=j1 point=2 value=8",
         "REVISE id=j1 point=3 value=9", "FILTER min=0 max=20 sort=id",
         "ROLLBACK steps=4", "FILTER min=0 max=20 sort=id",
         "REVISE id=j1 point=1 value=6", "ROLLBACK steps=2", "EXIT"])
    add("11_edge_empty", "boundary", "Empty repository queries and empty journal behavior.",
        ["", "   ", "FILTER min=-1000000 max=1000000 sort=id",
         "FORECAST id=missing horizon=1", "ROLLBACK steps=1",
         "ROLLBACK steps=0", "FILTER min=0 max=0 top=1", "EXIT"])
    add("12_edge_thresholds", "boundary", "Exact inclusive bounds, exterior values, and reversed range.",
        ["REGISTER id=lo label=Low", "INGEST id=lo value=-5", "INGEST id=lo value=-5",
         "REGISTER id=hi label=High", "INGEST id=hi value=7", "INGEST id=hi value=7",
         "REGISTER id=out label=Outside", "INGEST id=out value=8",
         "FILTER min=-5 max=-5 sort=id", "FILTER min=7 max=7 sort=id",
         "FILTER min=6 max=7 sort=id", "FILTER min=8 max=8 sort=id",
         "FILTER min=7 max=6 sort=id", "EXIT"])
    add("13_edge_extremes", "boundary", "Signed extremes and toward-zero means and medians.",
        ["REGISTER id=bottom label=Bottom", "INGEST id=bottom value=-1000000",
         "INGEST id=bottom value=-999999", "REGISTER id=top label=Top",
         "INGEST id=top value=1000000", "INGEST id=top value=999999",
         "REGISTER id=zero label=Zero", "INGEST id=zero value=-1",
         "INGEST id=zero value=1", "INGEST id=zero value=0",
         "FILTER min=-1000000 max=1000000 sort=mean",
         "FILTER min=1000000 max=1000000 sort=id",
         "FORECAST id=zero horizon=2", "EXIT"])
    add("14_edge_single_ties", "boundary", "Single-point streams tie on trend and reject forecasts.",
        ["REGISTER id=q1 label=Q1", "REGISTER id=q2 label=Q2",
         "REGISTER id=q3 label=Q3", "INGEST id=q1 value=-2",
         "INGEST id=q2 value=4", "INGEST id=q3 value=4",
         "FILTER min=-2 max=4 sort=trend", "FILTER min=4 max=4 sort=mean",
         "FILTER min=4 max=4 sort=latest", "FORECAST id=q1 horizon=1", "EXIT"])
    add("15_cf_early_exits", "control_flow", "Blank lines are skipped and EXIT short-circuits trailing input.",
        ["", "REGISTER id=stop label=Stop", "INGEST id=stop value=2",
         "   ", "FILTER min=0 max=5 sort=id", "EXIT",
         "REGISTER id=ignored label=Ignored", "FILTER min=0 max=5 sort=id"])
    add("16_cf_loop_continue", "control_flow", "Invalid branches continue the loop; recovery resumes state.",
        ["", "", "REGISTER id=loop label=Loop", "INGEST id=loop value=1",
         "FILTER min=0 max=5 sort=id top=0", "INGEST id=loop value=3",
         "REVISE id=loop point=1 value=4", "ROLLBACK steps=2",
         "FILTER min=0 max=5 sort=mean top=1", "FILTER min=0 max=5 sort=id top=64",
         "  ", "EXIT"])
    add("17_err_syntax_args", "error_handling", "Malformed tokens, unknown keys, and numeric bounds.",
        ["REGISTER id=a label=Alpha", "REGISTER id", "BOGUS id=a",
         "INGEST id=a value=1 extra=2", "INGEST id=a value=12x",
         "INGEST id=a value=9999999", "REVISE id=a point=0 value=1",
         "FILTER min=0 max=1 sort=bogus", "FILTER min=abc max=1",
         "ROLLBACK steps=9999", "FORECAST id=a horizon=0", "EXIT"])
    add("18_err_domain_recovery", "error_handling", "Domain failures followed by clean recovery commands.",
        ["INGEST id=missing value=4", "REGISTER id=rec label=Recovery",
         "REGISTER id=rec label=Duplicate", "INGEST id=rec value=5",
         "FORECAST id=rec horizon=2", "REVISE id=rec point=3 value=9",
         "FILTER min=5 max=1 sort=id", "ROLLBACK steps=99",
         "INGEST id=rec value=7", "FILTER min=0 max=7 sort=mean",
         "REVISE id=rec point=1 value=1", "FORECAST id=rec horizon=1", "EXIT"])


def stress_scale():
    lines = []
    ids = ["s{:02d}".format(i) for i in range(1, 21)]
    for index, sid in enumerate(ids):
        lines.append("REGISTER id={} label=Series{}".format(sid, index + 1))
    while len(lines) < 650:
        sid = ids[RNG.randrange(len(ids))]
        choice = RNG.randrange(100)
        if choice < 54:
            lines.append("INGEST id={} value={}".format(sid, RNG.randint(-500, 500)))
        elif choice < 68:
            lines.append("REVISE id={} point={} value={}".format(
                sid, RNG.randint(1, 12), RNG.randint(-500, 500)))
        elif choice < 82:
            low = RNG.randint(-200, 100)
            lines.append("FILTER min={} max={} sort={} top={}".format(
                low, low + RNG.randint(1, 150),
                RNG.choice(["id", "mean", "latest", "trend"]), RNG.randint(1, 8)))
        elif choice < 93:
            lines.append("FORECAST id={} horizon={}".format(sid, RNG.randint(1, 6)))
        else:
            lines.append("ROLLBACK steps={}".format(RNG.randint(1, 4)))
    lines.append("EXIT")
    add("19_stress_scale", "stress", "650 deterministic mixed operations over twenty streams.", lines)


def stress_churn():
    lines = []
    ids = ["c{:02d}".format(i) for i in range(1, 11)]
    for index, sid in enumerate(ids):
        lines.append("REGISTER id={} label=Churn{}".format(sid, index + 1))
    for _ in range(220):
        sid = ids[RNG.randrange(len(ids))]
        choice = RNG.randrange(100)
        if choice < 30:
            lines.append("INGEST id={} value={}".format(sid, RNG.randint(-90, 90)))
        elif choice < 50:
            lines.append("REVISE id={} point={} value={}".format(
                sid, RNG.randint(1, 8), RNG.randint(-90, 90)))
        elif choice < 65:
            lines.append("FILTER min=-20 max=20 sort=latest top=5")
        elif choice < 80:
            lines.append("FORECAST id={} horizon=3".format(sid))
        elif choice < 92:
            lines.append("ROLLBACK steps={}".format(RNG.randint(1, 3)))
        else:
            lines.append("FILTER min={} max={} sort=mean".format(
                RNG.randint(-50, 0), RNG.randint(1, 50)))
    lines.append("EXIT")
    add("20_stress_adversarial_churn", "stress", "Interleaved create/update/query/rollback churn.", lines)


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    for old in CASES.iterdir():
        if old.is_file():
            old.unlink()
    static_cases()
    stress_scale()
    stress_churn()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p352_data_trend_analyzer_plus",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(ENTRIES)))


if __name__ == "__main__":
    main()
