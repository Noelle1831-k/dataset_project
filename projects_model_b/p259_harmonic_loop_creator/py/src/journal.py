"""Per-loop transaction snapshots used for deterministic replay."""
import copy
from lexer import InputError


class JournalLog:
    """Append-only snapshot stacks, one stack per loop."""

    def __init__(self):
        self._stacks = {}

    def record(self, loop):
        stack = self._stacks.setdefault(loop["id"], [])
        stack.append(copy.deepcopy(loop))

    def depth(self, loop_id):
        return len(self._stacks.get(loop_id, ()))

    def rollback(self, loop_id, steps):
        """Pop a suffix of snapshots and return the oldest restored state."""
        stack = self._stacks.get(loop_id)
        if not stack:
            raise InputError("ERR EMPTY")
        if steps > len(stack):
            raise InputError("ERR RANGE")
        snapshot = stack[-steps]
        del stack[-steps:]
        return snapshot

    def clear(self, loop_id):
        """Discard history if an owner explicitly retires a loop."""
        self._stacks.pop(loop_id, None)
