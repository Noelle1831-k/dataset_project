"""Create, progress, edit, delete, and goal state transitions."""

from parser import parse_int, parse_word, parse_field, require_count, ParseError
from store import Book


def _word(token):
    return parse_word(token)


def add_book(store, history, tokens):
    require_count(tokens, 6)
    book_id = _word(tokens[1])
    title = _word(tokens[2])
    total = parse_int(tokens[3], 1, 1000000)
    genre = _word(tokens[4])
    priority = parse_int(tokens[5], 0, 100)
    if store.get(book_id) is not None:
        raise ParseError("ERR DUP")
    history.record(store.snapshot())
    store.add(Book(book_id, title, total, genre, priority))
    return ["OK ADD %s" % book_id]


def log_progress(store, history, tokens):
    require_count(tokens, 3)
    book = store.get(_word(tokens[1]))
    if book is None:
        raise ParseError("ERR NOT_FOUND")
    pages = parse_int(tokens[2], 1, 1000000)
    if book.status() == 2:
        raise ParseError("ERR STATE")
    history.record(store.snapshot())
    updated = book.pages_read + pages
    book.pages_read = book.total if updated >= book.total else updated
    return ["OK LOG %s %d %s" % (book.book_id, book.pages_read, book.status_name())]


def edit_book(store, history, tokens):
    require_count(tokens, 4)
    book = store.get(_word(tokens[1]))
    if book is None:
        raise ParseError("ERR NOT_FOUND")
    field = parse_field(tokens[2])
    if field == "TITLE":
        value = _word(tokens[3])
    elif field == "GENRE":
        value = _word(tokens[3])
    elif field == "TOTAL":
        value = parse_int(tokens[3], 1, 1000000)
    else:
        value = parse_int(tokens[3], 0, 100)
    history.record(store.snapshot())
    if field == "TITLE":
        book.title = value
    elif field == "GENRE":
        book.genre = value
    elif field == "PRIORITY":
        book.priority = value
    else:
        book.total = value
        if book.pages_read > value:
            book.pages_read = value
    return ["OK EDIT %s %s %s" % (book.book_id, field, value)]


def delete_book(store, history, tokens):
    require_count(tokens, 2)
    book_id = _word(tokens[1])
    if store.get(book_id) is None:
        raise ParseError("ERR NOT_FOUND")
    history.record(store.snapshot())
    store.remove(book_id)
    return ["OK DEL %s" % book_id]


def set_goal(store, history, tokens):
    require_count(tokens, 2)
    goal = parse_int(tokens[1], 0, 10000000)
    history.record(store.snapshot())
    store.goal = goal
    return goal
