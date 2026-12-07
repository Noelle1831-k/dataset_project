"""Bounded snapshot journal supporting deterministic rollback replay."""

JOURNAL_CAP = 8


class JournalLog:
    """Retains the most recent raster states for one photo."""

    def __init__(self, cap=JOURNAL_CAP):
        self.cap = cap
        self.states = []

    def push(self, photo):
        """Record a deep copy of the current raster state."""
        snapshot = {
            "colors": list(photo.colors),
            "masks": list(photo.masks),
            "version": photo.version,
        }
        self.states.append(snapshot)
        if len(self.states) > self.cap:
            del self.states[0]

    def depth(self):
        """Number of retained states, always at least one after LOAD."""
        return len(self.states)

    def rollback(self, photo, steps):
        """Restore the state `steps` mutations behind the newest snapshot."""
        if steps < 1:
            return False
        if steps >= len(self.states):
            return False
        target = self.states[len(self.states) - 1 - steps]
        photo.colors = list(target["colors"])
        photo.masks = list(target["masks"])
        photo.version = target["version"]
        del self.states[len(self.states) - steps:]
        return True
