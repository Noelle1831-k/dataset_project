"""Deterministic 22-case semantic-preservation suite generator."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
SPECS = []


def add_case(case_id, tag, lines, description):
    text = "\n".join(lines)
    if text:
        text += "\n"
    SPECS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    (CASE_DIR / (case_id + ".in")).write_text(text, encoding="utf-8")


add_case("01_smoke_basic", "smoke", [
    "ADD P1 Widget 10000 6000",
    "ADD P2 Gadget 20000 15000 electronics",
    "LIST", "RANK 2", "REPORT", "UNDO", "LIST", "QUIT",
], "Basic CRUD, listing, ranking, aggregate report, and undo.")

add_case("02_smoke_workflow", "smoke", [
    "ADD A Alpha 50000 20000 core",
    "ADD B Beta 30000 25000 core",
    "UPDATE A 60000 24000",
    "RANK 5 core", "REPORT core", "DELETE B", "UNDO", "QUIT",
], "Full add-update-rank-report-delete-undo workflow.")

add_case("03_func_crud", "functional", [
    "ADD K1 Keyboard 80000 52000 hardware",
    "ADD K2 Cable 12000 3000 hardware",
    "UPDATE K1 90000 50000",
    "DELETE K2", "LIST", "QUIT",
], "Stateful add, update, and delete transitions.")

add_case("04_func_list_filter", "functional", [
    "ADD S1 Soup 1500 700 food",
    "ADD S2 Salad 2200 900 food",
    "ADD T1 Towel 4000 1500 home",
    "ADD T2 Soap 900 300 home",
    "LIST food", "LIST home", "LIST missing", "LIST", "QUIT",
], "Category filtering and empty filtered listings.")

add_case("05_func_rank_ties", "functional", [
    "ADD T1 One 10000 7000",
    "ADD T2 Two 20000 14000",
    "ADD T3 Three 10000 7000",
    "ADD T4 Four 10000 12000",
    "ADD T5 Five 1 0",
    "RANK 3", "RANK 10", "QUIT",
], "Margin ties broken by profit then ascending id.")

add_case("06_func_report_aggregate", "functional", [
    "ADD A A 10000 6000",
    "ADD B B 30000 24000",
    "ADD C C 5000 4000",
    "REPORT", "REPORT general", "QUIT",
], "Weighted aggregate margin, averages, best and worst.")

add_case("07_func_undo_update", "functional", [
    "ADD U1 Item 10000 5000",
    "UPDATE U1 20000 18000",
    "LIST", "UNDO", "LIST", "REPORT", "QUIT",
], "Undo restores the exact pre-update snapshot.")

add_case("08_func_undo_delete_add", "functional", [
    "ADD X1 First 7000 2000",
    "ADD X2 Second 8000 5000",
    "DELETE X1", "UNDO", "LIST",
    "ADD X1 Duplicate 1000 0", "ADD X1 Again 1000 0",
    "UNDO", "UNDO", "LIST", "QUIT",
], "Delete undo, duplicate rejection, and LIFO unwinding.")

add_case("09_func_cross_state", "functional", [
    "ADD P1 Ace 40000 14000 alpha",
    "ADD P2 Bee 30000 18000 beta",
    "ADD P3 Cee 50000 30000 alpha",
    "RANK 2 alpha", "UPDATE P2 35000 20000",
    "REPORT beta", "DELETE P1", "REPORT alpha", "UNDO", "QUIT",
], "Cross-command state, category rank, and report changes.")

add_case("10_func_negative_margin", "functional", [
    "ADD N1 Loss 3000 4000",
    "ADD N2 Tiny 7 10",
    "ADD N3 BreakEven 5000 5000",
    "ADD N4 FreeCost 900 0",
    "LIST", "RANK 4", "REPORT", "QUIT",
], "Negative margins use truncation toward zero.")

add_case("11_edge_empty", "boundary", ["", "   ", "\t", "QUIT"], "Empty and whitespace-only input.")

add_case("12_edge_thresholds", "boundary", [
    "ADD E1 Unit 1 1",
    "ADD E2 UnitLoss 1 2",
    "ADD E3 UnitGain 1 0",
    "ADD E4 ZeroCost 1000000000 0",
    "RANK 1", "RANK 2", "RANK 99", "REPORT", "QUIT",
], "Exact equality, unit revenue, and ranked limit thresholds.")

add_case("13_edge_zero_neg_extremes", "boundary", [
    "ADD Z1 HugeLoss 1 1000000000",
    "ADD Z2 MaxBoth 1000000000 1000000000",
    "ADD Z3 Bad 0 10",
    "ADD Z4 Bad 1000000001 1",
    "ADD Z5 Bad 10 -1",
    "LIST", "REPORT", "RANK 5", "QUIT",
], "Zero, negative, and maximum integer boundaries.")

add_case("14_edge_single_and_ties", "boundary", [
    "ADD Q1 Only 12345 2345",
    "RANK 1", "RANK 0", "RANK -1", "LIST none", "REPORT none",
    "DELETE Q1", "REPORT", "RANK 2", "QUIT",
], "Single item, tie limits, zero/negative k, and empty reports.")

add_case("15_cf_early_exits", "control_flow", [
    "", "ADD G1 Guard 1000 400", "QUIT", "ADD G2 Never 2000 1",
    "DELETE G1", "RANK 5", "REPORT",
], "QUIT stops processing immediately despite trailing commands.")

add_case("16_cf_loop_continue_break", "control_flow", [
    "BOGUS", "ADD", "ADD B1 Bad 1", "ADD B2 Good 1000 250",
    "ADD B3 Good 2000 1500", "UPDATE B3 2500 500",
    "UPDATE B1 10 2", "DELETE B3", "DELETE B3",
    "UNDO", "UNDO", "UPDATE B2 3000 2400", "LIST",
    "RANK 2", "REPORT", "UNDO", "REPORT", "QUIT",
], "Guard clauses, repeated failures, and recovery loops.")

add_case("17_cf_short_circuit", "control_flow", [
    "ADD C1 Cake 9000 3000 food",
    "ADD C1 Cake2 1000 500 food",
    "LIST food", "ADD C2 Cola 2000 1500 drink",
    "UPDATE C2 0 10", "UPDATE C2 2500 1000",
    "RANK 1 food", "RANK 1 drink", "DELETE C1", "REPORT food",
    "UNDO", "REPORT food", "QUIT",
], "Alternating validation branches and filtered queries.")

add_case("18_err_syntax_args", "error_handling", [
    "ADD", "ADD L1 Too Many Args Here 10 20",
    "ADD L2 Name x 100", "ADD L2 Name 1 2 3 4",
    "ADD bad! Name 10 20", "ADD L3 Name abc 20",
    "ADD L4 Name 10 20 bad!cat", "UPDATE", "UPDATE L4 10",
    "DELETE", "UNDELETE L4", "RANK", "RANK x", "RANK 1 x",
    "REPORT extra", "QUIT extra", "LIST",
], "Malformed syntax, argument types, and unknown commands.")

add_case("19_err_domain_recovery", "error_handling", [
    "ADD D1 Good 10000 4000",
    "ADD D1 Again 5000 1000", "UPDATE D1 12000 3000",
    "DELETE D1", "DELETE D1", "UPDATE D1 100 50",
    "ADD D2 Fresh 4000 1000", "UPDATE D2 0 0",
    "UPDATE D2 4500 1500", "UNDO", "UNDO", "REPORT", "QUIT",
], "Duplicates and missing ids rejected, then valid recovery.")

add_case("20_err_undo_recovery", "error_handling", [
    "UNDO", "ADD R1 Alpha 5000 2000", "UNDO", "UNDO",
    "ADD R2 Beta 7000 3500", "UPDATE R2 8000 2000",
    "UNDO", "DELETE R2", "UNDO", "REPORT", "LIST", "QUIT",
], "Empty/over-deep undo stack followed by state recovery.")

rng = random.Random(2026)
lines = []
for i in range(24):
    lines.append("ADD P%02d Prod%02d %d %d cat%d" % (
        i, i, 1000 + i * 37, 400 + i * 19, i % 4))
for step in range(560):
    choice = rng.randrange(10)
    pid = "P%02d" % rng.randrange(24)
    if choice < 4:
        lines.append("UPDATE %s %d %d" % (pid, rng.randrange(1, 9000), rng.randrange(0, 8000)))
    elif choice < 6:
        lines.append("DELETE " + pid)
    elif choice < 7:
        lines.append("UNDO")
    elif choice < 9:
        lines.append("RANK %d cat%d" % (rng.randrange(1, 8), rng.randrange(4)))
    else:
        lines.append("REPORT cat%d" % rng.randrange(4))
lines.append("QUIT")
add_case("21_stress_scale", "stress", lines, "Deterministic 600-command mixed workload.")

lines = []
for i in range(18):
    lines.append("ADD A%02d Item%02d %d %d" % (i, i, 3000 + i * 101, 1000 + i * 71))
for step in range(520):
    action = rng.randrange(12)
    pid = "A%02d" % rng.randrange(22)
    if action == 0:
        lines.append("ADD A%02d Clone%02d %d %d" % (rng.randrange(30), step, 4000 + step, step))
    elif action < 5:
        lines.append("UPDATE %s %d %d" % (pid, 2000 + rng.randrange(3000), rng.randrange(2000)))
    elif action < 7:
        lines.append("DELETE " + pid)
    elif action < 9:
        lines.append("UNDO")
    elif action < 10:
        lines.append("LIST")
    elif action < 11:
        lines.append("RANK %d" % rng.randrange(1, 20))
    else:
        lines.append("REPORT")
lines.append("QUIT")
add_case("22_stress_adversarial_churn", "stress", lines, "Adversarial add/update/delete/undo churn with duplicate pressure.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p278_profit_margin_analyzer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": SPECS,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(SPECS), "cases")
