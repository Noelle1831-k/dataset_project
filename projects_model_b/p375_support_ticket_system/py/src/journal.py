"""Reverse-operation journal used by ROLLBACK."""
from domain import copy_ticket


class JournalLog:
    def __init__(self):
        self._entries = []

    def record(self, action, ticket_id, before):
        self._entries.append((action, ticket_id, copy_ticket(before)))

    def size(self):
        return len(self._entries)

    def can_rewind(self, steps):
        return 0 < steps <= len(self._entries)

    def last_action(self):
        if not self._entries:
            return "NONE"
        return self._entries[-1][0]

    def rewind(self, steps):
        removed = []
        for _ in range(steps):
            removed.append(self._entries.pop())
        return removed

    def actions(self):
        return [entry[0] for entry in self._entries]

    def clear(self):
        self._entries.clear()
