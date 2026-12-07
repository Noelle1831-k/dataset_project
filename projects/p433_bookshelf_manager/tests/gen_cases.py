"""Generate deterministic semantic-preservation inputs and the case manifest."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")


def case(case_id, tag, text, description):
    os.makedirs(CASES, exist_ok=True)
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def block(*lines):
    return "\n".join(lines) + "\n"


items = []
items.append(case("01_smoke_basic", "smoke", block(
    "SHELF Favorites 5",
    "ADD b1 Favorites 90 320 Dune",
    "ADD b2 Favorites 75 120 Small Gods",
    "SEARCH Favorites 0 1000",
    "REPORT Favorites",
    "QUIT",
    "ADD ignored Favorites 50 10 Never Seen"), "basic shelf, add, search, report"))

items.append(case("02_smoke_workflow", "smoke", block(
    "SHELF Favorites 4",
    "SHELF Reading 4",
    "ADD b1 Favorites 88 400 The Left Hand of Darkness",
    "ADD b2 Reading 62 250 The Hobbit",
    "UPDATE b2 Favorites 71 260",
    "SEARCH * 60 500",
    "REPORT *",
    "REMOVE b1",
    "REPORT Favorites",
    "UNDO",
    "REPORT Favorites"), "multi-command happy path with undo"))

items.append(case("03_func_add_update_remove", "functional", block(
    "SHELF Alpha 6",
    "ADD x1 Alpha 41 100 First Book",
    "ADD x2 Alpha 42 200 Second Book",
    "UPDATE x1 Alpha 95 333",
    "REMOVE x2",
    "SEARCH Alpha 0 10000",
    "REPORT Alpha",
    "UNDO",
    "REPORT Alpha",
    "UNDO",
    "SEARCH * 0 10000",
    "UNDO",
    "SEARCH * 0 10000"), "CRUD and repeated rollback of update/remove"))

items.append(case("04_func_search_filter_sort", "functional", block(
    "SHELF S 12",
    "ADD z S 80 50 Alpha",
    "ADD a S 90 50 Beta",
    "ADD m S 90 50 Alpha",
    "ADD q S 70 20 Zed",
    "ADD k S 90 51 Gamma",
    "SEARCH S 80 100",
    "SEARCH * 90 50",
    "SEARCH S 0 49",
    "SEARCH S 91 10000",
    "SEARCH S 70 20"), "filter inclusivity and rating/title/id tie order"))

items.append(case("05_func_report_global", "functional", block(
    "SHELF A 8",
    "SHELF B 8",
    "ADD a1 A 10 100 Ten",
    "ADD a2 A 20 200 Twenty",
    "ADD a3 A 80 300 Eighty",
    "ADD b1 B 90 400 Ninety",
    "ADD b2 B 100 500 Hundred",
    "REPORT *",
    "REPORT A",
    "REPORT B"), "global and scoped aggregates, high threshold"))

items.append(case("06_func_shelf_capacity", "functional", block(
    "SHELF One 2",
    "SHELF Two 2",
    "ADD a One 50 10 A",
    "ADD b One 60 20 B",
    "ADD c One 70 30 C",
    "UPDATE a Two 55 11",
    "UPDATE a One 56 12",
    "ADD d Two 80 40 D",
    "REPORT One",
    "REPORT Two"), "capacity rejection and successful cross-shelf move"))

items.append(case("07_func_undo_chain", "functional", block(
    "SHELF U 9",
    "ADD a U 10 10 A",
    "UPDATE a U 20 20",
    "ADD b U 30 30 B",
    "REMOVE a",
    "UNDO",
    "SEARCH U 0 10000",
    "UNDO",
    "SEARCH U 0 10000",
    "UNDO",
    "REPORT U",
    "UNDO",
    "REPORT U",
    "UNDO",
    "ERR CHECK"), "stack order across add, update, and remove snapshots"))

items.append(case("08_func_cross_state_update", "functional", block(
    "SHELF Left 3",
    "SHELF Right 3",
    "ADD q Left 10 100 Q",
    "ADD r Left 20 200 R",
    "UPDATE q Right 99 101",
    "ADD s Right 40 300 S",
    "UPDATE r Right 41 201",
    "REMOVE r",
    "ADD t Right 42 202 T",
    "REPORT Left",
    "REPORT Right",
    "SEARCH * 0 10000"), "moves, deletes, and capacity changes across commands"))

items.append(case("09_func_rank_tie_break", "functional", block(
    "SHELF R 10",
    "ADD i3 R 90 30 beta",
    "ADD i1 R 90 30 alpha",
    "ADD i2 R 90 30 alpha",
    "ADD i0 R 90 30 Beta",
    "ADD i4 R 89 30 aaa",
    "SEARCH R 0 10000",
    "REPORT R"), "same-title and same-rating deterministic id ties"))

items.append(case("10_func_report_even_median", "functional", block(
    "SHELF M 8",
    "ADD m1 M 10 10 One",
    "ADD m2 M 20 20 Two",
    "ADD m3 M 80 30 Three",
    "ADD m4 M 90 40 Four",
    "REPORT M",
    "REPORT *",
    "UPDATE m2 M 79 21",
    "REPORT M"), "even-count floor median and high-count boundary"))

items.append(case("11_edge_empty", "boundary", "\n   \n\t\n\n", "empty and whitespace-only input"))
items.append(case("12_edge_thresholds", "boundary", block(
    "SHELF T 9",
    "ADD a T 79 100 Near",
    "ADD b T 80 100 High",
    "ADD c T 0 1 Low",
    "ADD d T 100 10000 Peak",
    "SEARCH T 80 100",
    "SEARCH T 79 101",
    "SEARCH T 0 10000",
    "UPDATE a T 80 99",
    "SEARCH T 80 99",
    "REPORT T"), "exact rating/page threshold sweeps"))

items.append(case("13_edge_zero_neg_extremes", "boundary", block(
    "SHELF Z 1",
    "ADD z Z 0 1 Zero",
    "SEARCH Z 0 1",
    "SHELF N -1",
    "ADD n N -5 10 Bad",
    "ADD n N 10 0 Bad",
    "UPDATE z Z 100 10000",
    "SEARCH Z 100 10000",
    "REPORT Z"), "zero rating, minimum pages, negatives, maximum pages"))

items.append(case("14_edge_single_and_ties", "boundary", block(
    "SHELF Solo 1",
    "ADD only Solo 50 50 One",
    "SEARCH * 0 10000",
    "REPORT *",
    "SEARCH Solo 50 50",
    "REMOVE only",
    "SEARCH * 0 10000",
    "REPORT *"), "single entity, inclusive equality, empty after removal"))

items.append(case("15_cf_early_exits", "control_flow", block(
    "ADD",
    "SHELF A",
    "SHELF A 2",
    "ADD b A 1 1 B",
    "ADD b A 2 2 Duplicate",
    "SEARCH Missing 0 10",
    "SEARCH A 101 10",
    "SEARCH A 0 10001",
    "SEARCH A 1 1",
    "REPORT Missing",
    "UNDO",
    "SEARCH A 0 1"), "guard clauses, early returns, and recovery"))

items.append(case("16_cf_guard_continue_break", "control_flow", block(
    "SHELF G 5",
    "SHELF H 5",
    "ADD g1 G 10 10 G1",
    "ADD g2 G 80 20 G2",
    "ADD h1 H 80 20 H1",
    "SEARCH * 80 20",
    "SEARCH G 0 9",
    "UPDATE g1 H 81 21",
    "UPDATE g2 H 82 22",
    "SEARCH * 80 22",
    "REMOVE h1",
    "UNDO",
    "SEARCH H 80 22"), "filter continues, capacity break, and undo recovery"))

items.append(case("17_cf_loop_paths", "control_flow", block(
    "SHELF L1 20",
    "SHELF L2 20",
    *["ADD p%d L%d %d %d Title %d" % (i, i % 2 + 1, (i * 13) % 101, i + 1, i) for i in range(12)],
    "SEARCH L1 0 10000",
    "SEARCH L2 50 8",
    "SEARCH * 90 10000",
    "REPORT L1",
    "REPORT L2",
    "REPORT *"), "many loop branches across repeated scans and reports"))

items.append(case("18_err_syntax_args", "error_handling", block(
    "NOPE",
    "SHELF",
    "SHELF bad!name 5",
    "SHELF S 0",
    "SHELF S 501",
    "SHELF S 5 extra",
    "ADD only",
    "ADD b1 S 10 10",
    "ADD b1 S 10 10",
    "UPDATE b1 S 10",
    "REMOVE",
    "SEARCH *",
    "REPORT",
    "UNDO extra",
    "SHELF S 5",
    "ADD b1 S 10 10 T"),
    "wrong arity, malformed names, unknown command, and recovery"))

items.append(case("19_err_domain_recovery", "error_handling", block(
    "UNDO",
    "REPORT Ghost",
    "SEARCH Ghost 0 10",
    "SHELF Tiny 1",
    "ADD a Tiny 1 1 A",
    "ADD b Tiny 2 2 B",
    "UPDATE b Tiny 3 3 B",
    "REMOVE b",
    "UPDATE a Missing 10 10 A",
    "ADD a Tiny 10 10 Again",
    "UNDO",
    "SEARCH Tiny 0 10",
    "ADD a Tiny 1 1 A"), "domain errors followed by valid recovery commands"))

items.append(case("20_stress_scale", "stress", "STRESS_PLACEHOLDER", "700 deterministic mixed commands"))
items.append(case("21_stress_adversarial_churn", "stress", "CHURN_PLACEHOLDER", "interleaved mutations, undo, scans, reports"))

items.append(case("22_edge_capacity_exact", "boundary", block(
    "SHELF Cap 2",
    "ADD a Cap 10 1 A",
    "ADD b Cap 20 2 B",
    "SEARCH Cap 0 2",
    "UPDATE a Cap 11 3 A",
    "REMOVE b",
    "ADD c Cap 30 4 C",
    "UNDO",
    "ADD c Cap 31 5 C",
    "UNDO",
    "ADD b Cap 32 6 B",
    "REPORT Cap"), "capacity boundary with remove, add, and undo"))

randomizer = random.Random(2026)
stress_lines = []
for index in range(10):
    stress_lines.append("SHELF S%d 80" % index)
for index in range(300):
    shelf = "S%d" % (index % 10)
    rating = randomizer.randint(0, 100)
    pages = randomizer.randint(1, 5000)
    stress_lines.append(
        "ADD b%d %s %d %d Shelf %d" % (index, shelf, rating, pages, index % 37)
    )
for index in range(150):
    shelf = "S%d" % (index % 10)
    rating = randomizer.randint(0, 100)
    pages = randomizer.randint(1, 5000)
    stress_lines.append("UPDATE b%d %s %d %d" % (index, shelf, rating, pages))
for index in range(60):
    stress_lines.append("REMOVE b%d" % (index % 300))
for index in range(80):
    shelf = "*" if index % 3 == 0 else "S%d" % (index % 10)
    low = randomizer.randint(0, 100)
    high = randomizer.randint(100, 10000)
    stress_lines.append("SEARCH %s %d %d" % (shelf, low, high))
for index in range(80):
    scope = "*" if index % 2 == 0 else "S%d" % (index % 10)
    stress_lines.append("REPORT " + scope)
for _ in range(20):
    stress_lines.append("UNDO")
stress_text = "\n".join(stress_lines) + "\n"
items[19] = case("20_stress_scale", "stress", stress_text, "700 deterministic mixed commands")

churn_lines = ["SHELF Hot 80", "SHELF Cold 80", "SHELF New 80"]
for index in range(100):
    shelf = ["Hot", "Cold", "New"][index % 3]
    churn_lines.append(
        "ADD c%d %s %d %d Churn Book %d"
        % (index, shelf, randomizer.randint(0, 100), randomizer.randint(1, 4000), index)
    )
    if index > 0:
        churn_lines.append(
            "UPDATE c%d %s %d %d" % (index - 1, shelf, randomizer.randint(0, 100), randomizer.randint(1, 4000))
        )
    if index % 5 == 0:
        churn_lines.append("REMOVE c%d" % index)
    if index % 7 == 0:
        churn_lines.append("UNDO")
    churn_lines.append("SEARCH %s 0 4000" % ("*" if index % 2 == 0 else shelf))
    churn_lines.append("REPORT " + ("*" if index % 3 == 0 else shelf))
churn_text = "\n".join(churn_lines) + "\n"
items[20] = case("21_stress_adversarial_churn", "stress", churn_text, "interleaved mutations, undo, scans, reports")

manifest = {
    "schema_version": "2.0",
    "task_id": "p433_bookshelf_manager",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": items,
}
with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated", len(items), "cases")
