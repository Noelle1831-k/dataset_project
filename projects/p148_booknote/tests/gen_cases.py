"""Deterministic generator for the BookNote semantic-preservation suite."""

import json
import os
import random

TASK_ID = "p148_booknote"
BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
MANIFEST = os.path.join(BASE, "manifest.json")

KINDS = ["text", "highlight", "audio", "image"]
TAGS = ["quote", "summary", "idea", "todo", "review"]
CATS = ["fiction", "science", "history", "poetry", "reference"]


def build_scale(rng):
    lines = []
    for b in range(1, 41):
        tag = CATS[(b - 1) % len(CATS)]
        lines.append("BOOK b%02d Title%02d Author%02d %d %s" % (b, b, b, 60 + b * 7, tag))
    alive = []
    nid = 0
    for i in range(380):
        nid += 1
        bid = rng.randint(1, 40)
        chap = rng.randint(1, 40)
        kind = KINDS[rng.randint(0, 3)]
        words = rng.randint(0, 4000)
        tag = TAGS[rng.randint(0, 4)]
        lines.append("NOTE n%03d b%02d %d %s %d %s" % (nid, bid, chap, kind, words, tag))
        alive.append("n%03d" % nid)
        if i % 7 == 0:
            lines.append("REVISE n%03d %d %s" % (nid, rng.randint(0, 9000), TAGS[rng.randint(0, 4)]))
        if i % 11 == 0 and len(alive) > 6:
            victim = alive.pop(rng.randint(0, len(alive) - 1))
            lines.append("DEL " + victim)
        if i % 13 == 0:
            lines.append("RANK b%02d %d" % (bid, rng.randint(1, 6)))
        if i % 17 == 0:
            lines.append("STATS b%02d" % bid)
        if i % 19 == 0:
            lines.append("UNDO %d" % rng.randint(1, 3))
    lines.append("LIST b07")
    lines.append("SEARCH b12 idea")
    lines.append("TOPS 6")
    lines.append("STATS b40")
    lines.append("QUIT")
    return lines


def build_churn(rng):
    lines = []
    for b in range(1, 21):
        lines.append("BOOK c%02d Book%02d Writer%02d %d %s" % (b, b, b, 100 + b, CATS[b % 5]))
    alive = []
    nid = 0
    for step in range(260):
        pick = rng.randint(0, 8)
        if pick <= 2:
            nid += 1
            bid = rng.randint(1, 20)
            chap = rng.randint(1, 25)
            kind = KINDS[rng.randint(0, 3)]
            words = rng.randint(0, 2500)
            tag = TAGS[rng.randint(0, 4)]
            lines.append("NOTE n%03d c%02d %d %s %d %s" % (nid, bid, chap, kind, words, tag))
            alive.append("n%03d" % nid)
        elif pick == 3:
            if alive:
                victim = alive[rng.randint(0, len(alive) - 1)]
                lines.append("REVISE %s %d %s" % (victim, rng.randint(0, 6000), TAGS[rng.randint(0, 4)]))
            else:
                lines.append("NOTE n%03d c01 1 text 10 quote" % (nid + 1))
                nid += 1
                alive.append("n%03d" % nid)
        elif pick == 4:
            if alive:
                victim = alive.pop(rng.randint(0, len(alive) - 1))
                lines.append("DEL " + victim)
            else:
                lines.append("DEL missing")
        elif pick == 5:
            lines.append("UNDO %d" % rng.randint(1, 6))
        elif pick == 6:
            lines.append("LIST c%02d" % rng.randint(1, 20))
        elif pick == 7:
            lines.append("SEARCH c%02d %s" % (rng.randint(1, 20), rng.choice(["qu", "su", "idea", "zz"])))
        else:
            lines.append(rng.choice(["RANK %s %d" % ("c%02d" % rng.randint(1, 20), rng.randint(1, 4)),
                                     "STATS c%02d" % rng.randint(1, 20),
                                     "TOPS %d" % rng.randint(1, 8)]))
    lines.append("TOPS 5")
    lines.append("QUIT")
    return lines


def case_text(lines):
    return "\n".join(lines) + "\n"


