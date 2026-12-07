"""Active asset storage, score calculation, and full-state snapshots."""

MAX_ASSETS = 128
MAX_HISTORY = 1024


class Asset:
    def __init__(self, asset_id, kind, name, palette, complexity, layer):
        self.id = asset_id
        self.kind = kind
        self.name = name
        self.palette = palette
        self.complexity = complexity
        self.layer = layer

    def score(self):
        return self.complexity * 100 + self.palette * 10 + self.layer * 5

    def clone(self):
        return Asset(self.id, self.kind, self.name, self.palette,
                     self.complexity, self.layer)


class Store:
    def __init__(self):
        self.assets = {}

    def count(self):
        return len(self.assets)

    def contains(self, asset_id):
        return asset_id in self.assets

    def get(self, asset_id):
        return self.assets.get(asset_id)

    def insert(self, asset):
        self.assets[asset.id] = asset

    def remove(self, asset_id):
        if asset_id in self.assets:
            del self.assets[asset_id]

    def ordered(self):
        return sorted(self.assets.values(), key=lambda item: item.id)

    def snapshot(self):
        saved = {}
        for asset_id, asset in self.assets.items():
            saved[asset_id] = asset.clone()
        return saved

    def restore(self, snapshot):
        self.assets = {}
        for asset_id, asset in snapshot.items():
            self.assets[asset_id] = asset.clone()
