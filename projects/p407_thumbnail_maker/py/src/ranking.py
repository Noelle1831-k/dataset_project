"""Multi-key deterministic ordering used by rank and list queries."""

import analytics


def score_of(asset):
    return analytics.asset_score(asset)


def order_key(asset):
    return (-score_of(asset), -(asset["width"] * asset["height"]), asset["id"])


def order_assets(assets):
    return sorted(assets, key=order_key)


def matches_export(asset, wanted):
    if wanted is None:
        return True
    return asset["exports"] > 0 and asset["last_format"] == wanted


def top_assets(state, count, wanted=None):
    filtered = [asset for asset in state["assets"] if matches_export(asset, wanted)]
    ordered = order_assets(filtered)
    return ordered[:count]


def compare_assets(left, right):
    if score_of(left) != score_of(right):
        return -1 if score_of(left) > score_of(right) else 1
    left_area = left["width"] * left["height"]
    right_area = right["width"] * right["height"]
    if left_area != right_area:
        return -1 if left_area > right_area else 1
    if left["id"] == right["id"]:
        return 0
    return -1 if left["id"] < right["id"] else 1
