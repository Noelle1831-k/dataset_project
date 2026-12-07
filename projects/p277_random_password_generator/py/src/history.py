"""Bounded undo stack holding the profile state before each mutation."""

MAX_HISTORY = 64


class Snapshot:
    """A prior profile value, or an explicit tombstone for a new name."""

    def __init__(self, action, name, before):
        self.action = action
        self.name = name
        self.before = None if before is None else before.copy()


class History:
    """Records successful profile transitions and replays their inverse."""

    def __init__(self):
        self.items = []

    def record(self, action, name, before):
        self.items.append(Snapshot(action, name, before))
        if len(self.items) > MAX_HISTORY:
            del self.items[0]

    def depth(self):
        return len(self.items)

    def undo(self, store):
        if len(self.items) == 0:
            return None
        snapshot = self.items.pop()
        if snapshot.before is None:
            store.remove(snapshot.name)
        else:
            store.upsert(snapshot.before)
        return snapshot
