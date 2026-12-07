#!/usr/bin/env python3
"""Generate deterministic QuickSearch semantic-preservation test corpus."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(2026)


def cmd_add(book_id, year, score, title, author, summary):
    return 'ADD %d %d %d "%s" "%s" "%s"' % (book_id, year, score, title, author, summary)


def emit(case_id, tag, description, lines):
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 3000 if tag == "stress" else 2000,
        "description": description,
    }


def functional_cases():
    c = []
    c.append(emit(
        "03_func_crud", "functional",
        "Create, duplicate, update, delete, undo and cross-command state.",
        [
            cmd_add(101, 2001, 810, "Clean Code", "Robert Martin", "Agile craftsmanship handbook"),
            cmd_add(102, 1994, 920, "Pragmatic Programmer", "Andrew Hunt", "Journey to mastery"),
            cmd_add(101, 2002, 700, "Duplicate", "Nobody", "Must be rejected"),
            "SEARCH \"agile\"",
            'UPDATE 101 2003 860 "Clean Code Revised" "Robert Martin" "Refactoring and craftsmanship"',
            "LIST 2001 2003",
            "DEL 102",
            "SEARCH \"mastery\"",
            "UNDO 2",
            "STATS",
            "QUIT",
        ],
    ))
    c.append(emit(
        "04_func_search_ranking", "functional",
        "Relevance, score and ascending-id tie break in search ranking.",
        [
            cmd_add(4, 2000, 100, "Data Data", "One", "plain"),
            cmd_add(3, 2000, 900, "Data", "Data", "plain"),
            cmd_add(2, 2000, 999, "Other", "Two", "Data"),
            cmd_add(1, 2000, 1000, "Other", "Data", "plain"),
            cmd_add(5, 2000, 500, "Data", "Five", "plain"),
            cmd_add(6, 2000, 500, "Data", "Six", "plain"),
            'SEARCH "data"',
            'SEARCH "DATA"',
            'SEARCH "missing"',
            "QUIT",
        ],
    ))
    c.append(emit(
        "05_func_field_weights", "functional",
        "Title, author and summary weights with repeated terms.",
        [
            cmd_add(10, 1990, 200, "Atlas", "A", "reference"),
            cmd_add(11, 1991, 300, "Maps", "Atlas", "reference"),
            cmd_add(12, 1992, 700, "Maps", "B", "atlas atlas"),
            cmd_add(13, 1993, 100, "Atlas", "C", "atlas"),
            cmd_add(14, 1994, 900, "Maps", "D", "atlas"),
            'SEARCH "ATLAS"',
            "STATS",
            "QUIT",
        ],
    ))
    c.append(emit(
        "06_func_list_range", "functional",
        "Inclusive year ranges and year/id ordering after updates.",
        [
            cmd_add(7, 1999, 300, "G", "A", "s"),
            cmd_add(8, 1999, 900, "H", "B", "s"),
            cmd_add(9, 1985, 400, "I", "C", "s"),
            cmd_add(10, 2010, 500, "J", "D", "s"),
            "LIST 1999 1999",
            "LIST 1980 1998",
            "LIST 2000 2015",
            "LIST",
            'UPDATE 9 1999 450 "I2" "C" "s"',
            "LIST 1999 1999",
            "QUIT",
        ],
    ))
    c.append(emit(
        "07_func_update_undo", "functional",
        "Multiple updates on one id and LIFO restoration.",
        [
            cmd_add(1, 2000, 100, "Original", "A", "first text"),
            'UPDATE 1 2001 200 "First" "A" "first revision"',
            'SEARCH "revision"',
            'UPDATE 1 2002 300 "Second" "A" "second revision"',
            'SEARCH "revision"',
            "UNDO",
            'SEARCH "revision"',
            "UNDO 2",
            'SEARCH "original"',
            "STATS",
            "QUIT",
        ],
    ))
    c.append(emit(
        "08_func_delete_undo_reading", "functional",
        "Deleting a read book and restoring reading membership by undo.",
        [
            cmd_add(20, 1988, 600, "Book Twenty", "Author", "read me"),
            cmd_add(21, 1989, 500, "Book Twenty One", "Other", "not now"),
            "READ 20",
            "STATS",
            "DEL 20",
            "STATS",
            "SEARCH \"twenty\"",
            "UNDO",
            "STATS",
            "LIST 1988 1989",
            "QUIT",
        ],
    ))
    c.append(emit(
        "09_func_read_drop_undo", "functional",
        "Reading-list add/remove errors and inverse replay.",
        [
            cmd_add(30, 2010, 400, "Guide", "Writer", "one"),
            cmd_add(31, 2011, 410, "Guide", "Writer", "two"),
            "READ 30",
            "READ 30",
            "READ 31",
            "STATS",
            "DROP 30",
            "DROP 30",
            "UNDO 2",
            "STATS",
            "DROP 31",
            "UNDO",
            "STATS",
            "QUIT",
        ],
    ))
    c.append(emit(
        "10_func_stats_aggregation", "functional",
        "Floor mean, lower median, author counts and score tie breaks.",
        [
            cmd_add(1, 2000, 101, "A1", "Alpha", "x"),
            cmd_add(2, 2000, 202, "B1", "Beta", "x"),
            cmd_add(3, 2000, 303, "B2", "Beta", "x"),
            cmd_add(4, 2000, 404, "G1", "Gamma", "x"),
            cmd_add(5, 2000, 505, "G2", "Gamma", "x"),
            "STATS",
            "READ 2",
            "READ 4",
            "STATS",
            'UPDATE 5 2001 999 "G2x" "Gamma" "x"',
            "STATS",
            "DEL 4",
            "STATS",
            "UNDO 2",
            "STATS",
            "QUIT",
        ],
    ))
    return c


def boundary_cases():
    c = []
    c.append(emit(
        "11_edge_empty", "boundary",
        "Empty and whitespace-only input produces no output.",
        ["", "   ", "\t \r", "", "QUIT"],
    ))
    c.append(emit(
        "12_edge_thresholds", "boundary",
        "Exact inclusive and exclusive boundaries for every numeric range.",
        [
            cmd_add(1, 0, 0, "Zero", "A", "Origin"),
            cmd_add(999999, 2100, 10000, "Max", "B", "Limit"),
            cmd_add(2, 0, 10000, "Twin", "C", "Same year"),
            'SEARCH "i"',
            "LIST 0 0",
            "LIST 2100 2100",
            "LIST 0 2100",
            cmd_add(3, 2101, 1, "Bad", "D", "x"),
            cmd_add(4, 2000, 10001, "Bad", "E", "x"),
            cmd_add(0, 2000, 1, "Bad", "F", "x"),
            "LIST 2000 1999",
            "UNDO 100",
            "STATS",
            "QUIT",
        ],
    ))
    c.append(emit(
        "13_edge_zero_neg_extremes", "boundary",
        "Zero score, negative values, signed input, empty text and empty search.",
        [
            cmd_add(7, 2000, 0, "Zero Score", "Zed", "nothing"),
            cmd_add(8, 1999, -1, "Negative", "Neg", "bad"),
            cmd_add(-1, 2000, 1, "Negative Id", "Neg", "bad"),
            cmd_add(9, -1, 1, "Negative Year", "Neg", "bad"),
            cmd_add(10, 2000, 10001, "High", "Neg", "bad"),
            cmd_add(11, 2000, -5, "Low", "Neg", "bad"),
            'SEARCH " "',
            'SEARCH ""',
            'UPDATE 7 1888 123 "Old" "Zed" "revised"',
            'SEARCH "zero"',
            "DROP 7",
            "UNDO 3",
            "STATS",
            "QUIT",
        ],
    ))
    c.append(emit(
        "14_edge_single_ties", "boundary",
        "Single-record statistics and exact ties resolved by id or author.",
        [
            cmd_add(40, 2000, 500, "Guide", "Alpha", "x"),
            cmd_add(41, 2000, 500, "Guide", "Beta", "x"),
            cmd_add(42, 2000, 500, "Guide", "Alpha", "x"),
            'SEARCH "guide"',
            "STATS",
            "UNDO",
            "STATS",
            "QUIT",
        ],
    ))
    c.append(emit(
        "15_edge_multi_undo", "boundary",
        "Undo request larger than stack depth and a default-count undo.",
        [
            cmd_add(50, 2000, 100, "A", "A", "x"),
            cmd_add(51, 2000, 200, "B", "B", "x"),
            cmd_add(52, 2000, 300, "C", "C", "x"),
            "READ 50",
            "READ 51",
            'UPDATE 52 2005 999 "C2" "C" "y"',
            "DEL 51",
            "UNDO 100",
            "STATS",
            "SEARCH \"x\"",
            "UNDO",
            "UNDO 0",
            "QUIT",
        ],
    ))
    return c


def control_cases():
    c = []
    c.append(emit(
        "16_cf_guard_recovery", "control_flow",
        "Guard failures, short-circuit recovery and nested mutation paths.",
        [
            cmd_add(60, 1990, 600, "Field Guide", "Writer", "guide to data"),
            cmd_add(60, 1991, 700, "Duplicate", "Writer", "rejected"),
            "READ 60",
            "READ 60",
            "DROP 60",
            "DROP 60",
            'SEARCH "absent"',
            "LIST 1800 1900",
            "UPDATE 999 2000 1 \"No\" \"Body\" \"Here\"",
            'UPDATE 60 1992 650 "Field Guide" "Writer" "guide to data"',
            "STATS",
            "UNDO 3",
            "STATS",
            'SEARCH "guide"',
            "QUIT",
        ],
    ))
    c.append(emit(
        "17_cf_alternating_mutation", "control_flow",
        "Alternating if/else command paths with repeated undo replay.",
        [
            cmd_add(70, 2000, 100, "Alpha", "A", "alpha alpha"),
            "READ 70",
            "UNDO",
            "READ 70",
            "UNDO",
            "READ 70",
            "DROP 70",
            "UNDO",
            "UNDO",
            cmd_add(71, 2001, 200, "Beta", "B", "beta"),
            "DEL 70",
            "UNDO",
            'UPDATE 71 2002 300 "Beta Two" "B" "beta beta"',
            "SEARCH \"beta\"",
            "UNDO 2",
            "STATS",
            "QUIT",
        ],
    ))
    return c


def error_cases():
    c = []
    c.append(emit(
        "18_err_syntax_args", "error_handling",
        "Malformed tokens, arity, numeric types, ranges and unknown commands.",
        [
            "NOPE",
            "ADD 1 2000",
            'ADD x 2000 1 "T" "A" "S"',
            'ADD 1 2000 x "T" "A" "S"',
            'ADD 1 2101 5 "T" "A" "S"',
            'ADD 1 2000 10001 "T" "A" "S"',
            'ADD 1 2000 5 "T" "A"',
            'ADD 1 2000 5 " " "A" "S"',
            'ADD 1 2000 5 "T" "A" "S',
            "SEARCH",
            'SEARCH "   "',
            "LIST 2000",
            "LIST x 2000",
            "LIST 2000 1999",
            "UNDO 0",
            "UNDO x",
            "STATS extra",
            "DEL x",
            "READ x",
            "DROP 99",
            "UNDO",
            'ADD 1 2000 5 "Valid" "A" "recovery"',
            'SEARCH "recovery"',
            "QUIT",
        ],
    ))
    c.append(emit(
        "19_err_domain_recovery", "error_handling",
        "Domain errors followed by valid recovery on the same state.",
        [
            cmd_add(80, 1995, 450, "Recovery", "Writer", "steady"),
            cmd_add(80, 1996, 550, "Again", "Writer", "duplicate"),
            'UPDATE 81 2000 1 "Missing" "W" "x"',
            "DEL 82",
            "READ 83",
            "DROP 80",
            "READ 80",
            "READ 80",
            "STATS",
            "DROP 80",
            "UNDO",
            "STATS",
            "UNDO",
            "STATS",
            'SEARCH "steady"',
            "QUIT",
        ],
    ))
    return c


def scale_stress():
    lines = []
    for i in range(1, 261):
        theme = ["alpha", "beta", "guide", "data", "reference"][i % 5]
        lines.append(cmd_add(1000 + i, 1950 + i % 60, i * 7 % 10001,
                             "%s Handbook %d" % (theme.title(), i),
                             "Author%02d" % (i % 23),
                             "A %s reference with practical notes" % theme))
    for i in range(1, 121):
        ident = 1000 + i * 2
        lines.append('UPDATE %d %d %d "Revised Guide %d" "Author%02d" "updated %s material"'
                     % (ident, 1960 + i % 50, 9000 - i, i, i % 23, ["data", "alpha", "guide"][i % 3]))
    for i in range(1, 41):
        lines.append("DEL %d" % (1000 + i * 7))
    for i in range(1, 61):
        lines.append("READ %d" % (1100 + i))
    for i in range(1, 41):
        lines.append("DROP %d" % (1100 + i))
    for i in range(80):
        term = ["guide", "data", "alpha", "notes", "practical"][i % 5]
        lines.append('SEARCH "%s"' % term)
    for i in range(20):
        low = 1950 + i * 3
        lines.append("LIST %d %d" % (low, low + 17))
    for _ in range(20):
        lines.append("STATS")
    for i in range(60):
        lines.append("UNDO %d" % (1 + i % 3))
    for i in range(20):
        lines.append('SEARCH "%s"' % ["guide", "alpha", "data"][i % 3])
    lines.append("QUIT")
    return emit("20_stress_scale", "stress",
                "Seven-hundred-plus deterministic CRUD/search/undo operations.",
                lines)


def churn_stress():
    lines = []
    terms = ["data", "guide", "alpha", "search", "book"]
    for step in range(260):
        ident = 500 + step % 70
        lane = step % 9
        if lane == 0:
            lines.append(cmd_add(ident, 1980 + step % 40, step * 13 % 10001,
                                 "%s Book %d" % (terms[step % 5].title(), step),
                                 "Churn%02d" % (step % 11),
                                 "Quick %s reference" % terms[(step + 2) % 5]))
        elif lane == 1:
            lines.append('UPDATE %d %d %d "Changed %d" "Churn%02d" "interleaved %s"'
                         % (ident, 1980 + step % 40, step * 17 % 10001, step, step % 11, terms[step % 5]))
        elif lane == 2:
            lines.append("DEL %d" % ident)
        elif lane == 3:
            lines.append("READ %d" % ident)
        elif lane == 4:
            lines.append("DROP %d" % ident)
        elif lane == 5:
            lines.append("UNDO %d" % (1 + step % 4))
        elif lane == 6:
            lines.append('SEARCH "%s"' % terms[step % 5])
        elif lane == 7:
            low = 1980 + step % 20
            lines.append("LIST %d %d" % (low, low + 12))
        else:
            lines.append("STATS")
    lines.append("QUIT")
    return emit("21_stress_adversarial_churn", "stress",
                "Interleaved add/update/delete/read/drop/undo/query churn.",
                lines)


def main():
    """Write all inputs and the manifest consumed by smoke_runner."""
    CASES.mkdir(parents=True, exist_ok=True)
    cases = []
    cases.append(emit(
        "01_smoke_basic", "smoke", "Add, search, list and stats happy path.",
        [
            cmd_add(101, 2001, 800, "Clean Code", "Robert Martin",
                    "A handbook of agile software craftsmanship"),
            cmd_add(102, 1994, 920, "The Pragmatic Programmer", "Andrew Hunt",
                    "Your journey to mastery"),
            'SEARCH "software"',
            "LIST",
            "READ 101",
            "STATS",
            "QUIT",
        ],
    ))
    cases.append(emit(
        "02_smoke_workflow", "smoke", "Create, update, read, undo and report.",
        [
            cmd_add(201, 2010, 640, "Data Guide", "Ada", "search and find"),
            cmd_add(202, 2012, 720, "Atlas", "Grace", "maps and data"),
            'UPDATE 201 2011 700 "Data Guide Two" "Ada" "search deeper"',
            'SEARCH "data"',
            "READ 202",
            "DROP 202",
            "UNDO 2",
            "STATS",
            "QUIT",
        ],
    ))
    cases.extend(functional_cases())
    cases.extend(boundary_cases())
    cases.extend(control_cases())
    cases.extend(error_cases())
    cases.append(scale_stress())
    cases.append(churn_stress())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p348_quicksearch",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
