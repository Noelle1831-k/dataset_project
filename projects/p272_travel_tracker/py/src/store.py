"""Primary entity container: insertion, lookup, removal and ordering."""

from parser import valid_name


class Store:
    """Dictionary backed trip ledger with a stable ordering helper."""

    def __init__(self):
        self.trips = {}

    def size(self):
        return len(self.trips)

    def has(self, tid):
        return tid in self.trips

    def get(self, tid):
        if tid not in self.trips:
            return None
        return self.trips[tid]

    def add(self, trip):
        """Insert a brand new trip; caller guarantees the id is free."""
        self.trips[trip["id"]] = trip

    def put(self, trip):
        """Restore or overwrite a trip snapshot (used by undo replay)."""
        self.trips[trip["id"]] = trip

    def remove(self, tid):
        if tid in self.trips:
            del self.trips[tid]
            return True
        return False

    def ids(self):
        """Ascending lexicographic identifier list."""
        keys = list(self.trips.keys())
        for i in range(1, len(keys)):
            probe = keys[i]
            j = i - 1
            while j >= 0 and keys[j] > probe:
                keys[j + 1] = keys[j]
                j -= 1
            keys[j + 1] = probe
        return keys

    def ordered(self):
        """Trips sorted by year ascending, then identifier ascending."""
        result = list(self.trips.values())
        for i in range(1, len(result)):
            probe = result[i]
            j = i - 1
            while j >= 0 and before(probe, result[j]):
                result[j + 1] = result[j]
                j -= 1
            result[j + 1] = probe
        return result

    def snapshot(self):
        """Shallow copy of every record, used before a bulk inspection."""
        copied = {}
        for tid in self.trips:
            copied[tid] = dict(self.trips[tid])
        return copied


def before(left, right):
    if left["year"] != right["year"]:
        return left["year"] < right["year"]
    return left["id"] < right["id"]


def triple_key(trip):
    return (trip["year"], trip["id"])
