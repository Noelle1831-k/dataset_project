"""Snapshot stack used to reverse successful catalog mutations."""

from store import clone_route


class History:
    def __init__(self, limit=256):
        self.limit = limit
        self.entries = []

    def depth(self):
        return len(self.entries)

    def remember(self, label, store):
        saved = {}
        for rid in store.routes:
            saved[rid] = clone_route(store.get(rid))
        self.entries.append((label, saved))
        if len(self.entries) > self.limit:
            self.entries.pop(0)

    def undo(self, store):
        if not self.entries:
            return None
        label, saved = self.entries.pop()
        store.restore(saved)
        return label


def undo_command(history, store):
    label = history.undo(store)
    if label is None:
        return (False, "ERR UNDO_EMPTY")
    return (True, "OK UNDO " + label)
