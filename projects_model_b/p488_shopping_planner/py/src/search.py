"""Predicate filters, deterministic ordering, and budget routing."""


def filter_items(rows, cat, low, high):
    """Filter by optional category and inclusive priority band."""
    kept = []
    for item in rows:
        if cat is not None and item.cat != cat:
            continue
        if item.priority < low or item.priority > high:
            continue
        kept.append(item)
    kept.sort(key=lambda item: (-item.priority, item.id))
    return kept


def plan_candidates(rows, budget):
    """Greedily route the best value-per-cost candidates under budget."""
    ranked = sorted(
        rows,
        key=lambda item: (-item.efficiency(), -item.value(), item.id),
    )
    selected = []
    spend = 0
    value = 0
    for item in ranked:
        cost = item.spend()
        if spend + cost > budget:
            continue
        selected.append(item)
        spend += cost
        value += item.value()
    return selected, spend, value


def top_value_ids(rows, limit):
    """Return highest-value ids, breaking ties by ascending id."""
    ranked = sorted(rows, key=lambda item: (-item.value(), item.id))
    return [item.id for item in ranked[:limit]]
