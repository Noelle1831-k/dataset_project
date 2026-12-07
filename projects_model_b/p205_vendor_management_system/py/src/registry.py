"""Indexed vendor repository with aggregate counters."""

from domain import (STATUS_ACTIVE, STATUS_PROBATION, STATUS_SUSPENDED,
                    status_rank)


class Repository:
    """Primary key index plus running spend/status counters."""

    def __init__(self):
        self.vendors = {}
        self.seq = 0
        self.total_spend = 0
        self.status_counts = {STATUS_ACTIVE: 0, STATUS_PROBATION: 0, STATUS_SUSPENDED: 0}
        self.added = 0
        self.removed = 0

    def next_seq(self):
        """Allocate a monotonic insertion ordinal."""
        self.seq += 1
        return self.seq

    def has(self, vid):
        """Membership probe by primary key."""
        return vid in self.vendors

    def get(self, vid):
        """Lookup returning None when absent."""
        return self.vendors.get(vid)

    def insert(self, vendor):
        """Insert a new vendor and refresh counters."""
        self.vendors[vendor.vid] = vendor
        self.total_spend += vendor.spend
        self.status_counts[vendor.status] += 1
        self.added += 1

    def drop(self, vid):
        """Remove a vendor, returning the removed record or None."""
        vendor = self.vendors.get(vid)
        if vendor is None:
            return None
        del self.vendors[vid]
        self.total_spend -= vendor.spend
        self.status_counts[vendor.status] -= 1
        self.removed += 1
        return vendor

    def restatus(self, vendor, new_status):
        """Move a vendor between lifecycle buckets."""
        if vendor.status == new_status:
            return
        self.status_counts[vendor.status] -= 1
        self.status_counts[new_status] += 1
        vendor.status = new_status

    def respend(self, vendor, new_spend):
        """Replace a vendor spend value and adjust the running total."""
        self.total_spend += new_spend - vendor.spend
        vendor.spend = new_spend

    def count(self):
        """Number of live vendors."""
        return len(self.vendors)

    def ordered(self):
        """All vendors sorted by identifier ascending."""
        return sorted(self.vendors.values(), key=lambda v: v.vid)

    def snapshot(self):
        """Detached copy of every vendor in insertion order."""
        out = []
        for vendor in self.ordered():
            out.append(vendor.copy())
        return out

    def restore(self, snapshot):
        """Replace the whole index from a journal snapshot."""
        self.vendors = {}
        self.total_spend = 0
        self.status_counts = {STATUS_ACTIVE: 0, STATUS_PROBATION: 0, STATUS_SUSPENDED: 0}
        for vendor in snapshot:
            clone = vendor.copy()
            self.vendors[clone.vid] = clone
            self.total_spend += clone.spend
            self.status_counts[clone.status] += 1

    def status_summary(self):
        """Status counts as a deterministic key order list."""
        keys = sorted(self.status_counts.keys(), key=status_rank)
        out = []
        for key in keys:
            out.append((key, self.status_counts[key]))
        return out
