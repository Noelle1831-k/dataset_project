"""Indexed athlete repository with aggregate counters."""

from domain import Athlete, DomainError


class Repository:
    """Keyed athlete store that owns the canonical aggregate counters."""

    def __init__(self):
        self.athletes = {}
        self.sample_total = 0

    def has(self, aid):
        """Return True when the identifier is already registered."""
        return aid in self.athletes

    def get(self, aid):
        """Look up an athlete or raise a domain error."""
        athlete = self.athletes.get(aid)
        if athlete is None:
            raise DomainError("NO_ATHLETE")
        return athlete

    def add(self, athlete):
        """Insert a freshly built athlete, rejecting duplicate identifiers."""
        if athlete.aid in self.athletes:
            raise DomainError("DUP_ID")
        self.athletes[athlete.aid] = athlete
        return athlete

    def store_sample(self, athlete, tick, joint, angle):
        """Delegate sample capture to the entity and refresh counters."""
        from domain import append_sample

        accuracy = append_sample(athlete, tick, joint, angle)
        self.sample_total += 1
        return accuracy

    def size(self):
        """Return the number of registered athletes."""
        return len(self.athletes)

    def scored_count(self):
        """Return how many athletes hold at least one sample."""
        return sum(1 for athlete in self.athletes.values() if athlete.samples)

    def ordered_ids(self):
        """Return athlete identifiers ordered lexicographically."""
        return sorted(self.athletes.keys())

    def all_athletes(self):
        """Return every athlete in a deterministic identifier order."""
        return [self.athletes[aid] for aid in self.ordered_ids()]

    def empty(self):
        """Return True when no athlete has been registered yet."""
        return not self.athletes


def new_repository():
    """Factory returning a clean repository instance."""
    return Repository()
