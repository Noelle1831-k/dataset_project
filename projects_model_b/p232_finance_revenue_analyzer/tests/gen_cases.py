"""Deterministic case generator for the Model-B revenue analyzer."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def emit(case_id, tag, lines, description):
    """Write one input case and add its manifest descriptor."""
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / f"{case_id}.in").write_text("\n".join(lines) + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def scale_case():
    """Build a broad deterministic 640-command workload."""
    lines = ["REGISTER id=src{:02d} name=Unit{:02d} category={} target={}".format(
        i, i, ("product", "service", "subscription", "other")[i % 4], 50000 + i * 7000)
        for i in range(1, 21)]
    for step in range(520):
        src = RNG.randint(1, 20)
        if step % 9 == 0:
            lines.append("FILTER min={} max={}".format(RNG.randint(0, 30000), RNG.randint(30001, 200000)))
        elif step % 17 == 0:
            lines.append("REPORT")
        elif step % 5 == 0:
            lines.append("ADJUST id=src{:02d} delta={}".format(src, RNG.randint(0, 9000)))
        else:
            lines.append("BOOK id=src{:02d} amount={}".format(src, RNG.randint(1, 15000)))
    lines.extend(["REMOVE id=src20", "FILTER category=other", "REPORT", "EXIT"])
    return lines


def churn_case():
    """Interleave creation, mutation, removal, rollback and queries."""
    lines = []
    for i in range(8):
        lines.append("REGISTER id=c{} name=Cycle{} category=service target={}".format(i, i, 20000 + i * 5000))
    for cycle in range(14):
        ident = f"c{cycle % 8}"
        lines.append("BOOK id={} amount={}".format(ident, 2500 + cycle * 125))
        lines.append("ADJUST id={} delta={}".format(ident, -1000 if cycle % 3 == 0 else 750))
        lines.append("FILTER category=service min={} max=999999".format(cycle * 500))
        if cycle % 4 == 1:
            lines.append("REMOVE id={}".format(ident))
            lines.append("ROLLBACK")
            lines.append("BOOK id={} amount={}".format(ident, 400 + cycle))
        if cycle % 5 == 0:
            lines.append("REPORT")
        if cycle % 7 == 0:
            lines.append("ROLLBACK")
    lines.extend(["REPORT", "FILTER min=0 max=0", "EXIT"])
    return lines


def main():
    cases = []
    cases.append(emit("01_smoke_basic", "smoke", [
        "REGISTER id=p1 name=Core category=product target=100000",
        "REGISTER id=s1 name=Advisory category=service target=50000",
        "BOOK id=p1 amount=25000", "BOOK id=s1 amount=15000",
        "REPORT", "FILTER category=service", "EXIT",
    ], "Basic registration, bookings, report and category filter."))
    cases.append(emit("02_smoke_workflow", "smoke", [
        "REGISTER id=sub name=Cloud category=subscription target=60000",
        "BOOK id=sub amount=45000", "ADJUST id=sub delta=-5000",
        "REPORT", "ROLLBACK", "REPORT", "QUIT",
    ], "Workflow with adjustment and one rollback."))
    cases.append(emit("03_func_register_book", "functional", [
        "REGISTER id=a name=Alpha category=product target=1000",
        "REGISTER id=b name=Beta category=service target=2000",
        "BOOK id=a amount=500", "BOOK id=b amount=500",
        "BOOK id=a amount=250", "FILTER", "EXIT",
    ], "Bookings accumulate with ranked filter ties."))
    cases.append(emit("04_func_adjust_state", "functional", [
        "REGISTER id=x name=Xray category=other target=100",
        "BOOK id=x amount=80", "ADJUST id=x delta=-30",
        "ADJUST id=x delta=-51", "ADJUST id=x delta=71",
        "REPORT", "EXIT",
    ], "Signed adjustments and non-negative state guard."))
    cases.append(emit("05_func_remove_filter", "functional", [
        "REGISTER id=k name=Keep category=product target=10",
        "REGISTER id=g name=Gone category=product target=10",
        "BOOK id=k amount=7", "BOOK id=g amount=9",
        "REMOVE id=g", "FILTER category=product", "EXIT",
    ], "Removal followed by filter and count reset."))
    cases.append(emit("06_func_rollback_chain", "functional", [
        "REGISTER id=r name=Roll category=service target=100",
        "BOOK id=r amount=20", "BOOK id=r amount=30",
        "ROLLBACK", "REPORT", "ROLLBACK", "REPORT",
        "ROLLBACK", "ROLLBACK", "EXIT",
    ], "Repeated rollback chain down to empty journal."))
    cases.append(emit("07_func_report_stats", "functional", [
        "REGISTER id=o name=One category=product target=100",
        "REGISTER id=t name=Two category=service target=100",
        "REGISTER id=h name=Three category=other target=100",
        "REGISTER id=f name=Four category=other target=100",
        "BOOK id=o amount=10", "BOOK id=t amount=20",
        "BOOK id=h amount=30", "BOOK id=f amount=100",
        "REPORT", "EXIT",
    ], "Even median, mean, p90, outlier and target counters."))
    cases.append(emit("08_func_thresholds", "functional", [
        "REGISTER id=lo name=Low category=product target=100",
        "REGISTER id=hi name=High category=product target=200",
        "BOOK id=lo amount=99", "BOOK id=hi amount=201",
        "FILTER min=99 max=200", "REPORT", "EXIT",
    ], "Inclusive range sweep around exact target values."))
    cases.append(emit("09_func_category_range", "functional", [
        "REGISTER id=p name=Prod category=product target=1000",
        "REGISTER id=s name=Serv category=service target=1000",
        "REGISTER id=u name=Sub category=subscription target=1000",
        "BOOK id=p amount=100", "BOOK id=s amount=700",
        "BOOK id=u amount=300", "FILTER category=subscription",
        "FILTER min=200 max=600", "EXIT",
    ], "Category predicate combined with revenue range."))
    cases.append(emit("10_func_top_tie", "functional", [
        "REGISTER id=z name=Zed category=other target=0",
        "REGISTER id=a name=Ay category=other target=0",
        "REGISTER id=m name=Em category=other target=0",
        "BOOK id=m amount=50", "BOOK id=z amount=50",
        "BOOK id=a amount=50", "FILTER", "REPORT", "EXIT",
    ], "Leaderboard tie resolves by ascending source id."))
    cases.append(emit("11_edge_empty", "boundary", [
        "", "   ", "REPORT", "FILTER", "ROLLBACK", "EXIT",
    ], "Empty-state report and rollback errors with blank lines."))
    cases.append(emit("12_edge_thresholds", "boundary", [
        "REGISTER id=e name=Edge category=product target=100",
        "BOOK id=e amount=99", "REPORT", "BOOK id=e amount=1",
        "REPORT", "BOOK id=e amount=1", "REPORT",
        "FILTER min=100 max=100", "EXIT",
    ], "Less-than, equal and greater-than target sweeps."))
    cases.append(emit("13_edge_zero_extremes", "boundary", [
        "REGISTER id=zero name=Zero category=other target=0",
        "REGISTER id=big name=Big category=product target=1000000000",
        "BOOK id=big amount=1000000000",
        "ADJUST id=zero delta=0", "ADJUST id=zero delta=-1",
        "ADJUST id=big delta=-1000000000", "REPORT", "EXIT",
    ], "Zero target, zero delta and extreme signed values."))
    cases.append(emit("14_edge_single_ties", "boundary", [
        "REGISTER id=one name=Only category=subscription target=7",
        "BOOK id=one amount=7", "REPORT", "FILTER",
        "REGISTER id=two name=Twin category=subscription target=7",
        "BOOK id=two amount=7", "REPORT", "FILTER", "EXIT",
    ], "Single-source metrics followed by a perfect tie."))
    cases.append(emit("15_cf_early_exits", "control_flow", [
        "REGISTER id=q name=Quick category=product target=10",
        "BOGUS id=q", "BOOK id=q amount=1", "EXIT ignored=token",
        "BOOK id=q amount=99", "REPORT",
    ], "Unknown command then early EXIT stops remaining commands."))
    cases.append(emit("16_cf_loop_continue", "control_flow", [
        "", "REGISTER id=l name=Loop category=service target=5",
        "   ", "BOOK id=l amount=1", "FILTER min=2 max=4",
        "BOOK id=l amount=2", "FILTER", "QUIT", "REPORT",
    ], "Blank-line continue, empty filter branch and QUIT break."))
    cases.append(emit("17_err_syntax_args", "error_handling", [
        "REGISTER id=a name=A category=product",
        "REGISTER id=a name=A category=product target=10 extra=1",
        "BOOK id=a amount=1.5", "FILTER min=5 max=1", "REPORT",
        "REGISTER id=a name=A category=product target=10", "EXIT",
    ], "Missing, unknown, decimal and reversed-range arguments."))
    cases.append(emit("18_err_domain_recovery", "error_handling", [
        "REGISTER id=a name=A category=product target=10",
        "REGISTER id=a name=Again category=product target=10",
        "REGISTER id=b name=B category=invalid target=10",
        "BOOK id=missing amount=5", "ADJUST id=a delta=-10",
        "BOOK id=a amount=4", "ADJUST id=a delta=-4",
        "FILTER", "REPORT", "EXIT",
    ], "Duplicate, bad domain value, missing id, state error then recovery."))
    cases.append(emit("19_stress_scale", "stress", scale_case(),
                     "640-command deterministic booking, adjustment and reporting workload."))
    cases.append(emit("20_stress_adversarial_churn", "stress", churn_case(),
                     "Interleaved create, update, remove, rollback and query churn."))
    manifest = {"schema_version": "2.0", "task_id": "p232_finance_revenue_analyzer",
                "default_timeout_ms": 2000, "float_tol": None, "cases": cases}
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} cases")


if __name__ == "__main__":
    main()
