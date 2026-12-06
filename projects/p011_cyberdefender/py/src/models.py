"""Data model for CyberDefender threat events."""


class Event:
    """A monitored security event."""

    __slots__ = ("eid", "src", "sev", "conf", "count", "tags")

    def __init__(self, eid, src, sev, conf):
        self.eid = eid
        self.src = src
        self.sev = sev
        self.conf = conf
        self.count = 1
        self.tags = []

    def copy(self):
        clone = Event(self.eid, self.src, self.sev, self.conf)
        clone.count = self.count
        clone.tags = list(self.tags)
        return clone

    def bump(self):
        if self.count < 9:
            self.count += 1
        return self.count


class Store:
    """Holds events plus bounded undo history."""

    __slots__ = ("events", "order", "history", "cap", "limit")

    def __init__(self):
        self.events = {}
        self.order = []
        self.history = []
        self.cap = 32
        self.limit = 400

    def get(self, eid):
        return self.events.get(eid)

    def add(self, ev):
        self.events[ev.eid] = ev
        self.order.append(ev.eid)

    def remove(self, eid):
        if eid in self.events:
            del self.events[eid]
        for i in range(len(self.order)):
            if self.order[i] == eid:
                del self.order[i]
                break

    def total(self):
        return len(self.order)

    def snapshot(self):
        snap = {}
        for eid in self.order:
            snap[eid] = self.events[eid].copy()
        if len(self.history) >= self.cap:
            self.history.pop(0)
        self.history.append((snap, list(self.order)))

    def restore(self):
        if not self.history:
            return None
        snap, order = self.history.pop()
        self.events = snap
        self.order = order
        return len(order)
