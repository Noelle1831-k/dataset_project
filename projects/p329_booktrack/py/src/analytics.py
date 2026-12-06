"""Aggregate reading statistics, integer metrics, and recommendations."""

import mutations
from parser import ParseError, require_count


def _median(values):
    ordered = sorted(values)
    count = len(ordered)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def recommendation(books):
    scores = {}
    for book in books:
        score = book.pages_read * 2 + book.priority + 10
        if book.status() == 2:
            score += 300
        elif book.status() == 1:
            score += 120
        scores[book.genre] = scores.get(book.genre, 0) + score
    best_genre = "NONE"
    best_score = 0
    for genre in sorted(scores.keys()):
        score = scores[genre]
        if score > best_score:
            best_genre = genre
            best_score = score
    return best_genre, best_score


def run_stats(store, history, tokens):
    if len(tokens) == 3 and tokens[1].upper() == "GOAL":
        mutations.set_goal(store, history, [tokens[1], tokens[2]])
    elif len(tokens) != 1:
        raise ParseError("ERR SYNTAX")
    books = list(store.books.values())
    counts = [0, 0, 0]
    pages_read = 0
    pages_total = 0
    for book in books:
        counts[book.status()] += 1
        pages_read += book.pages_read
        pages_total += book.total
    completion = (pages_read * 10000) // pages_total if pages_total else 0
    goal_bps = (pages_read * 10000) // store.goal if store.goal else 0
    count = len(books)
    avg_total = pages_total // count if count else 0
    avg_progress = pages_read // count if count else 0
    median = _median([book.total for book in books])
    genre, score = recommendation(books)
    return [
        "STATS books=%d unread=%d reading=%d read=%d pages_read=%d pages_total=%d completion_bps=%d goal=%d goal_bps=%d"
        % (
            count, counts[0], counts[1], counts[2], pages_read, pages_total,
            completion, store.goal, goal_bps,
        ),
        "METRIC avg_total=%d median_total=%d avg_progress=%d"
        % (avg_total, median, avg_progress),
        "RECOMMEND genre=%s score=%d" % (genre, score),
    ]
