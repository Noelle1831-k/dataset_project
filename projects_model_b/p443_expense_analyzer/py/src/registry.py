"""Indexed repositories for expenses and category budgets."""


class Repository:
    """A deterministic in-memory store keyed by canonical identifiers."""

    def __init__(self):
        self.expenses = {}
        self.budgets = {}

    def has_expense(self, ident):
        return ident in self.expenses

    def add_expense(self, expense):
        if expense.ident in self.expenses:
            raise KeyError(expense.ident)
        self.expenses[expense.ident] = expense

    def replace_expense(self, expense):
        self.expenses[expense.ident] = expense

    def delete_expense(self, ident):
        self.expenses.pop(ident, None)

    def get_expense(self, ident):
        return self.expenses.get(ident)

    def set_budget(self, budget):
        self.budgets[budget.category] = budget.limit

    def set_budget_raw(self, category, limit):
        self.budgets[category] = limit

    def clear_budget(self, category):
        self.budgets.pop(category, None)

    def budget_limit(self, category):
        return self.budgets.get(category, -1)

    def expense_count(self):
        return len(self.expenses)

    def count(self):
        return len(self.expenses)

    def total_spend(self):
        total = 0
        for expense in self.expenses.values():
            total += expense.amount
        return total

    def spend_for(self, category):
        total = 0
        for expense in self.expenses.values():
            if expense.category == category:
                total += expense.amount
        return total

    def ordered_expenses(self):
        return sorted(self.expenses.values(), key=lambda item: item.ident)

    def category_names(self):
        names = set(self.budgets)
        for expense in self.expenses.values():
            names.add(expense.category)
        return sorted(names)

    def spend_map(self):
        totals = {}
        for expense in self.expenses.values():
            totals[expense.category] = totals.get(expense.category, 0) + expense.amount
        return totals

    def budget_total(self):
        total = 0
        for limit in self.budgets.values():
            total += limit
        return total
