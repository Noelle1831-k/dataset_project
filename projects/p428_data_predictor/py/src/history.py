"""Undo stack holding inverse information for state transitions."""

from store import clone_row


class History:
    """LIFO actions; each action contains enough data to restore the store."""

    def __init__(self):
        self.actions = []

    def depth(self):
        return len(self.actions)

    def record_add(self, record_id):
        self.actions.append(("add", record_id, None))

    def record_update(self, old_row):
        self.actions.append(("update", old_row.id, clone_row(old_row)))

    def record_delete(self, old_row):
        self.actions.append(("delete", old_row.id, clone_row(old_row)))

    def undo(self, store):
        """Replay the inverse of the most recent mutation."""
        if not self.actions:
            return "ERR HISTORY"
        kind, record_id, old_row = self.actions.pop()
        if kind == "add":
            removed = store.remove(record_id)
            return "OK" if removed is not None else "ERR STATE"
        if kind == "update":
            restored = store.replace(clone_row(old_row))
            return "OK" if restored else "ERR STATE"
        if kind == "delete":
            restored = store.add(clone_row(old_row))
            return "OK" if restored else "ERR STATE"
        return "ERR STATE"


def make_history():
    return History()
