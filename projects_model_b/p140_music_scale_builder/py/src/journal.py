"""Per-scale snapshot journals and deterministic rollback replay."""


class JournalLog:
    """Stores detached pre-mutation snapshots for each scale."""

    __slots__ = ("histories", "records", "replays")

    def __init__(self):
        self.histories = {}
        self.records = 0
        self.replays = 0

    def record(self, sid, snapshot):
        """Push a pre-mutation snapshot; the caller owns its contents."""
        self.histories.setdefault(sid, []).append(list(snapshot))
        self.records += 1

    def depth(self, sid):
        """Return the number of undo frames for a scale."""
        return len(self.histories.get(sid, []))

    def rollback(self, scale):
        """Restore the latest snapshot and consume that frame."""
        frames = self.histories.get(scale.sid)
        if not frames:
            return None
        snapshot = frames.pop()
        scale.restore(snapshot)
        self.replays += 1
        return len(scale.pitches)

    def discard(self, sid):
        """Forget journal history when a scale is retired."""
        if sid in self.histories:
            self.histories[sid] = []

    def total_frames(self):
        """Aggregate retained undo frames across all scales."""
        total = 0
        for frames in self.histories.values():
            total += len(frames)
        return total
