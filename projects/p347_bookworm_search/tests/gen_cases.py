"""Deterministic generator for the BookWorm Search semantic test suite."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"

TAGS = [
    "scifi", "classic", "history", "poetry", "mystery", "biography",
    "science", "fantasy", "essay", "drama",
]


def book_line(book_id, title, author, year, pages, rating, tags):
    return "ADD " + "|".join(
        [book_id, title, author, str(year), str(pages), str(rating), tags]
    )


def build_smoke_basic():
    return [
        book_line("bk01", "Dune", "Frank Herbert", 1965, 412, 9200, "scifi,classic"),
        book_line("bk02", "Neuromancer", "William Gibson", 1984, 271, 8800, "scifi,cyberpunk"),
        book_line("bk03", "Walden", "Henry Thoreau", 1854, 352, 7400, "essay,classic"),
        "SEARCH any|dune",
        "TOP 2",
        "STATS",
        "STATS scifi",
        "QUIT",
    ]


def build_smoke_workflow():
    return [
        book_line("w01", "The Hobbit", "Tolkien", 1937, 310, 9100, "fantasy,classic"),
        book_line("w02", "Silmarillion", "Tolkien", 1977, 365, 8300, "fantasy"),
        book_line("w03", "Beowulf", "Anonymous", 1000, 180, 7000, "poetry,classic"),
        book_line("w04", "Hyperion", "Dan Simmons", 1989, 482, 9400, "scifi,poetry"),
        "UPDATE w04|rating|9000",
        "DEL w03",
        "SEARCH author|tolkien",
        "TOP 3|fantasy",
        "STATS classic",
        "UNDO",
        "STATS classic",
        "SEARCH any|beowulf",
        "QUIT",
    ]


def build_add_delete():
    return [
        book_line("a1", "Book One", "Author A", 2001, 100, 5000, "one"),
        book_line("a2", "Book Two", "Author B", 2002, 200, 6000, "two"),
        book_line("a1", "Duplicate", "Author C", 2003, 300, 7000, "three"),
        "DEL a1",
        "SEARCH title|book",
        "TOP 5",
        book_line("a1", "Book Reborn", "Author A", 2010, 150, 5500, "one,new"),
        "SEARCH title|reborn",
        "DEL a1",
        "DEL a1",
        "UNDO",
        "STATS",
        "QUIT",
    ]


def build_update_fields():
    return [
        book_line("u1", "Old Title", "Old Author", 1999, 200, 4000, "alpha"),
        "UPDATE u1|title|New Title Here",
        "UPDATE u1|author|New Author",
        "UPDATE u1|year|2020",
        "UPDATE u1|pages|640",
        "UPDATE u1|rating|10000",
        "UPDATE u1|tags|zeta,alpha,beta",
        "UPDATE u1|tags|-",
        "SEARCH any|new title",
        "SEARCH tag|alpha",
        "STATS",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT",
    ]


def build_search_modes():
    return [
        book_line("s1", "Foundation", "Isaac Asimov", 1951, 255, 9000, "scifi,classic"),
        book_line("s2", "Foundation and Empire", "Isaac Asimov", 1952, 247, 8700, "scifi"),
        book_line("s3", "The Robots of Dawn", "Isaac Asimov", 1983, 419, 8100, "scifi,mystery"),
        book_line("s4", "Foundation's Edge", "Gregory Benford", 1982, 405, 7000, "scifi"),
        "SEARCH title|foundation",
        "SEARCH author|asimov",
        "SEARCH tag|mystery",
        "SEARCH any|robot",
        "SEARCH title|FOUNDATION",
        "SEARCH any|zzz",
        "TOP 2|scifi",
        "QUIT",
    ]


def build_ranking_ties():
    return [
        book_line("aa", "Tie One", "Auth", 2000, 300, 9000, "t"),
        book_line("bb", "Tie Two", "Auth", 2000, 14, 9010, "t"),
        book_line("b10", "Lex Ten", "Auth", 2000, 300, 8800, "t"),
        book_line("b9", "Lex Nine", "Auth", 2000, 300, 8800, "t"),
        "TOP 10",
        "TOP 2",
        "TOP 0",
        "SEARCH tag|t",
        "QUIT",
    ]


def build_topk_filter():
    return [
        book_line("k1", "Alpha", "A", 2010, 400, 9500, "scifi,drama"),
        book_line("k2", "Beta", "B", 1990, 120, 9300, "scifi"),
        book_line("k3", "Gamma", "C", 2020, 50, 9900, "poetry"),
        book_line("k4", "Delta", "D", 2005, 299, 9100, "drama"),
        "TOP 2|scifi",
        "TOP 100|scifi",
        "TOP 100|poetry",
        "TOP 3|none",
        "TOP 101",
        "TOP -1",
        "QUIT",
    ]


def build_stats():
    return [
        book_line("g1", "One", "A", 2001, 100, 5000, "x,y"),
        book_line("g2", "Two", "B", 1990, 200, 6000, "y"),
        book_line("g3", "Three", "C", 2020, 301, 7000, "y,z"),
        book_line("g4", "Four", "D", 1980, 400, 8000, "z"),
        "STATS",
        "STATS y",
        "STATS z",
        "STATS q",
        "DEL g4",
        "STATS",
        "TOP 4|z",
        "QUIT",
    ]


def build_undo_chain():
    return [
        book_line("h1", "History One", "A", 2000, 100, 1000, "h"),
        book_line("h2", "History Two", "B", 2001, 200, 2000, "h"),
        book_line("h3", "History Three", "C", 2002, 300, 3000, "h"),
        "UPDATE h2|rating|9999",
        "DEL h3",
        "SEARCH any|history",
        "TOP 5",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "TOP 5",
        "STATS",
        "QUIT",
    ]


def build_cross_state():
    return [
        book_line("c1", "Quiet Field", "Nora Vale", 2015, 320, 8600, "drama"),
        book_line("c2", "Loud City", "Nora Vale", 2016, 280, 8700, "drama,urban"),
        "SEARCH title|quiet",
        "UPDATE c1|title|Roaring Field",
        "SEARCH title|quiet",
        "SEARCH title|roaring",
        "SEARCH any|nora",
        "DEL c1",
        "SEARCH any|nora",
        "UNDO",
        "SEARCH any|nora",
        "STATS",
        "QUIT",
    ]


def build_tags():
    return [
        book_line("t1", "Tag One", "A", 2000, 100, 5000, "SciFi,sciFi,scifi"),
        book_line("t2", "Tag Two", "B", 2001, 200, 6000, "beta,alpha"),
        book_line("t3", "Tag Three", "C", 2002, 300, 7000, "alpha,gamma,beta"),
        "SEARCH tag|scifi",
        "SEARCH tag|SCIFI",
        "STATS",
        "TOP 3",
        book_line("t4", "Too Many", "D", 2003, 100, 100, "a,b,c,d,e"),
        book_line("t5", "Bad Tag", "E", 2004, 100, 100, "UPPER"),
        book_line("t6", "Long Tag", "F", 2005, 100, 100, "abcdefghijklmnopq"),
        "STATS",
        "QUIT",
    ]


def build_boundary_empty():
    return ["", "   ", "\t", "  \t  ", ""]


def build_thresholds():
    return [
        book_line("t1", "Low", "A", 1000, 1, 0, "-"),
        book_line("t2", "High", "B", 2100, 100000, 10000, "z"),
        book_line("t3", "Edge", "C", 2000, 300, 5000, "x"),
        "TOP 0",
        "TOP 100",
        "SEARCH title|low",
        "STATS",
        book_line("t4", "Bad Year", "D", 999, 10, 10, "-"),
        book_line("t5", "Bad Pages", "E", 2020, 0, 10, "-"),
        book_line("t6", "Bad Rating", "F", 2020, 10, 10001, "-"),
        book_line("t7", "Five Tags", "G", 2020, 10, 10, "a,b,c,d,e"),
        "UNDO",
        "STATS z",
        "QUIT",
    ]


def build_zero_neg_extremes():
    return [
        book_line("z1", "Zero", "Z", 1000, 1, 0, "a,b,c,d"),
        book_line("z2", "Maxed", "Y", 2100, 100000, 10000, "-"),
        "UPDATE z1|rating|10000",
        "UPDATE z1|pages|100000",
        "UPDATE z2|rating|0",
        "TOP 5",
        "STATS",
        "ADD no!|Bad|Id|2020|10|10|-",
        "ADD 1234567890123456789012345|Bad|Id|2020|10|10|-",
        book_line("q1", "Plus", "P", "+2020", 10, 10, "-"),
        "DEL z9",
        "SEARCH any|zero",
        "TOP 1|a",
        "QUIT",
    ]


def build_single_ties():
    return [
        book_line("only", "Solo Book", "Solo Author", 2021, 333, 7500, "solo"),
        "STATS",
        "TOP 5",
        "SEARCH any|solo",
        "UPDATE only|pages|334",
        "STATS",
        book_line("m1", "Mirror A", "M", 2000, 300, 8000, "m"),
        book_line("m2", "Mirror B", "M", 2000, 300, 8000, "m"),
        book_line("m3", "Mirror C", "M", 2000, 300, 8000, "m"),
        "TOP 10|m",
        "STATS m",
        "QUIT",
    ]


def build_queries_boundary():
    return [
        book_line("e1", "Edge Book", "Edge Author", 2010, 150, 5000, "edge"),
        "SEARCH title|",
        "SEARCH bogus|edge",
        "SEARCH author|",
        "SEARCH tag|EDGE",
        "SEARCH any|edge",
        "TOP 0|edge",
        "STATS EDGE",
        "STATS nope",
        "SEARCH author|edge author",
        "QUIT",
    ]


def build_early_exits():
    return [
        book_line("x1", "Before Quit", "A", 2000, 100, 5000, "x"),
        "SEARCH any|before",
        "QUIT",
        book_line("x2", "After Quit", "B", 2001, 200, 6000, "x"),
        "TOPP 3",
        "SEARCH any|after",
        "QUIT",
    ]


def build_loop_branching():
    lines = []
    for index in range(1, 13):
        tag = "even" if index % 2 == 0 else "odd"
        lines.append(book_line("L%02d" % index, "Loop %d" % index, "Auth %d" % (index % 3),
                               1990 + index, 100 + index * 17, 4000 + index * 111, tag))
    lines.extend([
        "SEARCH tag|even",
        "SEARCH tag|odd",
        "SEARCH tag|missing",
        "SEARCH title|loop 1",
        "TOP 6",
        "BADCMD",
        "UPDATE L01|rating|9999",
        "UPDATE L02|rating|0",
        "SEARCH title|loop",
        "TOP 4|even",
        "STATS even",
        "STATS odd",
        "DEL L03",
        "DEL L04",
        "STATS",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT",
    ])
    return lines


def build_syntax_args():
    return [
        "FOO",
        "ADD a|b",
        "ADD a|b|c|d|e|f|g|h",
        "ADD",
        "UPDATE a|title",
        "UPDATE",
        "DEL",
        "DEL a|b",
        "UNDO now",
        "TOP",
        "TOP one",
        "SEARCH",
        "SEARCH title",
        "STATS a|b",
        "SEARCH title|x|y",
        book_line("ok1", "Recovered", "Auth", 2020, 100, 5000, "ok"),
        "SEARCH any|recovered",
        "QUIT",
    ]


def build_domain_errors():
    return [
        book_line("d1", "Domain One", "A", 2000, 100, 5000, "d"),
        book_line("d1", "Dup", "B", 2001, 100, 5000, "d"),
        "UPDATE missing|title|Nope",
        "UPDATE d1|isbn|123",
        "UPDATE d1|year|99",
        "UPDATE d1|rating|-5",
        "UPDATE d1|tags|Bad Tag",
        "DEL missing",
        "SEARCH mode|x",
        "TOP 200",
        book_line("d2", "Domain Two", "B", 2001, 200, 6000, "d"),
        "UPDATE d2|title|Domain Two Revised",
        "SEARCH title|revised",
        "TOP 5|d",
        "STATS d",
        "UNDO",
        "DEL d2",
        "SEARCH any|domain",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT",
    ]


def stress_scale():
    lines = []
    for index in range(600):
        year = 1950 + (index * 7) % 150
        pages = 50 + (index * 37) % 900
        rating = (index * 83) % 10001
        first = TAGS[index % len(TAGS)]
        second = TAGS[(index * 3) % len(TAGS)]
        lines.append(book_line("bk%04d" % index, "Title %d" % index,
                               "Author %d" % (index % 40), year, pages, rating,
                               first + ",common"))
        if index % 75 == 0:
            lines.append("STATS common")
    lines.extend([
        "SEARCH any|title 59",
        "SEARCH author|author 7",
        "TOP 25",
        "TOP 10|scifi",
        "STATS",
        "STATS common",
        "SEARCH tag|poetry",
        "QUIT",
    ])
    return lines


def stress_churn(seed=2026):
    rng = random.Random(seed)
    lines = []
    alive = []
    stack = []

    def add_book(tag_index):
        ident = "c%04d" % tag_index
        year = 1970 + (tag_index * 13) % 130
        pages = 60 + (tag_index * 29) % 700
        rating = (tag_index * 97) % 10001
        tag = TAGS[tag_index % len(TAGS)]
        lines.append(book_line(ident, "Churn %d" % tag_index, "Cycle %d" % (tag_index % 17),
                               year, pages, rating, tag + ",churn"))
        alive.append(ident)
        stack.append(("ADD", ident))

    for index in range(90):
        add_book(index)

    for step in range(260):
        choice = rng.randrange(100)
        if choice < 22 or not alive:
            add_book(90 + step)
        elif choice < 50:
            target = rng.choice(alive)
            value = 1000 + (step * 37) % 9001
            lines.append("UPDATE " + target + "|rating|" + str(value))
            stack.append(("UPDATE", target))
        elif choice < 72:
            target = rng.choice(alive)
            lines.append("DEL " + target)
            alive.remove(target)
            stack.append(("DEL", target))
        elif choice < 90:
            lines.append("UNDO")
            if stack:
                kind, ident = stack.pop()
                if kind == "ADD" and ident in alive:
                    alive.remove(ident)
                elif kind == "DEL":
                    alive.append(ident)
        else:
            target = rng.choice(alive)
            mode = "title" if step % 2 == 0 else "tag"
            if mode == "title":
                lines.append("SEARCH title|churn")
            else:
                lines.append("SEARCH tag|" + TAGS[step % len(TAGS)])
        if step % 9 == 0:
            lines.append("STATS churn")
        if step % 13 == 0:
            lines.append("TOP 7")
        if step % 21 == 0:
            lines.append("TOP 5|churn")
    lines.extend([
        "SEARCH any|cycle",
        "STATS",
        "TOP 20",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT",
    ])
    return lines


def build_cases():
    cases = []
    cases.append(("01_smoke_basic", "smoke", build_smoke_basic(),
                  "Add three books, search by keyword, rank and aggregate."))
    cases.append(("02_smoke_workflow", "smoke", build_smoke_workflow(),
                  "Full add/update/delete/search/top/stats/undo workflow."))
    cases.append(("03_func_add_del", "functional", build_add_delete(),
                  "Insert, duplicate rejection, delete, re-insert, undo delete."))
    cases.append(("04_func_update_fields", "functional", build_update_fields(),
                  "Update every mutable field and undo tag replacement."))
    cases.append(("05_func_search_modes", "functional", build_search_modes(),
                  "Title, author, tag and any-mode matching with case folding."))
    cases.append(("06_func_ranking_ties", "functional", build_ranking_ties(),
                  "Equal scores resolved by ascending lexicographic id."))
    cases.append(("07_func_topk_filter", "functional", build_topk_filter(),
                  "Top-K boundaries and tag-filtered ranking."))
    cases.append(("08_func_stats", "functional", build_stats(),
                  "Aggregate totals, integer average, median and top tag."))
    cases.append(("09_func_undo_chain", "functional", build_undo_chain(),
                  "Long undo chain replays inverse mutations then drains."))
    cases.append(("10_func_cross_state", "functional", build_cross_state(),
                  "Updates immediately change later search predicates."))
    cases.append(("11_edge_empty", "boundary", build_boundary_empty(),
                  "Whitespace-only stdin produces no output and exit 0."))
    cases.append(("12_edge_thresholds", "boundary", build_thresholds(),
                  "Exact lower/upper bounds for year, pages, rating and tags."))
    cases.append(("13_edge_zero_neg_extremes", "boundary", build_zero_neg_extremes(),
                  "Zero ratings, maximum values, signed and oversized ids."))
    cases.append(("14_edge_single_and_ties", "boundary", build_single_ties(),
                  "Single-book library plus three-way score ties."))
    cases.append(("15_cf_early_exits", "control_flow", build_early_exits(),
                  "QUIT stops the scan so trailing commands never execute."))
    cases.append(("16_cf_loop_branching", "control_flow", build_loop_branching(),
                  "Alternating filters, zero-hit scans, errors and stacked undo."))
    cases.append(("17_err_syntax_args", "error_handling", build_syntax_args(),
                  "Malformed command shapes report errors then recover."))
    cases.append(("18_err_domain_recovery", "error_handling", build_domain_errors(),
                  "Duplicate/missing/domain errors followed by valid recovery."))
    cases.append(("19_stress_scale", "stress", stress_scale(),
                  "600 deterministic inserts with periodic analytics."))
    cases.append(("20_stress_adversarial_churn", "stress", stress_churn(),
                  "Interleaved add/update/delete/undo/query churn."))
    cases.append(("21_func_tags", "functional", build_tags(),
                  "Tag lowercasing, dedupe, sorting and count limits."))
    cases.append(("22_boundary_queries", "boundary", build_queries_boundary(),
                  "Empty queries, unknown modes and empty tag selections."))
    return cases


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p347_bookworm_search",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, lines, description in cases:
        in_name = case_id + ".in"
        text = "\n".join(lines)
        if len(lines) > 0:
            text += "\n"
        (CASES_DIR / in_name).write_text(text, encoding="utf-8")
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 4000 if tag == "stress" else 2000,
            "description": description,
        })
    payload = json.dumps(manifest, indent=2, sort_keys=True)
    (BASE / "manifest.json").write_text(payload + "\n", encoding="utf-8")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
