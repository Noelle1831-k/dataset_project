"""Filtering and canonical listing over stored elements."""


def filter_layer(items, layer):
    """Return items in the requested layer, or all items when layer is -1."""
    if layer < 0:
        return list(items)
    selected = []
    index = 0
    while index < len(items):
        item = items[index]
        if item["layer"] == layer:
            selected.append(item)
        index += 1
    return selected


def list_items(store, layer):
    """Apply an optional layer filter to the canonical store ordering."""
    return filter_layer(store.ordered(), layer)


def count_layer(store, layer):
    """Count matching elements without constructing a second list."""
    total = 0
    for item in store.items.values():
        if item["layer"] == layer:
            total += 1
    return total


def contains_label(store, label):
    """Predicate helper used by summaries and recovery tests."""
    for item in store.items.values():
        if item["label"] == label:
            return True
    return False
