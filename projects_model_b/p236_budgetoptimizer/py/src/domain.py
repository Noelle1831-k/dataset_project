"""Domain entities, budget status constants and invariant helpers."""

from dataclasses import dataclass

STATUS_UNDER = "under"
STATUS_EXACT = "exact"
STATUS_OVER = "over"

MAX_BUDGET = 100_000_000_00
MAX_EXPENSE = 100_000_000_00
MAX_INCOME = 1_000_000_000_00
DAY_MIN = 1
DAY_MAX = 31
ADVICE_LIMIT = 5


def util_bp(spent, budget):
    """Utilization in integer basis points with a defined zero-budget rule."""
    if budget <= 0:
        return 0 if spent == 0 else 10000
    return (spent * 10000) // budget


def status_of(spent, budget):
    """Classify spending against a budget using strict comparisons."""
    if spent > budget:
        return STATUS_OVER
    if spent == budget:
        return STATUS_EXACT
    return STATUS_UNDER


def overspend_of(spent, budget):
    """Return the non-negative distance above budget, else zero."""
    gap = spent - budget
    return gap if gap > 0 else 0


@dataclass
class Category:
    """One budgeted spending category with its accumulated expenses."""

    name: str
    budget: int
    spent: int = 0
    count: int = 0

    def snapshot(self):
        """Return an immutable value tuple used by journal entries."""
        return (self.name, self.budget, self.spent, self.count)

    def util(self):
        return util_bp(self.spent, self.budget)

    def status(self):
        return status_of(self.spent, self.budget)

    def overspend(self):
        return overspend_of(self.spent, self.budget)

    def remaining(self):
        gap = self.budget - self.spent
        return gap if gap > 0 else 0
