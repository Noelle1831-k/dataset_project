"""Per-experiment snapshot stacks for deterministic rollback replay."""
from dataclasses import replace


class JournalLog:
    """Bounded mutation history; each rollback consumes one snapshot."""
    HISTORY_LIMIT = 128

    def __init__(self):
        self._stacks = {}

    def record(self, experiment):
        stack = self._stacks.setdefault(experiment.ident, [])
        if len(stack) >= self.HISTORY_LIMIT:
            return False
        stack.append(replace(experiment))
        return True

    def restore(self, ident):
        stack = self._stacks.get(ident)
        if not stack:
            return None
        return stack.pop()

    def depth(self, ident):
        return len(self._stacks.get(ident, []))
