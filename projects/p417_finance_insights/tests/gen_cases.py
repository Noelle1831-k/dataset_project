import json
import os
import random

RNG = random.Random(2026)
ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
CATEGORIES = ["food", "rent", "travel", "salary", "health", "fun"]
CASES = []


def add_case(ident, tag, lines, description):
    CASES.append({
        "id": ident,
        "tag": tag,
        "lines": lines,
        "description": description,
    })


def date_string(year, month, day):
    return f"{year:04d}{month:02d}{day:02d}"


def random_date():
    year = RNG.randint(2022, 2025)
    month = RNG.randint(1, 12)
    day = RNG.randint(1, 28)
    return date_string(year, month, day)


def txn_line(ident, typ, amount, category, date):
    return f"ADD {ident} {typ} {amount} {category} {date}"


def build_smoke():
    add_case("01_smoke_basic", "smoke", [
        "",
        "ADD 1 I 500000 salary 20240101",
        "ADD 2 E 120000 food 20240102",
        "STATS",
        "",
        "QUIT",
    ], "Empty lines, two transactions, and a summary.")
    add_case("02_smoke_workflow", "smoke", [
        "ADD 10 I 1000000 salary 20240201",
        "ADD 11 E 250000 rent 20240202",
        "UPDATE 11 E 260000 rent 20240202",
        "LIST ALL ALL 20240101 20241231",
        "TOP 3",
        "UNDO",
        "STATS",
        "QUIT",
    ], "Core create-update-list-rank-undo flow.")


def build_functional():
    add_case("03_func_crud", "functional", [
        "ADD 1 I 700000 salary 20240301",
        "ADD 2 E 200000 food 20240302",
        "ADD 3 E 150000 travel 20240303",
        "UPDATE 2 E 180000 food 20240304",
        "DEL 3",
        "LIST ALL ALL 20000101 20991231",
        "STATS",
        "QUIT",
    ], "Create, update, delete, list and aggregate.")
    add_case("04_func_filters", "functional", [
        "ADD 21 I 900000 salary 20240401",
        "ADD 22 E 100000 food 20240402",
        "ADD 23 E 50000 food 20240403",
        "ADD 24 E 70000 travel 20240404",
        "LIST E food 20240402 20240403",
        "LIST I ALL 20240401 20240401",
        "LIST ALL travel 20240404 20240404",
        "LIST ALL ALL 20250101 20251231",
        "QUIT",
    ], "Type, category and inclusive date filtering.")
    add_case("05_func_ranking_ties", "functional", [
        "ADD 31 I 50000 salary 20240501",
        "ADD 32 E 60000 food 20240502",
        "ADD 33 E 50000 rent 20240503",
        "ADD 34 E 50000 fun 20240504",
        "ADD 35 I 100000 bonus 20240505",
        "ADD 36 E 90000 health 20240506",
        "TOP 10",
        "QUIT",
    ], "Category ranking with equal-net category tie breaks.")
    add_case("06_func_undo_chain", "functional", [
        "ADD 41 I 300000 salary 20240601",
        "ADD 42 E 90000 food 20240602",
        "UPDATE 42 E 95000 food 20240603",
        "DEL 41",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST ALL ALL 20240101 20241231",
        "STATS",
        "QUIT",
    ], "Three inverse operations restore earlier states.")
    add_case("07_func_stats_median", "functional", [
        "ADD 51 I 100000 salary 20240701",
        "ADD 52 E 101 food 20240702",
        "ADD 53 E 105 food 20240703",
        "ADD 54 E 109 food 20240704",
        "ADD 55 E 1000 rent 20240705",
        "STATS",
        "DEL 55",
        "STATS",
        "QUIT",
    ], "Mean floor and odd/even integer medians.")
    add_case("08_func_date_leap", "functional", [
        "ADD 61 I 100 salary 20240229",
        "ADD 62 E 200 food 20230229",
        "ADD 63 I 300 salary 20000229",
        "ADD 64 E 400 rent 20991231",
        "LIST ALL ALL 20000101 20991231",
        "TOP 2",
        "QUIT",
    ], "Leap-year and century date validation.")
    add_case("09_func_cross_command", "functional", [
        "ADD 71 I 400000 salary 20240801",
        "ADD 72 E 125000 rent 20240802",
        "UPDATE 72 E 110000 rent 20240803",
        "UNDO",
        "LIST E rent 20240801 20240831",
        "TOP 3",
        "ADD 73 E 25000 food 20240804",
        "STATS",
        "UNDO",
        "STATS",
        "QUIT",
    ], "Undo changes both filtered listings and summaries.")
    add_case("10_func_top_k", "functional", [
        "ADD 81 I 10000 alpha 20240901",
        "ADD 82 I 20000 beta 20240902",
        "ADD 83 E 5000 gamma 20240903",
        "ADD 84 E 30000 delta 20240904",
        "ADD 85 I 40000 epsilon 20240905",
        "TOP 1",
        "TOP 3",
        "TOP 99",
        "QUIT",
    ], "Top-k truncation and full category order.")


