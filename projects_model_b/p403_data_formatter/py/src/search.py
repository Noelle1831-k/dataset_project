"""Predicate filtering, multi-key sorting, and top-K ranking."""
from domain import Dataset


def filter_rows(rows, column, low, high):
    """Copy rows whose selected cell satisfies the inclusive range."""
    return [list(row) for row in rows if low <= row[column] <= high]


def dedupe_rows(rows):
    """Keep the first occurrence of each distinct row."""
    seen = set()
    kept = []
    for row in rows:
        key = tuple(row)
        if key not in seen:
            seen.add(key)
            kept.append(list(row))
    return kept


def sort_rows(rows, column):
    """Sort by selected cell, then by the complete row as a stable tie-break."""
    return sorted([list(row) for row in rows], key=lambda row: (row[column], tuple(row)))


def reverse_rows(rows):
    """Return a detached reversal of the row order."""
    return [list(row) for row in reversed(rows)]


def unique_count(rows):
    """Count distinct rows without changing order."""
    return len({tuple(row) for row in rows})


def table_value(dataset, metric):
    """Compute a deterministic aggregate for one table."""
    if metric == "rows":
        return len(dataset.rows)
    if metric == "unique":
        return unique_count(dataset.rows)
    total = 0
    for row in dataset.rows:
        total += sum(row)
    return total


def rank_tables(datasets, metric, top):
    """Rank by descending aggregate, breaking exact ties by ascending id."""
    scored = [(dataset.ident, table_value(dataset, metric)) for dataset in datasets]
    scored.sort(key=lambda pair: (-pair[1], pair[0]))
    return scored[:top]