def core_cases():
    cases = []
    cases.append(("01_smoke_basic", "smoke", "Create one book, add notes and inspect listing and stats.", case_text([
        "BOOK b1 Dune Herbert 412 scifi",
        "NOTE n1 b1 1 text 120 summary",
        "NOTE n2 b1 2 highlight 80 key",
        "LIST b1",
        "STATS b1",
        "QUIT",
    ])))
    cases.append(("02_smoke_workflow", "smoke", "Full happy path including revise, rank, search and undo.", case_text([
        "BOOK b2 Cosmos Sagan 365 science",
        "NOTE n1 b2 1 text 300 intro",
        "NOTE n2 b2 4 highlight 150 quote",
        "NOTE n3 b2 2 audio 900 lecture",
        "REVISE n1 450 summary",
        "RANK b2 2",
        "SEARCH b2 sum",
        "TOPS 3",
        "UNDO 1",
        "LIST b2",
        "STATS b2",
        "QUIT",
    ])))
    cases.append(("03_func_book_note", "functional", "Multiple books and kind-dependent scores across listings.", case_text([
        "BOOK b1 Alpha Author1 100 ref",
        "BOOK b2 Beta Author2 200 ref",
        "NOTE n1 b1 2 text 40 intro",
        "NOTE n2 b1 1 highlight 15 first",
        "NOTE n3 b1 3 audio 90 talk",
        "NOTE n4 b2 1 image 5 plate",
        "LIST b1",
        "LIST b2",
        "RANK b1 5",
        "STATS b1",
        "QUIT",
    ])))
    cases.append(("04_func_revise_score", "functional", "REVISE changes words and tag, recomputing rank and search.", case_text([
        "BOOK b1 Dune Herbert 412 scifi",
        "NOTE n1 b1 1 text 100 alpha",
        "NOTE n2 b1 2 highlight 60 beta",
        "REVISE n1 500 beta",
        "REVISE n2 0 gamma",
        "RANK b1 3",
        "SEARCH b1 beta",
        "STATS b1",
        "QUIT",
    ])))
    cases.append(("05_func_delete_undo", "functional", "DEL then UNDO restores the note and its stats contribution.", case_text([
        "BOOK b1 Emma Austen 300 classic",
        "NOTE n1 b1 1 text 10 alpha",
        "NOTE n2 b1 5 highlight 200 beta",
        "NOTE n3 b1 3 image 7 gamma",
        "DEL n2",
        "LIST b1",
        "STATS b1",
        "UNDO 1",
        "LIST b1",
        "STATS b1",
        "QUIT",
    ])))
    cases.append(("06_func_undo_book_purge", "functional", "Undoing a book insert purges its notes and history records.", case_text([
        "BOOK b1 Gone Author 50 misc",
        "NOTE n1 b1 1 text 11 one",
        "NOTE n2 b1 2 highlight 22 two",
        "UNDO 3",
        "LIST b1",
        "TOPS 5",
        "UNDO 2",
        "QUIT",
    ])))
    cases.append(("07_func_search_prefix", "functional", "Tag prefix matching with longer and absent prefixes.", case_text([
        "BOOK b1 Notes Author 120 ref",
        "NOTE n1 b1 1 text 10 book_a",
        "NOTE n2 b1 2 highlight 20 book_b",
        "NOTE n3 b1 3 audio 300 bookmark",
        "NOTE n4 b1 4 image 4 bookish",
        "NOTE n5 b1 5 text 6 notebook",
        "SEARCH b1 book",
        "SEARCH b1 book_",
        "SEARCH b1 bo",
        "SEARCH b1 bookmark",
        "SEARCH b1 z",
        "QUIT",
    ])))
    cases.append(("08_func_rank_ties", "functional", "Deterministic tie-breaking by nid and top-k truncation.", case_text([
        "BOOK b1 Ties Author 90 ref",
        "NOTE z9 b1 1 text 100 same",
        "NOTE a1 b1 2 text 90 same",
        "NOTE m5 b1 3 text 100 other",
        "NOTE b2 b1 2 image 50 third",
        "RANK b1 2",
        "RANK b1 1000",
        "SEARCH b1 same",
        "QUIT",
    ])))
    cases.append(("09_func_stats_median", "functional", "Even and odd note counts drive median and floor average.", case_text([
        "BOOK b1 Stats Author 200 ref",
        "NOTE n1 b1 1 text 10 a",
        "NOTE n2 b1 2 text 20 b",
        "NOTE n3 b1 3 text 30 c",
        "NOTE n4 b1 4 audio 100 d",
        "STATS b1",
        "DEL n2",
        "STATS b1",
        "DEL n1",
        "STATS b1",
        "QUIT",
    ])))
    cases.append(("10_func_tops_books", "functional", "Book totals with ties ordered by bid ascending.", case_text([
        "BOOK b4 Four Author 10 ref",
        "BOOK b2 Two Author 20 ref",
        "BOOK b3 Three Author 30 ref",
        "BOOK b1 One Author 40 ref",
        "NOTE n1 b4 1 text 100 x",
        "NOTE n2 b2 1 text 50 y",
        "NOTE n3 b3 1 audio 100 z",
        "NOTE n4 b1 1 text 50 w",
        "TOPS 2",
        "TOPS 10",
        "UNDO 2",
        "TOPS 4",
        "QUIT",
    ])))
    cases.append(("21_func_mixed_pipeline", "functional", "Every command interleaved in one stateful pipeline.", case_text([
        "BOOK b1 Mix Author 77 ref",
        "NOTE n1 b1 3 text 12 alpha",
        "NOTE n2 b1 1 highlight 40 beta",
        "NOTE n3 b1 2 audio 5 gamma",
        "REVISE n3 90 alpha",
        "RANK b1 2",
        "DEL n2",
        "SEARCH b1 al",
        "UNDO 2",
        "SEARCH b1 be",
        "STATS b1",
        "TOPS 1",
        "LIST b1",
        "QUIT",
    ])))
    return cases


