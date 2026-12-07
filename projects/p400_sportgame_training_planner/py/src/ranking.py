"""Deterministic multi-key ranking: tonnage desc, cost desc, identifier asc."""


def rank_key(item):
    """Sort key tuple; negated numbers express descending order in one pass."""
    return (-item.tonnage(), -item.cost(), item.item_id)


def ordered_items(store):
    ordered = []
    for item in store.items:
        ordered.append(item)
    ordered.sort(key=rank_key)
    return ordered


def render_top(store, limit):
    ordered = ordered_items(store)
    if limit > len(ordered):
        limit = len(ordered)
    lines = []
    pos = 1
    while pos <= limit:
        item = ordered[pos - 1]
        lines.append("RANK %d %d %s %d" % (pos, item.item_id, item.name, item.tonnage()))
        pos += 1
    if not lines:
        lines.append("EMPTY")
    return lines


def rank_of(store, item_id):
    """Position of a given item inside the ranking, or 0 when absent."""
    ordered = ordered_items(store)
    pos = 0
    while pos < len(ordered):
        if ordered[pos].item_id == item_id:
            return pos + 1
        pos += 1
    return 0


def top_tonnages(store, limit):
    ordered = ordered_items(store)
    values = []
    for item in ordered[:limit]:
        values.append(item.tonnage())
    return values
