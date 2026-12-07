"""Generate deterministic semantic-preservation cases for the formatter."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)


def add(rid, name, score, city, active):
    return "ADD %d %s %d %s %d" % (rid, name, score, city, active)


def update(rid, name, score, city, active):
    return "UPDATE %d %s %d %s %d" % (rid, name, score, city, active)


def payload():
    cases = []

    def case(cid, tag, lines, description):
        cases.append((cid, tag, lines, description))

    case("01_smoke_basic", "smoke", [
        "",
        add(10, "alpha", 88, "Boston", 1),
        add(2, "beta", 91, "Austin", 0),
        "QUERY ALL",
        "STATS",
        update(10, "alpha", 95, "Boston", 1),
        "TOP score 1",
        "QUIT",
        add(99, "ignored", 1, "Nowhere", 0),
    ], "Basic add, query, statistics, update, ranking, and QUIT handling.")

    case("02_smoke_workflow", "smoke", [
        add(1, "Alice", 70, "Paris", 1),
        add(2, "Bob", 70, "Berlin", 0),
        add(3, "Cara", 55, "Paris", 1),
        "FORMAT DEDUP city",
        "TOP score 2",
        "UNDO",
        "QUERY city EQ Paris",
        "STATS",
    ], "Batch deduplication, ranking, undo, and cross-command state.")

    case("03_func_crud", "functional", [
        add(7, "north", 40, "Oslo", 1),
        add(7, "duplicate", 1, "Oslo", 0),
        "QUERY ALL",
        update(7, "north2", 44, "Oslo", 1),
        "QUERY id EQ 7",
        "DELETE 7",
        "QUERY ALL",
        "DELETE 7",
        add(7, "again", 12, "Lima", 0),
        "STATS",
    ], "Create, duplicate rejection, update, delete, missing delete, and reuse.")

    case("04_func_dedup", "functional", [
        add(5, "sam", 50, "Rome", 1),
        add(2, "sam", 60, "Rome", 0),
        add(9, "tia", 70, "Oslo", 1),
        add(4, "sam", 80, "Oslo", 1),
        add(8, "tia", 90, "Rome", 0),
        "FORMAT DEDUP name",
        "STATS",
        "FORMAT DEDUP city",
        "QUERY ALL",
        "UNDO",
        "STATS",
    ], "Name and city deduplication keep the lowest id and remain undoable.")

    case("05_func_scale", "functional", [
        add(1, "tiny", 1, "A", 1),
        add(2, "near", 99, "B", 0),
        add(3, "half", 500, "C", 1),
        add(4, "max", 1000, "D", 0),
        "FORMAT SCALE score 50",
        "QUERY score GE 500",
        "STATS",
        "UNDO",
        "FORMAT SCALE score 200",
        "QUERY ALL",
    ], "Integer score scaling, clamping, filtering, and undo restoration.")

    case("06_func_upper", "functional", [
        add(11, "MiXed_Name", 10, "new-york", 1),
        add(3, "lower", 20, "PARIS", 0),
        "FORMAT UPPER name",
        "FORMAT UPPER city",
        "QUERY name NE MiXed_Name",
        "QUERY ALL",
        "UNDO",
        "QUERY city EQ NEW-YORK",
    ], "ASCII uppercase transformation on name and city with undo.")

    case("07_func_query_ops", "functional", [
        add(1, "a", 10, "x", 0),
        add(2, "b", 20, "y", 1),
        add(3, "c", 30, "x", 1),
        add(4, "d", 40, "z", 0),
        "QUERY score EQ 20",
        "QUERY score NE 20",
        "QUERY score LT 30",
        "QUERY score LE 30",
        "QUERY score GT 20",
        "QUERY score GE 30",
        "QUERY city EQ x",
        "QUERY name NE c",
        "QUERY active EQ 1",
        "QUERY id GE 3",
    ], "Every comparison operator for numeric and string query fields.")

    case("08_func_rank_tiebreak", "functional", [
        add(9, "beta", 80, "q", 1),
        add(4, "alpha", 80, "q", 1),
        add(6, "beta", 95, "q", 0),
        add(1, "zulu", 80, "q", 1),
        add(3, "alpha", 80, "q", 0),
        add(2, "Alpha", 80, "q", 1),
        "TOP score 4",
        "TOP name 5",
        "TOP score 99",
    ], "Descending score ranking and ascending name ranking with id ties.")

    case("09_func_undo_chain", "functional", [
        add(1, "one", 10, "a", 1),
        add(2, "two", 20, "b", 0),
        update(1, "ONE", 30, "c", 1),
        "DELETE 2",
        "UNDO",
        "QUERY ALL",
        "UNDO",
        "QUERY ALL",
        "UNDO",
        "QUERY ALL",
        "UNDO",
        "UNDO",
    ], "Multi-level undo replays inverse states in strict LIFO order.")

    case("10_func_stats", "functional", [
        add(1, "aa", 1, "z", 1),
        add(2, "bb", 9, "z", 0),
        add(3, "cc", 5, "a", 1),
        add(4, "aa", 7, "m", 1),
        add(5, "dd", 100, "a", 0),
        "STATS",
        "DELETE 5",
        "STATS",
    ], "Aggregates, integer mean and median, duplicate names, and city ties.")

    case("11_edge_empty", "boundary", [
        "   ",
        "",
        "\t",
        "QUIT",
    ], "Whitespace-only input exits cleanly without output.")

    case("12_edge_thresholds", "boundary", [
        add(1, "zero", 0, "edge", 0),
        add(1000000, "maxid", 1000, "edge", 1),
        "FORMAT SCALE score 0",
        "FORMAT SCALE score 200",
        "QUERY score EQ 1000",
        "QUERY id LE 1",
        "QUERY active EQ 0",
        "TOP score 1",
        "TOP name 1",
    ], "Exact lower and upper thresholds for ids, scores, active, and pct.")

    case("13_edge_zero_neg_extremes", "boundary", [
        "ADD 0 bad 10 x 0",
        add(1, "neg", 0, "x", 1),
        "QUERY score GE -5",
        "QUERY id LE 0",
        "ADD 2 bad 1001 x 0",
        "FORMAT SCALE score -1",
        "QUERY id EQ +1",
        "QUERY score EQ 0",
        "DELETE 1",
        "QUERY ALL",
    ], "Signed query parsing, zero score, and invalid negative domain values.")

    case("14_edge_single_and_ties", "boundary", [
        add(42, "only", 321, "solo", 1),
        "STATS",
        "TOP score 3",
        "TOP name 2",
        add(8, "only", 321, "solo", 0),
        "TOP score 2",
        "FORMAT DEDUP name",
        "TOP score 2",
    ], "Single-record statistics, overlong top-k requests, and exact ties.")

    case("15_cf_early_exits", "control_flow", [
        "ADD 1 a 1 x 1",
        "ADD",
        "UPDATE 1 a 2 x",
        "FORMAT DEDUP",
        "TOP score",
        "QUERY name LT a",
        "STATS extra",
        "QUIT",
        "ADD 2 b 2 y 1",
        "QUERY ALL",
    ], "Early validation returns and QUIT terminating before trailing input.")

    case("16_cf_loop_continue_break", "control_flow", [
        add(1, "loop", 10, "same", 1),
        add(2, "loop", 20, "same", 0),
        add(3, "loop", 30, "same", 1),
        add(4, "other", 40, "same", 0),
        "QUERY score GE 20",
        "FORMAT DEDUP name",
        "FORMAT DEDUP city",
        "STATS",
        "",
        "UNDO",
        "QUERY ALL",
    ], "Loop scans, duplicate skipping, blank-line continue, and recovery.")

    case("17_err_syntax_args", "error_handling", [
        "ADD 1 a 1",
        "UPDATE 1 a 2 x 1 extra",
        "DELETE",
        "FORMAT",
        "FORMAT DEDUP age",
        "QUERY",
        "QUERY ALL extra",
        "QUERY score LIKE 2",
        "TOP score 0",
        "TOP age 2",
        "STATS extra",
        "UNDO extra",
        "NOPE 1 2",
    ], "Syntax, arity, rule, operator, and unknown-command error codes.")

    case("18_err_domain_recovery", "error_handling", [
        "ADD -1 bad 1 x 0",
        "ADD 1 bad 1001 x 0",
        "ADD 1 bad 1 x 2",
        "ADD 1 bad name 1 x 1",
        add(1, "good", 10, "x", 1),
        "ADD 1 other 20 y 0",
        "UPDATE 2 other 20 y 0",
        "DELETE 2",
        "UNDO",
        "UNDO",
        "QUERY id EQ 1",
        add(2, "next", 20, "y", 0),
        "STATS",
    ], "Domain validation failures followed by valid recovery operations.")

    rng = random.Random(2026)
    names = ["n%d" % i for i in range(1, 21)]
    cities = ["c%d" % i for i in range(1, 9)]
    stress = []
    for rid in range(1, 241):
        stress.append(add(rid, names[rid % len(names)], (rid * 37) % 1001,
                          cities[rid % len(cities)], rid % 2))
    for index in range(80):
        rid = 1 + (index * 17) % 240
        stress.append(update(rid, names[(index + 3) % len(names)],
                             (index * 53 + 11) % 1001,
                             cities[(index + 1) % len(cities)], index % 2))
    for index in range(40):
        stress.append("FORMAT SCALE score %d" % (10 + (index * 13) % 191))
    for index in range(250):
        rid = 1 + (index * 29) % 240
        selector = index % 5
        if selector == 0:
            stress.append("QUERY score GE %d" % ((index * 7) % 1001))
        elif selector == 1:
            stress.append("QUERY city EQ %s" % cities[index % len(cities)])
        elif selector == 2:
            stress.append("TOP score %d" % (1 + index % 12))
        elif selector == 3:
            stress.append("STATS")
        else:
            stress.append("QUERY id LE %d" % (rid + 2))
    for index in range(40):
        stress.append("UNDO")
    case("19_stress_scale", "stress", stress,
         "650 deterministic commands covering scale, filters, ranks, stats, undo.")

    churn = []
    for rid in range(1, 81):
        churn.append(add(rid, names[rid % len(names)], (rid * 19) % 1001,
                         cities[rid % len(cities)], rid % 2))
    for index in range(420):
        rid = 1 + (index * 13) % 120
        selector = index % 7
        if selector == 0:
            churn.append(add(rid, names[(index + 5) % len(names)],
                             (index * 31) % 1001, cities[index % len(cities)], 1))
        elif selector == 1:
            churn.append(update(rid, names[(index + 1) % len(names)],
                                (index * 41) % 1001, cities[(index + 2) % len(cities)], 0))
        elif selector == 2:
            churn.append("DELETE %d" % rid)
        elif selector == 3:
            churn.append("UNDO")
        elif selector == 4:
            churn.append("QUERY score LE %d" % ((index * 23) % 1001))
        elif selector == 5:
            churn.append("FORMAT DEDUP %s" % ("name" if index % 2 == 0 else "city"))
        else:
            churn.append("TOP name %d" % (1 + index % 9))
    case("20_stress_adversarial_churn", "stress", churn,
         "500 interleaved add/update/delete/undo/query/format/rank operations.")

    case("21_func_cross_state", "functional", [
        add(1, "red", 200, "north", 1),
        add(2, "Blue", 400, "south", 0),
        add(3, "red", 600, "north", 1),
        "FORMAT UPPER name",
        "FORMAT SCALE score 150",
        "TOP score 2",
        "FORMAT DEDUP city",
        "QUERY name EQ RED",
        "UNDO",
        "FORMAT UPPER city",
        "STATS",
        "UNDO",
        "STATS",
    ], "Interleaved formatting, ranking, filtering, undo, and aggregation.")

    case("22_edge_lex_order", "boundary", [
        add(4, "alpha", 70, "zeta", 1),
        add(2, "Alpha", 70, "Zeta", 1),
        add(3, "_under", 70, "alpha", 0),
        add(1, "Zulu", 70, "Zulu", 1),
        add(5, "beta", 70, "alpha", 0),
        "TOP name 5",
        "TOP score 5",
        "FORMAT DEDUP city",
        "STATS",
    ], "ASCII lexicographic ordering and tie-breaking for rank and city stats.")

    return cases


def main():
    cases = payload()
    manifest_cases = []
    for cid, tag, lines, description in cases:
        text = "\n".join(lines)
        if text:
            text += "\n"
        (CASES / (cid + ".in")).write_text(text, encoding="utf-8")
        manifest_cases.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 3000 if tag == "stress" else 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p403_data_formatter",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )


if __name__ == "__main__":
    main()
