"""Bounded snapshot journal supporting deterministic multi-step rollback."""
MAX_FRAMES = 64


class Journal:
    """Stores the pre-operation snapshot for each successful mutation."""
    def __init__(self, limit=MAX_FRAMES):
        self.limit = limit
        self.frames = []

    def record(self, label, registry, before=None):
        """Append a frame and evict the oldest entry beyond the fixed capacity."""
        snapshot = registry.snapshot() if before is None else before
        self.frames.append({"label": label, "before": snapshot})
        if len(self.frames) > self.limit:
            self.frames.pop(0)

    def size(self):
        return len(self.frames)

    def rollback(self, registry, steps):
        """Restore the state before each of the last `steps` mutations."""
        if steps < 1 or steps > len(self.frames):
            return None
        target = self.frames[-steps]["before"]
        for _ in range(steps):
            self.frames.pop()
        registry.restore(target)
        return len(registry.all())

    def last_label(self):
        if not self.frames:
            return ""
        return self.frames[-1]["label"]
