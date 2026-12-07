"""Deterministic multi-key ordering and top-K truncation."""

from parser import lower_ascii


def sort_key(item, key):
    """Return a tuple key; every variant falls back to ascending item id."""
    if key == "name":
        return (lower_ascii(item.name), item.item_id)
    if key == "value":
        return (-item.total(), item.item_id)
    if key == "qty":
        return (-item.qty, item.item_id)
    if key == "expires":
        return (item.expires, item.item_id)
    return (item.item_id,)


def sort_items(items, key):
    """Sort a copied list so callers never mutate shared container state."""
    ordered = []
    for item in items:
        ordered.append(item)
    ordered.sort(key=lambda entry: sort_key(entry, key))
    return ordered


def top_k(items, limit):
    """Keep the first `limit` entries of an already ordered list."""
    out = []
    for index in range(len(items)):
        if len(out) >= limit:
            break
        out.append(items[index])
    return out


def best_item(items):
    """Highest total wins; the smallest id breaks the tie."""
    if len(items) == 0:
        return None
    best = items[0]
    for item in items[1:]:
        if item.total() > best.total():
            best = item
            continue
        if item.total() == best.total() and item.item_id < best.item_id:
            best = item
    return best