def edge_cases():
    cases = []
    cases.append(("11_edge_empty", "boundary", "Whitespace-only stdin produces no output and exits cleanly.", "\n   \n\t\n"))
    cases.append(("12_edge_thresholds", "boundary", "Exact numeric boundaries and one-past values for every limit.", case_text([
        "BOOK b1 T A 1 x",
        "BOOK b2 T A 20000 x",
        "BOOK b3 T A 20001 x",
        "NOTE n1 b1 1 text 0 t0",
        "NOTE n2 b1 999 audio 100000 t1",
        "NOTE n3 b1 1000 text 1 t2",
        "NOTE n4 b1 1 text 100001 t3",
        "RANK b1 1000",
        "RANK b1 1001",
        "UNDO 1000",
        "UNDO 1001",
        "TOPS 1",
        "TOPS 1001",
        "QUIT",
    ])))
    cases.append(("13_edge_zero_neg_extremes", "boundary", "Zero, signed, padded and oversized numeric tokens.", case_text([
        "BOOK b1 T A 000 x",
        "BOOK b2 T A 007 x",
        "BOOK b3 T A -1 x",
        "BOOK b4 T A +5 x",
        "NOTE n1 b1 1 text 000 t",
        "NOTE n2 b1 1 text -1 t",
        "NOTE n3 b1 1 text 0000000000 t",
        "NOTE n4 b1 1 text 999999999 t",
        "DEL n1",
        "UNDO 1",
        "STATS b1",
        "QUIT",
    ])))
    cases.append(("14_edge_single_and_ties", "boundary", "Single entity store plus all-equal notes.", case_text([
        "BOOK b1 Only Author 1 x",
        "NOTE n1 b1 1 text 0 solo",
        "LIST b1",
        "RANK b1 1",
        "STATS b1",
        "SEARCH b1 solo",
        "TOPS 3",
        "NOTE n2 b1 1 highlight 0 solo",
        "NOTE n3 b1 1 audio 0 solo",
        "RANK b1 3",
        "SEARCH b1 so",
        "STATS b1",
        "QUIT",
    ])))
    cases.append(("22_edge_bulk_boundary", "boundary", "Bulk equal-total books and empty-book stats boundaries.", case_text([
        "BOOK b1 T A 10 x",
        "BOOK b2 T A 10 x",
        "BOOK b3 T A 10 x",
        "BOOK b4 T A 10 x",
        "BOOK b5 T A 10 x",
        "BOOK b6 T A 10 x",
        "NOTE n1 b1 1 text 10 a",
        "NOTE n2 b2 1 text 10 a",
        "NOTE n3 b3 1 text 10 a",
        "NOTE n4 b4 1 text 10 a",
        "STATS b5",
        "LIST b5",
        "RANK b5 1",
        "TOPS 3",
        "TOPS 6",
        "UNDO 8",
        "TOPS 2",
        "QUIT",
    ])))
    return cases


