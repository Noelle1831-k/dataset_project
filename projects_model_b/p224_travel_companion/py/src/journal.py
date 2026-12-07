"""Transaction journal: snapshot recording and inverse replay."""

from domain import clone_trip


ADD = "ADD"
PATCH = "PATCH"
DEL = "DEL"


class JournalEntry:
    """One reversible mutation record."""

    __slots__ = ("kind", "trip_id", "before", "after")

    def __init__(self, kind, trip_id, before, after):
        self.kind = kind
        self.trip_id = trip_id
        self.before = before
        self.after = after


class JournalLog:
    """Append-only stack of reversible entries."""

    def __init__(self):
        self.entries = []

    def depth(self):
        """Current replayable depth."""
        return len(self.entries)

    def record_add(self, trip):
        """Journal a creation so rollback can delete it again."""
        self.entries.append(JournalEntry(ADD, trip.trip_id, None, clone_trip(trip)))

    def record_patch(self, before, after):
        """Journal a mutation with its pre-image."""
        self.entries.append(
            JournalEntry(PATCH, before.trip_id, clone_trip(before), clone_trip(after))
        )

    def record_del(self, trip):
        """Journal a removal with the evicted trip."""
        self.entries.append(JournalEntry(DEL, trip.trip_id, clone_trip(trip), None))

    def pop(self):
        """Pop the newest entry, or None when the log is empty."""
        if not self.entries:
            return None
        return self.entries.pop()

    def peek(self):
        """Newest entry without consuming it."""
        if not self.entries:
            return None
        return self.entries[-1]

    def clear(self):
        """Drop every recorded entry."""
        self.entries.clear()

    def kinds(self):
        """Compact audit string of recorded entry kinds."""
        return ",".join(entry.kind for entry in self.entries)
