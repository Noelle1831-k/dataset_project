"""In-memory expense and budget containers."""

MAX_EXPENSES = 1000
MAX_BUDGETS = 64


class Store:
    def __init__(self):
        self.expenses = {}
        self.budgets = {}

    def count(self):
        return len(self.expenses)

    def get(self, expense_id):
        return self.expenses.get(expense_id)

    def has(self, expense_id):
        return expense_id in self.expenses

    def insert(self, expense):
        self.expenses[expense["id"]] = expense

    def remove(self, expense_id):
        if expense_id in self.expenses:
            del self.expenses[expense_id]

    def snapshot(self):
        return dict(self.expenses)

    def category_items(self, category):
        return [e for e in self.expenses.values() if e["cat"] == category]

    def set_budget(self, category, limit):
        self.budgets[category] = limit

    def drop_budget(self, category):
        if category in self.budgets:
            del self.budgets[category]

    def budget_of(self, category):
        return self.budgets.get(category)
