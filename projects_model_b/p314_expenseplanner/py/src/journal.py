"""Undo journal storing inverse mutations for deterministic replay."""


class JournalLog:
    """A last-in-first-out log of complete inverse operations."""

    def __init__(self):
        self.entries = []
        self.rollbacks = 0

    def record_budget(self, period, had_value, previous):
        """Remember whether a budget existed and its old limit."""
        self.entries.append(("BUDGET", period, had_value, previous))

    def record_add(self, expense):
        """An ADD is undone by dropping the same id."""
        self.entries.append(("ADD", expense, None, None))

    def record_update(self, old_expense):
        """An UPDATE is undone by restoring the complete old entity."""
        self.entries.append(("UPDATE", old_expense, None, None))

    def record_remove(self, old_expense):
        """A REMOVE is undone by reinserting the complete old entity."""
        self.entries.append(("REMOVE", old_expense, None, None))

    def rollback(self, registry, steps):
        """Replay up to steps inverse actions, newest first."""
        lines = []
        actual = 0
        while self.entries and actual < steps:
            kind, payload, had_value, previous = self.entries.pop()
            if kind == "BUDGET":
                if had_value:
                    registry.set_budget(payload, previous)
                else:
                    registry.clear_budget(payload)
                key = payload
            elif kind == "ADD":
                registry.drop(payload.ident)
                key = payload.ident
            elif kind == "UPDATE" or kind == "REMOVE":
                registry.put(payload)
                key = payload.ident
            else:
                continue
            lines.append("UNDO {} {}".format(kind, key))
            actual += 1
        self.rollbacks += 1
        lines.append("OK ROLLBACK {}".format(actual))
        return lines

    def depth(self):
        """Expose the current undo depth."""
        return len(self.entries)
