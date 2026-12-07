"""Indexed in-memory storage for budget entities and counters."""
from domain import clone_budget


class Repository:
    """Entity map preserving tombstones until a rollback restores them."""

    def __init__(self):
        self.items = {}

    def add(self, budget):
        """Insert a fresh entity, returning false when the id is taken."""
        if budget.id in self.items:
            return False
        self.items[budget.id] = budget
        return True

    def get(self, ident):
        """Return the entity even when it has been removed, or None."""
        return self.items.get(ident)

    def erase(self, ident):
        """Hard-delete an entity; used only when reversing CREATE."""
        self.items.pop(ident, None)

    def mark_removed(self, ident):
        """Soft-delete an active entity and report whether it changed."""
        budget = self.items.get(ident)
        if budget is None or not budget.active:
            return False
        budget.active = False
        return True

    def restore(self, snapshot):
        """Reinsert a removed snapshot as an active entity."""
        self.items[snapshot.id] = clone_budget(snapshot)
        self.items[snapshot.id].active = True

    def active(self):
        """Return all currently visible entities in insertion order."""
        return [budget for budget in self.items.values() if budget.active]

    def removed_count(self):
        """Count tombstones for REPORT."""
        return sum(1 for budget in self.items.values() if not budget.active)
