"""Aggregate layer statistics and deterministic report rendering."""

from parser import parse_in_range
from query import ink_bps, layer_header, scan_layer, sorted_values
from ranking import compute_score


def median_of(values):
    size = len(values)
    if size == 0:
        return 0
    middle = size // 2
    if size % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def variance_of(values, mean):
    size = len(values)
    if size == 0:
        return 0
    total = 0
    for value in values:
        diff = value - mean
        total += diff * diff
    return total // size


def handle_stats(store, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    layer = store.get(args[0])
    if layer is None:
        return ["ERR ID"]
    metrics = scan_layer(layer)
    if metrics["count"] == 0:
        return ["ERR RANGE"]
    values = sorted_values(layer)
    mean = metrics["total"] // metrics["count"]
    score = compute_score(layer, metrics)
    summary = "STATS %s cnt %d min %d max %d mean %d med %d var %d ink %d score %d" % (
        layer.lid,
        metrics["count"],
        metrics["low"],
        metrics["high"],
        mean,
        median_of(values),
        variance_of(values, mean),
        ink_bps(metrics),
        score,
    )
    return [layer_header(layer), summary]
