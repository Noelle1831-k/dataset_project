"""Mutation journal and exact snapshot rollback."""
from dataclasses import dataclass
from domain import clone_learner


@dataclass
class JournalEntry:
    """One atomic mutation snapshot."""
    action: str
    learner_id: str
    before: object


class JournalLog:
    """Append-only undo trail of pre-mutation learner snapshots."""

    def __init__(self):
        self._entries = []

    def record(self, action, learner_id, before):
        """Append a pre-mutation snapshot."""
        self._entries.append(JournalEntry(
            action=action,
            learner_id=learner_id,
            before=clone_learner(before),
        ))

    def depth(self):
        """Return the number of replayable mutations."""
        return len(self._entries)

    def replay(self, registry, steps):
        """Restore the most recent snapshots and return restored count."""
        restored = 0
        while restored < steps and self._entries:
            entry = self._entries.pop()
            if entry.before is None:
                if registry.contains(entry.learner_id):
                    registry.remove(entry.learner_id)
            else:
                registry.replace(clone_learner(entry.before))
            restored += 1
        return restored
