"""Indexed vehicle repository with lookup helpers and aggregate counters."""

import domain


class Repository:
    """Dictionary-backed store keyed by vehicle id, plus mode counters."""

    def __init__(self):
        self._items = {}
        self._mode_counts = {mode: 0 for mode in domain.MODES}

    def __len__(self):
        return len(self._items)

    def has(self, vid):
        return vid in self._items

    def get(self, vid):
        return self._items.get(vid)

    def insert(self, vehicle):
        """Insert a new record and bump aggregate counters."""
        if vehicle.vid in self._items:
            return False
        self._items[vehicle.vid] = vehicle
        self._bump(vehicle.mode, 1)
        return True

    def replace(self, vehicle):
        """Insert or overwrite a record while keeping mode counters honest."""
        old = self._items.get(vehicle.vid)
        if old is None:
            return self.insert(vehicle)
        if old.mode != vehicle.mode:
            self._bump(old.mode, -1)
            self._bump(vehicle.mode, 1)
        self._items[vehicle.vid] = vehicle
        return True

    def drop(self, vid):
        """Remove a record and return it, or None when absent."""
        old = self._items.pop(vid, None)
        if old is not None:
            self._bump(old.mode, -1)
        return old

    def _bump(self, mode, delta):
        if mode in self._mode_counts:
            self._mode_counts[mode] += delta

    def mode_count(self, mode):
        return self._mode_counts.get(mode, 0)

    def ids(self):
        """Vehicle ids in ascending lexicographic order."""
        return sorted(self._items.keys())

    def records(self):
        """All records ordered by id."""
        return [self._items[vid] for vid in self.ids()]

    def total_passengers(self):
        total = 0
        for vehicle in self._items.values():
            total += vehicle.passengers
        return total
