"""Aggregate statistics and report rendering."""

import query


def category_report(store, category):
    items = query.category_expenses(store, category)
    if len(items) == 0:
        return {"count": 0, "total": 0, "mean": 0, "max": 0, "min": 0, "over": 0}
    total = 0
    high = items[0]["amount"]
    low = items[0]["amount"]
    for item in items:
        amount = item["amount"]
        total += amount
        if amount > high:
            high = amount
        if amount < low:
            low = amount
    mean = total // len(items)
    limit = store.budget_of(category)
    over = 0
    if limit is not None and total > limit:
        over = 1
    return {
        "count": len(items),
        "total": total,
        "mean": mean,
        "max": high,
        "min": low,
        "over": over,
    }


def format_report(category, report):
    return (
        "REPORT %s count=%d total=%d mean=%d max=%d min=%d over=%d"
        % (
            category,
            report["count"],
            report["total"],
            report["mean"],
            report["max"],
            report["min"],
            report["over"],
        )
    )


def overall_stats(store):
    items = list(store.expenses.values())
    count = len(items)
    if count == 0:
        return "STATS count=0 total=0 mean=0 median=0 cats=0 topcat=- topcat_total=0"
    total = 0
    totals = {}
    amounts = []
    for item in items:
        amount = item["amount"]
        total += amount
        amounts.append(amount)
        cat = item["cat"]
        if cat in totals:
            totals[cat] += amount
        else:
            totals[cat] = amount
    amounts.sort()
    median = amounts[(count - 1) // 2]
    mean = total // count
    best_cat = "-"
    best_total = -1
    for cat in sorted(totals.keys()):
        cat_total = totals[cat]
        if cat_total > best_total:
            best_total = cat_total
            best_cat = cat
    return (
        "STATS count=%d total=%d mean=%d median=%d cats=%d topcat=%s topcat_total=%d"
        % (count, total, mean, median, len(totals), best_cat, best_total)
    )
