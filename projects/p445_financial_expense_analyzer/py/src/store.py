"""Core ledger containers: expense records, category budgets and indexes."""


class Expense:
    __slots__ = ("eid", "cat", "amount", "day")

    def __init__(self, eid, cat, amount, day):
        self.eid = eid
        self.cat = cat
        self.amount = amount
        self.day = day

    def clone(self):
        return Expense(self.eid, self.cat, self.amount, self.day)


class Store:
    """Dictionary-backed expense table plus a budget map."""

    def __init__(self):
        self.items = {}
        self.budgets = {}
        self.categories = {}

    def has(self, eid):
        return eid in self.items

    def get(self, eid):
        return self.items.get(eid)

    def put(self, exp):
        self.items[exp.eid] = exp
        self.categories[exp.cat] = True

    def drop(self, eid):
        exp = self.items.pop(eid, None)
        if exp is None:
            return None
        self.refresh_category(exp.cat)
        return exp

    def refresh_category(self, cat):
        """Drop the category index entry when no expense still uses it."""
        for exp in self.items.values():
            if exp.cat == cat:
                return
        self.categories.pop(cat, None)

    def all_items(self):
        return list(self.items.values())

    def count(self):
        return len(self.items)

    def set_budget(self, cat, limit):
        previous = self.budgets.get(cat)
        self.budgets[cat] = limit
        return previous

    def get_budget(self, cat):
        return self.budgets.get(cat)

    def drop_budget(self, cat):
        self.budgets.pop(cat, None)

    def known_categories(self):
        """Union of expense categories and budget categories, sorted."""
        keys = {}
        for cat in self.categories:
            keys[cat] = True
        for cat in self.budgets:
            keys[cat] = True
        return sorted(keys.keys())

    def category_total(self, cat):
        total = 0
        seen = 0
        for exp in self.items.values():
            if exp.cat == cat:
                total += exp.amount
                seen += 1
        return total, seen
