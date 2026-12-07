"""Aggregate integer statistics and canonical report rendering."""


def palette_stats(palette):
    """Compute count, means, luminance contrast and 0..10000 balance."""
    colors = palette.colors
    count = len(colors)
    if count == 0:
        return {"count": 0, "mean_sat": 0, "mean_val": 0,
                "contrast": 0, "balance": 0}
    mean_sat = sum(c.sat for c in colors) // count
    mean_val = sum(c.val for c in colors) // count
    contrast = (max(c.lum for c in colors) - min(c.lum for c in colors)) * 10000 // 255
    balance = 10000 - abs(mean_sat - 5000) - abs(mean_val - 5000)
    balance = max(0, balance)
    return {"count": count, "mean_sat": mean_sat, "mean_val": mean_val,
            "contrast": contrast, "balance": balance}


def render_detail(palette, stats, colors):
    """Render a palette summary followed by hue-sorted swatch rows."""
    head = ("REPORT pid=%s name=%s category=%s layout=%s colors=%d "
            "mean_sat=%d mean_val=%d contrast=%d balance=%d") % (
        palette.pid, palette.name, palette.category, palette.layout,
        stats["count"], stats["mean_sat"], stats["mean_val"],
        stats["contrast"], stats["balance"])
    lines = [head]
    for pos, color in enumerate(colors, 1):
        lines.append("C %d %s role=%s hue=%d sat=%d val=%d lum=%d note=%s" % (
            pos, color.hex, color.role, color.hue, color.sat,
            color.val, color.lum, color.note))
    return lines


def render_filter(category, sort_key, matched, rows):
    """Render a filtered palette page with its precomputed stat columns."""
    lines = ["FILTER category=%s sort=%s matched=%d shown=%d" % (
        category, sort_key, matched, len(rows))]
    for palette, stats in rows:
        lines.append("P %s name=%s colors=%d balance=%d contrast=%d" % (
            palette.pid, palette.name, stats["count"],
            stats["balance"], stats["contrast"]))
    return lines


def render_rank(metric, total, rows):
    """Render a numbered top-K leaderboard with its selected metric."""
    lines = ["RANK metric=%s total=%d shown=%d" % (metric, total, len(rows))]
    for pos, (palette, value) in enumerate(rows, 1):
        lines.append("R %d %s name=%s %s=%d colors=%d" % (
            pos, palette.pid, palette.name, metric, value,
            len(palette.colors)))
    return lines
