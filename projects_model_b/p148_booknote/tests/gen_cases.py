#!/usr/bin/env python3
"""Deterministic BookNote conformance case generator (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES = ROOT / "tests" / "cases"
CASES.mkdir(parents=True, exist_ok=True)
rng = random.Random(7777)
generated = []


def add(cid, tag, lines, description):
    generated.append((cid, tag, lines, description))


def book(book_id, pages, tag="ref"):
    return f"REGISTER id={book_id} title=T{book_id} author=A{book_id} pages={pages} topic={tag}"


def note(note_id, book_id, chapter, text, kind="note", weight=3):
    return f"NOTE id={note_id} book={book_id} chapter={chapter} text={text} kind={kind} weight={weight}"


add("01_smoke_basic", "smoke", [
    book("B1", 300, "code"),
    note("N1", "B1", 2, "extract-method", "note", 4),
    note("N2", "B1", 8, "replace-switch", "highlight", 5),
    "REPORT book=B1",
    "SEARCH book=B1",
    "EXIT",
], "Register one book, add two notes, and render report/search.")

add("02_smoke_workflow", "smoke", [
    book("B1", 200), book("B2", 350),
    note("N1", "B1", 4, "alpha", "note", 2),
    note("N2", "B1", 9, "beta", "highlight", 4),
    note("N3", "B2", 12, "gamma", "note", 5),
    "UPDATE id=N1 weight=5",
    "UPDATE id=B2 pages=400",
    "SEARCH sort=chars order=desc limit=2",
    "REPORT mode=leaderboard limit=2",
    "REMOVE id=N3", "REMOVE id=B2",
    "ROLLBACK steps=2",
    "REPORT",
    "EXIT",
], "Cross-command workflow with update, remove, and two-step rollback.")

add("03_func_register_notes", "functional", [
    book("B1", 120), book("B2", 220, "history"), book("B3", 90, "science"),
    note("N1", "B1", 1, "one", "note", 1),
    note("N2", "B1", 60, "two-two", "highlight", 3),
    note("N3", "B2", 30, "three", "note", 5),
    note("N4", "B2", 219, "four", "highlight", 2),
    note("N5", "B3", 90, "five", "note", 4),
    "REPORT book=B2",
    "SEARCH sort=weight order=desc limit=3",
    "EXIT",
], "Book registration and note placement across several books.")

add("04_func_update", "functional", [
    book("B1", 300), book("B2", 150),
    note("N1", "B1", 5, "old", "note", 2),
    note("N2", "B2", 8, "stay", "highlight", 3),
    "UPDATE id=B1 title=Changed author=New pages=400",
    "UPDATE id=B1 topic=systems",
    "UPDATE id=N1 text=replacement chapter=12 weight=5 kind=highlight",
    "UPDATE id=N2 weight=1",
    "REPORT book=B1",
    "SEARCH book=B2",
    "EXIT",
], "Atomic book and note updates with recomputed metrics.")

add("05_func_remove_policy", "functional", [
    book("B1", 100), note("N1", "B1", 2, "first", "note", 2),
    note("N2", "B1", 4, "second", "highlight", 3),
    "REMOVE id=B1",
    "REMOVE id=N1", "REMOVE id=N2", "REMOVE id=B1",
    "REPORT",
    "EXIT",
], "Exercise HAS_NOTES policy and successful note/book removal.")

add("06_func_search_filters", "functional", [
    book("B1", 100), book("B2", 100),
    note("N1", "B1", 1, "Alpha-token", "note", 2),
    note("N2", "B1", 5, "beta-token", "highlight", 4),
    note("N3", "B1", 20, "alpha-again", "note", 5),
    note("N4", "B2", 5, "gamma", "highlight", 1),
    "SEARCH book=B1 chapter_min=2 chapter_max=20",
    "SEARCH kind=highlight chapter_min=5 chapter_max=5",
    "SEARCH q=ALPHA",
    "SEARCH book=B2 q=missing",
    "EXIT",
], "Conjunctive filters including case-insensitive substring search.")

add("07_func_search_sort", "functional", [
    book("B1", 80),
    note("N4", "B1", 3, "4444", "note", 2),
    note("N2", "B1", 3, "22", "note", 2),
    note("N1", "B1", 1, "1", "highlight", 5),
    note("N3", "B1", 7, "333", "note", 2),
    "SEARCH sort=chapter order=asc",
    "SEARCH sort=chapter order=desc",
    "SEARCH sort=chars order=asc limit=2",
    "SEARCH sort=weight order=desc limit=3",
    "EXIT",
], "Primary-field ordering with ascending id tie-breaks.")

add("08_func_report_global", "functional", [
    book("B1", 50, "a"), book("B2", 75, "b"), book("B3", 10, "c"),
    note("N1", "B1", 1, "abc", "note", 3),
    note("N2", "B2", 2, "defgh", "highlight", 4),
    note("N3", "B3", 3, "ij", "note", 2),
    "REPORT book=B1", "REPORT book=B2", "REPORT book=B3",
    "REPORT",
    "EXIT",
], "Per-book and global integer metric rollups.")

add("09_func_leaderboard", "functional", [
    book("B1", 100), book("B2", 200), book("B3", 300),
    note("N1", "B1", 1, "abcdefghij", "note", 3),
    note("N2", "B2", 2, "abcdefghijklmnopqrst", "note", 3),
    note("N3", "B3", 3, "short", "highlight", 5),
    "REPORT mode=leaderboard limit=3",
    "REPORT mode=leaderboard limit=10",
    "REPORT",
    "EXIT",
], "Leaderboard score ordering with a deterministic id tie-break.")

add("10_func_rollback_chain", "functional", [
    book("B1", 100), note("N1", "B1", 3, "chain", "note", 2),
    "UPDATE id=N1 text=chain-extended",
    "REMOVE id=N1", "REMOVE id=B1",
    "ROLLBACK steps=5",
    "REPORT",
    "LEADERBOARD",
    "REGISTER id=B2 title=Next author=Writer pages=20",
    "NOTE id=N2 book=B2 chapter=1 text=x",
    "ROLLBACK",
    "EXIT",
], "Reverse replay of add/update/remove history and invalid shortcut.")

add("11_edge_empty", "boundary", [
    "", "   ", "# comment", "SEARCH", "REPORT", "REPORT mode=leaderboard",
    "ROLLBACK", "EXIT",
], "Empty registry queries and empty journal boundary behavior.")

add("12_edge_thresholds", "boundary", [
    book("B1", 1), book("B2", 5000),
    note("N1", "B1", 1, "x", "note", 1),
    note("N2", "B2", 5000, "y" * 120, "highlight", 5),
    "SEARCH chapter_min=1 chapter_max=1 limit=1",
    "SEARCH chapter_min=5000 chapter_max=5000 limit=100",
    "SEARCH chapter_min=2 chapter_max=1",
    "SEARCH limit=101",
    "REPORT book=B1", "REPORT book=B2",
    "EXIT",
], "Exact page/chapter/weight/length and search-limit thresholds.")

add("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER id=B1 title=x author=y pages=0",
    "REGISTER id=B1 title=x author=y pages=-1",
    "REGISTER id=B1 title=x author=y pages=5001",
    "REGISTER id=B1 title=x author=y pages=10",
    "NOTE id=N1 book=B1 chapter=0 text=x",
    "NOTE id=N1 book=B1 chapter=-1 text=x",
    "NOTE id=N1 book=B1 chapter=10 text=x weight=0",
    "NOTE id=N1 book=B1 chapter=10 text=x weight=6",
    "UPDATE id=B1 pages=0",
    "SEARCH limit=0", "SEARCH limit=-1",
    "ROLLBACK steps=0",
    "REPORT book=B1",
    "EXIT",
], "Zero and negative numbers are rejected without corrupting state.")

add("14_edge_single_and_ties", "boundary", [
    book("B2", 100), book("B1", 100),
    note("N2", "B2", 4, "same", "note", 3),
    note("N1", "B1", 4, "same", "note", 3),
    note("N3", "B2", 4, "same2", "highlight", 3),
    "SEARCH sort=chapter order=desc",
    "REPORT mode=leaderboard limit=1",
    "REPORT",
    "ROLLBACK steps=4",
    "REPORT",
    "EXIT",
], "Single-field ties, equal book scores, and a full rollback.")

add("15_cf_early_exits", "control_flow", [
    "# commands after EXIT must be ignored",
    book("B1", 10), note("N1", "B1", 1, "before", "note", 1),
    "BOGUS x=1",
    "EXIT",
    "NOTE id=N2 book=B1 chapter=2 text=ignored",
    "REPORT",
    "QUIT",
], "Early EXIT terminates the loop and suppresses later commands.")

add("16_cf_loop_continue_break", "control_flow", [
    "", "  ", "# skip comments", "NOTE id=N1 book=B8 chapter=1 text=x",
    "REGISTER id=B8 title=Loop author=Flow pages=9",
    note("N1", "B8", 2, "continue", "note", 1),
    "BAD line=bad", "NOTE id=N2 book=B8 chapter=9 text=tail",
    "SEARCH q=CON",
    "SEARCH q=absent",
    "REPORT mode=leaderboard",
    "ROLLBACK steps=0",
    "ROLLBACK",
    "REPORT book=B8",
], "Blank/comment continue paths, recoverable errors, and EOF break.")

add("17_err_syntax_args", "error_handling", [
    "REGISTER title=x author=y pages=5",
    "REGISTER id=B1 title=x author=y pages=5 extra=1",
    "REGISTER id=B1 title=x id=B2 author=y pages=5",
    "REGISTER id=1 title=x author=y pages=5",
    "NOTE id=N1 text=x",
    "REGISTER id=B1 title=ok author=a pages=10",
    "REGISTER id=B1 title=dup author=a pages=10",
    "NOTE id=N1 book=B9 chapter=1 text=x",
    "NOTE id=N1 book=B1 chapter=11 text=x",
    "NOTE id=N1 book=B1 chapter=1 text=x kind=audio",
    "NOTE id=N1 book=B1 chapter=1 text=x weight=99",
    "UPDATE id=B1 title=x text=x",
    "UPDATE id=N1",
    "SEARCH sort=pages",
    "REPORT mode=wat",
    "NO_SUCH x=1",
    "NOTE id=N1 book=B1 chapter=1 text=valid",
    "REPORT book=B1",
    "EXIT",
], "Bad syntax, missing keys, duplicates, types, fields, and recovery.")

add("18_err_domain_recovery", "error_handling", [
    book("B1", 20), note("N1", "B1", 2, "keep", "note", 3),
    "REMOVE id=B1", "REMOVE id=N9", "UPDATE id=N9 text=x",
    "REPORT book=B9", "SEARCH book=B9",
    "ROLLBACK steps=9", "ROLLBACK steps=99",
    "ROLLBACK steps=2",
    "REMOVE id=B1", "ROLLBACK",
    "REGISTER id=B2 title=Recovered author=Author pages=30",
    "NOTE id=N2 book=B2 chapter=30 text=ok kind=highlight weight=5",
    "REPORT book=B2",
    "EXIT",
], "Missing ids, policy rejection, over-deep rollback, then clean recovery.")

stress_lines = []
books = []
for i in range(1, 21):
    pages = rng.randint(60, 400)
    books.append((f"B{i}", pages))
    stress_lines.append(book(f"B{i}", pages, f"topic{i}"))
notes = []
for i in range(1, 151):
    book_id, pages = books[rng.randrange(len(books))]
    chapter = rng.randint(1, pages)
    text = f"t{i}-" + "x" * rng.randint(1, 24)
    kind = "highlight" if rng.random() < 0.3 else "note"
    weight = rng.randint(1, 5)
    notes.append((f"N{i}", book_id, pages))
    stress_lines.append(note(f"N{i}", book_id, chapter, text, kind, weight))
for _ in range(200):
    note_id, book_id, pages = notes[rng.randrange(len(notes))]
    which = rng.randrange(2)
    if which == 0:
        text = "u" + "y" * rng.randint(1, 30)
        stress_lines.append(f"UPDATE id={note_id} text={text}")
    else:
        stress_lines.append(f"UPDATE id={note_id} chapter={rng.randint(1, pages)}")
for _ in range(100):
    book_id, _ = books[rng.randrange(len(books))]
    stress_lines.append(f"SEARCH book={book_id} sort=chars order=desc limit=5")
for _ in range(80):
    book_id, _ = books[rng.randrange(len(books))]
    stress_lines.append(f"REPORT book={book_id}")
for note_id, _, _ in notes[-30:]:
    stress_lines.append(f"REMOVE id={note_id}")
for _ in range(20):
    stress_lines.append(f"ROLLBACK steps={rng.randint(1, 2)}")
stress_lines.append("REPORT mode=leaderboard limit=10")
stress_lines.append("EXIT")
add("19_stress_scale", "stress", stress_lines,
    "Six hundred generated commands over twenty books and 150 notes.")

churn = []
for i in range(1, 11):
    pages = 80 + i * 5
    churn.append(book(f"B{i}", pages))
for i in range(1, 31):
    b = f"B{(i - 1) % 10 + 1}"
    churn.append(note(f"N{i}", b, (i % 10) + 1, f"base{i}", "note", (i % 5) + 1))
for c in range(30):
    b = f"B{(c % 10) + 1}"
    n = f"N{31 + c}"
    churn.extend([
        note(n, b, (c % 8) + 1, f"new{c}", "highlight", (c % 5) + 1),
        f"UPDATE id={n} weight={(c % 5) + 1}",
        f"SEARCH book={b} sort=weight order=desc limit=2",
        f"REPORT book={b}",
        f"REMOVE id={n}",
        "ROLLBACK steps=1",
        f"UPDATE id={n} text=changed{c}",
        f"REMOVE id={n}",
        "ROLLBACK steps=2",
        f"SEARCH q=base{c}",
        book(f"B{11 + c}", 40 + c),
        f"UPDATE id=B{11 + c} pages={60 + c}",
        "REPORT mode=leaderboard limit=3",
        "ROLLBACK steps=2",
        "REPORT",
    ])
for _ in range(10):
    churn.append("SEARCH kind=highlight sort=id order=asc limit=10")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", churn,
    "Five hundred interleaved add/update/remove/rollback/query commands.")

manifest = {"schema_version": "2.0", "task_id": "p148_booknote", "default_timeout_ms": 2000,
            "float_tol": None, "cases": []}
for cid, tag, lines, description in generated:
    path = CASES / f"{cid}.in"
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    manifest["cases"].append({
        "id": cid, "tag": tag, "in_file": f"cases/{cid}.in",
        "out_file": f"cases/{cid}.out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })
(ROOT / "tests" / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(manifest['cases'])} cases")
