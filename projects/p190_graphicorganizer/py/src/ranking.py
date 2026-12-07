"""Deterministic multi-key ranking for graphic elements."""


def element_area(item):
    return item["w"] * item["h"]


def ranking_key(item):
    """Area descending, then top-left position, then stable id."""
    return (-element_area(item), item["y"], item["x"], item["id"])


def rank_elements(items, limit):
    """Sort all candidates and return at most limit ranked elements."""
    if limit <= 0:
        return []
    ordered = sorted(items, key=ranking_key)
    if limit > len(ordered):
        limit = len(ordered)
    return ordered[:limit]


def rank_summary(items, limit):
    """Materialize rank rows for output without source-order dependence."""
    result = []
    selected = rank_elements(items, limit)
    rank = 1
    for item in selected:
        result.append((rank, item["id"], element_area(item)))
        rank += 1
    return result
