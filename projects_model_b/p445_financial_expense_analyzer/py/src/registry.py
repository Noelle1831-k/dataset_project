"""Indexed expense repository and category aggregate helpers."""


class Registry:
    """Stores expenses by id and integer budget ceilings by category."""

    def __init__(self):
        self.expenses = {}
        self.budgets = {}

    def add(self, expense):
        """Insert a new expense without overwriting another id."""
        self.expenses[expense.ident] = expense

    def find(self, ident):
        """Look up an expense or return None."""
        return self.expenses.get(ident)

    def remove(self, ident):
        """Delete an expense and return it."""
        expense = self.expenses.get(ident)
        if expense is not None:
            del self.expenses[ident]
        return expense

    def restore(self, expense):
        """Reinsert an expense verbatim during rollback."""
        self.expenses[expense.ident] = expense

    def update(self, ident, amount, day):
        """Patch the mutable fields of an existing expense."""
        expense = self.expenses.get(ident)
        if expense is not None:
            expense.amount = amount
            expense.day = day
        return expense

    def set_budget(self, category, limit_cents):
        """Create or replace a budget limit."""
        self.budgets[category] = limit_cents

    def drop_budget(self, category):
        """Remove a category budget if present."""
        self.budgets.pop(category, None)

    def budget(self, category):
        """Return a limit or None when the category is unbudgeted."""
        return self.budgets.get(category)

    def names(self):
        """Return the union of budget and expense categories in ascending order."""
        return sorted(set(self.budgets) | {e.category for e in self.expenses.values()})

    def category_total(self, category):
        """Sum integer cents for one category."""
        total = 0
        for expense in self.expenses.values():
            if expense.category == category:
                total += expense.amount
        return total

    def category_count(self, category):
        """Count expenses assigned to a category."""
        count = 0
        for expense in self.expenses.values():
            if expense.category == category:
                count += 1
        return count

    def size(self):
        """Return the number of live expenses."""
        return len(self.expenses)
