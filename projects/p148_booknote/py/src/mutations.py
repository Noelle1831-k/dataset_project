"""Command handlers for create, revise and delete state transitions."""

import history
import parser
import store as store_module
from parser import ParseError
from store import Book, Note


def handle_book(store, args):
    if len(args) != 5:
        return ["ERR ARG_COUNT"]
    try:
        bid = parser.require_id(args[0])
        title = parser.require_token(args[1])
        author = parser.require_token(args[2])
        pages = parser.parse_uint(args[3], 1, parser.MAX_PAGES, "BAD_NUM")
        category = parser.require_token(args[4])
    except ParseError as exc:
        return ["ERR " + exc.code]
    if store.get_book(bid) is not None:
        return ["ERR DUP_ID"]
    if store.book_count() >= store_module.MAX_BOOKS:
        return ["ERR CAP_FULL"]
    book = Book(bid, title, author, pages, category)
    store.add_book(book)
    history.record_book(store, book)
    return ["OK BOOK %s %d" % (bid, pages)]


def handle_note(store, args):
    if len(args) != 6:
        return ["ERR ARG_COUNT"]
    try:
        nid = parser.require_id(args[0])
        bid = parser.require_id(args[1])
        chapter = parser.parse_uint(args[2], 1, parser.MAX_CHAPTER, "BAD_NUM")
    except ParseError as exc:
        return ["ERR " + exc.code]
    kind = args[3]
    if parser.kind_weight(kind) < 0:
        return ["ERR BAD_KIND"]
    try:
        words = parser.parse_uint(args[4], 0, parser.MAX_WORDS, "BAD_NUM")
        tag = parser.require_token(args[5])
    except ParseError as exc:
        return ["ERR " + exc.code]
    if store.get_book(bid) is None:
        return ["ERR NO_BOOK"]
    if store.get_note(nid) is not None:
        return ["ERR DUP_NOTE"]
    if store.note_count() >= store_module.MAX_NOTES:
        return ["ERR CAP_FULL"]
    note = Note(nid, bid, chapter, kind, words, tag)
    store.add_note(note)
    history.record_note(store, note)
    score = parser.note_score(chapter, kind, words)
    return ["OK NOTE %s %d" % (nid, score)]


def handle_revise(store, args):
    if len(args) != 3:
        return ["ERR ARG_COUNT"]
    try:
        nid = parser.require_id(args[0])
        words = parser.parse_uint(args[1], 0, parser.MAX_WORDS, "BAD_NUM")
        tag = parser.require_token(args[2])
    except ParseError as exc:
        return ["ERR " + exc.code]
    note = store.get_note(nid)
    if note is None:
        return ["ERR NO_NOTE"]
    old_words = note.words
    old_tag = note.tag
    note.words = words
    note.tag = tag
    history.record_revise(store, note, old_words, old_tag)
    score = parser.note_score(note.chapter, note.kind, words)
    return ["OK REVISE %s %d" % (nid, score)]


def handle_del(store, args):
    if len(args) != 1:
        return ["ERR ARG_COUNT"]
    try:
        nid = parser.require_id(args[0])
    except ParseError as exc:
        return ["ERR " + exc.code]
    note = store.get_note(nid)
    if note is None:
        return ["ERR NO_NOTE"]
    history.record_del(store, note)
    store.drop_note(nid)
    return ["OK DEL %s" % nid]


def handle_undo(store, args):
    if len(args) != 1:
        return ["ERR ARG_COUNT"]
    try:
        k = parser.parse_uint(args[0], 1, store_module.MAX_UNDO, "BAD_NUM")
    except ParseError as exc:
        return ["ERR " + exc.code]
    restored = history.undo(store, k)
    return ["OK UNDO %d %d" % (k, restored)]
