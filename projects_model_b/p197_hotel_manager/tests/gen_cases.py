"""Generate deterministic Hotel Manager protocol cases and manifest."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
SEED = 7777
RNG = random.Random(SEED)
CASE_ROWS = []


def add_case(name, tag, lines, description):
    """Materialize an input file and append a manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    body = "\n".join(lines).rstrip("\n") + "\n"
    path = CASES / f"{name}.in"
    path.write_text(body, encoding="utf-8")
    CASE_ROWS.append({
        "id": name,
        "tag": tag,
        "in_file": f"cases/{name}.in",
        "out_file": f"cases/{name}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def booking(identity, kind, nights, guests, rate):
    """Render one BOOK command."""
    return f"BOOK id={identity} type={kind} nights={nights} guests={guests} rate={rate}"


def step_suite():
    """Functional workflow spanning every command and rollback chain."""
    return [
        "INIT cash=100000 rooms=14 staff=4",
        booking("H1", "standard", 3, 2, 6500),
        booking("H2", "deluxe", 2, 3, 9500),
        "MODIFY id=H1 nights=4 guests=2 rate=7000",
        "STEP days=2",
        "CANCEL id=H2",
        "REPORT",
        "ROLLBACK steps=2",
        "REPORT",
    ]


def build_stress():
    """Deterministic 527-line scale workload with repeated lifecycle churn."""
    lines = ["INIT cash=250000 rooms=200 staff=12"]
    for index in range(200):
        kind = ("standard", "deluxe", "suite")[index % 3]
        guests = (2, 3, 4)[index % 3]
        lines.append(booking(f"S{index:03d}", kind, 1 + index % 4,
                             guests, 3000 + (index % 17) * 250))
        lines.append("STEP days=1")
        if index % 3 == 0:
            lines.append("REPORT")
        if index % 5 == 0:
            lines.append(f"CANCEL id=S{index:03d}")
        if index % 11 == 0:
            lines.append("ROLLBACK steps=1")
    return lines


def build_churn():
    """Deterministic 664-line alternating create/update/cancel/rollback test."""
    lines = ["INIT cash=500000 rooms=200 staff=20"]
    for index in range(130):
        lines.append(booking(f"C{index:03d}", "standard", 3, 2,
                             5000 + index))
        lines.append(f"MODIFY id=C{index:03d} nights=4 guests=1 "
                     f"rate={6000 + index}")
        lines.append("STEP days=1")
        if index % 2 == 1:
            lines.append(f"CANCEL id=C{index:03d}")
        lines.append("ROLLBACK steps=1")
        if index % 10 == 0:
            lines.append("REPORT")
    return lines


add_case("01_smoke_basic", "smoke", [
    "INIT cash=50000 rooms=10 staff=2",
    booking("ALPHA", "standard", 2, 2, 6000),
    "STEP days=1",
    "REPORT",
], "Initialize, book, advance one day, report, exit at EOF.")

add_case("02_smoke_workflow", "smoke", [
    "INIT cash=200000 rooms=12 staff=4",
    booking("W101", "deluxe", 3, 3, 9500),
    booking("W102", "suite", 2, 4, 15000),
    "MODIFY id=W101 nights=4 guests=2 rate=10000",
    "STEP days=2",
    "REPORT",
], "Core booking-modify-step-report workflow.")

add_case("03_func_initialize", "functional", [
    "REPORT",
    "INIT cash=0 rooms=1 staff=1",
    "REPORT",
    "INIT cash=999999999 rooms=500 staff=200",
    "REPORT",
], "Uninitialized guard and full hotel reinitialization boundary.")

add_case("04_func_room_types", "functional", [
    "INIT cash=100000 rooms=9 staff=3",
    booking("R1", "standard", 2, 2, 4000),
    booking("R2", "deluxe", 2, 3, 7000),
    booking("R3", "suite", 2, 4, 11000),
    booking("R4", "standard", 2, 3, 4000),
    "REPORT",
], "All three room types and per-type guest capacity rejection.")

add_case("05_func_modify", "functional", [
    "INIT cash=20000 rooms=6 staff=2",
    booking("M1", "standard", 5, 2, 4000),
    "STEP days=2",
    "MODIFY id=M1 nights=3 guests=2 rate=7000",
    "MODIFY id=M1 nights=2 guests=2 rate=7000",
    "MODIFY id=M1 nights=6 guests=1 rate=8000",
    "REPORT",
], "Modify consumes elapsed nights and rejects a zero remaining stay.")

add_case("06_func_cancel", "functional", [
    "INIT cash=90000 rooms=8 staff=2",
    booking("X1", "standard", 4, 2, 8000),
    booking("X2", "deluxe", 1, 2, 6000),
    "CANCEL id=X1",
    "STEP days=1",
    "CANCEL id=X2",
    "CANCEL id=X1",
    "REPORT",
], "Cancellation fee, completed-stay cancellation rejection, and counters.")

add_case("07_func_step_math", "functional", [
    "INIT cash=0 rooms=12 staff=1",
    booking("P1", "standard", 1, 2, 5000),
    booking("P2", "standard", 2, 2, 5000),
    booking("P3", "standard", 3, 2, 5000),
    booking("P4", "standard", 4, 2, 5000),
    booking("P5", "standard", 5, 2, 5000),
    "STEP days=1",
    "REPORT",
    "STEP days=2",
    "REPORT",
], "Staff overload penalty, nightly revenue, and completion transitions.")

add_case("08_func_rollback_chain", "functional", [
    "INIT cash=10000 rooms=5 staff=2",
    booking("B1", "standard", 3, 2, 5000),
    "MODIFY id=B1 nights=4 guests=1 rate=6500",
    "STEP days=1",
    "CANCEL id=B1",
    "ROLLBACK steps=4",
    "REPORT",
    booking("B2", "suite", 2, 2, 9000),
    "ROLLBACK steps=1",
    "REPORT",
], "Four-step replay then one-step replay to the initial hotel state.")

add_case("09_func_metrics", "functional", [
    "INIT cash=7000 rooms=10 staff=2",
    booking("Z9", "standard", 2, 2, 7000),
    booking("A1", "standard", 2, 2, 7000),
    booking("M5", "standard", 2, 2, 5000),
    "REPORT",
    "CANCEL id=M5",
    "REPORT",
], "Mean, median, occupancy basis points, and lexical top-booking tie.")

add_case("10_func_inventory", "functional", [
    "INIT cash=15000 rooms=5 staff=1",
    booking("I1", "standard", 1, 1, 3000),
    booking("I2", "standard", 1, 2, 3000),
    booking("I3", "standard", 1, 1, 3000),
    booking("I4", "deluxe", 1, 3, 6000),
    booking("I5", "deluxe", 1, 3, 6000),
    booking("I6", "suite", 1, 4, 9000),
    "REPORT",
    "STEP days=1",
    "REPORT",
], "Derived inventory buckets and FULL responses after room exhaustion.")

add_case("11_edge_empty", "boundary", ["", "   ", "\t", "QUIT", "INIT cash=1 rooms=1 staff=1"],
         "Blank lines are ignored and QUIT stops before trailing input.")

add_case("12_edge_thresholds", "boundary", [
    "INIT cash=0 rooms=2 staff=1",
    booking("T1", "standard", 30, 2, 1000000),
    booking("T2", "standard", 1, 2, 1),
    "REPORT",
    "STEP days=30",
    "REPORT",
    "STEP days=0",
    "STEP days=31",
    "ROLLBACK steps=64",
    "REPORT",
], "Exact night, rate, room, day, and journal-count threshold sweeps.")

add_case("13_edge_zero_neg_extremes", "boundary", [
    "INIT cash=0 rooms=1 staff=1",
    booking("Z1", "suite", 1, 4, 1),
    "STEP days=1",
    "REPORT",
    "INIT cash=-1 rooms=1 staff=1",
    "INIT cash=0 rooms=0 staff=1",
    "INIT cash=0 rooms=1 staff=-1",
    "STEP days=-1",
    booking("Z2", "suite", -1, 4, 1),
    "ROLLBACK steps=-1",
    "REPORT",
], "Negative and zero extremes followed by state-preserving queries.")

add_case("14_edge_single_and_ties", "boundary", [
    "INIT cash=10 rooms=1 staff=1",
    booking("ONLY", "suite", 1, 1, 5000),
    "REPORT",
    "MODIFY id=ONLY nights=1 guests=4 rate=5000",
    "REPORT",
    "CANCEL id=ONLY",
    "REPORT",
], "Single-sample statistics and an unchanged-rate tie case.")

add_case("15_cf_early_exits", "control_flow", [
    "INIT cash=100 rooms=4 staff=1",
    "REPORT",
    "EXIT",
    "INIT cash=999 rooms=9 staff=9",
    booking("AFTER", "suite", 1, 1, 100),
], "EXIT short-circuits the loop before trailing commands execute.")

add_case("16_cf_loop_recovery", "control_flow", [
    "",
    "REPORT",
    "INIT cash=1000 rooms=6 staff=2",
    booking("L1", "standard", 1, 1, 1000),
    "NOPE key=value",
    "",
    "STEP days=1",
    "CANCEL id=MISSING",
    "REPORT",
    "QUIT",
    booking("L2", "suite", 1, 1, 1000),
], "Blank-line continue, invalid-command guard, recovery, and QUIT break.")

add_case("17_err_syntax_args", "error_handling", [
    "INIT cash=1 rooms=2 staff=1 extra=1",
    "INIT cash=1 rooms=2",
    "INIT cash=1 rooms=2 staff=1",
    "BOOK id=Q type=standard nights=1 guests=2",
    "BOOK id=Q type=standard nights=1 guests=2 rate=100 rate=200",
    "BOOK id=Q type standard nights=1 guests=2 rate=100",
    "REPORT x=1",
    "REPORT",
], "Unknown fields, missing fields, duplicate tokens, and malformed REPORT.")

add_case("18_err_domain_recovery", "error_handling", [
    "INIT cash=1000 rooms=2 staff=1",
    booking("R1", "standard", 2, 3, 3000),
    booking("R1", "standard", 2, 2, 3000),
    booking("R1", "standard", 2, 2, 3000),
    booking("R2", "standard", 2, 2, 3000),
    "CANCEL id=R2",
    booking("R2", "suite", 1, 4, 5000),
    "MODIFY id=R2 nights=0 guests=4 rate=5000",
    "CANCEL id=R2",
    "MODIFY id=R2 nights=2 guests=1 rate=5000",
    "REPORT",
], "Domain failures followed by valid recovery and terminal-state guards.")

add_case("19_stress_scale", "stress", build_stress(),
         "527 deterministic commands exercising repeated books, steps, reports, cancels, and rollbacks.")
add_case("20_stress_adversarial_churn", "stress", build_churn(),
         "664 deterministic commands alternating updates, cancellations, and immediate rollback.")

if __name__ == "__main__":
    manifest = {
        "schema_version": "2.0",
        "task_id": "p197_hotel_manager",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASE_ROWS,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    assert len(CASE_ROWS) == 20, "case count must be 20"
    tags = {row["tag"] for row in CASE_ROWS}
    assert tags == {"smoke", "functional", "boundary", "control_flow",
                    "error_handling", "stress"}
    assert 500 <= len(build_stress()) <= 800
    assert 500 <= len(build_churn()) <= 800
