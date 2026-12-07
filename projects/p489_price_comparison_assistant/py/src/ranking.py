"""Deterministic multi-key ordering and top-K selection."""

from query import format_offer, format_ranked

TOP_LIMIT = 100


def sort_key(offer):
    """Primary total asc, then rating desc, then id asc."""
    return (offer.total(), -offer.rating, offer.oid)


def sort_offers(rows):
    """Return a new list sorted by the canonical comparison key."""
    ordered = list(rows)
    ordered.sort(key=sort_key)
    return ordered


def compare(a, b):
    """Three-way comparator mirroring sort_key for callers that need it."""
    ta = a.total()
    tb = b.total()
    if ta < tb:
        return -1
    if ta > tb:
        return 1
    if a.rating > b.rating:
        return -1
    if a.rating < b.rating:
        return 1
    if a.oid < b.oid:
        return -1
    if a.oid > b.oid:
        return 1
    return 0


def top_k(rows, k):
    """Return the first k rows after canonical sorting, clamped safely."""
    ordered = sort_offers(rows)
    if k >= len(ordered):
        return ordered
    return ordered[:k]


def rank_lines(rows):
    """Render a ranked listing with 1-based positions."""
    lines = []
    pos = 1
    for offer in rows:
        lines.append(format_ranked(pos, offer))
        pos += 1
    return lines


def cheapest(rows):
    """Best (lowest total) row or None when the set is empty."""
    if len(rows) == 0:
        return None
    return sort_offers(rows)[0]


def listing_lines(rows):
    """Plain listing without positions, used by QUERY."""
    lines = []
    for offer in sort_offers(rows):
        lines.append(format_offer(offer))
    return lines
