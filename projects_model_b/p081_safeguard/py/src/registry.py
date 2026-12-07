"""Indexed device repository with lookup helpers and aggregate counters."""


class Registry:
    """Primary id -> Device index plus derived aggregate counters."""

    __slots__ = ("index", "enrolled", "removed", "touches")

    def __init__(self):
        self.index = {}
        self.enrolled = 0
        self.removed = 0
        self.touches = 0

    def add(self, device):
        """Insert a device that is already known to be unique."""
        self.index[device.dev_id] = device
        self.enrolled += 1
        self.touches += 1
        return device

    def get(self, dev_id):
        """Lookup by identifier, returning None when absent."""
        return self.index.get(dev_id)

    def has(self, dev_id):
        """Membership test used by the enroll guard."""
        return dev_id in self.index

    def remove(self, dev_id):
        """Drop a device from the index; returns True when it existed."""
        if dev_id not in self.index:
            return False
        del self.index[dev_id]
        self.removed += 1
        self.touches += 1
        return True

    def restore(self, device):
        """Reinsert a replayed snapshot without touching enroll statistics."""
        self.index[device.dev_id] = device
        self.touches += 1
        return device

    def size(self):
        """Number of live devices."""
        return len(self.index)

    def ordered(self):
        """Live devices sorted by identifier for stable iteration."""
        return [self.index[key] for key in sorted(self.index)]

    def total_threats(self):
        """Sum of recorded threat events across all devices."""
        total = 0
        for device in self.index.values():
            total += device.threats
        return total

    def blocked_count(self):
        """Count devices currently under quarantine."""
        blocked = 0
        for device in self.index.values():
            if device.blocked == 1:
                blocked += 1
        return blocked
