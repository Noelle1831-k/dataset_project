"""Indexed category repository with lookup helpers and aggregate counters."""

from domain import Category


class Repository:
    """Dictionary-backed collection of budgeted categories."""

    def __init__(self):
        self.data = {}

    def add(self, category):
        self.data[category.name] = category

    def drop(self, name):
        self.data.pop(name, None)

    def restore(self, snapshot):
        category = Category(*snapshot)
        self.data[category.name] = category

    def require(self, name):
        category = self.data.get(name)
        if category is None:
            raise KeyError(name)
        return category

    def count(self):
        return len(self.data)

    def names(self):
        return sorted(self.data.keys())

    def total_budget(self):
        return sum(item.budget for item in self.data.values())

    def total_spent(self):
        return sum(item.spent for item in self.data.values())

    def total_expenses(self):
        return sum(item.count for item in self.data.values())

    def over_count(self):
        return sum(1 for item in self.data.values() if item.status() == "over")

    def budgets(self):
        return sorted(item.budget for item in self.data.values())
