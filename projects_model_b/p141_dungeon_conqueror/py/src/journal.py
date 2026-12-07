"""Snapshot journal: transactional history with bounded retention."""

import domain


class JournalLog:
    """Seq-indexed snapshots captured after every successful mutation."""

    def __init__(self):
        self.frames = {}
        self.seq = 0

    def reset(self, snapshot):
        """Start a fresh timeline anchored at sequence 0."""
        self.frames = {0: snapshot}
        self.seq = 0

    def bump(self, snapshot):
        """Append the post-mutation snapshot and advance the cursor."""
        self.seq += 1
        self.frames[self.seq] = snapshot
        self._trim()
        return self.seq

    def _trim(self):
        """Keep at most MAX_SNAPSHOTS frames, always preserving frame 0."""
        if len(self.frames) <= domain.MAX_SNAPSHOTS:
            return
        keys = sorted(self.frames.keys())
        for key in keys:
            if len(self.frames) <= domain.MAX_SNAPSHOTS:
                break
            if key == 0:
                continue
            del self.frames[key]

    def has(self, seq):
        """True when the requested frame is still retained."""
        return seq in self.frames

    def restore(self, seq):
        """Return the snapshot for seq and move the cursor there, or None."""
        if seq not in self.frames:
            return None
        self.seq = seq
        return self.frames[seq]

    def frames_last(self, limit=5):
        """Most recent retained sequence numbers, newest last."""
        keys = sorted(self.frames.keys())
        return keys[-limit:]

    def size(self):
        """Number of retained snapshots."""
        return len(self.frames)
