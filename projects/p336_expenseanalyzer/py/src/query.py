def filter_entries(entries, category):
    """Return entries matching an optional category filter, id order kept."""
    if category is None:
        return list(entries)
    picked = []
    for item in entries:
        if item.category == category:
            picked.append(item)
    return picked


def list_lines(entries, category):
    """Render the LIST block: rows sorted by id, then a summary footer."""
    rows = filter_entries(entries, category)
    rows.sort(key=lambda item: item.eid)
    lines = []
    total = 0
    for item in rows:
        lines.append(item.as_line())
        total += item.amount
    lines.append("END %d %d" % (len(rows), total))
    return lines


def ids_ascending(entries):
    """Return entry ids in ascending order without mutating the input list."""
    out = []
    for item in entries:
        out.append(item.eid)
    out.sort()
    return out


def category_totals(entries, kind):
    """Aggregate amounts per category for one kind of entry."""
    totals = {}
    for item in entries:
        if kind is not None and item.kind != kind:
            continue
        if item.category not in totals:
            totals[item.category] = 0
        totals[item.category] += item.amount
    return totals


def find_by_category(entries, category):
    """Collect every entry belonging to one category."""
    return filter_entries(entries, category)
