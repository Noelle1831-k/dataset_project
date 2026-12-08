"""Per-panel undo journal backed by bounded snapshot stacks."""
from collections import deque

from domain import DomainError, JOURNAL_DEPTH


class JournalLog:
    """Records pre-mutation panel snapshots and replays them on rollback."""

    def __init__(self, depth=JOURNAL_DEPTH):
        self.depth = depth
        self.stacks = {}

    def record(self, panel):
        """Push a detached copy before a mutation; drop the oldest if full."""
        stack = self.stacks.get(panel.name)
        if stack is None:
            stack = deque(maxlen=self.depth)
            self.stacks[panel.name] = stack
        stack.append(panel.copy())

    def levels(self, name):
        stack = self.stacks.get(name)
        return len(stack) if stack is not None else 0

    def rollback(self, panel, steps):
        """Restore `steps` prior snapshots, newest first."""
        depth = self.levels(panel.name)
        if steps < 1 or steps > depth:
            raise DomainError("NO_HISTORY")
        restored = None
        stack = self.stacks[panel.name]
        for _ in range(steps):
            restored = stack.pop()
        next_slot, placements = restored
        panel.next_slot = next_slot
        panel.placements = list(placements)
        return steps
