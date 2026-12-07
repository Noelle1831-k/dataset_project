"""Undo journal holding before-images for every successful mutation."""

from domain import clone_layer


class JournalLog:
    """A linear stack of reversible mutation records."""

    def __init__(self):
        self.entries = []

    def record(self, action, layer_id, before):
        self.entries.append((action, layer_id, clone_layer(before) if before is not None else None))

    def depth(self):
        return len(self.entries)

    def rollback(self, registry, steps):
        """Undo up to `steps` records and report the number actually replayed."""
        if not self.entries:
            return None
        actual = min(steps, len(self.entries))
        replayed = 0
        while replayed < actual:
            action, layer_id, before = self.entries.pop()
            if action == "CREATE" or before is None:
                registry.remove(layer_id)
            else:
                registry.restore(clone_layer(before))
            replayed += 1
        return replayed
