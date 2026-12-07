"""Undo stack: every mutation records the inverse state it replaced."""


class History:
    """Append-only log of applied state transitions with rollback data."""

    def __init__(self):
        self.entries = []
        self.seq = 0

    def record(self, kind, name, existed, previous):
        """Capture the pre-state of a variable before a command mutates it."""
        self.seq += 1
        entry = {
            "seq": self.seq,
            "kind": kind,
            "name": name,
            "existed": existed,
            "prev": previous if previous is not None else 0,
            "text": "",
        }
        self.entries.append(entry)
        return entry

    def annotate(self, text):
        """Attach the human readable detail to the entry just recorded."""
        if not self.entries:
            return False
        self.entries[-1]["text"] = text
        return True

    def size(self):
        return len(self.entries)

    def tail(self, limit):
        """Last `limit` entries, oldest first; a non-positive limit is empty."""
        total = len(self.entries)
        if total == 0 or limit <= 0:
            return []
        start = total - limit
        if start < 0:
            start = 0
        return self.entries[start:]

    def pop(self):
        if not self.entries:
            return None
        return self.entries.pop()

    def undo(self, store):
        """Replay the inverse of the newest entry. Returns (ok, kind, name)."""
        entry = self.pop()
        if entry is None:
            return (False, "", "")
        if entry["existed"]:
            store.put(entry["name"], entry["prev"])
        else:
            store.remove(entry["name"])
        return (True, entry["kind"], entry["name"])
