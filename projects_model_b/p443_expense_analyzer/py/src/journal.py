"""Inverse-operation transaction log with newest-first replay."""

from dataclasses import dataclass

from domain import build_expense, build_budget


@dataclass
class JournalEntry:
    """A compact before-image for one mutating command."""

    kind: str
    key: str
    had_prev: bool = False
    category: str = ""
    amount: int = 0
    limit: int = 0


class JournalLog:
    """Bounded history that can rewind a repository deterministically."""

    def __init__(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def record_register(self, ident):
        self.entries.append(JournalEntry("REGISTER", ident))

    def record_update(self, old_expense):
        self.entries.append(
            JournalEntry("UPDATE", old_expense.ident, True,
                         old_expense.category, old_expense.amount)
        )

    def record_remove(self, old_expense):
        self.entries.append(
            JournalEntry("REMOVE", old_expense.ident, True,
                         old_expense.category, old_expense.amount)
        )

    def record_budget(self, category, old_limit):
        self.entries.append(
            JournalEntry("BUDGET", category, old_limit >= 0,
                         limit=max(old_limit, 0))
        )

    def rewind(self, repository, steps):
        """Undo at most steps mutations, returning the actual count."""
        actual = min(steps, len(self.entries))
        remaining = actual
        while remaining > 0:
            entry = self.entries.pop()
            if entry.kind == "REGISTER":
                repository.delete_expense(entry.key)
            elif entry.kind == "UPDATE":
                repository.replace_expense(
                    build_expense(entry.key, entry.category, entry.amount)
                )
            elif entry.kind == "REMOVE":
                repository.replace_expense(
                    build_expense(entry.key, entry.category, entry.amount)
                )
            elif entry.kind == "BUDGET":
                if entry.had_prev:
                    repository.set_budget_raw(entry.key, entry.limit)
                else:
                    repository.clear_budget(entry.key)
            remaining -= 1
        return actual
