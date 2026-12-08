"""Per-strategy snapshot journal used for deterministic rollback."""


class JournalLog:
    """Stores the initial state plus one checkpoint after every move."""

    def __init__(self):
        self._stacks = {}

    def reset(self, ident, snapshot):
        self._stacks[ident] = [snapshot]

    def record(self, ident, snapshot):
        stack = self._stacks.get(ident)
        if stack is None:
            self._stacks[ident] = [snapshot]
        else:
            stack.append(snapshot)

    def depth(self, ident):
        return len(self._stacks.get(ident, [])) - 1

    def undo(self, ident, count):
        stack = self._stacks[ident]
        for _ in range(count):
            stack.pop()
        return stack[-1]
