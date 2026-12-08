"""Statistics, visualization sampling and canonical formatters."""

PALETTES = {
    "wave": ".~-+*",
    "bars": ".:|#@",
    "heat": "-=+*#",
}


def compute_stats(track):
    """Return exact integer statistics for one track."""
    values = track.values
    ordered = sorted(values)
    count = len(values)
    total = sum(values)
    squares = sum(value * value for value in values)
    mean = total * 100 // count
    if count % 2 == 0:
        median_x2 = ordered[count // 2 - 1] + ordered[count // 2]
    else:
        median_x2 = ordered[count // 2] * 2
    variance = (count * squares - total * total) * 100 // (count * count)
    return {
        "n": count,
        "min": ordered[0],
        "max": ordered[-1],
        "mean": mean,
        "median": median_x2,
        "variance": variance,
        "peak": ordered[-1],
    }


def format_report(track, stats):
    """Render the stable REPORT response line."""
    return (
        "REPORT id=%s n=%d min=%d max=%d mean_x100=%d "
        "median_x2=%d var_x100=%d peak=%d style=%s"
        % (
            track.track_id,
            stats["n"],
            stats["min"],
            stats["max"],
            stats["mean"],
            stats["median"],
            stats["variance"],
            stats["peak"],
            track.style,
        )
    )


def render_spark(track, mode, width):
    """Sample a track into a fixed-width tempo contour."""
    stats = compute_stats(track)
    low = stats["min"]
    span = stats["max"] - low
    palette = PALETTES[mode]
    chars = []
    for column in range(width):
        index = (column * track.bars) // width
        value = track.values[index]
        level = 2 if span == 0 else ((value - low) * 4) // span
        if level < 0:
            level = 0
        if level > 4:
            level = 4
        chars.append(palette[level])
    return "".join(chars)
