"""Read-only projections: filtered listings over the live plan."""


def filter_items(store, min_cost):
    """Return items whose fatigue cost satisfies cost >= min_cost, ascending id."""
    picked = []
    for item in store.items:
        if item.cost() >= min_cost:
            picked.append(item)
    return picked


def render_list(store, min_cost):
    picked = filter_items(store, min_cost)
    if not picked:
        return ["EMPTY"]
    lines = []
    for item in picked:
        lines.append(item.render())
    return lines


def scan_names(store, prefix):
    """Prefix scan used by queries that ask for a family of exercise names."""
    hits = []
    index = 0
    while index < len(store.items):
        item = store.items[index]
        if item.name.startswith(prefix):
            hits.append(item.item_id)
        index += 1
    return hits


def heaviest(store):
    """Single linear max scan with ascending id as the tie break."""
    best = None
    for item in store.items:
        if best is None:
            best = item
            continue
        if item.tonnage() > best.tonnage():
            best = item
        elif item.tonnage() == best.tonnage() and item.item_id < best.item_id:
            best = item
    return best
