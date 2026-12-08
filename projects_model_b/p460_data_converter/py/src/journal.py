"""Mutation journal with inverse-operation rollback."""
CREATE = "create"
APPEND = "append"


class Journal:
    """Append-only transaction history supporting LIFO undo."""

    def __init__(self):
        self.entries = []

    def record(self, kind, ident):
        """Record one successful mutation by its inverse category."""
        self.entries.append((kind, ident))

    def empty(self):
        """Report whether any rollback material remains."""
        return len(self.entries) == 0

    def rollback(self, registry, steps):
        """Undo up to `steps` mutations and return the restored count."""
        restored = 0
        while restored < steps and self.entries:
            kind, ident = self.entries.pop()
            if kind == APPEND:
                dataset = registry.get(ident)
                if dataset is not None and dataset.rows:
                    dataset.rows.pop()
            else:
                registry.remove(ident)
            restored += 1
        return restored
