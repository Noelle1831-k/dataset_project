def total_of(entries, kind):
    """Exact integer sum over one entry kind."""
    total = 0
    for item in entries:
        if item.kind == kind:
            total += item.amount
    return total


def expense_amounts(entries):
    """Ascending list of expense amounts used by mean and median."""
    values = []
    for item in entries:
        if item.kind == "exp":
            values.append(item.amount)
    values.sort()
    return values


def mean_expense(values):
    """Floor integer mean of a non-negative amount list."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_expense(values):
    """Lower-middle integer median; empty list yields zero."""
    n = len(values)
    if n == 0:
        return 0
    if n % 2 == 1:
        return values[n // 2]
    return values[n // 2 - 1]


def budget_status(expense, limit):
    """Classify the budget limit against total expense."""
    if limit == 0:
        return "unset"
    if expense > limit:
        return "over"
    return "ok"


def stats_lines(entries, limit, best_category):
    """Build the full multi-line STATS report."""
    income = total_of(entries, "inc")
    expense = total_of(entries, "exp")
    values = expense_amounts(entries)
    lines = []
    lines.append("S income %d" % income)
    lines.append("S expense %d" % expense)
    lines.append("S net %d" % (income - expense))
    lines.append("S count %d" % len(entries))
    lines.append("S avg %d" % mean_expense(values))
    lines.append("S median %d" % median_expense(values))
    lines.append("S limit %d" % limit)
    lines.append("S status %s" % budget_status(expense, limit))
    lines.append("S topcat %s %d" % (best_category[0], best_category[1]))
    return lines


def balance_line(entries, limit):
    """Render the one-line BALANCE summary."""
    income = total_of(entries, "inc")
    expense = total_of(entries, "exp")
    net = income - expense
    remaining = 0
    if limit != 0:
        remaining = limit - expense
    return "BAL %d %d %d %s" % (net, limit, remaining, budget_status(expense, limit))
