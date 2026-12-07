"""Predicate filtering and deterministic result listing."""

from parser import parse_query


def asset_line(asset):
    return "ASSET %d %s %s %d %d %d %d" % (
        asset.id, asset.kind, asset.name, asset.palette,
        asset.complexity, asset.layer, asset.score())


def matches(asset, kind, low, high):
    if kind != "all" and asset.kind != kind:
        return False
    if asset.complexity < low:
        return False
    if asset.layer > high:
        return False
    return True


def ordered_matches(store, kind, low, high):
    selected = []
    for asset in store.assets.values():
        if matches(asset, kind, low, high):
            selected.append(asset)
    selected.sort(key=lambda item: (-item.score(), item.id))
    return selected


def query_assets(store, args):
    parsed, error = parse_query(args)
    if error is not None:
        return [error]
    kind, low, high = parsed
    selected = ordered_matches(store, kind, low, high)
    lines = ["OK " + str(len(selected))]
    for asset in selected:
        lines.append(asset_line(asset))
    return lines
