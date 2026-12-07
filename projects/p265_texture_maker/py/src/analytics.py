"""Aggregate reporting: totals, integer means, palette spread and seams."""

import query
import ranking


def integer_mean(total, count):
    if count <= 0:
        return 0
    return total // count


def palette_spread(canvas):
    counts = ranking.color_counts(canvas)
    distinct = 0
    for value in range(256):
        if counts[value] > 0:
            distinct += 1
    return distinct


def stats_report(canvas):
    if canvas is None:
        return "ERR NO_CANVAS"
    total = sum(canvas.grid)
    count = canvas.pixel_count()
    distinct = palette_spread(canvas)
    seam_h, seam_v = query.seam_metrics(canvas)
    return "STATS %d %d %d %d %d %d %d" % (
        canvas.width,
        canvas.height,
        total,
        integer_mean(total, count),
        distinct,
        seam_h,
        seam_v,
    )


def region_report(canvas, region):
    stats = query.range_stat(canvas, region)
    if stats is None:
        return "ERR RANGE"
    return "STAT %d %d %d %d %d" % (
        stats["min"],
        stats["max"],
        stats["mean"],
        stats["sum"],
        stats["count"],
    )
