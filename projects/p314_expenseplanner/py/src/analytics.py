"""Aggregate reports and category budget analysis."""

from query import collect


def median_amount(expenses):
    if not expenses:
        return 0
    ordered = sorted(expenses, key=lambda item: (item.amount, item.ident))
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle].amount
    return (ordered[middle - 1].amount + ordered[middle].amount) // 2


def category_totals(expenses):
    totals = {}
    for expense in expenses:
        if expense.category not in totals:
            totals[expense.category] = [0, 0]
        totals[expense.category][0] += expense.amount
        totals[expense.category][1] += 1
    return totals


def run_report(store, command):
    expenses = collect(store, "ALL", command["start"], command["end"])
    count = len(expenses)
    total = sum(item.amount for item in expenses)
    average = total // count if count > 0 else 0
    median = median_amount(expenses)
    maximum = max((item.amount for item in expenses), default=0)
    totals = category_totals(expenses)
    lines = []
    categories = []
    over_budget = 0
    for category in totals:
        spent = totals[category][0]
        limit = store.get_budget(category)
        status = "OK"
        if limit >= 0 and spent > limit:
            status = "OVER"
            over_budget += 1
        categories.append((category, spent, totals[category][1], limit, status))
    categories.sort(key=lambda item: (-item[1], item[0]))
    header = "REPORT %d %d %d %d %d %d %d" % (
        count, total, average, median, maximum, over_budget, len(categories))
    lines.append(header)
    for category, spent, cat_count, limit, status in categories:
        lines.append("CAT %s %d %d %d %s" % (
            category, spent, cat_count, limit, status))
    return lines
