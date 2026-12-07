"""Read-only queries: layer statistics and byte histogram."""

from store import checksum, distinct_count, totals

BUCKETS = 8


def layer_stats(layer):
    """Return (min, max, sum, mean, median, distinct, checksum) as plain ints."""
    low, high, total = totals(layer)
    count = len(layer.pixels)
    ordered = sorted(layer.pixels)
    median = ordered[(count - 1) // 2]
    mean = total // count
    return low, high, total, mean, median, distinct_count(layer), checksum(layer)


def layer_histogram(layer):
    """Eight equal width buckets over 0..255."""
    counts = [0] * BUCKETS
    for value in layer.pixels:
        index = value * BUCKETS // 256
        if index >= BUCKETS:
            index = BUCKETS - 1
        counts[index] += 1
    return counts


def stats_line(layer):
    values = layer_stats(layer)
    body = [layer.id]
    for value in values:
        body.append(str(value))
    return "OK STATS " + " ".join(body)


def hist_line(layer):
    counts = layer_histogram(layer)
    body = [layer.id]
    for value in counts:
        body.append(str(value))
    return "OK HIST " + " ".join(body)
