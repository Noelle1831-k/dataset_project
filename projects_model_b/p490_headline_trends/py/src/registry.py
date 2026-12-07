"""Indexed article repository with lookup helpers and aggregate counters."""


class Registry:
    """Repository keyed by headline id, preserving stable aggregate counters."""

    def __init__(self):
        self.items = {}
        self.total_registered = 0
        self.total_removed = 0

    def add(self, article):
        """Insert a new article; return False when the id already exists."""
        if article.hid in self.items:
            return False
        self.items[article.hid] = article
        self.total_registered += 1
        return True

    def force_add(self, article):
        """Insert during rollback replay, overwriting any stale record."""
        self.items[article.hid] = article
        self.total_registered += 1

    def get(self, hid):
        """Lookup helper returning None when the article is absent."""
        return self.items.get(hid)

    def has(self, hid):
        """Existence helper used by guards before mutation."""
        return hid in self.items

    def remove(self, hid):
        """Delete an article; return the removed entity or None."""
        if hid not in self.items:
            return None
        article = self.items.pop(hid)
        self.total_removed += 1
        return article

    def all(self):
        """Iterate over live articles in insertion order."""
        return list(self.items.values())

    def count(self):
        """Live article count."""
        return len(self.items)

    def by_category(self, cat):
        """Filter helper collecting articles in one category."""
        out = []
        for article in self.items.values():
            if cat is None or article.cat == cat:
                out.append(article)
        return out

    def category_census(self):
        """Deterministic category -> live count census."""
        census = {}
        for article in self.items.values():
            census[article.cat] = census.get(article.cat, 0) + 1
        return census

    def heat_total(self, articles=None):
        """Sum of heat across the given cohort (defaults to all)."""
        pool = self.items.values() if articles is None else articles
        total = 0
        for article in pool:
            total += article.heat()
        return total

    def read_total(self):
        """Sum of reads across all live articles."""
        total = 0
        for article in self.items.values():
            total += article.reads
        return total
