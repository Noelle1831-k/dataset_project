"""Undo stack: records typed action frames and replays their inverse."""

from parser import CommandError

ADDITIVE = ["RESTAURANT", "DISH", "ORDER"]


class Frame:
    """One reversible action: the verb, the target id and a prior snapshot."""

    def __init__(self, kind, target, snapshot):
        self.kind = kind
        self.target = target
        self.snapshot = snapshot


class History:
    def __init__(self):
        self.frames = []

    def push(self, kind, target, snapshot):
        self.frames.append(Frame(kind, target, snapshot))
        return True

    def depth(self):
        return len(self.frames)

    def peek_kind(self):
        if len(self.frames) == 0:
            return "-"
        return self.frames[-1].kind

    def undo(self, store):
        """Pop one frame and restore the pre-action state; returns (kind, id)."""
        if len(self.frames) == 0:
            raise CommandError("EMPTY")
        frame = self.frames.pop()
        if frame.kind == "RESTAURANT":
            store.restaurants.pop(frame.target, None)
        elif frame.kind == "DISH":
            store.dishes.pop(frame.target, None)
        elif frame.kind == "ORDER":
            store.orders.pop(frame.target, None)
        else:
            if frame.snapshot is None or frame.target not in store.orders:
                raise CommandError("STATE")
            store.orders[frame.target] = frame.snapshot
        return frame.kind, frame.target
