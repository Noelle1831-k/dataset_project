"""Indexed segment repository with aggregate counters."""


class Repository:
    """Identifier-indexed store that always exposes a sorted stable view."""

    def __init__(self):
        self.items = {}
        self.rev = 0

    def get(self, sid):
        return self.items.get(sid)

    def has(self, sid):
        return sid in self.items

    def put(self, seg):
        self.items[seg.sid] = seg

    def drop(self, sid):
        if sid not in self.items:
            return False
        del self.items[sid]
        return True

    def count(self):
        return len(self.items)

    def ids(self):
        return sorted(self.items.keys())

    def ordered(self):
        """Registry view ordered by identifier, the canonical scan order."""
        return [self.items[sid] for sid in self.ids()]

    def bump(self):
        self.rev += 1
        return self.rev

    def snapshot(self):
        """Detached (rev, segments) pair suitable for journal storage."""
        return (self.rev, [self.items[sid].copy() for sid in self.ids()])

    def restore(self, snap):
        """Replace live state with a previously recorded snapshot."""
        rev, segs = snap
        self.rev = rev
        self.items = {}
        for seg in segs:
            self.items[seg.sid] = seg.copy()

    def total_length(self):
        total = 0
        for seg in self.items.values():
            total += seg.length
        return total
