"""Snapshot based undo stack recording every reversible state transition."""

from store import alive_targets, restore, snapshot

MAX_HISTORY = 64


class Journal:
    """LIFO journal; each frame pairs a command verb with a full snapshot."""

    def __init__(self):
        self.frames = []

    def record(self, mission, verb):
        """Capture the pre-mutation state. Oldest frames fall off the tail."""
        self.frames.append((verb, snapshot(mission)))
        if len(self.frames) > MAX_HISTORY:
            del self.frames[0]

    def depth(self):
        return len(self.frames)

    def rollback(self, mission):
        """Pop one frame and replay it; returns the verb or None when empty."""
        if len(self.frames) == 0:
            return None
        verb, snap = self.frames.pop()
        restore(mission, snap)
        return verb


def undo_line(mission, verb):
    return "OK UNDO cmd=%s pos=%d energy=%d score=%d targets=%d" % (
        verb, mission.pos, mission.energy, mission.score,
        len(alive_targets(mission)))


def history_line(journal):
    return "OK HISTORY depth=%d cap=%d" % (journal.depth(), MAX_HISTORY)
