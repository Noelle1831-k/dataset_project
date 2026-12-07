"""Aggregate vault statistics rendered as one deterministic protocol row."""

import store


def mean_prio(total, count):
    """Floor division is safe because every priority is non-negative."""
    if count == 0:
        return "-"
    return str(total // count)


def median_prio(values):
    """Lower median: sort ascending and take index (n-1)/2."""
    if len(values) == 0:
        return "-"
    ordered = sorted(values)
    return str(ordered[(len(ordered) - 1) // 2])


def top_book(vault):
    """Notebook with the most active notes; identifier ascending breaks ties."""
    best = "-"
    best_count = 0
    for bid in sorted(vault.books.keys()):
        count = vault.book_active_count(bid)
        if count > best_count:
            best = bid
            best_count = count
    return best, best_count


def op_stats(vault, tokens):
    """STATS takes no arguments and reports one packed summary line."""
    if len(tokens) != 1:
        return ["ERR ARG"]
    active = vault.active_notes()
    total_prio = 0
    total_bytes = 0
    longest = 0
    prios = []
    for note in active:
        total_prio += note.prio
        prios.append(note.prio)
        size = note.size()
        total_bytes += size
        if size > longest:
            longest = size
    deleted = len(vault.notes) - len(active)
    book, count = top_book(vault)
    row = "STATS %d %d %d %d %s %s %d %d %s %d" % (
        len(vault.books),
        len(active),
        deleted,
        total_prio,
        mean_prio(total_prio, len(active)),
        median_prio(prios),
        longest,
        total_bytes,
        book,
        count,
    )
    return [row]
