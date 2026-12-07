"""Predicate filtering and deterministic multi-key expense rankings."""


def category_expenses(registry, category):
    """Return qualifying expenses sorted amount-descending, id-ascending."""
    selected = [expense for expense in registry.expenses.values()
                if expense.category == category]
    selected.sort(key=lambda expense: (-expense.amount, expense.ident))
    return selected


def ranked_expenses(registry, limit):
    """Return the global top-K with the same explicit tie-break key."""
    pool = list(registry.expenses.values())
    pool.sort(key=lambda expense: (-expense.amount, expense.ident))
    return pool[:limit]


def category_ranks(registry, display=3):
    """Rank categories by spend descending, category ascending."""
    rows = []
    for name in registry.names():
        rows.append((name, registry.category_total(name)))
    rows.sort(key=lambda row: (-row[1], row[0]))
    return rows[:display]


def top_total(expenses):
    """Sum a selected expense list with integer accumulation."""
    total = 0
    for expense in expenses:
        total += expense.amount
    return total
