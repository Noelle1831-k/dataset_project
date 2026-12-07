"""Integer statistics and canonical output line formatters."""
from domain import complement, luminance, hue


def photo_stats(photo):
    """Compute unique-color luminance statistics with a stable dominant pick."""
    if not photo.colors:
        return {"unique": 0, "total": 0, "mean": 0, "median": 0,
                "low": 0, "high": 0, "dominant": "none"}
    values = sorted(luminance(code) for code in photo.colors)
    count = len(values)
    mean = sum(values) // count
    if count % 2:
        median = values[count // 2]
    else:
        median = (values[count // 2 - 1] + values[count // 2]) // 2
    dominant = min(photo.colors.items(), key=lambda item: (-item[1], item[0]))[0]
    return {"unique": count, "total": photo.total, "mean": mean,
            "median": median, "low": values[0], "high": values[-1],
            "dominant": "#" + dominant}


def render_palette(photo, rows, mode):
    """Render a generated palette header followed by ranked swatches."""
    lines = ["PALETTE id=%s mode=%s size=%d"
             % (photo.photo_id, mode, len(rows))]
    for rank, row in enumerate(rows, 1):
        code = row["hex"]
        output = code if mode == "dominant" else complement(code)
        role = "dominant" if mode == "dominant" else "complement"
        lines.append("PALETTE id=%s rank=%d src=#%s out=#%s count=%d hue=%d lum=%d role=%s"
                     % (photo.photo_id, rank, code, output, row["count"],
                        hue(code), luminance(code), role))
    return lines


def render_filter(photo, matched, rows, order):
    """Render a filtered color scan with match and display counts."""
    lines = ["FILTER id=%s sort=%s matched=%d shown=%d"
             % (photo.photo_id, order, matched, len(rows))]
    for row in rows:
        lines.append("COLOR id=%s hex=#%s count=%d hue=%d lum=%d"
                     % (photo.photo_id, row["hex"], row["count"],
                        row["hue"], row["lum"]))
    return lines


def render_inspect(photo):
    """Render one canonical aggregate inspection record."""
    stats = photo_stats(photo)
    return ["INSPECT id=%s name=%s unique=%d total=%d mean_lum=%d median_lum=%d "
            "min_lum=%d max_lum=%d dominant=%s"
            % (photo.photo_id, photo.name, stats["unique"], stats["total"],
               stats["mean"], stats["median"], stats["low"], stats["high"],
               stats["dominant"])]


def render_leaderboard(rows):
    """Render a ranked collection report."""
    lines = ["LEADERBOARD count=%d" % len(rows)]
    for position, row in enumerate(rows, 1):
        lines.append("RANK pos=%d id=%s name=%s unique=%d total=%d score=%d"
                     % (position, row["id"], row["name"], row["unique"],
                        row["total"], row["score"]))
    return lines
