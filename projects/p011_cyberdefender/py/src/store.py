"""In-memory event store and bounded history containers."""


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
    """Ordered event table plus a bounded undo stack."""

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
