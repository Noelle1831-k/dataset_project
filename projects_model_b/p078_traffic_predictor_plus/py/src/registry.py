"""Indexed segment repository with aggregate counters."""

from lexer import ProtocolError


class Repository:
    """Dictionary-backed storage plus deterministic aggregate helpers."""

    def __init__(self):
        self.segments = {}
        self.next_seq = 0

    def allocate_seq(self):
        """Return the next registration ordinal."""
        value = self.next_seq
        self.next_seq += 1
        return value

    def add(self, segment):
        """Insert a new segment, rejecting duplicate identifiers."""
        if segment.sid in self.segments:
            raise ProtocolError("DUPLICATE")
        self.segments[segment.sid] = segment

    def get(self, sid):
        """Look up a segment or raise a stable not-found error."""
        if sid not in self.segments:
            raise ProtocolError("NOT_FOUND")
        return self.segments[sid]

    def drop(self, sid):
        """Remove an existing segment by identifier."""
        if sid not in self.segments:
            raise ProtocolError("NOT_FOUND")
        del self.segments[sid]

    def restore(self, segment):
        """Reinsert a previously captured segment without changing counters."""
        self.segments[segment.sid] = segment

    def values(self):
        """Expose entity values in identifier order."""
        return [self.segments[key] for key in sorted(self.segments)]

    def count(self):
        """Number of registered segments."""
        return len(self.segments)

    def total_volume(self):
        """Sum current volumes across the network."""
        total = 0
        for segment in self.segments.values():
            total += segment.volume_vph
        return total

    def total_capacity(self):
        """Sum hourly capacities across the network."""
        total = 0
        for segment in self.segments.values():
            total += segment.capacity_vph
        return total

    def open_count(self):
        """Count segments whose status is open."""
        total = 0
        for segment in self.segments.values():
            if segment.status == 0:
                total += 1
        return total
