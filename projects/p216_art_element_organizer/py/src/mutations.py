"""State transitions that create, edit, label, and remove art assets."""

from parser import MAX_TAGS
from store import Asset


def add_asset(store, asset_id, category, weight, tags):
    if store.has(asset_id):
        return False, "ERR DUP_ID"
    if len(tags) > MAX_TAGS:
        return False, "ERR RANGE"
    store.insert(Asset(asset_id, category, weight, tags))
    return True, "OK ADD %s %d" % (asset_id, store.count())


def update_asset(store, asset_id, category, weight, tags):
    asset = store.get(asset_id)
    if asset is None:
        return False, "ERR NO_ID"
    if len(tags) > MAX_TAGS:
        return False, "ERR RANGE"
    asset.category = category
    asset.weight = weight
    asset.tags = list(tags)
    return True, "OK UPDATE %s" % asset_id


def attach_tag(store, asset_id, tag):
    asset = store.get(asset_id)
    if asset is None:
        return False, "ERR NO_ID"
    if tag in asset.tags:
        return False, "ERR DUP_TAG"
    if len(asset.tags) >= MAX_TAGS:
        return False, "ERR RANGE"
    asset.tags.append(tag)
    return True, "OK TAG %s %s %d" % (asset_id, tag, len(asset.tags))


def remove_asset(store, asset_id):
    if not store.has(asset_id):
        return False, "ERR NO_ID"
    store.remove(asset_id)
    return True, "OK REMOVE %s %d" % (asset_id, store.count())
