"""Aggregate statistics, budget variance and spend forecasting."""

from query import spend_by_category


def median_amount(store):
    """Integer median of all expense amounts (0 when empty)."""
    amounts = []
    for eid in store.items:
        amounts.append(store.items[eid]["amount"])
    amounts.sort()
    size = len(amounts)
    if size == 0:
        return 0
    middle = size // 2
    if size % 2 == 1:
        return amounts[middle]
    return (amounts[middle - 1] + amounts[middle]) // 2


def distinct_dates(store):
    """Number of distinct calendar dates carrying expenses."""
    seen = set()
    for eid in store.items:
        seen.add(store.items[eid]["date"])
    return len(seen)


def budget_status(store, category, total):
    """Classify a category total against its budget ceiling."""
    if not store.has_budget(category):
        return "UNSET"
    limit = store.budget_of(category)
    if total > limit:
        return "OVER"
    if total == limit:
        return "EXACT"
    return "UNDER"


def top_category(store):
    """Highest-spend category, ties broken by lexicographic order."""
    totals = spend_by_category(store)
    best = None
    best_total = 0
    for cat in sorted(totals):
        total = totals[cat]
        if best is None or total > best_total:
            best = cat
            best_total = total
    if best is None:
        return "-", 0
    return best, best_total


def cmd_report(store):
    """Render the full financial report block."""
    totals = spend_by_category(store)
    grand = 0
    for cat in totals:
        grand += totals[cat]
    names = store.category_names()
    lines = ["REPORT " + str(len(names)) + " " + str(grand)]
    for cat in names:
        total = totals[cat] if cat in totals else 0
        limit = store.budget_of(cat)
        variance = limit - total
        status = budget_status(store, cat, total)
        lines.append("C " + cat + " " + str(total) + " " + str(limit) + " " +
                     str(variance) + " " + status)
    lines.append("MEAN " + str(store.count()) + " " + str(mean_amount(store, grand)))
    lines.append("MEDIAN " + str(median_amount(store)))
    best, best_total = top_category(store)
    lines.append("TOP " + best + " " + str(best_total))
    dates = distinct_dates(store)
    projected = 0
    if dates > 0:
        projected = grand * 30 // dates
    lines.append("FORECAST " + str(projected))
    return lines


def mean_amount(store, grand):
    """Integer floor of the mean expense amount."""
    size = store.count()
    if size == 0:
        return 0
    return grand // size
