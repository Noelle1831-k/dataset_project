"""Integer-only aggregates, median, category breakdown and goal alerts."""

from store import MAX_GOALS


def _median(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    mid = (len(ordered) - 1) // 2
    return ordered[mid]


def handle_stats(store):
    income = 0
    expense = 0
    income_count = 0
    expense_count = 0
    for entry in store.items:
        if entry.kind == "I":
            income += entry.cents
            income_count += 1
        else:
            expense += entry.cents
            expense_count += 1
    amounts = store.expense_amounts()
    mean = expense // expense_count if expense_count > 0 else 0
    totals = store.spending_by_category()

    top_cat = "-"
    top_spent = 0
    for cat in totals:
        spent = totals[cat]
        if spent > top_spent or (spent == top_spent and (top_cat == "-" or cat < top_cat)):
            top_cat = cat
            top_spent = spent

    over = 0
    for cat in store.goals:
        if totals.get(cat, 0) > store.goals[cat]:
            over += 1

    lines = [
        "STATS income " + str(income),
        "STATS expense " + str(expense),
        "STATS net " + str(income - expense),
        "STATS counts " + str(income_count) + " " + str(expense_count),
        "STATS mean " + str(mean),
        "STATS median " + str(_median(amounts)),
        "STATS goals " + str(len(store.goals)) + " " + str(over),
        "STATS top " + top_cat + " " + str(top_spent),
    ]

    ranked = sorted(totals.items(), key=lambda pair: (-pair[1], pair[0]))
    for cat, spent in ranked:
        if expense > 0:
            points = (spent * 10000) // expense
        else:
            points = 0
        lines.append("BREAK " + cat + " " + str(spent) + " " + str(points))

    for cat in sorted(store.goals):
        spent = totals.get(cat, 0)
        if spent > store.goals[cat]:
            lines.append("ALERT " + cat + " " + str(spent) + " " + str(store.goals[cat]))
    return lines
