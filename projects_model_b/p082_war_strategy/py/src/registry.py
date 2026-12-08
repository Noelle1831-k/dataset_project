"""Indexed territory repository and owner aggregation helpers."""

from lexer import ProtocolError, BAD_ARG

DUPLICATE = "DUPLICATE"
NOT_FOUND = "NOT_FOUND"


class Registry:
    """Primary key index over Territory objects with aggregate counters."""

    def __init__(self):
        self.items = {}

    def clear(self):
        """Discard every registered territory."""
        self.items = {}

    def add(self, territory):
        """Insert a unique territory or report a duplicate id."""
        if territory.tid in self.items:
            raise ProtocolError(DUPLICATE, territory.tid)
        self.items[territory.tid] = territory

    def has(self, tid):
        """Return whether an id is already registered."""
        return tid in self.items

    def require(self, tid):
        """Look up a territory and raise NOT_FOUND when absent."""
        if tid not in self.items:
            raise ProtocolError(NOT_FOUND, tid)
        return self.items[tid]

    def all_items(self):
        """Return a stable id-sorted list of all territories."""
        return [self.items[key] for key in sorted(self.items)]

    def owner_totals(self):
        """Aggregate territory counts and resources by owner."""
        totals = {}
        for territory in self.items.values():
            row = totals.get(territory.owner)
            if row is None:
                row = {"owner": territory.owner, "territories": 0,
                       "troops": 0, "income": 0, "gold": 0, "defense": 0,
                       "fort": 0, "develop": 0}
                totals[territory.owner] = row
            row["territories"] += 1
            row["troops"] += territory.troops
            row["income"] += territory.income
            row["gold"] += territory.gold
            row["defense"] += territory.defense
            row["fort"] += territory.fort
            row["develop"] += territory.develop
        return totals

    def restore(self, frame_items):
        """Replace the index with cloned items from a journal snapshot."""
        self.items = {territory.tid: territory.clone()
                      for territory in frame_items}

    def count(self):
        """Return the number of registered territories."""
        return len(self.items)
