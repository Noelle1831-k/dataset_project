"""Predicate scans, deterministic ordering, and top-K palette selection."""


def swatch_order(color):
    """Multi-key priority: weight, luminance, then stable hex identity."""
    return (-color.weight, -color.lum, color.hex)


def ordered_colors(colors):
    """Return a fresh list sorted by the canonical swatch ordering."""
    return sorted(colors, key=swatch_order)


def filter_colors(colors, minimum, bucket):
    """Scan swatches by weight floor and optional hue bucket (-1 = all)."""
    result = []
    for color in colors:
        if color.weight < minimum:
            continue
        if bucket >= 0 and color.bucket != bucket:
            continue
        result.append(color)
    return ordered_colors(result)


def top_palette(colors, count):
    """Select the first count swatches for palette rendering."""
    if count <= 0:
        return []
    ordered = ordered_colors(colors)
    return ordered[:count]


def bucket_histogram(colors):
    """Count swatches in each of the sixteen hue buckets."""
    histogram = [0] * 16
    for color in colors:
        histogram[color.bucket] += 1
    return histogram
