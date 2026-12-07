"""Listing, filtering and range scans."""

from store import get_budget


def all_items(store):
    """Items ordered by ascending id."""
    ids = list(store["items"].keys())
    ids.sort()
    out = []
    for eid in ids:
        out.append(store["items"][eid])
    return out


def filter_by_category(store, category):
    """Items of one category, ascending id."""
    out = []
    for item in all_items(store):
        if item["category"] == category:
            out.append(item)
    return out


def filter_by_day_range(store, lo, hi):
    """Items whose day falls inside the inclusive window."""
    out = []
    for item in all_items(store):
        if item["day"] < lo:
            continue
        if item["day"] > hi:
            continue
        out.append(item)
    return out


def filter_min_amount(store, floor):
    """Items spending at least `floor` cents."""
    out = []
    for item in all_items(store):
        if item["amount"] >= floor:
            out.append(item)
    return out


def total_amount(store):
    """Sum of all expense amounts."""
    total = 0
    for item in store["items"].values():
        total += item["amount"]
    return total


def category_rows(store, totals):
    """Merge spend totals with budgets into comparable rows."""
    rows = []
    budget_map = store["budgets"]
    for name in totals.keys():
        spend = totals[name]
        budget = budget_map.get(name, 0)
        rows.append({"name": name, "spend": spend, "budget": budget,
                     "delta": budget - spend})
    for name in budget_map.keys():
        if name in totals:
            continue
        rows.append({"name": name, "spend": 0, "budget": budget_map[name],
                     "delta": budget_map[name]})
    return rows


def find_item(store, eid):
    """Direct lookup used by listing queries."""
    return store["items"].get(eid)


def count_over_budget(store, totals):
    """Categories whose spend exceeds their budget."""
    over = 0
    for name in totals.keys():
        if totals[name] > get_budget(store, name):
            over += 1
    return over
