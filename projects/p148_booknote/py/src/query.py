"""Filtering, range scans and ordered listing over the note index."""

import parser


def list_notes(store, bid):
    book = store.get_book(bid)
    if book is None:
        return ["ERR NO_BOOK"]
    notes = store.notes_of(bid)
    notes.sort(key=lambda note: (note.chapter, note.nid))
    out = []
    for note in notes:
        out.append("NOTE %s %d %s %d %s" % (note.nid, note.chapter, note.kind, note.words, note.tag))
    out.append("END %d" % len(notes))
    return out


def match_prefix(tag, prefix):
    if len(prefix) > len(tag):
        return False
    index = 0
    while index < len(prefix):
        if tag[index] != prefix[index]:
            return False
        index += 1
    return True


def search_notes(store, bid, prefix):
    book = store.get_book(bid)
    if book is None:
        return ["ERR NO_BOOK"]
    hits = []
    for note in store.notes_of(bid):
        if match_prefix(note.tag, prefix):
            hits.append(note)
    hits.sort(key=lambda note: (-parser.note_score(note.chapter, note.kind, note.words), note.nid))
    out = []
    for note in hits:
        score = parser.note_score(note.chapter, note.kind, note.words)
        out.append("MATCH %s %d" % (note.nid, score))
    out.append("END %d" % len(hits))
    return out


def distinct_tags(notes):
    seen = set()
    for note in notes:
        seen.add(note.tag)
    return len(seen)


def chapter_span(notes):
    top = 0
    for note in notes:
        if note.chapter > top:
            top = note.chapter
    return top
