"""Bounded inverse-action stack providing undo / rollback support."""

MAX_DEPTH = 512


class Action:
    """One reversible mutation: its kind, target id and restore payload."""

    def __init__(self, kind, ident, item=None, field=None, old_value=0):
        self.kind = kind
        self.id = ident
        self.item = item
        self.field = field
        self.old_value = old_value


class History:
    """LIFO stack that drops the oldest entry once it reaches MAX_DEPTH."""

    def __init__(self):
        self.entries = []

    def push(self, action):
        while len(self.entries) >= MAX_DEPTH:
            self.entries.pop(0)
        self.entries.append(action)
        return len(self.entries)

    def pop(self):
        if len(self.entries) == 0:
            return None
        return self.entries.pop()

    def size(self):
        return len(self.entries)

    def clear(self):
        self.entries = []


def undo_last(store, hist):
    """Apply the newest inverse action; returns one protocol line."""
    action = hist.pop()
    if action is None:
        return "ERR NO_HISTORY"
    if action.kind == "add":
        store.remove(action.id)
    elif action.kind == "update":
        item = store.get(action.id)
        if item is not None:
            item.set_field(action.field, action.old_value)
    elif action.kind == "del":
        store.put(action.item.clone())
    else:
        return "ERR NO_HISTORY"
    return "OK UNDO " + action.id