def build_boundary():
    add_case("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        "",
    ], "Whitespace-only input produces no output.")
    add_case("12_edge_thresholds", "boundary", [
        "ADD 0 I 1 a 20000101",
        "ADD 1 I 1 a 20000101",
        "ADD 999999 E 1000000000 a123456789012345 20991231",
        "ADD 1000000 I 1 a 20240101",
        "ADD 2 I 0 a 20240101",
        "ADD 3 I 1000000001 a 20240101",
        "ADD 4 E 1 a1234567890123456 20240101",
        "LIST ALL ALL 20000101 20991231",
        "LIST E ALL 20991231 20991231",
        "TOP 1",
        "TOP 0",
        "QUIT",
    ], "Exact min/max ids, amounts, dates and category length.")
    add_case("13_edge_zero_neg_extremes", "boundary", [
        "ADD 1 E 0 zero 20240101",
        "ADD 2 E -5 food 20240101",
        "ADD 3 E 900 food 20240102",
        "ADD 4 E 200 travel 20240103",
        "ADD 5 I 100 salary 20000101",
        "STATS",
        "LIST E ALL 20000101 20991231",
        "TOP 2",
        "QUIT",
    ], "Zero and signed amounts rejected while net can be negative.")
    add_case("14_edge_single_and_ties", "boundary", [
        "ADD 8 E 100 food 20240101",
        "ADD 3 E 100 food 20240101",
        "ADD 5 I 200 salary 20240101",
        "ADD 4 E 100 rent 20240101",
        "LIST ALL ALL 20240101 20240101",
        "LIST E food 20240101 20240101",
        "TOP 2",
        "STATS",
        "QUIT",
    ], "Single-date id ordering and equal category nets.")


def build_control():
    add_case("15_cf_early_exits", "control_flow", [
        "ADD 91 I 250000 salary 20241001",
        "QUIT now",
        "STATS",
        "QUIT",
        "ADD 92 I 999999 salary 20241002",
    ], "Malformed QUIT is rejected; valid QUIT exits before trailing input.")
    add_case("16_cf_loop_continue_break", "control_flow", [
        "ADD 1 I 100 salary 20241101",
        "ADD 1 I 100 salary 20241101",
        "ADD 2 E 20 food 20241102",
        "UPDATE 2 E 30 food 20241102",
        "DEL 2",
        "DEL 2",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST ALL ALL 20241101 20241130",
        "TOP 2",
        "QUIT",
    ], "Duplicate and missing ids exercise guard exits and undo recovery.")


def build_errors():
    add_case("17_err_syntax_args", "error_handling", [
        "BOGUS",
        "ADD 1 I 10 food",
        "DEL",
        "LIST ALL ALL 20240101",
        "STATS extra",
        "TOP",
        "UNDO extra",
        "ADD one I 10 food 20240101",
        "ADD 2 X 10 food 20240101",
        "ADD 3 I ten food 20240101",
        "ADD 4 I 10 BAD 20240101",
        "ADD 5 I 10 food 20241301",
        "ADD 6 I 10 food 20240230",
        "ADD 7 I 10 food 20240101",
        "STATS",
        "QUIT",
    ], "Every arity and scalar syntax error family, then recovery.")
    add_case("18_err_domain_recovery", "error_handling", [
        "UNDO",
        "ADD 10 I 100 salary 20230101",
        "ADD 11 E 30 food 20230102",
        "ADD 11 E 30 food 20230102",
        "UPDATE 12 E 20 food 20230103",
        "DEL 12",
        "LIST E food 20230103 20230101",
        "LIST XX ALL 20230101 20230131",
        "TOP -2",
        "TOP abc",
        "ADD 12 E 40 travel 20230104",
        "UPDATE 11 E 35 food 20230105",
        "UNDO",
        "LIST ALL ALL 20230101 20230131",
        "QUIT",
    ], "Domain errors and empty undo followed by valid recovery.")


def build_stress():
    lines = []
    for index in range(1, 301):
        amount = RNG.randint(1, 900000)
        typ = "I" if index % 4 == 0 else "E"
        category = CATEGORIES[index % len(CATEGORIES)]
        lines.append(txn_line(index, typ, amount, category, random_date()))
    for ident in range(1, 101):
        amount = RNG.randint(1, 500000)
        category = CATEGORIES[ident % len(CATEGORIES)]
        lines.append(f"UPDATE {ident} E {amount} {category} {random_date()}")
    for ident in range(101, 151):
        lines.append(f"DEL {ident}")
    for _ in range(50):
        lines.append("UNDO")
    ranges = [
        ("I", "ALL", "20220101", "20251231"),
        ("E", "food", "20230101", "20241231"),
        ("ALL", "rent", "20220101", "20231231"),
        ("E", "travel", "20240101", "20251231"),
        ("I", "salary", "20220101", "20251231"),
    ]
    for index in range(40):
        filter_type, category, start, end = ranges[index % len(ranges)]
        lines.append(f"LIST {filter_type} {category} {start} {end}")
    for index in range(40):
        lines.append(f"TOP {(index % 20) + 1}")
    for _ in range(40):
        lines.append("STATS")
    add_case("19_stress_scale", "stress", lines,
             "Seven hundred deterministic stateful commands at scale.")
    churn = []
    next_id = 1
    for index in range(65):
        ident = next_id
        next_id += 1
        churn.append(txn_line(ident, "E", 1000 + index, CATEGORIES[index % 6], random_date()))
        churn.append(f"UPDATE {ident} I {2000 + index * 3} {CATEGORIES[(index + 1) % 6]} {random_date()}")
        churn.append(f"UNDO")
        churn.append(f"DEL {ident}")
        churn.append(f"UNDO")
        churn.append(f"ADD {next_id} E {500 + index} {CATEGORIES[(index + 2) % 6]} {random_date()}")
        next_id += 1
        churn.append("STATS")
        churn.append("TOP 4")
    add_case("20_stress_adversarial_churn", "stress", churn,
             "Interleaved add-update-undo-delete-undo churn with live reports.")


def write_cases():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for item in CASES:
        ident = item["id"]
        in_name = ident + ".in"
        text = "\n".join(item["lines"])
        if not text.endswith("\n"):
            text += "\n"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest_cases.append({
            "id": ident,
            "tag": item["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + ident + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p417_finance_insights",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print(f"generated {len(manifest_cases)} cases")


build_smoke()
build_functional()
build_boundary()
build_control()
build_errors()
build_stress()
write_cases()
