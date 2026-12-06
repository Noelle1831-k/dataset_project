"""Core expense and budget containers."""


class Expense:
    """A single immutable-value expense record."""

    __slots__ = ("ident", "category", "amount", "day")

    def __init__(self, ident, category, amount, day):
        self.ident = ident
        self.category = category
        self.amount = amount
        self.day = day

    def copy(self):
        return Expense(self.ident, self.category, self.amount, self.day)

    def key(self):
        return (self.day, -self.amount, self.ident)


class Store:
    """Dictionary-backed ledger with category limits."""

    def __init__(self):
        self.expenses = {}
        self.budgets = {}

    def contains(self, ident):
        return ident in self.expenses

    def get(self, ident):
        return self.expenses.get(ident)

    def add(self, expense):
        self.expenses[expense.ident] = expense

    def remove(self, ident):
        if ident in self.expenses:
            del self.expenses[ident]
            return True
        return False

    def replace(self, expense):
        self.expenses[expense.ident] = expense

    def all_expenses(self):
        return list(self.expenses.values())

    def category_total(self, category):
        total = 0
        for expense in self.expenses.values():
            if expense.category == category:
                total += expense.amount
        return total

    def set_budget(self, category, limit):
        self.budgets[category] = limit

    def has_budget(self, category):
        return category in self.budgets

    def get_budget(self, category):
        return self.budgets.get(category, -1)

    def remove_budget(self, category):
        if category in self.budgets:
            del self.budgets[category]
