"""Undo stack: inverse operations are recorded and replayed newest first."""

HISTORY_LIMIT = 200


def make_set(ident, value):
    """Inverse entry that restores one id to a previous value."""
    return ("SET", ident, value)


def make_del(ident):
    """Inverse entry that removes an id that did not exist before."""
    return ("DEL", ident)


class History:
    """Bounded stack of inverse-operation lists."""

    def __init__(self, limit=HISTORY_LIMIT):
        self.limit = limit
        self.frames = []

    def depth(self):
        return len(self.frames)

    def push(self, inverse_ops):
        if not inverse_ops:
            return
        self.frames.append(list(inverse_ops))
        while len(self.frames) > self.limit:
            del self.frames[0]

    def pop(self):
        if not self.frames:
            return None
        return self.frames.pop()

    def clear(self):
        self.frames = []

    def replay(self, dataset, frame):
        """Apply inverse ops in reverse order so a batch unwinds exactly."""
        index = len(frame) - 1
        while index >= 0:
            op = frame[index]
            if op[0] == "SET":
                dataset.raw_put(op[1], op[2])
            else:
                dataset.raw_remove(op[1])
            index -= 1
        dataset.touch()

    def undo(self, dataset):
        """Return the number of restored records, or None when nothing to undo."""
        frame = self.pop()
        if frame is None:
            return None
        self.replay(dataset, frame)
        return len(frame)
