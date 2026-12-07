"""Predicate scans and deterministic rankings."""
from domain import DiskEntry


def matches(entry, kind: str, minimum: int) -> bool:
    """Check one predicate with short-circuit guards."""
    if entry.kind != kind:
        return False
    if entry.size < minimum:
        return False
    return True


def filter_entries(entries, kind: str, minimum: int):
    """Select matching entries and order them by path."""
    selected = []
    for entry in entries:
        if matches(entry, kind, minimum):
            selected.append(entry)
    return sorted(selected, key=lambda entry: entry.path)


def top_entries(entries, limit: int):
    """Rank by descending size with a path-ascending tie-break."""
    ranked = sorted(entries, key=lambda entry: (-entry.size, entry.path))
    return ranked[:limit]


def largest_entry(entries) -> DiskEntry | None:
    ranked = top_entries(entries, 1)
    if not ranked:
        return None
    return ranked[0]
