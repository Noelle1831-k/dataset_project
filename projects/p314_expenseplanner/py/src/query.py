"""Filtering and ordered listing of expenses."""


def collect(store, category, start, end):
    """Collect expenses in an inclusive day range, optionally by category."""
    result = []
    match_all = category == "ALL"
    for expense in store.all_expenses():
        if expense.day < start or expense.day > end:
            continue
        if not match_all and expense.category != category:
            continue
        result.append(expense)
    return result


def sort_for_query(expenses):
    return sorted(expenses, key=lambda item: (item.day, -item.amount, item.ident))


def format_expense(expense):
    return "EXP %d %s %d %d" % (expense.ident, expense.category,
                               expense.amount, expense.day)


def run_query(store, command):
    expenses = collect(store, command["category"], command["start"], command["end"])
    ordered = sort_for_query(expenses)
    lines = ["OK %d" % len(ordered)]
    for expense in ordered:
        lines.append(format_expense(expense))
    return lines
