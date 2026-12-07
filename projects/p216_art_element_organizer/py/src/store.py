"""In-memory asset records and snapshot-compatible state containers."""

from parser import MAX_ID_LEN, MAX_LABEL_LEN


class Asset:
    def __init__(self, asset_id, category, weight, tags):
        self.asset_id = asset_id
        self.category = category
        self.weight = weight
        self.tags = list(tags)

    def clone(self):
        return Asset(self.asset_id, self.category, self.weight, list(self.tags))


class Store:
    def __init__(self):
        self.assets = {}

    def count(self):
        return len(self.assets)

    def has(self, asset_id):
        return asset_id in self.assets

    def get(self, asset_id):
        return self.assets.get(asset_id)

    def insert(self, asset):
        if asset.asset_id in self.assets:
            return False
        self.assets[asset.asset_id] = asset
        return True

    def remove(self, asset_id):
        if asset_id not in self.assets:
            return False
        del self.assets[asset_id]
        return True

    def ordered(self):
        return [self.assets[key] for key in sorted(self.assets.keys())]

    def snapshot(self):
        return [asset.clone() for asset in self.ordered()]

    def restore(self, records):
        self.assets = {}
        for record in records:
            self.assets[record.asset_id] = record.clone()


def validate_asset_id(asset_id):
    return asset_id is not None and 1 <= len(asset_id) <= MAX_ID_LEN


def validate_category(category):
    return category is not None and 1 <= len(category) <= MAX_LABEL_LEN
