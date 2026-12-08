"""Indexed repository, aggregate counters, and deep snapshot restoration."""

from domain import DomainError


class Registry:
    """Dictionary-backed combatant repository with deterministic snapshots."""

    def __init__(self):
        self.items = {}
        self.turn = 0

    def add(self, combatant):
        """Insert a new entity, rejecting duplicate identifiers."""
        if combatant.ident in self.items:
            raise DomainError("DUP")
        self.items[combatant.ident] = combatant
        self.turn += 1

    def get(self, ident):
        """Look up an entity by its normalized identifier."""
        return self.items.get(ident.lower())

    def require(self, ident):
        """Look up an entity or raise NOT_FOUND."""
        entity = self.get(ident)
        if entity is None:
            raise DomainError("NOT_FOUND")
        return entity

    def remove(self, ident):
        """Remove and return an entity by identifier."""
        entity = self.require(ident)
        del self.items[entity.ident]
        self.turn += 1
        return entity

    def all(self):
        """Return entities in identifier order for stable traversal."""
        return [self.items[key] for key in sorted(self.items)]

    def snapshot(self):
        """Copy every entity and turn counter into a rollback image."""
        clones = {}
        for ident in sorted(self.items):
            clones[ident] = self.items[ident].clone()
        return (self.turn, clones)

    def restore(self, snapshot):
        """Replace repository contents with a previously captured image."""
        self.turn, clones = snapshot
        self.items = {ident: entity.clone() for ident, entity in clones.items()}

    def aggregate(self):
        """Compute registry-wide counters without mutating state."""
        counts = {"entities": 0, "up": 0, "down": 0, "kills": 0, "bounty": 0}
        for entity in self.items.values():
            counts["entities"] += 1
            counts["up" if entity.status == "up" else "down"] += 1
            counts["kills"] += entity.kills
            counts["bounty"] += entity.bounty
        return counts
