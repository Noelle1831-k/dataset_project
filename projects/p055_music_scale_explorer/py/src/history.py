"""Bounded undo log storing inverse records for every mutation."""

HISTORY_LIMIT = 256


class History:
    """Stack of mutation records, oldest entries evicted first."""

    def __init__(self):
        self.records = []
        self.evicted = 0

    def depth(self):
        return len(self.records)

    def push(self, record):
        if record is None:
            return False
        if len(self.records) >= HISTORY_LIMIT:
            self.records.pop(0)
            self.evicted += 1
        self.records.append(record)
        return True

    def pop(self):
        if not self.records:
            return None
        return self.records.pop()

    def undo(self, store, steps):
        """Apply up to `steps` inverse operations; return applied count."""
        applied = 0
        while applied < steps:
            record = self.pop()
            if record is None:
                break
            kind = record["kind"]
            if kind == "add":
                store.remove(record["id"])
            elif kind == "del":
                store.restore(record["snapshot"])
            elif kind == "transpose":
                scale = store.get(record["id"])
                if scale is not None:
                    raw = scale.root - record["delta"]
                    scale.root = ((raw % 12) + 12) % 12
                    scale.rev += 1
            elif kind == "play":
                scale = store.get(record["id"])
                if scale is not None:
                    if scale.plays > 0:
                        scale.plays -= 1
                    scale.rev += 1
            applied += 1
        return applied
