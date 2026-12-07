"""Indexed repository for match entities and aggregate counters."""

from domain import Match


class MatchRegistry:
    """Dictionary-backed store with deterministic identifier ordering."""

    __slots__ = ("matches", "created_total", "removed_total")

    def __init__(self):
        self.matches = {}
        self.created_total = 0
        self.removed_total = 0

    def add(self, match):
        """Insert a fixture; duplicate ids are rejected by the caller."""
        if match.mid in self.matches:
            return False
        self.matches[match.mid] = match
        self.created_total += 1
        return True

    def get(self, mid):
        """Lookup helper returning None for unknown ids."""
        return self.matches.get(mid)

    def contains(self, mid):
        return mid in self.matches

    def remove(self, mid):
        """Delete a fixture and account for the removal."""
        if mid not in self.matches:
            return False
        del self.matches[mid]
        self.removed_total += 1
        return True

    def size(self):
        return len(self.matches)

    def ordered(self):
        """Fixtures sorted by id for stable reports."""
        return [self.matches[key] for key in sorted(self.matches)]

    def counter_line(self):
        return "REGISTRY active=%d created=%d removed=%d" % (
            len(self.matches), self.created_total, self.removed_total,
        )


def build_match(validated):
    """Create a Match from a fully validated option mapping."""
    data = validated
    return Match(
        data["id"], data["home"], data["away"],
        data["venue"], data["weather"], data["seed"],
    )
