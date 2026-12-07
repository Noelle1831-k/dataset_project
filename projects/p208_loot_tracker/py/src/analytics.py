"""Integer aggregate statistics and report formatting for STATS."""

from ranking import best_item


def totals(items):
    """Accumulate item totals so callers can reuse the scratch vector."""
    acc = []
    for item in items:
        acc.append(item.total())
    return acc


def mean_value(value_sum, count):
    if count <= 0:
        return 0
    return value_sum // count


def median_value(values):
    """Lower-median averaging on sorted totals; always exact integers."""
    if len(values) == 0:
        return 0
    ordered = []
    for value in values:
        ordered.append(value)
    ordered.sort()
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def bucket_categories(items):
    """Group by category name, then order by total desc / category asc."""
    buckets = {}
    for item in items:
        row = buckets.get(item.cat, None)
        if row is None:
            buckets[item.cat] = [1, item.total()]
        else:
            row[0] += 1
            row[1] += item.total()
    entries = []
    for cat in buckets:
        row = buckets[cat]
        entries.append((cat, row[0], row[1]))
    entries.sort(key=lambda entry: (-entry[2], entry[0]))
    return entries


def run_stats(store):
    """Render the full multi-line analytics reply."""
    items = store.all_items()
    count = len(items)
    qty_sum = store.total_qty()
    value_sum = store.total_value()
    expired = store.count_expired()
    active = count - expired
    out = ["STATS %d %d %d %d %d" % (count, qty_sum, value_sum, active, expired)]
    out.append("MEAN %d" % mean_value(value_sum, count))
    values = totals(items)
    out.append("MEDIAN %d" % median_value(values))
    top = best_item(items)
    if top is None:
        out.append("TOP 0 0")
    else:
        out.append("TOP %d %d" % (top.item_id, top.total()))
    entries = bucket_categories(items)
    out.append("CATS %d" % len(entries))
    for entry in entries:
        out.append("CAT %s %d %d" % (entry[0], entry[1], entry[2]))
    return out
