"""Indexed repository for monitored security entities."""


class Registry:
    """Maintains identifier lookup plus stable creation order."""

    def __init__(self):
        self.by_id = {}
        self.order = []
        self.next_seq = 1

    def take_seq(self):
        """Allocate a monotonically increasing entity sequence number."""
        seq = self.next_seq
        self.next_seq += 1
        return seq

    def add(self, entity):
        """Insert a new entity, rejecting duplicate identifiers."""
        if entity.ident in self.by_id:
            return False
        self.by_id[entity.ident] = entity
        self.order.append(entity.ident)
        return True

    def put(self, entity):
        """Restore or replace an entity without changing established order."""
        if entity.ident not in self.by_id:
            self.order.append(entity.ident)
        self.by_id[entity.ident] = entity

    def remove(self, ident):
        """Delete an entity and its order slot if present."""
        if ident not in self.by_id:
            return False
        del self.by_id[ident]
        self.order.remove(ident)
        return True

    def get(self, ident):
        """Look up an entity by identifier."""
        return self.by_id.get(ident)

    def all_entities(self):
        """Return entities in deterministic creation order."""
        return [self.by_id[ident] for ident in self.order]

    def count_status(self, status):
        """Count records currently in one lifecycle state."""
        total = 0
        for entity in self.by_id.values():
            if entity.status == status:
                total += 1
        return total
