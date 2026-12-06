"""Filtered listing and stable ordering of expense records."""

from parser import valid_category
from store import State

def sorted_expenses(state, category=None):
    """Return expenses ordered by day then id, optionally filtered by category."""
    items = []
    for expense in state.expenses.values():
        if category is not None and expense.category != category:
            continue
        items.append(expense)
    items.sort(key=lambda expense: (expense.day, expense.eid))
    return items

def report_list(state, args):
    """Render REPORT LIST, including an optional category filter."""
    if len(args) > 1:
        return ["ERR ARGS"]
    category = None
    if len(args) == 1:
        if not valid_category(args[0]):
            return ["ERR ARG"]
        category = args[0]
    items = sorted_expenses(state, category)
    lines = []
    total = 0
    for expense in items:
        lines.append("E " + str(expense.eid) + " " + expense.category + " "
                     + str(expense.amount) + " " + str(expense.day))
        total += expense.amount
    lines.append("TOTAL " + str(len(items)) + " " + str(total))
    return lines

def count_in_range(state, low_day, high_day):
    """Count expenses whose day falls in the inclusive interval."""
    count = 0
    for expense in state.expenses.values():
        if expense.day < low_day:
            continue
        if expense.day > high_day:
            continue
        count += 1
    return count
