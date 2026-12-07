"""Predicate filtering and ordered scans over the asset collection."""


def matches(asset, category, tag):
    if category != "*" and asset.category != category:
        return False
    if tag != "*" and tag not in asset.tags:
        return False
    return True


def filter_assets(store, category="*", tag="*"):
    selected = []
    for asset in store.ordered():
        if matches(asset, category, tag):
            selected.append(asset)
    return selected


def find_by_category(store, category):
    bucket = []
    for asset in store.ordered():
        if asset.category == category:
            bucket.append(asset)
    return bucket


def count_with_tag(store, tag):
    total = 0
    for asset in store.ordered():
        if tag in asset.tags:
            total += 1
    return total
