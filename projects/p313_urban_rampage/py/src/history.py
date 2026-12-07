"""Undo stack: action recording plus inverse state replay."""

UNDO_MAX = 64


class Entry(object):
    """One reversible mutation: creation or field update."""

    __slots__ = ("kind", "snap")

    def __init__(self, kind, snap):
        self.kind = kind
        self.snap = snap


class History(object):
    """LIFO stack of reversible mutations with bounded depth."""

    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def record_create(self, snap):
        self.entries.append(Entry("create", snap))
        if len(self.entries) > UNDO_MAX:
            del self.entries[0]

    def record_update(self, snap):
        self.entries.append(Entry("update", snap))
        if len(self.entries) > UNDO_MAX:
            del self.entries[0]

    def peek_kind(self, back):
        idx = len(self.entries) - back
        if idx < 0:
            return None
        return self.entries[idx].kind

    def undo(self, count, world):
        """Replay `count` inverses; returns the number actually applied."""
        applied = 0
        while applied < count and len(self.entries) > 0:
            entry = self.entries.pop()
            if entry.kind == "create":
                did = entry.snap[0]
                if did in world.districts:
                    del world.districts[did]
            else:
                node = world.find(entry.snap[0])
                if node is not None:
                    node.restore(entry.snap)
            applied += 1
            world.tick -= 1
        return applied
