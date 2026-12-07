"""Undo stack storing inverse snapshots for every state mutation."""


class Change:
    """One reversible mutation; old or new may be absent by operation kind."""

    __slots__ = ("kind", "old", "new", "ident")

    def __init__(self, kind, ident, old=None, new=None):
        self.kind = kind
        self.ident = ident
        self.old = old
        self.new = new


class History:
    """LIFO action log with exact inverse replay against the event store."""

    def __init__(self):
        self.changes = []

    def size(self):
        return len(self.changes)

    def record_add(self, event):
        self.changes.append(Change("add", event.ident, new=event.copy()))

    def record_update(self, old_event, new_event):
        self.changes.append(
            Change("update", new_event.ident, old=old_event.copy(), new=new_event.copy())
        )

    def record_delete(self, event):
        self.changes.append(Change("delete", event.ident, old=event.copy()))

    def undo(self, store):
        """Apply the most recent inverse transition and return its identifier."""
        if not self.changes:
            return None
        change = self.changes.pop()
        if change.kind == "add":
            store.remove_event(change.ident)
        elif change.kind == "update":
            store.replace_event(change.old)
        elif change.kind == "delete":
            store.add_event(change.old)
        return change.ident
