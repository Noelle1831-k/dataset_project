"""Transactional history and reversible quest mutations."""
from dataclasses import dataclass
from typing import Optional
from domain import Quest, clone_quest


@dataclass
class JournalEntry:
    """One reversible mutation: ADD, DELETE, or MODIFY."""

    kind: str
    qid: str
    prior: Optional[Quest] = None


class JournalLog:
    """Append-only action log whose revision equals its action count."""

    def __init__(self):
        self._entries = []

    def revision(self):
        """Return the current number of retained mutations."""
        return len(self._entries)

    def record_add(self, qid):
        """Record that a new quest was inserted."""
        self._entries.append(JournalEntry("ADD", qid, None))

    def record_delete(self, quest):
        """Record a removed quest so it can be restored."""
        self._entries.append(JournalEntry("DELETE", quest.qid, clone_quest(quest)))

    def record_modify(self, quest):
        """Record the pre-update value of a modified quest."""
        self._entries.append(JournalEntry("MODIFY", quest.qid, clone_quest(quest)))

    def rollback(self, steps, repository):
        """Undo up to steps actions, returning the number actually reversed."""
        restored = min(steps, len(self._entries))
        for _ in range(restored):
            entry = self._entries.pop()
            if entry.kind == "ADD":
                repository.remove(entry.qid)
            elif entry.kind == "DELETE":
                repository.add(clone_quest(entry.prior))
            else:
                repository.replace(clone_quest(entry.prior))
        return restored
