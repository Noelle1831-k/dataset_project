"""Threat entity storage, indexed lookup, and capacity invariants."""

CAPACITY = 4096
STATUS_NAMES = ["OPEN", "TRIAGED", "MITIGATED", "CLOSED"]


def make_threat(threat_id, severity, confidence, source, status=0):
    """Construct the canonical record shape shared by all modules."""
    return {
        "id": threat_id,
        "severity": severity,
        "confidence": confidence,
        "source": source,
        "status": status,
    }


class Store:
    """A small ordered registry with linear lookup keyed by unique ID."""

    def __init__(self):
        self.items = []

    def count(self):
        return len(self.items)

    def full(self):
        return len(self.items) >= CAPACITY

    def find(self, threat_id):
        """Return the live record or None without exposing an invalid index."""
        for record in self.items:
            if record["id"] == threat_id:
                return record
        return None

    def index_of(self, threat_id):
        for index, record in enumerate(self.items):
            if record["id"] == threat_id:
                return index
        return -1

    def insert(self, record):
        if self.full():
            return False
        if self.find(record["id"]) is not None:
            return False
        self.items.append(record)
        return True

    def remove(self, threat_id):
        index = self.index_of(threat_id)
        if index < 0:
            return None
        record = self.items[index]
        del self.items[index]
        return record

    def replace(self, threat_id, record):
        index = self.index_of(threat_id)
        if index < 0:
            return False
        self.items[index] = record
        return True

    def all_ids(self):
        return [record["id"] for record in self.items]

    def clear(self):
        self.items = []
