"""Integer-only aggregate statistics and report formatting."""

from parser import Err
from query import count_where


def mean_of(total, count):
    if count <= 0:
        return 0
    return total // count


def median_of(values):
    if not values:
        return 0
    ordered = sorted(values)
    length = len(ordered)
    mid = length // 2
    if length % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def cmd_stats(store, args):
    if len(args) != 0:
        raise Err("SYNTAX")
    total = store.size()
    pending = count_where(store, "status", "PENDING")
    done = total - pending
    bytes_total = store.total_bytes()
    cost_total = 0
    quality_total = 0
    qualities = []
    for job in store.done():
        cost_total += job["cost"]
        quality_total += job["quality"]
        qualities.append(job["quality"])
    cost_mean = mean_of(cost_total, done)
    outliers = 0
    for job in store.done():
        if job["cost"] > cost_mean * 2:
            outliers += 1
    lines = [
        "STATS jobs=%d pending=%d done=%d" % (total, pending, done),
        "BYTES total=%d mean=%d" % (bytes_total, mean_of(bytes_total, total)),
        "COST total=%d mean=%d" % (cost_total, cost_mean),
        "QUALITY mean=%d median=%d" % (mean_of(quality_total, done), median_of(qualities)),
        "OUTLIERS %d" % outliers,
    ]
    return lines
