"""Filtering and range scans over the book collection."""

import ranking


def search_matches(state, term):
    """Return (book, relevance) pairs for a case-insensitive substring query."""
    needle = term.lower()
    matches = []
    for book in state["books"]:
        relevance = ranking.book_relevance(book, needle)
        if relevance > 0:
            matches.append((book, relevance))
    return matches


def year_range(state, low, high):
    """Collect books whose publication year lies in the inclusive range."""
    selected = []
    for book in state["books"]:
        if book["year"] >= low and book["year"] <= high:
            selected.append(book)
    return selected


def all_books(state):
    """Return a shallow copy of the current collection."""
    return list(state["books"])
