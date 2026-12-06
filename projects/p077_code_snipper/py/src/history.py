"""Undo journal: inverse state replay for the snippet store."""

from store import Snippet

HISTORY_LIMIT = 256


class History:
    """Bounded stack of inverse operations."""

    def __init__(self):
        self.entries = []

    def size(self):
        return len(self.entries)

    def push(self, entry):
        self.entries.append(entry)
        while len(self.entries) > HISTORY_LIMIT:
            self.entries.pop(0)

    def record_add(self, sid):
        self.push({"kind": "add", "sid": sid, "before": None})

    def record_update(self, sid, before):
        self.push({"kind": "update", "sid": sid, "before": before})

    def record_delete(self, sid, before):
        self.push({"kind": "delete", "sid": sid, "before": before})

    def restore(self, store, entry):
        """Replay one inverse entry against the store."""
        sid = entry["sid"]
        before = entry["before"]
        store.remove(sid)
        if before is None:
            return
        snippet = Snippet(before["id"], before["lang"], before["tags"],
                          before["body"], before["title"])
        snippet.revs = before["revs"]
        store.put(snippet)

    def undo(self, store, count):
        """Pop up to `count` entries; returns the number actually applied."""
        applied = 0
        while applied < count and self.entries:
            entry = self.entries.pop()
            self.restore(store, entry)
            applied += 1
        return applied
