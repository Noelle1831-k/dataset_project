"""Generate deterministic bookshelf protocol cases and manifest (seed 7777)."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, lines, description):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "_lines": lines,
    })


def register(book_id, title, author, year, shelf, rating, note="-"):
    return ("REGISTER id=%s title=%s author=%s year=%d shelf=%s rating=%d note=%s"
            % (book_id, title, author, year, shelf, rating, note))


def stress_scale():
    lines = []
    shelves = ["classics", "science", "history", "art", "fiction"]
    authors = ["austen", "orwell", "smith", "curie", "homer", "turing"]
    for index in range(220):
        book_id = "s%04d" % index
        lines.append(register(
            book_id, "title%04d" % index, authors[index % len(authors)],
            1950 + index % 151, shelves[index % len(shelves)], index % 6,
            "note%03d" % (index % 40)))
    for index in range(150):
        target = "s%04d" % RNG.randrange(0, 220)
        field = RNG.choice(["rating", "shelf", "note"])
        if field == "rating":
            lines.append("UPDATE id=%s rating=%d" % (target, RNG.randrange(0, 6)))
        elif field == "shelf":
            lines.append("UPDATE id=%s shelf=%s" % (target, shelves[RNG.randrange(0, 5)]))
        else:
            lines.append("UPDATE id=%s note=n%02d" % (target, RNG.randrange(0, 40)))
    for _ in range(90):
        lines.append("REMOVE id=s%04d" % RNG.randrange(0, 220))
    for index in range(70):
        sort_key = ["rating", "year", "title", "id"][index % 4]
        order = ["asc", "desc"][index % 2]
        lines.append("FILTER shelf=%s rating_min=%d sort=%s order=%s limit=%d"
                     % (shelves[index % 5], index % 4, sort_key, order, 20))
    for _ in range(40):
        lines.append("LEADERBOARD k=%d shelf=%s" % (RNG.randrange(1, 31), shelves[RNG.randrange(0, 5)]))
    for index in range(25):
        lines.append("ROLLBACK steps=%d" % (index % 4 + 1))
        if index % 5 == 0:
            lines.append("REPORT")
    return lines


def adversarial_churn():
    lines = []
    shelves = ["alpha", "beta", "gamma", "delta"]
    for cycle in range(18):
        book_id = "c%02d" % (cycle % 7)
        lines.append(register(book_id, "book%02d" % cycle, "author%02d" % (cycle % 4),
                              1980 + cycle, shelves[cycle % 4], cycle % 6,
                              "r%02d" % (cycle % 9)))
        lines.append("UPDATE id=%s rating=%d shelf=%s note=u%02d"
                     % (book_id, (cycle + 2) % 6, shelves[(cycle + 1) % 4], cycle))
        lines.append("FILTER sort=rating order=desc limit=5")
        lines.append("REMOVE id=c%02d" % ((cycle + 3) % 7))
        lines.append("ROLLBACK steps=%d" % (cycle % 3 + 1))
        lines.append("LEADERBOARD k=4")
        lines.append("FILTER shelf=%s sort=year order=asc" % shelves[(cycle + 2) % 4])
        if cycle % 3 == 0:
            lines.append("REPORT")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


add("01_smoke_basic", "smoke", [
    register("b1", "Dune", "Herbert", 1965, "scifi", 5, "favorite"),
    register("b2", "Emma", "Austen", 1815, "classics", 4),
    "FILTER sort=rating order=desc",
    "REPORT",
    "EXIT",
], "register two books, filter, report, then exit")

add("02_smoke_workflow", "smoke", [
    register("b1", "Dune", "Herbert", 1965, "scifi", 5, "favorite"),
    register("b2", "Emma", "Austen", 1815, "classics", 4),
    register("b3", "Odyssey", "Homer", 1750, "classics", 3),
    "UPDATE id=b2 rating=5 shelf=favorites note=great",
    "REMOVE id=b3",
    "LEADERBOARD k=3",
    "ROLLBACK steps=2",
    "FILTER sort=id",
    "REPORT",
    "QUIT",
], "stateful CRUD, leaderboard, rollback, and report")

add("03_func_register_update", "functional", [
    register("a1", "Alpha", "Ann", 2000, "one", 1),
    register("a2", "Beta", "Bob", 2001, "two", 2, "x"),
    "UPDATE id=a1 shelf=two rating=5 note=done",
    "UPDATE id=a2 rating=0",
    "FILTER shelf=two sort=title",
    "FILTER id=a1",
    "REPORT",
], "registration and replacement updates")

add("04_func_filter_sort", "functional", [
    register("k3", "Gamma", "Zed", 1999, "s1", 3),
    register("k1", "Alpha", "Amy", 2005, "s1", 3),
    register("k2", "Beta", "Bob", 2001, "s2", 4),
    register("k4", "Delta", "Ann", 2005, "s2", 3),
    "FILTER sort=title order=asc",
    "FILTER sort=title order=desc limit=2",
    "FILTER sort=year order=desc",
    "FILTER sort=rating order=desc",
    "FILTER sort=id order=desc",
], "all sort keys, both orders, ties, and limits")

add("05_func_leaderboard_ties", "functional", [
    register("t1", "One", "A", 2000, "x", 5),
    register("t2", "Two", "B", 2010, "x", 5),
    register("t3", "Three", "C", 2010, "y", 5),
    register("t4", "Four", "D", 2000, "y", 4),
    register("t5", "Five", "E", 2020, "x", 5),
    "LEADERBOARD k=5",
    "LEADERBOARD k=3 shelf=x",
    "LEADERBOARD k=5",
], "rating, year, and id tie-breaking")

add("06_func_rollback_chain", "functional", [
    register("r1", "First", "A", 2000, "s", 1),
    register("r2", "Second", "B", 2001, "s", 2),
    "UPDATE id=r1 rating=4",
    "REMOVE id=r2",
    "UPDATE id=r1 shelf=top note=final",
    "ROLLBACK steps=2",
    "FILTER sort=id",
    "ROLLBACK steps=2",
    "FILTER sort=id",
    "REPORT",
], "multi-step rollback replay over create, update, remove")

add("07_func_report_metrics", "functional", [
    register("m1", "A", "W", 2000, "a", 0),
    register("m2", "B", "X", 2001, "a", 1),
    register("m3", "C", "Y", 2002, "b", 3),
    register("m4", "D", "Z", 2003, "b", 5),
    register("m5", "E", "Q", 2004, "c", 5),
    "UPDATE id=m2 rating=5",
    "REPORT",
], "even-count median, average, p90, shelf aggregates")

add("08_func_remove_restore", "functional", [
    register("z1", "Keep", "A", 2000, "s", 2),
    register("z2", "Gone", "B", 2001, "s", 5),
    "REMOVE id=z2",
    "FILTER",
    "ROLLBACK steps=1",
    "FILTER",
    "LEADERBOARD k=2",
], "remove then restore exact prior book")

add("09_func_search_ranges", "functional", [
    register("f1", "Old", "A", 1000, "rare", 0),
    register("f2", "Mid", "B", 1500, "rare", 2),
    register("f3", "New", "C", 2000, "new", 4),
    register("f4", "Top", "D", 2100, "new", 5),
    "FILTER year_min=1500 year_max=2000",
    "FILTER rating_min=4",
    "FILTER shelf=rare rating_min=1",
    "FILTER year_min=1600 year_max=1599",
], "inclusive ranges, empty result, and invalid range")

add("10_func_cross_command_state", "functional", [
    register("x1", "Atlas", "Ann", 1980, "maps", 4, "a"),
    register("x2", "Biology", "Ben", 1990, "science", 3, "b"),
    register("x3", "Chronicle", "Cara", 2000, "history", 5, "c"),
    "UPDATE id=x2 shelf=reference rating=4",
    "FILTER shelf=reference",
    "LEADERBOARD k=2",
    "ROLLBACK steps=1",
    "FILTER shelf=reference",
    "REPORT",
], "cross-command state and one-step undo")

add("11_edge_empty", "boundary", [
    "FILTER",
    "FILTER sort=rating order=desc limit=1",
    "LEADERBOARD",
    "REPORT",
    "ROLLBACK steps=1",
], "all queries against an empty collection")

add("12_edge_thresholds", "boundary", [
    register("e0", "Zero", "A", 2000, "s", 0),
    register("e1", "One", "B", 2000, "s", 1),
    register("e2", "Two", "C", 2000, "s", 2),
    register("e3", "Three", "D", 2000, "s", 3),
    register("e4", "Four", "E", 2000, "s", 4),
    register("e5", "Five", "F", 2000, "s", 5),
    "FILTER rating_min=0",
    "FILTER rating_min=1",
    "FILTER rating_min=2 limit=2",
    "FILTER rating_min=5",
    "FILTER year_min=2000 year_max=2000",
], "exact rating and year threshold sweeps")

add("13_edge_zero_neg_extremes", "boundary", [
    register("n1", "MinYear", "A", 1000, "s", 0),
    register("n2", "MaxYear", "B", 2100, "s", 0),
    register("n3", "BadLow", "C", 999, "s", 1),
    register("n4", "BadHigh", "D", 2101, "s", 1),
    "UPDATE id=n1 rating=-1",
    "UPDATE id=n2 rating=6",
    "FILTER year_min=1000 year_max=1000",
    "FILTER year_min=2100 year_max=2100",
    "REPORT",
], "zero ratings and lower/upper numeric extremum checks")

add("14_edge_single_and_ties", "boundary", [
    register("only", "Solo", "One", 2024, "single", 5, "only"),
    "FILTER",
    "LEADERBOARD k=1",
    "REPORT",
    register("tie1", "Same", "AA", 2000, "dup", 2),
    register("tie2", "Same", "BB", 2000, "dup", 2),
    register("tie3", "Same", "CC", 2000, "dup", 2),
    "FILTER sort=title",
    "FILTER sort=year order=desc",
], "single-record collection and three-way ties")

add("15_cf_early_exits", "control_flow", [
    "REPORT",
    "EXIT ignored tokens",
    register("never", "No", "No", 2000, "s", 1),
], "EXIT immediately short-circuits remaining input")

add("16_cf_loop_continue_break", "control_flow", [
    "",
    register("l1", "Loop", "A", 2000, "s", 3),
    "   ",
    "FILTER sort=rating order=desc limit=1",
    "UPDATE id=missing rating=2",
    "LEADERBOARD k=1",
    "QUIT trailing",
    register("never2", "No", "No", 2000, "s", 1),
], "blank lines, error recovery, and QUIT termination")

add("17_err_syntax_args", "error_handling", [
    "REGISTER noequals",
    "REGISTER id=p title=a title=b author=c year=2000 shelf=s rating=1",
    "FROB x=1",
    "REPORT extra",
    "FILTER sort=author",
    "FILTER limit=0",
    "FILTER limit=101",
    "UPDATE id=p rating=2 extra=3",
    "ROLLBACK steps=0",
    "ROLLBACK steps=101",
    register("ok1", "Recover", "R", 2000, "s", 2),
    "FILTER",
], "syntax, unknown command, duplicate key, and argument recovery")

add("18_err_domain_recovery", "error_handling", [
    register("d1", "Dup", "A", 2000, "s", 1),
    register("d1", "Dup2", "B", 2001, "s", 2),
    "UPDATE id=none rating=2",
    "REMOVE id=none",
    "UPDATE id=d1",
    "UPDATE id=d1 rating=9",
    register("bad", "Bad", "C", 999, "s", 3),
    register("bad2", "Bad2", "C", 2000, "s", -1),
    register("d2", "Good", "D", 2001, "s", 4),
    "FILTER",
    "ROLLBACK steps=1",
    "FILTER sort=id",
], "duplicate IDs, missing IDs, ranges, and clean recovery")

add("19_stress_scale", "stress", stress_scale(),
    "600+ deterministic CRUD, filter, rank, rollback, report commands")

add("20_stress_adversarial_churn", "stress", adversarial_churn(),
    "interleaved create/update/remove/rollback/query cycles")


def main():
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        payload = case["_lines"]
        text = "\n".join(payload) + "\n"
        (ROOT / case["in_file"]).write_text(text, encoding="utf-8")
        clean = {key: value for key, value in case.items() if key != "_lines"}
        manifest_cases.append(clean)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p433_bookshelf_manager",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated_cases=%d" % len(CASES))
    print("stress_commands=%d" % len(CASES[-2]["_lines"]))


if __name__ == "__main__":
    main()
