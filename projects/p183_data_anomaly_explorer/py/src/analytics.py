"""Aggregate statistics over integer point values and report formatting."""

from parser import trunc_div
from store import collect_metric


def describe(store, metric):
    """Compute count/sum/extremes/mean/lower-median/MAD for one metric."""
    items = collect_metric(store, metric)
    total = 0
    count = len(items)
    if count == 0:
        return {
            "n": 0, "sum": 0, "min": 0, "max": 0,
            "mean": 0, "median": 0, "mad": 0, "span": 0, "scale": 1,
        }
    low = items[0]["value"]
    high = low
    for item in items:
        total += item["value"]
        if item["value"] < low:
            low = item["value"]
        if item["value"] > high:
            high = item["value"]
    mean = trunc_div(total, count)
    values = sorted(item["value"] for item in items)
    median = values[(count - 1) // 2]
    devs = sorted(abs(value - mean) for value in values)
    mad = devs[(count - 1) // 2]
    scale = mad if mad > 1 else 1
    return {
        "n": count, "sum": total, "min": low, "max": high,
        "mean": mean, "median": median, "mad": mad,
        "span": high - low, "scale": scale,
    }


def format_stats(stats):
    return "STATS {} {} {} {} {} {} {} {}".format(
        stats["n"], stats["sum"], stats["min"], stats["max"],
        stats["mean"], stats["median"], stats["mad"], stats["span"])


def deviation(value, mean):
    """Absolute integer distance without any floating point subtraction."""
    delta = value - mean
    return -delta if delta < 0 else delta


def score_bp(dev, scale):
    """Deviation expressed in basis points of the robust scale."""
    if scale <= 0:
        scale = 1
    return trunc_div(dev * 10000, scale)
