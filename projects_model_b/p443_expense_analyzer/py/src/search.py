"""Predicate filtering, range projections and multi-key ranking helpers."""

from domain import project_row


def build_rows(repository, category=None):
    """Project one or all categories into joined spend/budget rows."""
    names = [category] if category is not None else repository.category_names()
    spends = repository.spend_map()
    rows = []
    for name in names:
        rows.append(project_row(name, spends.get(name, 0), repository.budget_limit(name)))
    return rows


def collect_leaderboard(repository, width, category=None):
    """Select the highest spends with deterministic id tie-breaking."""
    candidates = []
    for expense in repository.ordered_expenses():
        if category is None or expense.category == category:
            candidates.append(expense)
    candidates.sort(key=lambda item: (-item.amount, item.ident))
    return candidates[:width]


def derive_amounts(repository, category=None):
    """Return ascending spend values for statistical rollups."""
    values = []
    for expense in repository.ordered_expenses():
        if category is None or expense.category == category:
            values.append(expense.amount)
    values.sort()
    return values


def count_matches(repository, category=None):
    """Count filtered ledger entries without materializing a new store."""
    total = 0
    for expense in repository.expenses.values():
        if category is None or expense.category == category:
            total += 1
    return total
