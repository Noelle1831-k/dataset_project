"""Predicate filtering, canonical multi-key sorting, and leaderboards."""

from functools import cmp_to_key

import metrics
from domain import entry_pct


def _compare(left, right, sort_key, descending):
    if sort_key == "title":
        a, b = left.title, right.title
    elif sort_key == "progress":
        a, b = entry_pct(left), entry_pct(right)
        if a == b:
            a, b = left.pages, right.pages
    else:
        a, b = left.book, right.book
    if a != b:
        result = -1 if a < b else 1
        return -result if descending else result
    return -1 if left.book < right.book else (1 if left.book > right.book else 0)


def filter_entries(repository, user, state, minimum, sort_key, descending):
    """Return matching entries with a stable book-id tie break."""
    rows = []
    for entry in repository.entries_for(user):
        if state is not None and entry.status != state:
            continue
        if entry.pages < minimum:
            continue
        rows.append(entry)
    return sorted(rows, key=cmp_to_key(
        lambda left, right: _compare(left, right, sort_key, descending)))


def leaderboard(repository, top):
    """Rank profiles by score, completed books, then ascending user id."""
    rows = []
    for profile in repository.all_profiles():
        stats = metrics.user_stats(repository, profile.user)
        rows.append((profile, stats))
    rows.sort(key=lambda pair: (-pair[1].score, -pair[1].read, pair[0].user))
    return rows[:top]
