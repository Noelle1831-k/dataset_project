"""Undo journal: snapshots of placement state and reverse replay."""
from domain import EngineError


class JournalLog:
    """Stores detached pre-mutation snapshots for each canvas."""

    def record(self, canvas):
        """Record the current placements immediately before a mutation."""
        snapshot = []
        for image_id in sorted(canvas.placements):
            snapshot.append(canvas.placements[image_id].clone())
        canvas.history.append(snapshot)

    def depth(self, canvas):
        """Return the number of available rollback steps."""
        return len(canvas.history)

    def rollback(self, canvas, steps):
        """Restore the state before the N-th latest mutation and replay."""
        if steps == 0:
            raise EngineError("ARG")
        if steps > len(canvas.history):
            raise EngineError("STATE")
        chosen = canvas.history[-steps]
        restored = {}
        for placement in chosen:
            restored[placement.image_id] = placement.clone()
        canvas.placements = restored
        del canvas.history[-steps:]
        return len(restored)
