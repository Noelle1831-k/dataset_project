"""Indexed asset repository with deterministic scans and counters."""
from domain import KINDS, STATUSES, DomainError, snapshot


class Registry:
    """Dictionary-backed asset store plus aggregate policy counters."""

    def __init__(self):
        self.items = {}
        self.alerts = 0

    def add(self, asset):
        """Insert one new asset."""
        if asset.id in self.items:
            raise DomainError("CONFLICT")
        self.items[asset.id] = asset

    def get(self, ident):
        """Find an asset or return None."""
        return self.items.get(ident)

    def require(self, ident):
        """Find an asset or raise a stable not-found error."""
        asset = self.items.get(ident)
        if asset is None:
            raise DomainError("NOT_FOUND")
        return asset

    def put(self, asset):
        """Insert or replace a snapshot during rollback replay."""
        self.items[asset.id] = snapshot(asset)

    def remove(self, ident):
        """Remove and return an asset when present."""
        return self.items.pop(ident, None)

    def all_assets(self):
        """Return a stable id-ordered view of all assets."""
        return [self.items[key] for key in sorted(self.items)]

    def count(self):
        """Return the number of live assets."""
        return len(self.items)

    def status_counts(self):
        """Count assets in each canonical status."""
        counts = {status: 0 for status in STATUSES}
        for asset in self.items.values():
            counts[asset.status] += 1
        return counts

    def kind_counts(self):
        """Count assets by canonical kind."""
        counts = {kind: 0 for kind in KINDS}
        for asset in self.items.values():
            counts[asset.kind] += 1
        return counts
