"""Predicate filtering, deterministic sorting and leaderboards."""

from metrics import service_score


def filter_items(registry, min_stock, max_stock, sort_key, top):
    """Scan the inclusive stock range and return at most top products."""
    items = [item for item in registry.sorted_items()
             if min_stock <= item.stock <= max_stock]
    if sort_key == "stock":
        items.sort(key=lambda item: (-item.stock, item.sku))
    elif sort_key == "value":
        items.sort(key=lambda item: (-item.value(), item.sku))
    else:
        items.sort(key=lambda item: item.sku)
    return items[:top]


def leaderboard(registry, top):
    """Rank products by service level, then sold units and SKU."""
    ranked = [(service_score(item), item.sold, item.sku, item)
              for item in registry.sorted_items()]
    ranked.sort(key=lambda row: (-row[0], -row[1], row[2]))
    return ranked[:top]


def range_bounds(fields, parse_int, max_units):
    """Decode optional inclusive stock bounds for FILTER."""
    low = parse_int(fields["min_stock"], 0, max_units) \
        if "min_stock" in fields else 0
    high = parse_int(fields["max_stock"], 0, max_units) \
        if "max_stock" in fields else max_units
    if low > high:
        raise ValueError("RANGE")
    return low, high
