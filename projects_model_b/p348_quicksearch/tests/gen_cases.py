#!/usr/bin/env python3
"""Generate deterministic QuickSearch protocol cases and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
GENRES = ["Science", "History", "Travel", "Geography", "Fiction", "Reference"]
AUTHORS = ["Smith", "Jones", "Nguyen", "Garcia", "Miller", "Brown"]


def register(book_id, title, author, year, genre, words, rating):
    return ("REGISTER id=%d title=%s author=%s year=%d genre=%s words=%d rating=%d"
            % (book_id, title, author, year, genre, words, rating))


def seed_books(low, high):
    lines = []
    for book_id in range(low, high + 1):
        lines.append(register(
            book_id, "Book_%03d_Atlas" % book_id, AUTHORS[book_id % len(AUTHORS)],
            1950 + book_id % 60, GENRES[book_id % len(GENRES)],
            1000 + book_id * 37, (book_id * 97) % 10001))
    return lines


def case_one():
    return "\n".join([
        register(1, "Atlas", "Smith", 1999, "Geography", 12000, 8700),
        "", "SEARCH query=atlas", "UPDATE id=1 rating=9000",
        "REMOVE id=1", "EXIT", ""])


def case_two():
    return "\n".join([
        register(1, "Atlas", "Smith", 1999, "Geography", 12000, 8700),
        register(2, "Ocean", "Jones", 2005, "Science", 8000, 9100),
        register(3, "Atlas_World", "Miller", 2010, "Travel", 6000, 7800),
        "FILTER genre=Geography", "FILTER sort=rating order=desc limit=2",
        "ROLLBACK steps=1", "FILTER sort=rating order=desc limit=3",
        "EXIT", ""])


def case_three():
    return "\n".join([
        "register id=10 TITLE=Deep_Sea AUTHOR=Ocean YEAR=2010 GENRE=Science "
        "WORDS=5000 RATING=8000",
        "REGISTER id=11 title=Deep_Sky author=Cloud year=2011 genre=Science "
        "words=4500 rating=8100",
        register(10, "Duplicate", "Nobody", 2000, "Fiction", 1, 1),
        "FILTER genre=science sort=id order=asc", "EXIT", ""])


def case_four():
    return "\n".join([
        register(1, "Atlas", "Smith", 1999, "Geography", 12000, 8700),
        register(2, "Atlas_World", "Jones", 2005, "Travel", 8000, 9100),
        register(3, "World", "Atlas", 2001, "History", 9000, 7600),
        register(4, "Compendium", "Garcia", 2015, "Atlas", 3000, 9400),
        register(5, "Other", "Brown", 2020, "Fiction", 2000, 9900),
        "SEARCH query=atlas limit=3", "SEARCH query=world limit=50",
        "SEARCH query=missing", "EXIT", ""])


def case_five():
    return "\n".join([
        register(7, "Old_Title", "Old_Author", 1970, "History", 5000, 5000),
        "UPDATE id=7 title=New_Title author=New_Author year=2001 "
        "genre=Reference words=7000 rating=8800",
        "FILTER id=7".replace("FILTER id=7", "FILTER min_rating=8000 sort=id order=asc"),
        "SEARCH query=new", "UPDATE id=7 rating=8900",
        "ROLLBACK steps=1", "SEARCH query=new", "EXIT", ""])


def case_six():
    return "\n".join([
        register(1, "Alpha", "Smith", 1980, "History", 3000, 8000),
        register(2, "Beta", "Jones", 1990, "History", 7000, 6000),
        register(3, "Gamma", "Garcia", 2000, "Science", 5000, 9000),
        register(4, "Delta", "Miller", 2010, "Science", 9000, 6000),
        "FILTER genre=History year_min=1980 year_max=1990",
        "FILTER year_min=1990 year_max=2000 min_words=3000",
        "FILTER min_rating=6000 max_words=7000 sort=year order=asc limit=3",
        "FILTER min_words=9000 sort=words order=desc limit=2", "EXIT", ""])


def case_seven():
    return "\n".join([
        register(5, "Zulu", "A", 2000, "Fiction", 500, 7000),
        register(2, "Alpha", "B", 2000, "Fiction", 700, 7000),
        register(9, "Mike", "C", 2000, "Fiction", 600, 7000),
        register(1, "Alpha", "D", 1990, "Fiction", 900, 7000),
        "FILTER genre=Fiction sort=rating order=desc limit=10",
        "FILTER genre=Fiction sort=title order=asc limit=10",
        "FILTER genre=Fiction sort=id order=desc limit=3",
        "SEARCH query=alpha limit=1", "SEARCH query=alpha limit=50",
        "EXIT", ""])


def case_eight():
    return "\n".join([
        register(1, "One", "Smith", 2000, "Science", 1000, 5000),
        "UPDATE id=1 rating=6000", "UPDATE id=1 year=2001",
        "REMOVE id=1", "FILTER sort=id order=asc",
        "ROLLBACK steps=2", "FILTER sort=id order=asc",
        "ROLLBACK steps=1", "FILTER sort=id order=asc",
        "ROLLBACK steps=2", "EXIT", ""])


def case_nine():
    return "\n".join([
        register(1, "Atlas", "Smith", 2000, "Geography", 1000, 8000),
        register(2, "Ocean", "Jones", 2001, "Science", 2000, 7000),
        register(3, "Forest", "Brown", 2002, "Reference", 3000, 6000),
        "REMOVE id=2", "REMOVE id=99", "SEARCH query=o",
        "REMOVE id=1", "SEARCH query=o",
        "ROLLBACK steps=2", "FILTER sort=id order=asc", "EXIT", ""])


def case_ten():
    return "\n".join([
        register(4, "Atlas", "Smith", 1999, "Geography", 12000, 8700),
        register(2, "Ocean", "Jones", 2005, "Science", 8000, 9100),
        "SEARCH query=atlas", "UPDATE id=4 words=13000 rating=9300",
        "FILTER genre=Geography sort=rating order=desc",
        "ROLLBACK steps=1", "FILTER genre=Geography",
        "REMOVE id=2", "SEARCH query=ocean", "ROLLBACK steps=1",
        "FILTER sort=id order=asc", "EXIT", ""])


def case_eleven():
    return "\n   \n\t\nQUIT\n"


def case_twelve():
    return "\n".join([
        register(1, "Zero", "A", 0, "Reference", 0, 0),
        register(2, "Exact", "B", 1999, "Science", 100, 5000),
        register(3, "Upper", "C", 2000, "History", 101, 10000),
        register(4, "Extreme", "D", 9999, "Fiction", 9999999, 5000),
        "FILTER min_rating=5000 sort=id order=asc",
        "FILTER min_rating=0 max_words=100 sort=id order=asc",
        "FILTER year_min=1999 year_max=2000 sort=year order=asc",
        "FILTER min_words=100 sort=words order=asc limit=50",
        "SEARCH query=exact limit=50", "EXIT", ""])


def case_thirteen():
    return "\n".join([
        "REGISTER id=0 title=Bad author=A year=0 genre=G words=0 rating=0",
        "REGISTER id=-1 title=Bad author=A year=0 genre=G words=0 rating=0",
        "REGISTER id=1000001 title=Bad author=A year=0 genre=G words=0 rating=0",
        "REGISTER id=9 title=Zero author=A year=-0 genre=G words=-0 rating=-0",
        "REGISTER id=8 title=NegWords author=A year=1 genre=G words=-1 rating=0",
        "REGISTER id=7 title=NegYear author=A year=-1 genre=G words=0 rating=0",
        "REGISTER id=6 title=High author=A year=10000 genre=G words=0 rating=10001",
        "REGISTER id=1000000 title=Limit author=A year=9999 genre=G words=10000000 rating=10000",
        "FILTER min_rating=10001", "FILTER limit=0", "SEARCH query=limit limit=51",
        "ROLLBACK steps=-1", "FILTER size=".replace("FILTER size=", "FILTER sort=id order=asc limit=1"),
        "EXIT", ""])


def case_fourteen():
    return "\n".join([
        register(10, "Solo", "Only", 2020, "Reference", 4000, 7500),
        "SEARCH query=solo", "FILTER sort=rating order=desc limit=1",
        register(11, "Tie_A", "One", 2020, "Reference", 4000, 7500),
        register(12, "Tie_B", "Two", 2020, "Reference", 4000, 7500),
        "FILTER sort=rating order=desc limit=10",
        "FILTER sort=year order=desc limit=2",
        "SEARCH query=tie limit=1", "EXIT", ""])


def case_fifteen():
    return "\n".join([
        register(1, "Before_Exit", "Smith", 2000, "Science", 1000, 8000),
        "", "SEARCH query=exit", "EXIT", register(2, "Ignored", "X", 2000, "Fiction", 1, 1),
        "THIS_MUST_NOT_RUN", ""])


def case_sixteen():
    return "\n".join([
        "", "REGISTER id=1 title=Alpha author=Smith year=2000 genre=Science words=100 rating=8000",
        "BROKEN", "   ", "SEARCH query=alpha", "REGISTER id=1 title=Dup author=X year=1 genre=G words=1 rating=1",
        "FILTER min_rating=7000 sort=id order=asc", "UPDATE id=99 rating=1",
        "REMOVE id=1", "", "SEARCH query=alpha", "EXIT", ""])


def case_seventeen():
    return "\n".join([
        "REGISTER id=1 title=Only",
        "REGISTER id=2 title=A author=B year=2 genre=G words=2 rating=2 extra=3",
        "UPDATE id=1 title=A title=B",
        "SEARCH query",
        "FILTER sort=rating extra=1",
        "REGISTER id=3 title=A=B author=B year=3 genre=G words=3 rating=3",
        "ROLLBACK steps=1=",
        "EXIT extra=1",
        "SEARCH query= =value",
        "EXIT", ""])


def case_eighteen():
    return "\n".join([
        register(5, "Valid", "Smith", 2000, "Science", 1000, 8000),
        register(5, "Dup", "Jones", 2001, "History", 1100, 7000),
        register(0, "Bad", "Jones", 2001, "History", 1100, 7000),
        register(1000001, "Bad", "Jones", 2001, "History", 1100, 7000),
        register(6, "BadYear", "Jones", 10000, "History", 1100, 7000),
        register(7, "BadWords", "Jones", 2001, "History", 10000001, 7000),
        register(8, "BadRating", "Jones", 2001, "History", 1100, 10001),
        "REGISTER id=9 title=abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwx "
        "author=A year=2000 genre=G words=1 rating=1",
        "UPDATE id=77 rating=7000", "UPDATE id=5", "UPDATE id=5 rating=-1",
        "REMOVE id=5 extra=1", "REMOVE id=5",
        "ROLLBACK steps=abc", "ROLLBACK steps=9", "register id=5 title=Recreated "
        "author=Smith year=2002 genre=Science words=1200 rating=8100",
        "SEARCH query=recreated", "EXIT", ""])


def case_nineteen():
    lines = seed_books(1, 180)
    queries = ["atlas", "science", "smith", "history", "book", "travel"]
    for step in range(420):
        bucket = step % 6
        if bucket == 0:
            lines.append("SEARCH query=%s limit=%d"
                         % (queries[step % len(queries)], 1 + step % 7))
        elif bucket == 1:
            lines.append("FILTER genre=%s year_min=%d sort=rating order=desc limit=10"
                         % (GENRES[step % len(GENRES)], 1950 + step % 30))
        elif bucket == 2:
            lines.append("UPDATE id=%d rating=%d"
                         % (1 + RNG.randrange(180), RNG.randrange(0, 10001)))
        elif bucket == 3:
            lines.append("SEARCH query=%s limit=5"
                         % queries[(step * 5) % len(queries)])
        elif bucket == 4:
            lines.append("FILTER min_rating=%d max_words=%d sort=year order=asc limit=8"
                         % (RNG.randrange(0, 9000), 2000 + RNG.randrange(0, 5000)))
        else:
            if step % 18 == 5:
                lines.append("ROLLBACK steps=%d" % (1 + step % 3))
            else:
                lines.append(register(1000 + step, "Stress_%04d" % step,
                                      AUTHORS[step % len(AUTHORS)], 1900 + step % 120,
                                      GENRES[step % len(GENRES)], 500 + step * 11,
                                      RNG.randrange(0, 10001)))
    lines.append("EXIT")
    return "\n".join(lines) + "\n"


def case_twenty():
    lines = seed_books(1, 40)
    next_id = 200
    for cycle in range(20):
        for offset in range(4):
            lines.append(register(next_id, "Cycle_%03d_%02d" % (cycle, offset),
                                  AUTHORS[offset % len(AUTHORS)], 1980 + cycle,
                                  GENRES[(cycle + offset) % len(GENRES)],
                                  1000 + cycle * 101 + offset, 4000 + cycle * 97))
            next_id += 1
        for offset in range(3):
            lines.append("UPDATE id=%d rating=%d"
                         % (1 + RNG.randrange(40), RNG.randrange(0, 10001)))
        for offset in range(2):
            lines.append("REMOVE id=%d" % (1 + RNG.randrange(40)))
        lines.append("ROLLBACK steps=%d" % (1 + cycle % 4))
        for offset in range(5):
            query = ["atlas", "cycle", "history", "smith", "science"][offset]
            lines.append("SEARCH query=%s limit=%d" % (query, 1 + offset))
        for offset in range(3):
            lines.append("FILTER genre=%s min_rating=%d sort=%s order=%s limit=5"
                         % (GENRES[offset % len(GENRES)], 3000 + cycle * 31,
                            ["rating", "year", "title"][offset], ["desc", "asc"][offset % 2]))
        lines.append("UPDATE id=999999 rating=1")
        lines.append("ROLLBACK steps=999")
    lines.append("EXIT")
    return "\n".join(lines) + "\n"


CASES = [
    ("01_smoke_basic", "smoke", "Minimal register/search/update/remove lifecycle.", case_one()),
    ("02_smoke_workflow", "smoke", "Multi-command workflow with filter and rollback.", case_two()),
    ("03_func_register_duplicate", "functional", "Case normalization and duplicate registration.", case_three()),
    ("04_func_search_relevance", "functional", "Weighted match ranking and result caps.", case_four()),
    ("05_func_update_fields", "functional", "Update every mutable field and undo one step.", case_five()),
    ("06_func_filter_ranges", "functional", "Inclusive range predicates and multiple sort modes.", case_six()),
    ("07_func_sort_ties", "functional", "Multi-key deterministic tie breaking.", case_seven()),
    ("08_func_rollback_chain", "functional", "Chained rollback snapshots across mutations.", case_eight()),
    ("09_func_remove_restore", "functional", "Removal, misses and snapshot restoration.", case_nine()),
    ("10_func_cross_state", "functional", "Cross-command state transitions.", case_ten()),
    ("11_edge_empty", "boundary", "Blank input lines are ignored.", case_eleven()),
    ("12_edge_thresholds", "boundary", "Exact inclusive boundary sweeps.", case_twelve()),
    ("13_edge_zero_extremes", "boundary", "Zero values, negatives and maximum ranges.", case_thirteen()),
    ("14_edge_single_ties", "boundary", "Single-book state and equal sort keys.", case_fourteen()),
    ("15_cf_early_exits", "control_flow", "EXIT short-circuits trailing commands.", case_fifteen()),
    ("16_cf_loop_continue", "control_flow", "Blank lines, errors and continued processing.", case_sixteen()),
    ("17_err_syntax_args", "error_handling", "Malformed keys, pairs and argument shapes.", case_seventeen()),
    ("18_err_domain_recovery", "error_handling", "Domain errors followed by successful recovery.", case_eighteen()),
    ("19_stress_scale", "stress", "Deterministic 600-command scale workload.", case_nineteen()),
    ("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback cycles.", case_twenty()),
]


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    entries = []
    for case_id, tag, description, body in CASES:
        input_path = CASES_DIR / (case_id + ".in")
        input_path.write_text(body, encoding="utf-8")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p348_quicksearch",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                        encoding="utf-8")


if __name__ == "__main__":
    main()
