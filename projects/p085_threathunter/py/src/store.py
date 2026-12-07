"""Core event container: the single mutable store shared by all commands."""


class Event:
    """One detection event; id is unique inside the store."""

    __slots__ = ("eid", "host", "cat", "score", "ts")

    def __init__(self, eid, host, cat, score, ts):
        self.eid = eid
        self.host = host
        self.cat = cat
        self.score = score
        self.ts = ts

    def clone(self):
        return Event(self.eid, self.host, self.cat, self.score, self.ts)


class Store:
    """Dictionary-backed event table plus the undo journal."""

    def __init__(self):
        self.events = {}
        self.history = []
        self.revision = 0

    def reset(self):
        self.events = {}
        self.history = []
        self.revision = 0

    def contains(self, eid):
        return eid in self.events

    def get(self, eid):
        return self.events.get(eid)

    def add(self, event):
        self.events[event.eid] = event
        self.revision += 1

    def replace(self, event):
        self.events[event.eid] = event
        self.revision += 1

    def remove(self, eid):
        if eid not in self.events:
            return None
        return self.events.pop(eid)

    def size(self):
        return len(self.events)

    def ids(self):
        """All live ids in ascending numeric order."""
        ordered = list(self.events.keys())
        ordered.sort()
        return ordered

    def values(self):
        return [self.events[eid] for eid in self.ids()]


def new_store():
    return Store()
