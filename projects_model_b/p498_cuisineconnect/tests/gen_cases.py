#!/usr/bin/env python3
"""Deterministic semantic-preservation corpus for CuisineConnect."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)


def reg(did, rest, price, prep, tags=None):
    line = f"REGISTER id={did} rest={rest} price={price} prep={prep}"
    return line + (f" tags={tags}" if tags else "")


def order(oid, did, qty=None, mode=None, slot=0, note=None):
    line = f"ORDER id={oid} dish={did}"
    if qty is not None:
        line += f" qty={qty}"
    if mode is not None:
        line += f" mode={mode}"
    return line + f" slot={slot}" + (f" note={note}" if note else "")


def add(cases, cid, tag, lines, description):
    cases.append({"id": cid, "tag": tag, "lines": lines, "description": description})


def build_cases():
    cases = []
    add(cases, "01_smoke_basic", "smoke", [
        reg("D1", "R1", 1200, 10, "vegan,spicy"),
        reg("D2", "R2", 800, 5, "glutenfree"),
        order("O1", "D1", 2, "delivery", 30, "less-spice"),
        "REPORT top=2", "FILTER id=D2", "EXIT",
    ], "Menu registration, scheduling, report, and indexed lookup.")
    add(cases, "02_smoke_workflow", "smoke", [
        reg("D1", "R1", 1000, 8, "vegan"),
        reg("D2", "R2", 1500, 15, "spicy"),
        order("O1", "D1", 2, "pickup", 18),
        order("O2", "D2", 1, "delivery", 40),
        "MODIFY id=O2 qty=3 mode=pickup slot=40 note=no-onion",
        "FILTER type=order sort=total order=desc",
        "CANCEL id=O1", "ROLLBACK steps=2", "REPORT top=2", "EXIT",
    ], "Cross-command workflow with modification and chained rollback.")
    add(cases, "03_func_register", "functional", [
        reg("D1", "R1", 1000, 10, "vegan"),
        reg("D1", "R9", 900, 9),
        reg("D2", "R1", 100, 5, "keto"),
        reg("D3", "R2", 100, 5, "unknown"),
        "FILTER sort=id", "FILTER tag=vegan", "EXIT",
    ], "Registration indexing, duplicate rejection, and bad tag handling.")
    add(cases, "04_func_order_lifecycle", "functional", [
        reg("D1", "R1", 1000, 20, "vegan"),
        order("O1", "D1", 2, "delivery", 34),
        order("O1", "D1", 2, "delivery", 35),
        order("O1", "D1", 1, "pickup", 40),
        order("O2", "X1", 1, "pickup", 100),
        order("O2", "D1", 0, "pickup", 100),
        order("O2", "D1", 1, "drone", 100),
        order("O2", "D1", None, "delivery", 100),
        "FILTER type=order sort=id", "REPORT top=1", "EXIT",
    ], "Lead-window threshold, duplicate id, missing dish, and defaults.")
    add(cases, "05_func_modify", "functional", [
        reg("D1", "R1", 1000, 20, "vegan"),
        order("O1", "D1", 2, "delivery", 35),
        "MODIFY id=O1 qty=3", "MODIFY id=O1 mode=pickup slot=30",
        "MODIFY id=O1 note=extra-sauce", "MODIFY id=O1 slot=20",
        "MODIFY id=O1", "MODIFY id=O9 qty=2",
        "CANCEL id=O1", "MODIFY id=O1 qty=2", "REPORT top=1", "EXIT",
    ], "Modification branches, queue policy, no-change, and inactive guard.")
    add(cases, "06_func_cancel", "functional", [
        reg("D1", "R1", 500, 10, "vegan"),
        reg("D2", "R2", 700, 10, "spicy"),
        order("O1", "D1", 1, "pickup", 30),
        order("O2", "D2", 1, "delivery", 30),
        "CANCEL id=O1", "CANCEL id=O1",
        "FILTER type=order status=cancelled",
        "FILTER type=order status=active",
        "ROLLBACK steps=1", "FILTER type=order status=active",
        "REPORT top=2", "EXIT",
    ], "Cancellation status changes can be undone by a snapshot rollback.")
    add(cases, "07_func_filter_dishes", "functional", [
        reg("D1", "R1", 900, 12, "vegan,spicy"),
        reg("D2", "R1", 400, 5, "glutenfree"),
        reg("D3", "R2", 700, 20, "spicy"),
        reg("D4", "R1", 400, 5, "vegan"),
        reg("D5", "R2", 1100, 8, "keto"),
        "FILTER rest=R1 sort=price order=desc top=3",
        "FILTER minprep=12", "FILTER tag=vegan maxprice=1000",
        "FILTER sort=prep top=2", "FILTER sort=bad", "FILTER top=0", "EXIT",
    ], "Dish predicates, descending primary sort, id tie-break, and top-K.")
    add(cases, "08_func_filter_orders", "functional", [
        reg("D1", "R1", 500, 5, "spicy"),
        reg("D2", "R2", 900, 10, "vegan"),
        reg("D3", "R1", 100, 0),
        order("O1", "D1", 2, "pickup", 15),
        order("O2", "D2", 1, "delivery", 25),
        order("O3", "D3", 9, "pickup", 10),
        order("O4", "D1", 1, "delivery", 20),
        "CANCEL id=O2",
        "FILTER type=order sort=total order=desc top=3",
        "FILTER type=order rest=R1 sort=total",
        "FILTER type=order tag=vegan status=cancelled",
        "FILTER type=order mode=pickup sort=qty order=desc",
        "FILTER type=order sort=price", "EXIT",
    ], "Order scans use dish attributes, status, mode, totals, and tie-breaks.")
    add(cases, "09_func_report_metrics", "functional", [
        reg("D1", "R1", 100, 0), reg("D2", "R1", 200, 1),
        reg("D3", "R2", 300, 2), reg("D4", "R2", 900, 3),
        order("O1", "D1", 1, "pickup", 10),
        order("O2", "D2", 1, "delivery", 16),
        order("O3", "D3", 1, "pickup", 12),
        order("O4", "D4", 1, "pickup", 13),
        order("O5", "D1", 9, "pickup", 20),
        "REPORT top=2", "CANCEL id=O4", "REPORT top=3", "EXIT",
    ], "Even-count median, p90, floor mean, outliers, and leaderboard rollup.")
    add(cases, "10_func_rollback_chain", "functional", [
        reg("D1", "R1", 500, 5), reg("D2", "R2", 600, 5),
        order("O1", "D1", 1, "pickup", 20),
        "MODIFY id=O1 qty=2 note=extra",
        reg("D3", "R3", 700, 5), "CANCEL id=O1",
        "ROLLBACK steps=10", "ROLLBACK steps=9", "ROLLBACK steps=2",
        "FILTER type=order", "ROLLBACK steps=1", "FILTER type=order",
        "FILTER type=dish", "REPORT", "EXIT",
    ], "Multi-step snapshot replay, bounds errors, and two-stage restoration.")
    add(cases, "11_edge_empty", "boundary", [
        "", "   ", "FILTER", "REPORT", "ROLLBACK", "CANCEL id=X",
        "FILTER type=order", "REPORT top=5", "EXIT", "",
    ], "Empty state and missing-argument behavior without crashes.")
    add(cases, "12_edge_thresholds", "boundary", [
        reg("D0", "R1", 0, 0),
        order("O1", "D0", 1, "delivery", 14),
        order("O1", "D0", 1, "delivery", 15),
        order("O2", "D0", 1, "pickup", 9),
        order("O2", "D0", 1, "pickup", 10),
        order("O3", "D0", 1, "delivery", 1441),
        order("O3", "D0", 1, "delivery", 1440),
        "MODIFY id=O3 qty=10", "MODIFY id=O3 qty=9",
        "MODIFY id=O1 mode=pickup slot=15",
        "FILTER type=order sort=slot", "REPORT", "EXIT",
    ], "Exact lead-window, upper slot, and quantity boundary sweeps.")
    add(cases, "13_edge_zero_neg_extremes", "boundary", [
        reg("ABCDEFGHIJKLMNOP", "R1", 0, 240, "VEGAN"),
        reg("ABCDEFGHIJKLMNOPQ", "R1", 10, 10),
        reg("D1", "R1", -1, 10), reg("D1", "R1", 10, -1),
        reg("D2", "R1", 1000001, 10), reg("D2", "R1", 10, 241),
        reg("bad.id", "R1", 10, 10), reg("D2", "R1", 10, 10, "nutfree"),
        order("O1", "D2", 9, "pickup", 19),
        order("O1", "D2", 9, "pickup", 250),
        order("O2", "ABCDEFGHIJKLMNOP", 9, "pickup", 250),
        "FILTER type=order", "EXIT",
    ], "Zero, negatives, identifier lengths, and maximum-slot extremes.")
    add(cases, "14_edge_single_and_ties", "boundary", [
        reg("D2", "R1", 500, 5), reg("D1", "R1", 500, 5),
        reg("D3", "R2", 500, 5),
        order("O3", "D1", 1, "pickup", 15),
        order("O1", "D2", 1, "pickup", 15),
        order("O2", "D3", 1, "pickup", 15),
        "FILTER sort=price order=desc top=3",
        "FILTER type=order sort=total order=desc top=2",
        "REPORT top=1", "EXIT",
    ], "Single-value ties consistently resolve by ascending identifier.")
    add(cases, "15_cf_early_exits", "control_flow", [
        "", "REPORT", "EXIT ignored=token", "REGISTER id=X rest=R1 price=1 prep=1",
        "THIS_COMMAND_MUST_NOT_RUN",
    ], "EXIT short-circuits the loop and ignores all trailing input.")
    add(cases, "16_cf_loop_continue_break", "control_flow", [
        "", "report",
        reg("D1", "R1", 100, 1, "vegan"),
        "ORDER id=O1 dish=D1 mode=pickup slot=11",
        "FILTER type=order sort=id", "BOGUS",
        order("O2", "D1", 2, "delivery", 100),
        "MODIFY id=O2 qty=2",
        "FILTER type=order sort=qty order=desc", "REPORT top=1", "QUIT",
        "REGISTER id=X rest=R1 price=1 prep=1",
    ], "Blank-line continue, error recovery, alternating commands, and QUIT break.")
    add(cases, "17_err_syntax_args", "error_handling", [
        "REGISTER id=D1 rest=R1 price",
        "REGISTER id=D1 id=D2 rest=R1 price=1 prep=1",
        "REGISTER id= rest=R1 price=1 prep=1", "FLY",
        "REGISTER id=D1 rest=R1 price=abc prep=1",
        "REGISTER id=D1 rest=R1 price=1 prep=1 bad=2",
        "REGISTER id=D1 rest=R1 price=1 prep=1 tags=vegan,bogus",
        "ORDER id=O1 dish=D1 slot=20 mode=drone",
        "ORDER id=O1 dish=D1 qty=0 mode=pickup slot=20",
        reg("D1", "R1", 100, 5, "vegan"),
        "ORDER id=O1 dish=D1 mode=pickup slot=20", "REPORT", "EXIT",
    ], "Malformed syntax and arguments followed by valid recovery.")
    add(cases, "18_err_domain_recovery", "error_handling", [
        reg("D1", "R1", 500, 10, "spicy"), reg("D1", "R2", 600, 10),
        order("O1", "D1", 1, "delivery", 10),
        order("O1", "D1", 1, "pickup", 20),
        "MODIFY id=O1 qty=0", "CANCEL id=O1", "CANCEL id=O1",
        "ORDER id=O2 dish=Z9 slot=50",
        reg("D2", "R2", 300, 5, "vegan"),
        order("O2", "D2", 1, "delivery", 30),
        "REPORT top=2", "EXIT",
    ], "Domain rejections leave state intact and permit later valid commands.")
    add(cases, "19_stress_scale", "stress", stress_scale(),
        "597 deterministic menu, order, mutation, rollback, and query commands.")
    add(cases, "20_stress_adversarial_churn", "stress", stress_churn(),
        "525 interleaved create-update-cancel-rollback-query churn commands.")
    return cases


def stress_scale():
    lines = []
    dishes = []
    for index in range(36):
        did = f"D{index:03d}"
        prep = (index * 3) % 25
        tags = ["vegan", "spicy", "keto"][index % 3]
        lines.append(reg(did, f"R{index % 6}", 100 + (index * 137) % 2400, prep, tags))
        dishes.append((did, prep))
    order_ids = []
    details = {}
    for index in range(300):
        did, prep = RNG.choice(dishes)
        qty = RNG.randint(1, 9)
        mode = RNG.choice(["delivery", "pickup"])
        slot = prep + (15 if mode == "delivery" else 10) + RNG.randint(0, 60)
        oid = f"O{index:03d}"
        note = f"note{RNG.randint(0, 9)}" if index % 7 == 0 else None
        lines.append(order(oid, did, qty, mode, slot, note))
        order_ids.append(oid)
        details[oid] = (did, prep)
    for index in range(60):
        oid = order_ids[index * 4]
        did, prep = details[oid]
        mode = RNG.choice(["delivery", "pickup"])
        slot = prep + (15 if mode == "delivery" else 10) + RNG.randint(0, 30)
        lines.append(f"MODIFY id={oid} qty={RNG.randint(1, 9)} mode={mode} slot={slot}")
    for index in range(60):
        lines.append(f"CANCEL id={order_ids[index * 4 + 1]}")
    for index in range(140):
        if index % 17 == 0:
            lines.append(f"REPORT top={RNG.randint(1, 5)}")
        elif index % 3 == 0:
            lines.append("FILTER type=order sort=total order=desc top=8")
        elif index % 3 == 1:
            lines.append(f"FILTER type=dish sort=price order=desc top={RNG.randint(3, 10)}")
        else:
            lines.append(f"FILTER type=order rest=R{index % 6} sort=slot")
    lines.append("EXIT")
    assert 500 <= len(lines) <= 800
    return lines


def stress_churn():
    lines = [reg("D0", "R0", 400, 10, "vegan"), reg("D1", "R1", 650, 15, "spicy")]
    for index in range(120):
        lines.append(reg(f"C{index:03d}", f"R{index % 4}", 200 + index, index % 11))
        lines.append(order(f"T{index:03d}", "D0", RNG.randint(1, 9),
                           RNG.choice(["delivery", "pickup"]),
                           30 + RNG.randint(0, 20)))
        lines.append(f"MODIFY id=T{index:03d} qty={RNG.randint(1, 9)} note=cycle{index % 5}")
        lines.append(f"CANCEL id=T{index:03d}")
        if index % 5 == 0:
            lines.append("ROLLBACK steps=1")
        if index % 10 == 0:
            lines.append("FILTER type=order sort=total order=desc top=5")
        if index % 20 == 0:
            lines.append("REPORT top=3")
    lines.append("EXIT")
    assert 500 <= len(lines) <= 800
    return lines


def main():
    cases = build_cases()
    assert 20 <= len(cases) <= 24
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    for stale in CASES_DIR.glob("*.out"):
        stale.unlink()
    manifest_cases = []
    for case in cases:
        in_file = f"cases/{case['id']}.in"
        out_file = f"cases/{case['id']}.out"
        (ROOT / in_file).write_text("\n".join(case["lines"]) + "\n", encoding="utf-8")
        manifest_cases.append({
            "id": case["id"], "tag": case["tag"], "in_file": in_file,
            "out_file": out_file, "expected_exit_code": 0, "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0", "task_id": "p498_cuisineconnect",
        "default_timeout_ms": 2000, "float_tol": None, "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} cases with seed 7777")


if __name__ == "__main__":
    main()
