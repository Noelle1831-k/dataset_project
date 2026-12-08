"""Bounded transaction journal for reversible image edits."""

from domain import clone_image

MAX_DEPTH = 64


class JournalLog:
    """Per-image snapshot stack with deterministic rollback semantics."""

    def __init__(self):
        self.stacks = {}

    def depth(self, image_id):
        """Count available snapshots for one image."""
        return len(self.stacks.get(image_id, []))

    def record(self, image):
        """Push the pre-mutation state and keep the newest 64 entries."""
        stack = self.stacks.setdefault(image.id, [])
        stack.append(clone_image(image))
        if len(stack) > MAX_DEPTH:
            del stack[0]

    def take(self, image_id, steps):
        """Pop a historical snapshot, or return None if unavailable."""
        stack = self.stacks.get(image_id)
        if stack is None or steps < 1 or steps > len(stack):
            return None
        snapshot = stack[-steps]
        del stack[-steps:]
        return snapshot

    def discard(self, image_id):
        """Drop history for an image that no longer exists."""
        self.stacks.pop(image_id, None)
