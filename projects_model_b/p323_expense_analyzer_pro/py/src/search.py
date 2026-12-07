"""Predicate filtering, range scans, multi-key sorting and top-K ranking."""
from domain import in_scope


def filter_records(registry, scope):
    """Return live records that satisfy the scope predicate."""
    return [rec for rec in registry.live_records() if in_scope(rec, scope)]


def sort_by_amount(records):
    """Ascending amount sort with id tie-break, for percentiles."""
    return sorted(records, key=lambda rec: (rec.cents, rec.rid))


def percentile(cents_sorted, pct):
    """Nearest-rank percentile over a pre-sorted integer list."""
    if not cents_sorted:
        return 0
    index = pct * (len(cents_sorted) - 1) // 100
    return cents_sorted[index]


def rank_categories(registry, k):
    """Rank categories by spend descending, name ascending, keep top k."""
    totals = registry.spend_by_category()
    total = 0
    for value in totals.values():
        total += value
    pairs = []
    for name in sorted(totals):
        pairs.append((name, totals[name]))
    pairs.sort(key=lambda pair: (-pair[1], pair[0]))
    rows = []
    for index, pair in enumerate(pairs[:k]):
        cents = pair[1]
        share = cents * 10000 // total if total > 0 else 0
        rows.append({"rank": index + 1, "name": pair[0], "cents": cents, "share": share})
    return rows, total, len(pairs)


def scan_days(records):
    """Maximum day value present in a filtered set, or zero."""
    best = 0
    for rec in records:
        if rec.day > best:
            best = rec.day
    return best
