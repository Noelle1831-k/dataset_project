"""Bounded undo stack storing full pre-mutation city snapshots."""
from store import clone_city, restore_city

MAX_HISTORY = 100


class History:
    def __init__(self):
        self.frames = []

    def clear(self):
        self.frames = []

    def depth(self):
        return len(self.frames)

    def record(self, city):
        """Push a snapshot, evicting the oldest frame past the depth cap."""
        self.frames.append(clone_city(city))
        if len(self.frames) > MAX_HISTORY:
            trimmed = []
            index = 0
            for frame in self.frames:
                if index > 0:
                    trimmed.append(frame)
                index = index + 1
            self.frames = trimmed

    def rollback(self, city):
        """Restore the most recent snapshot; returns True when one existed."""
        if len(self.frames) == 0:
            return False
        snapshot = self.frames.pop()
        restore_city(city, snapshot)
        return True


def make_history():
    return History()


def push_mutation(history, city):
    """Guard helper used by the dispatcher before any state-changing verb."""
    history.record(city)
    return history.depth()
