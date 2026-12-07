"""Indexed match repository with aggregate counters."""

import domain


class Registry:
    """Insertion-agnostic store keyed by canonical match id."""

    def __init__(self):
        self._items = {}
        self.registrations = 0
        self.mutations = 0

    def add(self, match):
        """Insert a freshly built match under its canonical id."""
        self._items[match["id"]] = match
        self.registrations += 1
        self.mutations += 1

    def get(self, match_id):
        """Look up a match, or None when the id is unknown."""
        return self._items.get(match_id)

    def has(self, match_id):
        """Existence probe used by guard clauses."""
        return match_id in self._items

    def remove(self, match_id):
        """Delete a known match and return the removed record."""
        return self._items.pop(match_id, None)

    def count(self):
        """Total number of live matches."""
        return len(self._items)

    def recorded_count(self):
        """Number of matches with a complete metric set."""
        return sum(1 for m in self._items.values() if domain.is_recorded(m))

    def pending_count(self):
        """Number of matches still awaiting metric capture."""
        return self.count() - self.recorded_count()

    def ids(self):
        """Canonical ids in ascending order."""
        return sorted(self._items)

    def all_matches(self):
        """All live matches in ascending id order."""
        return [self._items[mid] for mid in self.ids()]

    def snapshot_of(self, match_id):
        """Journal entry capturing presence and full prior record."""
        current = self._items.get(match_id)
        record = domain.copy_match(current) if current is not None else None
        return {"id": match_id, "present": current is not None, "record": record}

    def restore(self, snapshot):
        """Reinstate (or delete) a match from a journal snapshot."""
        if snapshot["present"]:
            self._items[snapshot["id"]] = domain.copy_match(snapshot["record"])
            self.mutations += 1
        else:
            self._items.pop(snapshot["id"], None)
            self.mutations += 1
