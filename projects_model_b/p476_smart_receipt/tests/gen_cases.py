"""Generate deterministic Smart Receipt protocol cases and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
records = []


def add(case_id, tag, lines, description):
    """Persist one input case and append its manifest descriptor."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines) + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    records.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def reg(identifier, merchant, category, amount, date):
    """Build one canonical registration command."""
    return "REGISTER id={} merchant={} category={} amount={} date={}".format(
        identifier, merchant, category, amount, date)


CATS = ("FOOD", "TRAVEL", "OFFICE", "UTILITY", "OTHER")
MERCHANTS = ("Acme", "Corner", "Metro", "Cafe", "Depot", "Books")
DATES = (20240105, 20240229, 20231231, 20240615, 20250101, 20230115)

add("01_smoke_basic", "smoke", [
    reg("R001", "Acme", "FOOD", 1250, 20240105),
    "INSPECT id=R001",
    "FILTER sort=amount order=desc",
    "REPORT",
    "EXIT",
], "Basic registration, inspection and report.")

add("02_smoke_workflow", "smoke", [
    reg("R001", "Market", "FOOD", 3250, 20240101),
    reg("R002", "Rail", "TRAVEL", 8800, 20240103),
    "UPDATE id=R001 amount=2999",
    "REMOVE id=R002",
    "ROLLBACK steps=1",
    "REPORT",
    "EXIT",
], "Mutation workflow with rollback.")

functional = []
functional.append(("03_func_register_inspect", [
    reg("R101", "GreenMart", "FOOD", 415, 20240102),
    reg("R102", "Skyline", "TRAVEL", 19900, 20240103),
    reg("R103", "PaperCo", "OFFICE", 760, 20240104),
    "INSPECT id=R101", "INSPECT id=R102", "INSPECT id=R103",
    "INSPECT id=R999", "EXIT",
], "Register and inspect several categories."))
functional.append(("04_func_update_fields", [
    reg("R110", "OldName", "OTHER", 100, 20240101),
    "UPDATE id=R110 merchant=NewName",
    "UPDATE id=R110 category=TRAVEL amount=2450",
    "UPDATE id=R110 date=20240229",
    "INSPECT id=R110",
    "UPDATE id=R110",
    "UPDATE id=R110 amount=3000 extra=1",
    "EXIT",
], "Partial update paths and rejected edits."))
functional.append(("05_func_remove_restore", [
    reg("R120", "Alpha", "FOOD", 1000, 20240101),
    reg("R121", "Beta", "TRAVEL", 2000, 20240102),
    reg("R122", "Gamma", "OFFICE", 3000, 20240103),
    "REMOVE id=R121", "INSPECT id=R121", "ROLLBACK steps=1",
    "INSPECT id=R121", "REMOVE id=R122", "REMOVE id=R120",
    "ROLLBACK steps=2", "FILTER sort=id", "EXIT",
], "Removal, inspection gap and two-step restoration."))
functional.append(("06_func_filter_sort", [
    reg("R130", "Corner", "FOOD", 500, 20240110),
    reg("R131", "Metro", "TRAVEL", 1200, 20240102),
    reg("R132", "Depot", "OFFICE", 500, 20240103),
    reg("R133", "Cafe", "UTILITY", 0, 20240229),
    reg("R134", "Books", "FOOD", 1200, 20231231),
    "FILTER category=FOOD",
    "FILTER min=500 max=1200 sort=amount order=desc",
    "FILTER sort=date order=asc top=3",
    "FILTER sort=merchant order=asc",
    "FILTER category=OTHER",
    "EXIT",
], "Category, inclusive range, ordering and top-K filters."))
functional.append(("07_func_report_stats", [
    reg("R140", "A", "FOOD", 100, 20240101),
    reg("R141", "B", "FOOD", 200, 20240102),
    reg("R142", "C", "TRAVEL", 300, 20240103),
    reg("R143", "D", "OFFICE", 400, 20240104),
    "REPORT", "UPDATE id=R143 amount=1000", "REPORT", "EXIT",
], "Integer summary statistics and category basis points."))
functional.append(("08_func_sort_ties", [
    reg("R153", "Zeta", "FOOD", 900, 20240101),
    reg("R151", "Beta", "TRAVEL", 900, 20240101),
    reg("R152", "Beta", "OFFICE", 900, 20240101),
    "FILTER sort=amount order=desc",
    "FILTER sort=amount order=asc",
    "FILTER sort=merchant order=desc",
    "FILTER sort=id order=desc top=2",
    "EXIT",
], "Multi-key tie breaking in both directions."))
functional.append(("09_func_rollback_chain", [
    reg("R160", "One", "FOOD", 111, 20240101),
    reg("R161", "Two", "FOOD", 222, 20240102),
    "UPDATE id=R160 amount=999",
    "REMOVE id=R161",
    "ROLLBACK steps=2", "REPORT",
    "ROLLBACK steps=3", "REPORT",
    "ROLLBACK steps=9", "REPORT", "EXIT",
], "Deep rollback chain including insufficient history."))
functional.append(("10_func_cross_command", [
    reg("R170", "Cafe", "FOOD", 550, 20240101),
    reg("R171", "Rail", "TRAVEL", 1500, 20240102),
    reg("R172", "Ink", "OFFICE", 250, 20240103),
    "FILTER category=FOOD sort=id",
    "UPDATE id=R171 amount=250",
    "REMOVE id=R172",
    "FILTER min=250 max=1500 sort=amount order=desc",
    "ROLLBACK steps=2",
    "REPORT",
    "INSPECT id=R171", "EXIT",
], "State carries across filter, update, remove and rollback."))
for case_id, lines, desc in functional:
    add(case_id, "functional", lines, desc)

