"""Deterministic multi-key ordering, top-K note ranks and book ranking."""

import parser


def note_key(note):
    return (-parser.note_score(note.chapter, note.kind, note.words), note.nid)


def rank_notes(store, bid, k):
    if store.get_book(bid) is None:
        return ["ERR NO_BOOK"]
    notes = store.notes_of(bid)
    notes.sort(key=note_key)
    out = []
    emitted = 0
    for note in notes:
        if emitted >= k:
            break
        emitted += 1
        score = parser.note_score(note.chapter, note.kind, note.words)
        out.append("RANK %d %s %d" % (emitted, note.nid, score))
    out.append("END %d" % emitted)
    return out


def book_totals(store):
    totals = {}
    for bid in store.book_order:
        totals[bid] = 0
    for nid in store.note_order:
        note = store.notes[nid]
        if note.bid in totals:
            totals[note.bid] += note.words
    return totals


def book_key(row):
    return (-row[1], row[0])


def top_books(store, k):
    totals = book_totals(store)
    rows = []
    for bid in store.book_order:
        rows.append((bid, totals[bid]))
    rows.sort(key=book_key)
    out = []
    emitted = 0
    for row in rows:
        if emitted >= k:
            break
        emitted += 1
        out.append("TOPS %d %s %d" % (emitted, row[0], row[1]))
    out.append("END %d" % emitted)
    return out
