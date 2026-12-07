"""Indexed verb repository and snapshot storage."""
from domain import Verb


class Registry:
    """Owns all verbs plus creation ordering and aggregate counters."""

    def __init__(self):
        self.records = {}
        self.counter = 0

    def add(self, verb):
        """Insert a new record and assign its creation sequence."""
        if verb.ident in self.records:
            return False
        self.counter += 1
        verb.seq = self.counter
        self.records[verb.ident] = verb
        return True

    def get(self, ident):
        """Look up a record without raising KeyError."""
        return self.records.get(ident)

    def remove(self, ident):
        """Delete a record, reporting whether it existed."""
        if ident not in self.records:
            return False
        del self.records[ident]
        return True

    def records_list(self):
        """Return records in lexicographic identifier order."""
        return [self.records[key] for key in sorted(self.records)]

    def count(self):
        """Number of live records."""
        return len(self.records)

    def snapshot(self):
        """Capture deep-enough state for rollback."""
        return {"counter": self.counter,
                "records": {key: value.copy() for key, value in self.records.items()}}

    def restore(self, snap):
        """Replace current state with a previously captured snapshot."""
        self.counter = snap["counter"]
        self.records = {key: value.copy() for key, value in snap["records"].items()}
