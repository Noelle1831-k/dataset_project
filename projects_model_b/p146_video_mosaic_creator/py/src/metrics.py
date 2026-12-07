"""Statistical rollups and fixed-format output lines."""

import domain


def median_ms(values):
    """Lower-middle integer median; empty input yields zero."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def percentile_ms(values, percent):
    """Nearest-rank percentile with the last element as the clamp."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) * percent) // 100
    if index >= len(ordered):
        index = len(ordered) - 1
    return ordered[index]


def outlier_count(values, median_value):
    """Count playback durations strictly above twice the median."""
    limit = median_value * 2
    total = 0
    for value in values:
        if value > limit:
            total += 1
    return total


def summarize(effects, capacity):
    """Roll up loop, total, mean, median, p90, outliers and utilization."""
    values = [row["eff"] for row in effects]
    filled = len(values)
    total = sum(values)
    loop = max(values) if values else 0
    med = median_ms(values)
    return {
        "filled": filled,
        "capacity": capacity,
        "loop_ms": loop,
        "total_ms": total,
        "mean_ms": domain.average(total, filled),
        "median_ms": med,
        "p90_ms": percentile_ms(values, 90),
        "outliers": outlier_count(values, med),
        "util_bp": (filled * domain.SPEED_UNIT) // capacity if capacity > 0 else 0,
    }


def format_filter(min_motion, tag, matched):
    """Header line for a FILTER response."""
    return "FILTER min_motion=%d tag=%s matched=%d" % (min_motion, tag, matched)


def format_match(clip, cell):
    """One MATCH row; an unplaced clip renders its cell as a dash."""
    slot = "-" if cell is None else str(cell)
    return "MATCH id=%s dur=%d motion=%d tag=%s cell=%s" % (
        clip.clip_id,
        clip.duration_ms,
        clip.motion,
        clip.tag,
        slot,
    )


def format_render(stats, speed_bp):
    """Canonical render summary line."""
    return (
        "RENDER speed_bp=%d cells=%d/%d loop_ms=%d total_ms=%d mean_ms=%d "
        "median_ms=%d p90_ms=%d outliers=%d util_bp=%d"
        % (
            speed_bp,
            stats["filled"],
            stats["capacity"],
            stats["loop_ms"],
            stats["total_ms"],
            stats["mean_ms"],
            stats["median_ms"],
            stats["p90_ms"],
            stats["outliers"],
            stats["util_bp"],
        )
    )


def format_top(rank, row):
    """One ranked TOP row from a cell effect."""
    return "TOP rank=%d id=%s motion=%d eff_ms=%d" % (
        rank,
        row["clip"].clip_id,
        row["clip"].motion,
        row["eff"],
    )
