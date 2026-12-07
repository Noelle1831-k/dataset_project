"""LIFO transaction journal with entity-level undo snapshots."""
from dataclasses import dataclass

from domain import clone_menu


@dataclass
class UndoRecord:
    kind: str
    key: str
    previous: object = None


class Journal:
    """Records successful mutations and replays their inverse operations."""

    def __init__(self):
        self.entries = []
        self.sequence = 0

    def _push(self, kind, key, previous=None):
        self.sequence += 1
        self.entries.append(UndoRecord(kind, key, previous))

    def record_register(self, rid):
        """Record creation of a restaurant."""
        self._push("RESTAURANT", rid)

    def record_dish(self, did):
        """Record creation of a dish."""
        self._push("DISH", did)

    def record_build(self, mid):
        """Record creation of a menu."""
        self._push("MENU", mid)

    def record_update(self, menu):
        """Record the complete prior menu state before an update."""
        self._push("MENU_UPDATE", menu.mid, clone_menu(menu))

    def depth(self):
        """Return the number of undoable transactions."""
        return len(self.entries)

    def rollback(self, steps, repository):
        """Undo up to `steps` records in reverse transaction order."""
        applied = 0
        while applied < steps and self.entries:
            record = self.entries.pop()
            if record.kind == "RESTAURANT":
                repository.remove_restaurant(record.key)
            elif record.kind == "DISH":
                repository.remove_dish(record.key)
            elif record.kind == "MENU":
                repository.remove_menu(record.key)
            elif record.kind == "MENU_UPDATE":
                repository.menus[record.key] = record.previous
            applied += 1
        return applied
