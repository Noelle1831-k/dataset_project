"""Mutation snapshots and deterministic rollback replay."""


class JournalLog:
    """A bounded sequence of pre-mutation registry states."""

    def __init__(self, limit=1200):
        self.frames = []
        self.limit = limit

    def record(self, repository):
        """Store the current state before a successful mutation."""
        self.frames.append(repository.snapshot())
        if len(self.frames) > self.limit:
            del self.frames[0]

    def depth(self):
        """Return the number of undoable mutations."""
        return len(self.frames)

    def rollback(self, repository, requested):
        """Restore before the last N operations and clamp impossible requests."""
        if requested <= 0 or not self.frames:
            return 0, self.depth()
        applied = min(requested, len(self.frames))
        keep = len(self.frames) - applied
        repository.restore(self.frames[keep])
        del self.frames[keep:]
        return applied, len(self.frames)

    def clear(self):
        """Forget history after a terminal reset, if one is requested."""
        self.frames = []
