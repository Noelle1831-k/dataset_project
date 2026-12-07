"""Mutation journal and exact inverse replay for rollback operations."""


class JournalLog:
    """Linear undo log; a new mutation after rollback discards undone entries."""

    def __init__(self):
        self._entries = []

    def size(self):
        return len(self._entries)

    def record_register(self, entity):
        self._entries.append({"kind": "register", "old": None, "new": entity})

    def record_update(self, old, new):
        self._entries.append({"kind": "update", "old": old, "new": new})

    def record_remove(self, entity):
        self._entries.append({"kind": "remove", "old": entity, "new": None})

    def rollback(self, registry, steps):
        """Replay inverse mutations from newest to oldest without partial states."""
        if steps <= 0 or steps > len(self._entries):
            return False, "ERR ROLLBACK"
        for entry in reversed(self._entries[-steps:]):
            kind = entry["kind"]
            if kind == "register":
                if not registry.remove(entry["new"].id):
                    return False, "ERR ROLLBACK"
            elif kind == "update":
                if not registry.replace(entry["old"]):
                    return False, "ERR ROLLBACK"
            else:
                if not registry.add(entry["old"]):
                    return False, "ERR ROLLBACK"
        del self._entries[-steps:]
        return True, None
