"""Predicate filtering, aggregate scans, and deterministic rankings."""

from domain import UNSET_BUDGET


def in_range(item, minimum, maximum):
    """Inclusive amount predicate used by report filters."""
    return minimum <= item.amount_cents <= maximum


def filter_items(items, scope, minimum, maximum):
    """Filter active expenses by scope and inclusive cent bounds."""
    selected = [item for item in items
                if (scope == "*" or item.category == scope) and in_range(item, minimum, maximum)]
    selected.sort(key=lambda item: (-item.amount_cents, item.expense_id))
    return selected


def category_totals(items):
    """Build spend/count aggregates keyed by category."""
    totals = {}
    for item in items:
        current = totals.get(item.category)
        if current is None:
            totals[item.category] = [item.amount_cents, 1]
        else:
            current[0] += item.amount_cents
            current[1] += 1
    return totals


def ranked_categories(items, limit):
    """Rank categories by spend desc then category asc, truncated to top K."""
    totals = category_totals(items)
    rows = [(name, value[0], value[1]) for name, value in totals.items()]
    rows.sort(key=lambda row: (-row[1], row[0]))
    return rows[:limit]


def category_rows(registry):
    """Join budgets and expenses for the category summary report."""
    names = registry.categories()
    rows = []
    for name in names:
        spend = registry.spend_for(name)
        budget = registry.budget_for(name)
        over = 1 if budget != UNSET_BUDGET and spend > budget else 0
        rows.append((name, spend, budget, over))
    return rows
