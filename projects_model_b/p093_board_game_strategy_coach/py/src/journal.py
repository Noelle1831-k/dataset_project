"""Mutation journal and deterministic inverse replay."""

MAX_RECORDS = 1000


class Journal:
    """Chronological records with enough data to restore prior state."""

    def __init__(self):
        self.records = []

    def clear(self):
        """Reset the transaction history."""
        self.records = []

    def log(self, kind, before, after):
        """Append a mutation record, bounding retained history."""
        if len(self.records) >= MAX_RECORDS:
            self.records.pop(0)
        self.records.append((kind, before, after))

    def depth(self):
        """Return the number of replayable mutations."""
        return len(self.records)

    def rollback(self, registry, steps):
        """Inverse up to `steps` records and return the restored count."""
        restored = 0
        while restored < steps and self.records:
            kind, before, after = self.records.pop()
            if kind == "REGISTER":
                registry.remove(after.ident)
            elif kind == "UPDATE":
                registry.put(before)
            else:
                registry.put(before)
            restored += 1
        return restored
