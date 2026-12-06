"""Aggregate statistics: totals, floor averages, lower medians and spans."""

import query


def stats_line(store, bid):
    if store.get_book(bid) is None:
        return ["ERR NO_BOOK"]
    notes = store.notes_of(bid)
    count = len(notes)
    total = 0
    for note in notes:
        total += note.words
    avg = 0
    if count > 0:
        avg = total // count
    words = [note.words for note in notes]
    words.sort()
    median = 0
    if count > 0:
        median = words[(count - 1) // 2]
    span = query.chapter_span(notes)
    tags = query.distinct_tags(notes)
    return ["STATS %d %d %d %d %d %d" % (count, total, avg, median, span, tags)]


def summary_row(store):
    books = store.book_count()
    notes = store.note_count()
    total = 0
    for nid in store.note_order:
        total += store.notes[nid].words
    avg = 0
    if notes > 0:
        avg = total // notes
    return (books, notes, total, avg)