def control_cases():
    cases = []
    cases.append(("15_cf_early_exits", "control_flow", "QUIT stops the stream; later lines must never be processed.", case_text([
        "book b1 T A 5 x",
        "NOTE n1 b1 1 text 5 t",
        "LIST b1",
        "QUIT",
        "BOOK b2 T A 5 x",
        "NOTE n2 b2 1 text 9 t",
        "BOGUS",
    ])))
    cases.append(("16_cf_loop_continue_break", "control_flow", "Blank lines skipped, invalid lines followed by recovery, early undo exit.", case_text([
        "",
        "BOOK b1 T A 5 x",
        "",
        "NOTE bad! b1 1 text 5 t",
        "NOTE n1 b1 1 text 5 t",
        "REVISE n1 7 t",
        "UNDO 50",
        "STATS b1",
        "   ",
        "NOTE n2 b1 2 audio 8 s",
        "LIST b1",
        "\t",
        "QUIT",
        "NOTE n3 b1 1 text 1 late",
    ])))
    cases.append(("17_err_syntax_args", "control_flow", "Syntax and argument errors with guards, then a valid trailing command.", case_text([
        "BOOK b1 Only",
        "BOOK b1 T A 5 x extra",
        "BOOK this_id_is_far_too_long T A 5 x",
        "BOOK b!d T A 5 x",
        "BOOK b2 T A five x",
        "NOTE n1 b2 1 prose 5 t",
        "NOTE n2 b2 1 text -5 t",
        "NOTE n3 b2 1 text 5",
        "SEARCH b2",
        "RANK b2",
        "BOOK b2 T A 5 x",
        "QUIT",
    ])))
    return cases


def error_cases():
    cases = []
    cases.append(("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.", case_text([
        "BOOK b1 T A 5 x",
        "NOTE n1 b9 1 text 5 t",
        "NOTE n1 b1 1 text 5 t",
        "REVISE n7 5 t",
        "DEL n7",
        "RANK b9 2",
        "STATS b9",
        "SEARCH b9 t",
        "NOTE n2 b1 2 audio 10 s",
        "STATS b1",
        "REVISE n2 20 s",
        "RANK b1 1",
        "UNDO 1",
        "STATS b1",
        "QUIT",
    ])))
    cases.append(("23_err_capacity_repeat", "error_handling", "Repeated duplicate ids and unknown commands interleaved with recovery.", case_text([
        "BOOK b1 T A 5 x",
        "BOOK b1 T A 6 x",
        "NOTE n1 b1 1 text 5 t",
        "NOTE n1 b1 2 text 6 t",
        "FROB b1",
        "list b1",
        "NOTE n2 b1 3 highlight 9 q",
        "DEL n1",
        "DEL n1",
        "UNDO 1",
        "STATS b1",
        "QUIT",
    ])))
    return cases


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    rng = random.Random(2026)
    cases = []
    cases.extend(core_cases())
    cases.extend(edge_cases())
    cases.extend(control_cases())
    cases.extend(error_cases())
    cases.append(("19_stress_scale", "stress", "500+ deterministic commands across books, notes and queries.",
                  case_text(build_scale(rng))))
    cases.append(("20_stress_adversarial_churn", "stress", "Interleaved create/revise/delete/undo churn with recovery.",
                  case_text(build_churn(rng))))
    entries = []
    for cid, tag, desc, text in cases:
        in_name = cid + ".in"
        out_name = cid + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(text)
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