add("11_edge_empty", "boundary", ["", "   ", "\t", ""],
    "Blank-only stream ends at EOF with no output.")
add("12_edge_thresholds", "boundary", [
    reg("R200", "Zero", "FOOD", 0, 20240101),
    reg("R201", "Low", "FOOD", 99, 20240102),
    reg("R202", "At", "TRAVEL", 100, 20240103),
    reg("R203", "High", "OFFICE", 200, 20240104),
    reg("R204", "Over", "UTILITY", 201, 20240105),
    "FILTER min=100 max=200 sort=amount",
    "FILTER min=200 max=200 top=1",
    "FILTER top=0",
    "ROLLBACK steps=0",
    "FILTER max=100 sort=amount order=desc", "EXIT",
], "Inclusive min/max boundaries, top zero and rollback zero.")
add("13_edge_zero_neg_extremes", "boundary", [
    reg("R210", "MaxPay", "OTHER", 100000000, 20240229),
    reg("R211", "Leap", "FOOD", 0, 20000229),
    reg("R212", "BadLeap", "FOOD", 1, 20230229),
    reg("R213", "TooMuch", "FOOD", 100000001, 20240101),
    reg("R214", "Negative", "FOOD", -1, 20240101),
    "INSPECT id=R210", "INSPECT id=R211",
    "FILTER sort=amount order=desc top=1000", "EXIT",
], "Largest amount, leap dates, zero and rejected extremes.")
add("14_edge_single_and_ties", "boundary", [
    reg("R220", "Solo", "UTILITY", 777, 20240101),
    "FILTER", "FILTER sort=amount order=desc top=1",
    "FILTER min=778", "INSPECT id=R220", "REPORT",
    "UPDATE id=R220 amount=777", "REPORT", "EXIT",
], "Single record, equal-value update and empty cuts.")

add("15_cf_early_exits", "control_flow", [
    reg("R300", "Before", "FOOD", 100, 20240101),
    "INSPECT id=R300",
    "EXIT",
    "REMOVE id=R300", "REPORT",
    reg("AFTER", "Ignored", "FOOD", 200, 20240102),
], "EXIT stops processing even with trailing commands.")
add("16_cf_loop_continue_break", "control_flow", [
    "", "UNKNOWNCMD x=1", "REGISTER broken", "INSPECT",
    reg("R310", "StillHere", "TRAVEL", 400, 20240101),
    "EXIT", "REMOVE id=R310",
], "Blank and failing lines are skipped, then EXIT breaks the loop.")

