"""Indexed scale repository with lookup and aggregate counters."""
from domain import Scale


class Registry:
    """In-memory aggregate store keyed by stable scale identifiers."""

    __slots__ = ("scales", "insertions")

    def __init__(self):
        self.scales = {}
        self.insertions = 0

    def add(self, scale):
        """Insert a new scale; callers check existence first."""
        if not isinstance(scale, Scale) or scale.sid in self.scales:
            return False
        self.scales[scale.sid] = scale
        self.insertions += 1
        return True

    def get(self, sid):
        """Look up one scale by identifier."""
        return self.scales.get(sid)

    def has(self, sid):
        """Return whether an identifier is currently registered."""
        return sid in self.scales

    def values(self):
        """Return all live scales as a list for deterministic scans."""
        return [self.scales[key] for key in self.scales]

    def count(self):
        """Count registered scales."""
        return len(self.scales)

    def pitch_total(self):
        """Aggregate pitch entries across the repository."""
        total = 0
        for scale in self.scales.values():
            total += len(scale.pitches)
        return total

    def busiest_id(self):
        """Return the identifier with the most pitches, or None."""
        best_id = None
        best_count = -1
        for sid, scale in self.scales.items():
            count = len(scale.pitches)
            if count > best_count:
                best_id = sid
                best_count = count
        return best_id
