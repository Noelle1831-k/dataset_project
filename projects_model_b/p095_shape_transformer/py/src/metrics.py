"""Integer statistical rollups and canonical line renderers."""

from domain import CIRCLE, POLYGON, RECT


def summarize(shapes):
    """Aggregate area statistics, type counts, alerts, and version-free totals."""
    values = [shape.area() for shape in shapes]
    count = len(values)
    total = sum(values)
    if count == 0:
        mean = median = minimum = maximum = 0
    else:
        mean = total // count
        ordered = sorted(values)
        if count % 2 == 1:
            median = ordered[count // 2]
        else:
            median = (ordered[count // 2 - 1] + ordered[count // 2]) // 2
        minimum = ordered[0]
        maximum = ordered[-1]
    counts = {RECT: 0, CIRCLE: 0, POLYGON: 0}
    alerts = 0
    for shape in shapes:
        counts[shape.kind] += 1
        if shape.status() != "normal":
            alerts += 1
    return {
        "count": count, "sum": total, "mean": mean, "median": median,
        "min": minimum, "max": maximum, "rect": counts[RECT],
        "circle": counts[CIRCLE], "polygon": counts[POLYGON],
        "alerts": alerts,
    }


def format_report(summary, version):
    """Render the one-line aggregate report in a fixed field order."""
    return ("REPORT count=%d sum=%d mean=%d median=%d min=%d max=%d "
            "rect=%d circle=%d polygon=%d alerts=%d version=%d" %
            (summary["count"], summary["sum"], summary["mean"],
             summary["median"], summary["min"], summary["max"],
             summary["rect"], summary["circle"], summary["polygon"],
             summary["alerts"], version))


def format_shape(shape):
    """Render the complete inspect representation for one shape."""
    return ("SHAPE id=%s type=%s x=%d y=%d w=%d h=%d r=%d sides=%d "
            "scale=%d rot=%d skew=%d distort=%d area=%d status=%s" %
            (shape.ident, shape.kind, shape.x, shape.y, shape.w, shape.h,
             shape.r, shape.sides, shape.scale, shape.rot, shape.skew,
             shape.distort, shape.area(), shape.status()))


def format_match(shape):
    """Render the compact query row used by FILTER."""
    return "MATCH id=%s type=%s area=%d" % (
        shape.ident, shape.kind, shape.area())


def format_top(rank, shape):
    """Render one leaderboard entry."""
    return "TOP rank=%d id=%s area=%d" % (rank, shape.ident, shape.area())
