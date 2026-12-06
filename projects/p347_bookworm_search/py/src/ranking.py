"""Deterministic scoring, multi-key ranking and top-K selection."""

import parser


def score(book):
    total = book.rating * 2
    if book.year >= 2000:
        total += (book.year - 2000) * 5
    if book.pages >= 300:
        total += 20
    else:
        total += book.pages // 15
    return total


def compare(left, right):
    left_score = score(left)
    right_score = score(right)
    if left_score != right_score:
        if left_score > right_score:
            return -1
        return 1
    if left.id < right.id:
        return -1
    if left.id > right.id:
        return 1
    return 0


def rank_books(books):
    ordered = list(books)
    ordered.sort(key=lambda item: (-score(item), item.id))
    return ordered


def top_books(books, limit):
    ordered = rank_books(books)
    if limit > len(ordered):
        limit = len(ordered)
    return ordered[:limit]


def rank_lines(books):
    lines = []
    ordered = rank_books(books)
    position = 1
    for book in ordered:
        lines.append("RANK " + str(position) + "|" + book.id + "|" + str(score(book)))
        position += 1
    return lines
