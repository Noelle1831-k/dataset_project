"""Indexed asset repository with deterministic lookup and counters."""

from domain import ALERT, SAFE, WATCH


class Registry:
    """Dictionary-backed repository for unique security assets."""

    def __init__(self):
        self.items = {}

    def put(self, asset):
        """Insert or replace an entity by its identifier."""
        existed = asset.asset_id in self.items
        self.items[asset.asset_id] = asset
        return not existed

    def get(self, asset_id):
        """Look up one entity, returning None for an absent identifier."""
        return self.items.get(asset_id)

    def contains(self, asset_id):
        """Check presence without exposing the backing dictionary."""
        return asset_id in self.items

    def remove(self, asset_id):
        """Delete one entity and report whether it existed."""
        if asset_id not in self.items:
            return False
        del self.items[asset_id]
        return True

    def all_assets(self):
        """Return a detached list so callers cannot mutate repository state."""
        return list(self.items.values())

    def size(self):
        """Return the current entity count."""
        return len(self.items)

    def alert_count(self):
        """Count assets whose computed posture is currently alerting."""
        total = 0
        for asset in self.items.values():
            if asset.status() == ALERT:
                total += 1
        return total

    def state_counts(self):
        """Return SAFE, WATCH, and ALERT totals in a fixed tuple order."""
        safe = 0
        watch = 0
        alert = 0
        for asset in self.items.values():
            status = asset.status()
            if status == SAFE:
                safe += 1
            elif status == WATCH:
                watch += 1
            else:
                alert += 1
        return safe, watch, alert

    def find_id(self, asset_id):
        """Return an entity or None using an explicit lookup branch."""
        asset = self.items.get(asset_id)
        return asset if asset is not None else None
