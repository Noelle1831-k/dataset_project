"""Undo stack that stores inverse operations and replays them exactly."""

from store import Character


class History:
    """Bounded action log supporting single-step rollback of each mutation."""

    __slots__ = ("frames", "depth")

    def __init__(self):
        self.frames = []
        self.depth = 0

    def clear(self):
        """Drop every recorded frame, used by INIT."""
        self.frames = []
        self.depth = 0
        return self

    def push(self, frame):
        """Record one mutation descriptor tuple."""
        self.frames.append(frame)
        self.depth = len(self.frames)
        return self.depth

    def empty(self):
        """True when there is nothing left to revert."""
        return len(self.frames) == 0

    def pop(self):
        """Remove and return the most recent frame or None."""
        if self.empty():
            return None
        frame = self.frames.pop()
        self.depth = len(self.frames)
        return frame

    def undo(self, store):
        """Apply the inverse of the last frame; returns the op name."""
        frame = self.pop()
        if frame is None:
            return None
        op = frame[0]
        cid = frame[1]
        extra = frame[2]
        if op == "CREATE":
            store.remove(cid)
            return op
        if op == "DEL":
            pos = extra[0]
            snap = extra[1]
            ch = Character(snap[0], snap[1], snap[2], snap[3])
            ch.restore(snap)
            store.insert_at(pos, ch)
            return op
        ch = store.lookup(cid)
        if ch is None:
            return op
        if op == "SET":
            attr = extra[0]
            setattr(ch, attr, extra[1])
            return op
        if op == "EQUIP":
            item = extra
            for i in range(len(ch.equipped)):
                if ch.equipped[i] == item:
                    del ch.equipped[i]
                    break
            return op
        if op == "LEVELUP":
            n = extra
            ch.level = ch.level - n
            store.points = store.points + n * 3
            return op
        return op
