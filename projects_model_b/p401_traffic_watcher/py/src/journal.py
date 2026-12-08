"""Mutation journal with snapshot retention and inverse replay."""
from dataclasses import dataclass
from typing import Optional

from domain import Segment


class JournalError(Exception):
    """Rollback refusal carrying a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass(frozen=True)
class Change:
    kind: str
    before: Optional[Segment]


class Journal:
    """A last-in-first-out record of successful state mutations."""

    def __init__(self):
        self._entries = []

    def record(self, kind, before):
        self._entries.append(Change(kind, before))

    def depth(self):
        return len(self._entries)

    def take_last(self, steps):
        if steps < 1 or steps > len(self._entries):
            raise JournalError("ARG")
        taken = []
        for _ in range(steps):
            taken.append(self._entries.pop())
        return taken

    def replay(self, registry, steps):
        """Undo newest changes first; return (applied, remaining depth)."""
        if not self._entries:
            raise JournalError("EMPTY")
        taken = self.take_last(steps)
        for change in taken:
            if change.kind == "REGISTER":
                registry.remove(change.before.id)
            elif change.kind in ("UPDATE", "REMOVE"):
                registry.restore(change.before)
            else:
                raise JournalError("SYNTAX")
        return len(taken), len(self._entries)
