"""Predicate filtering, multi-key ordering and top-K selection."""

from domain import classify


def scan_records(registry, puzzle):
    """Build scored records for every registered piece."""
    records = []
    for piece in registry.ordered():
        points, label = classify(piece, puzzle)
        records.append({"piece": piece, "points": points, "label": label})
    return records


def filter_records(records, shape=None, status=None):
    """Keep records satisfying both optional predicates."""
    selected = []
    wanted = status.upper() if status is not None else None
    for record in records:
        piece = record["piece"]
        if shape is not None and piece.shape != shape:
            continue
        if wanted is not None and record["label"] != wanted:
            continue
        selected.append(record)
    return selected


def sort_records(records, mode="id"):
    """Apply a stable deterministic multi-key ordering."""
    if mode == "fit":
        return sorted(records, key=lambda rec: (-rec["points"], rec["piece"].id))
    if mode == "x":
        return sorted(records, key=lambda rec: (rec["piece"].x, rec["piece"].y, rec["piece"].id))
    if mode == "y":
        return sorted(records, key=lambda rec: (rec["piece"].y, rec["piece"].x, rec["piece"].id))
    return sorted(records, key=lambda rec: rec["piece"].id)


def top_k(records, limit=None):
    """Return the first K records after ordering."""
    if limit is None:
        return list(records)
    return list(records[:limit])
