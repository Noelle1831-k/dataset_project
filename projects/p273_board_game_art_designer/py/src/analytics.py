"""Integer aggregate statistics and compact report rendering."""

from ranking import rank_key


def median_value(values):
    if not values:
        return 0
    ordered = sorted(values)
    count = len(ordered)
    middle = count // 2
    if count % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def best_asset(assets):
    if not assets:
        return None
    return sorted(assets, key=rank_key)[0]


def stats_command(store, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    assets = list(store.assets.values())
    count = len(assets)
    if count == 0:
        return ["STATS 0 0 0 0 0 0 0 0"]
    complexity_sum = sum(asset.complexity for asset in assets)
    mean_bp = complexity_sum * 10000 // count
    median = median_value([asset.complexity for asset in assets])
    score_sum = sum(asset.score() for asset in assets)
    best = best_asset(assets)
    palettes = len({asset.palette for asset in assets})
    layer_sum = sum(asset.layer for asset in assets)
    layer_bp = layer_sum * 10000 // count
    line = "STATS %d %d %d %d %d %d %d %d" % (
        count, complexity_sum, mean_bp, median, score_sum,
        best.id, palettes, layer_bp)
    return [line]
