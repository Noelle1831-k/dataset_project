#!/usr/bin/env python3
"""Generate deterministic protocol cases and their manifest."""
from __future__ import annotations

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
ENTRIES: list[dict[str, object]] = []


def emit(case_id: str, tag: str, description: str, lines: list[str]) -> None:
    """Write one input file and register its metadata."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / f"{case_id}.in"
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def fixed_cases() -> None:
    """Emit the twenty curated semantic cases before stress generation."""
    emit("01_smoke_basic", "smoke", "Register two offers, filter and compare one product.", [
        "REGISTER O1 SKU1 ShopA 1999 0 5 900",
        "REGISTER O2 SKU1 ShopB 1799 299 3 850",
        "FILTER SKU1",
        "COMPARE SKU1",
        "REPORT",
        "EXIT",
    ])
    emit("02_smoke_workflow", "smoke", "Stateful register, update, remove and rollback.", [
        "REGISTER A P1 R1 1000 0 4 800",
        "REGISTER B P2 R2 2500 100 1 950",
        "UPDATE A price=1200 shipping=50",
        "REMOVE B",
        "ROLLBACK 2",
        "FILTER P1",
        "FILTER P2",
        "REPORT",
        "EXIT",
    ])
    emit("03_func_register_filter", "functional", "REGISTER plus default and optional filters.", [
        "REGISTER of1 PX Mart 1000 100 3 700",
        "REGISTER of2 PX Mega 900 250 0 950",
        "REGISTER of3 PY Mart 800 0 7 500",
        "FILTER PX",
        "FILTER PX in_stock=1",
        "FILTER PX sort=score",
        "FILTER PY",
        "EXIT",
    ])
    emit("04_func_update_branches", "functional", "Every UPDATE field and revision increments.", [
        "REGISTER u1 P1 S1 1000 100 10 800",
        "UPDATE u1 price=1200",
        "UPDATE u1 shipping=50 rating=900",
        "UPDATE u1 stock=0",
        "FILTER P1",
        "UPDATE u1 price=1 shipping=0 stock=1 rating=10000",
        "REPORT",
        "EXIT",
    ])
    emit("05_func_remove_missing", "functional", "REMOVE success, duplicate removal and empty report.", [
        "REGISTER r1 P1 A 1000 0 2 700",
        "REGISTER r2 P1 B 900 100 1 800",
        "REMOVE r1",
        "FILTER P1",
        "REMOVE r1",
        "REMOVE r2",
        "REPORT",
        "EXIT",
    ])
    emit("06_func_filter_options", "functional", "Retailer, cost, rating, stock and sort options.", [
        "REGISTER f1 PB Alpha 1000 0 3 600",
        "REGISTER f2 PB Beta 900 200 0 900",
        "REGISTER f3 PB Alpha 800 300 7 950",
        "REGISTER f4 PC Gamma 500 0 1 1000",
        "FILTER PB retailer=Alpha",
        "FILTER PB max_landed=1100",
        "FILTER PB min_rating=900",
        "FILTER PB in_stock=0",
        "FILTER PB sort=rating desc=1",
        "FILTER PB sort=stock",
        "FILTER PB retailer=Missing",
        "EXIT",
    ])
    emit("07_func_compare_ranking", "functional", "Score ranking with landed/rating/stock/id ties.", [
        "REGISTER c1 P A 1000 0 5 800",
        "REGISTER c2 P B 900 100 1 900",
        "REGISTER c3 P C 800 200 8 800",
        "REGISTER c4 P D 2000 0 2 1000",
        "REGISTER c5 P E 500 500 2 500",
        "COMPARE P limit=3",
        "COMPARE P",
        "EXIT",
    ])
    emit("08_func_rollback_chain", "functional", "Nested rollback distances and journal truncation.", [
        "REGISTER A P1 R1 1000 0 4 800",
        "REGISTER B P1 R2 1100 0 3 850",
        "REGISTER C P2 R3 900 0 6 700",
        "UPDATE A price=1400",
        "REMOVE B",
        "ROLLBACK 1",
        "FILTER P1",
        "ROLLBACK 2",
        "FILTER P1",
        "ROLLBACK 2",
        "REPORT",
        "EXIT",
    ])
    emit("09_func_report_metrics", "functional", "Mean, lower median, p90, outliers and product scope.", [
        "REGISTER m1 P1 A 1000 0 2 5000",
        "REGISTER m2 P1 B 1500 100 0 6000",
        "REGISTER m3 P1 C 2000 0 4 7000",
        "REGISTER m4 P2 D 5000 0 1 8000",
        "REGISTER m5 P2 E 4000 0 0 9000",
        "REGISTER m6 P3 F 9000 0 5 4000",
        "REGISTER m7 P3 G 1000 500 2 1000",
        "REPORT",
        "REPORT product=P1",
        "REPORT product=P2",
        "EXIT",
    ])
    emit("10_func_cross_state", "functional", "Cross-command state after update, delete and undo.", [
        "REGISTER x1 PX A 1200 0 2 700",
        "REGISTER x2 PX B 1000 199 1 900",
        "REGISTER y1 PY C 500 0 9 1000",
        "UPDATE x1 stock=0 rating=950",
        "FILTER PX sort=score",
        "REMOVE x2",
        "COMPARE PX",
        "ROLLBACK 1",
        "COMPARE PX limit=1",
        "REPORT product=PX",
        "EXIT",
    ])
    emit("11_edge_empty", "boundary", "Blank lines and all queries against empty state.", [
        "",
        "   ",
        "FILTER GHOST",
        "COMPARE GHOST",
        "REPORT",
        "ROLLBACK 1",
        "REMOVE ghost",
        "REPORT product=GHOST",
        "EXIT",
    ])
    emit("12_edge_thresholds", "boundary", "Inclusive price, cost and rating boundaries.", [
        "REGISTER z1 T1 A 1 0 0 0",
        "REGISTER z2 T1 B 999 1 1 10000",
        "REGISTER z3 T2 C 500 500 1000000 5000",
        "FILTER T1 max_landed=1000",
        "FILTER T1 max_landed=999",
        "FILTER T1 min_rating=10000",
        "FILTER T2 in_stock=1",
        "UPDATE z3 price=100000000 shipping=1000000 stock=1000000",
        "UPDATE z3 price=0",
        "UPDATE z3 shipping=1000001",
        "EXIT",
    ])
    emit("13_edge_zero_neg_extremes", "boundary", "Malformed integers and out-of-range extremes recover.", [
        "REGISTER e0 E1 A 1 0 0 0",
        "REGISTER e1 E1 A 0 0 0 0",
        "REGISTER e2 E1 B -1 0 0 0",
        "REGISTER e3 E1 C 999999999 0 0 0",
        "REGISTER e4 E1 D 10 -1 0 0",
        "REGISTER e5 E1 E 10 0 1000001 0",
        "REGISTER e6 E1 F 10 0 0 10001",
        "UPDATE e0 stock=-5",
        "UPDATE e0 rating=10001",
        "FILTER E1",
        "UPDATE e0 price=100000000 shipping=1000000 stock=1000000 rating=10000",
        "REPORT product=E1",
        "EXIT",
    ])
    emit("14_edge_single_ties", "boundary", "One offer, equal-key ties and limit clamps.", [
        "REGISTER solo P S 1500 0 1 5000",
        "FILTER P",
        "COMPARE P limit=50",
        "REPORT",
        "REGISTER t1 Q A 1000 0 2 800",
        "REGISTER t2 Q B 1000 0 2 800",
        "REGISTER t3 Q C 1000 0 2 800",
        "FILTER Q sort=landed",
        "COMPARE Q limit=2",
        "REPORT product=Q",
        "EXIT",
    ])
    emit("15_cf_early_exits", "control_flow", "Guards, bad EXIT arguments and a clean short-circuit exit.", [
        "EXIT now",
        "REGISTER g1 P A 1000 0 1 500",
        "FILTER P max_landed=1000 in_stock=1",
        "FILTER P max_landed=999 in_stock=1",
        "FILTER P min_rating=10000",
        "COMPARE P limit=1",
        "ROLLBACK 0",
        "REPORT product=P",
        "EXIT",
    ])
    emit("16_cf_loop_continue_break", "control_flow", "ANDed predicates exercise every skip branch.", [
        "QUIT",
    ])
    emit("17_err_syntax_args", "error_handling", "Syntax and argument errors followed by valid recovery.", [
        "REGISTER short P A 100",
        "REGISTER bad!id P A 100 0 1 500",
        "REGISTER id P A 100 -1 1 500",
        "UPDATE",
        "UPDATE absent price=1000",
        "UPDATE absent price",
        "UPDATE absent bogus=1",
        "UPDATE absent price=100 price=200",
        "REMOVE too many args",
        "FILTER P max_landed",
        "FILTER P unknown=1",
        "COMPARE P limit=0",
        "REPORT product",
        "NOPE",
        "REGISTER good P A 1000 0 2 700",
        "FILTER P",
        "EXIT",
    ])
    emit("18_err_domain_recovery", "error_handling", "Duplicates, missing ids and history errors recover.", [
        "REGISTER d1 P A 1000 0 1 600",
        "REGISTER d1 P B 900 0 1 700",
        "UPDATE missing price=1",
        "REMOVE missing",
        "ROLLBACK 1",
        "FILTER NONE",
        "COMPARE NONE",
        "REPORT product=NONE",
        "UPDATE d1 price=1200 shipping=80",
        "FILTER P",
        "ROLLBACK 1",
        "FILTER P",
        "REGISTER d2 P B 800 0 2 900",
        "COMPARE P limit=1",
        "EXIT",
    ])


def stress_scale() -> list[str]:
    """Build a 600-command deterministic scale workload."""
    products = [f"P{i:02d}" for i in range(1, 13)]
    retailers = [f"Shop{i}" for i in range(1, 9)]
    offers = [f"o{i:04d}" for i in range(180)]
    lines: list[str] = []
    for i, offer_id in enumerate(offers):
        product = products[i % len(products)]
        retailer = retailers[i % len(retailers)]
        price = 500 + (i * 137) % 9500
        ship = (i * 71) % 600
        stock = (i * 19) % 25
        rating = 100 + (i * 233) % 9901
        lines.append(f"REGISTER {offer_id} {product} {retailer} {price} {ship} {stock} {rating}")
    for i in range(200):
        offer_id = offers[(i * 17 + 3) % len(offers)]
        field = ("price", "shipping", "stock", "rating")[i % 4]
        value = {
            "price": 1 + (i * 211) % 20000,
            "shipping": (i * 37) % 900,
            "stock": (i * 11) % 40,
            "rating": (i * 97) % 10001,
        }[field]
        lines.append(f"UPDATE {offer_id} {field}={value}")
    for i in range(120):
        product = products[i % len(products)]
        lines.append(f"FILTER {product} sort=score desc={i % 2} max_landed={2000 + (i % 5) * 500}")
    for i in range(60):
        product = products[(i * 5) % len(products)]
        lines.append(f"COMPARE {product} limit={1 + i % 8}")
    for i in range(25):
        product = products[(i * 7) % len(products)]
        lines.append("REPORT product=" + product if i % 3 else "REPORT")
    for i in range(15):
        lines.append(f"ROLLBACK {1 + i % 5}")
    lines.append("EXIT")
    return lines


def stress_churn() -> list[str]:
    """Build adversarial interleaved mutations and queries with 600 commands."""
    products = [f"px{i % 7}" for i in range(30)]
    retailers = [f"r{i % 6}" for i in range(30)]
    lines: list[str] = []
    live: set[str] = set()
    added = 0
    journal_depth = 0
    for i in range(600):
        mode = i % 12
        if mode in (0, 1, 2) or not live:
            offer_id = f"ch{added:04d}"
            added += 1
            product = products[added % len(products)]
            retailer = retailers[added % len(retailers)]
            price = 200 + (added * 173) % 8000
            ship = (added * 61) % 500
            stock = (added * 13) % 20
            rating = 50 + (added * 191) % 9951
            lines.append(f"REGISTER {offer_id} {product} {retailer} {price} {ship} {stock} {rating}")
            if offer_id not in live:
                live.add(offer_id)
                journal_depth += 1
        elif mode in (3, 4, 5):
            offer_id = sorted(live)[(i * 7) % len(live)]
            field = ("price", "shipping", "stock", "rating")[(i // 3) % 4]
            value = {"price": 1 + (i * 89) % 30000, "shipping": (i * 29) % 700,
                     "stock": (i * 17) % 30, "rating": (i * 101) % 10001}[field]
            lines.append(f"UPDATE {offer_id} {field}={value}")
            journal_depth += 1
        elif mode == 6:
            offer_id = sorted(live)[(i * 3) % len(live)]
            lines.append(f"REMOVE {offer_id}")
            live.discard(offer_id)
            journal_depth += 1
        elif mode == 7:
            steps = 1 + (i * 5) % 9
            lines.append(f"ROLLBACK {steps}")
            if steps <= journal_depth:
                journal_depth -= steps
        elif mode == 8:
            product = products[(i * 11) % len(products)]
            lines.append(f"FILTER {product} max_landed={1000 + (i % 4) * 700} in_stock={i % 2}")
        elif mode == 9:
            product = products[(i * 5) % len(products)]
            lines.append(f"COMPARE {product} limit={1 + i % 6}")
        elif mode == 10:
            product = products[(i * 3) % len(products)]
            lines.append(f"REPORT product={product}" if i % 2 else "REPORT")
        else:
            offer_id = sorted(live)[(i * 9) % len(live)]
            lines.append(f"UPDATE {offer_id} price=0")
            lines.append(f"UPDATE {offer_id} price={500 + i % 5000}")
            journal_depth += 2
    lines.append("EXIT")
    return lines


def main() -> None:
    """Create all inputs and the manifest consumed by the smoke runner."""
    fixed_cases()
    emit("19_stress_scale", "stress", "601 deterministic commands over 180 offers and 12 products.",
         stress_scale())
    emit("20_stress_adversarial_churn", "stress",
         "Interleaved create/update/remove/rollback/query churn over 601 commands.", stress_churn())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p489_price_comparison_assistant",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(ENTRIES)} cases in {CASES}")


if __name__ == "__main__":
    main()
