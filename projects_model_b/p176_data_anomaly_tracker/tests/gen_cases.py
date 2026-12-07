"""Deterministic case generator for the Model-B anomaly tracker."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
MANIFEST_CASES = []


def add_case(case_id, tag, description, lines, timeout=2000):
    """Write one .in file and register its manifest entry."""
    body = "\n".join(lines)
    if body:
        body += "\n"
    path = CASES / f"{case_id}.in"
    path.write_text(body, encoding="utf-8")
    MANIFEST_CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    })


def smoke_cases():
    add_case("01_smoke_basic", "smoke", "Register, sample, report and rank.", [
        "REGISTER id=cpu metric=load baseline=50 threshold=10",
        "SAMPLE id=cpu value=65",
        "REPORT id=cpu",
        "FILTER sort=score limit=5",
        "EXIT",
    ])
    add_case("02_smoke_workflow", "smoke", "Two streams, update and journal replay.", [
        "REGISTER id=cpu metric=load baseline=50 threshold=10",
        "SAMPLE id=cpu value=51",
        "REGISTER id=mem metric=memory baseline=20 threshold=5",
        "SAMPLE id=mem value=18 mode=unused",
        "UPDATE id=cpu threshold=2",
        "ROLLBACK steps=2",
        "FILTER",
        "EXIT",
    ])


def functional_cases():
    add_case("03_func_register_duplicate", "functional", "Duplicate and missing lookups.", [
        "REGISTER id=alpha metric=m1 baseline=0 threshold=7",
        "REGISTER id=alpha metric=m2 baseline=0 threshold=3",
        "SAMPLE id=alpha value=7",
        "UPDATE id=ghost baseline=1",
        "REMOVE id=ghost",
    ])
    add_case("04_func_sample_modes", "functional", "All direction policies score independently.", [
        "REGISTER id=both metric=m baseline=10 threshold=8 mode=BOTH",
        "REGISTER id=high metric=m baseline=10 threshold=8 mode=HIGH",
        "REGISTER id=low metric=m baseline=10 threshold=8 mode=LOW",
        "SAMPLE id=both value=3",
        "SAMPLE id=high value=3",
        "SAMPLE id=low value=3",
        "SAMPLE id=both value=25",
        "SAMPLE id=high value=25",
        "SAMPLE id=low value=25",
    ])
    add_case("05_func_update_policy", "functional", "Policy patches refresh the latest score.", [
        "REGISTER id=node metric=temp baseline=100 threshold=20",
        "SAMPLE id=node value=119",
        "UPDATE id=node baseline=90 threshold=10 mode=HIGH",
        "REPORT id=node",
        "UPDATE id=node metric=pressure threshold=1",
        "FILTER metric=pressure sort=alerts",
    ])
    add_case("06_func_remove_filter", "functional", "Removal updates the metric index.", [
        "REGISTER id=r1 metric=latency baseline=10 threshold=4",
        "REGISTER id=r2 metric=latency baseline=10 threshold=4",
        "REGISTER id=r3 metric=errors baseline=0 threshold=2",
        "SAMPLE id=r1 value=14",
        "SAMPLE id=r2 value=8",
        "SAMPLE id=r3 value=0",
        "REMOVE id=r2",
        "FILTER metric=latency sort=id limit=10",
        "FILTER metric=errors",
    ])
    add_case("07_func_sort_ties", "functional", "Primary rank keys and id tie-breaks.", [
        "REGISTER id=zeta metric=m baseline=0 threshold=5",
        "REGISTER id=beta metric=m baseline=0 threshold=10",
        "REGISTER id=alpha metric=m baseline=0 threshold=10",
        "SAMPLE id=zeta value=5",
        "SAMPLE id=beta value=10",
        "SAMPLE id=alpha value=10",
        "SAMPLE id=alpha value=0",
        "FILTER sort=score limit=9",
        "FILTER sort=samples limit=2",
        "FILTER sort=alerts limit=3",
        "FILTER sort=id limit=2",
    ])
    add_case("08_func_report_stats", "functional", "Signed integer mean and lower median.", [
        "REGISTER id=stats metric=signal baseline=0 threshold=100",
        "SAMPLE id=stats value=-5",
        "SAMPLE id=stats value=7",
        "SAMPLE id=stats value=-2",
        "SAMPLE id=stats value=-2",
        "REPORT id=stats",
    ])
    add_case("09_func_rollback_chain", "functional", "Long rollback chain restores earlier snapshots.", [
        "REGISTER id=a metric=m baseline=0 threshold=5",
        "SAMPLE id=a value=9",
        "REGISTER id=b metric=m baseline=0 threshold=3",
        "SAMPLE id=b value=1",
        "REMOVE id=a",
        "ROLLBACK steps=1",
        "ROLLBACK steps=3",
        "FILTER sort=id",
        "ROLLBACK steps=2",
        "FILTER",
    ])
    add_case("10_func_cross_command", "functional", "Alerts accumulate while policies change.", [
        "REGISTER id=x metric=m baseline=50 threshold=10",
        "SAMPLE id=x value=61",
        "SAMPLE id=x value=40",
        "SAMPLE id=x value=70",
        "UPDATE id=x threshold=20 mode=LOW",
        "REPORT id=x",
        "UPDATE id=x baseline=30 threshold=2 mode=BOTH",
        "REPORT id=x",
        "FILTER status=ALERT min_score=9999",
    ])


def boundary_cases():
    add_case("11_edge_empty", "boundary", "Empty registry, empty streams and blank lines.", [
        "",
        "FILTER",
        "FILTER status=ALERT",
        "REGISTER id=empty metric=m baseline=0 threshold=1",
        "REPORT id=empty",
        "REMOVE id=empty",
        "REPORT id=empty",
        "ROLLBACK steps=1",
        "",
    ])
    add_case("12_edge_thresholds", "boundary", "Sweep values immediately below, at and above thresholds.", [
        "REGISTER id=t metric=m baseline=0 threshold=10 mode=BOTH",
        "SAMPLE id=t value=9",
        "SAMPLE id=t value=10",
        "SAMPLE id=t value=11",
        "SAMPLE id=t value=-10",
        "SAMPLE id=t value=-11",
        "REGISTER id=h metric=m baseline=0 threshold=10 mode=HIGH",
        "SAMPLE id=h value=9",
        "SAMPLE id=h value=10",
        "SAMPLE id=h value=-10",
        "REGISTER id=l metric=m baseline=0 threshold=10 mode=LOW",
        "SAMPLE id=l value=9",
        "SAMPLE id=l value=-10",
    ])
    add_case("13_edge_zero_neg_extremes", "boundary", "Bounds, zero mean and capped scores.", [
        "REGISTER id=ext metric=m baseline=1000000000 threshold=1 mode=BOTH",
        "SAMPLE id=ext value=-1000000000",
        "SAMPLE id=ext value=0",
        "SAMPLE id=ext value=1000000000",
        "REPORT id=ext",
        "FILTER min_score=10000 limit=1",
    ])
    add_case("14_edge_single_and_ties", "boundary", "One sample, equal scores and top-K limits.", [
        "REGISTER id=solo metric=m baseline=0 threshold=3",
        "SAMPLE id=solo value=-3",
        "REPORT id=solo",
        "REGISTER id=u1 metric=tie baseline=0 threshold=1",
        "REGISTER id=u2 metric=tie baseline=0 threshold=1",
        "SAMPLE id=u1 value=1",
        "SAMPLE id=u2 value=1",
        "FILTER metric=tie sort=score limit=1",
        "FILTER metric=tie sort=score limit=2",
    ])


def control_cases():
    add_case("15_cf_early_exits", "control_flow", "Invalid EXIT is recoverable; valid EXIT stops input.", [
        "REGISTER id=q metric=m baseline=0 threshold=2",
        "EXIT now",
        "SAMPLE id=q value=4",
        "FILTER",
        "EXIT",
        "SAMPLE id=q value=99",
    ])
    add_case("16_cf_loop_continue_break", "control_flow", "Alternating valid, blank, unknown and recovery lines.", [
        "NOPE",
        "",
        "REGISTER id=alt metric=m baseline=0 threshold=5",
        "FILTER status=NORMAL",
        "SAMPLE id=alt value=5",
        "FILTER status=ALERT",
        "UPDATE id=alt mode=LOW baseline=10",
        "REPORT id=alt",
        "REMOVE id=alt",
        "FILTER",
        "REPORT id=alt",
    ])


def error_cases():
    add_case("17_err_syntax_args", "error_handling", "Malformed key-values, duplicates and ranges.", [
        "REGISTER id=bad metric=m baseline=0 threshold=0",
        "REGISTER id=bad metric=m baseline=0 threshold=2 extra=9",
        "REGISTER id=bad metric=m baseline=x threshold=2",
        "REGISTER id=bad metric=m metric=m baseline=0 threshold=2",
        "REGISTER id=bad metric=m baseline=0 threshold=2 drop=1",
        "SAMPLE id=bad",
        "SAMPLE id=bad value=1 value=2",
        "FILTER limit=0",
        "FILTER sort=nope",
        "ROLLBACK steps=0",
        "REGISTER=oops",
        "FILTER id=bad",
        "EXIT extra",
    ])
    add_case("18_err_domain_recovery", "error_handling", "Domain errors followed by successful recovery.", [
        "SAMPLE id=missing value=3",
        "REPORT id=missing",
        "ROLLBACK steps=1",
        "REGISTER id=good metric=m baseline=10 threshold=4 mode=sideways",
        "REGISTER id=good metric=m baseline=10 threshold=4",
        "SAMPLE id=good value=14",
        "UPDATE id=good mode=LOW",
        "UPDATE id=good threshold=-1",
        "UPDATE id=good metric=ok",
        "REPORT id=good",
        "FILTER status=ALERT",
    ])


def stress_cases():
    lines = []
    for index in range(25):
        lines.append(f"REGISTER id=st{index:02d} metric=group{index % 5} baseline={RNG.randint(-100, 100)} threshold={RNG.randint(1, 50)} mode={('BOTH', 'HIGH', 'LOW')[index % 3]}")
    for index in range(575):
        series = index % 25
        value = RNG.randint(-500, 500)
        lines.append(f"SAMPLE id=st{series:02d} value={value}")
    lines.append("FILTER sort=score limit=100")
    lines.append("REPORT id=st07")
    lines.append("ROLLBACK steps=20")
    add_case("19_stress_scale", "stress", "Twenty-five streams and 575 deterministic readings.", lines, 2000)

    lines = []
    for cycle in range(35):
        ident = f"ch{cycle % 6}"
        lines.append(f"REGISTER id={ident} metric=m{cycle % 4} baseline={cycle * 3} threshold={1 + cycle % 9} mode={('BOTH', 'HIGH', 'LOW')[cycle % 3]}")
        lines.append(f"SAMPLE id={ident} value={RNG.randint(-50, 120)}")
        lines.append(f"UPDATE id={ident} threshold={1 + (cycle + 2) % 11}")
        lines.append("FILTER sort=alerts limit=4")
        lines.append(f"REPORT id={ident}")
        lines.append("ROLLBACK steps=1")
        lines.append(f"SAMPLE id={ident} value={RNG.randint(-80, 140)}")
        lines.append(f"REMOVE id={ident}")
        lines.append("FILTER sort=id")
        if cycle % 4 == 0:
            lines.append("ROLLBACK steps=2")
    add_case("20_stress_adversarial_churn", "stress", "Interleaved create, sample, update, remove, rollback and query cycles.", lines, 2000)


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p176_data_anomaly_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST_CASES,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(MANIFEST_CASES)} cases")


if __name__ == "__main__":
    main()
