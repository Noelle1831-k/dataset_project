"""Append-only checkpoint journal and deterministic snapshot replay."""


class JournalLog:
    """Keep detached registry images under monotonic S-number labels."""

    def __init__(self):
        self._frames = []
        self._next = 1

    def capture(self, state):
        """Append a state image and return the new checkpoint identifier."""
        label = f"S{self._next}"
        self._next += 1
        self._frames.append({"label": label, "state": state})
        return label

    def restore(self, label):
        """Find a checkpoint image without exposing mutable internals."""
        for frame in self._frames:
            if frame["label"] == label:
                return frame["state"]
        return None

    def size(self):
        """Report how many checkpoints are currently retained."""
        return len(self._frames)

    def labels(self):
        """List checkpoint identifiers in creation order."""
        return [frame["label"] for frame in self._frames]
