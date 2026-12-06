def summarize(store):
    income = 0
    expense = 0
    count = 0
    expense_values = []
    for item in store.items.values():
        count += 1
        if item["type"] == "I":
            income += item["amount"]
        else:
            expense += item["amount"]
            expense_values.append(item["amount"])
    net = income - expense
    average = 0
    if len(expense_values) > 0:
        average = expense // len(expense_values)
    median = compute_median(expense_values)
    return {
        "income": income,
        "expense": expense,
        "net": net,
        "count": count,
        "avg_expense": average,
        "median_expense": median,
    }


def compute_median(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def format_summary(summary):
    return (
        f"STATS income={summary['income']} expense={summary['expense']} "
        f"net={summary['net']} count={summary['count']} "
        f"avg_expense={summary['avg_expense']} "
        f"median_expense={summary['median_expense']}"
    )


def category_extremes(store):
    table = {}
    for item in store.items.values():
        pair = table.get(item["category"], [0, 0])
        if item["type"] == "I":
            pair[0] += item["amount"]
        else:
            pair[1] += item["amount"]
        table[item["category"]] = pair
    highest = 0
    lowest = 0
    if len(table) > 0:
        nets = [pair[0] - pair[1] for pair in table.values()]
        highest = max(nets)
        lowest = min(nets)
    return highest, lowest
