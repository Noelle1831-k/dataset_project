"""Indexed in-memory repository for expenses and monthly budgets."""


class Repository:
    """Owns the live entity maps and exposes small aggregate queries."""

    def __init__(self):
        self.expenses = {}
        self.budgets = {}
        self.revision = 0

    def get(self, ident):
        """Return an expense or None without raising a lookup error."""
        return self.expenses.get(ident)

    def put(self, expense):
        """Insert or replace one expense and advance the revision."""
        self.expenses[expense.ident] = expense
        self.revision += 1
        return expense

    def drop(self, ident):
        """Remove an expense if present, returning the removed entity."""
        old = self.expenses.pop(ident, None)
        if old is not None:
            self.revision += 1
        return old

    def budget_for(self, period):
        """Look up a monthly limit; absent periods yield None."""
        return self.budgets.get(period)

    def set_budget(self, period, limit):
        """Write the budget for one period."""
        self.budgets[period] = limit
        self.revision += 1

    def clear_budget(self, period):
        """Delete a budget during rollback."""
        self.budgets.pop(period, None)
        self.revision += 1

    def period_rows(self, period):
        """Return all expenses for a period ordered by ascending id."""
        rows = [item for item in self.expenses.values() if item.period == period]
        return sorted(rows, key=lambda item: item.ident)

    def totals(self):
        """Return global expense and budget counters for diagnostics."""
        return len(self.expenses), len(self.budgets), self.revision
