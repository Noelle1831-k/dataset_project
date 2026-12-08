"""Per-quest checkpoint journal and deterministic rollback replay."""

from domain import DomainError, Quest


class JournalLog:
    """Stores immutable quest checkpoints keyed by quest id."""

    def __init__(self):
        self._histories = {}

    def record(self, quest):
        """Append one accepted state to the quest's linear history."""
        history = self._histories.setdefault(quest.id, [])
        history.append(quest)

    def history_size(self, quest_id):
        """Number of retained checkpoints for a quest."""
        return len(self._histories.get(quest_id, []))

    def rollback(self, quest_id, steps):
        """Drop N checkpoints and return the checkpoint now at the tail."""
        history = self._histories.get(quest_id)
        if history is None or steps <= 0:
            raise DomainError("HISTORY")
        if steps >= len(history):
            raise DomainError("HISTORY")
        del history[-steps:]
        restored = history[-1]
        return Quest(
            restored.id,
            restored.name,
            restored.category,
            restored.difficulty,
            restored.objectives,
            restored.done,
            restored.status,
            restored.tags,
        )

    def checkpoint_ids(self):
        """Expose quest ids with at least one recorded checkpoint."""
        return [key for key, values in self._histories.items() if values]
