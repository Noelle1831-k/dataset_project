"""In-memory motion-event store with stable identifier lookup."""


class Event:
    """A single motion interval on the video timeline."""

    __slots__ = ("ident", "start", "end", "score")

    def __init__(self, ident, start, end, score):
        self.ident = ident
        self.start = start
        self.end = end
        self.score = score

    def duration(self):
        """Duration in milliseconds; intervals are half-open."""
        return self.end - self.start

    def copy(self):
        """Return an independent event value for history snapshots."""
        return Event(self.ident, self.start, self.end, self.score)


class Store:
    """Primary event container indexed by integer event identifier."""

    def __init__(self):
        self.events = {}

    def count(self):
        return len(self.events)

    def get(self, ident):
        return self.events.get(ident)

    def contains(self, ident):
        return ident in self.events

    def add_event(self, event):
        if event.ident in self.events:
            return False
        self.events[event.ident] = event
        return True

    def replace_event(self, event):
        if event.ident not in self.events:
            return False
        self.events[event.ident] = event
        return True

    def remove_event(self, ident):
        if ident not in self.events:
            return False
        del self.events[ident]
        return True

    def all_events(self):
        """Return event values in identifier order for reproducible scans."""
        return [self.events[key] for key in sorted(self.events)]
