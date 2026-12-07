"""Deterministic weighted ranking with stable identifier tie-breaking."""

from functools import cmp_to_key

from query import filter_assets


def compare_assets(left, right):
    if left.weight != right.weight:
        return -1 if left.weight > right.weight else 1
    if left.asset_id < right.asset_id:
        return -1
    if left.asset_id > right.asset_id:
        return 1
    return 0


def sort_assets(assets):
    ordered = list(assets)
    ordered.sort(key=cmp_to_key(compare_assets))
    return ordered


def rank_assets(store, limit, tag="*"):
    candidates = sort_assets(filter_assets(store, "*", tag))
    if limit < len(candidates):
        return candidates[:limit]
    return candidates


def rank_lines(store, limit, tag="*"):
    selected = rank_assets(store, limit, tag)
    lines = ["OK RANK %d" % len(selected)]
    position = 1
    for asset in selected:
        lines.append("RANK %d %s %d" % (position, asset.asset_id, asset.weight))
        position += 1
    return lines
