"""Domain entities, constants, and invariant helpers."""

from dataclasses import dataclass

STATUS_UNDER = "UNDER"
STATUS_AT = "AT"
STATUS_OVER = "OVER"
STATUS_NO_BUDGET = "NO_BUDGET"
SORT_KEYS = ("id", "amount", "day")


@dataclass(frozen=True)
class Expense:
    """One immutable expense record in a monthly period."""

    ident: int
    period: str
    category: str
    amount: int
    day: int
    essential: int

    def row_line(self):
        """Render the canonical FILTER row."""
        return "ROW {} {} {} {} {}".format(
            self.ident, self.category, self.amount, self.day, self.essential
        )


def make_expense(ident, period, category, amount, day, essential):
    """Build an entity after callers have validated all scalar values."""
    return Expense(ident, period, category, amount, day, essential)


def invariants_hold(expense):
    """Defensive invariant check used before every mutation commit."""
    return (
        expense.ident >= 1
        and expense.amount >= 0
        and 1 <= expense.day <= 31
        and expense.essential in (0, 1)
        and expense.category == expense.category.lower()
    )


def budget_status(total, limit):
    """Classify spend against a budget using exact inclusive thresholds."""
    if limit is None:
        return STATUS_NO_BUDGET
    if total < limit:
        return STATUS_UNDER
    if total == limit:
        return STATUS_AT
    return STATUS_OVER


def utilization_bps(total, limit):
    """Compute integer basis points, saturating only when the limit is zero."""
    if limit is None:
        return None
    if limit == 0:
        return 0 if total == 0 else 10000
    return total * 10000 // limit
