"""Append-only journal of mutations with snapshot-based replay support."""


class Event:
    """A single mutation plus the patient snapshot captured just before it."""

    __slots__ = ("seq", "pid", "kind", "prev", "slot")

    def __init__(self, seq, pid, kind, prev, slot):
        self.seq = seq
        self.pid = pid
        self.kind = kind
        self.prev = prev
        self.slot = slot

    def summary(self):
        return "seq=%d pid=%s kind=%s dropped=%s" % (
            self.seq, self.pid, self.kind, "yes" if self.prev is None else "no",
        )


class JournalLog:
    """Keeps the live event tail; reverted events move to a cold archive."""

    def __init__(self):
        self.events = []
        self.archived = []
        self.next_seq = 1

    def record(self, pid, kind, prev, slot=-1):
        """Append one event capturing the pre-mutation snapshot."""
        event = Event(self.next_seq, pid, kind, prev, slot)
        self.next_seq += 1
        self.events.append(event)
        return event

    def size(self):
        return len(self.events)

    def archived_count(self):
        return len(self.archived)

    def last_for(self, pid, steps):
        """Return the newest `steps` events belonging to one patient."""
        picked = []
        for event in reversed(self.events):
            if event.pid == pid:
                picked.append(event)
                if len(picked) == steps:
                    break
        picked.reverse()
        return picked

    def last_global(self, steps):
        count = steps if steps <= len(self.events) else len(self.events)
        return self.events[len(self.events) - count:] if count else []

    def drop(self, events):
        """Remove a batch of events from the live tail and archive them."""
        doomed = {id(event): event for event in events}
        kept = [event for event in self.events if id(event) not in doomed]
        for event in events:
            self.archived.append(event)
        self.events = kept
        return len(events)

    def count_for(self, pid):
        total = 0
        for event in self.events:
            if event.pid == pid:
                total += 1
        return total

    def kind_counts(self):
        counts = {}
        for event in self.events:
            counts[event.kind] = counts.get(event.kind, 0) + 1
        return counts

    def is_empty(self):
        return not self.events

    def tail_span(self):
        if not self.events:
            return (0, 0)
        return (self.events[0].seq, self.events[-1].seq)
