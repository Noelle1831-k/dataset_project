"""Indexed asset repository and derived aggregate counters."""

from domain import OPEN, Asset


class Registry:
    """Primary in-memory store keyed by asset id."""

    def __init__(self):
        self.assets = {}

    def add_asset(self, asset):
        self.assets[asset.asset_id] = asset
        return asset

    def find(self, asset_id):
        if asset_id is None:
            return None
        return self.assets.get(asset_id)

    def remove_asset(self, asset_id):
        asset = self.assets.pop(asset_id, None)
        if asset is None:
            return None
        return asset

    def asset_ids(self):
        return sorted(self.assets.keys())

    def count_assets(self):
        return len(self.assets)

    def count_findings(self):
        total = 0
        for asset in self.assets.values():
            total += len(asset.findings)
        return total

    def count_open(self):
        total = 0
        for asset in self.assets.values():
            total += len(asset.open_rows())
        return total

    def count_closed(self):
        return self.count_findings() - self.count_open()

    def total_risk(self):
        total = 0
        for asset in self.assets.values():
            total += asset.risk()
        return total

    def attach(self, asset_id, finding):
        asset = self.find(asset_id)
        if asset is None:
            return None
        asset.findings[finding.cve] = finding
        return finding

    def detach(self, asset_id, cve):
        asset = self.find(asset_id)
        if asset is None or cve not in asset.findings:
            return None
        return asset.findings.pop(cve)


def ensure_asset(registry, raw_id):
    """Look up an asset or report the canonical missing-id code."""
    asset = registry.find(raw_id)
    if asset is None:
        return None, "NOT_FOUND"
    return asset, None
