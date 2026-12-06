"""Generate deterministic semantic-preservation cases and the manifest."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(ROOT, "tests", "cases")
MANIFEST = os.path.join(ROOT, "tests", "manifest.json")

CASES = []


def emit(case_id, tag, description, lines):
    text = "\n".join(lines)
    if len(text) > 0:
        text += "\n"
    path = os.path.join(CASES_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 3000 if tag == "stress" else 2000,
            "description": description,
        }
    )


def ranking_case():
    lines = [
        "ADD b2 supply 500 5",
        "ADD a1 supply 500 6",
        "ADD c3 supply 500 7",
        "ADD d4 meal 900 8",
        "ADD e5 travel 900 4",
        "TOP 2",
        "TOP 5",
        "TOP 100",
        "REPORT supply",
        "UPD c3 1200 supply",
        "TOP 3",
    ]
    return lines


def build_fixed_cases():
    emit(
        "01_smoke_basic",
        "smoke",
        "Add two expenses then query stats, a category report and ranking.",
        [
            "ADD a1 meal 1500 10",
            "ADD a2 travel 2500 11",
            "STATS",
            "REPORT meal",
            "TOP 2",
            "QUIT",
        ],
    )
    emit(
        "02_smoke_workflow",
        "smoke",
        "Full workflow with budgets, reports, range scan, ranking, undo and delete.",
        [
            "ADD r1 rent 90000 1",
            "ADD r2 rent 45000 2",
            "ADD m1 meal 1200 3",
            "BUDGET rent 120000",
            "BUDGET meal 1000",
            "REPORT rent",
            "REPORT meal",
            "RANGE 1 2",
            "TOP 3",
            "STATS",
            "UNDO",
            "REPORT meal",
            "DEL m1",
            "UNDO",
            "TOP 2",
            "QUIT",
        ],
    )
    emit(
        "03_func_crud",
        "functional",
        "Create, duplicate, update, delete and missing-id transitions.",
        [
            "ADD x1 travel 3000 4",
            "ADD x1 travel 3000 4",
            "ADD x2 meal 800 5",
            "UPD x1 4500 travel",
            "REPORT travel",
            "DEL x2",
            "UPD nope 1 misc",
            "DEL nope",
            "ADD x3 supply 250 6",
            "DEL x1",
            "STATS",
            "UPD x3 0 supply",
            "REPORT supply",
            "QUIT",
        ],
    )
    emit(
        "04_func_budget_report",
        "functional",
        "Budget equality versus strict overspend, updates and budget undo.",
        [
            "BUDGET meal 2000",
            "ADD m1 meal 1200 2",
            "ADD m2 meal 800 3",
            "REPORT meal",
            "ADD m3 meal 1 4",
            "REPORT meal",
            "UPD m3 100 meal",
            "REPORT meal",
            "UNDO",
            "REPORT meal",
            "UNDO",
            "REPORT meal",
            "BUDGET meal 0",
            "REPORT meal",
            "UNDO",
            "REPORT meal",
            "QUIT",
        ],
    )
    emit(
        "05_func_top_ranking",
        "functional",
        "Ranking tie-break by id, k beyond size and category amount updates.",
        ranking_case(),
    )
    emit(
        "06_func_range_scan",
        "functional",
        "Inclusive day ranges, clipped windows, sorting by day then id.",
        [
            "ADD d3 misc 300 3",
            "ADD d1 misc 100 1",
            "ADD d2 misc 200 2",
            "ADD d5 misc 500 5",
            "RANGE 2 2",
            "RANGE 1 3",
            "RANGE 0 366",
            "RANGE 4 5",
            "RANGE 3 1",
            "UPD d1 1500 misc",
            "RANGE 1 2",
            "DEL d2",
            "RANGE 2 3",
            "UNDO",
            "RANGE 2 3",
            "QUIT",
        ],
    )
    emit(
        "07_func_undo_stack",
        "functional",
        "LIFO undo across all four mutation kinds with state checks.",
        [
            "ADD u1 rent 5000 12",
            "UPD u1 7000 travel",
            "DEL u1",
            "BUDGET travel 2500",
            "UNDO",
            "REPORT travel",
            "UNDO",
            "STATS",
            "UNDO",
            "STATS",
            "UNDO",
            "STATS",
            "UNDO",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "08_func_stats_median",
        "functional",
        "Lower median, integer mean and lexicographic top-category tie.",
        [
            "ADD a1 alpha 100 1",
            "ADD a2 alpha 200 2",
            "ADD b1 beta 150 3",
            "ADD b2 beta 150 4",
            "STATS",
            "UPD a1 900 alpha",
            "STATS",
            "DEL b2",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "09_func_cross_command",
        "functional",
        "Updates flow through budget, report, ranking, range and stats queries.",
        [
            "ADD c1 supply 1000 10",
            "ADD c2 supply 2000 11",
            "BUDGET supply 3500",
            "REPORT supply",
            "UPD c1 2500 supply",
            "REPORT supply",
            "TOP 2",
            "STATS",
            "UPD c2 100 meal",
            "REPORT supply",
            "REPORT meal",
            "RANGE 10 11",
            "STATS",
            "UNDO",
            "RANGE 10 11",
            "QUIT",
        ],
    )
    emit(
        "10_func_undo_replay",
        "functional",
        "Replays the full inverse sequence back to an empty store.",
        [
            "ADD p1 alpha 700 20",
            "ADD p2 beta 300 21",
            "UPD p1 1100 beta",
            "DEL p2",
            "BUDGET beta 500",
            "STATS",
            "UNDO",
            "STATS",
            "UNDO",
            "STATS",
            "UNDO",
            "STATS",
            "UNDO",
            "STATS",
            "UNDO",
            "STATS",
            "TOP 3",
            "QUIT",
        ],
    )


def build_boundary_cases():
    emit(
        "11_edge_empty",
        "boundary",
        "Whitespace-only stdin reaches EOF without any output.",
        ["", "   ", "\t", "    "],
    )
    emit(
        "12_edge_thresholds",
        "boundary",
        "Exact domain thresholds and strict over-budget comparison.",
        [
            "ADD lo alpha 0 1",
            "ADD hi alpha 100000000 366",
            "BUDGET alpha 100000000",
            "REPORT alpha",
            "ADD tiny beta 0 1",
            "BUDGET beta 0",
            "REPORT beta",
            "UPD tiny 1 beta",
            "REPORT beta",
            "TOP 1",
            "TOP 2",
            "RANGE 1 1",
            "RANGE 366 366",
            "QUIT",
        ],
    )
    emit(
        "13_edge_zero_neg_extremes",
        "boundary",
        "Zero, negative and out-of-domain values across every numeric argument.",
        [
            "ADD neg alpha -5 1",
            "ADD day0 alpha 5 0",
            "ADD day367 alpha 5 367",
            "BUDGET alpha -1",
            "TOP 0",
            "TOP 101",
            "RANGE 5 4",
            "RANGE -1 4",
            "STATS",
            "UNDO",
            "ADD ok alpha 0 1",
            "REPORT alpha",
            "STATS",
            "QUIT",
        ],
    )
    emit(
        "14_edge_single_and_ties",
        "boundary",
        "Single-record aggregates plus multiple ranking and category ties.",
        [
            "ADD only misc 777 200",
            "STATS",
            "REPORT misc",
            "TOP 1",
            "ADD t1 aaa 1000 1",
            "ADD t2 bbb 1000 2",
            "ADD t3 aaa 500 3",
            "ADD t4 bbb 500 4",
            "TOP 4",
            "STATS",
            "REPORT aaa",
            "REPORT bbb",
            "RANGE 1 4",
            "QUIT",
        ],
    )


def build_control_cases():
    emit(
        "15_cf_early_exits",
        "control_flow",
        "Guard-clause early returns, recovery, and QUIT truncating later lines.",
        [
            "ADD",
            "ADD a1 meal 100 1",
            "UPD a1",
            "UPD a1 200 meal",
            "DEL",
            "TOP 1",
            "BUDGET",
            "BUDGET meal 500",
            "REPORT meal",
            "QUIT",
            "ADD ghost meal 999 9",
            "STATS",
        ],
    )
    emit(
        "16_cf_loop_continue_break",
        "control_flow",
        "Blank-line skipping, whitespace trimming and repeated command cycles.",
        [
            "   ADD q1 travel 400 5   ",
            "",
            "\t",
            "ADD q2 travel 600 6",
            "  ",
            "TOP 2",
            "",
            "BUDGET travel 999",
            "REPORT travel",
            "   ",
            "UPD q1 1000 travel",
            "TOP 1",
            "DEL q2",
            "UNDO",
            "STATS",
            "",
            "QUIT",
        ],
    )


def build_error_cases():
    emit(
        "17_err_syntax_args",
        "error_handling",
        "Malformed token counts, integers, tokens and unknown commands, then recovery.",
        [
            "ADD a1 meal 100",
            "ADD a1 meal x 5",
            "ADD bad#id meal 100 5",
            "ADD 12345678901234567 meal 100 5",
            "ADD b1 meal +5 5",
            "UPD b1 --3 meal",
            "BUDGET meal",
            "BUDGET meal 100 extra",
            "RANGE 1",
            "RANGE x 3",
            "REPORT",
            "REPORT bad#cat",
            "STATS extra",
            "UNDO extra",
            "FROBNICATE a b",
            "ADD b1 meal 100 5",
            "REPORT meal",
            "QUIT",
        ],
    )
    emit(
        "18_err_domain_recovery",
        "error_handling",
        "Duplicates, missing ids and domain overflow followed by valid recovery.",
        [
            "ADD r1 rent 100 1",
            "ADD r1 rent 200 2",
            "UPD ghost 10 rent",
            "DEL ghost",
            "ADD r2 rent 100000001 3",
            "ADD r3 rent 50 368",
            "BUDGET rent 100000001",
            "TOP 999",
            "REPORT ghost",
            "UPD r1 4000 rent",
            "BUDGET rent 3000",
            "REPORT rent",
            "DEL r1",
            "UNDO",
            "REPORT rent",
            "STATS",
            "QUIT",
        ],
    )


def build_stress_cases():
    rng = random.Random(2026)
    cats = ["travel", "meal", "supply", "rent", "misc"]
    lines = []
    live = []
    for i in range(250):
        expense_id = "s%04d" % i
        live.append(expense_id)
        cat = cats[i % len(cats)]
        amount = (i * 37 + 11) % 90000
        day = (i % 366) + 1
        lines.append("ADD %s %s %d %d" % (expense_id, cat, amount, day))
    for step in range(250):
        choice = rng.randint(0, 7)
        if choice <= 1 and len(live) > 20:
            expense_id = live[rng.randint(1, len(live) - 1)]
            amount = rng.randint(0, 100000)
            cat = cats[rng.randint(0, 4)]
            lines.append("UPD %s %d %s" % (expense_id, amount, cat))
        elif choice == 2 and len(live) > 20:
            index = rng.randint(1, len(live) - 1)
            expense_id = live[index]
            lines.append("DEL %s" % expense_id)
            live[index] = live[-1]
            live.pop()
        elif choice == 3:
            lines.append("TOP %d" % rng.randint(1, 100))
        elif choice == 4:
            low = rng.randint(0, 300)
            lines.append("RANGE %d %d" % (low, low + rng.randint(0, 60)))
        elif choice == 5:
            lines.append("REPORT %s" % cats[rng.randint(0, 4)])
        elif choice == 6:
            lines.append("STATS")
        else:
            lines.append("UNDO")
    for i in range(20):
        expense_id = "z%04d" % i
        cat = cats[i % len(cats)]
        lines.append("ADD %s %s %d %d" % (expense_id, cat, 1000 + i, (i * 5) % 366 + 1))
    emit(
        "19_stress_scale",
        "stress",
        "520 deterministic commands over a 250-record store with mixed queries.",
        lines,
    )

    rng = random.Random(777)
    lines = []
    live = []
    counter = 0
    for step in range(320):
        choice = step % 9
        if choice in (0, 1, 2) or len(live) == 0:
            counter += 1
            expense_id = "k%05d" % counter
            live.append(expense_id)
            lines.append(
                "ADD %s %s %d %d"
                % (expense_id, cats[step % 5], (step * 91) % 80000, step % 366 + 1)
            )
        elif choice == 3:
            index = rng.randint(0, len(live) - 1)
            lines.append("DEL %s" % live[index])
            live[index] = live[-1]
            live.pop()
        elif choice == 4:
            expense_id = live[rng.randint(0, len(live) - 1)]
            lines.append("UPD %s %d %s" % (expense_id, (step * 53) % 50000, cats[step % 5]))
        elif choice == 5:
            lines.append("UNDO")
        elif choice == 6:
            lines.append("BUDGET %s %d" % (cats[step % 5], (step % 12) * 5000))
        elif choice == 7:
            lines.append("TOP %d" % (step % 7 + 1))
        else:
            lines.append("RANGE %d %d" % (step % 300, step % 300 + 30))
    lines.append("STATS")
    lines.append("TOP 10")
    emit(
        "20_stress_adversarial_churn",
        "stress",
        "Interleaved add/update/delete/undo/budget churn with repeated queries.",
        lines,
    )


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    build_fixed_cases()
    build_boundary_cases()
    build_control_cases()
    build_error_cases()
    build_stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p160_office_expense_tracker_plus",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
