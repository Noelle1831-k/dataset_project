"""Predicate matching and listing scans over the library."""

import parser


def match_text(haystack, needle):
    return needle in haystack.lower()


def matches(book, mode, query):
    if mode == "title":
        return match_text(book.title, query)
    if mode == "author":
        return match_text(book.author, query)
    if mode == "tag":
        return query in book.tags
    if mode == "any":
        if match_text(book.title, query):
            return True
        if match_text(book.author, query):
            return True
        return query in book.tags
    return False


def search(lib, mode, query):
    hits = []
    for book in lib.all_books():
        if matches(book, mode, query):
            hits.append(book)
    return hits


def filter_by_tag(lib, tag):
    hits = []
    for book in lib.all_books():
        if tag in book.tags:
            hits.append(book)
    return hits


def select_tag(lib, tag):
    if tag == "":
        return lib.all_books()
    if not parser.valid_tag(tag.lower()):
        return None
    return filter_by_tag(lib, tag.lower())
