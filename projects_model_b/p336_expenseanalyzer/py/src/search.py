"""Predicate filtering, category aggregation, and deterministic ranking."""


def filter_records(records, category, low, high):
    """Select records in an inclusive amount range with stable multi-key order."""
    chosen = []
    for item in records:
        if category != "*" and item.category != category:
            continue
        if item.amount < low or item.amount > high:
            continue
        chosen.append(item)
    chosen.sort(key=lambda item: (item.amount, item.record_id))
    return chosen


def rank_categories(cells, limit):
    """Rank category totals by spend descending, then category name ascending."""
    rows = []
    for category, cell in cells.items():
        rows.append((category, cell[0], cell[1]))
    rows.sort(key=lambda row: (-row[1], row[0]))
    return rows[:limit]


def collect_amounts(records):
    """Return only the integer amounts, preserving no particular order."""
    values = []
    for item in records:
        values.append(item.amount)
    return values


def total_count(rows):
    """Count filtered result rows for compact renderers."""
    return sum(1 for _row in rows)
