"""Filtering, scope scans, and stable presentation of search results."""

import ranking


def collect(store, scope, min_rating, max_pages):
    selected = []
    for book in store.books.values():
        if scope != "*" and book.shelf != scope:
            continue
        if book.rating < min_rating:
            continue
        if book.pages > max_pages:
            continue
        selected.append(book)
    return ranking.sort_books(selected)


def render(books):
    lines = ["RESULT " + str(len(books))]
    for book in books:
        lines.append(
            "BOOK %s %s %d %d %s"
            % (book.book_id, book.shelf, book.rating, book.pages, book.title)
        )
    return lines
