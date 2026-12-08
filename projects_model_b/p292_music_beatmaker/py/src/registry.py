"""Indexed pattern repository and aggregate mutation counters."""

from domain import InputError


class Repository:
    """Pattern storage indexed by id and by drum sound."""

    def __init__(self):
        self.patterns = {}
        self.by_sound = {sound: [] for sound in ("kick", "snare", "hat", "clap", "tom")}
        self.mutations = 0
        self.placements = 0

    def add(self, pattern):
        """Insert a new pattern and update both indexes."""
        if pattern.ident in self.patterns:
            raise InputError("EXISTS", "pattern already defined")
        self.patterns[pattern.ident] = pattern
        self.by_sound[pattern.sound].append(pattern.ident)

    def get(self, ident):
        """Look up a pattern or raise the stable NOT_FOUND error."""
        pattern = self.patterns.get(ident)
        if pattern is None:
            raise InputError("NOT_FOUND", "unknown pattern")
        return pattern

    def has(self, ident):
        return ident in self.patterns

    def all(self):
        """Return every pattern in deterministic id order."""
        return [self.patterns[key] for key in sorted(self.patterns)]

    def sound(self, name):
        """Return patterns for one sound, sorted by id."""
        return [self.patterns[key] for key in sorted(self.by_sound.get(name, []))]

    def record_change(self):
        self.mutations += 1

    def record_placement(self):
        self.placements += 1

    def aggregate(self):
        """Compute repository-wide integer counters used by reports."""
        patterns = self.all()
        total_hits = sum(item.hits() for item in patterns)
        total_velocity = sum(item.velocity_sum() for item in patterns)
        return {
            "patterns": len(patterns),
            "hits": total_hits,
            "velocity_sum": total_velocity,
            "mutations": self.mutations,
            "placements": self.placements,
        }
