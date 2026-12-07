"""Bounded per-layout snapshot journal that drives deterministic rollback."""

DEPTH_CAP = 64


class JournalLog:
    """Stores pre-mutation frame tables in a per-layout stack."""

    def __init__(self, cap=DEPTH_CAP):
        self._stacks = {}
        self.cap = cap
        self.reverted = 0

    def record(self, layout_id, kind, frames):
        """Push a detached pre-state for the named mutation kind."""
        stack = self._stacks.setdefault(layout_id, [])
        stack.append((kind, frames))
        if len(stack) > self.cap:
            stack.pop(0)
        return len(stack)

    def undo(self, layout_id):
        """Pop the newest snapshot, or None when the stack is empty."""
        stack = self._stacks.get(layout_id)
        if not stack:
            return None
        kind, frames = stack.pop()
        self.reverted += 1
        return (kind, frames)

    def depth(self, layout_id):
        """Number of snapshots currently retained for a layout."""
        stack = self._stacks.get(layout_id)
        return 0 if not stack else len(stack)

    def last_kind(self, layout_id):
        """Name of the newest recorded mutation, or None."""
        stack = self._stacks.get(layout_id)
        if not stack:
            return None
        return stack[-1][0]

    def forget(self, layout_id):
        """Drop every snapshot for a layout, used when a canvas is redefined."""
        self._stacks.pop(layout_id, None)
