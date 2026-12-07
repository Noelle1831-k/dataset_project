"""Append-only mutation journal with inverse replay."""
from dataclasses import dataclass


@dataclass
class Entry:
    action: str
    payload: object


class JournalLog:
    """Stores just enough information to reverse each successful mutation."""

    def __init__(self):
        self.entries = []

    def record(self, action, payload):
        self.entries.append(Entry(action, payload))

    def depth(self):
        return len(self.entries)

    def rollback(self, registry, steps):
        """Undo the most recent entries in strict reverse order."""
        for _ in range(steps):
            entry = self.entries.pop()
            if entry.action == "account":
                registry.drop_account(entry.payload)
            elif entry.action == "record":
                registry.remove_transaction(entry.payload)
            elif entry.action == "update":
                txn_id, old_amount, old_category = entry.payload
                registry.revise_transaction(txn_id, old_amount, old_category)
            elif entry.action == "remove":
                registry.add_transaction(entry.payload)
        return len(self.entries)
