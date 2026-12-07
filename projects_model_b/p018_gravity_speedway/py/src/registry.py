"""Indexed racer repository and snapshot helpers."""
from domain import copy_racer


class Repository:
    """Registration-ordered entity store with id lookups and full snapshots."""

    def __init__(self):
        self.entities = {}
        self.registration_sequence = 0

    def add(self, racer):
        """Insert a unique racer and advance the registration counter."""
        self.entities[racer.racer_id] = racer
        self.registration_sequence += 1

    def get(self, racer_id):
        """Return a racer or None without creating a missing entry."""
        return self.entities.get(racer_id)

    def count(self):
        """Return the number of live registrations."""
        return len(self.entities)

    def sorted_all(self):
        """Return entities in canonical id order for stable reporting."""
        return [self.entities[key] for key in sorted(self.entities)]

    def snapshot(self):
        """Capture value copies of every racer for journal replay."""
        copied = {}
        for key, racer in self.entities.items():
            copied[key] = copy_racer(racer)
        return copied

    def restore(self, snapshot):
        """Replace all live entities with a previously captured snapshot."""
        self.entities = {}
        for key, racer in snapshot.items():
            self.entities[key] = copy_racer(racer)

    def status_counts(self):
        """Aggregate live racers by status for diagnostic summaries."""
        totals = {}
        for racer in self.entities.values():
            totals[racer.status] = totals.get(racer.status, 0) + 1
        return totals