add("17_err_syntax_args", "error_handling", [
    "REGISTER id=R400 merchant",
    reg("R400", "Shop", "FOOD", 100, 20240101).replace("merchant=Shop", "merchant=Shop id=R401"),
    "REGISTER id=R401 merchant=Shop category=FOOD amount=abc date=20240101",
    "INSPECT",
    "FILTER wat=1",
    "UPDATE id=R401",
    reg("R401", "Shop", "FOOD", 100, 20240101),
    "INSPECT id=R401", "EXIT",
], "Syntax, duplicate key and argument failures followed by recovery.")
add("18_err_domain_recovery", "error_handling", [
    reg("R410", "Stable", "FOOD", 250, 20240101),
    reg("R410", "Again", "TRAVEL", 300, 20240102),
    "UPDATE id=R499 amount=1",
    "REMOVE id=R499",
    "UPDATE id=R410 category=FOODS",
    reg("R411", "BadDate", "FOOD", 1, 20230229),
    "ROLLBACK steps=9",
    "INSPECT id=R410",
    "REMOVE id=R410", "UPDATE id=R410 amount=9",
    "ROLLBACK steps=1", "INSPECT id=R410",
    "FILTER sort=id", "EXIT",
], "Domain failures preserve state and permit journal recovery.")

stress = []
for index in range(40):
    stress.append(reg("S{:03d}".format(index), MERCHANTS[index % 6],
                     CATS[index % 5], (index * 37) % 10000,
                     DATES[index % 6]))
active = ["S{:03d}".format(i) for i in range(40)]
next_id = 40
for step in range(560):
    phase = step % 8
    if phase == 0:
        identifier = RNG.choice(active)
        stress.append("UPDATE id={} amount={}".format(identifier, (step * 53) % 12000))
    elif phase == 1:
        stress.append("FILTER category={} min={} sort=amount order=desc top={}".format(
            CATS[step % 5], (step * 17) % 5000, 1 + step % 9))
    elif phase == 2:
        stress.append("REPORT")
    elif phase == 3:
        stress.append("INSPECT id={}".format(RNG.choice(active)))
    elif phase == 4 and active:
        choice = RNG.randrange(len(active))
        stress.append("REMOVE id={}".format(active[choice]))
        active.pop(choice)
    elif phase == 5:
        stress.append("ROLLBACK steps={}".format(1 + step % 3))
    elif phase == 6:
        identifier = "S{:03d}".format(next_id)
        next_id += 1
        stress.append(reg(identifier, MERCHANTS[step % 6], CATS[step % 5],
                          (step * 41) % 15000, DATES[step % 6]))
        if len(active) < 120:
            active.append(identifier)
    else:
        stress.append("FILTER min={} max={} sort=date order=asc top=12".format(
            step % 3000, 9000 + step % 3000))
stress.extend(["REPORT", "EXIT"])
add("19_stress_scale", "stress", stress,
    "Six hundred command stream exercising registry, journal and reports at scale.")

churn = []
for cycle in range(60):
    identifier = "C{:03d}".format(cycle)
    churn.append(reg(identifier, MERCHANTS[cycle % 6], CATS[cycle % 5],
                     RNG.randrange(0, 5000), DATES[cycle % 6]))
    churn.append("UPDATE id={} amount={}".format(identifier, RNG.randrange(0, 7000)))
    churn.append("INSPECT id={}".format(identifier))
    churn.append("FILTER category={} sort=amount order=desc top=5".format(CATS[cycle % 5]))
    churn.append("REMOVE id={}".format(identifier))
    churn.append("ROLLBACK steps=2")
    if cycle % 3 == 0:
        churn.append("ROLLBACK steps=1")
    if cycle % 5 == 0:
        churn.append("UPDATE id=missing{} amount=1".format(cycle))
    if cycle % 7 == 0:
        churn.append("REPORT")
churn.extend(["FILTER sort=id top=8", "REPORT", "EXIT"])
add("20_stress_adversarial_churn", "stress", churn,
    "Interleaved create, edit, inspect, remove, rollback and report cycles.")

(CASES.parent / "manifest.json").write_text(json.dumps({
    "schema_version": "2.0",
    "task_id": "p476_smart_receipt",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": records,
}, indent=2) + "\n", encoding="utf-8")
print("generated", len(records), "cases")
