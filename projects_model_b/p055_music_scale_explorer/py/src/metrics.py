"""Exact integer statistical rollups and canonical report formatting."""

from search import top_scale


def average_basis_points(total, count):
    """Floor the mean into hundredths of a rating point."""
    if count == 0:
        return 0
    return (total * 10000) // count


def percentile(sorted_values, percent):
    """Select a nearest-rank sample on a zero-based index."""
    if not sorted_values:
        return 0
    index = ((len(sorted_values) - 1) * percent) // 100
    return sorted_values[index]


def evaluate_metrics(scales):
    """Compute all report scalars from a stable snapshot of entities."""
    if not scales:
        return {
            "count": 0,
            "total_rating": 0,
            "avg_bp": 0,
            "median": 0,
            "p90": 0,
            "top": "-",
            "unique_min": 0,
            "unique_max": 0,
        }
    ratings = sorted(scale.rating for scale in scales)
    uniques = [scale.unique_count() for scale in scales]
    leader = top_scale(scales)
    count = len(scales)
    total = sum(ratings)
    return {
        "count": count,
        "total_rating": total,
        "avg_bp": average_basis_points(total, count),
        "median": ratings[count // 2],
        "p90": percentile(ratings, 90),
        "top": leader.scale_id,
        "unique_min": min(uniques),
        "unique_max": max(uniques),
    }


def render_report(values):
    """Render a single canonical REPORT line."""
    return (
        "OK REPORT count={count} total_rating={total_rating} "
        "avg_bp={avg_bp} median={median} p90={p90} top={top} "
        "unique_min={unique_min} unique_max={unique_max}"
    ).format(**values)


def render_filter_row(scale):
    """Render one filter result row."""
    return (
        "ITEM id={0} name={1} root={2} rating={3} degrees={4} span={5}"
    ).format(
        scale.scale_id,
        scale.name,
        scale.root,
        scale.rating,
        scale.degrees(),
        scale.span(),
    )


def render_scale(scale):
    """Render the full INSPECT representation."""
    return (
        "OK SCALE id={0} name={1} root={2} rating={3} degrees={4} "
        "span={5} unique={6} pattern={7} pitches={8}"
    ).format(
        scale.scale_id,
        scale.name,
        scale.root,
        scale.rating,
        scale.degrees(),
        scale.span(),
        scale.unique_count(),
        scale.pattern_text(),
        scale.pitches_text(),
    )
