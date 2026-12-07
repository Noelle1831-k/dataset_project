"""LIFO transaction journal and rollback replay."""
class Journal:
    """Stores complete pre-mutation snapshots."""
    def __init__(self):
        self.snapshots = []

    def record(self, registry):
        """Record state before a mutation."""
        self.snapshots.append(registry.snapshot())

    def undo(self, registry, count):
        """Restore count snapshots in reverse order; False if impossible."""
        if count < 1 or count > len(self.snapshots):
            return False
        for _ in range(count):
            image = self.snapshots.pop()
            registry.restore(image)
        return True

    def depth(self):
        return len(self.snapshots)

    def clear(self):
        """Drop history after a full reset."""
        self.snapshots = []
