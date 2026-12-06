"""Aggregate statistics and per-category revenue roll-ups."""

def median_of(values):
    """Exact integer median; even counts take the lower middle mean."""
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def category_totals(store):
    """Per-category revenue sums and source counts, name ascending."""
    sums = {}
    counts = {}
    for sid in store.ids():
        source = store.get(sid)
        if source is None:
            continue
        category = source["category"]
        sums[category] = sums.get(category, 0) + source["total"]
        counts[category] = counts.get(category, 0) + 1
    names = sorted(sums.keys())
    return [(name, sums[name], counts[name]) for name in names]


def best_category(store):
    rows = category_totals(store)
    best_name = ""
    best_sum = 0
    for name, total, _count in rows:
        if total > best_sum or (total == best_sum and (best_name == "" or name < best_name)):
            best_name = name
            best_sum = total
    return best_name, best_sum


def stats_lines(store):
    rows = []
    for sid in store.ids():
        source = store.get(sid)
        if source is not None:
            rows.append(source)
    if not rows:
        return ["NONE"]
    size = len(rows)
    total = 0
    target = 0
    over = 0
    under = 0
    met = 0
    values = []
    for source in rows:
        total += source["total"]
        target += source["target"]
        values.append(source["total"])
        if source["total"] > source["target"]:
            over += 1
        elif source["total"] < source["target"]:
            under += 1
        else:
            met += 1
    lines = [
        "COUNT %d" % size,
        "TOTAL %d" % total,
        "TARGET %d" % target,
        "GAP %d" % (total - target),
        "MEAN %d" % (total // size),
        "MEDIAN %d" % median_of(values),
        "OVER %d" % over,
        "UNDER %d" % under,
        "MET %d" % met,
    ]
    for name, cat_total, cat_count in category_totals(store):
        lines.append("CAT %s %d %d" % (name, cat_total, cat_count))
    best_name, best_sum = best_category(store)
    lines.append("BEST %s %d" % (best_name, best_sum))
    return lines
