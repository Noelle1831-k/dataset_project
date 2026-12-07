"""Transaction snapshots and deterministic rollback replay."""

import copy


class JournalError(Exception):
    """Rollback failure with a stable ERR code."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail


class Journal:
    """Bounded-history snapshot log written before every mutation."""

    def __init__(self, limit=4096):
        self.limit = limit
        self.entries = []

    def clear(self):
        """Drop all history, used by INIT."""
        self.entries = []

    def record(self, label, state, items):
        """Capture a deep copy of the pre-mutation world."""
        self.entries.append(
            {"label": label, "state": copy.deepcopy(state), "items": copy.deepcopy(items)}
        )
        while len(self.entries) > self.limit:
            del self.entries[0]

    def depth(self):
        """Number of available rollback checkpoints."""
        return len(self.entries)

    def rollback(self, count):
        """Restore the world as it was `count` mutations ago."""
        if count < 1:
            raise JournalError("ARG", str(count))
        if count > len(self.entries):
            raise JournalError("EMPTY", str(count))
        snap = self.entries[-count]
        del self.entries[-count:]
        state = copy.deepcopy(snap["state"])
        items = [copy.deepcopy(st) for st in snap["items"]]
        return state, items, snap["label"]
