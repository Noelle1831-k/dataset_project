"""Indexed repository for color stops with aggregate counters."""

from lexer import LexError
from domain import Entity, same_entity


class Registry:
    """A dictionary-backed repository preserving insertion order."""

    def __init__(self):
        self._items = {}
        self._creates = 0
        self._updates = 0
        self._removes = 0

    def __len__(self):
        return len(self._items)

    def get(self, ident):
        """Return a stop or raise the stable NOT_FOUND domain error."""
        entity = self._items.get(ident)
        if entity is None:
            raise LexError("NOT_FOUND")
        return entity

    def add(self, entity):
        """Insert a new stop, rejecting duplicate identifiers."""
        if entity.ident in self._items:
            raise LexError("EXISTS")
        self._items[entity.ident] = entity
        self._creates += 1

    def replace(self, entity):
        """Replace an existing stop in place."""
        if entity.ident not in self._items:
            raise LexError("NOT_FOUND")
        self._items[entity.ident] = entity
        self._updates += 1

    def delete(self, ident):
        """Delete an existing stop and return its prior value."""
        if ident not in self._items:
            raise LexError("NOT_FOUND")
        entity = self._items.pop(ident)
        self._removes += 1
        return entity

    def restore(self, entity):
        """Reinsert a journal snapshot without changing logical counters."""
        self._items[entity.ident] = entity

    def drop(self, ident):
        """Remove an entity during journal replay if it is present."""
        self._items.pop(ident, None)

    def values(self):
        """Expose a stable snapshot list of all current stops."""
        return list(self._items.values())

    def counters(self):
        """Return repository mutation counters for diagnostics."""
        return (self._creates, self._updates, self._removes)

    def opacities(self):
        """Collect current opacity values for statistical rollups."""
        return [entity.opacity for entity in self._items.values()]


if __name__ == "__main__":
    probe = Registry()
    probe.add(Entity("probe", "#010203", 5000, 5000, "horizontal"))
    assert probe.counters() == (1, 0, 0)
    assert same_entity(probe.get("probe"), probe.get("probe"))
