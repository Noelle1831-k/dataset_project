"""Entity containers, indexing and aggregate state for the analyzer."""


class Store:
    """Holds expenses, budgets and the bounded undo history."""

    def __init__(self):
        self.items = {}
        self.budgets = {}
        self.history = []

    def count(self):
        """Number of live expenses."""
        return len(self.items)

    def has(self, eid):
        """Membership test for an expense id."""
        return eid in self.items

    def get(self, eid):
        """Fetch the expense record for eid."""
        return self.items[eid]

    def put(self, eid, category, amount, date):
        """Create or replace the expense stored under eid."""
        self.items[eid] = {"cat": category, "amount": amount, "date": date}

    def remove(self, eid):
        """Drop the expense stored under eid."""
        if eid in self.items:
            del self.items[eid]

    def total(self):
        """Sum of all live expense amounts in cents."""
        accumulated = 0
        for eid in self.items:
            accumulated += self.items[eid]["amount"]
        return accumulated

    def category_names(self):
        """All categories mentioned by an expense or a budget, sorted."""
        names = set()
        for eid in self.items:
            names.add(self.items[eid]["cat"])
        for cat in self.budgets:
            names.add(cat)
        return sorted(names)

    def set_budget(self, category, limit):
        """Assign a budget ceiling to a category."""
        self.budgets[category] = limit

    def has_budget(self, category):
        """True when a budget ceiling was ever assigned."""
        return category in self.budgets

    def budget_of(self, category):
        """Budget ceiling with an implicit zero default."""
        if category in self.budgets:
            return self.budgets[category]
        return 0

    def drop_budget(self, category):
        """Remove a budget ceiling."""
        if category in self.budgets:
            del self.budgets[category]
