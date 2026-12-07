"""Indexed warlord repository with aggregate counters."""
CAPACITY = 64


class Registry:
    def __init__(self):
        self.entities = {}

    def add(self, entity):
        if len(self.entities) >= CAPACITY or entity.ident in self.entities:
            return False
        self.entities[entity.ident] = entity
        return True

    def get(self, ident):
        return self.entities.get(ident)

    def remove(self, ident):
        if ident not in self.entities:
            return False
        del self.entities[ident]
        return True

    def replace(self, entity):
        if entity.ident not in self.entities:
            return False
        self.entities[entity.ident] = entity
        return True

    def all_entries(self):
        return list(self.entities.values())

    def active_entries(self):
        return [entity for entity in self.entities.values() if entity.active]

    def count(self):
        return len(self.entities)

    def active_count(self):
        return sum(1 for entity in self.entities.values() if entity.active)

    def has_capacity(self):
        return len(self.entities) < CAPACITY
