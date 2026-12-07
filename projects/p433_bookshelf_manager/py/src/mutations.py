"""Validated state transitions for shelves and books."""

import parser as P
import store as S


def create_shelf(store, history, tokens):
    if len(tokens) != 3:
        return "ARG"
    name = tokens[1]
    if not P.valid_name(name):
        return "ARG"
    capacity = P.parse_uint(tokens[2], 1, 500)
    if capacity is None:
        return "NUM"
    if name in store.shelves:
        return "DUP"
    if len(store.shelves) >= S.MAX_SHELVES:
        return "LIMIT"
    history.record(store)
    store.shelves[name] = S.Shelf(name, capacity)
    return "OK"


def add_book(store, history, tokens):
    if len(tokens) < 6:
        return "ARG"
    book_id = tokens[1]
    shelf_name = tokens[2]
    if not P.valid_name(book_id) or not P.valid_name(shelf_name):
        return "ARG"
    rating = P.parse_uint(tokens[3], 0, 100)
    if rating is None:
        return "RATING"
    pages = P.parse_uint(tokens[4], 1, 10000)
    if pages is None:
        return "PAGES"
    if store.find_book(book_id) is not None:
        return "DUP"
    if store.find_shelf(shelf_name) is None:
        return "SHELF"
    title = P.join_from(tokens, 5)
    if len(title) > 80:
        return "TITLE"
    if store.active_book_count() >= S.MAX_BOOKS:
        return "LIMIT"
    if store.shelf_count(shelf_name) >= store.find_shelf(shelf_name).capacity:
        return "CAPACITY"
    history.record(store)
    store.books[book_id] = S.Book(book_id, shelf_name, rating, pages, title)
    return "OK"


def update_book(store, history, tokens):
    if len(tokens) != 5:
        return "ARG"
    book_id = tokens[1]
    shelf_name = tokens[2]
    if not P.valid_name(book_id) or not P.valid_name(shelf_name):
        return "ARG"
    rating = P.parse_uint(tokens[3], 0, 100)
    if rating is None:
        return "RATING"
    pages = P.parse_uint(tokens[4], 1, 10000)
    if pages is None:
        return "PAGES"
    book = store.find_book(book_id)
    if book is None:
        return "ID"
    shelf = store.find_shelf(shelf_name)
    if shelf is None:
        return "SHELF"
    if book.shelf != shelf_name and store.shelf_count(shelf_name) >= shelf.capacity:
        return "CAPACITY"
    history.record(store)
    book.shelf = shelf_name
    book.rating = rating
    book.pages = pages
    return "OK"


def remove_book(store, history, tokens):
    if len(tokens) != 2:
        return "ARG"
    book_id = tokens[1]
    if not P.valid_name(book_id):
        return "ARG"
    if store.find_book(book_id) is None:
        return "ID"
    history.record(store)
    del store.books[book_id]
    return "OK"
