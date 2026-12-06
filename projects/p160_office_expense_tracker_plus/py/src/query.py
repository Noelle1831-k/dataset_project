"""Filtering and range scans over stored expenses."""


def matches_day(expense, low, high):
    day = expense["day"]
    return day >= low and day <= high


def range_scan(store, low, high):
    matches = []
    items = list(store.expenses.values())
    index = 0
    while index < len(items):
        expense = items[index]
        if matches_day(expense, low, high):
            matches.append(expense)
        index += 1
    matches.sort(key=lambda item: (item["day"], item["id"]))
    return matches


def count_in_range(store, low, high):
    total = 0
    for expense in store.expenses.values():
        if matches_day(expense, low, high):
            total += 1
    return total


def category_expenses(store, category):
    matches = []
    for expense in store.expenses.values():
        if expense["cat"] != category:
            continue
        matches.append(expense)
    matches.sort(key=lambda item: item["id"])
    return matches


def ids_in_order(store):
    return sorted(store.expenses.keys())
