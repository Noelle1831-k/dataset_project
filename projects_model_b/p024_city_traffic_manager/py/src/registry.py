"""Indexed asset repository and aggregate counters."""

from domain import MODES


class Registry:
    """Owns the live network and its bounded capacity metadata."""

    def __init__(self):
        self.assets = {}
        self.cap = 100
        self.mode = "balanced"
        self.tick = 0

    def configure(self, cap=100, mode="balanced"):
        """Reset the repository to a clean configuration."""
        if not 1 <= cap <= 1000 or mode not in MODES:
            raise ValueError("ARG")
        self.assets = {}
        self.cap = cap
        self.mode = mode
        self.tick = 0

    def find(self, ident):
        """Look up an asset by its unique identifier."""
        return self.assets.get(ident)

    def insert(self, asset):
        """Insert a new asset into the primary index."""
        self.assets[asset.ident] = asset

    def remove(self, ident):
        """Delete an asset and return it, or None when absent."""
        return self.assets.pop(ident, None)

    def count(self):
        """Number of currently managed assets."""
        return len(self.assets)

    def sorted_assets(self):
        """Return assets in canonical id order for stable output."""
        return [self.assets[key] for key in sorted(self.assets)]

    def totals(self):
        """Return total flow and total configured capacity."""
        flow = sum(asset.flow for asset in self.assets.values())
        capacity = sum(asset.capacity for asset in self.assets.values())
        return flow, capacity
