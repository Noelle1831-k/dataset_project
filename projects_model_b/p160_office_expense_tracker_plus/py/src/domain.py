"""Office expense entities, invariants, and domain constants."""

from dataclasses import dataclass

STATUS_OK = "OK"
STATUS_ERR = "ERR"
MIN_VALUE = 0
MAX_VALUE = 1000000000
UNSET_BUDGET = -1


@dataclass
class Expense:
    """An active expense record keyed by a stable identifier."""

    expense_id: str
    category: str
    amount_cents: int
    revision: int

    def as_tuple(self):
        """Return an immutable snapshot representation."""
        return (self.expense_id, self.category, self.amount_cents, self.revision)


def valid_value(value):
    """Check the common non-negative integer domain."""
    return isinstance(value, int) and MIN_VALUE <= value <= MAX_VALUE


def build_expense(expense_id, category, amount_cents, revision):
    """Construct a validated expense or raise a domain value error."""
    if not valid_value(amount_cents):
        raise ValueError("amount")
    return Expense(expense_id, category, amount_cents, revision)


def is_over_budget(spend_cents, limit_cents):
    """Budget overrun uses a strict greater-than comparison."""
    return limit_cents > UNSET_BUDGET and spend_cents > limit_cents


def budget_label(limit_cents):
    """Render an optional budget for canonical reports."""
    return "NONE" if limit_cents == UNSET_BUDGET else str(limit_cents)


def clone_expenses(expenses):
    """Copy the mutable expense map for journal snapshots."""
    return {key: Expense(*value.as_tuple()) for key, value in expenses.items()}


def clone_budgets(budgets):
    """Copy the category budget map for journal snapshots."""
    return dict(budgets)
