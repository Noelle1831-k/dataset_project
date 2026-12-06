"""Multi-key sorting rules shared by prediction and class reports."""


def nearest(neighbors, limit):
    """Sort by distance then sample id, and retain the first limit rows."""
    ordered = sorted(neighbors, key=lambda row: (row[0], row[1]))
    if limit <= 0:
        return []
    if limit >= len(ordered):
        return ordered
    return ordered[:limit]


def rank_classes(metrics):
    """Precision dominates, then support, with class id as final tie-break."""
    return sorted(
        metrics,
        key=lambda item: (-item["precision"], -item["support"], item["label"]),
    )


def best_class(metrics):
    ranked = rank_classes(metrics)
    if len(ranked) == 0:
        return None
    return ranked[0]
