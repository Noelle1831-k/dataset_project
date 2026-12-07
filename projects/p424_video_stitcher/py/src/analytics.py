"""Aggregate statistics, integer medians and report formatting."""

from store import total_overlap
from ranking import best_cost_id
from parser import err


def collect_stats(store):
    clips = store.ordered()
    live = len(clips)
    total = 0
    for clip in clips:
        total += clip["dur"]
    mean = 0
    if live > 0:
        mean = total // live
    p50 = lower_median(clips)
    overlap = total_overlap(store)
    top = best_cost_id(store)
    return (live, total, mean, p50, overlap, top)


def lower_median(clips):
    if not clips:
        return 0
    rows = []
    for clip in clips:
        rows.append((clip["dur"], clip["id"]))
    rows.sort(key=lambda pair: (pair[0], pair[1]))
    idx = (len(rows) - 1) // 2
    return rows[idx][0]


def cmd_stats(store):
    live, total, mean, p50, overlap, top = collect_stats(store)
    return "OK %d %d %d %d %d %s" % (live, total, mean, p50, overlap, top)


def format_report(store):
    live, total, mean, p50, overlap, top = collect_stats(store)
    lines = []
    lines.append("live=%d" % live)
    lines.append("total=%d" % total)
    lines.append("mean=%d" % mean)
    lines.append("p50=%d" % p50)
    lines.append("overlap=%d" % overlap)
    lines.append("top=%s" % top)
    return lines


def bucket_durations(clips, buckets):
    """Histogram of durations into fixed-width buckets, returned as counts."""
    width = 8
    counts = [0] * buckets
    for clip in clips:
        idx = clip["dur"] // width
        if idx >= buckets:
            idx = buckets - 1
        if idx < 0:
            continue
        counts[idx] += 1
    return counts


def stats_error():
    return err("DOMAIN")
