"""Indexed expense repository and aggregate counters."""

from domain import UNSET_BUDGET, clone_budgets, clone_expenses


class Registry:
    """State container with indexed expenses, budgets, and a revision."""

    def __init__(self):
        self.expenses = {}
        self.budgets = {}
        self.revision = 0

    def active_count(self):
        """Number of currently registered expenses."""
        return len(self.expenses)

    def contains(self, expense_id):
        """Return whether an active expense identifier exists."""
        return expense_id in self.expenses

    def add(self, expense):
        """Insert one expense after duplicate policy has been checked."""
        self.expenses[expense.expense_id] = expense

    def require(self, expense_id):
        """Fetch an expense or signal a stable not-found error."""
        item = self.expenses.get(expense_id)
        if item is None:
            from lexer import CommandError
            raise CommandError("NOT_FOUND")
        return item

    def remove(self, expense_id):
        """Delete an active expense and return the removed record."""
        item = self.require(expense_id)
        del self.expenses[expense_id]
        return item

    def set_budget(self, category, limit_cents):
        """Replace a category's budget limit."""
        self.budgets[category] = limit_cents

    def budget_for(self, category):
        """Return the configured limit or UNSET_BUDGET."""
        return self.budgets.get(category, UNSET_BUDGET)

    def spend_for(self, category):
        """Sum active expenses in a category (or all categories)."""
        if category == "*":
            return sum(item.amount_cents for item in self.expenses.values())
        return sum(item.amount_cents for item in self.expenses.values()
                   if item.category == category)

    def categories(self):
        """Union of expense categories and explicitly budgeted categories."""
        return sorted(set(self.expenses_category_names()) | set(self.budgets.keys()))

    def expenses_category_names(self):
        """Distinct categories that currently hold expenses."""
        return {item.category for item in self.expenses.values()}

    def snapshot(self):
        """Capture complete state before a mutation."""
        return (clone_expenses(self.expenses), clone_budgets(self.budgets), self.revision)

    def restore(self, state):
        """Replace live state with a previously captured snapshot."""
        expenses, budgets, revision = state
        self.expenses = clone_expenses(expenses)
        self.budgets = clone_budgets(budgets)
        self.revision = revision

    def active_items(self):
        """Return active expenses in deterministic identifier order."""
        return [self.expenses[key] for key in sorted(self.expenses.keys())]
