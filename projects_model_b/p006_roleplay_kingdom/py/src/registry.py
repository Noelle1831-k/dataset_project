"""Indexed in-memory repository for kingdoms and pairwise diplomacy."""
from dataclasses import replace
from domain import Kingdom


class Registry:
    """Ordered entity store with id lookups and a relation matrix as a map."""

    def __init__(self, capacity=128):
        self.capacity = capacity
        self.items = []
        self.by_id = {}
        self.relations = {}

    def add(self, kingdom):
        """Insert a new kingdom while enforcing id uniqueness and capacity."""
        if kingdom.kid in self.by_id:
            return "DUPLICATE"
        if len(self.items) >= self.capacity:
            return "LIMIT"
        self.items.append(kingdom)
        self.by_id[kingdom.kid] = kingdom
        return None

    def get(self, kid):
        """Return a kingdom or None."""
        return self.by_id.get(kid)

    def all(self):
        """Return insertion-ordered kingdom records."""
        return self.items

    def relation_set(self, left, right, stance):
        """Store an undirected stance under a canonical sorted key."""
        key = (left, right) if left < right else (right, left)
        if stance == "neutral":
            self.relations.pop(key, None)
        else:
            self.relations[key] = stance

    def relation_get(self, left, right):
        """Read an undirected stance, defaulting to neutral."""
        key = (left, right) if left < right else (right, left)
        return self.relations.get(key, "neutral")

    def relation_counts(self, kid):
        """Count allied and war pairs incident to a kingdom."""
        allies = 0
        wars = 0
        for (left, right), stance in self.relations.items():
            if kid == left or kid == right:
                if stance == "ally":
                    allies += 1
                elif stance == "war":
                    wars += 1
        return allies, wars

    def pair_counts(self):
        """Return total allied and war pair counts."""
        allies = sum(1 for stance in self.relations.values() if stance == "ally")
        wars = sum(1 for stance in self.relations.values() if stance == "war")
        return allies, wars

    def snapshot(self):
        """Deep-copy mutable state for journaling."""
        return ([replace(k) for k in self.items], dict(self.relations))

    def restore(self, snapshot):
        """Replace all records and relations from a snapshot."""
        items, relations = snapshot
        self.items = [replace(k) for k in items]
        self.by_id = {k.kid: k for k in self.items}
        self.relations = dict(relations)
