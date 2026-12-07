"""Indexed repository with aggregate counters and deep-copy support."""

from domain import MAX_SERIES, make_entity


class Registry:
    """Primary entity index keyed by unique identifier."""

    def __init__(self):
        self.entities = {}
        self.created = 0
        self.deleted = 0
        self.mutations = 0

    def size(self):
        """Return the number of live series."""
        return len(self.entities)

    def has(self, ident):
        """Report whether an identifier is currently indexed."""
        return ident in self.entities

    def get(self, ident):
        """Lookup an entity or return None."""
        return self.entities.get(ident)

    def add(self, entity):
        """Insert a fresh entity and update counters."""
        if entity.ident in self.entities or self.size() >= MAX_SERIES:
            return False
        self.entities[entity.ident] = entity
        self.created += 1
        self.mutations += 1
        return True

    def remove(self, ident):
        """Remove an indexed entity, returning it when present."""
        entity = self.entities.pop(ident, None)
        if entity is not None:
            self.deleted += 1
            self.mutations += 1
        return entity

    def mark_mutation(self):
        """Record a mutation that changed an existing entity."""
        self.mutations += 1

    def ordered(self):
        """Return live entities sorted by identifier for stable traversal."""
        return [self.entities[key] for key in sorted(self.entities)]

    def clone(self):
        """Clone the index and every entity for a rollback snapshot."""
        copy = Registry()
        copy.entities = {key: value.clone() for key, value in self.entities.items()}
        copy.created = self.created
        copy.deleted = self.deleted
        copy.mutations = self.mutations
        return copy


def create_series(registry, ident, name, baseline, threshold):
    """Construct and register a series with a duplicate check."""
    if registry.has(ident):
        return None
    entity = make_entity(ident, name, baseline, threshold)
    return entity if registry.add(entity) else None
