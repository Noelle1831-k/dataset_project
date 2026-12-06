"""Deterministic top-K ranking."""

from query import collect, format_expense


def rank_less(left, right):
    """Order by amount descending, then day ascending, then id ascending."""
    if left.amount != right.amount:
        return left.amount > right.amount
    if left.day != right.day:
        return left.day < right.day
    return left.ident < right.ident


def order_top(expenses):
    ordered = []
    for item in expenses:
        position = 0
        while position < len(ordered):
            if rank_less(item, ordered[position]):
                break
            position += 1
        ordered.insert(position, item)
    return ordered


def select_top(expenses, count):
    ordered = order_top(expenses)
    selected = []
    index = 0
    while index < len(ordered) and index < count:
        selected.append(ordered[index])
        index += 1
    return selected


def run_top(store, command):
    candidates = collect(store, "ALL", command["start"], command["end"])
    selected = select_top(candidates, command["k"])
    lines = ["TOP %d" % len(selected)]
    for expense in selected:
        lines.append(format_expense(expense))
    return lines
