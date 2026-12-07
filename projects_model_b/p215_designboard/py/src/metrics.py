"""Integer layout statistics and REPORT line rendering."""

from domain import KINDS

CANVAS_AREA = 1000 * 1000


def percentile_index(count, numerator, denominator):
    """Index of the ceil(numerator/denominator) sample, zero based."""
    index = (numerator * count + denominator - 1) // denominator - 1
    if index < 0:
        return 0
    if index > count - 1:
        return count - 1
    return index


def median_width(widths):
    """Midpoint width using floor division for even samples."""
    size = len(widths)
    if size == 0:
        return 0
    middle = size // 2
    if size % 2 == 1:
        return widths[middle]
    return (widths[middle - 1] + widths[middle]) // 2


def summarize(registry):
    """Compute the deterministic integer rollup for the whole canvas."""
    elements = registry.elements()
    count, edges, area = registry.totals()
    widths = sorted(element.w for element in elements)
    total_width = sum(widths)
    mean_width = total_width // count if count else 0
    outliers = 0
    for width in widths:
        if width > mean_width:
            outliers += 1
    density = area * 10000 // CANVAS_AREA
    return {
        "elements": count,
        "edges": edges,
        "rev": registry.rev,
        "area": area,
        "meanw": mean_width,
        "medianw": median_width(widths),
        "p90w": widths[percentile_index(count, 9, 10)] if count else 0,
        "outliers": outliers,
        "density_bp": density,
    }


def kind_histogram(registry):
    """Per-kind counts and covered area, in vocabulary order."""
    rows = []
    for kind in KINDS:
        count = 0
        area = 0
        for element in registry.elements():
            if element.kind == kind:
                count += 1
                area += element.area()
        if count:
            rows.append((kind, count, area))
    return rows


def render_report(registry):
    """Render the OK REPORT header followed by KIND histogram rows."""
    stats = summarize(registry)
    lines = ["OK REPORT elements=%d edges=%d rev=%d area=%d meanw=%d "
             "medianw=%d p90w=%d outliers=%d density_bp=%d" % (
                 stats["elements"], stats["edges"], stats["rev"], stats["area"],
                 stats["meanw"], stats["medianw"], stats["p90w"],
                 stats["outliers"], stats["density_bp"])]
    for kind, count, area in kind_histogram(registry):
        lines.append("KIND kind=%s count=%d area=%d" % (kind, count, area))
    return lines
